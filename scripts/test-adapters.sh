#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
case "$(uname -s)" in
  Darwin) libs="-lsqlite3" ;;
  Linux) libs="-lsqlite3 -ldl -pthread" ;;
  *) exit 0 ;;
esac
d=$(mktemp -d /tmp/bq-native.XXXXXXXX)
cleanup() {
    if [ -n "${pid:-}" ]; then kill "$pid" 2>/dev/null || true; wait "$pid" || true; fi
    rm -rf "$d"
}
trap cleanup EXIT
${CC:-clang} -O2 tests/bridge_test.c $libs -o "$d/bridge"
"$d/bridge"
${CC:-clang} -O2 tests/native_network.c $libs -o "$d/network"
mkdir "$d/.bloodquery"
if command -v redis-server >/dev/null; then
    redis-server --port 0 --unixsocket "$d/cache.sock" --save '' --appendonly no --dir "$d" >"$d/log" &
    pid=$!
    export TEST_REDIS=1
fi
HOME="$d" NO_PROXY=127.0.0.1 "$d/network"
