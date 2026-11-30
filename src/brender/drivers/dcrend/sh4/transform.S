! SH4 vertex transform for the Dreamcast BRender driver.
! Guarded by the C2_ASM_<name> define that cmake/DreamcastAsm.cmake sets;
! without it the C reference code in gstored.c is used.
!
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).
! ABI: r4..r7 arguments, r0-r7 and fr0-fr11 caller-saved.

    .text

#ifdef C2_ASM_DCTransformVertices
! void DCTransformVertices(const br_matrix4* mvp,      r4
!                          const fmt_vertex* src,      r5  (20-byte stride: p[3], map[2])
!                          int n,                      r6
!                          br_vector4* dst)            r7  32-byte aligned, its
!                                                         size rounded up to 32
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

    mov     r6, r3
    mov     #1, r1
    shlr    r6                  ! r6: pairs
    and     r1, r3              ! r3: one vertex left over
    tst     r6, r6
    bt/s    3f
    add     #32, r7             ! stores pre-decrement from the line end

    .align 2
1:  mov     r5, r2
    add     #64, r2
    pref    @r2                 ! source, a line ahead
    mov     r7, r2
    add     #-32, r2
    movca.l r0, @r2             ! take the destination line without reading it
    fmov.s  @r5+, fr0           ! x
    fmov.s  @r5+, fr1           ! y
    fmov.s  @r5+, fr2           ! z
    fldi1   fr3                 ! w = 1
    add     #8, r5              ! skip map[2]
    ftrv    xmtrx, fv0
    fmov.s  @r5+, fr4
    fmov.s  @r5+, fr5
    fmov.s  @r5+, fr6
    fldi1   fr7
    add     #8, r5
    ftrv    xmtrx, fv4
    dt      r6
    fmov.s  fr7, @-r7
    fmov.s  fr6, @-r7
    fmov.s  fr5, @-r7
    fmov.s  fr4, @-r7
    fmov.s  fr3, @-r7
    fmov.s  fr2, @-r7
    fmov.s  fr1, @-r7
    fmov.s  fr0, @-r7
    bf/s    1b
    add     #64, r7             ! (delay slot) end of the next line
3:  tst     r3, r3
    bt      2f
    mov     r7, r2
    add     #-32, r2
    movca.l r0, @r2             ! the other half of this line is padding
    fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fmov.s  @r5+, fr2
    fldi1   fr3
    ftrv    xmtrx, fv0
    add     #-16, r7
    fmov.s  fr3, @-r7
    fmov.s  fr2, @-r7
    fmov.s  fr1, @-r7
    fmov.s  fr0, @-r7
2:
    rts
    nop
    .size _DCTransformVertices, .-_DCTransformVertices
#endif
