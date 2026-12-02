! SH4 vertex projection for the Dreamcast BRender driver.
! Guarded by the C2_ASM_<name> define that cmake/DreamcastAsm.cmake sets;
! without it the C reference code in gstored.c is used.
!
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCProjectVertices
! void DCProjectVertices(pvr_vertex_t* out,      r4  (32 bytes each)
!                        const br_vector4* clip, r5  (x, y, z, w)
!                        const fmt_vertex* src,  r6  (20-byte stride: p[3], map[2])
!                        int n,                  r7
!                        const dc_projection* p) stack
!
! dc_projection: near_w, hw, -hh, cx, cy, mu, mv, mtu, nu, nv, mtv, fixed_z
! (12 floats), the argb word, then x0, x1, y0, y1, min_invw. A vertex behind the
! near plane only gets flags = 0; the others get flags = PVR_CMD_VERTEX and every
! field. oargb (not read by the PVR: no offset colour here) is the outcode:
! 16 left of x0, 8 right of x1, 4 above y0, 2 below y1, 1 beyond 1/min_invw.
    .align 2
    .globl _DCProjectVertices
    .type _DCProjectVertices, @function
_DCProjectVertices:
    cmp/pl  r7                  ! n <= 0: nothing to do
    bf      9f
    mov.l   @r15, r3            ! p

    fmov.s  fr12, @-r15         ! fr12-fr15 are callee-saved
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15

    fmov.s  @r3+, fr4           ! near_w
    fmov.s  @r3+, fr5           ! hw
    fmov.s  @r3+, fr6           ! -hh
    fmov.s  @r3+, fr7           ! cx
    fmov.s  @r3+, fr8           ! cy
    fmov.s  @r3+, fr9           ! mu
    fmov.s  @r3+, fr10          ! mv
    fmov.s  @r3+, fr11          ! mtu
    fmov.s  @r3+, fr12          ! nu
    fmov.s  @r3+, fr13          ! nv
    fmov.s  @r3+, fr14          ! mtv
    fmov.s  @r3, fr15           ! fixed_z; r3 stays on it
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov     r3, r8
    add     #4, r8
    mov.l   @r8+, r2            ! argb; r8: the outcode bounds
    fldi0   fr0
    fcmp/gt fr0, fr15
    movt    r1                  ! r1: depth is forced
    add     #12, r6             ! first map
    mov.l   .Lvertex, r0        ! r0: PVR_CMD_VERTEX

    .align 2
1:  movca.l r0, @r4             ! the output line is not read
    add     #44, r5
    pref    @r5                 ! clip, a few vertices ahead
    add     #-32, r5
    fmov.s  @r5, fr2            ! w
    add     #-12, r5
    fcmp/gt fr2, fr4            ! T: behind the near plane
    bt      3f
    fldi1   fr3
    fdiv    fr2, fr3            ! 1/w; the UVs are computed meanwhile
    fmov    fr11, fr1           ! mtu
    fmov.s  @r6+, fr0           ! map u
    fmov    fr14, fr2           ! mtv
    fmac    fr0, fr9, fr1
    fmac    fr0, fr12, fr2
    fmov.s  @r6+, fr0           ! map v
    fmac    fr0, fr10, fr1      ! u
    fmac    fr0, fr13, fr2      ! v
    add     #28, r4             ! u, v, argb, written backwards
    mov.l   r2, @-r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  @r5+, fr0           ! x
    fmov.s  @r5+, fr1           ! y
    add     #8, r5              ! z is not needed, w is done
    fmul    fr3, fr0
    fmul    fr3, fr1
    fmul    fr5, fr0
    fmul    fr6, fr1
    fadd    fr7, fr0            ! screen x
    fadd    fr8, fr1            ! screen y
    mov     #0, r9              ! outcode, one bit per test
    fmov.s  @r8+, fr2           ! x0
    fcmp/gt fr0, fr2
    rotcl   r9
    fmov.s  @r8+, fr2           ! x1
    fcmp/gt fr2, fr0
    rotcl   r9
    fmov.s  @r8+, fr2           ! y0
    fcmp/gt fr1, fr2
    rotcl   r9
    fmov.s  @r8+, fr2           ! y1
    fcmp/gt fr2, fr1
    rotcl   r9
    fmov.s  @r8, fr2            ! min_invw
    fcmp/gt fr3, fr2
    rotcl   r9
    add     #-16, r8
    tst     r1, r1
    bt      2f
    fmov.s  @r3, fr3            ! forced depth
2:  fmov.s  fr3, @-r4           ! flags, x, y, z, written backwards
    fmov.s  fr1, @-r4
    fmov.s  fr0, @-r4
    mov.l   r0, @-r4
    mov.l   r9, @(28,r4)        ! outcode
    add     #32, r4             ! next output vertex
    dt      r7
    bf/s    1b
    add     #12, r6             ! (delay slot) next map
    bra     4f
    nop
3:  fldi0   fr3
    fmov.s  fr3, @r4            ! flags = 0
    add     #32, r4
    add     #16, r5
    dt      r7
    bf/s    1b
    add     #20, r6             ! (delay slot) next map
4:  mov.l   @r15+, r9
    mov.l   @r15+, r8
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
9:
    rts
    nop
    .align 2
.Lvertex:
    .long   0xe0000000          ! PVR_CMD_VERTEX
    .size _DCProjectVertices, .-_DCProjectVertices
#endif
