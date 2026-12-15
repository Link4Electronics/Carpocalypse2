! SH4 block copy for the render state stack, copied on every actor push.
! libgcc moves 4 bytes at a time; this moves 8 through the FPU.
! Guarded by the C2_ASM_<name> define that cmake/DreamcastAsm.cmake sets.
!
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 on entry (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCCopy32
! void DCCopy32(void* dst,       r4  (8-byte aligned)
!               const void* src, r5  (8-byte aligned)
!               int blocks)      r6  (32 bytes each, at least 1)
    .align 2
    .globl _DCCopy32
    .type _DCCopy32, @function
_DCCopy32:
    fschg                       ! fmov moves pairs
    add     #32, r4             ! stores run backwards through each block
1:  fmov    @r5+, dr0
    fmov    @r5+, dr2
    fmov    @r5+, dr4
    fmov    @r5+, dr6
    fmov    dr6, @-r4
    fmov    dr4, @-r4
    fmov    dr2, @-r4
    fmov    dr0, @-r4
    dt      r6
    bf/s    1b
    add     #64, r4             ! (delay slot) end of the next block
    rts
    fschg                       ! (delay slot)
    .size _DCCopy32, .-_DCCopy32
#endif
