#!/usr/bin/env bash
# Run in Git Bash with the x64 Visual Studio SDK environment and Blood 0.0.25.
# Use a temporary workspace so the checkout and package cache remain unchanged.
set -euo pipefail
cd "$(dirname "$0")/.."
root="$PWD"
blood pkg fetch
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
cp -R *.blood *.h driver.c native assets package.lock "$stage/"
cd "$stage"
cache="$(cygpath -u "$LOCALAPPDATA")/blood/cache/v1/pkgs"
mkdir app
cp -R *.blood *.h driver.c native assets app/
printf 'Workspace { members: ["app",' > workspace.blood
awk -F'"' '/hash: "blake3:/{h=substr($2,8)} /path: "pkg\//{print h,$2}' package.lock | while read -r hash dir; do
  mkdir -p "$dir"
  cp -R "$cache/$hash/." "$dir/"
  chmod -R u+w "$dir"
  find "$dir" -name '*_tests.blood' -delete
  sed -i.bak '/test_deps:/d; /Batch { name: "tests"/d; s/, exclude: \[.*_tests.blood"\]//' "$dir/package.blood"
  printf '"%s",' "$dir" >> workspace.blood
done
echo '] }' >> workspace.blood
mv package.lock upstream.lock
mv package.blood upstream.manifest
sed -i.bak 's/, source: .Blood//g;s/, allow_callbacks: \["blood_ui_live_relayout_cb"\]//g' app/package.blood
blood check
blood test
blood build bloodquery.main -o bloodquery.exe
cp bloodquery.exe "$root/BloodQuery.exe"
