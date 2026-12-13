.syntax unified
.cpu arm7tdmi
.arm
.global _start
_start:
    b probe
    .org 0xc0
probe:
    ldr r0, =sampleKeys
    orr r0, r0, #1
    bx r0
    .ltorg
