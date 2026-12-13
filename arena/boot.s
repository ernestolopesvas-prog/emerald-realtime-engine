.syntax unified
.cpu arm7tdmi
.arm
.global _start
_start:
    b boot
    @ No proprietary boot logo. Target emulator direct boot.
    .org 0xa0
    .ascii "ILHA LUME   ALUE00"
    .byte 0x96
    .org 0xc0
boot:
    ldr sp, =0x03007f00
    ldr r0, =demo
    bx r0
    .ltorg
.section .rodata
.global title,court,hero,colors
title: .incbin "title.bin"
court: .incbin "court.bin"
hero: .incbin "hero.bin"
colors: .incbin "colors.bin"
