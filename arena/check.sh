#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cc -O2 -Wall -Wextra -Werror "$(dirname "$0")/test.c" -lmgba -o "$tmp/check"
src=$(dirname "$0")
cc -O2 -Wall -Wextra -Werror "$src/rules_test.c" "$src/combat.c" "$src/motion.c" -o "$tmp/rules"
"$tmp/rules"
game=$(realpath "$1")
(cd "$tmp" && timeout 90 ./check "$game")
for image in menu arena diagonal aviso golpe vitoria derrota; do
    convert "$tmp/$image.ppm" "$image.png"
done
