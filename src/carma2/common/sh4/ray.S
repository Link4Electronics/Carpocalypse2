! Curved (swept) ray tests (Dreamcast). C references: ../raycast.c, which also
! asserts the struct offsets used here. FP operations keep the order GCC gives
! the C code, so results are bit-identical.
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

    .equ C2_OBJ_ACTOR, 0         ! tPhysics_object.actor
    .equ OBJ_ACTOR_T, 44        ! br_actor.t.t.mat
    .equ OBJ_MAT, 0x8c          ! tPhysics_object.transform_matrix
    .equ OBJ_POS, 0xb0          ! ...its translation row

    .macro FADDR reg, off
    mov     r15, \reg
    add     #\off, \reg
    .endm

#ifdef C2_ASM_FUN_00424990
! int FUN_00424990(p1, p2, p3, p4, @0 p5, p6, p7, p8, p9, p10)
! r8=p1 r9=p2 r10=p3 r11=p4 r12=p7 r13=p9 r14=p10; fr12=t fr13=s fr14=u
    .equ FR, 80
    .equ C1, 0
    .equ C2, 12
    .equ NRM, 24
    .equ TMP, 36
    .equ L0, 48
    .equ L3, 60
    .equ CC, 72
    .equ AB, FR+48-16           ! r15+AB: @(16) p5 p6 p7 p8 p9 p10 @(36)
    .align 2
    .globl _FUN_00424990
    .type _FUN_00424990, @function
_FUN_00424990:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    sts.l   pr, @-r15
    add     #-FR, r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov     r7, r11
    FADDR   r1, AB
    mov.l   @(16,r1), r2        ! p5
    mov.l   @(20,r1), r3        ! p6
    mov.l   @(24,r1), r12       ! p7
    mov.l   @(32,r1), r13       ! p9
    mov.l   @(36,r1), r14       ! p10

    mov     r9, r1
    fmov.s  @r1+, fr9           ! p2
    fmov.s  @r1+, fr10
    fmov.s  @r1, fr11
    mov     r11, r1
    fmov.s  @r1+, fr5           ! p4
    fmov.s  @r1+, fr12
    fmov.s  @r1, fr13
    ! cross1 = (fr8, fr7, fr6)
    fmov    fr13, fr8
    fmul    fr10, fr8
    fneg    fr8
    fmov    fr11, fr0
    fmac    fr0, fr12, fr8
    fmov    fr12, fr6
    fmul    fr9, fr6
    fneg    fr6
    fmov    fr10, fr0
    fmac    fr0, fr5, fr6
    fmov    fr5, fr7
    fmul    fr11, fr7
    fneg    fr7
    fmov    fr13, fr0
    fmac    fr0, fr9, fr7
    mov     r3, r1
    fmov.s  @r1+, fr5           ! p6
    fmov.s  @r1+, fr12
    fmov.s  @r1, fr13
    ! cross2 = (fr3, fr2, fr4)
    fmov    fr13, fr3
    fmul    fr10, fr3
    fneg    fr3
    fmov    fr11, fr0
    fmac    fr0, fr12, fr3
    fmov    fr5, fr2
    fmul    fr11, fr2
    fneg    fr2
    fmov    fr9, fr0
    fmac    fr0, fr13, fr2
    fmov    fr12, fr4
    fmul    fr9, fr4
    fneg    fr4
    fmov    fr10, fr0
    fmac    fr0, fr5, fr4
    FADDR   r1, 24
    fmov.s  fr4, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr3, @-r1
    fmov.s  fr6, @-r1
    fmov.s  fr7, @-r1
    fmov.s  fr8, @-r1

    mov     r2, r1
    fmov.s  @r1+, fr12          ! p5
    fmov.s  @r1+, fr13
    fmov.s  @r1, fr14
    fmov    fr14, fr5           ! a = fr5
    fmul    fr4, fr5
    fmov    fr3, fr0
    fmac    fr0, fr12, fr5
    fmov    fr2, fr0
    fmac    fr0, fr13, fr5
    fmov    fr14, fr1           ! b = fr1
    fmul    fr6, fr1
    fmov    fr8, fr0
    fmac    fr0, fr12, fr1
    fmov    fr7, fr0
    fmac    fr0, fr13, fr1
    mov     r10, r1
    fmov.s  @r1+, fr12          ! p3
    fmov.s  @r1+, fr13
    fmov.s  @r1, fr14
    fmov    fr3, fr0
    fmac    fr0, fr12, fr1
    fmov    fr2, fr0
    fmac    fr0, fr13, fr1
    fmov    fr4, fr0
    fmac    fr0, fr14, fr1
    fmov    fr10, fr15
    fmul    fr7, fr15
    fmov    fr8, fr0
    fmac    fr0, fr9, fr15
    fmov    fr11, fr0
    fmac    fr0, fr6, fr15
    mov     r8, r1
    fmov.s  @r1+, fr0           ! p1.x
    fsub    fr0, fr12           ! diff x
    fmac    fr0, fr3, fr15
    fmov.s  @r1+, fr0           ! p1.y
    fsub    fr0, fr13           ! diff y
    fmac    fr0, fr2, fr15
    fmov.s  @r1, fr0            ! p1.z
    fsub    fr0, fr14           ! diff z
    fmac    fr0, fr4, fr15
    fsub    fr15, fr1           ! b
    fmul    fr7, fr13           ! c = fr12
    fmov    fr6, fr0
    fmac    fr0, fr14, fr13
    fmov    fr8, fr0
    fmac    fr0, fr12, fr13
    fmov    fr13, fr12
    mov     #CC, r0
    fmov.s  fr12, @(r0,r15)

    fldi0   fr0
    fcmp/gt fr5, fr0            ! a < 0
    bf      1f
    fneg    fr5
    fneg    fr1
    fneg    fr12
1:  fmov    fr1, fr13           ! bb
    fmul    fr1, fr13
    fmov    fr5, fr0
    fmul    fr12, fr0
    mova    .L4000, r0
    fmov    fr0, fr15
    fmov.s  @r0+, fr0
    fmul    fr0, fr15           ! cc = c * a * 4
    fmov    fr15, fr14
    fabs    fr14
    fmov.s  @r0, fr0
    fmul    fr0, fr14           ! |cc| * 1000
    fcmp/gt fr13, fr14
    bf      .Llinear

    fsub    fr15, fr13          ! bb - cc
    fldi0   fr0
    fcmp/gt fr13, fr0
    bt      .Lfall_far
    fsqrt   fr13                ! root
    fadd    fr5, fr5            ! 2a
    fmov    fr1, fr12
    fneg    fr12
    fsub    fr13, fr12
    fdiv    fr5, fr12           ! t
    fldi1   fr15
    fcmp/gt fr15, fr12
    bt      .Lfall_far
    fcmp/gt fr0, fr12
    bt      .Lnormal
    fcmp/eq fr0, fr12
    bt      .Lnormal
    fcmp/gt fr12, fr0           ! t < 0: the other root
    bf      .Lfall_far          ! NaN ends in the fallback in C too
    fsub    fr1, fr13
    fmov    fr13, fr12
    fdiv    fr5, fr12
    bra     .Lcheck_t
    nop
.Lfall_far:
    bra     .Lfall
    nop

.Llinear:
    fmov    fr1, fr0
    fabs    fr0
    mova    .Leps, r0           ! r0 only; fr0 holds |b|
    fmov.s  @r0, fr15
    fcmp/gt fr0, fr15           ! |b| <= 1e-7
    bt      .Lfall_far
    fmov    fr12, fr0
    fmul    fr12, fr0           ! c * c
    fmul    fr1, fr13           ! bb * b
    fdiv    fr1, fr12           ! c / b
    fmul    fr5, fr0
    fdiv    fr13, fr0
    mova    .Lfourthirds, r0
    fmov.s  @r0, fr13
    fneg    fr12
    fmac    fr0, fr13, fr12     ! t
    fldi0   fr0
    fcmp/gt fr12, fr0
    bt      2f
    fldi1   fr0
    fcmp/gt fr0, fr12
    bt      2f
    mov.l   .Lsensible, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      .Lcheck_t
2:  fdiv    fr5, fr1            ! t = -(b / a) - t
    fneg    fr1
    fsub    fr12, fr1
    fmov    fr1, fr12
.Lcheck_t:
    fldi0   fr0
    fcmp/gt fr12, fr0
    bt      .Lfall_far
    fldi1   fr0
    fcmp/gt fr0, fr12
    bt      .Lfall_far

.Lnormal:
    fmov    fr3, fr0            ! normal = cross1 + t * cross2
    fmac    fr0, fr12, fr8
    fmov    fr2, fr0
    fmac    fr0, fr12, fr7
    fmov    fr4, fr0
    fmac    fr0, fr12, fr6
    fmov    fr7, fr1
    fmul    fr7, fr1
    fmov    fr6, fr0
    fmac    fr0, fr6, fr1
    fmov    fr8, fr0
    fmac    fr0, fr8, fr1
    mova    .Leps, r0
    fmov.s  @r0, fr0
    fcmp/gt fr1, fr0            ! |normal|^2 < 1e-7
    bt      .Lfall_far
    fmov.s  @r12, fr0
    fcmp/gt fr0, fr12
    bt      .Lmiss_far
    fcmp/eq fr0, fr12
    bf      .Lnearer
.Lmiss_far:
    bra     .Lret
    mov     #0, r0
.Lnearer:
    fmov    fr7, fr1
    fmul    fr7, fr1
    fmov    fr8, fr0
    fmac    fr0, fr8, fr1
    fmov    fr6, fr0
    fmac    fr0, fr6, fr1
    fsqrt   fr1
    mova    .Ltiny, r0
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr1
    bf      3f
    fldi1   fr0
    fdiv    fr1, fr0
    fmul    fr0, fr8
    fmul    fr0, fr6
    bra     4f
    fmul    fr0, fr7            ! (delay slot)
3:  fldi1   fr8
    fldi0   fr7
    fldi0   fr6
4:  FADDR   r1, NRM+12
    fmov.s  fr6, @-r1
    fmov.s  fr7, @-r1
    fmov.s  fr8, @-r1

    mov     r11, r1
    fmov.s  @r1+, fr1           ! L0 = p4 + t * p6
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    FADDR   r1, AB
    mov.l   @(20,r1), r2
    mov.l   @(16,r1), r3
    fmov.s  @r2+, fr13
    fmov.s  @r2+, fr14
    fmov.s  @r2, fr15
    fmov    fr12, fr0
    fmac    fr0, fr13, fr1
    fmac    fr0, fr14, fr2
    fmac    fr0, fr15, fr3
    mov     r10, r1
    fmov.s  @r1+, fr5           ! L3 = p3 + t * p5
    fmov.s  @r1+, fr7
    fmov.s  @r1, fr14
    fmov.s  @r3+, fr6
    fmov.s  @r3+, fr8
    fmov.s  @r3, fr13
    fmac    fr0, fr6, fr5
    fmac    fr0, fr8, fr7
    fmac    fr0, fr13, fr14
    FADDR   r1, L3+12
    fmov.s  fr14, @-r1
    fmov.s  fr7, @-r1
    fmov.s  fr5, @-r1
    fmov.s  fr3, @-r1           ! L0 ends where L3 starts
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1

    fmov    fr11, fr4           ! dot = L0 . p2
    fmul    fr3, fr4
    fmov    fr9, fr0
    fmac    fr0, fr1, fr4
    fmov    fr10, fr0
    fmac    fr0, fr2, fr4
    fmov    fr11, fr6           ! cu = -|p2|^2
    fmul    fr11, fr6
    fmov    fr9, fr0
    fmac    fr0, fr9, fr6
    fmov    fr10, fr0
    fmac    fr0, fr10, fr6
    fneg    fr6
    fmov    fr9, fr8            ! tx
    fmul    fr4, fr8
    fmov    fr1, fr0
    fmac    fr0, fr6, fr8
    fmov    fr10, fr15          ! ty
    fmul    fr4, fr15
    fmov    fr2, fr0
    fmac    fr0, fr6, fr15
    fmul    fr11, fr4           ! tz
    fmov    fr3, fr0
    fmac    fr0, fr6, fr4
    mov     r8, r1
    fmov.s  @r1+, fr6           ! sep = p1 - L3
    fmov.s  @r1+, fr13
    fsub    fr5, fr6
    fsub    fr7, fr13
    fmov.s  @r1, fr7
    fsub    fr14, fr7
    fmul    fr15, fr13          ! s numerator
    fmov    fr7, fr0
    fmac    fr0, fr4, fr13
    fmov    fr8, fr0
    fmac    fr0, fr6, fr13
    fmul    fr2, fr15           ! s denominator
    fmov    fr3, fr0
    fmac    fr0, fr4, fr15
    fmov    fr1, fr0
    fmac    fr0, fr8, fr15
    fdiv    fr15, fr13          ! s
    fldi0   fr1
    fcmp/gt fr1, fr13
    bt      5f
    fcmp/eq fr1, fr13
    bf      .Lfall_mid
5:  fldi1   fr2
    fcmp/gt fr13, fr2
    bt      6f
    fcmp/eq fr13, fr2
    bf      .Lfall_mid

6:  fmov    fr9, fr0            ! axis of the largest p2 component
    fabs    fr0
    fmov    fr10, fr1
    fabs    fr1
    fcmp/gt fr0, fr1
    movt    r1
    shll2   r1
    mov     r1, r0
    fmov.s  @(r0,r9), fr2
    fabs    fr2
    fmov    fr11, fr3
    fabs    fr3
    fcmp/gt fr2, fr3
    bf      7f
    mov     #8, r1
7:  mov     r1, r0
    add     #L0, r0
    fmov.s  @(r0,r15), fr3      ! L0[axis]
    add     #L3-L0, r0
    fmov.s  @(r0,r15), fr14     ! L3[axis]
    fmov    fr13, fr0
    fmac    fr0, fr3, fr14
    mov     r1, r0
    fmov.s  @(r0,r8), fr1
    fsub    fr1, fr14
    fmov.s  @(r0,r9), fr1
    fdiv    fr1, fr14           ! u
    fldi0   fr1
    fcmp/gt fr1, fr14
    bt      8f
    fcmp/eq fr1, fr14
    bf      .Lfall_mid
8:  fldi1   fr2
    fcmp/gt fr14, fr2
    bt      9f
    fcmp/eq fr14, fr2
    bt      9f
.Lfall_mid:
    bra     .Lfall
    nop

9:  mov     #CC, r0
    fmov.s  @(r0,r15), fr0
    fldi0   fr1
    fcmp/gt fr0, fr1            ! c < 0: flip the normal
    bf      10f
    FADDR   r1, NRM
    .set    i, 0
    .rept 3
    fmov.s  @r1, fr1
    fneg    fr1
    fmov.s  fr1, @r1
    add     #4, r1
    .endr
10: tst     r14, r14
    bf      .Lhas_other
    bra     .Lworld
    nop

    .align 2
.L4000:
    .float  4.0
    .float  1000.0
.Leps:
    .long   0x33D6BF95          ! the smallest float >= 1e-7 (double)
.Lfourthirds:
    .long   0x3FAAAAAB
.Ltiny:
    .long   0x34800001          ! 2.384186e-07f
.Lsensible:
    .long   _gSensible_place_collect_active

! p10: the other object takes part
.Lhas_other:
    mov     r12, r4
    add     #44, r4             ! p7 + 11
    FADDR   r5, NRM
    mov     r14, r6
    add     #OBJ_MAT-64, r6
    mov.l   .LApplyV, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    FADDR   r4, TMP
    FADDR   r5, NRM
    mov.l   .Lactor, r0
    mov.l   @(r0,r14), r6       ! p10->actor
    mov.l   .LApplyV, r1
    jsr     @r1
    add     #OBJ_ACTOR_T, r6    ! (delay slot)
    mov     r12, r1
    add     #44, r1
    FADDR   r2, TMP
    fldi1   fr2
    fsub    fr12, fr2           ! f = 1 - t
    fmov.s  @r1+, fr5
    fmul    fr12, fr5
    fmov.s  @r1+, fr1
    fmul    fr12, fr1
    fmov.s  @r1, fr3
    fmul    fr12, fr3
    fmov.s  @r2+, fr0
    fmac    fr0, fr2, fr5       ! x
    fmov.s  @r2+, fr0
    fmac    fr0, fr2, fr1       ! y
    fmov.s  @r2, fr0
    fmac    fr0, fr2, fr3       ! z
    fmov    fr1, fr2
    fmul    fr1, fr2
    fmov    fr3, fr0
    fmac    fr0, fr3, fr2
    fmov    fr5, fr0
    fmac    fr0, fr5, fr2
    fsqrt   fr2
    mova    .Ltiny2, r0
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr2
    bf      11f
    fldi1   fr4
    fdiv    fr2, fr4
    fmul    fr4, fr5
    fmul    fr4, fr1
    bra     12f
    fmul    fr4, fr3            ! (delay slot)
11: fldi1   fr5
    fldi0   fr1
    fldi0   fr3
12: add     #4, r1              ! r1 = p7 + 14
    fmov.s  fr3, @-r1
    fmov.s  fr1, @-r1
    fmov.s  fr5, @-r1           ! p7[11..13]
    ! p7[8..10] = p1 + u * p2, over r1 = p7 + 11
    mov     r8, r2
    mov     r9, r3
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr0
    fmac    fr0, fr14, fr1
    fmov.s  @r2+, fr2
    fmov.s  @r3+, fr0
    fmac    fr0, fr14, fr2
    fmov.s  @r2, fr3
    fmov.s  @r3, fr0
    fmac    fr0, fr14, fr3
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    ! temp = p3 + s * p4
    mov     r10, r2
    mov     r11, r3
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr0
    fmac    fr0, fr13, fr1
    fmov.s  @r2+, fr2
    fmov.s  @r3+, fr0
    fmac    fr0, fr13, fr2
    fmov.s  @r2, fr3
    fmov.s  @r3, fr0
    fmac    fr0, fr13, fr3
    FADDR   r1, TMP+12
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    FADDR   r4, L0
    mov     r1, r5
    mov     r14, r6
    add     #OBJ_MAT-64, r6
    mov.l   .LApplyP, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    FADDR   r1, L0
    mov     r13, r2
    add     #OBJ_POS-128, r2
    add     #64, r2
    add     #64, r2
    fmov.s  @r1+, fr1           ! L3 = L0 - p9 position
    fmov.s  @r2+, fr0
    fsub    fr0, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r2+, fr0
    fsub    fr0, fr2
    fmov.s  @r1, fr3
    fmov.s  @r2, fr0
    fsub    fr0, fr3
    FADDR   r5, L3+12
    fmov.s  fr3, @-r5
    fmov.s  fr2, @-r5
    fmov.s  fr1, @-r5
    mov     r12, r4
    add     #20, r4             ! p7 + 5
    mov     r13, r6
    add     #OBJ_MAT-64, r6
    mov.l   .LTApplyV, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    fmov.s  fr12, @r12          ! p7[0] = t
    bra     .Lret
    mov     #1, r0

    .align 2
.Ltiny2:
    .long   0x34800001          ! 2.384186e-07f
.Lactor:
    .long   C2_OBJ_ACTOR
.LApplyV:
    .long   _BrMatrix34ApplyV
.LApplyP:
    .long   _BrMatrix34ApplyP
.LTApplyV:
    .long   _BrMatrix34TApplyV

! p10 == NULL: the other side is the world
.Lworld:
    mov     r12, r4
    add     #44, r4
    FADDR   r5, NRM
    mov     r13, r6
    add     #OBJ_MAT-64, r6
    mov.l   13f, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    FADDR   r1, NRM             ! p7[14..16] = normal
    mov     r12, r2
    add     #56, r2
    .rept 3
    mov.l   @r1+, r0
    mov.l   r0, @r2
    add     #4, r2
    .endr
    mov     r10, r2             ! temp = p3 + s * p4, L3 = temp - p9 position
    mov     r11, r3
    mov     r13, r1
    add     #OBJ_POS-128, r1
    add     #64, r1
    add     #64, r1
    fmov.s  @r2+, fr3
    fmov.s  @r3+, fr0
    fmac    fr0, fr13, fr3
    fmov.s  @r1+, fr0
    fsub    fr0, fr3
    fmov.s  @r2+, fr2
    fmov.s  @r3+, fr0
    fmac    fr0, fr13, fr2
    fmov.s  @r1+, fr0
    fsub    fr0, fr2
    fmov.s  @r2, fr1
    fmov.s  @r3, fr0
    fmac    fr0, fr13, fr1
    fmov.s  @r1, fr0
    fsub    fr0, fr1
    FADDR   r5, L3+12
    fmov.s  fr1, @-r5
    fmov.s  fr2, @-r5
    fmov.s  fr3, @-r5
    mov     r12, r4
    add     #20, r4
    mov     r13, r6
    add     #OBJ_MAT-64, r6
    mov.l   13f, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    mov     r9, r2              ! p7[8..10] = p1 + u * p2
    fmov.s  @r2+, fr2
    fmul    fr14, fr2
    fmov.s  @r2+, fr1
    fmul    fr14, fr1
    fmov.s  @r2, fr3
    fmul    fr3, fr14
    mov     r8, r3
    fmov.s  @r3+, fr3
    fadd    fr3, fr2
    fmov.s  @r3+, fr3
    fadd    fr3, fr1
    fmov.s  @r3, fr3
    fadd    fr3, fr14
    mov     r12, r1
    add     #44, r1
    fmov.s  fr14, @-r1
    fmov.s  fr1, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr12, @r12          ! p7[0] = t
    bra     .Lret
    mov     #1, r0

    .align 2
