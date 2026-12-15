    .text
    .global start
start:
    mov.l 1f, r15
    mov.l 2f, r0
    jsr @r0
    nop
    mov r0, r5
    mov #1, r4
    trapa #34
3:  bra 3b
    nop
    .align 2
1:  .long 0x00400000
2:  .long _main
