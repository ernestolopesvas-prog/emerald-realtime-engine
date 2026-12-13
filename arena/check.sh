#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cc -O2 -Wall -Wextra -Werror "$(dirname "$0")/test.c" -lmgba -o "$tmp/check"
game=$(realpath "$1")
(cd "$tmp" && timeout 90 ./check "$game")
for image in menu arena diagonal; do
    convert "$tmp/$image.ppm" "$image.png"
done
