! Column view test (Dreamcast). C reference: DCColumnOutside in ../brucetrk.c
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCColumnOutside
! int DCColumnOutside(const float* planes,     r4  5 x (nx, ny, nz, d)
!                     const float* box)        r5  min[3], max[3]
! 1 when the whole box is outside one of the planes (n.p + d > 0).

! The lower of n * min and n * max into fr0.
    .macro  AXIS min, max
    fmov.s  @r4+, fr0
    fmov    fr0, fr1
    fmul    \min, fr0
    fmul    \max, fr1
    fcmp/gt fr1, fr0            ! T: fr0 > fr1
    bf      9f
    fmov    fr1, fr0
9:
    .endm

    .align 2
    .globl _DCColumnOutside
    .type _DCColumnOutside, @function
_DCColumnOutside:
    fmov.s  @r5+, fr4
    fmov.s  @r5+, fr5
    fmov.s  @r5+, fr6
    fmov.s  @r5+, fr7
    fmov.s  @r5+, fr8
    fmov.s  @r5, fr9
    fldi0   fr2
    mov     #5, r1
.Lplane:
    AXIS    fr4, fr7
    fmov    fr0, fr3
    AXIS    fr5, fr8
    fadd    fr0, fr3
    AXIS    fr6, fr9
    fadd    fr0, fr3
    fmov.s  @r4+, fr0           ! d
    fadd    fr0, fr3
    fcmp/gt fr2, fr3            ! T: even the lowest corner is outside
    bt      .Lout
    dt      r1
    bf      .Lplane
    rts
    mov     #0, r0
.Lout:
    rts
    mov     #1, r0
    .size _DCColumnOutside, . - _DCColumnOutside
#endif
