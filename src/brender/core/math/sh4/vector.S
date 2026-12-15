! SH4 versions of core/math/vector.c routines (Dreamcast).
! Each routine is guarded by the C2_ASM_<name> define that
! cmake/DreamcastAsm.cmake sets; without it the C reference code is used.
!
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).
! ABI: r4..r7 integer/pointer args, fr0 float return, fr0-fr11 caller-saved.

    .text

#ifdef C2_ASM_BrVector3Dot
! br_scalar BrVector3Dot(br_vector3* v1, const br_vector3* v2)
! FIPR is an approximate instruction: the result can differ from the C code
! in the last bits.
    .align 2
    .globl _BrVector3Dot
    .type _BrVector3Dot, @function
_BrVector3Dot:
    fmov.s  @r4+, fr0
    fmov.s  @r4+, fr1
    fmov.s  @r4, fr2
    fldi0   fr3
    fmov.s  @r5+, fr4
    fmov.s  @r5+, fr5
    fmov.s  @r5, fr6
    fldi0   fr7
    fipr    fv4, fv0        ! fr3 = fv4 . fv0
    rts
    fmov    fr3, fr0
    .size _BrVector3Dot, .-_BrVector3Dot
#endif
