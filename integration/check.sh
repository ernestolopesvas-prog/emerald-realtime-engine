#!/bin/sh
set -eu
src=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
cc -Wall -Wextra -Werror "$src/verify.c" -lmgba -o verify
cc -Wall -Wextra -Werror -I"$src/../arena" -c "$src/bridge.c" -o off.o
test -z "$(nm -u off.o)"
arm-none-eabi-as "$src/entry.s" -o entry.o
fetch() {
    file=$1
    curl -fsS --retry 2 "https://raw.githubusercontent.com/pret/pokeemerald/$ref/include/$file" -o "$file"
    test "$(git hash-object "$file")" = "$2"
}
mkdir gba
for ref in 6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516 5eff78649e7170a877b961ef0b3da13b81a16038; do
    echo "$ref"
    fetch main.h db3a83f9cca40ccd16a0f3849b4c4f35f2835ac0
    fetch gba/types.h 2e92bbe86e5675541ebc6a3c2cdd2bcf2c9e3301
    case "$ref" in
        679*) fetch gba/io_reg.h 1583510d2a614a73e8ecacef45b728e4c9bf87af ;;
        *) fetch gba/io_reg.h 53021185e3cc87e127ac3146f5597165cd9ff697 ;;
    esac
    for name in motion combat bridge probe; do
        case "$name" in
            motion|combat) file="$src/../arena/$name.c" ;;
            *) file="$src/$name.c" ;;
        esac
        cpp -P -nostdinc -I. -I"$src/../arena" -I"$(dirname "$AGBCC")/ginclude" \
            -DRT_EMERALD_PROBE "$file" > "$name.i"
        "$AGBCC" -O2 -o "$name.s" "$name.i"
        arm-none-eabi-as -mthumb -mcpu=arm7tdmi "$name.s" -o "$name.o"
    done
    arm-none-eabi-ld -Ttext=0x08000000 -Tbss=0x02000100 entry.o probe.o bridge.o motion.o combat.o "$(dirname "$AGBCC")/libgcc.a" -o probe.elf
    arm-none-eabi-objcopy -O binary probe.elf probe.gba
    timeout 15 ./verify probe.gba
done
