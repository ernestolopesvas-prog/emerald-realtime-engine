#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
"${CC:-cc}" -std=c11 -Wall -Wextra -Werror -O2 -Iarena \
    arena/motion.c arena/combat.c port/p0/practice.c port/p0/test.c -o "$out/core"
"$out/core"
