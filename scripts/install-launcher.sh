#!/bin/sh
# Register this extracted directory without changing the system installation.
set -eu
cd "$(dirname "$0")"
root=$(pwd -P)
test -x "$root/bloodquery"
test -s "$root/bloodquery.svg"
data=${XDG_DATA_HOME:-"$HOME/.local/share"}
icons="$data/icons/hicolor/scalable/apps"
apps="$data/applications"
mkdir -p "$icons" "$apps"
install -m 644 bloodquery.svg "$icons/bloodquery.svg"
# Quote the executable for Desktop Entry parsing, including literal field codes.
case "$root" in *'
'*) echo 'Choose a directory without newlines.' >&2; exit 1;; esac
exe=$(printf '%s' "$root/bloodquery" | sed 's/[\\"$`]/\\&/g; s/\\/\\\\/g; s/%/%%/g')
cat > "$apps/bloodquery.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=BloodQuery
Comment=Browse databases and run SQL
Exec="$exe"
Icon=bloodquery
Terminal=false
Categories=Development;Database;
StartupWMClass=Bloodquery
DESKTOP
echo "Installed $apps/bloodquery.desktop"