13: .long   _BrMatrix34TApplyV

! FUN_00425630(&cross1, &cross2, p1, p2, p3 p4 p5 p6 p7 p8 p9 p10)
.Lfall:
    FADDR   r1, AB
    mov.l   @(36,r1), r0
    mov.l   r0, @-r15           ! p10
    mov.l   @(32,r1), r0
    mov.l   r0, @-r15
    mov.l   @(28,r1), r0
    mov.l   r0, @-r15
    mov.l   @(24,r1), r0
    mov.l   r0, @-r15
    mov.l   @(20,r1), r0
    mov.l   r0, @-r15           ! p6
    mov.l   @(16,r1), r0
    mov.l   r0, @-r15           ! p5
    mov.l   r11, @-r15          ! p4
    mov.l   r10, @-r15          ! p3
    mov     r15, r4
    add     #32+C1, r4
    mov     r15, r5
    add     #32+C2, r5
    mov     r8, r6
    mov.l   14f, r1
    jsr     @r1
    mov     r9, r7              ! (delay slot)
    add     #32, r15

.Lret:
    add     #FR, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

    .align 2
14: .long   _FUN_00425630
    .size _FUN_00424990, .-_FUN_00424990
#endif

#ifdef C2_ASM_FUN_00425630
! int FUN_00425630(p1, p2, p3, p4, @0 p5, p6, p7, p8, p9, p10, p11, p12)
! The straight-line fallback of the swept test. r8=p3 r9=p9 r10=p4 r11=p11
! r12=p12 r13=p1; fr15=u
    .equ F_NRM, 0
    .equ F_PT, 12
    .equ F_WLD, 24
    .equ F_LOC, 36
    .equ F_FR, 48
    .equ F_AB, F_FR+48          ! r15+F_AB: p5 p6 p7 p8 p9 p10 p11 p12

    .align 2
    .globl _FUN_00425630
    .type _FUN_00425630, @function
_FUN_00425630:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    sts.l   pr, @-r15
    add     #-F_FR, r15
    FADDR   r14, F_AB           ! r14 = the stack arguments
    mov     r6, r8
    mov     r7, r10
    mov     r4, r13
    mov.l   @(16,r14), r9
    mov.l   @(24,r14), r11
    mov.l   @(28,r14), r12
    fmov.s  @r9, fr2
    fldi1   fr1
    fcmp/gt fr1, fr2            ! *p9 > 1
    bf      .Lsfail
    mov     r4, r1              ! S = p1 + p2
    fmov.s  @r1+, fr4
    fmov.s  @r5+, fr0
    fadd    fr0, fr4
    fmov.s  @r1+, fr3
    fmov.s  @r5+, fr0
    fadd    fr0, fr3
    fmov.s  @r1, fr2
    fmov.s  @r5, fr0
    fadd    fr0, fr2
    fmov    fr3, fr5
    fmul    fr3, fr5
    fmov    fr4, fr0
    fmac    fr0, fr4, fr5
    fmov    fr2, fr0
    fmac    fr0, fr2, fr5
    fsqrt   fr5                 ! len
    mova    .Lseps, r0
    fmov.s  @r0, fr1
    fcmp/gt fr1, fr5
    bf      .Lsfail
    mov.l   @r14, r2            ! dir = (p5 + p7) - p3
    mov.l   @(8,r14), r3
    mov     r8, r1
    fmov.s  @r2+, fr14
    fmov.s  @r3+, fr0
    fadd    fr0, fr14
    fmov.s  @r1+, fr0
    fsub    fr0, fr14
    fmov.s  @r2+, fr10
    fmov.s  @r3+, fr0
    fadd    fr0, fr10
    fmov.s  @r1+, fr0
    fsub    fr0, fr10
    fmov.s  @r2, fr13
    fmov.s  @r3, fr0
    fadd    fr0, fr13
    fmov.s  @r1, fr0
    fsub    fr0, fr13
    fmov    fr3, fr1
    fmul    fr10, fr1
    fmov    fr4, fr0
    fmac    fr0, fr14, fr1
    fmov    fr2, fr0
    fmac    fr0, fr13, fr1
    fdiv    fr5, fr1
    fabs    fr1
    mova    .Ls002, r0
    fmov.s  @r0, fr6
    fcmp/gt fr1, fr6            ! |S . dir / len| < 0.002
    bt      1f
.Lsfail:
    bra     .Lsret
    mov     #0, r0
1:  fdiv    fr5, fr3            ! normal = (fr4, fr3, fr2)
    fdiv    fr5, fr2
    fdiv    fr5, fr4
    mov.l   @(12,r14), r2       ! rel = p8 + p6
    mov.l   @(4,r14), r1
    fmov.s  @r2+, fr5
    fmov.s  @r1+, fr0
    fadd    fr0, fr5
    fmov.s  @r2+, fr9
    fmov.s  @r1+, fr0
    fadd    fr0, fr9
    fmov.s  @r2, fr8
    fmov.s  @r1, fr0
    fadd    fr0, fr8
    FADDR   r1, F_PT+12
    fmov.s  fr8, @-r1
    fmov.s  fr9, @-r1
    fmov.s  fr5, @-r1           ! rel parked in the point slot
    mov     r10, r1
    fmov.s  @r1+, fr11          ! p4
    fmov.s  @r1+, fr12
    fmov.s  @r1, fr7
    fmov    fr7, fr15           ! cross = (fr15, fr1, fr6)
    fmul    fr3, fr15
    fneg    fr15
    fmov    fr2, fr0
    fmac    fr0, fr12, fr15
    fmov    fr2, fr1
    fmul    fr11, fr1
    fneg    fr1
    fmov    fr7, fr0
    fmac    fr0, fr4, fr1
    fmov    fr12, fr6
    fmul    fr4, fr6
    fneg    fr6
    fmov    fr11, fr0
    fmac    fr0, fr3, fr6
    fmov    fr9, fr5            ! denom = rel . cross
    fmul    fr1, fr5
    FADDR   r1, F_PT
    fmov.s  @r1, fr9            ! rel.x
    fmov    fr15, fr0
    fmac    fr0, fr9, fr5
    mov     #F_PT+8, r0
    fmov.s  @(r0,r15), fr0      ! rel.z
    fmac    fr0, fr6, fr5
    fmov    fr5, fr0
    fabs    fr0
    mova    .Lseps, r0
    fmov.s  @r0, fr8
    fcmp/gt fr8, fr0
    bf      .Lsfail
    fmov    fr10, fr8           ! t = -(cross . dir / denom)
    fmul    fr1, fr8
    fmov    fr15, fr0
    fmac    fr0, fr14, fr8
    fmov    fr6, fr0
    fmac    fr0, fr13, fr8
    fdiv    fr5, fr8
    fneg    fr8
    fldi0   fr1
    fcmp/gt fr8, fr1
    bt      .Lsfail_far
    fldi1   fr5
    fcmp/gt fr5, fr8
    bt      .Lsfail_far
    fmov    fr10, fr1           ! w.y
    mov     #F_PT+4, r0
    fmov.s  @(r0,r15), fr0
    fmac    fr0, fr8, fr1
    fmov    fr13, fr6           ! w.z
    mov     #F_PT+8, r0
    fmov.s  @(r0,r15), fr0
    fmac    fr0, fr8, fr6
    fmul    fr7, fr6            ! u = (w . p4) / |p4|^2
    fmov    fr7, fr15
    fmul    fr7, fr15
    fmov    fr12, fr0
    fmac    fr0, fr1, fr6
    fmov    fr14, fr1
    mov     #F_PT, r0
    fmov.s  @(r0,r15), fr0
    fmac    fr0, fr8, fr1       ! w.x
    fmov    fr11, fr0
    fmac    fr0, fr1, fr6
    fmov    fr12, fr0
    fmac    fr0, fr12, fr15
    fmov    fr11, fr0
    fmac    fr0, fr11, fr15
    fdiv    fr15, fr6
    fmov    fr6, fr15           ! u
    fldi0   fr1
    fcmp/gt fr15, fr1
    bt      .Lsfail_far
    fcmp/gt fr5, fr15
    bf      2f
.Lsfail_far:
    bra     .Lsfail
    nop
2:  fmov.s  fr5, @r9            ! *p9 = 1
    mov.l   @r14, r1            ! on which side of p1 does p5 - p3 lie
    mov     r8, r2
    fmov.s  @r1+, fr9           ! p5
    fmov.s  @r1+, fr7
    fmov.s  @r1, fr5
    fmov.s  @r2+, fr6           ! p3.x
    fmov.s  @r2+, fr0
    fsub    fr0, fr7
    fmov.s  @r2, fr0
    fsub    fr0, fr5
    mov     r13, r1
    add     #4, r1
    fmov.s  @r1+, fr1           ! p1.y
    fmov.s  @r1, fr0            ! p1.z
    fmul    fr0, fr5
    fmov    fr1, fr0
    fmac    fr0, fr7, fr5
    fmov    fr9, fr0
    fsub    fr6, fr0
    fmov.s  @r13, fr7
    fmac    fr0, fr7, fr5
    fldi0   fr1
    fcmp/gt fr5, fr1
    bf      3f
    fneg    fr4
    fneg    fr3
    fneg    fr2
3:  fmul    fr3, fr10           ! dot = dir . normal
    fmov    fr14, fr0
    fmac    fr0, fr4, fr10
    fmov    fr13, fr0
    fmac    fr0, fr2, fr10
    fcmp/gt fr10, fr1
    bf      4f
    fneg    fr4
    fneg    fr3
    fneg    fr2
4:  FADDR   r1, F_NRM+12
    fmov.s  fr2, @-r1
    fmov.s  fr3, @-r1
    fmov.s  fr4, @-r1
    mov.l   @r14, r1            ! p5 + t * p6
    mov.l   @(4,r14), r2
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr0
    fmac    fr0, fr8, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r2+, fr0
    fmac    fr0, fr8, fr2
    fmov.s  @r1, fr3
    fmov.s  @r2, fr0
    fmac    fr0, fr8, fr3
    tst     r12, r12
    bf      .Lsbody
    bra     .Lsworld
    nop
.Lsbody:
    FADDR   r1, F_PT+12
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    FADDR   r4, F_WLD
    mov     r1, r5
    mov     r12, r6
    add     #OBJ_MAT-64, r6
    mov.l   .LsApplyP, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    mov     r11, r2
    add     #OBJ_POS-128, r2
    add     #64, r2
    add     #64, r2
    FADDR   r1, F_WLD
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr0
    fsub    fr0, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r2+, fr0
    fsub    fr0, fr2
    fmov.s  @r1, fr3
    fmov.s  @r2, fr0
    fsub    fr0, fr3
    FADDR   r5, F_LOC+12
    fmov.s  fr3, @-r5
    fmov.s  fr2, @-r5
    fmov.s  fr1, @-r5
    mov     r9, r4
    add     #20, r4
    mov     r11, r6
    add     #OBJ_MAT-64, r6
    mov.l   .LsTApplyV, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    mov     r9, r4
    add     #44, r4
    mov     r15, r5             ! the normal
    mov     r12, r6
    add     #OBJ_MAT-64, r6
    mov.l   .LsApplyV, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    bra     .Lspoint
    nop

    .align 2
.Lseps:
    .long   0x33D6BF95          ! 1e-7
.Ls002:
    .float  0.002
.LsApplyP:
    .long   _BrMatrix34ApplyP
.LsApplyV:
    .long   _BrMatrix34ApplyV
.LsTApplyV:
    .long   _BrMatrix34TApplyV

.Lsworld:
    fabs    fr10
    mova    .Ls001, r0
    fmov.s  @r0, fr0
    fcmp/gt fr10, fr0           ! |dot| < 0.001
    bf      5f
    mov.l   .Ls11, r0
    mov.l   r0, @r9             ! *p9 = 1.1
5:  mov     r11, r2
    add     #OBJ_POS-128, r2
    add     #64, r2
    add     #64, r2
    fmov.s  @r2+, fr0
    fsub    fr0, fr1
    fmov.s  @r2+, fr0
    fsub    fr0, fr2
    fmov.s  @r2, fr0
    fsub    fr0, fr3
    FADDR   r5, F_LOC+12
    fmov.s  fr3, @-r5
    fmov.s  fr2, @-r5
    fmov.s  fr1, @-r5
    mov     r9, r4
    add     #20, r4
    mov     r11, r6
    add     #OBJ_MAT-64, r6
    mov.l   6f, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    mov     r9, r4
    add     #44, r4
    mov     r15, r5
    mov     r11, r6
    add     #OBJ_MAT-64, r6
    mov.l   6f, r1
    jsr     @r1
    add     #64, r6             ! (delay slot)
    mov     r15, r1             ! p9[14..16] = normal
    mov     r9, r2
    add     #56, r2
    .rept 3
    mov.l   @r1+, r0
    mov.l   r0, @r2
    add     #4, r2
    .endr
.Lspoint:
    mov     r8, r2              ! p9[8..10] = p3 + u * p4
    mov     r10, r3
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr0
    fmac    fr0, fr15, fr1
    fmov.s  @r2+, fr2
    fmov.s  @r3+, fr0
    fmac    fr0, fr15, fr2
    fmov.s  @r2, fr3
    fmov.s  @r3, fr0
    fmac    fr0, fr15, fr3
    mov     r9, r1
    add     #44, r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    mov     #1, r0
.Lsret:
    add     #F_FR, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

    .align 2
.Ls001:
    .float  0.001
.Ls11:
    .long   0x3F8CCCCD
6:  .long   _BrMatrix34TApplyV
    .size _FUN_00425630, .-_FUN_00425630
#endif

! int PickBoundsTestRay(br_bounds* b, br_vector3* rp, br_vector3* rd,
!     float t_near (fr4), float t_far (fr5), float* new_near, @0 float* new_far)
! Slab test. The finteray version is the same test with the direction negated
! (1 / -d == -1 / d exactly).
    .macro BOUNDSTEST name, sign
    .align 5
    .globl _\name
    .type _\name, @function
_\name:
    mova    5f, r0
    fmov.s  @r0+, fr6           ! 2^-22
    fmov.s  @r0+, fr7           ! BR_SCALAR_MAX
    fmov.s  @r0, fr8            ! BR_SCALAR_MIN
    fldi1   fr9
    .if \sign < 0
    fneg    fr9
    .endif
    fmov    fr6, fr11
    fneg    fr11
    mov     #3, r2
    mov     r4, r1
    add     #12, r1             ! b->max
1:  fmov.s  @r6+, fr0
    fmul    fr9, fr0            ! d
    fmov.s  @r5+, fr1           ! p
    fmov.s  @r1+, fr2           ! max
    fcmp/gt fr6, fr0
    bf/s    3f
    fmov.s  @r4+, fr3           ! (delay slot) min
    fldi1   fr10
    fdiv    fr0, fr10
    fmov    fr1, fr0
    fsub    fr2, fr0
    fmul    fr10, fr0           ! (p - max) / d bounds the near side
    fsub    fr3, fr1
    fcmp/gt fr7, fr0
    bf/s    11f
    fmul    fr10, fr1           ! (delay slot) (p - min) / d the far side
    bra     12f
    fmov    fr7, fr4
11: fcmp/gt fr4, fr0
    bf      12f
    fmov    fr0, fr4
12: fcmp/gt fr1, fr8
    bf      13f
    bra     4f
    fmov    fr8, fr5
13: fcmp/gt fr1, fr5
    bf      4f
    bra     4f
    fmov    fr1, fr5
3:  fcmp/gt fr0, fr11           ! d < -2^-22
    bf      35f
    fldi1   fr10
    fdiv    fr0, fr10
    fmov    fr1, fr0
    fsub    fr2, fr0
    fmul    fr10, fr0           ! (p - max) / d bounds the far side
    fsub    fr3, fr1
    fcmp/gt fr0, fr8
    bf/s    31f
    fmul    fr10, fr1           ! (delay slot) (p - min) / d the near side
    bra     32f
    fmov    fr8, fr5
31: fcmp/gt fr0, fr5
    bf      32f
    fmov    fr0, fr5
32: fcmp/gt fr7, fr1
    bf      33f
    bra     4f
    fmov    fr7, fr4
33: fcmp/gt fr4, fr1
    bf      4f
    bra     4f
    fmov    fr1, fr4
35: fcmp/gt fr2, fr1            ! parallel: outside the slab?
    bt      6f
    fcmp/gt fr1, fr3
    bt      6f
4:  dt      r2
    bf      1b
    fcmp/gt fr4, fr5            ! near <= far
    bt      7f
    fcmp/eq fr4, fr5
    bf      6f
7:  fmov.s  fr4, @r7
    mov.l   @r15, r1
    mov     #1, r0
    rts
    fmov.s  fr5, @r1
6:  rts
    mov     #0, r0
    .align 2
5:  .long   0x34800001          ! 2.384186e-07f
    .long   0x7F7FFFFF
    .long   0xFF7FFFFF
    .size _\name, .-_\name
    .endm

#ifdef C2_ASM_PickBoundsTestRay__raycast
    BOUNDSTEST PickBoundsTestRay__raycast, 1
#endif
#ifdef C2_ASM_PickBoundsTestRay__finteray
    BOUNDSTEST PickBoundsTestRay__finteray, -1
#endif

#ifdef C2_ASM_FUN_00423320
! int FUN_00423320(tPhysics_object* car, tPhysics_shape* part, br_matrix34* m)
! Marks (flags bit 7) the car faces the part cannot touch; returns how many are
! left. The C code ends with a per-axis loop that only sets bit 7 and then
! clears it unconditionally (as the retail exe does): it has no effect, so it
! is not executed here.
! r8=face r9=left r10=count r11=part+28; fr4..6=v0 fr7..9=normal
! fr12..14=box corner in world space, fr15=0.005
    .align 5
    .globl _FUN_00423320
    .type _FUN_00423320, @function
_FUN_00423320:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    sts.l   pr, @-r15
    add     #-48, r15           ! @0 extents[9], @36 centre offset
    mov     r4, r12             ! car
    mov     r5, r11
    add     #28, r11            ! transformed bounds
    mov     r5, r13
    add     #4, r13             ! original bounds
    mov     r11, r4
    mov.l   8f, r1
    jsr     @r1
    mov     r13, r5             ! (delay slot) r6 is still the matrix
    mov     r13, r1             ! orig.min
    mov     r11, r2             ! trans.min
    mov     r13, r3
    add     #12, r3             ! orig.max
    mov     r11, r4
    add     #12, r4             ! trans.max
    mov     #3, r5
1:  fmov.s  @r1+, fr1
    fmov.s  @r2, fr2
    fcmp/gt fr1, fr2
    bf      11f
    fmov.s  fr1, @r2
11: fmov.s  @r4, fr2
    fmov.s  @r3+, fr1
    fcmp/gt fr2, fr1
    bf      12f
    fmov.s  fr1, @r4
12: add     #4, r2
    dt      r5
    bf/s    1b
    add     #4, r4              ! (delay slot)

    mov.l   @r12, r13           ! actor
    add     #44, r13            ! its matrix
    mov     r15, r4
    add     #36, r4
    mov     r11, r5
    mov.l   9f, r1
    jsr     @r1
    mov     r13, r6

    mov     r11, r1             ! min
    mov     r11, r2
    add     #12, r2             ! max
    mov     r13, r3             ! matrix rows
    mov     r15, r4             ! extents
    mov     #3, r5
2:  fmov.s  @r1+, fr2
    fmov.s  @r2+, fr1
    fsub    fr2, fr1
    fmov.s  @r3+, fr3
    fmul    fr1, fr3
    fmov.s  fr3, @r4
    add     #4, r4
    fmov.s  @r3+, fr3
    fmul    fr1, fr3
    fmov.s  fr3, @r4
    add     #4, r4
    fmov.s  @r3+, fr3
    fmul    fr3, fr1
    fmov.s  fr1, @r4
    dt      r5
    bf/s    2b
    add     #4, r4              ! (delay slot)

    ! centre offset + actor translation (r3 = matrix row 3)
    fmov.s  @r3+, fr12
    fmov.s  @r3+, fr13
    fmov.s  @r3, fr14
    mov     r15, r1
    add     #36, r1
    fmov.s  @r1+, fr0
    fadd    fr0, fr12
    fmov.s  @r1+, fr0
    fadd    fr0, fr13
    fmov.s  @r1, fr0
    fadd    fr0, fr14
    mova    7f, r0
    fmov.s  @r0, fr15           ! 0.005

    mov.w   6f, r1
    add     r12, r1
    mov.w   @r1+, r0            ! box_face_start
    extu.w  r0, r2
    mov.w   @r1, r0             ! box_face_end
    extu.w  r0, r9
    mov     #0, r10
    cmp/hi  r2, r9
    bf      5f
    sub     r2, r9
    mov     #80, r0
    mul.l   r0, r2
    mov.l   10f, r8
    sts     macl, r0
    add     r0, r8

