#!/bin/sh
set -eu
src=$(cd "$(dirname "$0")" && pwd)
out=${1:-"$PWD/lume.gba"}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
(
    cd "$tmp"
    python3 "$src/art.py"
    arm-none-eabi-as "$src/boot.s" -o boot.o
    for name in motion combat demo; do
        cpp -P "$src/$name.c" > "$name.i"
        "$AGBCC" -O2 -o "$name.s" "$name.i"
        arm-none-eabi-as -mthumb -mcpu=arm7tdmi "$name.s" -o "$name.o"
    done
    arm-none-eabi-ld -Ttext=0x08000000 boot.o demo.o combat.o motion.o -o game.elf
    arm-none-eabi-objcopy -O binary game.elf game.gba
    python3 -c 'b=bytearray(open("game.gba","rb").read()); b[189]=(-25-sum(b[160:189]))%256; open("game.gba","wb").write(b)'
)
install -m 644 "$tmp/game.gba" "$out"
