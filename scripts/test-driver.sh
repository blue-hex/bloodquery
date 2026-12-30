#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
dir=$(mktemp -d)
trap 'rm -f "$dir/check" "$dir/sessions" "$dir"/*.sqlite*; rmdir "$dir"' EXIT
case "$(uname -s)" in
  Darwin) libs="-lsqlite3" ;;
  Linux) libs="-lsqlite3 -ldl -pthread" ;;
  *) echo "Use the platform C compiler with tests/driver_test.c and WinSQLite3." >&2; exit 1 ;;
esac
${CC:-clang} -O2 tests/driver_test.c $libs -o "$dir/check"
"$dir/check" "$dir/test.sqlite"
${CC:-clang} -O2 tests/session_test.c $libs -o "$dir/sessions"
"$dir/sessions" "$dir/one.sqlite" "$dir/two.sqlite"
