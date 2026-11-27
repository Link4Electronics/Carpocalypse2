! SH4 vertex transform for the Dreamcast BRender driver.
! Guarded by the C2_ASM_<name> define that cmake/DreamcastAsm.cmake sets;
! without it the C reference code in gstored.c is used.
!
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).
! ABI: r4..r7 arguments, r0-r7 and fr0-fr11 caller-saved.

    .text

#ifdef C2_ASM_DCTransformVertices
! void DCTransformVertices(const br_matrix4* mvp,      r4
!                          const fmt_vertex* src,      r5  (32-byte stride: p[3], map[2], n[3])
!                          int n,                      r6
!                          br_vector4* dst)            r7
!
! dst[i] = (src[i].p, 1) * mvp
!
! BRender stores m[row][col] row-major and multiplies row vectors, so the 16
! floats in memory order are exactly the column-major XMTRX that FTRV expects:
! result[c] = sum over r of m[r][c] * v[r].
!
! FTRV is an approximate instruction: results can differ from the C code in
! the last bits. Clobbers XMTRX (xf0-xf15), which the C ABI does not use.
    .align 2
    .globl _DCTransformVertices
    .type _DCTransformVertices, @function
_DCTransformVertices:
    cmp/pl  r6                  ! n <= 0: nothing to do
    bf      2f

    frchg                       ! fr0-fr15 now name the XMTRX bank
    fmov.s  @r4+, fr0
    fmov.s  @r4+, fr1
    fmov.s  @r4+, fr2
    fmov.s  @r4+, fr3
    fmov.s  @r4+, fr4
    fmov.s  @r4+, fr5
    fmov.s  @r4+, fr6
    fmov.s  @r4+, fr7
    fmov.s  @r4+, fr8
    fmov.s  @r4+, fr9
    fmov.s  @r4+, fr10
    fmov.s  @r4+, fr11
    fmov.s  @r4+, fr12
    fmov.s  @r4+, fr13
    fmov.s  @r4+, fr14
    fmov.s  @r4+, fr15
    frchg                       ! back to the normal bank

    add     #16, r7             ! stores below pre-decrement from the slot end
1:
    fmov.s  @r5+, fr0           ! x
    fmov.s  @r5+, fr1           ! y
    fmov.s  @r5+, fr2           ! z
    fldi1   fr3                 ! w = 1
    add     #20, r5             ! skip map[2] and n[3]
    ftrv    xmtrx, fv0
    dt      r6
    fmov.s  fr3, @-r7
    fmov.s  fr2, @-r7
    fmov.s  fr1, @-r7
    fmov.s  fr0, @-r7
    bf/s    1b
    add     #32, r7             ! (delay slot) end of the next slot
2:
    rts
    nop
    .size _DCTransformVertices, .-_DCTransformVertices
#endif