3:  mov     r8, r1
    add     #4, r1
    fmov.s  @r1+, fr4           ! v0
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    add     #40, r1             ! v0.z is at 12, the normal at 52
    fmov.s  @r1+, fr7           ! normal
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr9
    fmov    fr14, fr2
    fsub    fr6, fr2
    fmov    fr13, fr0
    fsub    fr5, fr0
    fmul    fr9, fr2
    fmac    fr0, fr8, fr2
    fmov    fr12, fr1
    fsub    fr4, fr1
    fmov    fr7, fr0
    fmac    fr0, fr1, fr2       ! plane distance: the minimum
    fmov    fr2, fr3            ! and the maximum
    mov     r15, r2
    mov     #3, r3
4:  fmov.s  @r2+, fr10
    fmov.s  @r2+, fr1
    fmov.s  @r2+, fr11
    fmul    fr8, fr1
    fmov    fr9, fr0
    fmac    fr0, fr11, fr1
    fmov    fr7, fr0
    fmac    fr0, fr10, fr1
    fldi0   fr0
    fcmp/gt fr0, fr1
    bt      41f
    fcmp/eq fr0, fr1
    bt      41f
    bra     42f
    fadd    fr1, fr2
41: fadd    fr1, fr3
42: dt      r3
    bf      4b
    fcmp/gt fr15, fr3           ! wholly in front?
    bf      43f
    fcmp/gt fr15, fr2
    bt      46f
    bra     44f
    nop
43: fmov    fr15, fr0           ! wholly behind?
    fneg    fr0
    fcmp/gt fr3, fr0
    bf      44f
    fcmp/gt fr2, fr0
    bt      46f
44: mov.l   @r8, r1             ! material->identifier
    mov.l   @(4,r1), r1
    mov.b   @r1, r0
    cmp/eq  #33, r0             ! '!'
    bt      46f
    cmp/eq  #62, r0             ! '>'
    bt      46f
    mov     r8, r2
    add     #64, r2
    mov.w   65f, r1             ! ~0x80
    mov.l   @r2, r0
    and     r1, r0
    mov.l   r0, @r2
    bra     47f
    add     #1, r10
46: mov     r8, r2
    add     #64, r2
    mov.l   @r2, r0
    or      #128, r0
    mov.l   r0, @r2
47: dt      r9
    bf/s    3b
    add     #80, r8             ! (delay slot)

5:  mov     r10, r0
    add     #48, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
6:  .word   0x174
65: .word   0xff7f
    .align 2
7:  .long   0x3BA3D70A          ! 0.005f
8:  .long   _GetNewBoundingBox
9:  .long   _BrMatrix34ApplyV
10: .long   _gFace_list__car
    .size _FUN_00423320, .-_FUN_00423320
#endif

#ifdef C2_ASM_FUN_00423ed0
! int FUN_00423ed0(obj, shape, slot, count, @0 max, @4 shape_data, @8 scratch)
! Casts a ray from every free point of the part to where it is going.
! r8=obj r9=slot r10=count r11=shape_data r12=index r13=point r14=face
    .equ D_OUT, 0               ! 20 bytes of outgoing arguments
    .equ D_DIR, 20
    .equ D_HN, 32
    .equ D_T, 44
    .equ D_HP, 48
    .equ D_WN, 60
    .equ D_REL, 72
    .equ D_FR, 84
    .align 5
    .globl _FUN_00423ed0
    .type _FUN_00423ed0, @function
_FUN_00423ed0:
    mov.l   @r15, r1            ! max
    mov     #4, r2
    cmp/ge  r2, r1
    bt      1f
    rts
    mov     #0, r0
1:  mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    mov     r4, r8
    mov     r6, r9
    mov     r7, r10
    mov.l   @(36,r15), r11      ! shape_data (8 saved words + 4)
    add     #-D_FR, r15
    mov.l   90f, r1
    mov     #0, r2
    mov.l   r2, @r1             ! gINT_00679434
    mov     #0, r12
    bra     8f
    mov     r11, r13

2:  mov     r12, r0
    shll2   r0
    mov.w   80f, r1             ! 0x600
    add     r11, r1
    mov.l   @(r0,r1), r2        ! point_flags[i]
    tst     r2, r2
    bt      21f
    bra     7f
    nop
21: mov     r13, r1
    fmov.s  @r1+, fr1
    fmov.s  @r1+, fr3
    fmov.s  @r1, fr6
    mov.w   81f, r1             ! 768: points[64 + i]
    add     r13, r1
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr4
    fsub    fr1, fr5            ! d = (fr5, fr2, fr4)
    fsub    fr3, fr2
    fsub    fr6, fr4
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmov    fr5, fr0
    fmac    fr0, fr5, fr1
    fmov    fr4, fr0
    fmac    fr0, fr4, fr1
    fsqrt   fr1                 ! length
    mova    91f, r0
    fmov.s  @r0+, fr7           ! 2.384186e-07
    fmov.s  @r0, fr8            ! 0.0010434783
    fcmp/gt fr1, fr7
    bt      3f
    fcmp/eq fr1, fr7
    bt      3f
    fldi1   fr3
    fdiv    fr1, fr3            ! 1 / length
    fmov    fr5, fr6
    fmov    fr2, fr7
    fmov    fr4, fr1
    fmul    fr3, fr6
    fmul    fr3, fr7
    fmul    fr3, fr1
    fmul    fr8, fr6
    fmul    fr8, fr7
    fmul    fr8, fr1
    bra     4f
    nop
3:  fmov    fr8, fr6
    fldi0   fr1
    fldi0   fr7
