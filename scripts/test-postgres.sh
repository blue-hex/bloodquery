#!/bin/sh
# Always use a fresh private cluster, with no TCP listener.
set -eu
cd "$(dirname "$0")/.."
d=$(mktemp -d /tmp/bq-pg.XXXXXXXX)
initdb -D "$d/data" --locale=C -E UTF8 -U postgres -A trust >/dev/null
pg_ctl -D "$d/data" -l "$d/log" -o "-k $d -c listen_addresses='' -c unix_socket_permissions=0700" -w start
trap 'pg_ctl -D "$d/data" -m fast -w stop && rm -rf "$d"' EXIT
case "$(uname -s)" in
  Darwin) libs="-lsqlite3" ;;
  Linux) libs="-lsqlite3 -ldl -pthread" ;;
esac
${CC:-clang} -O2 tests/postgres_test.c $libs -o "$d/check"
"$d/check" "host=$d user=postgres dbname=postgres"
