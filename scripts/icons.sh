#!/bin/sh
# Regenerate release icons from the approved transparent PNG on macOS.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
setdir="$tmp/BloodQuery.iconset"
mkdir -p "$setdir" assets
for n in 16 20 24 32 40 48 64 128 256 512 1024; do
    sips -Z "$n" docs/brand/bloodquery.png --out "$tmp/$n.png" >/dev/null
done
for n in 16 32 128 256 512; do
    cp "$tmp/$n.png" "$setdir/icon_${n}x$n.png"
    cp "$tmp/$((2*n)).png" "$setdir/icon_${n}x$n@2x.png"
done
iconutil -c icns "$setdir" -o assets/BloodQuery.icns
# ICO directory entries point to PNG payloads. A zero size byte means 256.
ruby - "$tmp" <<'RUBY'
sizes = [16,20,24,32,40,48,64,128,256]
offset = 6 + sizes.length * 16
data = ''.b
File.open('assets/BloodQuery.ico','wb') do |out|
  out.write [0,1,sizes.length].pack('v3')
  sizes.each do |n|
    png = File.binread("#{ARGV[0]}/#{n}.png")
    out.write [n%256,n%256,0,0,1,32,png.bytesize,offset].pack('C4v2V2')
    data << png
    offset += png.bytesize
  end
  out.write data
end
RUBY
