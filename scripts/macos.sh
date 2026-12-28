#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
blood build
app=${BQ_APP_PATH:-BloodQuery.app}
root="$app/Contents"
mkdir -p "$root/MacOS"
cp bloodquery "$root/MacOS/BloodQuery"
cat > "$root/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>org.bloodquery.desktop</string>
<key>CFBundleName</key><string>BloodQuery</string>
<key>CFBundleIconFile</key><string>BloodQuery.icns</string>
<key>NSRequiresAquaSystemAppearance</key><false/>
<key>CFBundleExecutable</key><string>BloodQuery</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>2</string>
<key>CFBundleShortVersionString</key><string>0.1.1</string>
<key>NSHighResolutionCapable</key><true/>
</dict></plist>
PLIST
mkdir -p "$root/Resources/notices"
cp notices/* "$root/Resources/notices/"
cp assets/BloodQuery.icns "$root/Resources/"
cp LICENSE "$root/Resources/"
codesign --force --sign - "$app"
