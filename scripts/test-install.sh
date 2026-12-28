#!/bin/sh
# Network integration test, isolated from installed clients and the user's cache.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export HOME="$tmp"
case "$(uname -s)" in
  Darwin) libs="-lsqlite3" ;;
  Linux) libs="-lsqlite3 -ldl -pthread" ;;
  *) exit 1 ;;
esac
${CC:-clang} -O2 tests/install_test.c $libs -o "$tmp/check"
if BQ_OFFLINE=1 "$tmp/check" redis; then exit 1; fi
test ! -e "$tmp/.bloodquery"
"$tmp/check" bad-hash
test -z "$(ls -A "$tmp/.bloodquery/drivers")"
if [ "$#" -eq 0 ]; then set -- redis; fi
for id in "$@"; do
    "$tmp/check" "$id"
    BQ_OFFLINE=1 "$tmp/check" "$id"
done
