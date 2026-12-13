#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
cd "$out"
sh "$root/integration/check.sh"
sh "$root/arena/build.sh" duelo.gba
sha256sum duelo.gba
sh "$root/arena/check.sh" duelo.gba
if [ -n "${LAB_RUNNER:-}" ]; then
    python3 "$root/integration/lab_test.py" "$LAB_RUNNER" duelo.gba
fi
