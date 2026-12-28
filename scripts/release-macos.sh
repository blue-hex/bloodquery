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
trap 'rm -rf "$work"' EXIT
app="$work/BloodQuery.app"
blood check
blood test
BQ_APP_PATH="$app" sh scripts/macos.sh
test "$(plutil -extract CFBundleShortVersionString raw "$app/Contents/Info.plist")" = "$version"
arch=$(lipo -archs "$app/Contents/MacOS/BloodQuery")
test "$arch" = arm64
if [ "${1:-}" = --dry-run ]; then
    codesign -f -s - --options runtime --entitlements scripts/drivers.entitlements "$app"
    codesign --verify --strict --verbose=2 "$app"
    echo "Local packaging check only. No Developer ID signature or upload."
    exit 0
fi
codesign --force --sign "$identity" --timestamp --options runtime --entitlements scripts/drivers.entitlements "$app"
codesign --verify --strict --verbose=2 "$app"
ditto -c -k --keepParent "$app" "$work/submission.zip"
xcrun notarytool submit "$work/submission.zip" --keychain-profile "$profile" --wait --output-format plist > "$work/result.plist"
plutil -p "$work/result.plist"
test "$(plutil -extract status raw "$work/result.plist")" = Accepted
xcrun stapler staple "$app"
name="BloodQuery-$version-macOS-$arch-notarized.zip"
mkdir -p dist
ditto -c -k --keepParent "$app" "$work/$name"
ditto -xk "$work/$name" "$work/verify"
final="$work/verify/BloodQuery.app"
codesign --verify --strict --verbose=2 "$final"
xcrun stapler validate "$final"
spctl --assess --type execute --verbose=2 "$final"
mv "$work/$name" dist/
(cd dist && shasum -a 256 "$name" > "$name.sha256")
if [ "${1:-}" = --publish ]; then
    gh release upload "v$version" "dist/$name" "dist/$name.sha256"
fi
echo "Verified dist/$name"
