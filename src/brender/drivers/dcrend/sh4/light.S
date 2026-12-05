! SH4 lighting of a group's vertices by one directional light (Dreamcast BRender driver).
! C reference: DCLightVertices in gstored.c
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCLightVertices
! void DCLightVertices(br_uint_32* argb,          r4  (every 32 bytes: pvr_vertex_t)
!                      const br_int_8* normals,   r5  (4 bytes a vertex)
!                      int n,                     r6  (> 0)
!                      const dc_light_k* k)       r7
! k: dir[3], 0, scale rgb[3], ambient rgb[3], 255.0f, alpha bits
!
! fv4 light direction, fr8-fr10 scale, fr12-fr14 ambient, fr15 255, fr7 = 0
    .align 5
    .globl _DCLightVertices
_DCLightVertices:
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    fmov.s  @r7+, fr4
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov.s  @r7+, fr7
    fmov.s  @r7+, fr8
    fmov.s  @r7+, fr9
    fmov.s  @r7+, fr10
    fmov.s  @r7+, fr12
    fmov.s  @r7+, fr13
    fmov.s  @r7+, fr14
    fmov.s  @r7+, fr15
    mov.l   @r7, r7             ! alpha, already in the top byte

    .align 2
1:  mov.b   @r5+, r0
    lds     r0, fpul
    float   fpul, fr0
    mov.b   @r5+, r0
    lds     r0, fpul
    float   fpul, fr1
    mov.b   @r5+, r0
    lds     r0, fpul
    float   fpul, fr2
    add     #1, r5
    fldi0   fr3
    fipr    fv4, fv0            ! fr3 = normal . light
    fldi0   fr0
    fcmp/gt fr3, fr0            ! facing away: no direct light
    bf      2f
    fmov    fr0, fr3
2:  fmov    fr3, fr0
    fmul    fr8, fr0
    fadd    fr12, fr0
    fmov    fr3, fr1
    fmul    fr9, fr1
    fadd    fr13, fr1
    fmul    fr10, fr3
    fadd    fr14, fr3
    fcmp/gt fr15, fr0
    bf      3f
    fmov    fr15, fr0
3:  fcmp/gt fr15, fr1
    bf      4f
    fmov    fr15, fr1
4:  fcmp/gt fr15, fr3
    bf      5f
    fmov    fr15, fr3
5:  ftrc    fr0, fpul
    sts     fpul, r0
    shll8   r0                  ! red
    ftrc    fr1, fpul
    sts     fpul, r1
    or      r1, r0              ! green
    shll8   r0
    ftrc    fr3, fpul
    sts     fpul, r1
    or      r1, r0              ! blue
    or      r7, r0
    mov.l   r0, @r4
    dt      r6
    bf/s    1b
     add    #32, r4

    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    rts
     fmov.s @r15+, fr12
#endif
