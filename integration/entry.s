.syntax unified
.cpu arm7tdmi
.arm
.global _start
_start:
    b begin
    .org 0xb2
    .byte 0x96
    .org 0xc0
begin:
    ldr sp, =0x03007f00
    ldr r0, =probe
    bx r0
    .ltorg
