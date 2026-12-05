! Collision face rejection (Dreamcast). C reference: DCBoxPickScan in ../finteray.c
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCBoxPickScan
! int DCBoxPickScan(const v11face* faces,       r4  16 bytes: u16 v[3], s16 n[3], float d
!                   int n,                      r5
!                   const fmt_vertex* vertices, r6  20 bytes, position first
!                   const float* box)           r7  cx cy cz radius, min/max per axis
! Returns the index of the first face that passes both tests, or n.
! The distance uses FIPR, as BrVector3Dot does.
    .align 2
    .globl _DCBoxPickScan
    .type _DCBoxPickScan, @function
_DCBoxPickScan:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    fmov.s  fr12, @-r15         ! fr12 is callee-saved
    mov     r7, r8
    fmov.s  @r8+, fr8           ! centre
    fmov.s  @r8+, fr9
    fmov.s  @r8+, fr10
    fmov.s  @r8+, fr11          ! radius
    mov.l   .Lnscale, r0
    lds     r0, fpul
    fsts    fpul, fr12          ! 1 / 16383
    cmp/pl  r5
    bf/s    .Lfound
    mov     #0, r9              ! (delay slot) n <= 0 gives 0
    mov     r5, r9
.Lface:
    mov.w   @r4, r1
    mov     #20, r2
    extu.w  r1, r1
    mul.l   r2, r1
    mov     r4, r3
    add     #6, r3              ! packed normal
    mov.w   @r3+, r2
    sts     macl, r1
    shar    r2
    add     r6, r1              ! vertex 1
    lds     r2, fpul
    float   fpul, fr0
    mov.w   @r3+, r2
    fmov.s  @r1+, fr4
    shar    r2
    lds     r2, fpul
    float   fpul, fr1
    mov.w   @r3+, r2
    fmov.s  @r1+, fr5
    shar    r2
    lds     r2, fpul
    float   fpul, fr2
    fmov.s  @r1, fr6
    add     #-8, r1
    fmul    fr12, fr0
    fmul    fr12, fr1
    fmul    fr12, fr2
    fsub    fr8, fr4            ! vertex 1 - centre
    fsub    fr9, fr5
    fsub    fr10, fr6
    fldi0   fr3
    fldi0   fr7
    fipr    fv4, fv0            ! fr3 = distance to the plane
    fabs    fr3
    fcmp/gt fr11, fr3           ! T: further than the radius
    bt      .Lnext

    mov.w   @(2,r4), r0
    mov     r0, r2
    mov.w   @(4,r4), r0
    mov     r0, r3
    extu.w  r2, r2
    extu.w  r3, r3
    mov     #20, r0
    mul.l   r0, r2
    sts     macl, r2
    mul.l   r0, r3
    sts     macl, r3
    add     r6, r2              ! vertex 2
    add     r6, r3              ! vertex 3
    mov     r7, r8
    add     #16, r8             ! box limits
    mov     #3, r0
.Laxis:
    fmov.s  @r1+, fr0
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr2
    fmov.s  @r8+, fr4           ! minimum
    fmov.s  @r8+, fr5           ! maximum
    fcmp/gt fr0, fr4            ! T: min > v1
    bf      1f
    fcmp/gt fr1, fr4
    bf      1f
    fcmp/gt fr2, fr4
    bt      .Lrejected
1:  fcmp/gt fr5, fr0            ! T: v1 > max
    bf      2f
    fcmp/gt fr5, fr1
    bf      2f
    fcmp/gt fr5, fr2
    bt      .Lrejected
2:  dt      r0
    bf      .Laxis
    bra     .Lfound             ! a candidate
    nop
.Lrejected:
.Lnext:
    dt      r5
    bf/s    .Lface
    add     #16, r4             ! (delay slot) next face
    mov     #0, r5              ! none left
.Lfound:
    cmp/pl  r5
    bt      3f
    mov     #0, r5
3:  mov     r9, r0
    sub     r5, r0
    fmov.s  @r15+, fr12
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
.Lnscale:
    .long   0x38800200          ! 1.0f / 16383.0f
    .size _DCBoxPickScan, .-_DCBoxPickScan
#endif

#ifdef C2_ASM_DCRayPickScan
! int DCRayPickScan(const v11face* faces,   r4
!                   int n,                  r5
!                   const float* ray)       r6  pos xyz, t_near, dir xyz, t_far
! Returns the index of the first face the ray may hit, or n.
    .align 2
    .globl _DCRayPickScan
    .type _DCRayPickScan, @function
_DCRayPickScan:
    fmov.s  fr12, @-r15         ! fr12-fr15 are callee-saved
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    fmov.s  @r6+, fr8           ! position
    fmov.s  @r6+, fr9
    fmov.s  @r6+, fr10
    fmov.s  @r6+, fr14          ! t_near
    fmov.s  @r6+, fr4           ! direction
    fmov.s  @r6+, fr5
    fmov.s  @r6+, fr6
    fmov.s  @r6, fr15           ! t_far
    fldi0   fr7
    mov.l   .Lrscale, r0
    lds     r0, fpul
    fsts    fpul, fr12          ! 1 / 16383
    mov.l   .Lreps, r0
    lds     r0, fpul
    fsts    fpul, fr13          ! 2^-22
    cmp/pl  r5
    bf/s    .Lrfound            ! n <= 0 gives 0
    mov     r5, r7              ! (delay slot)
.Lrface:
    mov     r4, r3
    add     #32, r3
    pref    @r3                 ! two faces ahead
    add     #-26, r3            ! packed normal
    mov.w   @r3+, r2
    shar    r2
    lds     r2, fpul
    float   fpul, fr0
    mov.w   @r3+, r2
    shar    r2
    lds     r2, fpul
    float   fpul, fr1
    mov.w   @r3+, r2
    shar    r2
    lds     r2, fpul
    float   fpul, fr2
    fmul    fr12, fr0
    fmul    fr12, fr1
    fmul    fr12, fr2
    fldi0   fr3
    fipr    fv4, fv0            ! fr3 = normal . direction
    fmov    fr3, fr11           ! kept; fr3 = 0 below, so it adds nothing
    fabs    fr3
    fcmp/gt fr3, fr13           ! T: edge on
    bt      .Lrnext
    fldi0   fr3
    fipr    fv8, fv0            ! fr3 = normal . position
    mov     r4, r3
    add     #12, r3
    fmov.s  @r3, fr0            ! d
    fsub    fr0, fr3
    fdiv    fr11, fr3
    fneg    fr3                 ! t
    fcmp/gt fr3, fr14           ! T: t_near > t
    bt      .Lrnext
    fcmp/gt fr15, fr3           ! T: t > t_far
    bf      .Lrdone
.Lrnext:
    dt      r5
    bf/s    .Lrface
    add     #16, r4             ! (delay slot) next face
.Lrfound:
    mov     r7, r0              ! none left (or n <= 0)
    cmp/pl  r7
    bt      3f
    mov     #0, r0
3:  bra     .Lrout
    nop
.Lrdone:
    mov     r7, r0
    sub     r5, r0
.Lrout:
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    rts
    fmov.s  @r15+, fr12         ! (delay slot)
    .align 2
.Lrscale:
    .long   0x38800200          ! 1.0f / 16383.0f
.Lreps:
    .long   0x34800000          ! 2^-22
    .size _DCRayPickScan, .-_DCRayPickScan
#endif
