#!/bin/sh
# Build locally. Only the explicit --publish option uploads to GitHub.
set -eu
cd "$(dirname "$0")/.."
case "${1:-}" in
    --publish|--dry-run|"") ;;
    *) echo "Usage: sh scripts/release-macos.sh [--dry-run|--publish]" >&2; exit 2 ;;
esac
profile=${BQ_NOTARY_PROFILE:-BloodQuery}
identity=${BQ_SIGN_ID:-}
version=$(awk -F'"' '/^    version:/{print $2; exit}' package.blood)
test -n "$version"
if [ "${1:-}" != --dry-run ]; then
    ids=$(security find-identity -v -p codesigning | awk '/"Developer ID Application: /{print $2}')
    if [ -z "$identity" ]; then
        if [ "$(echo "$ids" | grep -c .)" != 1 ]; then
            echo "Install a Developer ID Application identity. If multiple exist, set BQ_SIGN_ID to its SHA-1 fingerprint." >&2
            exit 1
        fi
        identity=$ids
    fi
    echo "$ids" | grep -Fxq -- "$identity" || { echo "Invalid Developer ID Application identity." >&2; exit 1; }
    xcrun notarytool history --keychain-profile "$profile" >/dev/null
fi
if [ "${1:-}" = --publish ]; then
    test -z "$(git status --porcelain)" || { echo "Commit changes before publishing." >&2; exit 1; }
    tag=$(git ls-remote origin "refs/tags/v$version" | cut -f1)
    test -n "$tag"
    git diff --quiet "$tag" HEAD -- '*.blood' package.lock '*.c' '*.h' 'native/*' notices LICENSE ||
        { echo "Release sources differ from the tag." >&2; exit 1; }
    gh release view "v$version" >/dev/null
fi
work=$(mktemp -d)
mount="$work/mounted"
cleanup() {
    if [ -d "$mount/BloodQuery.app" ]; then
        hdiutil detach "$mount" || return
    fi
    rm -rf "$work"
}
trap cleanup EXIT

notarize() {
    xcrun notarytool submit "$1" --keychain-profile "$profile" --wait --output-format plist > "$work/result.plist"
    plutil -p "$work/result.plist"
    test "$(plutil -extract status raw "$work/result.plist")" = Accepted
    xcrun stapler staple "$2"
    xcrun stapler validate "$2"
}

blood check
blood test
mkdir "$work/image" "$mount"
app="$work/image/BloodQuery.app"
BQ_APP_PATH="$app" sh scripts/macos.sh
test "$(plutil -extract CFBundleShortVersionString raw "$app/Contents/Info.plist")" = "$version"
test "$(lipo -archs "$app/Contents/MacOS/BloodQuery")" = arm64
if [ "${1:-}" = --dry-run ]; then
    codesign -f -s - --options runtime --entitlements scripts/drivers.entitlements "$app"
else
    codesign --force --sign "$identity" --timestamp --options runtime --entitlements scripts/drivers.entitlements "$app"
    # Submit the app separately so the installed copy also carries its ticket.
    ditto -c -k --keepParent "$app" "$work/submission.zip"
    notarize "$work/submission.zip" "$app"
fi
codesign --verify --strict --verbose=2 "$app"
ln -s /Applications "$work/image/Applications"
name=BloodQuery-macOS-arm64.dmg
dmg="$work/$name"
hdiutil create -quiet -volname BloodQuery -srcfolder "$work/image" -format UDZO "$dmg"
if [ "${1:-}" != --dry-run ]; then
    codesign --sign "$identity" --timestamp "$dmg"
    notarize "$dmg" "$dmg"
    codesign --verify --verbose=2 "$dmg"
    spctl --assess --type open --context context:primary-signature --verbose=2 "$dmg"
fi
hdiutil verify "$dmg"
hdiutil attach -readonly -nobrowse -mountpoint "$mount" "$dmg"
test "$(readlink "$mount/Applications")" = /Applications
final="$work/BloodQuery.app"
ditto "$mount/BloodQuery.app" "$final"
hdiutil detach "$mount"
codesign --verify --strict --verbose=2 "$final"
"$final/Contents/MacOS/BloodQuery" --headless-render "$work/demo.png" --frames 2
test -s "$work/demo.png"
if [ "${1:-}" = --dry-run ]; then
    echo "Local DMG check only. No Developer ID signature or upload."
    exit 0
fi
xcrun stapler validate "$final"
spctl --assess --type execute --verbose=2 "$final"
out="dist/v$version"
mkdir -p "$out"
mv "$dmg" "$out/$name"
(cd "$out" && shasum -a 256 "$name" > "$name.sha256")
if [ "${1:-}" = --publish ]; then
    gh release upload "v$version" "$out/$name"
fi
echo "Verified $out/$name"