4:  fmov    fr5, fr3
    fadd    fr6, fr3
    fadd    fr4, fr1
    fadd    fr7, fr2
    mov     r15, r1
    add     #D_DIR+12, r1
    fmov.s  fr1, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr3, @-r1

    mov     r15, r2             ! RayCastThruFaceList(point, dir, normal, t,
    add     #D_HP, r2           !     hit position, faces, count)
    mov.l   r2, @r15
    mov.w   82f, r3             ! 0x174
    add     r8, r3
    mov.w   @r3+, r0
    extu.w  r0, r2
    mov.w   @r3, r0
    extu.w  r0, r0
    sub     r2, r0
    mov.l   r0, @(8,r15)
    mov     #80, r0
    mul.l   r0, r2
    mov.l   92f, r1
    sts     macl, r0
    add     r1, r0
    mov.l   r0, @(4,r15)
    mov     r13, r4
    mov     r15, r5
    add     #D_DIR, r5
    mov     r15, r6
    add     #D_HN, r6
    mov     r15, r7
    mov.l   93f, r1
    jsr     @r1
    add     #D_T, r7            ! (delay slot)
    tst     r0, r0
    bf      5f
    bra     7f
    nop
5:  mov     r0, r14

    mov     r15, r4
    add     #D_WN, r4
    mov     r15, r5
    add     #D_HN, r5
    mov.w   83f, r6             ! 0x8c
    mov.l   94f, r1
    jsr     @r1
    add     r8, r6              ! (delay slot)

    mov     #D_WN+4, r0
    fmov.s  @(r0,r15), fr1
    mov     #D_DIR+4, r0
    fmov.s  @(r0,r15), fr2
    fmul    fr2, fr1
    mov     #D_WN, r0
    fmov.s  @(r0,r15), fr0
    mov     #D_DIR, r0
    fmov.s  @(r0,r15), fr2
    fmac    fr0, fr2, fr1
    mov     #D_WN+8, r0
    fmov.s  @(r0,r15), fr0
    mov     #D_DIR+8, r0
    fmov.s  @(r0,r15), fr2
    fmac    fr0, fr2, fr1       ! normal . direction
    flds    fr1, fpul
    sts     fpul, r2
    mov.l   r2, @-r15           ! kept across the call below
    mov.w   84f, r1             ! 0xb0: the object's translation
    add     r8, r1
    mov     r13, r2
    mov     r15, r3
    add     #D_REL+4, r3
    .rept 3
    fmov.s  @r2+, fr1
    fmov.s  @r1+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    .endr
    mov     r15, r4
    add     #D_HP+4, r4
    mov     r15, r5
    add     #D_REL+4, r5
    mov.w   83f, r6
    mov.l   94f, r1
    jsr     @r1
    add     r8, r6              ! (delay slot)
    mov.l   @r15+, r7           ! the dot product, passed as raw bits

    mov.l   r10, @r15           ! FUN_00422fe0(slot, pos, t, normal, dot,
    mov.l   r8, @(4,r15)        !     count, obj, 1, face, NULL)
    mov     #1, r0
    mov.l   r0, @(8,r15)
    mov.l   r14, @(12,r15)
    mov     #0, r0
    mov.l   r0, @(16,r15)
    mov     #D_T, r0
    fmov.s  @(r0,r15), fr4
    mov     r9, r4
    mov     r15, r5
    add     #D_HP, r5
    mov     r15, r6
    mov.l   95f, r1
    jsr     @r1
    add     #D_WN, r6           ! (delay slot)
    mov     r0, r10

7:  add     #1, r12
    add     #12, r13
8:  mov.w   85f, r1             ! 0x700
    add     r11, r1
    mov.w   @r1, r0
    extu.w  r0, r0
    cmp/ge  r0, r12
    bt      9f
    bra     2b
    nop
9:  mov     r10, r0
    mov     #4, r1
    cmp/gt  r1, r0
    bf      10f
    mov     #4, r0
10: add     #D_FR, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
80: .word   0x600
81: .word   768
82: .word   0x174
83: .word   0x8c
84: .word   0xb0
85: .word   0x700
    .align 2
90: .long   _gINT_00679434
91: .long   0x34800001          ! 2.384186e-07f
    .long   0x3A88C552          ! 0.0010434783f
92: .long   _gFace_list__car
93: .long   _RayCastThruFaceList
94: .long   _BrMatrix34TApplyV
95: .long   _FUN_00422fe0
    .size _FUN_00423ed0, .-_FUN_00423ed0
#endif

#ifdef C2_ASM_FUN_00424140
! int FUN_00424140(obj, bounds_shape, ray_shape, count, @0, @4 data, @8)
! Every edge of every face the filter left is tested against the part.
! r8=face r9=index r10=obj r11=ray_shape r12=count r13=obj+0x174 r14=shape
    .align 5
    .globl _FUN_00424140
    .type _FUN_00424140, @function
_FUN_00424140:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    mov     r4, r10
    mov     r5, r14
    mov     r6, r11
    mov     r7, r12
    add     #-28, r15           ! @0..12 arguments, @16 translation
    mov.l   90f, r1
    mov     #0, r2
    mov.l   r2, @r1             ! gCollision_face_mask
    mov.l   @r4, r5             ! actor
    mov     r15, r4
    add     #16, r4
    mov     r5, r6
    add     #80, r5
    mov.l   91f, r1
    jsr     @r1
    add     #44, r6             ! (delay slot)
    mov     r15, r1
    add     #16, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    mov     r14, r1
    add     #28, r1
    .rept 2
    fmov.s  @r1, fr1
    fadd    fr4, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fadd    fr5, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fadd    fr6, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    .endr
    mov.w   80f, r13
    add     r10, r13
    mov.w   @r13, r0
    extu.w  r0, r9
    mov     #80, r0
    mul.l   r0, r9
    mov.l   92f, r1
    sts     macl, r8
    bra     7f
    add     r1, r8              ! (delay slot)

    ! one edge: v[\a] to v[\b], skipped when flags has \bit
    .macro EDGE bit, a, b
    mov     r8, r1
    add     #64, r1
    mov.l   @r1, r0
    tst     #\bit, r0
    bf      9f
    mov.l   r11, @r15           ! ray_shape
    mov.l   r12, @(4,r15)       ! count
    mov.l   r8, @(8,r15)        ! face
    mov     #64, r0
    mov.l   @(r0,r15), r0
    mov.l   r0, @(12,r15)       ! polyhedron data
    mov     r8, r4
    add     #4+12*\a, r4
    mov     r8, r5
    add     #4+12*\b, r5
    mov     r10, r6
    mov.l   93f, r1
    jsr     @r1
    mov     r14, r7             ! (delay slot)
    mov     r0, r12
9:
    .endm

2:  mov     r8, r1
    add     #64, r1
    mov.l   @r1, r0
    tst     #128, r0
    bt      3f
    bra     6f
    nop
3:  EDGE    1, 0, 1
    EDGE    2, 1, 2
    EDGE    4, 2, 0
6:  add     #1, r9
    add     #80, r8
7:  mov     r13, r1
    add     #2, r1
    mov.w   @r1, r0
    extu.w  r0, r0
    cmp/gt  r9, r0
    bf      8f
    bra     2b
    nop
8:  mov     r12, r0
    add     #28, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
80: .word   0x174
    .align 2
90: .long   _gCollision_face_mask__raycast
91: .long   _BrMatrix34TApplyV
92: .long   _gFace_list__car
93: .long   _FUN_00424270
    .size _FUN_00424140, .-_FUN_00424140
#endif

#ifdef C2_ASM_FUN_00424270
! int FUN_00424270(start, end, obj, shape, @0 slot, @4 count, @8 face, @12 data)
! One face edge against one part. Most calls leave through the first loop (the
! edge is outside the part's box on some axis), which needs no stack frame.
! The C code starts both "endpoint inside" flags at 1 and only ORs into them
! (as the retail exe does), so both endpoint casts always run: the flags are
! not kept here.
! r8=pfx r9=start r10=end r11=obj r12=count r13=data r14=edge index
    .equ E_SHAPE, 24
    .equ E_SLOT, 28
    .equ E_FACE, 32
    .equ E_REC, 36
    .equ E_PFX, 40
    .equ E_FR, 532
    .equ E_IN, E_FR + 32

    ! \reg = &pfx_frame[\i]
    .macro PFX reg, i
    mov     r8, \reg
    .set    .Lrest, \i * 4
    .rept 3
    .if .Lrest > 124
    add     #124, \reg
    .set    .Lrest, .Lrest - 124
    .elseif .Lrest > 0
    add     #.Lrest, \reg
    .set    .Lrest, 0
    .endif
    .endr
    .endm
    ! pfx_frame[\i .. \i+2] = *\src - *(\base + \off)
    .macro DIFF i, src, base, off
    mov     \src, r1
    .if \off > 127
    mov     #\off-256, r2
    extu.b  r2, r2
    .else
    mov     #\off, r2
    .endif
    add     \base, r2
    PFX     r3, \i
    .rept 3
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    .endr
    .endm
    ! BrMatrix34TApplyV(&pfx[\out], &pfx[\in], \mat)
    .macro TAPPLY out, in, base, off
    PFX     r4, \out
    PFX     r5, \in
    .if \off > 127
    mov     #\off-256, r6
    extu.b  r6, r6
    .else
    mov     #\off, r6
    .endif
    mov.l   94f, r1
    jsr     @r1
    add     \base, r6           ! (delay slot)
    .endm

    .align 5
    .globl _FUN_00424270
    .type _FUN_00424270, @function
_FUN_00424270:
    mov     r4, r1
    fmov.s  @r1+, fr4           ! start
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    mov     r5, r1
    fmov.s  @r1+, fr7           ! end
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr9
    mova    89f, r0
    fmov.s  @r0, fr10           ! 0.005
    mov.l   @r6, r1
    add     #44, r1             ! the actor matrix
    mov     r7, r2
    add     #28, r2             ! part box min
    mov     r7, r3
    add     #40, r3             ! part box max
    mov     #3, r0
1:  fmov.s  @r1+, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr3
    fmov    fr6, fr11           ! start along this axis
    fmul    fr3, fr11
    fmov    fr5, fr0
    fmac    fr0, fr2, fr11
    fmov    fr1, fr0
    fmac    fr0, fr4, fr11
    fmul    fr9, fr3            ! end along this axis
    fmov    fr2, fr0
    fmac    fr0, fr8, fr3
    fmov    fr1, fr0
    fmac    fr0, fr7, fr3
    fmov.s  @r2+, fr1
    fsub    fr10, fr1
    fcmp/gt fr11, fr1
    bf      11f
    fcmp/gt fr3, fr1
    bt      2f
11: fmov.s  @r3+, fr2
    fadd    fr10, fr2
    fcmp/gt fr2, fr11
    bf      12f
    fcmp/gt fr2, fr3
    bt      2f
12: dt      r0
    bf      1b
    bra     3f
    nop
2:  rts
    mov.l   @(4,r15), r0
    .align 2
89: .long   0x3BA3D70A          ! 0.005f

3:  mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    mov.w   80f, r1             ! frame
    sub     r1, r15
    mov     r4, r9
    mov     r5, r10
    mov     r6, r11
    mov.l   r7, @(E_SHAPE,r15)
    mov.w   81f, r1             ! incoming arguments
    add     r15, r1
    mov.l   @r1+, r2
    mov.l   r2, @(E_SLOT,r15)
    mov.l   @r1+, r12
    mov.l   @r1+, r2
    mov.l   r2, @(E_FACE,r15)
    mov.l   @r1, r13
    mov     r15, r8
    add     #E_PFX, r8
    mov.w   82f, r0             ! 0xed
    mov.b   @(r0,r11), r0
    tst     r0, r0
    bt      4f
    bra     6f
    nop

    ! the two endpoints against the part's spheres
4:  DIFF    10, r9, r11, 0xb0
    TAPPLY  29, 10, r11, 0x8c
    mov.l   @r11, r14
    DIFF    4, r9, r14, 0x50
    TAPPLY  32, 4, r14, 44
    PFX     r1, 26
    mov.l   r1, @r15
    mov.l   r8, @(4,r15)
    PFX     r4, 29
    PFX     r5, 32
    mov.l   @(E_SHAPE,r15), r6
    mov.l   95f, r1
    PFX     r7, 20
    jsr     @r1
    nop
    cmp/pl  r0
    bf      5f
    mov     #64, r1
    cmp/gt  r1, r0
    bf      41f
    mov.l   90f, r1
    mov.l   r1, @r8             ! 1.1
41: mov.l   r12, @r15
    mov.l   r11, @(4,r15)
    mov     #2, r1
    mov.l   r1, @(8,r15)
    mov.l   @(E_FACE,r15), r1
    mov.l   r1, @(12,r15)
    mov     #0, r7
    mov.l   r7, @(16,r15)
    fmov.s  @r8, fr4
    mov.l   @(E_SLOT,r15), r4
    PFX     r5, 20
    PFX     r6, 26
    mov.l   96f, r1
    jsr     @r1
    nop
    mov     r0, r12

5:  DIFF    4, r10, r11, 0xb0
    TAPPLY  26, 4, r11, 0x8c
    mov.l   @r11, r14
    DIFF    10, r10, r14, 0x50
    TAPPLY  20, 10, r14, 44
    PFX     r1, 29
    mov.l   r1, @r15
    mov.l   r8, @(4,r15)
    PFX     r4, 26
    PFX     r5, 20
    mov.l   @(E_SHAPE,r15), r6
    mov.l   95f, r1
    PFX     r7, 32
    jsr     @r1
    nop
    cmp/pl  r0
    bf      6f
    mov     #64, r1
    cmp/gt  r1, r0
    bf      51f
    mov.l   90f, r1
    mov.l   r1, @r8
51: mov.l   r12, @r15
    mov.l   r11, @(4,r15)
    mov     #2, r1
    mov.l   r1, @(8,r15)
    mov.l   @(E_FACE,r15), r1
    mov.l   r1, @(12,r15)
    mov     #0, r7
    mov.l   r7, @(16,r15)
    fmov.s  @r8, fr4
    mov.l   @(E_SLOT,r15), r4
    PFX     r5, 32
    mov.l   96f, r1
    PFX     r6, 29
    jsr     @r1
    nop
    mov     r0, r12
    bra     6f
    nop
    .align 2
90: .long   0x3F8CCCCD          ! 1.1f
94: .long   _BrMatrix34TApplyV
95: .long   _ShapeRayCastWithSphere
96: .long   _FUN_00422fe0
80: .word   E_FR
81: .word   E_IN
82: .word   0xed

    ! the face edge against the surface every part edge sweeps
6:  PFX     r1, 23              ! direction = end - start
    mov     r9, r2
    mov     r10, r3
    .rept 3
    fmov.s  @r3+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    .endr
    mov.l   @(E_FACE,r15), r2
    PFX     r1, 44
    mov.l   r2, @r1
    PFX     r1, 68
    mov.l   r2, @r1
    mov.l   88f, r2             ! 2.0
    PFX     r1, 41
    mov.l   r2, @r1
    PFX     r1, 65
    mov.l   r2, @r1
    mov     #-1, r2
    mov.l   r2, @(4,r8)         ! hit edge
    fldi0   fr1
    fmov.s  fr1, @r8
    mov     #0, r14
    mov.l   r14, @(E_REC,r15)
    bra     69f
    nop

    ! r1 = &points[byte], r2 = &points[byte]
61: mov.w   83f, r0             ! 0x704
    mov.l   @(r0,r13), r2
    mov     r14, r1
    add     r1, r1
    add     r2, r1
    mov.b   @r1+, r2
    extu.b  r2, r2
    mov.b   @r1, r3
    extu.b  r3, r3
    mov     #12, r0
    mul.l   r0, r2
    sts     macl, r2
    mul.l   r0, r3
    sts     macl, r3
    add     r13, r2             ! point a
    add     r13, r3             ! point b
    mov.w   84f, r4             ! 768
    add     r2, r4              ! moved a
    mov.w   84f, r5
    add     r3, r5              ! moved b
    mov     r2, r6              ! point a, kept for the call
    PFX     r1, 17              ! moved a - a
    .rept 3
    fmov.s  @r4+, fr1
    fmov.s  @r6+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    .endr
    mov     r2, r6
    PFX     r1, 13              ! b - a
    .rept 3
    fmov.s  @r3+, fr1
    fmov.s  @r6+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    .endr
    add     #-12, r4
    PFX     r1, 7               ! (moved b - moved a) - (b - a)
    PFX     r3, 13
    .rept 3
    fmov.s  @r5+, fr1
    fmov.s  @r4+, fr2
    fsub    fr2, fr1
    fmov.s  @r3+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    .endr
    mov     r2, r6              ! p3 = point a
    PFX     r1, 17
    mov.l   r1, @r15
    PFX     r1, 7
    mov.l   r1, @(4,r15)
    mov.l   @(E_REC,r15), r2    ! record 0 or 1
    PFX     r1, 41
    tst     r2, r2
    bt      62f
    add     #96, r1
62: mov.l   r1, @(8,r15)
    mov.l   r12, @(12,r15)
    mov.l   r11, @(16,r15)
    mov     #0, r1
    mov.l   r1, @(20,r15)
    mov     r9, r4
    PFX     r5, 23
    mov.l   97f, r1
    PFX     r7, 13
    jsr     @r1
    nop
    tst     r0, r0
    bt      68f
    fmov.s  @r8, fr1
    mov     #4, r0
    fmov.s  fr1, @(r0,r8)       ! hit edge
    mov.l   @(E_REC,r15), r2
    PFX     r1, 41              ! this record
    PFX     r3, 65              ! the other one
    tst     r2, r2
    bt      63f
    mov     r1, r4
    mov     r3, r1
    mov     r4, r3
63: fmov.s  @r1, fr2
    fmov.s  @r3, fr3
    fcmp/gt fr2, fr3            ! this hit is earlier: keep it
    bf      68f
    mov     #1, r1
    xor     r1, r2
    mov.l   r2, @(E_REC,r15)
68: add     #1, r14
    lds     r14, fpul
    float   fpul, fr1
    fmov.s  fr1, @r8
69: mov.w   85f, r0             ! 0x702
    mov.w   @(r0,r13), r1
    extu.w  r1, r1
    cmp/ge  r1, r14
    bt      7f
    bra     61b
    nop
    .align 2
97: .long   _FUN_00424990
88: .long   0x40000000          ! 2.0f
83: .word   0x704
84: .word   768
85: .word   0x702

7:  PFX     r1, 41
    fmov.s  @r1, fr4            ! first record's time
    mova    91f, r0
    fmov.s  @r0, fr1            ! 2.0
    fcmp/gt fr1, fr4
    bt      71f
    fcmp/eq fr1, fr4
    bf      72f
71: bra     99f
    nop
72: mov.l   @(E_FACE,r15), r1
    add     #56, r1
    fmov.s  @r1, fr1            ! face normal y
    PFX     r2, 56
    fmov.s  @r2, fr2
    fmul    fr2, fr1
    add     #-4, r1
    fmov.s  @r1, fr0
    add     #-4, r2
    fmov.s  @r2, fr2
    fmac    fr0, fr2, fr1
    add     #8, r1
    fmov.s  @r1, fr0
    add     #8, r2
    fmov.s  @r2, fr2
    fmac    fr0, fr2, fr1
    fldi0   fr2
    fcmp/gt fr1, fr2
    bf      74f
    DIFF    4, r9, r11, 0xb0
    TAPPLY  38, 4, r11, 0x8c
    DIFF    4, r10, r11, 0xb0
    TAPPLY  35, 4, r11, 0x8c
    PFX     r1, 2
    mov.l   r1, @r15
    mov     #0, r1
    mov.l   r1, @(4,r15)
    PFX     r4, 38
    PFX     r5, 35
    mov.l   @(E_SHAPE,r15), r6
    mov.l   98f, r1
    PFX     r7, 89
    jsr     @r1
    nop
    tst     r0, r0
    bt      74f
    bra     99f
    nop
74: mov     #4, r0
    fmov.s  @(r0,r8), fr1
    ftrc    fr1, fpul
    sts     fpul, r0
    and     #31, r0
    mov     #1, r1
    shld    r0, r1
    mov.l   92f, r2
    mov.l   @r2, r3
    or      r3, r1
    mov.l   r1, @r2             ! gCollision_face_mask
    mov.l   r12, @r15
    mov.l   r11, @(4,r15)
    mov     #0, r1
    mov.l   r1, @(8,r15)
    mov.l   @(E_FACE,r15), r1
    mov.l   r1, @(12,r15)
    PFX     r1, 49
    mov.l   r1, @(16,r15)
    PFX     r1, 41
    fmov.s  @r1, fr4
    mov.l   @(E_SLOT,r15), r4
    PFX     r5, 46
    PFX     r6, 52
    mov.l   93f, r1
    jsr     @r1
    mov     #0, r7              ! (delay slot)
    mov     r0, r12
    PFX     r1, 65
    fmov.s  @r1, fr4
    mova    91f, r0
    fmov.s  @r0, fr1
    fcmp/gt fr4, fr1
    bf      99f
    mov.l   r12, @r15
    mov.l   r11, @(4,r15)
    mov     #0, r1
    mov.l   r1, @(8,r15)
    mov.l   @(E_FACE,r15), r1
    mov.l   r1, @(12,r15)
    PFX     r1, 73
    mov.l   r1, @(16,r15)
    mov.l   @(E_SLOT,r15), r4
    PFX     r5, 70
    PFX     r6, 76
    mov.l   93f, r1
    jsr     @r1
    mov     #0, r7              ! (delay slot)
    mov     r0, r12

99: mov     r12, r0
    mov.w   86f, r1
    add     r1, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
86: .word   E_FR
    .align 2
91: .long   0x40000000          ! 2.0f
92: .long   _gCollision_face_mask__raycast
93: .long   _FUN_00422fe0
98: .long   _ShapeRayCast
94: .long   _BrMatrix34TApplyV
    .size _FUN_00424270, .-_FUN_00424270
#endif

#ifdef C2_ASM_ActorPick2D
! int ActorPick2D(br_actor* ap, br_model* model, br_material* material,
!                 dr_pick2d_cbfn* callback, @0 void* arg)
! r8=ap r9=model r10=material r11=callback r12=arg r13=&view r14=result
    .equ AP_T, 8                 ! t_near, t_far
    .equ AP_DIR, 16
    .equ AP_SAVE, 28             ! caller's model-to-view
    .equ AP_V2M, 76
    .equ AP_FR, 124
    .align 5
    .globl _ActorPick2D
    .type _ActorPick2D, @function
_ActorPick2D:
.Lap_self:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    add     #-AP_FR, r15
    mov     r4, r8
    mov.l   @(24,r8), r9         ! ap->model
    tst     r9, r9
    bf      1f
    mov     r5, r9
1:  mov.l   @(28,r8), r10        ! ap->material
    tst     r10, r10
    bf      2f
    mov     r6, r10
2:  mov     r7, r11
    mov     r15, r1
    add     #AP_FR, r1
    mov.l   @(32,r1), r12        ! arg
    mov     #32, r0
    mov.b   @(r0,r8), r0         ! render_style
    cmp/eq  #1, r0               ! BR_RSTYLE_NONE
    bf      3f
    bra     9f
    mov     #0, r0
3:  mov.l   .Lap_view, r13
    mov     r13, r1
    .irp r, fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11
    fmov.s  @r1+, \r
    .endr
    FADDR   r1, AP_SAVE+48
    .irp r, fr11, fr10, fr9, fr8, fr7, fr6, fr5, fr4, fr3, fr2, fr1, fr0
    fmov.s  \r, @-r1
    .endr
    mov     r8, r5
    add     #40, r5              ! &ap->t
    mov.l   .Lap_pre, r1
    jsr     @r1
    mov     r13, r4
    mov     #18, r0
    mov.b   @(r0,r8), r0         ! ap->type
    cmp/eq  #1, r0               ! model
    bt      4f
    cmp/eq  #5, r0               ! bounds
    bt      5f
    cmp/eq  #6, r0
    bt      5f
    bra     6f
    mov     #0, r14
4:  tst     r9, r9
    mov     #0, r14
    bt      6f
    FADDR   r4, AP_V2M
    mov.l   .Lap_inv, r1
    jsr     @r1
    mov     r13, r5
    mov     r9, r4
    add     #52, r4              ! &model->bounds
    bsr     .Lap_bounds
    nop
    bt      6f
    FADDR   r1, AP_V2M+24        ! m[2]
    fmov.s  @r1+, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    fneg    fr1
    fneg    fr2
    fneg    fr3
    FADDR   r1, AP_DIR+12
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    mov.l   r1, @r15             ! &dir
    mov.l   r12, @(4,r15)        ! arg
    FADDR   r1, AP_T
    fmov.s  @r1+, fr4            ! t_near
    fmov.s  @r1, fr5             ! t_far
    mov     r8, r4
    mov     r9, r5
    mov     r10, r6
    FADDR   r7, AP_V2M+36
    jsr     @r11
    nop
    mov     r0, r14
    tst     r14, r14
    bf      8f
    bra     6f
    nop
5:  FADDR   r4, AP_V2M
    mov.l   .Lap_inv, r1
    jsr     @r1
    mov     r13, r5
    mov     #92, r0
    mov.l   @(r0,r8), r4         ! type_data
    bsr     .Lap_bounds
    mov     #0, r14
    bt      8f
6:  mov.l   @(8,r8), r8          ! ap->children
7:  tst     r8, r8
    bt      8f
    mov.l   r12, @r15
    mov     r8, r4
    mov     r9, r5
    mov     r10, r6
    bsr     .Lap_self
    mov     r11, r7
    mov     r0, r14
    tst     r14, r14
    bf      8f
    bra     7b
    mov.l   @r8, r8              ! next
8:  FADDR   r1, AP_SAVE          ! restore the view matrix
    .irp r, fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11
    fmov.s  @r1+, \r
    .endr
    mov     r13, r1
    add     #48, r1
    .irp r, fr11, fr10, fr9, fr8, fr7, fr6, fr5, fr4, fr3, fr2, fr1, fr0
    fmov.s  \r, @-r1
    .endr
    mov     r14, r0
9:  add     #AP_FR, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

! r4 = bounds; picks against v_to_m, returns with T set on a miss
.Lap_bounds:
    sts.l   pr, @-r15
    add     #-4, r15
    FADDR   r1, AP_T+4+8         ! &t_far, seen from the lowered stack
    mov.l   r1, @r15
    FADDR   r7, AP_T+8
    FADDR   r5, AP_V2M+36+8
    FADDR   r6, AP_V2M+24+8
    mova    .Lap_max, r0
    fmov.s  @r0, fr5
    mov.l   .Lap_pick, r0
    jsr     @r0
    fldi0   fr4
    add     #4, r15
    lds.l   @r15+, pr
    rts
    tst     r0, r0
    .align 2
.Lap_view: .long _gPick_model_to_view__raycast
.Lap_pre:  .long _BrMatrix34PreTransform
.Lap_inv:  .long _BrMatrix34Inverse
.Lap_pick: .long _PickBoundsTestRay__raycast
.Lap_max:  .long 0x7f7fffff      ! BR_SCALAR_MAX
    .size _ActorPick2D, .-_ActorPick2D
#endif

#ifdef C2_ASM_DRModelPick2D_raycast
! int DRModelPick2D_raycast(model, material, ray_pos, ray_dir, fr4 t_near,
!                           fr5 t_far, @0 callback, @4 arg)
! r8=ray_pos r9=f r10=group r11=nfaces r12=face r13=material r14=ray_dir
! fr12=1/16383 fr13=epsilon fr14=t_near fr15=t_far
    .equ MP_MAP, 24
    .equ MP_P, 32
    .equ MP_MODEL, 44
    .equ MP_MAT, 48
    .equ MP_CB, 52
    .equ MP_ARG, 56
    .equ MP_G, 60
    .equ MP_FR, 64

    .macro MPVERT reg, off       ! reg = &vertices[face->vertices[off/2]]
    mov.w   @(\off,r12), r0
    extu.w  r0, r0
    mov     r0, \reg
    shll2   \reg
    add     r0, \reg
    shll2   \reg
    add     r5, \reg
    .endm

    .align 5
    .globl _DRModelPick2D_raycast
    .type _DRModelPick2D_raycast, @function
_DRModelPick2D_raycast:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    sts.l   pr, @-r15
    add     #-MP_FR, r15
    mov     r15, r1
    add     #112, r1             ! caller's stack
    mov.l   @r1+, r2
    mov.l   @r1, r3
    mov.l   r2, @(MP_CB,r15)
    mov.l   r3, @(MP_ARG,r15)
    mov.l   r4, @(MP_MODEL,r15)
    mov.l   r5, @(MP_MAT,r15)
    mov     r6, r8
    mov     r7, r14
    mova    .Lmp_k, r0
    fmov.s  @r0+, fr0            ! 0.001
    fmov.s  @r0+, fr12
    fmov.s  @r0, fr13
    fmov    fr4, fr14
    fsub    fr0, fr14
    fmov    fr5, fr15
    fadd    fr0, fr15
    mov     #0, r1
    mov.l   r1, @(MP_G,r15)
.Lmp_group:
    mov.l   @(MP_MODEL,r15), r1
    add     #64, r1
    mov.l   @(12,r1), r1         ! v11 model
    mov.w   @(8,r1), r0          ! ngroups
    extu.w  r0, r2
    mov.l   @(MP_G,r15), r3
    cmp/gt  r3, r2
    bt      1f
    bra     .Lmp_none
    nop
1:  mov.l   @(24,r1), r10
    mov     #36, r0
    mul.l   r0, r3
    sts     macl, r0
    add     r0, r10
    mov.w   @(28,r10), r0        ! nfaces
    extu.w  r0, r11
    tst     r11, r11
    mov     #0, r9
    bf      2f
    bra     .Lmp_next_group
    nop
2:  mov.l   @(4,r10), r12
.Lmp_face:
    mov.l   @(12,r10), r1        ! face_user
    tst     r1, r1
    bt      13f
    mov.l   @(MP_MODEL,r15), r2
    mov.l   @(12,r2), r2         ! model->faces
    tst     r2, r2
    bt      11f
    mov.w   @r1, r0
    extu.w  r0, r0
    mov     #36, r1
    mul.l   r1, r0
    sts     macl, r0
    add     r0, r2
    bra     12f
    mov.l   @(8,r2), r13
11: mov.l   @(8,r10), r1         ! face_colours.materials
    tst     r1, r1
    bt      13f
    mov.l   @r1, r13
12: tst     r13, r13
    bf      14f
13: mov.l   @(MP_MAT,r15), r13
14: mov     r12, r1              ! plane: fr6 fr7 fr5, d = fr4
    add     #6, r1
    mov.w   @r1+, r2
    shar    r2
    lds     r2, fpul
    float   fpul, fr6
    fmul    fr12, fr6
    mov.w   @r1+, r2
    shar    r2
    lds     r2, fpul
    float   fpul, fr7
    fmul    fr12, fr7
    mov.w   @r1+, r2
    shar    r2
    lds     r2, fpul
    float   fpul, fr5
    fmul    fr12, fr5
    fmov.s  @r1, fr4
    mov     r14, r1
    fmov.s  @r1+, fr11
    fmov.s  @r1+, fr10
    fmov.s  @r1, fr8
    fmov    fr7, fr1             ! d = n . dir
    fmul    fr10, fr1
    fmov    fr6, fr0
    fmac    fr0, fr11, fr1
    fmov    fr8, fr0
    fmac    fr0, fr5, fr1
    fmov    fr1, fr3
    fabs    fr3
    fcmp/eq fr13, fr3
    bt      15f
    fcmp/gt fr13, fr3
15: bf      16f
    tst     r13, r13
    bt      16f
    mov.l   @(32,r13), r2        ! material flags
    mov.w   .Lmp_mask, r0
    tst     r0, r2
    bf      18f                  ! two sided / always visible
16: fldi0   fr2
    fcmp/gt fr1, fr2
    bt      18f
    fcmp/eq fr1, fr2
    bt      18f
17: bra     .Lmp_next_face
    nop
.Lmp_mask: .word 0x1800
18: mov     r8, r1               ! numerator = n . pos - d
    add     #4, r1
    fmov.s  @r1+, fr9
    fmov    fr7, fr2
    fmul    fr9, fr2
    fmov.s  @r8, fr9
    fmov    fr6, fr0
    fmac    fr0, fr9, fr2
    fmov.s  @r1, fr0
    fmac    fr0, fr5, fr2
    fsub    fr4, fr2
    fldi1   fr4
    fcmp/gt fr3, fr4
    bf      19f
    mova    .Lmp_max, r0
    fmov.s  @r0, fr0
    fmov    fr2, fr4
    fmul    fr0, fr3
    fabs    fr4
    fcmp/gt fr3, fr4
    bt      17b
19: fdiv    fr1, fr2
    fneg    fr2                  ! t
    fcmp/gt fr14, fr2
    bt      21f
    fcmp/eq fr14, fr2
    bf      17b
21: fcmp/gt fr2, fr15
    bt      22f
    fcmp/eq fr2, fr15
    bt      22f
    bra     .Lmp_next_face
    nop
22: mov     r8, r1               ! p = pos + dir * t
    fmov.s  @r1+, fr9
    fmov.s  @r1+, fr4
    fmov.s  @r1, fr3
    fmov    fr11, fr0
    fmac    fr0, fr2, fr9
    fmov    fr10, fr0
    fmac    fr0, fr2, fr4
    fmov    fr8, fr0
    fmac    fr0, fr2, fr3
    FADDR   r1, MP_P+12
    fmov.s  fr3, @-r1
    fmov.s  fr4, @-r1
    fmov.s  fr9, @-r1
    fabs    fr7                  ! dominant axis
    fabs    fr6
    fcmp/gt fr6, fr7
    movt    r3
    fabs    fr5
    fmov    fr6, fr1
    tst     r3, r3
    bt      23f
    fmov    fr7, fr1
23: fcmp/gt fr1, fr5
    bf      24f
    fmov    fr9, fr1             ! drop z
    fmov    fr4, fr9
    mov     #0, r2
    bra     26f
    mov     #4, r6
24: mov     #8, r6               ! second axis is z
    fmov    fr9, fr1
    tst     r3, r3
    bf      25f                  ! drop y: first axis x
    fmov    fr4, fr1             ! drop x: first axis y
    mov     #4, r2
    bra     27f
    nop
25: mov     #0, r2
27: fmov    fr3, fr9
26: mov.l   @(16,r10), r5        ! vertices
    MPVERT  r4, 0
    mov     r2, r0
    fmov.s  @(r0,r4), fr0        ! v0
    mov     r6, r0
    fmov.s  @(r0,r4), fr6        ! u0
    fsub    fr0, fr1             ! v0i1
    fsub    fr6, fr9             ! v0i2
    MPVERT  r3, 2
    mov     r2, r0
    fmov.s  @(r0,r3), fr3
    mov     r6, r0
    fmov.s  @(r0,r3), fr4
    fsub    fr0, fr3             ! v1
    fsub    fr6, fr4             ! u1
    MPVERT  r7, 4
    mov     r2, r0
    fmov.s  @(r0,r7), fr7
    mov     r6, r0
    fmov.s  @(r0,r7), fr5
    fsub    fr0, fr7             ! v2
    fsub    fr6, fr5             ! u2
    fmov    fr3, fr6
    fabs    fr6
    fcmp/gt fr13, fr6
    bf      32f
    fmov    fr4, fr6
    fmul    fr7, fr6
    fmov    fr3, fr0
    fneg    fr6
    fmac    fr0, fr5, fr6        ! f_n
    fldi0   fr5
    fcmp/eq fr5, fr6
    bf      31f
    bra     .Lmp_next_face
    nop
31: fmul    fr3, fr9
    fneg    fr4
    fmov    fr4, fr0
    fneg    fr7
    fmac    fr0, fr1, fr9        ! f_d
    fmov    fr9, fr5
    fdiv    fr6, fr5             ! beta
    fmov    fr5, fr0
    fmov    fr1, fr9
    fmac    fr0, fr7, fr9
    bra     33f
    fdiv    fr3, fr9             ! alpha
32: fmov    fr5, fr6
    fmov    fr1, fr5
    fdiv    fr7, fr5             ! beta
    fneg    fr6
    fmov    fr5, fr0
    fmac    fr0, fr6, fr9
    fdiv    fr4, fr9             ! alpha
33: fldi0   fr1
    fcmp/gt fr1, fr9
    bt      34f
    fcmp/eq fr1, fr9
    bf      36f
34: fcmp/gt fr1, fr5
    bt      35f
    fcmp/eq fr1, fr5
    bf      36f
35: fmov    fr9, fr4
    fadd    fr5, fr4             ! alpha + beta
    fldi1   fr1
    fcmp/gt fr4, fr1
    bt      37f
    fcmp/eq fr4, fr1
    bt      37f
36: bra     .Lmp_next_face
    nop
37: add     #12, r3              ! texture coordinate at the hit
    fmov.s  @r3+, fr3
    fmov.s  @r3, fr1
    fmul    fr9, fr3
    fmul    fr9, fr1
    add     #12, r7
    fmov.s  @r7+, fr6
    fmov.s  @r7, fr7
    fmov    fr5, fr0
    fmac    fr0, fr6, fr3
    fmac    fr0, fr7, fr1
    fldi1   fr0
    fsub    fr4, fr0
    add     #12, r4
    fmov.s  @r4+, fr6
    fmov.s  @r4, fr7
    fmac    fr0, fr6, fr3
    fmac    fr0, fr7, fr1
    FADDR   r1, MP_MAP+8
    fmov.s  fr1, @-r1
    fmov.s  fr3, @-r1            ! r1 = &map
    fmov    fr5, fr0
    fneg    fr0
    mova    .Lmp_ev, r0
    fmov.s  @r0+, fr6
    fmov.s  @r0, fr3
    fldi1   fr4
    fmac    fr0, fr6, fr4        ! 1 - beta * 2
    fmac    fr0, fr3, fr3        ! 0.5 - beta / 2
    fcmp/gt fr5, fr9
    bt      38f
    fcmp/gt fr9, fr3             ! alpha <= beta
    mov     #-1, r2
    negc    r2, r6               ! e = 0 or 1
    fcmp/gt fr4, fr9
    bra     39f
    movt    r7                   ! v = 0 or 1
38: fcmp/gt fr9, fr4
    movt    r6
    add     #1, r6               ! e = 1 or 2
    fcmp/gt fr3, fr9
    movt    r7
    add     r7, r7               ! v = 0 or 2
39: mov.l   r1, @(16,r15)        ! &map
    FADDR   r2, MP_P
    mov.l   r2, @(12,r15)
    mov.l   r7, @(8,r15)
    mov.l   r6, @(4,r15)
    mov.l   r9, @r15
    mov.l   @(MP_ARG,r15), r0
    mov.l   r0, @(20,r15)
    mov.l   @(MP_MODEL,r15), r4
    mov     r13, r5
    mov     r8, r6
    mov.l   @(MP_CB,r15), r1
    mov     r14, r7
    jsr     @r1
    fmov    fr2, fr4
    tst     r0, r0
    bt      .Lmp_next_face
    bra     .Lmp_done
    nop
.Lmp_next_face:
    mov.w   @(28,r10), r0
    extu.w  r0, r11
    add     #1, r9
    cmp/gt  r9, r11
    bf/s    .Lmp_next_group
    add     #16, r12             ! (delay slot)
    mov.l   .Lmp_pface, r1
    jmp     @r1
    nop
.Lmp_next_group:
    mov.l   @(MP_G,r15), r1
    add     #1, r1
    mov.l   .Lmp_pgroup, r2
    jmp     @r2
    mov.l   r1, @(MP_G,r15)
.Lmp_none:
    mov     #0, r0
.Lmp_done:
    add     #MP_FR, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
.Lmp_k:      .long 0x3A83126F    ! 0.001f
             .long 0x38800200    ! 1 / 16383
             .long 0x34800000    ! 2.3841858e-7f
.Lmp_max:    .long 0x7f7fffff
.Lmp_ev:     .long 0x40000000, 0x3f000000
.Lmp_pface:  .long .Lmp_face
.Lmp_pgroup: .long .Lmp_group
    .size _DRModelPick2D_raycast, .-_DRModelPick2D_raycast
#endif

#ifdef C2_ASM_FUN_004228b0
! int FUN_004228b0(tPhysics_object* object, void* buffer, int index)
! r8=BrMatrix34ApplyP r9=point/face index r10=source r11=&points[i] or face
! r12=object r13=shape r14=&shape_data; fr12=closest distance
    .equ SW_SLOT, 20
    .equ SW_COUNT, 24
    .equ SW_RESULT, 28
    .equ SW_ANY, 32
    .equ SW_HAS, 36
    .equ SW_XF, 40
    .equ SW_FACE, 44
    .equ SW_MAX, 48
    .equ SW_CENTRE, 52
    .equ SW_DIST, 64
    .equ SW_POINT, 68
    .equ SW_NORMAL, 80
    .equ SW_WORLD, 92
    .equ SW_LOCAL, 104
    .equ SW_INV, 116
    .equ SW_O2A, 164
    .equ SW_SCRATCH, 212
    .equ SW_DATA, 308            ! tCollision_shape_test_data, 0x708 bytes
    .equ SW_FR, 2112
    .equ SD_FLAGS, 0x600
    .equ SD_COUNT, 0x700
    .equ SD_POINTS64, 768

    .macro IMM reg, val
    mov     #(((\val)+128)>>8), \reg
    shll8   \reg
    add     #((\val)-((((\val)+128)>>8)<<8)), \reg
    .endm
    .macro SPADR reg, off
    IMM     \reg, \off
    add     r15, \reg
    .endm
    .macro CALL sym              ! far literal kept next to its call
    mov.l   771f, r1
    jsr     @r1
    nop
    bra     772f
    nop
    .align 2
771: .long  \sym
772:
    .endm


    .macro BOXAXIS_ bit, hi, lo, dst
    mov     r13, r1
    mov     r9, r0
    tst     #\bit, r0
    bf/s    773f
    add     #\lo, r1
    mov     r13, r1
    add     #\hi, r1
773: fmov.s @r1, \dst
    .endm

    .align 5
    .globl _FUN_004228b0
    .type _FUN_004228b0, @function
_FUN_004228b0:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    sts.l   pr, @-r15
    IMM     r0, SW_FR
    sub     r0, r15
    mov     r4, r12
    mov.l   @(32,r4), r13        ! shape
    IMM     r1, 0x174
    add     r12, r1
    mov.w   @r1+, r2             ! box_face_start
    mov.w   @r1, r3              ! box_face_end
    cmp/eq  r2, r3
    bt      1f
    mov     #36, r1
    cmp/gt  r1, r6
    bf      2f
1:  bra     .Lsw_zero
    nop
2:  mov     #96, r0
    mul.l   r0, r6
    sts     macl, r0
    add     r5, r0
    mov.l   r0, @(SW_SLOT,r15)
    mov     #40, r0
    sub     r6, r0
    mov.l   r0, @(SW_MAX,r15)
    mov     #0, r0
    mov.l   r0, @(SW_COUNT,r15)
    mov.l   r0, @(SW_ANY,r15)
    mov     #1, r0
    mov.l   r0, @(SW_RESULT,r15)
    SPADR   r14, SW_DATA
    mov.l   .Lsw_applyp, r8
    SPADR   r4, SW_INV
    mov.l   @r12, r5
    mov.l   .Lsw_lpinv, r1
    jsr     @r1
    add     #44, r5
    SPADR   r4, SW_O2A
    IMM     r5, OBJ_MAT
    add     r12, r5
    SPADR   r6, SW_INV
    mov.l   .Lsw_mul, r1
    jsr     @r1
    nop
    bra     .Lsw_shape
    nop
    .align 2
.Lsw_applyp: .long _BrMatrix34ApplyP
.Lsw_lpinv:  .long _BrMatrix34LPInverse
.Lsw_mul:    .long _BrMatrix34Mul

.Lsw_shape:
    tst     r13, r13
    bf      3f
    mov.l   .Lsw_pfinish, r1
    jmp     @r1
    nop
3:  mov     r12, r4
    mov     r13, r5
    SPADR   r6, SW_O2A
    CALL    _FUN_00423320
    tst     r0, r0
    bf      4f
    mov.l   .Lsw_pnext0, r1
    jmp     @r1
    nop
4:  mov.l   .Lsw_sensible, r1
    mov.l   @r1, r1
    IMM     r2, OBJ_MAT
    add     r12, r2
    tst     r1, r1
    bf      5f
    mov.l   @r12, r2
    add     #44, r2
5:  mov.l   r2, @(SW_XF,r15)
    IMM     r1, SD_COUNT
    add     r14, r1
    mov     #0, r0
    mov.l   r0, @r1              ! point and edge counts
    mov.l   r0, @(4,r1)          ! edges
    mov.l   @r13, r0             ! type
    mov     #4, r2
    cmp/hi  r2, r0
    bt      .Lsw_unknown
    cmp/eq  #0, r0
    bt      .Lsw_box
    cmp/eq  #4, r0
    bf      6f
    bra     .Lsw_sphere_pts
    nop
6:  mov     r13, r2
    add     #64, r2
    cmp/eq  #2, r0
    bt      7f
    mov.l   @(4,r2), r10         ! polyhedron: points, edges
    bra     8f
    mov.l   @(8,r2), r3
7:  mov.l   @r2, r10             ! wireframe: points, lines
    mov.l   @(4,r2), r3
8:  mov.l   r3, @(4,r1)
    mov.l   @(56,r13), r0
    mov.w   r0, @r1
    mov.l   @(60,r13), r0
    mov.w   r0, @(2,r1)
    mov     #0, r9
    mov     r14, r11
9:  IMM     r1, SD_COUNT
    add     r14, r1
    mov.w   @r1, r0
    extu.w  r0, r0
    cmp/gt  r9, r0
    bf      10f
    mov     r11, r4
    mov     r10, r5
    IMM     r6, OBJ_MAT
    jsr     @r8
    add     r12, r6
    IMM     r4, SD_POINTS64
    add     r11, r4
    mov     r10, r5
    jsr     @r8
    mov.l   @(SW_XF,r15), r6
    mov     r9, r0
    shll2   r0
    IMM     r1, SD_FLAGS
    add     r14, r1
    mov     #0, r2
    mov.l   r2, @(r0,r1)
    add     #1, r9
    add     #12, r10
    bra     9b
    add     #12, r11
10: bra     .Lsw_collected
    nop
.Lsw_unknown:
    mov     #1, r4               ! ePhysicsError_UnknownShapeType
    mov.l   .Lsw_empty, r5
    CALL    _PhysicsError
    bra     .Lsw_collected
    nop
    .align 2
.Lsw_pfinish:  .long .Lsw_finish
.Lsw_pnext0:   .long .Lsw_next
.Lsw_sensible: .long _gSensible_place_collect_active
.Lsw_empty:    .long .Lsw_str

.Lsw_box:
    mov     #8, r0
    mov.w   r0, @r1
    mov     #12, r0
    mov.w   r0, @(2,r1)
    mov.l   .Lsw_edges, r0
    mov.l   r0, @(4,r1)
    mov     #0, r9
    mov     r14, r11
11:
    BOXAXIS_ 2, 16, 4, fr4
    BOXAXIS_ 1, 20, 8, fr5
    BOXAXIS_ 4, 24, 12, fr6
    FADDR   r1, SW_LOCAL+12
    fmov.s  fr6, @-r1
    fmov.s  fr5, @-r1
    fmov.s  fr4, @-r1
    mov     r1, r5
    mov     r11, r4
    IMM     r6, OBJ_MAT
    jsr     @r8
    add     r12, r6
    IMM     r4, SD_POINTS64
    add     r11, r4
    FADDR   r5, SW_LOCAL
    jsr     @r8
    mov.l   @(SW_XF,r15), r6
    mov     r9, r0
    shll2   r0
    IMM     r1, SD_FLAGS
    add     r14, r1
    mov     #0, r2
    mov.l   r2, @(r0,r1)
    add     #1, r9
    mov     #8, r0
    cmp/gt  r9, r0
    bt/s    11b
    add     #12, r11
    bra     .Lsw_collected
    nop
    .align 2
.Lsw_edges: .long _gBox_edges__raycast

.Lsw_sphere_pts:
    mov     #1, r0
    mov.w   r0, @r1
    mov     r13, r10
    add     #60, r10             ! centre
    mov     r14, r4
    mov     r10, r5
    IMM     r6, OBJ_MAT
    jsr     @r8
    add     r12, r6
    IMM     r4, SD_POINTS64
    add     r14, r4
    mov     r10, r5
    jsr     @r8
    mov.l   @(SW_XF,r15), r6

.Lsw_collected:
    mov.l   .Lsw_sensible2, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      14f
    FADDR   r4, SW_CENTRE
    mov     r12, r5
    add     #20, r5              ! cmpos
    IMM     r6, OBJ_MAT
    jsr     @r8
    add     r12, r6
    IMM     r1, SD_COUNT
    add     r14, r1
    mov.w   @r1, r0
    extu.w  r0, r2
    IMM     r1, SD_POINTS64+12
    add     r14, r1
    mov     #1, r3
12: cmp/gt  r3, r2
    bf      14f
    FADDR   r4, SW_CENTRE
    fmov.s  @r4+, fr0
    fmov.s  @r4+, fr1
    fmov.s  @r4, fr2
    add     #12, r1
    mov     r1, r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr0, @-r4
    bra     12b
    add     #1, r3
14: mov.l   @r13, r0
    cmp/eq  #4, r0
    bf      15f
    mov.l   .Lsw_psphere, r1
    jmp     @r1
    nop
15: mov     #0, r0
    mov.l   r0, @(SW_HAS,r15)
    IMM     r0, 0xed
    mov.b   @(r0,r12), r0
    tst     r0, r0
    bt      16f
    mov.l   @(SW_MAX,r15), r0
    mov.l   r0, @r15
    mov.l   r14, @(4,r15)
    SPADR   r0, SW_SCRATCH
    mov.l   r0, @(8,r15)
    FADDR   r0, SW_HAS
    mov.l   r0, @(12,r15)
    mov     r12, r4
    mov     r13, r5
    mov.l   @(SW_SLOT,r15), r6
    mov.l   @(SW_COUNT,r15), r7
    CALL    _FUN_004236a0
    mov.l   r0, @(SW_COUNT,r15)
16: mov.l   @(SW_ANY,r15), r1
    mov.l   @(SW_HAS,r15), r2
    or      r2, r1
    mov.l   r1, @(SW_ANY,r15)
    bsr     .Lsw_args
    nop
    CALL    _FUN_00423ed0
    mov.l   r0, @(SW_COUNT,r15)
    mov.l   @(SW_HAS,r15), r1
    tst     r1, r1
    bf      .Lsw_next
    bsr     .Lsw_args
    nop
    CALL    _FUN_00424140
    mov.l   r0, @(SW_COUNT,r15)
.Lsw_next:
    mov.l   .Lsw_pshape, r1
    jmp     @r1
    mov.l   @(52,r13), r13       ! (delay slot) next shape

! (object, shape, slot, count, @max, @data, @scratch)
.Lsw_args:
    mov.l   @(SW_MAX,r15), r0
    mov.l   r0, @r15
    mov.l   r14, @(4,r15)
    SPADR   r0, SW_SCRATCH
    mov.l   r0, @(8,r15)
    mov     r12, r4
    mov     r13, r5
    mov.l   @(SW_SLOT,r15), r6
    rts
    mov.l   @(SW_COUNT,r15), r7
    .align 2
.Lsw_sensible2: .long _gSensible_place_collect_active
.Lsw_psphere:   .long .Lsw_sphere
.Lsw_pshape:    .long .Lsw_shape

.Lsw_sphere:
    mova    .Lsw_two, r0
    fmov.s  @r0, fr12
    mov     #0, r0
    mov.l   r0, @(SW_FACE,r15)
    IMM     r1, 0x174
    add     r12, r1
    mov.w   @r1, r0
    extu.w  r0, r9
    mov     #80, r0
    mul.l   r0, r9
    mov.l   .Lsw_faces, r11
    sts     macl, r0
    add     r0, r11
17: IMM     r1, 0x176
    add     r12, r1
    mov.w   @r1, r0
    extu.w  r0, r0
    cmp/gt  r9, r0
    bf      20f
    FADDR   r0, SW_POINT
    mov.l   r0, @r15
    FADDR   r0, SW_DIST
    mov.l   r0, @(4,r15)
    mov     r13, r1
    add     #56, r1
    fmov.s  @r1, fr4             ! radius
    mov     r11, r4
    mov     r14, r5
    IMM     r6, SD_POINTS64
    add     r14, r6
    FADDR   r7, SW_NORMAL
    CALL    _SphereFaceCollide
    FADDR   r1, SW_DIST
    fmov.s  @r1, fr1
    fcmp/gt fr1, fr12
    bf      18f
    FADDR   r1, SW_POINT
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    FADDR   r1, SW_CENTRE+12
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr0, @-r1
    mov.l   r11, @(SW_FACE,r15)
    fmov    fr1, fr12
18: add     #1, r9
    bra     17b
    add     #80, r11
20: fldi1   fr1
    fcmp/gt fr12, fr1
    bt      21f
    fcmp/eq fr12, fr1
    bt      21f
    bra     22f
    nop
21: FADDR   r4, SW_WORLD
    FADDR   r5, SW_CENTRE
    mov.l   @(SW_XF,r15), r6
    CALL    _BrMatrix34TApplyV
    FADDR   r4, SW_LOCAL
    FADDR   r5, SW_CENTRE
    mov.l   @r12, r6
    add     #44, r6
    CALL    _BrMatrix34TApplyV
    mov     r13, r1              ! normal = centre - world * radius
    add     #56, r1
    fmov.s  @r1+, fr1
    FADDR   r2, SW_WORLD
    fneg    fr1
    fmov.s  @r2+, fr0
    fmov.s  @r1+, fr2
    fmac    fr0, fr1, fr2
    fmov.s  @r2+, fr0
    fmov.s  @r1+, fr3
    fmac    fr0, fr1, fr3
    fmov.s  @r2, fr0
    fmov.s  @r1, fr5
    fmac    fr0, fr1, fr5
    FADDR   r1, SW_NORMAL+12
    fmov.s  fr5, @-r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    mov     r1, r5
    mov.l   @(SW_COUNT,r15), r0
    mov.l   r0, @r15
    mov.l   r12, @(4,r15)
    mov     #3, r0
    mov.l   r0, @(8,r15)
    mov.l   @(SW_FACE,r15), r0
    mov.l   r0, @(12,r15)
    mov     #0, r7
    mov.l   r7, @(16,r15)
    fmov    fr12, fr4
    mov.l   @(SW_SLOT,r15), r4
    FADDR   r6, SW_CENTRE
    CALL    _FUN_00422fe0
    mov.l   r0, @(SW_COUNT,r15)
22: mov.l   @(SW_MAX,r15), r0
    mov.l   r0, @r15
    mov.l   r14, @(4,r15)
    IMM     r0, SD_POINTS64
    add     r14, r0
    mov.l   r0, @(8,r15)
    SPADR   r0, SW_SCRATCH
    mov.l   r0, @(12,r15)
    mov     r12, r4
    mov     r13, r5
    add     #56, r5              ! &radius
    mov.l   @(SW_SLOT,r15), r6
    mov.l   @(SW_COUNT,r15), r7
    CALL    _FUN_00423c00
    mov.l   r0, @(SW_RESULT,r15)
    mov.l   @(SW_COUNT,r15), r1
    cmp/gt  r1, r0
    mov     #0, r2
    addc    r2, r1
    mov.l   .Lsw_pnext1, r2
    jmp     @r2
    mov.l   r1, @(SW_COUNT,r15)
    .align 2
.Lsw_two:    .long 0x40000000
.Lsw_faces:  .long _gFace_list__car
.Lsw_pnext1: .long .Lsw_next

.Lsw_finish:
    IMM     r0, 0xed
    mov.l   @(SW_ANY,r15), r1
    mov.b   r1, @(r0,r12)
    mov.l   @(SW_COUNT,r15), r5
    tst     r5, r5
    bt      .Lsw_zero
    mov     #1, r1
    cmp/gt  r1, r5
    bf      25f
    mov.l   @(SW_SLOT,r15), r1
    mov     r1, r2
    add     #44, r2
    fmov.s  @r2+, fr6            ! first normal
    fmov.s  @r2+, fr5
    fmov.s  @r2, fr4
    IMM     r2, 0x8c
    add     r1, r2
    mov.l   @(SW_RESULT,r15), r4
    mova    .Lsw_limit, r0
    fmov.s  @r0, fr2
23: mov     r2, r3
    fmov.s  @r3+, fr3
    fmov.s  @r3+, fr1
    fmov.s  @r3, fr0
    fmul    fr5, fr1
    fmac    fr0, fr4, fr1
    fmov    fr6, fr0
    fmac    fr0, fr3, fr1
    fcmp/gt fr1, fr2
    bt      24f
    fcmp/eq fr1, fr2
    bt      24f
    add     #1, r4
    cmp/gt  r4, r5
    bt/s    23b
    add     #96, r2
24: mov.l   r4, @(SW_RESULT,r15)
25: IMM     r1, 0x1c0            ! omega = rotate_omega
    add     r12, r1
    mov     r12, r2
    add     #116, r2
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr2
    add     #12, r2
    fmov.s  fr2, @-r2
    fmov.s  fr1, @-r2
    fmov.s  fr0, @-r2
    bra     .Lsw_ret
    mov.l   @(SW_RESULT,r15), r0
.Lsw_zero:
    mov     #0, r0
.Lsw_ret:
    IMM     r1, SW_FR
    add     r1, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
.Lsw_limit: .long 0x3f733333     ! 0.95f
.Lsw_str:   .asciz ""
    .align 1
    .size _FUN_004228b0, .-_FUN_004228b0
#endif

#ifdef C2_ASM_GetNewBoundingBox
! void GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m)
    .macro BBADD c               ! fr0 = min, fr1 = max
    fldi0   fr2
    fcmp/gt \c, fr2
    bf      771f
    bra     772f
    fadd    \c, fr0
771: fadd   \c, fr1
772:
    .endm

    .align 5
    .globl _GetNewBoundingBox
    .type _GetNewBoundingBox, @function
_GetNewBoundingBox:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    sts.l   pr, @-r15
    mov     r4, r8
    mov     r5, r9
    mov.l   1f, r1
    jsr     @r1                  ! b2->min = b1->min * m
    mov     r6, r10
    mov     r8, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr2
    add     #16, r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    fmov.s  fr0, @-r1            ! b2->max = b2->min
    mov     r9, r1
    add     #12, r1
    fmov.s  @r1+, fr1            ! size = max - min
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    fmov.s  @r9+, fr0
    fsub    fr0, fr1
    fmov.s  @r9+, fr0
    fsub    fr0, fr2
    fmov.s  @r9, fr0
    fsub    fr0, fr3
    fmov.s  @r10+, fr4           ! rows scaled by the size
    fmov.s  @r10+, fr5
    fmov.s  @r10+, fr6
    fmul    fr1, fr4
    fmul    fr1, fr5
    fmul    fr1, fr6
    fmov.s  @r10+, fr7
    fmov.s  @r10+, fr8
    fmov.s  @r10+, fr9
    fmul    fr2, fr7
    fmul    fr2, fr8
    fmul    fr2, fr9
    fmov.s  @r10+, fr10
    fmov.s  @r10+, fr11
    fmov.s  @r10, fr0
    fmul    fr3, fr10
    fmul    fr3, fr11
    fmul    fr0, fr3
    mov     r8, r1
    mov     #12, r0
    fmov.s  @r1, fr0
    fmov.s  @(r0,r1), fr1
    BBADD   fr4
    BBADD   fr7
    BBADD   fr10
    fmov.s  fr0, @r1
    fmov.s  fr1, @(r0,r1)
    add     #4, r1
    fmov.s  @r1, fr0
    fmov.s  @(r0,r1), fr1
    BBADD   fr5
    BBADD   fr8
    BBADD   fr11
    fmov.s  fr0, @r1
    fmov.s  fr1, @(r0,r1)
    add     #4, r1
    fmov.s  @r1, fr0
    fmov.s  @(r0,r1), fr1
    BBADD   fr6
    BBADD   fr9
    BBADD   fr3
    fmov.s  fr0, @r1
    fmov.s  fr1, @(r0,r1)
    lds.l   @r15+, pr
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
1:  .long   _BrMatrix34ApplyP
    .size _GetNewBoundingBox, .-_GetNewBoundingBox
#endif

#ifdef C2_ASM_BoundsOverlapTest__finteray
! int BoundsOverlapTest(br_bounds* b1, br_bounds* b2)
    .macro OVAXIS a, b           ! reject when box a's min > box b's max
    mov     #(\a), r0
    fmov.s  @(r0,r4), fr0
    mov     #(\b), r0
    fmov.s  @(r0,r5), fr1
    fcmp/gt fr1, fr0
    bt      9f
    mov     #(\a), r0
    fmov.s  @(r0,r5), fr0
    mov     #(\b), r0
    fmov.s  @(r0,r4), fr1
    fcmp/gt fr1, fr0
    bt      9f
    .endm
    .align 5
    .globl _BoundsOverlapTest__finteray
    .type _BoundsOverlapTest__finteray, @function
_BoundsOverlapTest__finteray:
    OVAXIS  8, 20
    OVAXIS  4, 16
    OVAXIS  0, 12
    mova    1f, r0
    fmov.s  @r0, fr1             ! FLT_MAX
    mov     r4, r1
    sts     pr, r3
    bsr     2f
    mov     #6, r2
    mov     r5, r1
    bsr     2f
    mov     #6, r2
    lds     r3, pr
    rts
    mov     #1, r0
2:  fmov.s  @r1+, fr0            ! the six values of one box must be finite
    fabs    fr0
    fcmp/eq fr0, fr0
    bf      8f
    fcmp/gt fr1, fr0
    bt      8f
    dt      r2
    bf      2b
    rts
    nop
8:  lds     r3, pr
9:  rts
    mov     #0, r0
    .align 2
1:  .long   0x7f7fffff
    .size _BoundsOverlapTest__finteray, .-_BoundsOverlapTest__finteray
#endif

#ifdef C2_ASM_CheckSingleFace
! void CheckSingleFace(face, ray_pos, ray_dir, normal, @0 rt, @4 coll_pos)
! Leaf, no stack use. fr1 = d, fr2 = numerator then t.
    .align 5
    .globl _CheckSingleFace
    .type _CheckSingleFace, @function
_CheckSingleFace:
    mov.l   @r15, r2
    mova    .Lcf_100, r0
    fmov.s  @r0, fr2
    fmov.s  fr2, @r2             ! *rt = 100
    mov     r6, r1
    fmov.s  @r1+, fr4            ! dir.x
    fmov.s  @r1, fr1             ! dir.y
    mov     r4, r3
    add     #52, r3
    fmov.s  @r3+, fr6            ! normal
    fmov.s  @r3+, fr7
    fmov.s  @r3, fr5
    add     #4, r1
    fmov.s  @r1, fr2             ! dir.z
    fmul    fr7, fr1
    fmov    fr6, fr0
    fmac    fr0, fr4, fr1
    fmov    fr5, fr0
    fmac    fr0, fr2, fr1        ! d
    mov.l   @r4, r2              ! material
    tst     r2, r2
    bt      3f
    mov.l   @(32,r2), r0
    mov.w   .Lcf_mask, r1
    tst     r1, r0
    bf      1f
    fldi0   fr2
    fcmp/gt fr2, fr1
    bt      .Lcf_ret0
1:  mov.l   @(4,r2), r2          ! identifier
    tst     r2, r2
    bt      3f
    mov.b   @r2, r0
    cmp/eq  #33, r0              ! '!'
    bt      2f
    add     #-62, r0             ! '>' or '?'
    mov     #1, r1
    cmp/hi  r1, r0
    bt      3f
2:  mov.l   .Lcf_pling, r1
    mov.l   @r1, r1
    tst     r1, r1
    bf      .Lcf_ret0
3:  mova    .Lcf_eps, r0
    fmov.s  @r0, fr2
    fmov    fr1, fr3
    fabs    fr3
    fcmp/gt fr3, fr2
    bt      .Lcf_ret0
    mov     r5, r1               ! p = ray_pos - v0
    add     #8, r1
    mov     r4, r3
    add     #12, r3
    fmov.s  @r1, fr9
    fmov.s  @r3, fr2
    fsub    fr2, fr9
    mov     r5, r1
    fmov.s  @r1+, fr8
    add     #-8, r3
    fmov.s  @r3+, fr2
    fsub    fr2, fr8
    fmov.s  @r3, fr0
    fmov.s  @r1, fr2
    fsub    fr0, fr2
    fmov    fr6, fr0
    fmul    fr7, fr2
    fmac    fr0, fr8, fr2
    fmov    fr5, fr0
    fmac    fr0, fr9, fr2        ! numerator
    fldi1   fr0
    fcmp/gt fr3, fr0             ! BadDiv
    bf      4f
    mova    .Lcf_max, r0
    fmov.s  @r0, fr0
    fmul    fr0, fr3
    fmov    fr2, fr0
    fabs    fr0
    fcmp/gt fr3, fr0
    bt      .Lcf_ret0
4:  mova    .Lcf_003, r0
    fldi0   fr3
    fcmp/gt fr3, fr1
    bf      5f
    fcmp/gt fr3, fr2             ! d > 0
    bt      .Lcf_ret0
    fmov.s  @r0, fr3
    fmov    fr1, fr0
    fadd    fr3, fr0
    fmov    fr2, fr3
    fneg    fr3
    fcmp/gt fr0, fr3
    bt      .Lcf_ret0
    bra     6f
    nop
.Lcf_ret0:
    rts
    nop
.Lcf_mask: .word 0x1800
    .align 2
.Lcf_100:   .long 0x42c80000
.Lcf_pling: .long _gPling_materials
.Lcf_eps:   .long 0x34800001     ! 2.384186e-07f
.Lcf_max:   .long 0x7f7fffff
.Lcf_003:   .long 0x3b449ba6     ! 0.003f
5:  fcmp/gt fr2, fr3             ! d <= 0
    bt      .Lcf_ret
    fmov.s  @r0, fr3
    fsub    fr1, fr3
    fcmp/gt fr3, fr2
    bt      .Lcf_ret
6:  fdiv    fr1, fr2
    fldi1   fr3
    fneg    fr3
    fcmp/gt fr2, fr3
    bf      7f
    bra     8f
    fldi1   fr2
7:  fneg    fr2                  ! t
8:  mov.l   @(4,r15), r3         ! coll_pos = dir * t + ray_pos
    mov     r6, r1
    add     #4, r1
    fmul    fr2, fr4
    fmov.s  @r1+, fr5
    fmul    fr2, fr5
    fmov.s  @r1, fr3
    fmul    fr2, fr3
    mov     r5, r1
    fmov.s  @r1+, fr6
    fadd    fr4, fr6             ! c.x
    fmov.s  @r1+, fr4
    fadd    fr5, fr4             ! c.y
    fmov.s  @r1, fr5
    fadd    fr5, fr3             ! c.z
    mov     r3, r1
    add     #12, r1
    fmov.s  fr3, @-r1
    fmov.s  fr4, @-r1
    fmov.s  fr6, @-r1
    mov     r4, r1               ! dominant axis of the normal
    add     #52, r1
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr5
    fabs    fr7
    fabs    fr5
    fcmp/gt fr7, fr5
    bf      9f
    fmov.s  @r1, fr7             ! |y| > |x|
    fabs    fr7
    fcmp/gt fr5, fr7
    bt      11f
    fmov    fr3, fr4             ! drop y: axes x, z
    mov     #2, r1
    bra     12f
    mov     #0, r2
9:  fmov.s  @r1, fr5
    fabs    fr5
    fcmp/gt fr7, fr5
    bt      11f
    fmov    fr4, fr6             ! drop x: axes y, z
    fmov    fr3, fr4
    mov     #2, r1
    bra     12f
    mov     #1, r2
11: mov     #1, r1               ! drop z: axes x, y
    mov     #0, r2
12: shll2   r1
    shll2   r2
    mova    .Lcf_k, r0
    fmov.s  @r0+, fr10           ! 1.0001; r0 -> -0.0001
    add     r4, r1
    add     r4, r2
    add     #4, r2
    fmov.s  @r2, fr9             ! v0[a0]
    add     #12, r2
    fmov.s  @r2, fr0
    add     #12, r2
    fmov.s  @r2, fr8
    add     #4, r1
    fmov.s  @r1, fr5             ! v0[a1]
    add     #12, r1
    fmov.s  @r1, fr3
    add     #12, r1
    fmov.s  @r1, fr7
    fsub    fr9, fr0             ! u0
    fsub    fr5, fr3             ! u1
    fsub    fr9, fr8             ! v0
    fsub    fr5, fr7             ! v1
    fsub    fr9, fr6             ! u2
    fsub    fr5, fr4             ! v2
    fmov    fr3, fr5
    fmul    fr8, fr5
    fmul    fr6, fr3
    fneg    fr5
    fmac    fr0, fr7, fr5        ! f_d
    fneg    fr3
    fmac    fr0, fr4, fr3        ! alpha
    fmov    fr5, fr9
    fabs    fr9
    fmul    fr10, fr9
    fmov    fr3, fr0
    fabs    fr0
    fcmp/gt fr9, fr0
    bt      .Lcf_ret
    fldi0   fr11
    fcmp/eq fr11, fr5
    bt      .Lcf_ret
    fdiv    fr5, fr3
    fmov.s  @r0, fr0
    fcmp/gt fr3, fr0
    bt      .Lcf_ret
    fmul    fr6, fr7
    fmov    fr8, fr0
    fneg    fr7
    fmac    fr0, fr4, fr7        ! beta
    fmov    fr7, fr4
    fabs    fr4
    fcmp/gt fr9, fr4
    bt      .Lcf_ret
    fdiv    fr5, fr7
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr7
    bt      .Lcf_ret
    fcmp/eq fr0, fr7
    bt      .Lcf_ret
    fsub    fr7, fr3
    fcmp/gt fr10, fr3
    bt      .Lcf_ret
    mov.l   @r15, r1
    fmov.s  fr2, @r1
    mov     r4, r1
    add     #52, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr3
    fmov.s  @r1, fr2
    fcmp/gt fr11, fr1
    bf      13f
    fneg    fr4
    fneg    fr3
    fneg    fr2
13: mov     r7, r1
    add     #12, r1
    fmov.s  fr2, @-r1
    fmov.s  fr3, @-r1
    rts
    fmov.s  fr4, @-r1
.Lcf_ret:
    rts
    nop
    .align 2
.Lcf_k:     .long 0x3f800347, 0xb8d1b717   ! 1.0001f, -0.0001f
    .size _CheckSingleFace, .-_CheckSingleFace
#endif

#ifdef C2_ASM_MultiRayCheckSingleFace
! void MultiRayCheckSingleFace(r4 rays, r5 face, r6 ray_pos, r7 ray_dir,
!                              @0 normal, @4 rt)
! fr2 = d. Frame: t[4] at 0, p[4] at 16; arguments at 80 and 84.
    .align 5
    .globl _MultiRayCheckSingleFace
    .type _MultiRayCheckSingleFace, @function
_MultiRayCheckSingleFace:
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    add     #-64, r15
    mov     r5, r1
    add     #52, r1
    fmov.s  @r1+, fr8            ! normal
    fmov.s  @r1+, fr7
    fmov.s  @r1, fr6
    mov     r7, r1
    add     #4, r1
    fmov.s  @r1, fr2
    fmul    fr7, fr2
    fmov.s  @r7, fr0
    fmac    fr0, fr8, fr2
    add     #4, r1
    fmov.s  @r1, fr0
    fmac    fr0, fr6, fr2        ! d
    cmp/pl  r4                   ! without rays nothing is written
    bf      .Lmr_early
    mov     r15, r1
    add     #84, r1
    mov.l   @r1, r1
    mova    .Lmr_100, r0
    fmov.s  @r0, fr1
    mov     r4, r2
1:  fmov.s  fr1, @r1             ! rt[i] = 100
    dt      r2
    bf/s    1b
    add     #4, r1
    mov.l   @r5, r3              ! material
    tst     r3, r3
    bt      .Lmr_go
    mov.l   @(32,r3), r0
    mov.w   .Lmr_mask, r1
    tst     r1, r0
    bf      2f
    fldi0   fr1
    fcmp/gt fr2, fr1
    bt      2f
    fcmp/eq fr2, fr1
    bf      .Lmr_early
2:  mov.l   @(4,r3), r1          ! identifier
    tst     r1, r1
    bt      5f
    mov.b   @r1, r0
    cmp/eq  #33, r0              ! '!'
    bt      3f
    add     #-62, r0             ! '>' or '?'
    mov     #1, r1
    cmp/hi  r1, r0
    bt      5f
3:  mov.l   .Lmr_pling, r1
    mov.l   @r1, r1
    tst     r1, r1
    bf      .Lmr_early
5:  mova    .Lmr_eps, r0
    fmov.s  @r0, fr1
    fmov    fr2, fr9
    fabs    fr9
    fcmp/gt fr1, fr9
    bt      .Lmr_go
    fcmp/eq fr1, fr9
    bt      .Lmr_go
.Lmr_early:
    bra     .Lmr_ret
    nop
.Lmr_mask:  .word 0x1800
    .align 2
.Lmr_pling: .long _gPling_materials
.Lmr_eps:   .long 0x34800001     ! 2.384186e-07f
.Lmr_100:   .long 0x42c80000
.Lmr_go:
    fmov    fr2, fr9
    fabs    fr9                  ! |d|
    mov     r5, r1
    add     #4, r1
    fmov.s  @r1+, fr14           ! v0
    fmov.s  @r1+, fr13
    fmov.s  @r1, fr12
    fldi1   fr11
    fldi0   fr15
    mov     r4, r1               ! rays left
    mov     r15, r2              ! t[i]
    mov     r15, r3
    add     #16, r3              ! p[i]
6:  mov     r6, r0
    fmov.s  @r0+, fr5
    fmov.s  @r0+, fr4
    fmov.s  @r0, fr3
    fmov    fr4, fr1
    fsub    fr13, fr1
    fmov    fr5, fr0
    fsub    fr14, fr0
    fmov    fr3, fr10
    fsub    fr12, fr10
    fmul    fr7, fr1
    fmac    fr0, fr8, fr1
    fmov    fr6, fr0
    fmac    fr0, fr10, fr1       ! numerator
    fcmp/gt fr9, fr11            ! BadDiv
    bf      7f
    mova    .Lmr_max, r0
    fmov.s  @r0, fr0
    fmul    fr9, fr0
    fmov    fr1, fr10
    fabs    fr10
    fcmp/gt fr0, fr10
    bf      7f
    bra     .Lmr_ret
    nop
7:  fcmp/gt fr15, fr2
    bf      8f
    mova    .Lmr_001, r0         ! d > 0
    fmov.s  @r0+, fr0
    fcmp/gt fr0, fr1
    bt      11f
    fmov.s  @r0, fr10
    fadd    fr2, fr10
    fmov    fr1, fr0
    fneg    fr0
    fcmp/gt fr10, fr0
    bt      11f
    bra     9f
    nop
8:  mova    .Lmr_m001, r0
    fmov.s  @r0, fr0
    fcmp/gt fr1, fr0
    bt      11f
    mova    .Lmr_003, r0
    fmov.s  @r0, fr0
    fsub    fr2, fr0
    fcmp/gt fr0, fr1
    bt      11f
9:  fdiv    fr2, fr1
    fldi1   fr0
    fneg    fr0
    fcmp/gt fr1, fr0
    fneg    fr1
    bf      10f
    fldi1   fr1                  ! t clamped to 1
10: fmov.s  @r7, fr0             ! p = dir * t + pos
    fmac    fr0, fr1, fr5
    fmov.s  fr1, @r2
    mov     r7, r0
    add     #4, r0
    fmov.s  @r0+, fr0
    fmac    fr0, fr1, fr4
    fmov.s  @r0, fr0
    fmac    fr0, fr1, fr3
    mov     r3, r0
    add     #12, r0
    fmov.s  fr3, @-r0
    fmov.s  fr4, @-r0
    bra     12f
    fmov.s  fr5, @-r0
11: mova    .Lmr_100b, r0
    fmov.s  @r0, fr0
    fmov.s  fr0, @r2
12: add     #4, r2
    add     #12, r3
    dt      r1
    bf/s    6b
    add     #12, r6
    mov     r5, r1               ! dominant axis of the normal
    add     #52, r1
    fmov.s  @r1+, fr8
    fmov.s  @r1+, fr7
    fmov.s  @r1, fr6
    fabs    fr8
    fabs    fr7
    fabs    fr6
    fcmp/gt fr8, fr7
    movt    r2
    fmov    fr8, fr1
    tst     r2, r2
    bt      13f
    fmov    fr7, fr1
13: fcmp/gt fr1, fr6
    bf      14f
    mov     #0, r2               ! drop z
    bra     15f
    mov     #1, r3
14: mov     #1, r1
    xor     r1, r2
    mov     #2, r3
15: shll2   r2                   ! a0 offset
    shll2   r3                   ! a1 offset
    mov     r5, r1
    add     r2, r1
    mov     r5, r0
    add     r3, r0
    add     #4, r1
    fmov.s  @r1, fr13            ! v0[a0]
    add     #12, r1
    fmov.s  @r1, fr8
    add     #12, r1
    fmov.s  @r1, fr10
    add     #4, r0
    fmov.s  @r0, fr14            ! v0[a1]
    add     #12, r0
    fmov.s  @r0, fr9
    add     #12, r0
    fmov.s  @r0, fr11
    fsub    fr13, fr10
    fsub    fr13, fr8
    fsub    fr14, fr9
    fsub    fr14, fr11
    mova    .Lmr_100b, r0
    fmov.s  @r0, fr12
    mova    .Lmr_1p, r0
    fmov.s  @r0, fr15            ! 1.0001
    mov     r15, r1              ! t[i]
    mov     r15, r6
    add     #16, r6
    add     r2, r6               ! &p[i][a0]
    mov     r3, r7
    sub     r2, r7               ! to p[i][a1]
    mov     r15, r3
    add     #84, r3
    mov.l   @r3, r3              ! rt[i]
.Lmr_hit:
    fmov.s  @r1, fr5
    fcmp/eq fr12, fr5
    bt      24f
    fmov.s  @r6, fr3
    mov     r7, r0
    fmov.s  @(r0,r6), fr6
    fmov    fr10, fr1
    fsub    fr13, fr3
    fmul    fr9, fr1
    fsub    fr14, fr6
    fmov    fr3, fr7
    fmul    fr9, fr7
    fneg    fr1
    fmov    fr6, fr0
    fneg    fr7
    fmac    fr0, fr8, fr7        ! s1
    fmov    fr8, fr0
    fmac    fr0, fr11, fr1       ! s2
    fmov    fr7, fr0
    fmov    fr1, fr4
    fabs    fr4
    fmul    fr15, fr4
    fabs    fr0
    fcmp/eq fr0, fr4
    bt      16f
    fcmp/gt fr0, fr4
    bf      24f
16: fldi0   fr0
    fcmp/eq fr0, fr1
    bt      24f
    fdiv    fr1, fr7
    mova    .Lmr_m4, r0
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr7
    bt      17f
    fcmp/eq fr0, fr7
    bf      24f
17: fmul    fr11, fr3
    fmov    fr6, fr0
    fneg    fr3
    fmac    fr0, fr10, fr3       ! s3
    fmov    fr3, fr6
    fabs    fr6
    fcmp/gt fr6, fr4
    bt      18f
    fcmp/eq fr6, fr4
    bf      24f
18: fneg    fr3
    fdiv    fr1, fr3
    fmov.s  @r0, fr0             ! -0.0001
    fcmp/gt fr0, fr3
    bt      19f
    fcmp/eq fr0, fr3
    bf      24f
19: fmov    fr7, fr1
    fadd    fr3, fr1
    fcmp/gt fr1, fr15
    bt      20f
    fcmp/eq fr1, fr15
    bf      24f
20: fmov.s  fr5, @r3             ! hit
    mov     r5, r0
    add     #52, r0
    fmov.s  @r0+, fr0
    fmov.s  @r0+, fr1
    fmov.s  @r0, fr3
    fldi0   fr4
    fcmp/gt fr4, fr2
    bf      21f
    fneg    fr0
    fneg    fr1
    fneg    fr3
21: mov     r15, r0
    add     #80, r0
    mov.l   @r0, r0
    add     #12, r0
    fmov.s  fr3, @-r0
    fmov.s  fr1, @-r0
    fmov.s  fr0, @-r0
24: add     #4, r1
    add     #4, r3
    dt      r4
    bf/s    .Lmr_hit
    add     #12, r6
.Lmr_ret:
    add     #64, r15
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    rts
    fmov.s  @r15+, fr12
    .align 2
.Lmr_max:  .long 0x7f7fffff
.Lmr_001:  .long 0x3a83126f      ! 0.001f
.Lmr_003:  .long 0x3b449ba6      ! 0.003f
.Lmr_m001: .long 0xba83126f
.Lmr_100b: .long 0x42c80000
.Lmr_1p:   .long 0x3f800347      ! 1.0001f
.Lmr_m4:   .long 0xb8d1b717      ! -0.0001f
    .size _MultiRayCheckSingleFace, .-_MultiRayCheckSingleFace
#endif

#ifdef C2_ASM_ActorBoxPick
! int ActorBoxPick(tBounds* bnds, br_actor* ap, br_model* model, br_material* material,
!     @0 tFace_ref* face_list, @4 int max_face, @8 br_matrix34* pMat, @12 callbacks)
! r8 bounds, r9 material, r10 model, r11 max_face, r12 faces taken, r13 actor, r14 matrix.
! Frame: 0..15 outgoing, 16 new bounds (mat, original 20, centre 44, radius 56,
! real 60), 84 mat2, 132 invmat, 180 box to actor, 228 br bounds, 252 mat,
! 300 next child; incoming at 336, 340, 344, 348.

.macro BOX_AT reg, off
    mov     #(\off - 256), \reg
    extu.b  \reg, \reg
    add     r15, \reg
.endm
! r0 = incoming or spilled word at \off (a multiple of 4)
.macro BOX_LOAD off
    mov     #(\off / 4), r0
    shll2   r0
    mov.l   @(r0,r15), r0
.endm
.macro BOX_LEAVE_T
    bf      99f
    bra     LboxpickOut
    nop
99:
.endm
.macro BOX_LEAVE_F
    bt      99f
    bra     LboxpickOut
    nop
99:
.endm
! one column of the actor matrix: the box of the model, moved, against the bounds
! fr11, fr6, fr10 model min; fr9, fr8, fr7 model size
.macro BOX_COLUMN col
    mov     r13, r1
    add     #(44 + \col * 4), r1
    fmov.s  @r1, fr5
    mov     #12, r0
    fmov.s  @(r0,r1), fr4
    mov     #24, r0
    fmov.s  @(r0,r1), fr3
    mov     #36, r0
    fmov.s  @(r0,r1), fr1
    fmov    fr6, fr2
    fmul    fr4, fr2
    fmov    fr11, fr0
    fmac    fr0, fr5, fr2
    fmov    fr10, fr0
    fmac    fr0, fr3, fr2
    fadd    fr1, fr2
    fldi0   fr1
    fcmp/gt fr5, fr1
    bt      1f
    fcmp/eq fr5, fr1
1:  bt/s    2f
    fldi0   fr0
    fmov    fr9, fr1
    fmul    fr5, fr1
2:  fcmp/gt fr4, fr0
    bt      3f
    fcmp/eq fr4, fr0
    bt      3f
    fmov    fr8, fr0
    fmul    fr4, fr0
3:  fadd    fr0, fr1
    fldi0   fr0
    fcmp/gt fr3, fr0
    bt      4f
    fcmp/eq fr3, fr0
    bt      4f
    fmov    fr7, fr0
    fmul    fr3, fr0
4:  fadd    fr0, fr1
    mov     r8, r1
    add     #(44 + \col * 4), r1
    fmov.s  @r1, fr0
    fadd    fr2, fr1
    fcmp/gt fr1, fr0
    BOX_LEAVE_T
    fldi0   fr1
    fcmp/gt fr5, fr1
    bf      5f
    fmov    fr9, fr1
    fmul    fr5, fr1
5:  fldi0   fr5
    fcmp/gt fr4, fr5
    bf      6f
    fmov    fr8, fr5
    fmul    fr4, fr5
6:  fldi0   fr4
    fcmp/gt fr3, fr4
    bf/s    7f
    fadd    fr5, fr1
    fmov    fr7, fr4
    fmul    fr3, fr4
7:  fadd    fr4, fr1
    mov     r8, r1
    add     #(56 + \col * 4), r1
    fadd    fr2, fr1
    fmov.s  @r1, fr2
    fcmp/gt fr2, fr1
    BOX_LEAVE_T
.endm

    .align 2
    .globl _ActorBoxPick
    .type _ActorBoxPick, @function
_ActorBoxPick:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    add     #-100, r15
    add     #-100, r15
    add     #-104, r15
    mov     r4, r8
    mov     r5, r13
    mov.l   @(24,r5), r10
    tst     r10, r10
    bf      1f
    mov     r6, r10
1:  mov.l   @(28,r13), r9
    tst     r9, r9
    bf      2f
    mov     r7, r9
2:  BOX_LOAD 340
    mov     r0, r11
    BOX_LOAD 344
    mov     r0, r14
    mov     r13, r1
    add     #32, r1
    mov.b   @r1, r0
    cmp/eq  #1, r0              ! not drawn
    mov     #0, r12
    BOX_LEAVE_T
    mov.l   @(20,r13), r1
    tst     r1, r1
    bt      1f
    mov.b   @r1, r0
    cmp/eq  #38, r0             ! '&'
    bt      2f
1:  bra     LboxpickType
    nop
2:  tst     r10, r10
    BOX_LEAVE_T
    mov.l   @(8,r13), r0
    tst     r0, r0
    bt      3f
    bra     LboxpickMatrices
    nop
3:  mov     r13, r0
    add     #16, r0
    mov.b   @(2,r0), r0
    cmp/eq  #1, r0
    BOX_LEAVE_F
    mov     r10, r1
    add     #52, r1
    fmov.s  @r1+, fr11
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr10
    fmov.s  @r1+, fr9
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr7
    fsub    fr11, fr9
    fsub    fr6, fr8
    fsub    fr10, fr7
    BOX_COLUMN 0
    BOX_COLUMN 2
    BOX_COLUMN 1

LboxpickMatrices:
    tst     r14, r14
    bt/s    1f
    mov     r13, r1
    BOX_AT  r4, 252
    mov     r1, r5
    add     #44, r5
    mov.l   LboxpickMul, r1
    jsr     @r1
    mov     r14, r6
    bra     2f
    nop
1:  mov     r13, r14
    bra     3f
    add     #44, r14
2:  BOX_AT  r14, 252
3:  BOX_AT  r4, 132
    mov     r13, r5
    mov.l   LboxpickInverse, r1
    jsr     @r1
    add     #44, r5
    mov     r15, r4
    add     #84, r4
    mov.l   @r8, r5
    BOX_AT  r6, 132
    mov.l   LboxpickMul, r1
    jsr     @r1
    nop
    mov     r15, r1
    add     #16, r1
    mov     r15, r2
    add     #84, r2
    mov.l   r2, @r1
    add     #4, r1
    mov     r8, r2
    add     #4, r2
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2, fr1
    fmov.s  fr1, @r1
    mov     r15, r4
    add     #44, r4
    mov     r8, r5
    add     #28, r5
    BOX_AT  r6, 132
    mov.l   LboxpickApply, r1
    jsr     @r1
    nop
    mov     r8, r1
    add     #40, r1
    fmov.s  @r1, fr1
    mov     r15, r1
    add     #56, r1
    fmov.s  fr1, @r1
    mov     r15, r4
    add     #60, r4
    mov     r15, r5
    add     #20, r5
    mov     r15, r6
    mov.l   LboxpickNewBox, r1
    jsr     @r1
    add     #84, r6
    mov.l   @(20,r13), r1
    mov.b   @(1,r1), r0
    add     #-48, r0
    extu.b  r0, r0
    mov     #9, r1
    cmp/hi  r1, r0
    bt      LboxpickEnter
    mov     r15, r4
    add     #60, r4
    mov     r10, r5
    mov.l   LboxpickOverlap, r1
    jsr     @r1
    add     #52, r5
    tst     r0, r0
    BOX_LEAVE_T
    BOX_AT  r4, 132
    mov.l   LboxpickInverse, r1
    jsr     @r1
    mov.l   @r8, r5
    BOX_AT  r4, 180
    mov     r13, r5
    add     #44, r5
    BOX_AT  r6, 132
    mov.l   LboxpickMul, r1
    jsr     @r1
    nop
    BOX_AT  r4, 228
    mov.l   @(24,r13), r5
    add     #52, r5
    BOX_AT  r6, 180
    mov.l   LboxpickNewBox, r1
    jsr     @r1
    nop
    BOX_AT  r4, 228
    mov     r8, r5
    mov.l   LboxpickOverlap, r1
    jsr     @r1
    add     #4, r5
    tst     r0, r0
    BOX_LEAVE_T
    BOX_LOAD 348
    tst     r0, r0
    bt      LboxpickEnter
    mov.l   @(16,r0), r0        ! pull_actor_from_world
    tst     r0, r0
    bt      LboxpickEnter
    jsr     @r0
    mov     r13, r4
    tst     r0, r0
    BOX_LEAVE_F
LboxpickEnter:
    mov     r15, r8
    bra     LboxpickType
    add     #16, r8

    .align 2
LboxpickMul:     .long _BrMatrix34Mul
LboxpickInverse: .long _BrMatrix34LPInverse
LboxpickApply:   .long _BrMatrix34ApplyP
LboxpickNewBox:  .long _GetNewBoundingBox
LboxpickOverlap: .long _BoundsOverlapTest__finteray

LboxpickType:
    mov     r13, r0
    add     #16, r0
    mov.b   @(2,r0), r0
    cmp/eq  #1, r0
    bf      LboxpickBounds
    tst     r10, r10
    BOX_LEAVE_T
    mov.l   LboxpickStop, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      LboxpickChildren
    mov     r8, r4
    add     #44, r4
    mov     r10, r5
    mov.l   LboxpickOverlap2, r1
    jsr     @r1
    add     #52, r5
    tst     r0, r0
    bt      LboxpickChildren
    BOX_LOAD 336
    mov.l   r0, @r15
    mov.l   r11, @(4,r15)
    mov.l   r14, @(8,r15)
    mov     r13, r4
    mov     r8, r5
    mov     r10, r6
    mov.l   LboxpickModel, r1
    jsr     @r1
    mov     r9, r7
    tst     r14, r14
    bt/s    1f
    mov     r0, r12             ! the faces left
    cmp/eq  r11, r12
    bt      1f
    BOX_LOAD 348
    tst     r0, r0
    bt      1f
    mov.l   @(20,r0), r0        ! stop_groovidelic
    tst     r0, r0
    bt      1f
    jsr     @r0
    mov     r13, r4
1:  mov     r11, r0
    sub     r12, r0
    mov     r12, r11
    bra     LboxpickChildren
    mov     r0, r12
LboxpickBounds:
    add     #-5, r0
    extu.b  r0, r0
    mov     #1, r1
    cmp/hi  r1, r0
    bt      LboxpickChildren
    mov     r8, r4
    add     #44, r4
    mov     r13, r1
    add     #64, r1
    mov.l   LboxpickOverlap2, r0
    jsr     @r0
    mov.l   @(28,r1), r5        ! type_data
    tst     r0, r0
    BOX_LEAVE_T
LboxpickChildren:
    mov.l   @(8,r13), r13
    tst     r13, r13
    bt      LboxpickOut
LboxpickChild:
    mov.l   @r13, r1
    mov     #75, r0
    shll2   r0
    mov.l   r1, @(r0,r15)       ! next
    BOX_LOAD 336
    mov     #80, r1
    mul.l   r1, r12
    sts     macl, r1
    add     r1, r0
    mov.l   r0, @r15
    mov.l   r11, @(4,r15)
    mov.l   r14, @(8,r15)
    BOX_LOAD 348
    mov.l   r0, @(12,r15)
    mov     r8, r4
    mov     r13, r5
    mov     r10, r6
    mov.l   LboxpickSelf, r1
    jsr     @r1
    mov     r9, r7
    add     r11, r12
    sub     r0, r12
    mov     r0, r11
    BOX_LOAD 300
    mov     r0, r13
    tst     r13, r13
    bf      LboxpickChild
LboxpickOut:
    mov     r11, r0
    add     #100, r15
    add     #100, r15
    add     #104, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

    .align 2
LboxpickStop:     .long _gActorBoxPick_StopGroovidelics
LboxpickOverlap2: .long _BoundsOverlapTest__finteray
LboxpickModel:    .long _ModelPickBox
LboxpickSelf:     .long _ActorBoxPick
    .size _ActorBoxPick, . - _ActorBoxPick
#endif

#ifdef C2_ASM_FUN_004236a0
! int FUN_004236a0(tPhysics_object* obj, tPhysics_shape* shape, void* slot, int count,
!     @0 max, @4 tCollision_shape_test_data* data, @8 scratch, @12 int* has_collision)
! The edges of the other shape cast through the car's face list.
! r8 edge start / hit, r9 edge end / normal, r10 edge, r11 face, r12 i,
! r13 obj, r14 shape data; fr12 forward dot, fr13 epsilon.
! Frame: 0..19 outgoing, 24 count, 28 faces, 32 face count, 36 slot, 40 has,
! 44 distance, 48 center, 60 forward, 72 reverse, 84 forward normal, 96 forward t,
! 100 reverse normal, 112 reverse t, 116 forward hit, 128 reverse hit,
! 140 relative, 152 local, 164 world, 176 world normal. Incoming at 232.

.macro EDGE_AT reg, off
    .if \off > 127
    mov     #(\off - 256), \reg
    extu.b  \reg, \reg
    add     r15, \reg
    .else
    mov     r15, \reg
    add     #\off, \reg
    .endif
.endm
! RayCastThruFaceList(r4, direction at \dir, normal, t, hit, faces, count)
.macro EDGE_CAST dir, normal, t, hit
    EDGE_AT r5, \dir
    EDGE_AT r6, \normal
    EDGE_AT r7, \t
    EDGE_AT r0, \hit
    mov.l   r0, @r15
    mov.l   @(28,r15), r0
    mov.l   r0, @(4,r15)
    mov.l   @(32,r15), r0
    mov.l   r0, @(8,r15)
    mov.l   Ledge_cast\@, r0
    jsr     @r0
    nop
    bra     93f
    nop
    .align 2
Ledge_cast\@: .long _RayCastThruFaceList
93:
.endm
! fr1 = unit(center - hit) . normal; clobbers r0, r1, r2, fr2, fr6..fr8
.macro EDGE_DOT hit, normal
    EDGE_AT r1, 48
    EDGE_AT r2, \hit
    fmov.s  @r1+, fr7
    fmov.s  @r2+, fr0
    fsub    fr0, fr7
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr0
    fsub    fr0, fr1
    fmov.s  @r1, fr8
    fmov.s  @r2, fr0
    fsub    fr0, fr8
    fmov    fr1, fr2
    fmul    fr1, fr2
    fmov    fr7, fr0
    fmac    fr0, fr7, fr2
    fmov    fr8, fr0
    fmac    fr0, fr8, fr2
    fsqrt   fr2
    fcmp/gt fr13, fr2
    bf      91f
    fldi1   fr6
    fdiv    fr2, fr6
    fmul    fr6, fr7
    fmul    fr6, fr1
    bra     92f
    fmul    fr6, fr8
91: fldi1   fr7
    fldi0   fr1
    fldi0   fr8
92: EDGE_AT r1, \normal
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr6
    fmov.s  @r1, fr0
    fmul    fr6, fr1
    fmac    fr0, fr8, fr1
    fmov    fr2, fr0
    fmac    fr0, fr7, fr1
.endm
! point_flags[the index at \which of the edge] = 1
.macro EDGE_FLAG which
    mov.b   @(\which,r10), r0
    extu.b  r0, r0
    mov.w   Ledge_flags\@, r1   ! 0x180
    add     r1, r0
    shll2   r0
    mov     #1, r1
    bra     93f
    mov.l   r1, @(r0,r14)
Ledge_flags\@: .word 0x0180
93:
.endm

    .align 2
    .globl _FUN_004236a0
    .type _FUN_004236a0, @function
_FUN_004236a0:
    mov.l   @r5, r0
    cmp/eq  #4, r0              ! a sphere has no edges
    bf      1f
    rts
    mov     r7, r0
1:  mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    sts.l   pr, @-r15
    add     #-96, r15
    add     #-96, r15
    mov     r4, r13
    mov.l   r7, @(24,r15)       ! count
    mov.l   r6, @(36,r15)       ! slot
    mov     #59, r0
    shll2   r0                  ! 236: the shape data (has_collision at 244)
    mov.l   @(r0,r15), r14
    add     #8, r0
    mov.l   @(r0,r15), r1
    mov.l   r1, @(40,r15)
    mov.w   Ledge_ofs_start, r0
    mov.w   @(r0,r13), r0
    extu.w  r0, r2
    mov     #80, r1
    mul.l   r1, r2
    sts     macl, r1
    mov.l   Ledge_faces, r0
    add     r0, r1
    mov.l   r1, @(28,r15)
    mov.w   Ledge_ofs_end, r0
    mov.w   @(r0,r13), r0
    extu.w  r0, r0
    sub     r2, r0
    mov.l   r0, @(32,r15)
    mova    Ledge_epsilon, r0
    fmov.s  @r0, fr13
    EDGE_AT r4, 48
    mov     r13, r5
    add     #20, r5
    mov.w   Ledge_ofs_matrix, r6
    mov.l   Ledge_apply, r1
    jsr     @r1
    add     r13, r6
    mov.w   Ledge_ofs_edges, r0
    mov.w   @(r0,r14), r0
    tst     r0, r0
    bf/s    LedgeLoop
    mov     #0, r12
    bra     LedgeOut
    nop

Ledge_ofs_start:  .word 0x0174
Ledge_ofs_end:    .word 0x0176
Ledge_ofs_matrix: .word 0x008c
Ledge_ofs_edges:  .word 0x0702
    .align 2
Ledge_faces:   .long _gFace_list__car
Ledge_apply:   .long _BrMatrix34ApplyP
Ledge_epsilon: .long 0x34800001

LedgeLoop:
    mov     #7, r0
    shll8   r0
    add     #4, r0              ! 0x704: the edge list
    mov.l   @(r0,r14), r10
    mov     r12, r1
    add     r1, r1
    add     r1, r10
    mov     #12, r2
    mov.b   @r10, r0
    extu.b  r0, r0
    mul.l   r2, r0
    sts     macl, r8
    add     r14, r8
    mov.b   @(1,r10), r0
    extu.b  r0, r0
    mul.l   r2, r0
    sts     macl, r9
    add     r14, r9
    ! forward = end - start
    mov     r8, r1
    mov     r9, r2
    EDGE_AT r3, 60
    fmov.s  @r1+, fr2
    fmov.s  @r2+, fr1
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1+, fr2
    fmov.s  @r2+, fr1
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1, fr2
    fmov.s  @r2, fr1
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    mov     r8, r4
    EDGE_CAST 60, 84, 96, 116
    mov     r0, r11
    ! reverse = start - end
    mov     r8, r1
    mov     r9, r2
    EDGE_AT r3, 72
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1, fr1
    fmov.s  @r2, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    tst     r11, r11
    bt      1f
    bra     LedgeForward
    nop
1:
    ! only the way back can hit
    mov     r9, r4
    EDGE_CAST 72, 84, 96, 116
    tst     r0, r0
    bf      1f
    bra     LedgeNext
    nop
1:  mov     r0, r11
    EDGE_DOT 116, 84
    mova    Ledge_near, r0
    fmov.s  @r0, fr2
    fcmp/gt fr2, fr1
    bt      2f
    fcmp/eq fr2, fr1
    bt      2f
    bra     LedgeNext
    nop
2:  EDGE_FLAG 0
    EDGE_AT r8, 116
    EDGE_AT r9, 84
    bra     LedgeApply
    nop
    .align 2
Ledge_near: .long 0x3c23d70a    ! 0.01

LedgeForward:
    EDGE_DOT 116, 84
    fmov    fr1, fr12
    mov     r9, r4
    EDGE_CAST 72, 100, 112, 128
    tst     r0, r0
    bf      LedgeBoth
    mova    Ledge_near2, r0
    fmov.s  @r0, fr1
    fcmp/gt fr1, fr12
    bt      LedgeUseForward
    bra     LedgeNext
    nop
    .align 2
Ledge_near2: .long 0x3c23d70a

LedgeBoth:
    mov     r0, r9              ! the face behind
    EDGE_DOT 128, 100
    mova    Ledge_far, r0
    fmov.s  @r0, fr2
    fcmp/gt fr2, fr12
    bt      1f
    fcmp/eq fr2, fr12
    bf      2f
1:  fcmp/gt fr1, fr12
    bt      LedgeUseForward
    fcmp/eq fr1, fr12
    bt      LedgeUseForward
    bra     LedgeUseReverse
    nop
2:  fcmp/gt fr2, fr1
    bt      LedgeUseReverse
    fcmp/eq fr2, fr1
    bt      LedgeUseReverse
    bra     LedgeNext
    nop
    .align 2
Ledge_far:   .long 0x3d4ccccd   ! 0.05
LedgeUseReverse:
    mov     r9, r11
    EDGE_FLAG 0
    EDGE_AT r8, 128
    EDGE_AT r9, 100
    bra     LedgeApply
    nop
LedgeUseForward:
    EDGE_FLAG 1
    EDGE_AT r8, 116
    EDGE_AT r9, 84

LedgeApply:                     ! r8 hit, r9 normal, r11 face
    mov     r8, r1
    mov.w   Ledge_ofs_pos, r2
    add     r13, r2
    EDGE_AT r3, 140
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1, fr1
    fmov.s  @r2, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    EDGE_AT r4, 152
    EDGE_AT r5, 140
    mov.w   Ledge_ofs_matrix2, r6
    mov.l   Ledge_tapply, r1
    jsr     @r1
    add     r13, r6
    EDGE_AT r4, 164
    EDGE_AT r5, 152
    mov.l   @r13, r6
    mov.l   Ledge_apply2, r1
    jsr     @r1
    add     #44, r6
    mov     r8, r1
    EDGE_AT r2, 164
    fmov.s  @r1+, fr3           ! hit - world
    fmov.s  @r2+, fr0
    fsub    fr0, fr3
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr0
    fsub    fr0, fr1
    fmov.s  @r1, fr4
    fmov.s  @r2, fr0
    fsub    fr0, fr4
    mov     r9, r1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    fmul    fr5, fr1
    fmov    fr3, fr0
    fmac    fr0, fr2, fr1
    fmov    fr4, fr0
    fmac    fr0, fr6, fr1
    EDGE_AT r1, 44
    fmov.s  fr1, @r1
    fldi0   fr2
    fcmp/gt fr2, fr1
    bf      1f
    EDGE_AT r4, 176
    mov     r9, r5
    mov.l   @r13, r6
    mov.l   Ledge_tapply, r1
    jsr     @r1
    add     #44, r6
    mov.l   @(24,r15), r0
    mov.l   r0, @r15
    mov.l   r13, @(4,r15)
    mov     #1, r0
    mov.l   r0, @(8,r15)
    mov.l   r11, @(12,r15)
    mov     #0, r0
    mov.l   r0, @(16,r15)
    mov.l   @(36,r15), r4
    EDGE_AT r5, 152
    EDGE_AT r6, 176
    mov.l   @(44,r15), r7
    mov.l   Ledge_add, r0
    jsr     @r0
    fldi0   fr4
    mov.l   r0, @(24,r15)
1:  mov.l   @(40,r15), r1
    mov     #1, r0
    mov.l   r0, @r1
LedgeNext:
    mov.w   Ledge_ofs_edges2, r0
    mov.w   @(r0,r14), r0
    add     #1, r12
    extu.w  r0, r0
    cmp/ge  r0, r12
    bt      LedgeOut
    bra     LedgeLoop
    nop
LedgeOut:
    mov.l   @(24,r15), r0
    add     #96, r15
    add     #96, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

Ledge_ofs_edges2:  .word 0x0702
Ledge_ofs_pos:     .word 0x00b0
Ledge_ofs_matrix2: .word 0x008c
    .align 2
Ledge_tapply: .long _BrMatrix34TApplyV
Ledge_apply2: .long _BrMatrix34ApplyP
Ledge_add:    .long _FUN_00422fe0
    .size _FUN_004236a0, . - _FUN_004236a0
#endif

#ifdef C2_ASM_FUN_00427870
! int FUN_00427870(body1, body2, shape1, shape2, vertices1, vertices2,
!                  count1, count2, records, record_count, arg11)
! r8 r9 bodies, r10 r11 shapes, r12 r13 vertex lists, r14 record count.
! Frame: 0 outgoing args, 28 collided, 32 centre, 44 offset, 56 centre moved,
! 68 in body 2, 80 normal, 92 normal moved, 104 codes of list 1, 168 of list 2
.macro BP_FRAME offset, reg
    mov     r15, \reg
    add     #\offset, \reg
.endm
.macro BP_FRAME2 first, second, reg
    mov     r15, \reg
    add     #\first, \reg
    add     #\second, \reg
.endm
.macro BP_MATRIX body, reg
    mov     \body, \reg
    add     #70, \reg
    add     #70, \reg
.endm
! incoming argument n (0 = vertices1) into reg
.macro BP_IN n, reg
    mov.w   Lbp_in\@, r0
    bra     90f
    nop
Lbp_in\@: .word 268 + 4 * \n
90: mov.l   @(r0,r15), \reg
.endm
.macro BP_F base, offset, freg
    mov     \base, r1
    add     #\offset, r1
    fmov.s  @r1, \freg
.endm
! one outcode bit: T set when either end is on the inner side
.macro BP_ABOVE a, b, limit
    fcmp/gt \limit, \a
    bt      91f
    fcmp/eq \limit, \a
    bt      91f
    fcmp/gt \limit, \b
    bt      91f
    fcmp/eq \limit, \b
91: rotcl   r0
.endm
.macro BP_BELOW a, b, limit
    fcmp/gt \a, \limit
    bt      92f
    fcmp/eq \a, \limit
    bt      92f
    fcmp/gt \b, \limit
    bt      92f
    fcmp/eq \b, \limit
92: rotcl   r0
.endm

.text
.align 2
.globl _FUN_00427870
.type _FUN_00427870, @function
_FUN_00427870:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    sts.l   pr, @-r15
    add     #-116, r15
    add     #-116, r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov     r7, r11
    BP_IN   0, r12
    BP_IN   1, r13
    BP_IN   5, r14
    ! second list against the first box
    mov     r13, r4
    BP_IN   3, r5
    BP_FRAME2 84, 84, r6
    bsr     LbpCodes
    mov     r10, r7
    tst     r0, r0
    bf      1f
    mov     r12, r4
    BP_IN   2, r5
    BP_FRAME 104, r6
    bsr     LbpCodes
    mov     r11, r7
    tst     r0, r0
    bt      2f
1:  bra     LbpReturn
    mov     r14, r0
2:  mov.w   Lbp_flags, r0
    mov.l   @(r0,r8), r1
    mov.l   @(r0,r9), r2
    or      r2, r1
    mov.w   Lbp_wants, r2
    tst     r2, r1
    bf      LbpDeep
    bra     LbpShallow
    nop
Lbp_flags: .word 0x19c
Lbp_wants: .word 0x100
.align 2

    ! r4 vertex pairs, r5 count, r6 codes, r7 box: r0 = bits all share
LbpCodes:
    cmp/pl  r5
    mov.w   Lbp_all, r2
    bf      4f
    BP_F    r7, 4, fr6
    BP_F    r7, 8, fr7
    BP_F    r7, 12, fr8
    BP_F    r7, 16, fr9
    BP_F    r7, 20, fr10
    BP_F    r7, 24, fr11
    mova    Lbp_margin, r0
    fmov.s  @r0, fr1
    fsub    fr1, fr6
    fsub    fr1, fr7
    fsub    fr1, fr8
    fadd    fr1, fr9
    fadd    fr1, fr10
    fadd    fr1, fr11
3:  fmov.s  @r4+, fr0
    fmov.s  @r4+, fr1
    fmov.s  @r4+, fr2
    fmov.s  @r4+, fr3
    fmov.s  @r4+, fr4
    fmov.s  @r4+, fr5
    mov     #0, r0
    BP_BELOW fr2, fr5, fr11
    BP_BELOW fr1, fr4, fr10
    BP_BELOW fr0, fr3, fr9
    BP_ABOVE fr2, fr5, fr8
    BP_ABOVE fr1, fr4, fr7
    BP_ABOVE fr0, fr3, fr6
    not     r0, r0
    and     #63, r0
    mov.b   r0, @r6
    add     #1, r6
    dt      r5
    bf/s    3b
    and     r0, r2
4:  rts
    mov     r2, r0
Lbp_all:    .word 0x00ff
.align 2
Lbp_margin: .long 0x3ba3d70a

    ! boxes already inside each other: push apart along the centre line
LbpDeep:
    mova    Lbp_half, r0
    fmov.s  @r0, fr12
    BP_FRAME 32, r5
    BP_F    r8, 36, fr1
    BP_F    r8, 48, fr2
    fadd    fr2, fr1
    fmul    fr12, fr1
    fmov.s  fr1, @r5
    BP_F    r8, 40, fr1
    BP_F    r8, 52, fr2
    fadd    fr2, fr1
    fmul    fr12, fr1
    BP_FRAME 36, r1
    fmov.s  fr1, @r1
    BP_F    r8, 44, fr1
    BP_F    r8, 56, fr2
    fadd    fr2, fr1
    fmul    fr12, fr1
    BP_FRAME 40, r1
    fmov.s  fr1, @r1
    BP_FRAME 56, r4
    BP_MATRIX r8, r6
    mov.l   Lbp_applyp, r1
    jsr     @r1
    nop
    BP_FRAME 56, r2
    BP_FRAME 44, r5
    BP_MATRIX r9, r3
    add     #36, r3
    mov     r5, r1
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2, fr1
    fmov.s  @r3, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    BP_FRAME 68, r4
    BP_MATRIX r9, r6
    mov.l   Lbp_tapply, r1
    jsr     @r1
    nop
    BP_FRAME 68, r2
    BP_F    r9, 36, fr0
    BP_F    r9, 48, fr1
    fadd    fr1, fr0
    fmov.s  @r2+, fr3
    fneg    fr0
    fmac    fr0, fr12, fr3
    BP_F    r9, 52, fr1
    BP_F    r9, 40, fr0
    fadd    fr1, fr0
    fmov.s  @r2+, fr5
    fneg    fr0
    fmac    fr0, fr12, fr5
    BP_F    r9, 56, fr1
    BP_F    r9, 44, fr0
    fadd    fr1, fr0
    fmov.s  @r2, fr2
    fneg    fr0
    fmac    fr0, fr12, fr2
    fmov    fr5, fr1
    fmul    fr5, fr1
    fmov    fr3, fr0
    fmac    fr0, fr3, fr1
    mov.l   Lbp_tiny, r1
    fmov.s  @r1, fr4
    fmov    fr2, fr0
    fmac    fr0, fr2, fr1
    fsqrt   fr1
    fcmp/gt fr1, fr4
    bt      1f
    fcmp/eq fr1, fr4
    bt      1f
    mov.l   Lbp_unit, r1
    fmov.s  @r1, fr4
    fdiv    fr1, fr4
    fmov    fr5, fr1
    fmul    fr4, fr3
    fmul    fr4, fr1
    bra     2f
    fmul    fr4, fr2
1:  fldi1   fr3
    fldi0   fr1
    fldi0   fr2
2:  BP_FRAME 80, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    mov     #0, r1
    mov.l   r1, @(28,r15)
    ! first body's corners against the second
    mov.l   r12, @r15
    BP_IN   4, r1
    mov.l   r1, @(4,r15)
    mov.l   r14, @(8,r15)
    BP_IN   6, r1
    mov.l   r1, @(12,r15)
    BP_FRAME 104, r1
    mov.l   r1, @(16,r15)
    BP_FRAME 28, r1
    mov.l   r1, @(20,r15)
    BP_FRAME 80, r1
    mov.l   r1, @(24,r15)
    mov     r8, r4
    mov     r9, r5
    mov     r10, r6
    mov.l   Lbp_corners, r1
    jsr     @r1
    mov     r11, r7
    mov.l   r0, @(8,r15)        ! the count so far, for the second call
    BP_FRAME 92, r4
    BP_FRAME 80, r5
    BP_MATRIX r8, r6
    mov.l   Lbp_apply, r1
    jsr     @r1
    nop
    BP_FRAME 80, r4
    BP_FRAME 92, r5
    BP_MATRIX r9, r6
    mov.l   Lbp_tapply, r1
    jsr     @r1
    nop
    BP_FRAME 80, r1
    fmov.s  @r1, fr1
    fneg    fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fneg    fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fneg    fr1
    fmov.s  fr1, @r1
    ! and the other way round
    mov.l   r13, @r15
    BP_IN   4, r1
    mov.l   r1, @(4,r15)
    BP_IN   6, r1
    mov.l   r1, @(12,r15)
    BP_FRAME2 84, 84, r1
    mov.l   r1, @(16,r15)
    BP_FRAME 28, r1
    mov.l   r1, @(20,r15)
    BP_FRAME 80, r1
    mov.l   r1, @(24,r15)
    mov     r9, r4
    mov     r8, r5
    mov     r11, r6
    mov.l   Lbp_corners, r1
    jsr     @r1
    mov     r10, r7
    mov.l   @(28,r15), r1
    tst     r1, r1
    bt      LbpShallow
    mov     r0, r3
    mov.w   Lbp_flags2, r0
    mov.w   Lbp_hit, r2
    mov.l   @(r0,r8), r1
    or      r2, r1
    mov.l   r1, @(r0,r8)
    mov.l   @(r0,r9), r1
    or      r2, r1
    mov.l   r1, @(r0,r9)
    mov.w   Lbp_parent, r0
    mov.l   @(r0,r8), r1
    tst     r1, r1
    bt      3f
    mov.l   @(r0,r9), r2
    cmp/eq  r2, r1
    bf      3f
    mov     r14, r3
3:  bra     LbpReturn
    mov     r3, r0
.align 2
Lbp_applyp:  .long _BrMatrix34ApplyP
Lbp_tapply:  .long _BrMatrix34TApplyV
Lbp_apply:   .long _BrMatrix34ApplyV
Lbp_corners: .long _FUN_00427fd0
Lbp_tiny:    .long _gFLOAT_005899a8
Lbp_unit:    .long _gDouble_005899b0
Lbp_half:    .long 0x3f000000
Lbp_flags2:  .word 0x19c
Lbp_hit:     .word 0x200
Lbp_parent:  .word 0x228
.align 2

LbpShallow:
    mov.l   @r11, r0
    cmp/eq  #2, r0
    bt      1f
    BP_IN   2, r1
    mov.l   r1, @r15
    BP_IN   4, r1
    mov.l   r1, @(4,r15)
    mov.l   r14, @(8,r15)
    BP_IN   6, r1
    mov.l   r1, @(12,r15)
    BP_FRAME 104, r1
    mov.l   r1, @(16,r15)
    lds     r12, fpul
    fsts    fpul, fr4
    mov     r8, r4
    mov     r9, r5
    mov     r10, r6
    mov.l   Lbp_faces, r1
    jsr     @r1
    mov     r11, r7
    bra     2f
    mov     r0, r2
1:  mov     r14, r2
2:  mov.l   @r10, r0
    cmp/eq  #2, r0
    bt      3f
    mov.l   r2, @(8,r15)
    BP_IN   3, r1
    mov.l   r1, @r15
    BP_IN   4, r1
    mov.l   r1, @(4,r15)
    BP_IN   6, r1
    mov.l   r1, @(12,r15)
    BP_FRAME2 84, 84, r1
    mov.l   r1, @(16,r15)
    lds     r13, fpul
    fsts    fpul, fr4
    mov     r9, r4
    mov     r8, r5
    mov     r11, r6
    mov.l   Lbp_faces, r1
    jsr     @r1
    mov     r10, r7
    mov     r0, r2
3:  ! r2 records now: the last pass starts from whoever made the first new one
    tst     r2, r2
    bt/s    4f
    mov.l   r2, @(12,r15)
    BP_IN   4, r1
    mov     #96, r3
    mul.l   r3, r14
    sts     macl, r3
    add     r1, r3
    mov.l   @(4,r3), r1
    cmp/eq  r8, r1
    bt      4f
    mov.l   r13, @r15
    mov.l   r12, @(4,r15)
    BP_FRAME2 84, 84, r1
    mov.l   r1, @(20,r15)
    BP_FRAME 104, r1
    mov.l   r1, @(24,r15)
    mov     r9, r4
    mov     r8, r5
    mov     r11, r6
    bra     5f
    mov     r10, r7
4:  mov.l   r12, @r15
    mov.l   r13, @(4,r15)
    BP_FRAME 104, r1
    mov.l   r1, @(20,r15)
    BP_FRAME2 84, 84, r1
    mov.l   r1, @(24,r15)
    mov     r8, r4
    mov     r9, r5
    mov     r10, r6
    mov     r11, r7
5:  BP_IN   4, r1
    mov.l   r1, @(8,r15)
    BP_IN   6, r1
    mov.l   r1, @(16,r15)
    mov.l   Lbp_finish, r1
    jsr     @r1
    nop
LbpReturn:
    add     #116, r15
    add     #116, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
.align 2
Lbp_faces:  .long _FUN_00428530
Lbp_finish: .long _FUN_004287a0
.size _FUN_00427870, . - _FUN_00427870
#endif
