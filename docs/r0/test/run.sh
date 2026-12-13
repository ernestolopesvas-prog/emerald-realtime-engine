#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
arm-none-eabi-as probe.s -o "$tmp/probe.o"
"${AGBCC:-../../../tools/agbcc/bin/agbcc}" -O2 -o "$tmp/keys.s" keys.c
arm-none-eabi-as -mthumb -mcpu=arm7tdmi "$tmp/keys.s" -o "$tmp/keys.o"
arm-none-eabi-ld -Ttext=0x08000000 "$tmp/probe.o" "$tmp/keys.o" -o "$tmp/probe.elf"
arm-none-eabi-objcopy -O binary "$tmp/probe.elf" "$tmp/probe.gba"
cc -Wall -Wextra -Werror check.c -lmgba -o "$tmp/check"
timeout 15 "$tmp/check" "$tmp/probe.gba"
