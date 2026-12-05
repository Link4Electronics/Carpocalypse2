! Pedestrian and opponent loops (Dreamcast). C references: ../pedestrn.c and
! ../opponent.c, which also assert the struct offsets used here.
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCPedCull
! int DCPedCull(tPedestrian* ped, int count, const tDCPed_cull* a)
! a: cam xyz, process, process inner, popup, popup inner (floats), then
!    time, nearness, walking action, max scared, stride, scared list (words)
! Sets or clears flags bit 0 of every pedestrian; returns the scared count.
    .align 2
    .globl _DCPedCull
    .type _DCPedCull, @function
_DCPedCull:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    cmp/pl  r5
    bt/s    1f
    mov     #0, r10             ! (delay slot) scared so far
    bra     .Lcdone
    nop
1:  fmov.s  @r6+, fr4           ! camera
    fmov.s  @r6+, fr5
    fmov.s  @r6+, fr6
    fmov.s  @r6+, fr7           ! process distance
    fmov.s  @r6+, fr8           ! process distance, vertical
    fmov.s  @r6+, fr9           ! popup distance
    fmov.s  @r6+, fr10          ! popup distance, vertical
    mov.l   @r6+, r1            ! time
    mov.l   @r6+, r2            ! nearness
    mov.l   @r6+, r3            ! walking
    mov.l   @r6+, r7            ! max scared
    mov.l   @r6+, r9            ! stride
    mov.l   @r6, r8             ! scared list
.Lcped:
    mov     r4, r0
    add     r9, r0
    pref    @r0                 ! the next pedestrian
    mov.w   @(8,r4), r0         ! flags
    extu.w  r0, r11
    mov     r4, r13
    add     #28, r13            ! position
    fmov.s  @r13+, fr0
    fmov.s  @r13+, fr1
    fmov.s  @r13, fr2
    fmov    fr4, fr3
    fsub    fr0, fr3
    fabs    fr3                 ! |dx|
    fmov    fr5, fr11
    fsub    fr1, fr11
    fabs    fr11                ! |dy|
    fmov    fr6, fr0
    fsub    fr2, fr0
    fabs    fr0                 ! |dz|
    mov     r11, r0
    tst     #0x80, r0
    bf      .Lcfar
    fcmp/gt fr7, fr3
    bt      .Lcfar
    fcmp/eq fr7, fr3
    bt      .Lcfar
    fcmp/gt fr8, fr11
    bt      .Lcfar
    fcmp/eq fr8, fr11
    bt      .Lcfar
    fcmp/gt fr7, fr0
    bt      .Lcfar
    fcmp/eq fr7, fr0
    bf      .Lcpopup
.Lcfar:
    mov.l   @(12,r4), r13       ! cache entry
    tst     r13, r13
    bt      .Lcoff
    mov     r13, r12
    add     #70, r12
    add     #70, r12
    mov.l   @r12, r12           ! field_0x8c
    tst     r12, r12
    bt      .Lcoff
    mov     r1, r13
    sub     r12, r13
    mov.w   .L7500, r12
    cmp/hs  r12, r13            ! unsigned: time - then >= 7500
    bt      .Lcoff
.Lcpopup:
    mov     r11, r0
    tst     #1, r0
    bf      .Lcon
    tst     r2, r2
    bf      .Lcon
    fcmp/gt fr3, fr9
    bt      1f
    fcmp/eq fr9, fr3
    bf      .Lcon
1:  fcmp/gt fr11, fr10
    bt      2f
    fcmp/eq fr10, fr11
    bf      .Lcon
2:  fcmp/gt fr0, fr9
    bt      .Lcoff
    fcmp/eq fr9, fr0
    bf      .Lcon
.Lcoff:
    mov     #-2, r0
    bra     .Lcstore
    and     r0, r11             ! (delay slot)
.Lcon:
    mov     #1, r0
    or      r0, r11
    cmp/ge  r7, r10
    bt      .Lcstore
    mov.l   @(16,r4), r0        ! action
    cmp/eq  r3, r0
    bf      .Lcstore
    mov.l   r4, @r8
    add     #4, r8
    add     #1, r10
.Lcstore:
    mov     r11, r0
    mov.w   r0, @(8,r4)
    dt      r5
    bt/s    .Lcdone
    add     r9, r4              ! (delay slot)
    bra     .Lcped
    nop
.Lcdone:
    mov     r10, r0
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8           ! (delay slot)
.L7500:
    .word   7500
    .size _DCPedCull, .-_DCPedCull
#endif

#ifdef C2_ASM_DCPedSkip
! int DCPedSkip(const tPedestrian* ped, int n, int replay, int stride)
! Index of the first pedestrian the second loop of MungePedestrians has work
! for (active, or outside a replay still renderable), or n.
    .align 2
    .globl _DCPedSkip
    .type _DCPedSkip, @function
_DCPedSkip:
    cmp/pl  r5
    bf/s    .Lsnone
    mov     r5, r2              ! (delay slot) n
.Lsped:
    mov     r4, r0
    add     r7, r0
    pref    @r0
    mov.w   @(8,r4), r0         ! flags
    tst     #1, r0
    bf      .Lsfound
    tst     r6, r6
    bf      .Lsnext
    mov.l   @r4, r1             ! character
    mov.b   @(4,r1), r0         ! field_0x4, signed
    cmp/pz  r0
    bt      .Lsfound
.Lsnext:
    dt      r5
    bf/s    .Lsped
    add     r7, r4              ! (delay slot)
.Lsnone:
    rts
    mov     r2, r0              ! (delay slot)
.Lsfound:
    mov     r2, r0
    rts
    sub     r5, r0              ! (delay slot)
    .size _DCPedSkip, .-_DCPedSkip
#endif

#ifdef C2_ASM_DCSectionScan
! void DCSectionScan(tDCSection_scan* s)
! words: 0 actor, 4 weight, 8 trail nodes (or 0), 12 sections, 16 path nodes,
! 20 count, 24 &node, 28 &section, 32 &t, 36 section stride, 40 node stride,
! 44 closest, 48 distance of the projected section, 52 nearest section
! The FMUL / FMAC order is the one GCC gives the C loop.
    .align 2
    .globl _DCSectionScan
    .type _DCSectionScan, @function
_DCSectionScan:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    mov.l   @r4, r1             ! actor
    mov     r4, r0
    add     #4, r0
    fmov.s  @r0, fr4            ! weight
    mov.l   @(8,r4), r2         ! trail
    mov.l   @(12,r4), r3        ! sections
    mov.l   @(16,r4), r5        ! nodes
    mov.l   @(20,r4), r6        ! count
    mov.l   @(24,r4), r7
    mov.l   @(28,r4), r8
    mov.l   @(32,r4), r9
    mov.l   @(36,r4), r11
    mov.l   @(40,r4), r12
    mov     r4, r0
    add     #44, r0
    fmov.s  @r0+, fr5           ! closest
    fmov.s  @r0, fr6
    mova    .Lmin, r0
    fmov.s  @r0, fr7            ! 0.0001
    cmp/pl  r6
    bt/s    .Lqloop
    mov     #0, r10             ! (delay slot) section number
    bra     .Lqdone
    nop
.Lqloop:
    tst     r2, r2
    bt      .Lqai
    mov     r2, r13             ! start = trail + section, finish the next
    mov     r2, r14
    add     #12, r14
    bra     .Lqnodes
    add     #12, r2             ! (delay slot)
.Lqai:
    mov.w   @r3, r0
    extu.w  r0, r0
    mul.l   r12, r0
    sts     macl, r13
    mov.w   @(2,r3), r0
    extu.w  r0, r0
    mul.l   r12, r0
    sts     macl, r14
    add     r5, r13
    add     r5, r14
.Lqnodes:
    fmov.s  @r1+, fr1           ! p = actor - start, a = finish - start
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    add     #-8, r1
    fmov.s  @r13+, fr0
    fmov.s  @r14+, fr8
    fsub    fr0, fr1
    fsub    fr0, fr8
    fmov.s  @r13+, fr0
    fmov.s  @r14+, fr9
    fsub    fr0, fr2
    fsub    fr0, fr9
    fmov.s  @r13, fr0
    fmov.s  @r14, fr10
    fsub    fr0, fr3
    fsub    fr0, fr10
    fmul    fr4, fr2            ! heights weighted
    fmul    fr4, fr9
    fmov    fr2, fr11           ! |p - a|^2
    fsub    fr9, fr11
    fmul    fr11, fr11
    fmov    fr1, fr0
    fsub    fr8, fr0
    fmac    fr0, fr0, fr11
    fmov    fr3, fr0
    fsub    fr10, fr0
    fmac    fr0, fr0, fr11
    fcmp/gt fr11, fr5           ! T: closer than the closest
    bf      .Lqstart
    fmov    fr11, fr5
    tst     r2, r2
    bf/s    1f
    mov     r10, r0             ! (delay slot) car trail: the section number
    mov.w   @(2,r3), r0         ! else the finish node
1:  mov.w   r0, @r7
    mov.l   r10, @(52,r4)
.Lqstart:
    fmov    fr2, fr11           ! |p|^2
    fmul    fr2, fr11
    fmov    fr1, fr0
    fmac    fr0, fr1, fr11
    fmov    fr3, fr0
    fmac    fr0, fr3, fr11
    fcmp/gt fr11, fr5
    bf      .Lqproject
    fmov    fr11, fr5
    tst     r2, r2
    bt/s    1f
    mov     r10, r0             ! (delay slot)
    bra     2f
    add     #1, r0              ! (delay slot) car trail: the next number
1:  mov.w   @r3, r0             ! else the start node
2:  mov.w   r0, @r7
    mov.l   r10, @(52,r4)
.Lqproject:
    fmov    fr9, fr12           ! |a|^2
    fmul    fr9, fr12
    fmov    fr8, fr0
    fmac    fr0, fr8, fr12
    fmov    fr10, fr0
    fmac    fr0, fr10, fr12
    fcmp/gt fr7, fr12
    bt      1f
    fcmp/eq fr7, fr12
    bf      .Lqnext
1:  fmul    fr9, fr2            ! t = p . a / |a|^2
    fmov    fr8, fr0
    fmac    fr0, fr1, fr2
    fmov    fr10, fr0
    fmac    fr0, fr3, fr2
    fdiv    fr12, fr2
    fldi0   fr0
    fcmp/gt fr0, fr2
    bt      2f
    fcmp/eq fr0, fr2
    bf      .Lqnext
2:  fldi1   fr0
    fcmp/gt fr2, fr0
    bt      3f
    fcmp/eq fr0, fr2
    bf      .Lqnext
3:  mov.w   r10, @r8
    fmov.s  fr2, @r9
    fmov    fr11, fr6
.Lqnext:
    add     r11, r3
    add     #1, r10
    cmp/ge  r6, r10
    bt      .Lqdone
    bra     .Lqloop
    nop
.Lqdone:
    mov     r4, r0
    add     #52, r0
    fmov.s  fr6, @-r0           ! offset 48
    fmov.s  fr5, @-r0           ! offset 44
    fmov.s  @r15+, fr12
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8           ! (delay slot)
    .align 2
.Lmin:
    .long   0x38d1b717          ! 0.0001f
    .size _DCSectionScan, .-_DCSectionScan
#endif

#ifdef C2_ASM_SetBoner
! void SetBoner(tPed_character_instance* ped /* r4 */, br_matrix34* mat /* r5 */,
!     br_matrix34* parent /* r6 */, br_matrix34* post /* r7 */, tU8 x, tU8 y,
!     tU8 z, br_vector3* pivot, br_vector3* offset   -- the last five on the stack)
! A bone's matrix: its rotation, about the pivot, placed on the parent bone.
! r8 parent, r9 mat, r11 pivot, r12 offset, r13 post. Frame: 0 the fifth
! argument of FUN_004d6c10; x, y, z at 40, 44, 48, pivot 52, offset 56.

! r1-r3 walk down the columns of mat's rows 0-2, r4-r7 down the parent's rows
! 0-3, r10 along mat's row 3
.macro BONE_POINTERS
    mov     r9, r1
    mov     r9, r2
    add     #12, r2
    mov     r9, r3
    add     #24, r3
    mov     r9, r10
    add     #36, r10
    mov     r8, r4
    mov     r8, r5
    add     #12, r5
    mov     r8, r6
    add     #24, r6
    mov     r8, r7
    add     #36, r7
.endm

! offset into fr4-fr6
.macro BONE_OFFSET
    mov     r12, r0
    fmov.s  @r0+, fr4
    fmov.s  @r0+, fr5
    fmov.s  @r0, fr6
.endm

    .align 2
    .globl _SetBoner
    .type _SetBoner, @function
_SetBoner:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    sts.l   pr, @-r15
    add     #-12, r15
    mov     r6, r8
    mov     r5, r9
    mov     r7, r13
    mov.l   @(52,r15), r11      ! pivot
    mov.l   @(56,r15), r12      ! offset
    mov.l   LbonerMutant, r1
    fmov.s  @r1, fr2
    fldi0   fr1
    fcmp/eq fr1, fr2
    bt      1f
    mov     r15, r1
    add     #40, r1             ! &x
    mov     r1, r6
    add     #8, r1
    mov.l   r1, @r15            ! &z
    mov     r6, r7
    add     #4, r7              ! &y
    mov.l   LbonerMutate, r1
    jsr     @r1
    nop
1:  mov     r15, r1
    add     #40, r1
    mov.l   @r1+, r5
    mov.l   @r1+, r6
    mov.l   @r1, r7
    extu.b  r5, r5
    extu.b  r6, r6
    mov     r9, r4
    mov.l   LbonerRotation, r1
    jsr     @r1
    extu.b  r7, r7
    tst     r13, r13
    mov     r11, r0
    fmov.s  @r0+, fr7           ! -pivot into fr7-fr9
    fmov.s  @r0+, fr8
    fmov.s  @r0, fr9
    fneg    fr7
    fneg    fr8
    bf.s    LbonerPost
    fneg    fr9

    ! mat[3] = offset . parent + (-pivot) . mat + parent[3]
    BONE_OFFSET
    BONE_POINTERS
    fmov.s  @r6+, fr2           ! column 0
    fmov    fr6, fr1
    fmul    fr2, fr1
    fmov.s  @r4+, fr2
    fmov    fr4, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r5+, fr2
    fmov    fr5, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r1+, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r3+, fr2
    fmov    fr9, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r2+, fr2
    fmov    fr8, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r7+, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmov.s  @r2+, fr2           ! column 1
    fmov    fr8, fr1
    fmul    fr2, fr1
    fmov.s  @r1+, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r3+, fr2
    fmov    fr9, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r4+, fr0
    fmac    fr0, fr4, fr1
    fmov.s  @r5+, fr2
    fmov    fr5, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r6+, fr2
    fmov    fr6, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r7+, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmov.s  @r5, fr2            ! column 2
    fmov    fr5, fr1
    fmul    fr2, fr1
    fmov.s  @r4, fr0
    fmac    fr0, fr4, fr1
    fmov.s  @r6, fr2
    fmov    fr6, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r1, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r3, fr2
    fmov    fr9, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r2, fr2
    fmov    fr8, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r7, fr2
    fadd    fr2, fr1
    bra     LbonerOut
    fmov.s  fr1, @r10

LbonerPost:
    ! mat[3] = (-pivot) . mat, then through post, then onto the parent
    BONE_POINTERS
    fmov.s  @r3+, fr2           ! column 0
    fmov    fr9, fr1
    fmul    fr2, fr1
    fmov.s  @r1+, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r2+, fr2
    fmov    fr8, fr0
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmov.s  @r2+, fr2           ! column 1
    fmov    fr8, fr1
    fmul    fr2, fr1
    fmov.s  @r1+, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r3+, fr2
    fmov    fr9, fr0
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmov.s  @r3, fr2            ! column 2
    fmov    fr9, fr1
    fmul    fr2, fr1
    fmov.s  @r1, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r2, fr2
    fmov    fr8, fr0
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r10
    mov     r13, r5
    mov.l   LbonerMatrixPost, r1
    jsr     @r1
    mov     r9, r4
    BONE_OFFSET
    BONE_POINTERS
    fmov.s  @r6+, fr2           ! column 0
    fmov    fr6, fr1
    fmul    fr2, fr1
    fmov.s  @r4+, fr2
    fmov    fr4, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r5+, fr2
    fmov    fr5, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r7+, fr2
    fadd    fr2, fr1
    fmov.s  @r10, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmov.s  @r5+, fr1           ! column 1
    fmul    fr5, fr1
    fmov.s  @r4+, fr0
    fmac    fr0, fr4, fr1
    fmov.s  @r6+, fr2
    fmov    fr6, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r7+, fr2
    fadd    fr2, fr1
    fmov.s  @r10, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmov.s  @r5, fr1            ! column 2
    fmul    fr5, fr1
    fmov.s  @r4, fr0
    fmac    fr0, fr4, fr1
    fmov.s  @r6, fr2
    fmov    fr6, fr0
    fmac    fr0, fr2, fr1
    fmov.s  @r7, fr2
    fadd    fr2, fr1
    fmov.s  @r10, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r10
LbonerOut:
    add     #12, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
LbonerMutant:       .long _gMutant_speed
LbonerMutate:       .long _FUN_004d6c10
LbonerRotation:     .long _MakeRotationMatrix
LbonerMatrixPost:   .long _BrMatrix34Post
#endif

#ifdef C2_ASM_RecacheAndSetFace
! tPed_face_cache_0x34* RecacheAndSetFace(tPedestrian* ped /* r4 */, int* cached /* r5 */,
!     int* changed /* r6 */, br_vector3* v /* r7 */, int force, tU32 time /* stack */)
! r8 face cache, r9 cached, r10 changed, r11 cache slot, r12 character,
! r13 the character's position (matrix row 3)
    .align 2
    .globl _RecacheAndSetFace
    .type _RecacheAndSetFace, @function
_RecacheAndSetFace:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    sts.l   pr, @-r15           ! force at 28, time at 32
    mov     #0, r1
    mov     r5, r9
    mov     r6, r10
    mov.l   r1, @r9
    mov.l   r1, @r10
    mov.l   @r4, r12
    mov.b   @(4,r12), r0
    cmp/pz  r0
    bf      3f
    mov.w   Lrecache_e8, r1
    add     r12, r1
    mov.l   @r1, r13            ! the matrix of its own
    tst     r13, r13
    bf      4f
    shll2   r0                  ! else the form's actor for this set
    add     r0, r0
    mov.l   @r12, r1
    mov.l   @(40,r1), r1
    mov.l   @(48,r1), r1
    add     r0, r1
    mov.l   @(4,r1), r1
    mov.l   @r1, r13
3:  bf      5f                  ! T clear: field_0x4 < 0
    add     #44, r13
    bra     4f
    nop
5:  mov     r12, r13
    add     #44, r13
4:  add     #36, r13
    mov.l   @(12,r4), r11
    mov     r11, r1
    add     #124, r1
    mov.l   @(52,r1), r8        ! field_0xb0
    mov.l   @(28,r15), r0
    tst     r0, r0
    bf      LrecacheFill
    tst     r8, r8
    bt      LrecacheFill
    mov.l   Lrecache_margin, r1
    fmov.s  @r1, fr3
    mov     r13, r3
    mov     r8, r2
    add     #36, r2             ! bounds max
    fmov.s  @r3+, fr1
    fmov.s  @r2+, fr0
    fmov    fr1, fr4
    fsub    fr0, fr4
    fcmp/gt fr3, fr4
    bt      LrecacheFill
    fmov.s  @r3+, fr6
    fmov.s  @r2+, fr0
    fmov    fr6, fr4
    fsub    fr0, fr4
    fcmp/gt fr3, fr4
    bt      LrecacheFill
    fmov.s  @r3, fr2
    fmov.s  @r2, fr0
    fmov    fr2, fr4
    fsub    fr0, fr4
    fcmp/gt fr3, fr4
    bt      LrecacheFill
    mov     r8, r2
    add     #24, r2             ! bounds min
    fmov.s  @r2+, fr0
    fsub    fr1, fr0
    fcmp/gt fr3, fr0
    bt      LrecacheFill
    fmov.s  @r2+, fr0
    fsub    fr6, fr0
    fcmp/gt fr3, fr0
    bt      LrecacheFill
    fmov.s  @r2, fr0
    fsub    fr2, fr0
    fcmp/gt fr3, fr0
    bf      LrecacheFace
LrecacheFill:
    mov     r7, r5
    mov.l   Lrecache_cache, r1
    jsr     @r1
    mov.l   @(32,r15), r6
    mov     r11, r1
    add     #124, r1
    mov.l   @(52,r1), r8
    tst     r8, r8
    mov     #-1, r1
    negc    r1, r1              ! face cache != NULL
    mov.l   r1, @r9
    mov     #1, r1
    bra     LrecacheOut
    mov.l   r1, @r10
    .align 2
Lrecache_e8:        .word 0xe8

LrecacheFace:
    ! is it still over the face it stood on?  (x and z only)
    mov.l   @(48,r8), r1
    tst     r1, r1
    bt      LrecacheCast
    mov     r1, r3
    add     #4, r3
    fmov.s  @r3+, fr4           ! v0 x
    add     #4, r3
    fmov.s  @r3+, fr7           ! v0 z
    fmov.s  @r3+, fr10          ! v1 x
    add     #4, r3
    fmov.s  @r3+, fr11          ! v1 z
    fmov.s  @r3+, fr6           ! v2 x
    add     #4, r3
    fmov.s  @r3, fr9            ! v2 z
    mov.l   Lrecache_zero, r2
    fsub    fr4, fr10           ! a = v1x - v0x
    fsub    fr7, fr11           ! b = v1z - v0z
    fsub    fr4, fr6            ! c = v2x - v0x
    fsub    fr7, fr9            ! d = v2z - v0z
    fmov    fr1, fr5
    fsub    fr4, fr5            ! px = x - v0x
    fmov    fr2, fr8
    fsub    fr7, fr8            ! pz = z - v0z
    fmov.s  @r2, fr2
    fmov    fr10, fr4
    fmul    fr9, fr4            ! a d
    fmov    fr11, fr7
    fmul    fr6, fr7            ! b c
    fmov    fr4, fr3
    fsub    fr7, fr3
    fmov    fr11, fr1
    fmul    fr5, fr1
    fneg    fr1
    fmov    fr10, fr0
    fmac    fr0, fr8, fr1       ! a pz - b px
    fmul    fr3, fr1
    fcmp/gt fr2, fr1
    bt      1f
    fcmp/eq fr2, fr1
1:  bf      LrecacheCast
    fmul    fr5, fr9
    fsub    fr4, fr7            ! b c - a d
    fneg    fr9
    fmov    fr6, fr0
    fmac    fr0, fr8, fr9       ! c pz - d px
    fmul    fr9, fr7
    fcmp/gt fr2, fr7
    bt      1f
    fcmp/eq fr2, fr7
1:  bf      LrecacheCast
    mov     r1, r3
    add     #4, r3
    fmov.s  @r3+, fr4           ! v0 x
    add     #4, r3
    fmov.s  @r3+, fr7           ! v0 z
    fmov.s  @r3+, fr10          ! v1 x
    add     #4, r3
    fmov.s  @r3+, fr11          ! v1 z
    fmov.s  @r3+, fr8           ! v2 x
    add     #4, r3
    fmov.s  @r3, fr9            ! v2 z
    mov     r13, r3
    fmov.s  @r3+, fr1           ! x
    add     #4, r3
    fmov.s  @r3, fr5            ! z
    fsub    fr10, fr8           ! e = v2x - v1x
    fsub    fr11, fr9           ! g = v2z - v1z
    fsub    fr10, fr4           ! v0x - v1x
    fmov    fr7, fr0
    fsub    fr11, fr0           ! v0z - v1z
    fmul    fr9, fr4
    fneg    fr4
    fmac    fr0, fr8, fr4
    fsub    fr10, fr1
    fmul    fr9, fr1
    fmov    fr5, fr0
    fsub    fr11, fr0
    fneg    fr1
    fmac    fr0, fr8, fr1
    fmul    fr1, fr4
    fcmp/gt fr4, fr2            ! T: zero > product, off the face
    bf      LrecacheOut

LrecacheCast:
    ! faces r5, count r6, vector r7 (untouched), clearance fr4
    mov.b   @(4,r8), r0
    mov     r13, r4
    extu.b  r0, r6
    mov.l   @r12, r1
    mov.l   @(48,r1), r1
    add     #4, r1
    fmov.s  @r1, fr4
    mov.l   Lrecache_cast, r1
    jsr     @r1
    mov.l   @r8, r5
    mov     #1, r1
    mov.l   r0, @(48,r8)
    mov.l   r1, @r9
    tst     r0, r0
    bt      2f
    mov     r11, r1
    add     #8, r1
    fmov.s  @r1, fr1            ! slot z
    mov     r0, r3
    add     #60, r3
    fmov.s  @r3, fr2            ! normal z
    mov     r0, r2
    add     #52, r2
    fmov.s  @r2+, fr0           ! normal x
    fmul    fr2, fr1
    fmov.s  @r11+, fr2          ! slot x
    fmac    fr0, fr2, fr1
    fmov.s  @r2, fr2            ! normal y
    fmov.s  @r11, fr0           ! slot y
    mov.l   Lrecache_threshold, r1
    fmac    fr0, fr2, fr1
    fmov.s  @r1, fr2
    fcmp/gt fr1, fr2
    bf      LrecacheOut
2:  mov     #1, r1
    mov.l   r1, @r10
LrecacheOut:
    mov     r8, r0
    lds.l   @r15+, pr
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
Lrecache_margin:    .long _gPed_face_cache_margin
Lrecache_cache:     .long _CachePedestrianFaces
Lrecache_zero:      .long _gConst_replay_rate_zero
Lrecache_cast:      .long _CastRayDownThruFaces
Lrecache_threshold: .long _gPed_face_normal_threshold
#endif

#ifdef C2_ASM_FindNearestGeneralSection
! tS16 FindNearestGeneralSection(tCar_spec* car /* r4 */, const br_vector3* actor /* r5 */,
!     br_vector3* direction /* r6 */, br_vector3* intersect /* r7 */, br_scalar* distance)
! r8 car, r9 actor, r10 direction, r11 intersect. Frame: 0 the fifth argument of
! WeightedFindNearestNodeAndSection, 4 section (word), 6 node (word), 8 t.
    .align 2
    .globl _FindNearestGeneralSection
    .type _FindNearestGeneralSection, @function
_FindNearestGeneralSection:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    sts.l   pr, @-r15           ! distance at 32 below the frame
    add     #-12, r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov     r7, r11
    mova    Lgeneral_two, r0
    fmov.s  @r0, fr4
    mov     r15, r1
    add     #8, r1
    mov.l   r1, @r15
    mov     r15, r6
    add     #4, r6
    mov     r15, r7
    mov.l   Lgeneral_find, r1
    jsr     @r1
    add     #6, r7

    mov     r15, r1
    add     #4, r1
    mov.w   @r1+, r3            ! section
    mov.w   @r1, r6             ! node
    mov.l   Lgeneral_ai, r2
    tst     r8, r8
    bt      LgeneralNetDelta
    mov     r3, r1              ! trail_nodes[section + 1] - [section]
    add     r1, r1
    add     r3, r1
    shll2   r1
    add     r8, r1
    mov.w   Lgeneral_trail, r0
    add     r0, r1
    mov     r1, r7
    add     #12, r7
    fmov.s  @r7+, fr5
    fmov.s  @r1+, fr0
    fsub    fr0, fr5            ! x
    fmov.s  @r7+, fr1
    fmov.s  @r1+, fr0
    fsub    fr0, fr1            ! y
    fmov.s  @r7, fr4
    fmov.s  @r1, fr0
    bra     LgeneralPoint
    fsub    fr0, fr4            ! z

LgeneralNetDelta:
    mov     r3, r1              ! nodes[sections[section].index[1]] - [index[0]]
    shll2   r1
    add     r3, r1
    shll2   r1
    mov.l   @(8,r2), r7
    add     r1, r7
    mov.w   @(2,r7), r0
    extu.w  r0, r0
    mov.w   @r7, r7
    extu.w  r7, r7
    mov.l   @(4,r2), r1
    shll2   r0
    shll2   r7
    add     r0, r0
    add     r7, r7
    shll2   r0
    shll2   r7
    add     r1, r0
    add     r1, r7
    fmov.s  @r0+, fr5
    fmov.s  @r7+, fr0
    fsub    fr0, fr5
    fmov.s  @r0+, fr1
    fmov.s  @r7+, fr0
    fsub    fr0, fr1
    fmov.s  @r0, fr4
    fmov.s  @r7, fr0
    fsub    fr0, fr4

LgeneralPoint:
    ! delta in fr5, fr1, fr4
    cmp/pz  r6
    bf      LgeneralScaled
    tst     r8, r8
    bt      LgeneralNetNode
    mov     r6, r1              ! trail_nodes[node]
    add     r1, r1
    add     r6, r1
    shll2   r1
    add     r8, r1
    mov.w   Lgeneral_trail, r0
    bra     LgeneralCopy
    add     r0, r1
LgeneralNetNode:
    mov     #5, r0
    mov     r6, r1
    shld    r0, r1
    mov.l   @(4,r2), r0
    add     r0, r1
LgeneralCopy:
    mov     r11, r7
    fmov.s  @r1+, fr2
    fmov.s  fr2, @r7
    add     #4, r7
    fmov.s  @r1+, fr2
    fmov.s  fr2, @r7
    add     #4, r7
    fmov.s  @r1, fr2
    bra     LgeneralStoreZ
    nop

LgeneralScaled:
    ! intersect = delta * t + nodes[sections[section].index[0]]
    mov     r15, r1
    add     #8, r1
    fmov.s  @r1, fr2
    fmov    fr2, fr7
    fmul    fr5, fr7
    fmov    fr2, fr6
    fmul    fr1, fr6
    fmul    fr4, fr2
    mov     r11, r7
    fmov.s  fr7, @r7
    add     #4, r7
    fmov.s  fr6, @r7
    add     #4, r7
    fmov.s  fr2, @r7
    mov     r3, r1
    shll2   r1
    add     r3, r1
    shll2   r1
    mov.l   @(8,r2), r0
    add     r1, r0
    mov.w   @r0, r0
    extu.w  r0, r0
    shll2   r0
    add     r0, r0
    shll2   r0
    mov.l   @(4,r2), r1
    add     r0, r1
    mov     r11, r7
    fmov.s  @r1+, fr3
    fadd    fr7, fr3
    fmov.s  fr3, @r7
    add     #4, r7
    fmov.s  @r1+, fr3
    fadd    fr6, fr3
    fmov.s  fr3, @r7
    add     #4, r7
    fmov.s  @r1, fr3
    fadd    fr3, fr2

LgeneralStoreZ:
    fmov.s  fr2, @r7
    ! direction = delta / |delta|
    fmov    fr1, fr2
    fmul    fr1, fr2
    fmov    fr5, fr0
    fmac    fr0, fr5, fr2
    fmov    fr4, fr0
    fmac    fr0, fr4, fr2
    fsqrt   fr2
    fldi1   fr3
    fdiv    fr2, fr3
    fmov    fr3, fr2
    fmul    fr5, fr2
    fmov.s  fr2, @r10
    add     #4, r10
    fmul    fr3, fr1
    fmov.s  fr1, @r10
    add     #4, r10
    fmul    fr4, fr3
    fmov.s  fr3, @r10
    ! *distance = |actor - intersect|
    fmov.s  @r9+, fr0
    fmov.s  @r11+, fr1
    fsub    fr1, fr0
    fmov.s  @r9+, fr1
    fmov.s  @r11+, fr2
    fsub    fr2, fr1
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov.s  @r9, fr0
    fmov.s  @r11, fr2
    fsub    fr2, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mov.l   @(32,r15), r1
    fmov.s  fr1, @r1
    tst     r8, r8
    bt      1f
    mov.w   Lgeneral_base, r0
    add     r0, r3
    exts.w  r3, r3
1:  mov     r3, r0
    add     #12, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
Lgeneral_trail:     .word 0x13f8
Lgeneral_base:      .word 15000
    .align 2
Lgeneral_two:       .float 2.0
Lgeneral_find:      .long _WeightedFindNearestNodeAndSection
Lgeneral_ai:        .long _gProgram_state + 0x5ebc
#endif

#ifdef C2_ASM_ProcessLevitate
! void ProcessLevitate(tOpponent_spec* opponent /* r4 */, tProcess_objective_command c /* r5 */)
! r8 opponent, r9 its levitate data + 4 (0x180: initial y @4, time @8, waiting
! byte @12), r10 &gTime_stamp_for_this_munging
    .align 2
    .globl _ProcessLevitate
    .type _ProcessLevitate, @function
_ProcessLevitate:
    tst     r5, r5
    bt      Llev_begin
    mov     r5, r0
    cmp/eq  #1, r0
    bt      Llev_run
    rts
    nop

Llev_begin:
    mov.w   Llev_data, r2
    add     r4, r2
    mov.b   @(12,r2), r0
    or      #1, r0
    mov.b   r0, @(12,r2)
    mov.l   @(8,r4), r1         ! car
    mov.w   Llev_brake, r3
    add     r1, r3
    mov.l   @(8,r1), r1
    add     #4, r1
    fmov.s  @r1, fr1            ! M
    mova    Llev_fifteen, r0
    fmov.s  @r0, fr2
    fmul    fr2, fr1
    fmov.s  fr1, @r3
    mov.w   Llev_acc, r3
    mov.l   @(8,r4), r1
    add     r3, r1
    fldi0   fr1
    fmov.s  fr1, @r1
    mov.l   Llev_time, r1
    mov.l   @r1, r1
    rts
    mov.l   r1, @(8,r2)

Llev_run:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    sts.l   pr, @-r15
    add     #-4, r15
    mov     r4, r8
    mov.w   Llev_data, r9
    add     r4, r9
    mov.l   Llev_time, r10
    mov.b   @(12,r9), r0
    tst     #1, r0
    bf      Llev_waiting

Llev_rise:
    mov.l   Llev_off, r1
    jsr     @r1
    mov     r8, r4
    mov.l   @r10, r1
    mov.l   @(8,r9), r2
    sub     r2, r1
    cmp/pz  r1                  ! unsigned to float
    bf      1f
    lds     r1, fpul
    bra     2f
    float   fpul, fr0
1:  mov     r1, r0
    shlr    r1
    and     #1, r0
    or      r1, r0
    lds     r0, fpul
    float   fpul, fr0
    fadd    fr0, fr0
2:  mova    Llev_thousand, r0
    fmov.s  @r0+, fr1
    fdiv    fr1, fr0            ! t
    fmov.s  @r0, fr1            ! 20
    fcmp/gt fr0, fr1
    bf      3f
    fmul    fr0, fr0
    mova    Llev_half, r0
    fmov.s  @r0, fr1
    fmul    fr1, fr0
    bra     4f
    fmul    fr1, fr0
3:  fsub    fr1, fr0
    mova    Llev_ten, r0
    fmov.s  @r0+, fr2
    fmov.s  @r0, fr1
    fmac    fr0, fr2, fr1
    fmov    fr1, fr0
4:  mov     r9, r2
    add     #4, r2
    fmov.s  @r2, fr1            ! initial y
    mov.l   @(8,r8), r1
    mov.l   @(16,r1), r1
    add     #84, r1
    fadd    fr0, fr1
    fmov.s  fr1, @r1
    mova    Llev_top, r0
    fmov.s  @r0, fr1
    fcmp/gt fr1, fr0
    bf      Llev_out
    mov     #-80, r1            ! 0xb0
    extu.b  r1, r1
    add     r8, r1
    mov.w   @r1, r0
    or      #2, r0              ! finished for this race
    mov.w   r0, @r1
Llev_out:
    add     #4, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

Llev_waiting:
    mov.l   @(8,r8), r2         ! car
    mova    Llev_still, r0
    fmov.s  @r0, fr2
    mov.l   @(8,r2), r1         ! collision info
    mov     r1, r3
    add     #104, r3
    fmov.s  @r3+, fr0
    fmov.s  @r3+, fr1
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov.s  @r3, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    fcmp/gt fr1, fr2
    mov.l   @r10, r3
    bf      5f
    mov     r1, r7
    add     #116, r7
    fmov.s  @r7+, fr0
    fmov.s  @r7+, fr1
    fldi1   fr2
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov.s  @r7, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    fcmp/gt fr1, fr2
    bt      Llev_start
5:  mov.l   @(8,r9), r7
    mov     r3, r6
    sub     r7, r6
    mov.w   Llev_patience, r7
    cmp/hi  r7, r6
    bt      Llev_start

    ! still waiting: brake and damp the spin
    add     #4, r1
    mova    Llev_fifteen, r0
    fmov.s  @r0, fr2
    fmov.s  @r1, fr1
    mov.w   Llev_brake, r3
    fmul    fr2, fr1
    add     r3, r2
    fmov.s  fr1, @r2
    mov.l   @(8,r8), r1
    mov.w   Llev_acc, r2
    fldi0   fr1
    add     r2, r1
    fmov.s  fr1, @r1
    mov.l   Llev_period, r1
    mov.l   @r1, r1
    cmp/pz  r1
    bf      6f
    lds     r1, fpul
    bra     7f
    float   fpul, fr5
6:  mov     r1, r0
    shlr    r1
    and     #1, r0
    or      r1, r0
    lds     r0, fpul
    float   fpul, fr5
    fadd    fr5, fr5
7:  mova    Llev_thousand, r0
    fmov.s  @r0, fr1
    fdiv    fr1, fr5
    mova    Llev_two, r0
    mov.l   Llev_pow, r1
    jsr     @r1
    fmov.s  @r0, fr4
    fldi1   fr1
    fdiv    fr0, fr1
    mov.l   @(8,r8), r1
    mov.l   @(8,r1), r1
    add     #116, r1
    fmov.s  @r1, fr2
    fmul    fr1, fr2
    fmov.s  fr2, @r1
    mov.l   @(8,r8), r1
    mov.l   @(8,r1), r1
    add     #120, r1
    fmov.s  @r1, fr2
    fmul    fr1, fr2
    fmov.s  fr2, @r1
    mov.l   @(8,r8), r1
    mov.l   @(8,r1), r1
    add     #124, r1
    fmov.s  @r1, fr2
    fmul    fr2, fr1
    fmov.s  fr1, @r1
Llev_check:
    mov.b   @(12,r9), r0
    tst     #1, r0
    bf      8f
    bra     Llev_rise
    nop
8:  bra     Llev_out
    nop

Llev_start:
    mov.b   @(12,r9), r0
    and     #0xfe, r0
    mov.b   r0, @(12,r9)
    mov.l   r3, @(8,r9)
    mov.l   @(16,r2), r1        ! master actor
    add     #84, r1
    fmov.s  @r1, fr1
    mov     r9, r1
    add     #4, r1
    fmov.s  fr1, @r1
    mov.w   Llev_stolen, r1
    add     r2, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      Llev_check
    mov.l   Llev_string, r1
    mov     #-86, r4
    jsr     @r1
    extu.b  r4, r4              ! (delay slot) misc string 170
    mov.l   r0, @r15
    mov     #-4, r7
    mov.w   Llev_ms, r6
    mov.w   Llev_fade, r5
    mov.l   Llev_headup, r1
    jsr     @r1
    mov     #4, r4
    bra     Llev_check
    nop

Llev_data:      .word 0x180
Llev_brake:     .word 0x12c0
Llev_acc:       .word 0x12b8
Llev_patience:  .word 4000
Llev_stolen:    .word 0x1cc
Llev_ms:        .word 5000
Llev_fade:      .word 250
    .align 2
Llev_fifteen:   .float 15.0
Llev_thousand:  .float 1000.0
Llev_twenty:    .float 20.0
Llev_half:      .long 0x3f000000
Llev_top:       .long 0x43480000
Llev_ten:       .long 0x41200000
Llev_hundred:   .long 0x42c80000
Llev_still:     .long 0x3abdf59c
Llev_two:       .float 2.0
Llev_time:      .long _gTime_stamp_for_this_munging
Llev_off:       .long _TurnOpponentPhysicsOff
Llev_period:    .long _gFrame_period_for_this_munging
Llev_pow:       .long _pow
Llev_string:    .long _GetMiscString
Llev_headup:    .long _NewTextHeadupSlot
#endif

#ifdef C2_ASM_RecordNextTrailNode
! void RecordNextTrailNode(tCar_spec* pursuee /* r4 */)
! r8 car, r9 trail nodes, r10 the node count (deviated at +1, shifted at +2),
! r11 node n - 2, r12 the car's position. Frame: 0 offset, 12 start1,
! 24 finish1, 36 start2, 48 finish2, 60 length.
    .align 2
    .globl _RecordNextTrailNode
    .type _RecordNextTrailNode, @function
_RecordNextTrailNode:
    mov.w   Ltrail_shifted, r0
    mov     #0, r1
    mov.b   r1, @(r0,r4)
    mov.w   Ltrail_time, r0
    mov.l   @(r0,r4), r2
    mov.l   Ltrail_now, r1
    mov.l   @r1, r1
    cmp/hs  r1, r2
    bf      1f
    rts
    nop
1:  mov.w   Ltrail_period, r2
    add     r2, r1
    mov.l   r1, @(r0,r4)
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    sts.l   pr, @-r15
    add     #-64, r15
    mov     r4, r8
    mov.w   Ltrail_nodes, r9
    add     r4, r9
    mov.w   Ltrail_count, r10
    add     r4, r10
    mov.l   Ltrail_cos, r1
    jsr     @r1
    mov     #30, r4
    ! direction . base heading
    mov     r8, r1
    add     #112, r1
    mov.w   Ltrail_heading, r2
    add     r8, r2
    fmov    fr0, fr3            ! the cosine
    fmov.s  @r1+, fr4           ! d x
    fmov.s  @r2+, fr5           ! h x
    fmov.s  @r1+, fr6
    fmov.s  @r2+, fr7
    fmul    fr7, fr6
    fmov    fr4, fr0
    fmac    fr0, fr5, fr6
    fmov.s  @r1, fr0
    fmov.s  @r2, fr5
    fmac    fr0, fr5, fr6
    fcmp/gt fr6, fr3
    bf      2f
    mov     #1, r0
    mov.b   r0, @(1,r10)
2:  mov.b   @r10, r0
    extu.b  r0, r0
    add     #-2, r0
    mov     r0, r11
    add     r11, r11
    add     r0, r11
    shll2   r11
    add     r9, r11
    mov.l   @(16,r8), r12
    add     #80, r12
    mov     r11, r1
    mov     r12, r2
    fmov.s  @r1+, fr0
    fmov.s  @r2+, fr3
    fsub    fr3, fr0            ! x
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr3
    fsub    fr3, fr1            ! y
    fmov.s  @r1, fr2
    fmov.s  @r2, fr3
    fsub    fr3, fr2            ! z
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov    fr2, fr0
    fmac    fr0, fr2, fr1
    fsqrt   fr1
    mov     r15, r1
    add     #60, r1
    fmov.s  fr1, @r1
    mova    Ltrail_short, r0
    fmov.s  @r0, fr0
    fcmp/gt fr1, fr0
    bf      3f
    bra     LtrailOut
    nop
3:  mov     r15, r4
    mov     r11, r5
    mov     r12, r6
    mova    Ltrail_half, r0
    mov.l   Ltrail_negx, r1
    jsr     @r1
    fmov.s  @r0, fr4
    ! start1 = node + offset, finish1 = pos + offset, start2 = node - offset,
    ! finish2 = pos - offset
    mov     r15, r1
    fmov.s  @r1+, fr4           ! offset
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6           ! r1 = start1
    mov     r11, r2
    fmov.s  @r2+, fr7           ! node
    fmov.s  @r2+, fr8
    fmov.s  @r2, fr9
    mov     r12, r2
    fmov.s  @r2+, fr10          ! pos
    fmov.s  @r2+, fr11
    fmov.s  @r2, fr3
    fmov    fr7, fr0
    fadd    fr4, fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr8, fr0
    fadd    fr5, fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr9, fr0
    fadd    fr6, fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr10, fr0
    fadd    fr4, fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr11, fr0
    fadd    fr5, fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr3, fr0
    fadd    fr6, fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fsub    fr4, fr7
    fmov.s  fr7, @r1
    add     #4, r1
    fsub    fr5, fr8
    fmov.s  fr8, @r1
    add     #4, r1
    fsub    fr6, fr9
    fmov.s  fr9, @r1
    add     #4, r1
    fsub    fr4, fr10
    fmov.s  fr10, @r1
    add     #4, r1
    fsub    fr5, fr11
    fmov.s  fr11, @r1
    add     #4, r1
    fsub    fr6, fr3
    fmov.s  fr3, @r1

    mov.b   @(1,r10), r0
    tst     r0, r0
    bf      LtrailFar           ! deviated: counts as visible, only the length
    mov     r15, r4
    add     #12, r4
    mov     r15, r5
    mov.l   Ltrail_visible, r1
    jsr     @r1
    add     #24, r5
    tst     r0, r0
    bf      LtrailSeen
    mov     r15, r4
    add     #36, r4
    mov     r15, r5
    mov.l   Ltrail_visible, r1
    jsr     @r1
    add     #48, r5
    tst     r0, r0
    bf      LtrailSeen
    mov.b   @r10, r0
    extu.b  r0, r0
    add     #-2, r0
    mov     r0, r4
    add     r4, r4
    add     r0, r4
    shll2   r4
    add     r9, r4
    mov.l   @(16,r8), r5
    mov.l   Ltrail_visible, r1
    jsr     @r1
    add     #80, r5
    mov     r0, r2
    mov.b   @(1,r10), r0
    tst     r0, r0
    bf      4f
    tst     r2, r2
    bf      LtrailCopy
    bra     LtrailHidden
    nop
4:  tst     r2, r2
    bf      LtrailFar
LtrailHidden:
    mova    Ltrail_hidden_far, r0
    bra     LtrailCompare
    fmov.s  @r0, fr1
LtrailSeen:
    mov.b   @(1,r10), r0
    tst     r0, r0
    bt      LtrailCopy
LtrailFar:
    mova    Ltrail_seen_far, r0
    fmov.s  @r0, fr1
LtrailCompare:
    mov     r15, r1
    add     #60, r1
    fmov.s  @r1, fr0
    fcmp/gt fr1, fr0
    bf      LtrailCopy
    mov.b   @r10, r0
    extu.b  r0, r0
    mov     #24, r1
    cmp/hi  r1, r0
    bt      5f
    add     #1, r0
    bra     6f
    mov.b   r0, @r10
5:  mov     r9, r4
    mov     r9, r5
    add     #12, r5
    mov.w   Ltrail_size, r6
    mov.l   Ltrail_memmove, r1
    jsr     @r1
    nop
    mov     #1, r0
    mov.b   r0, @(2,r10)
6:  mov     #0, r0
    mov.b   r0, @(1,r10)
    mov     r8, r1
    add     #112, r1
    mov.w   Ltrail_heading, r2
    add     r8, r2
    fmov.s  @r1+, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1+, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1, fr1
    fmov.s  fr1, @r2
LtrailCopy:
    ! node n - 1 = the position
    mov.b   @r10, r0
    extu.b  r0, r0
    add     #-1, r0
    mov     r0, r2
    add     r2, r2
    add     r0, r2
    shll2   r2
    add     r9, r2
    mov.l   @(16,r8), r1
    add     #80, r1
    fmov.s  @r1+, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1+, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1, fr1
    fmov.s  fr1, @r2
LtrailOut:
    add     #64, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
Ltrail_shifted:     .word 0x153a
Ltrail_time:        .word 0x1530
Ltrail_period:      .word 500
Ltrail_nodes:       .word 0x13f8
Ltrail_count:       .word 0x1538
Ltrail_heading:     .word 0x1524
Ltrail_size:        .word 0x120
    .align 2
Ltrail_short:       .long 0x3e99999a
Ltrail_half:        .float 0.5
Ltrail_seen_far:    .float 2.0
Ltrail_hidden_far:  .float 1.5
Ltrail_now:         .long _gTime_stamp_for_this_munging
Ltrail_cos:         .long _FastScalarCos
Ltrail_negx:        .long _CalcNegativeXVector
Ltrail_visible:     .long _PointVisibleFromHere
Ltrail_memmove:     .long _memmove
#endif

#ifdef C2_ASM_SetPedXZDirection
! void SetPedXZDirection(tPedestrian* ped /* r4 */, br_vector3* dir /* r5 */,
!     float distance /* fr4 */, tU32 time /* r6 */)
! r8 ped / collision info, r9 face cache / character, r10 time, r11 scratch.
! Frame: 0 work[0], 12 work[1], 24 distance.
    .align 2
    .globl _SetPedXZDirection
    .type _SetPedXZDirection, @function
_SetPedXZDirection:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    sts.l   pr, @-r15
    add     #-28, r15
    mov     r4, r8
    mov     r6, r10
    mov     r15, r1
    add     #24, r1
    fmov.s  fr4, @r1
    mov.l   @(12,r4), r1
    add     #124, r1
    mov.l   @(52,r1), r9        ! face cache
    tst     r9, r9
    bt      1f
    mov.l   @(48,r9), r1
    tst     r1, r1
    bf      2f
1:  bra     LpxzOut
    nop
2:  mov     r5, r6
    mov.l   Lpxz_cross, r11
    mov.l   Lpxz_up, r5
    jsr     @r11
    mov     r15, r4
    mov.l   @(48,r9), r6
    mov     r15, r5
    mov     r15, r4
    add     #52, r6             ! the face's normal
    jsr     @r11
    add     #12, r4
    mov     r15, r1
    add     #12, r1
    fmov.s  @r1+, fr4           ! x
    fmov.s  @r1+, fr3           ! y
    fmov    fr3, fr1
    fmul    fr3, fr1
    fmov    fr4, fr0
    mova    Lpxz_epsilon, r0
    fmov.s  @r0, fr2
    fmac    fr0, fr4, fr1
    fmov.s  @r1, fr0            ! z
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    fcmp/gt fr2, fr1
    bf      3f
    fldi1   fr2
    fdiv    fr1, fr2
    fmov    fr0, fr1
    fmul    fr2, fr3
    fmul    fr2, fr1
    bra     4f
    fmul    fr2, fr4
3:  fldi0   fr1
    fmov    fr1, fr3
    fldi1   fr4
4:  ! work[0] = (fr4, fr3, fr1)
    mov     r15, r1
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    mov.l   @(12,r8), r1
    mov     r1, r2
    add     #64, r2
    mov.l   @(44,r2), r2        ! already turning?
    tst     r2, r2
    bt      LpxzStore
    mov     r1, r3
    add     #80, r3
    fmov.s  @r3, fr2
    mov     r1, r2
    add     #76, r2
    mova    Lpxz_hold, r0
    fmov.s  @r0, fr5
    fmul    fr1, fr2
    fmov.s  @r2, fr0
    add     #72, r1
    fmac    fr0, fr3, fr2
    fmov.s  @r1, fr0
    fmac    fr0, fr4, fr2
    fcmp/gt fr5, fr2
    bf      LpxzStore
    bra     LpxzOut             ! much the same direction: let it finish
    nop

LpxzStore:
    mov.l   @(12,r8), r5
    mov     r5, r1
    add     #72, r1
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    mov.l   @r8, r9             ! character
    mov     r15, r1
    add     #24, r1
    fmov.s  @r1, fr4
    mov.l   Lpxz_zero, r1
    fmov.s  @r1, fr1
    fcmp/eq fr4, fr1
    bt      LpxzNow

    ! turn there over a while
    mov     r5, r2
    add     #72, r2
    mov     r5, r1
    add     #84, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2, fr1
    fmov.s  fr1, @r1
    mov     r5, r1
    add     #64, r1
    mov.l   r10, @(44,r1)
    mov.w   Lpxz_velocity, r2
    add     r9, r2
    fmov.s  @r2+, fr0
    fmov.s  @r2+, fr1
    mov.w   @(30,r9), r0
    fmul    fr1, fr1
    lds     r0, fpul
    float   fpul, fr2
    fmac    fr0, fr0, fr1
    fmov.s  @r2, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    fdiv    fr1, fr4
    fmov    fr2, fr1
    fmul    fr4, fr1
    mova    Lpxz_per_frame, r0
    fmov.s  @r0+, fr2
    fmul    fr2, fr1
    fmov.s  @r0+, fr2           ! at most half a second
    fcmp/gt fr2, fr1
    bf      5f
    mova    Lpxz_half_ms, r0
    bra     6f
    fmov.s  @r0, fr1
5:  fmov.s  @r0, fr2
    fmul    fr2, fr1
6:  cmp/pz  r10                 ! unsigned time to float
    bf      7f
    lds     r10, fpul
    bra     8f
    float   fpul, fr2
7:  mov     r10, r0
    mov     r10, r3
    and     #1, r0
    shlr    r3
    or      r3, r0
    lds     r0, fpul
    float   fpul, fr2
    fadd    fr2, fr2
8:  fadd    fr2, fr1
    mova    Lpxz_big, r0
    fmov.s  @r0, fr2
    fcmp/gt fr2, fr1            ! float to unsigned
    bt      9f
    fcmp/eq fr2, fr1
    bt      9f
    ftrc    fr1, fpul
    bra     10f
    sts     fpul, r2
9:  fsub    fr2, fr1
    mov     #1, r0
    rotr    r0
    ftrc    fr1, fpul
    sts     fpul, r2
    add     r0, r2
10: mov.l   r2, @(48,r1)
    mov     r9, r1
    add     #96, r5
    add     #96, r1
    add     #96, r1             ! character + 0xc0
    mov.l   @r1+, r2
    mov.l   r2, @r5
    mov.l   @r1+, r2
    mov.l   r2, @(4,r5)
    mov.l   @r1, r2
    bra     LpxzOut
    mov.l   r2, @(8,r5)
Lpxz_velocity:      .word 0xd8
    .align 2
Lpxz_epsilon:       .long 0x34800000
Lpxz_hold:          .long 0x3f733333
Lpxz_per_frame:     .long 0x3d088889
Lpxz_half:          .float 0.5
Lpxz_thousand:      .float 1000.0
Lpxz_half_ms:       .float 500.0
Lpxz_big:           .long 0x4f000000
Lpxz_cross:         .long _DRVector3SafeCross
Lpxz_up:            .long _y_unit_vector
Lpxz_zero:          .long _gConst_replay_rate_zero

LpxzNow:
    mov     r5, r1
    add     #64, r1
    mov     #0, r2
    mov.l   r2, @(44,r1)
    mov.l   @(20,r9), r7        ! character flags
    mov.l   @r9, r1             ! personality
    mov     r7, r0
    tst     #1, r0
    bt      LpxzBoned
    mov.l   @(40,r1), r1        ! simple physics of this form
    mov.b   @(5,r9), r0
    mov.l   @(56,r1), r1
    extu.b  r0, r0
    shll2   r0
    add     r0, r0
    add     r0, r1
    bra     LpxzHaveInfo
    mov.l   @(4,r1), r8
LpxzBoned:                      ! the first bone object with a shape
    mov.l   @(40,r1), r1
    mov.b   @(5,r9), r0
    add     #32, r1
    mov.l   @(20,r1), r2
    shll2   r0
    add     r0, r0
    add     r0, r2
    mov.b   @(9,r1), r0
    tst     r0, r0
    bt/s    LpxzNoInfo
    extu.b  r0, r1
    mov.l   @(4,r2), r2
11: mov.l   @r2+, r8
    mov.l   @(32,r8), r3
    tst     r3, r3
    bf      LpxzHaveInfo
    dt      r1
    bf      11b
LpxzNoInfo:
    mov     #0, r8
LpxzHaveInfo:
    mov.l   Lpxz_replay, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      12f
    mov.l   Lpxz_replay_allowed, r1
    mov.l   @r1, r1
    tst     r1, r1
    bf      12f
    bra     LpxzOut
    nop
12: mov     r5, r11
    add     #72, r11            ! the stored direction
    mov     r7, r0
    tst     #4, r0
    bf      13f
    mov.l   Lpxz_state, r1
    mov.l   @(40,r1), r1
    tst     r1, r1
    bt      13f
    mov.w   Lpxz_owner, r1
    add     r9, r1
    mov.l   @r1, r0             ! its pedestrian
    mov.l   Lpxz_peds, r1
    mov.l   @r1, r2
    mov     r0, r1
    mov.w   @(6,r0), r0
    sub     r2, r1
    mov.l   Lpxz_inverse, r2
    shar    r1
    shar    r1
    mul.l   r2, r1
    mov     r11, r5
    shll16  r0
    sts     macl, r4
    mov.l   Lpxz_pipe, r1
    jsr     @r1
    or      r0, r4
13: mov     r11, r5
    mov.w   Lpxz_up_dir, r6
    mov     r9, r4
    mov.l   Lpxz_set, r1
    jsr     @r1
    add     r9, r6
    mov.l   Lpxz_state, r1
    mov.l   @(40,r1), r1
    tst     r1, r1
    bt      LpxzOut
    ! has the actor turned away from the physics object?
    mov.l   @r8, r1             ! actor
    mov     r1, r2
    add     #44, r2
    fmov.s  @r2+, fr2           ! a00
    fmov.s  @r2+, fr3           ! a01
    mov     r8, r3
    mov.w   Lpxz_transform, r0
    add     r0, r3
    fmov.s  @r3+, fr0           ! t00
    fmov.s  @r3+, fr1           ! t01
    fmul    fr3, fr1
    fmov.s  @r2+, fr3           ! a02
    fmac    fr0, fr2, fr1
    fmov.s  @r3+, fr0           ! t02
    fmac    fr0, fr3, fr1
    mova    Lpxz_turned, r0
    fmov.s  @r0, fr3
    fcmp/gt fr1, fr3
    bt      LpxzCopy
    fmov.s  @r3+, fr0           ! t10
    fmov.s  @r3+, fr1           ! t11
    fmov.s  @r2+, fr5           ! a10
    fmov.s  @r2+, fr4           ! a11
    fmul    fr4, fr1
    fmac    fr0, fr5, fr1
    fmov.s  @r3+, fr0
    fmov.s  @r2+, fr4           ! a12
    fmac    fr0, fr4, fr1
    fcmp/gt fr1, fr3
    bt      LpxzCopy
    fmov.s  @r3+, fr0           ! t20
    fmov.s  @r3+, fr1           ! t21
    fmov.s  @r2+, fr5           ! a20
    fmov.s  @r2+, fr4           ! a21
    fmul    fr4, fr1
    fmac    fr0, fr5, fr1
    fmov.s  @r3, fr0
    fmov.s  @r2, fr4            ! a22
    fmac    fr0, fr4, fr1
    fcmp/gt fr1, fr3
    bf      LpxzOut
LpxzCopy:
    mov.w   Lpxz_transform, r2
    add     r8, r2
    fmov.s  fr2, @r2
    add     #4, r2
    mov     #8, r3
    mov     #48, r4             ! actor's second float on
14: mov.l   @r8, r1
    add     r4, r1
    fmov.s  @r1, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    dt      r3
    bf/s    14b
    add     #4, r4
    mov.w   Lpxz_flags, r1
    add     r8, r1
    mov.l   @r1, r2
    mov.w   Lpxz_moved, r3
    or      r3, r2
    mov.l   r2, @r1
LpxzOut:
    add     #28, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
Lpxz_owner:         .word 0xe4
Lpxz_up_dir:        .word 0xcc
Lpxz_transform:     .word 0x8c
Lpxz_flags:         .word 0x19c
Lpxz_moved:         .word 0x100
    .align 2
Lpxz_turned:        .long 0x3f333333
Lpxz_replay:        .long _gPed_676914
Lpxz_replay_allowed: .long _gBOOL_00744804
Lpxz_state:         .long _gProgram_state
Lpxz_peds:          .long _gPedestrian_array
Lpxz_inverse:       .long 0x3cf3cf3d
Lpxz_pipe:          .long _PipeSinglePedDir
Lpxz_set:           .long _SetCharacterDirection
#endif

#ifdef C2_ASM_MorphCharacterBonePositions
! int MorphCharacterBonePositions(tPed_character_instance* pPed /* r4 */, tU32 time /* r5 */)
! r8 angles, r9 form bone + 40, r10 i, r11 personality bone + 32, r12 &gPow2_array[i],
! r13 pPed, r14 morph; fr12 frame time, fr13..15 the old position.
! Frame: 0..19 outgoing, 20 form, 24 actor set, 32 matrix, 36 rotation/inverse,
! 84 move, 96 delta.
    .align 2
    .globl _MorphCharacterBonePositions
    .type _MorphCharacterBonePositions, @function
_MorphCharacterBonePositions:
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
    add     #-108, r15
    mov     r4, r13
    cmp/pz  r5
    bt/s    1f
    lds     r5, fpul
    mov     r5, r0              ! unsigned to float
    shlr    r5
    and     #1, r0
    or      r5, r0
    lds     r0, fpul
    float   fpul, fr12
    bra     2f
    fadd    fr12, fr12
1:  float   fpul, fr12
2:  mov     #-68, r0
    extu.b  r0, r0              ! 188: pPed->field_0xbc
    mov.l   @(r0,r13), r14
    mov     r14, r1
    add     #4, r1
    fmov.s  @r14, fr1
    fmov.s  @r1, fr0
    fmac    fr0, fr12, fr1
    fmov.s  fr1, @r14
    mov.l   Lmorph_limit, r2
    fmov.s  @r2, fr0
    fcmp/gt fr0, fr1
    bt      3f
    fcmp/eq fr0, fr1
3:  bf      LmorphStep

! the morph is over
    fldi0   fr1
    fmov.s  fr1, @r1
    mov     r14, r0
    add     #32, r0
    mov.b   @(12,r0), r0
    tst     r0, r0
    bt      6f
    mov.l   @r13, r1
    mov.l   @(40,r1), r8        ! form
    mov.b   @(4,r13), r0
    cmp/pz  r0
    bf/s    5f
    mov     r13, r9
    mov     #-24, r0
    extu.b  r0, r0              ! 232
    mov.l   @(r0,r13), r9
    tst     r9, r9
    bf      4f
    mov.b   @(4,r13), r0
    shll2   r0
    add     r0, r0
    mov.l   @(48,r8), r1
    add     r1, r0
    mov.l   @(4,r0), r1
    mov.l   @r1, r9
5:  add     #44, r9
4:  mov     r8, r1
    add     #64, r1
    mov.l   @r1, r1             ! form->moves
    mov.b   @(7,r13), r0
    shll2   r0
    add     r0, r0
    add     r1, r0
    mov.l   @(4,r0), r1
    add     #64, r1
    mov.l   @(12,r1), r5        ! frames
    mov.w   @(28,r13), r0
    mov     #52, r1
    muls.w  r1, r0
    sts     macl, r1
    add     r1, r5
    mov.l   Lmorph_inverse, r1
    mov     r15, r4
    jsr     @r1
    add     #36, r4
    mov     #-116, r4
    extu.b  r4, r4              ! 0x8c
    add     r13, r4
    mov     r15, r5
    add     #36, r5
    mov.l   Lmorph_mul, r1
    jsr     @r1
    mov     r9, r6
    mov     #-80, r0
    extu.b  r0, r0              ! 0xb0
    add     r13, r0
    fldi0   fr1
    fmov.s  fr1, @r0
    add     #4, r0
    fmov.s  fr1, @r0
    add     #4, r0
    fmov.s  fr1, @r0
6:  mov     #-68, r0
    extu.b  r0, r0
    mov     #0, r1
    mov.l   r1, @(r0,r13)
    mov     r13, r4
    mov     #0, r5
    mov.l   Lmorph_set, r1
    jsr     @r1
    mov     #0, r6
    bra     LmorphOut
    mov     #0, r0

LmorphStep:
    mov.l   @r13, r1
    mov.l   @(40,r1), r2        ! form
    mov.l   r2, @(20,r15)
    mov     #0, r3
    mov.b   @(4,r13), r0
    cmp/pz  r0
    bf      1f
    shll2   r0
    add     r0, r0
    mov.l   @(48,r2), r3
    add     r0, r3
1:  mov.l   r3, @(24,r15)
    mov.l   @(44,r1), r11
    add     #32, r11
    mov     r14, r8
    add     #45, r8
    mov.l   @(60,r2), r9
    add     #40, r9
    mov.l   Lmorph_pow2, r12
    mov     #0, r10
    mov     r2, r1
    add     #32, r1
    mov.b   @(9,r1), r0
    tst     r0, r0
    bt      LmorphDone

LmorphBone:
    mov.b   @r9, r2             ! parent
    cmp/pz  r2
    bf      LmorphRoot
    mov.l   @(12,r13), r3
    mov.l   @r12, r1
    tst     r1, r3
    bf      LmorphNext
    shll2   r2
    mov.l   Lmorph_pow2, r0
    mov.l   @(r0,r2), r1
    tst     r1, r3
    bf      LmorphNext
    mov.l   @(24,r15), r1
    tst     r1, r1
    bt      LmorphNext
    mov     #-24, r0
    extu.b  r0, r0
    mov.l   @(r0,r13), r3
    tst     r3, r3
    bf      1f
    mov.l   @(4,r1), r3         ! actors
    mov     r10, r0
    shll2   r0
    mov.l   @(r0,r3), r5
    mov     r2, r0
    mov.l   @(r0,r3), r6
    add     #44, r5
    bra     2f
    add     #44, r6
1:  mov     #48, r0
    mul.l   r0, r10
    sts     macl, r5
    add     r3, r5
    mov     r5, r6
2:  fmov.s  @r14, fr0
    mov.b   @r8, r0
    lds     r0, fpul
    float   fpul, fr1
    mov.b   @(3,r8), r0
    lds     r0, fpul
    float   fpul, fr2
    fmac    fr0, fr2, fr1
    ftrc    fr1, fpul
    sts     fpul, r0
    extu.b  r0, r0
    mov.l   r0, @r15
    mov.b   @(1,r8), r0
    lds     r0, fpul
    float   fpul, fr1
    mov.b   @(4,r8), r0
    lds     r0, fpul
    float   fpul, fr2
    fmac    fr0, fr2, fr1
    ftrc    fr1, fpul
    sts     fpul, r0
    extu.b  r0, r0
    mov.l   r0, @(4,r15)
    mov.b   @(2,r8), r0
    lds     r0, fpul
    float   fpul, fr1
    mov.b   @(5,r8), r0
    lds     r0, fpul
    float   fpul, fr2
    fmac    fr0, fr2, fr1
    ftrc    fr1, fpul
    sts     fpul, r0
    extu.b  r0, r0
    mov.l   r0, @(8,r15)
    mov.l   r11, @(12,r15)
    mov     r11, r0
    add     #12, r0
    mov.l   r0, @(16,r15)
    mov     #-116, r7
    extu.b  r7, r7
    add     r13, r7
    mov.l   Lmorph_boner, r1
    jsr     @r1
    mov     r13, r4

LmorphNext:
    add     #1, r10
    add     #6, r8
    add     #52, r9
    add     #60, r11
    mov.l   @(20,r15), r1
    add     #32, r1
    mov.b   @(9,r1), r0
    extu.b  r0, r0
    cmp/gt  r10, r0
    bt/s    LmorphBone
    add     #4, r12
LmorphDone:
    mov     #1, r0
LmorphOut:
    add     #108, r15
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

LmorphRoot:
    mov.l   @(20,r13), r0
    tst     #4, r0
    bf      8f
    mov     r14, r1
    add     #32, r1
    mov.b   @(12,r1), r0
    tst     r0, r0
    bt      7f
8:  bra     LmorphNext
    nop
7:
    mov.b   @(4,r13), r0
    cmp/pz  r0
    bf/s    5f
    mov     r13, r6
    mov     #-24, r0
    extu.b  r0, r0
    mov.l   @(r0,r13), r6
    tst     r6, r6
    bf      4f
    mov.b   @(4,r13), r0
    shll2   r0
    add     r0, r0
    mov.l   @(20,r15), r1
    mov.l   @(48,r1), r1
    add     r1, r0
    mov.l   @(4,r0), r1
    mov.l   @r1, r6
5:  add     #44, r6
4:  mov.l   r6, @(32,r15)
    mov     r6, r1
    add     #36, r1
    fmov.s  @r1+, fr13          ! old position
    fmov.s  @r1+, fr14
    fmov.s  @r1, fr15
    fmov.s  @r14, fr0
    mov.b   @r8, r0
    lds     r0, fpul
    float   fpul, fr1
    mov.b   @(3,r8), r0
    lds     r0, fpul
    float   fpul, fr4
    fmac    fr0, fr4, fr1       ! x
    mov.b   @(1,r8), r0
    lds     r0, fpul
    float   fpul, fr2
    mov.b   @(4,r8), r0
    lds     r0, fpul
    float   fpul, fr4
    fmac    fr0, fr4, fr2       ! y
    mov.b   @(2,r8), r0
    lds     r0, fpul
    float   fpul, fr3
    mov.b   @(5,r8), r0
    lds     r0, fpul
    float   fpul, fr4
    fmac    fr0, fr4, fr3       ! z
    mov.l   Lmorph_2p31, r0
    lds     r0, fpul
    fsts    fpul, fr4
    mov.l   Lmorph_sign, r1
    ftrc    fr1, fpul
    sts     fpul, r5
    extu.b  r5, r5
    fcmp/gt fr4, fr2            ! unsigned conversions
    bt      1f
    fcmp/eq fr4, fr2
1:  bf/s    2f
    mov     #0, r2
    fsub    fr4, fr2
    mov     r1, r2
2:  ftrc    fr2, fpul
    sts     fpul, r6
    add     r2, r6
    fcmp/gt fr4, fr3
    bt      3f
    fcmp/eq fr4, fr3
3:  bf/s    6f
    mov     #0, r2
    fsub    fr4, fr3
    mov     r1, r2
6:  ftrc    fr3, fpul
    sts     fpul, r7
    add     r2, r7
    mov.l   Lmorph_rotation, r1
    mov     r15, r4
    jsr     @r1
    add     #36, r4
    mov.l   @(32,r15), r4
    mov     r15, r5
    add     #36, r5
    mov     #-116, r6
    extu.b  r6, r6
    mov.l   Lmorph_mul, r1
    jsr     @r1
    add     r13, r6
    ! move = (from * (1 - t) + to * t) * time
    mov     r14, r2
    add     #8, r2
    mov     r14, r3
    add     #20, r3
    mov     r15, r5
    add     #84, r5
    mov     r5, r1
    fmov.s  @r14, fr1
    fldi1   fr3
    fsub    fr1, fr3
    fmov.s  @r3+, fr4
    fmul    fr4, fr1
    fmov.s  @r2+, fr0
    fmac    fr0, fr3, fr1
    fmul    fr12, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r14, fr1
    fldi1   fr3
    fsub    fr1, fr3
    fmov.s  @r3+, fr4
    fmul    fr4, fr1
    fmov.s  @r2+, fr0
    fmac    fr0, fr3, fr1
    fmul    fr12, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r14, fr1
    fldi1   fr3
    fsub    fr1, fr3
    fmov.s  @r3, fr4
    fmul    fr4, fr1
    fmov.s  @r2, fr0
    fmac    fr0, fr3, fr1
    fmul    fr12, fr1
    fmov.s  fr1, @r1
    mov     r15, r4
    add     #96, r4
    mov     r13, r6
    mov.l   Lmorph_apply, r1
    jsr     @r1
    add     #92, r6
    mov     r15, r1
    add     #96, r1
    mov.l   @(32,r15), r2
    add     #36, r2
    fmov.s  @r1+, fr1
    fadd    fr13, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1+, fr1
    fadd    fr14, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1, fr1
    fadd    fr15, fr1
    fmov.s  fr1, @r2
    bra     LmorphNext
    nop

    .align 2
Lmorph_limit:    .long _gFloat_0058935c
Lmorph_pow2:     .long _gPow2_array
Lmorph_boner:    .long _SetBoner
Lmorph_set:      .long _SetCharacterBonePositions
Lmorph_inverse:  .long _BrMatrix34LPInverse
Lmorph_mul:      .long _BrMatrix34Mul
Lmorph_rotation: .long _MakeRotationMatrix
Lmorph_apply:    .long _BrMatrix34ApplyV
Lmorph_2p31:     .long 0x4f000000
Lmorph_sign:     .long 0x80000000
    .size _MorphCharacterBonePositions, . - _MorphCharacterBonePositions
#endif

#ifdef C2_ASM_NewCalcGetNearPlayerRoute
! void NewCalcGetNearPlayerRoute(tOpponent_spec* opp, tCar_spec* pursuee, int force)
! r8 opp, r9 pursuee, r10 opp+64 (nnext at 60), r11 next_sections (opp+128),
! r12 &pursuee->field_0x155c, r13 force, then failed.
! Frame: 0 and 4 outgoing, 8 route[10], 48 best[10], 88 best_count, 92 distance,
! 96 direction, 108 intersect, 120 player direction, 132 player intersect.
.text
.align 2
.globl _NewCalcGetNearPlayerRoute
.type _NewCalcGetNearPlayerRoute, @function
_NewCalcGetNearPlayerRoute:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    add     #-72, r15
    add     #-72, r15
    mov     r4, r8
    mov     r5, r9
    mov     r4, r10
    add     #64, r10
    mov     r4, r11
    add     #64, r11
    add     #64, r11
    mov.w   Lnear_section, r12
    add     r5, r12
    mov     r6, r13
    mov.l   @(60,r10), r1
    mov     #11, r2
    cmp/gt  r2, r1
    bf      1f
    bra     LnearReturn
    nop
1:  mov.w   @r12, r0
    cmp/pz  r0
    bf      2f
    mov.l   Lnear_time, r1
    mov.l   @r1, r7
    mov     r12, r1
    add     #-28, r1
    mov.l   @r1, r1
    cmp/hs  r7, r1
    bt      4f
2:  mov.l   Lnear_random, r1
    mov     #-100, r4
    jsr     @r1
    mov     #100, r5
    mov.l   Lnear_time, r1
    mov.l   @r1, r1
    mov.w   Lnear_second, r2
    add     r2, r1
    add     r0, r1
    mov     r12, r2
    add     #-28, r2
    mov.l   r1, @r2
    mov     r15, r1
    add     #92, r1
    mov.l   r1, @r15
    mov     #0, r4
    mov.l   @(16,r9), r5
    add     #80, r5
    mov     r15, r6
    add     #120, r6
    mov     r15, r7
    add     #66, r7
    mov.l   Lnear_find, r1
    jsr     @r1
    add     #66, r7
    mov.w   r0, @r12
4:  mov.w   @r12, r0
    cmp/pz  r0
    bt      5f
    mov.l   Lnear_no_player, r4
    mov.l   Lnear_debugger, r1
    jsr     @r1
    nop
    bra     LnearReturn
    nop
5:  mov.l   @(60,r10), r1
    tst     r1, r1
    bt      LnearRecalc
    tst     r13, r13
    bf      LnearRecalc
    mov     r11, r1
    add     #-8, r1
    mov.w   @r1, r1
    mov.w   @r12, r2
    cmp/eq  r2, r1
    bf      LnearRecalc
    bra     LnearFill
    nop
LnearRecalc:
    mov     r15, r1
    add     #92, r1
    mov.l   r1, @r15
    mov     #0, r4
    mov.l   @(8,r8), r1
    mov.l   @(16,r1), r5
    add     #80, r5
    mov     r15, r6
    add     #96, r6
    mov     r15, r7
    mov.l   Lnear_find, r1
    jsr     @r1
    add     #108, r7
    cmp/pz  r0
    bt      6f
    mov.l   Lnear_no_us, r4
    mov.l   Lnear_debugger, r1
    jsr     @r1
    nop
    bra     LnearReturn
    nop
6:  mov.l   @(60,r10), r1
    cmp/pl  r1
    bf      LnearNoRoute
    mov.w   r0, @r11
    tst     r0, r0
    bf      LnearHaveIndex
    mov     r11, r2
7:  mov.w   r0, @r2
    dt      r1
    bf/s    7b
    add     #4, r2
LnearNoRoute:
    ! a fresh route: our section, forwards or backwards from where we face
    mov     r0, r14
    mov.l   @(8,r8), r1
    mov.l   @(16,r1), r1
    add     #68, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr9
    mov     r15, r2
    add     #108, r2
    fmov.s  @r2+, fr0
    fmov.s  @r2+, fr1
    fmov.s  @r2, fr2
    fsub    fr7, fr0
    fsub    fr8, fr1
    fsub    fr9, fr2
    fmul    fr6, fr2
    fmul    fr4, fr0
    fadd    fr2, fr0
    fmul    fr5, fr1
    fadd    fr0, fr1
    fldi0   fr0
    fcmp/eq fr0, fr1
    bt      8f
    fcmp/gt fr0, fr1
8:  movt    r1
    mov     r14, r0
    mov.w   r0, @r11
    mov     r1, r0
    mov.b   r0, @(2,r11)
    mov     #1, r1
    bra     LnearFill
    mov.l   r1, @(60,r10)
.align 2
Lnear_time:      .long _gTime_stamp_for_this_munging
Lnear_random:    .long _IRandomBetween
Lnear_find:      .long _FindNearestGeneralSection
Lnear_debugger:  .long _PDEnterDebugger
Lnear_no_player: .long Lnear_text_player
Lnear_no_us:     .long Lnear_text_us
Lnear_section:   .word 0x155c
Lnear_second:    .word 1000
.align 2
LnearHaveIndex:
    ! on a section already: drop the sections the car will be past
    mov.l   @(8,r8), r1
    mov.l   @(8,r1), r1
    add     #104, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr2
    fmul    fr0, fr0
    fmul    fr1, fr1
    fadd    fr0, fr1
    fmul    fr2, fr2
    fadd    fr1, fr2
    mova    Lnear_stopping, r0
    fmov.s  @r0+, fr3
    fsub    fr2, fr3
    fmov.s  @r0+, fr4
    fmul    fr4, fr3
    fmov.s  @r0, fr4
    fmul    fr4, fr3
    fldi0   fr0
    fcmp/gt fr0, fr3
    bf      LnearFill
    mov.l   Lnear_ai, r1
    mov.l   @r1, r2
    mov.l   @(4,r1), r3
    mov.b   @(2,r11), r0
    extu.b  r0, r0
    add     r0, r0
    mov.w   @(r0,r3), r4
    mov     #5, r0
    shld    r0, r4
    add     r2, r4
    fmov.s  @r4+, fr0
    fmov.s  @r4+, fr1
    fmov.s  @r4, fr2
    mov     r15, r4
    add     #108, r4
    fmov.s  @r4+, fr4
    fmov.s  @r4+, fr5
    fmov.s  @r4, fr6
    fsub    fr4, fr0
    fsub    fr5, fr1
    fsub    fr6, fr2
    fmul    fr0, fr0
    fmul    fr1, fr1
    fadd    fr1, fr0
    fmul    fr2, fr2
    fadd    fr0, fr2
    fsqrt   fr2
    mov.l   @(60,r10), r5
    add     #-1, r5
    mov     #0, r6
    mov     r11, r7
    add     #4, r7
1:  cmp/ge  r5, r6
    bt      3f
    fcmp/gt fr2, fr3
    bt      2f
    fcmp/eq fr2, fr2
    bf      2f
    fcmp/eq fr3, fr3
    bt      3f
2:  fsub    fr2, fr3
    mov.w   @r7, r0
    add     #4, r7
    mov     r0, r1
    shll2   r0
    add     r1, r0
    shll2   r0
    add     #12, r0
    fmov.s  @(r0,r3), fr2
    bra     1b
    add     #1, r6
3:  tst     r6, r6
    bt      LnearFill
    mov     #12, r1
    sub     r6, r1
    mov     r6, r2
    shll2   r2
    add     r11, r2
    mov     r11, r3
4:  mov.w   @r2, r4
    mov.w   r4, @r3
    mov.b   @(2,r2), r0
    mov.b   r0, @(2,r3)
    add     #4, r2
    dt      r1
    bf/s    4b
    add     #4, r3
    mov.l   @(60,r10), r1
    sub     r6, r1
    mov.l   r1, @(60,r10)
LnearFill:
    mov     #0, r13
LnearLoop:
    mov.l   @(60,r10), r1
    mov     #11, r2
    cmp/gt  r2, r1
    bf      1f
    bra     LnearEnd
    nop
1:  tst     r13, r13
    bt      2f
    bra     LnearEnd
    nop
2:  shll2   r1
    add     r11, r1
    add     #-4, r1
    mov     r15, r2
    add     #8, r2
    mov.w   @r1, r0
    mov.w   r0, @r2
    mov.b   @(2,r1), r0
    mov.b   r0, @(2,r2)
    mov.l   Lnear_cycles, r1
    mov     #0, r2
    mov.l   r2, @r1
    mov.l   Lnear_count, r1
    mov.l   @r1, r2
    add     #1, r2
    mov.l   r2, @r1
    mov     #1, r1
    mov.l   r1, @r15
    mov.l   r8, @(4,r15)
    mov     r15, r4
    add     #8, r4
    mov     r15, r5
    add     #48, r5
    mov     r15, r6
    add     #88, r6
    mov.w   @r12, r7
    mov.l   Lnear_search, r1
    jsr     @r1
    fldi0   fr4
    mov.l   Lnear_cycles, r1
    mov.l   @r1, r2
    mov.l   Lnear_total, r1
    mov.l   @r1, r3
    add     r2, r3
    mov.l   r3, @r1
    mov.l   Lnear_max, r1
    mov.l   @r1, r3
    cmp/gt  r3, r2
    bf      3f
    mov.l   r2, @r1
3:  mov     r15, r1
    add     #88, r1
    mov.l   @r1, r2
    mov     #1, r1
    cmp/gt  r1, r2
    bf      LnearFailed
    add     #-1, r2
    mov.l   @(60,r10), r3
    mov     #12, r14
    sub     r3, r14
    cmp/gt  r2, r14
    bf      4f
    mov     r2, r14
4:  mov     r3, r4
    shll2   r4
    add     r11, r4
    mov     r15, r5
    add     #52, r5
    mov     r14, r6
    mov.l   Lnear_memcpy, r1
    jsr     @r1
    shll2   r6
    mov.l   @(60,r10), r1
    add     r14, r1
    mov.l   r1, @(60,r10)
    shll2   r1
    add     r11, r1
    mov.w   @r1, r2
    mov.w   @r12, r3
    cmp/eq  r3, r2
    bf      LnearLoop
    bsr     LnearStrong
    nop
    bf      5f
    bra     6f
    mov     #1, r5
5:  mov.l   Lnear_random2, r1
    mov     #1, r4
    jsr     @r1
    mov     #2, r5
    mov     r0, r5
6:  mov.l   Lnear_top_up, r1
    jsr     @r1
    mov     r8, r4
    bra     LnearLoop
    nop
LnearFailed:
    mov     #1, r13
    mov.l   @(60,r10), r1
    mov     #11, r2
    cmp/gt  r2, r1
    bt      LnearEnd
    bsr     LnearStrong
    nop
    bf/s    7f
    mov     #4, r5
    mov     #2, r5
7:  mov.l   Lnear_top_up, r1
    jsr     @r1
    mov     r8, r4
    bra     LnearLoop
    nop
! T: gOpponents[opp->index].strength_rating >= 5
LnearStrong:
    mov.l   @r8, r1
    mov.w   Lnear_stride, r2
    mul.l   r2, r1
    mov.l   Lnear_opponents, r1
    mov.l   @r1, r1
    sts     macl, r2
    add     r2, r1
    mov.w   Lnear_strength, r0
    mov.l   @(r0,r1), r1
    mov     #4, r2
    rts
    cmp/gt  r2, r1
LnearEnd:
    mov     r11, r1
    add     #-8, r1
    mov.w   @r12, r0
    mov.w   r0, @r1
LnearReturn:
    add     #72, r15
    add     #72, r15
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
Lnear_cycles:    .long _gSFS_cycles_this_time
Lnear_count:     .long _gSFS_count
Lnear_total:     .long _gSFS_total_cycles
Lnear_max:       .long _gSFS_max_cycles
Lnear_search:    .long _SearchForSection
Lnear_memcpy:    .long _memcpy
Lnear_random2:   .long _IRandomBetween
Lnear_top_up:    .long _TopUpRandomRoute
Lnear_opponents: .long _gOpponents
Lnear_ai:        .long _gProgram_state + 0x5ec0
! 100, -1/16, 1/6.9
Lnear_stopping:  .long 0x42c80000, 0xbd800000, 0x3e1467e2
Lnear_stride:    .word 0x1c0
Lnear_strength:  .word 0x19c
.align 2
Lnear_text_player: .asciz "No path section near player. THIS CAN'T HAPPEN!"
Lnear_text_us:     .asciz "No path section near us. THIS CAN'T HAPPEN!"
.align 2
.size _NewCalcGetNearPlayerRoute, . - _NewCalcGetNearPlayerRoute
#endif

#ifdef C2_ASM_ProcessPursueAndTwat
! void ProcessPursueAndTwat(tOpponent_spec* opp, tProcess_objective_command command)
! r8 opp, r9 now, r10 car, r11 &opp->pursue_car_data (opp+0x114), r12 pursuee,
! r13 &car position.  data: 0 pursuee, 4 next check, 8 backup, 12 twatted,
! 16 visible, 20 away, 24 and 56 node positions, 96 width, 100 length, 108 state.
! Frame: 0 outgoing, 4 distance, 8 direction, 20 intersect.
.macro PUR_STATE
    mov     #108, r0
    mov.b   @(r0,r11), r0
    extu.b  r0, r0
.endm
.macro PUR_SET_STATE value
    mov     #108, r0
    mov     #\value, r1
    mov.b   r1, @(r0,r11)
.endm
! ProcessFollowPath(opp, command, 1, third, 0)
.macro PUR_FOLLOW command, third
    mov     #0, r1
    mov.l   r1, @r15
    mov     #\third, r7
    mov     #1, r6
    mov     #\command, r5
    mov.l   Lpur_follow\@, r1
    jsr     @r1
    mov     r8, r4
    bra     98f
    nop
.align 2
Lpur_follow\@: .long _ProcessFollowPath
98:
.endm
! FindNearestGeneralSection(pursuee, pos, &direction, &intersect, &distance)
.macro PUR_FIND
    mov     r15, r1
    add     #4, r1
    mov.l   r1, @r15
    mov     r15, r6
    add     #8, r6
    mov     r15, r7
    add     #20, r7
    mov     r13, r5
    mov.l   Lpur_find\@, r1
    jsr     @r1
    mov     r12, r4
    bra     98f
    nop
.align 2
Lpur_find\@: .long _FindNearestGeneralSection
98:
.endm

.text
.align 2
.globl _ProcessPursueAndTwat
.type _ProcessPursueAndTwat, @function
_ProcessPursueAndTwat:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    add     #-32, r15
    mov     r4, r8
    mov.w   Lpur_data, r11
    add     r4, r11
    mov.l   @(8,r4), r10
    mov.l   Lpur_time, r1
    mov.l   @r1, r9
    tst     r5, r5
    bt      LpurStart
    mov     r5, r0
    cmp/eq  #1, r0
    bt      LpurRun
    bra     LpurReturn
    nop
LpurStart:
    mov     r11, r1
    add     #36, r1
    mov.w   Lpur_ten_thousand, r0
    mov.w   r0, @r1
    add     #32, r1
    mov.w   r0, @r1
    mov     r11, r1
    add     #52, r1
    mov     #1, r0
    mov.b   r0, @r1
    add     #32, r1
    mov.b   r0, @r1
    mov     r11, r1
    add     #88, r1
    mov.l   Lpur_node_indices, r0
    mov.l   r0, @r1
    mov.l   Lpur_speeds, r0
    mov.l   r0, @(4,r1)
    mov.l   Lpur_half, r0
    mov.l   r0, @(8,r1)
    mov     #0, r0
    mov     r11, r1
    add     #104, r1
    mov.b   r0, @r1
    mov.l   r0, @(8,r11)
    mov.l   r0, @(4,r11)
    mov.l   r0, @(16,r11)
    mov.l   r0, @(12,r11)
    mov.l   r9, @(20,r11)
    mov.b   r0, @(4,r1)
    bra     LpurReturn
    nop
.align 2
Lpur_time:          .long _gTime_stamp_for_this_munging
Lpur_node_indices:  .long 0x27112710
Lpur_speeds:        .long 0xffff0000
Lpur_half:          .long 0x3f000000
Lpur_data:          .word 0x114
Lpur_ten_thousand:  .word 10000
.align 2
LpurRun:
    mov.w   Lpur_driver, r0
    mov.b   @(r0,r10), r0
    cmp/eq  #3, r0
    bf      1f
    mov     r8, r1
    add     #20, r1
    fmov.s  @r1, fr2
    mov.l   Lpur_precinct, r1
    fmov.s  @r1, fr1
    fcmp/gt fr1, fr2
    bf      1f
    bra     LpurObjective
    mov     #9, r5
1:  mov     r8, r1
    add     #24, r1
    fmov.s  @r1, fr1
    mov.l   Lpur_near, r1
    fmov.s  @r1, fr2
    mov     r11, r1
    add     #100, r1
    fcmp/gt fr2, fr1
    bf      2f
    fmov.s  fr1, @r1
    bra     3f
    mov.l   r9, @(20,r11)
2:  fmov.s  fr2, @r1
3:  mov     r8, r1
    add     #90, r1
    add     #90, r1
    mov.l   @r1, r0
    cmp/eq  #3, r0
    bt      LpurStay
    mov.l   @r8, r2
    mov.w   Lpur_stride, r1
    mul.l   r1, r2
    mov.l   Lpur_opponents, r1
    mov.l   @r1, r1
    sts     macl, r2
    add     r2, r1
    mov.w   Lpur_grudge, r0
    mov.b   @(r0,r1), r0
    extu.b  r0, r0
    mov     #14, r1
    cmp/hi  r1, r0
    bt      LpurStay
    ! no grudge any more: ask for something else to do
    mov.w   Lpur_flags, r0
    mov.w   @(r0,r8), r1
    mov     #1, r2
    or      r2, r1
    mov.w   r1, @(r0,r8)
    mov.l   @(4,r8), r0
    mov.l   Lpur_pursuing, r2
    cmp/eq  #2, r0
    bt      6f
    mov.l   Lpur_getting_near, r2
    cmp/eq  #4, r0
    bt      6f
    mov.l   Lpur_completing, r2
    cmp/eq  #1, r0
    bf      7f
6:  mov.l   @r2, r1
    add     #-1, r1
    mov.l   r1, @r2
7:  bra     LpurReturn
    nop
.align 2
Lpur_precinct:     .long _gOppo_pursuit_precinct_distance
Lpur_near:         .long _gOppo_pursuit_near_distance
Lpur_opponents:    .long _gOpponents
Lpur_pursuing:     .long _gNum_of_opponents_pursuing
Lpur_getting_near: .long _gNum_of_opponents_getting_near
Lpur_completing:   .long _gNum_of_opponents_completing_race
Lpur_driver:       .word 0x81
Lpur_stride:       .word 0x1c0
Lpur_grudge:       .word 0x1b8
Lpur_flags:        .word 0xb0
.align 2
LpurStay:
    mov.l   @r11, r12
    mov.l   @(16,r10), r13
    add     #80, r13
    PUR_STATE
    cmp/eq  #3, r0
    bf      1f
    bra     LpurSwitch
    nop
    ! stuck against a stopped car, or away from them for too long: back off
1:  mov.l   @(12,r11), r1
    mov.w   Lpur_1000, r2
    add     r1, r2
    cmp/hs  r9, r2
    bt      2f
    mov.w   Lpur_3000, r2
    add     r1, r2
    cmp/hi  r9, r2
    bf      2f
    mov.l   @(8,r12), r2
    add     #104, r2
    fmov.s  @r2+, fr0
    fmov.s  @r2+, fr2
    fmul    fr2, fr2
    fmac    fr0, fr0, fr2
    fmov.s  @r2, fr0
    fmac    fr0, fr0, fr2
    fsqrt   fr2
    mov.l   Lpur_stationary, r2
    fmov.s  @r2, fr3
    fcmp/gt fr2, fr3
    bt      LpurBackOff
2:  mov.l   @(20,r11), r2
    mov.w   Lpur_7000, r3
    add     r3, r2
    cmp/hs  r9, r2
    bt      LpurLook
    add     r3, r1
    cmp/hs  r9, r1
    bt      LpurLook
    mov.l   @(8,r11), r1
    mov.w   Lpur_10000, r3
    add     r3, r1
    cmp/hs  r9, r1
    bt      LpurLook
LpurBackOff:
    mov.l   r9, @(8,r11)
    PUR_SET_STATE 3
    bra     LpurSwitch
    nop
LpurLook:
    mov.w   Lpur_flags2, r0
    mov.w   @(r0,r8), r1
    mov     r1, r0
    tst     #32, r0
    bt      LpurHonest
    mov     r8, r1
    add     #24, r1
    fmov.s  @r1, fr1
    mov.l   Lpur_cheat, r1
    fmov.s  @r1, fr2
    fcmp/gt fr1, fr2
    bf      3f
    mov.l   @(16,r12), r4
    add     #80, r4
    mov.l   Lpur_visible, r1
    jsr     @r1
    mov     r13, r5
    tst     r0, r0
    bt      3f
    bra     LpurSeen
    mov.l   r9, @(16,r11)
3:  mov     #0, r1
    bra     LpurSeen
    mov.l   r1, @(16,r11)
LpurHonest:
    mov.w   Lpur_in_view, r2
    tst     r2, r1
    bf      5f
    mov.l   @(4,r11), r1
    cmp/hs  r9, r1
    bt      LpurSeen
    mov     r8, r1
    add     #24, r1
    fmov.s  @r1, fr1
    mov.l   Lpur_sight, r1
    fmov.s  @r1, fr2
    fcmp/gt fr1, fr2
    bf      LpurSeen
    mov.l   @(16,r12), r4
    add     #80, r4
    mov.l   Lpur_visible, r1
    jsr     @r1
    mov     r13, r5
    tst     r0, r0
    bt      LpurSeen
5:  mov.l   r9, @(16,r11)
    mov.w   Lpur_900, r1
    add     r9, r1
    mov.l   r1, @(4,r11)
    bra     LpurSeen
    nop
.align 2
Lpur_stationary: .long _gOppo_pursuit_stationary_speed
Lpur_cheat:      .long _gOppo_pursuit_cheat_distance
Lpur_sight:      .long _gOppo_pursuit_sight_distance
Lpur_visible:    .long _PointVisibleFromHere
Lpur_1000:       .word 1000
Lpur_3000:       .word 3000
Lpur_7000:       .word 7000
Lpur_10000:      .word 10000
Lpur_900:        .word 900
Lpur_flags2:     .word 0xb0
Lpur_in_view:    .word 0x200
.align 2
LpurSeen:
    mov.l   @(16,r11), r1
    mov.w   Lpur_3000b, r2
    add     r2, r1
    cmp/hs  r1, r9
    bt      LpurLost
    PUR_STATE
    cmp/eq  #2, r0
    bf      1f
    bra     LpurSwitch
    nop
1:  PUR_SET_STATE 2
    PUR_FOLLOW 0, 1
    bra     LpurSwitch
    nop
LpurLost:
    mov.w   Lpur_nodes, r0
    mov.b   @(r0,r12), r0
    extu.b  r0, r0
    mov     #1, r1
    cmp/hi  r1, r0
    bt      2f
    bra     LpurGetNear
    nop
2:  PUR_STATE
    cmp/eq  #1, r0
    bf      3f
    bra     LpurSwitch
    nop
3:  PUR_FIND
    mov     r0, r14
    PUR_SET_STATE 1
    mov     r15, r1
    add     #4, r1
    fmov.s  @r1, fr2
    mov.l   Lpur_trail, r1
    fmov.s  @r1, fr1
    fcmp/gt fr1, fr2
    bt      4f
    mov     r14, r0
    cmp/eq  #-1, r0
    bf      5f
4:  bra     LpurGetNear
    nop
5:  mov     #116, r1
    add     r1, r1
    add     r8, r1
    mov.w   r14, @r1
    PUR_FOLLOW 0, 0
    bra     LpurSwitch
    nop
.align 2
Lpur_trail:  .long _gOppo_pursuit_trail_distance
Lpur_3000b:  .word 3000
Lpur_nodes:  .word 0x1538
.align 2
LpurSwitch:
    PUR_STATE
    cmp/eq  #1, r0
    bt      LpurTrail
    cmp/eq  #2, r0
    bf      1f
    bra     LpurAim
    nop
1:  cmp/eq  #3, r0
    bf      2f
    bra     LpurReverse
    nop
2:  bra     LpurReturn
    nop
LpurTrail:
    mov.w   Lpur_shifted, r0
    mov.b   @(r0,r12), r0
    tst     r0, r0
    bt      LpurAlong
    mov     #116, r14
    add     r14, r14
    add     r8, r14
    mov.w   @r14, r0
    mov.w   Lpur_15000, r1
    cmp/gt  r1, r0
    bf      3f
    add     #-1, r0
    bra     LpurAlong
    mov.w   r0, @r14
    ! not on the trail yet: try to join it
3:  PUR_FIND
    mov     r0, r9
    cmp/eq  #-1, r0
    bt      4f
    mov     r15, r1
    add     #4, r1
    fmov.s  @r1, fr2
    mov.l   Lpur_trail2, r1
    fmov.s  @r1, fr1
    fcmp/gt fr1, fr2
    bt      4f
    mov     r15, r4
    add     #20, r4
    mov.l   Lpur_visible2, r1
    jsr     @r1
    mov     r13, r5
    tst     r0, r0
    bf      5f
4:  bra     LpurGetNear
    nop
5:  mov.w   r9, @r14
    PUR_FOLLOW 0, 0
LpurAlong:
    PUR_FOLLOW 1, 0
    add     #-1, r0
    mov     #1, r1
    cmp/hi  r1, r0
    bf      LpurGetNear
    bra     LpurReturn
    nop
LpurGetNear:
    mov     #4, r5
LpurObjective:
    mov.l   Lpur_new_objective, r1
    jsr     @r1
    mov     r8, r4
    bra     LpurReturn
    nop
.align 2
Lpur_trail2:        .long _gOppo_pursuit_trail_distance
Lpur_visible2:      .long _PointVisibleFromHere
Lpur_new_objective: .long _NewObjective
Lpur_shifted:       .word 0x153a
Lpur_15000:         .word 15000
.align 2
LpurAim:
    ! aim a straight section at where the pursuee is going to be
    mov     r11, r1
    add     #24, r1
    fmov.s  @r13, fr1
    fmov.s  fr1, @r1
    mov     r13, r3
    add     #4, r3
    fmov.s  @r3, fr1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r3
    fmov.s  @r3, fr2
    add     #4, r1
    fmov.s  fr2, @r1
    mov.l   @(16,r12), r2
    mov.l   @(8,r12), r3
    mov     r2, r7
    add     #80, r7
    add     #88, r2
    fmov.s  @r13, fr1
    fmov.s  @r2, fr5
    mov     r13, r2
    add     #4, r2
    fmov.s  @r2+, fr3
    fmov.s  @r2, fr2
    fsub    fr2, fr5
    fmov.s  @r7+, fr0
    fsub    fr1, fr0
    fmov.s  @r7, fr1
    fsub    fr3, fr1
    mov     r3, r6
    add     #104, r6
    fmov.s  @r6+, fr4
    mov.l   @(8,r10), r2
    add     #104, r2
    fmov.s  @r2+, fr2
    fmov    fr4, fr6
    fsub    fr2, fr6
    fmov.s  @r2+, fr3
    fmul    fr1, fr1
    fmov.s  @r6+, fr2
    fmov.s  @r2, fr7
    fsub    fr3, fr2
    fmov.s  @r6, fr3
    fmac    fr0, fr0, fr1
    fmov    fr5, fr0
    fsub    fr7, fr3
    fmul    fr2, fr2
    fmac    fr0, fr5, fr1
    fmov    fr6, fr0
    fmac    fr0, fr6, fr2
    fmov    fr3, fr0
    fsqrt   fr1
    fmac    fr0, fr3, fr2
    fsqrt   fr2
    mov     r15, r2
    add     #4, r2
    fmov.s  fr1, @r2
    mov.l   Lpur_one, r2
    fmov.s  @r2, fr3
    fcmp/gt fr2, fr3
    bt      1f
    fmov    fr1, fr3
    fdiv    fr2, fr3
    mov.l   Lpur_scale, r2
    fmov.s  @r2, fr2
    bra     2f
    fmul    fr3, fr2
1:  mov.l   Lpur_zero, r2
    fmov.s  @r2, fr2
2:  mov     r11, r7
    add     #56, r7
    fmul    fr2, fr4
    fmov.s  fr4, @r7
    mov.l   @(8,r12), r2
    add     #108, r2
    fmov.s  @r2+, fr3
    fmul    fr2, fr3
    fmov.s  @r2, fr5
    fmul    fr5, fr2
    mov     r7, r3
    add     #4, r3
    fmov.s  fr3, @r3
    add     #4, r3
    fmov.s  fr2, @r3
    mov.l   @(16,r12), r2
    add     #80, r2
    fmov.s  @r2+, fr5
    fadd    fr5, fr4
    fmov.s  fr4, @r7
    fmov.s  @r2+, fr4
    fadd    fr4, fr3
    add     #4, r7
    fmov.s  fr3, @r7
    fmov.s  @r2, fr3
    fadd    fr3, fr2
    add     #4, r7
    fmov.s  fr2, @r7
    mov.l   Lpur_minimum, r2
    fmov.s  @r2, fr2
    fcmp/gt fr1, fr2
    movt    r1
    mov.l   r1, @r15
    mov     #1, r7
    mov     #1, r6
    mov     #1, r5
    mov.l   Lpur_follow_aim, r1
    jsr     @r1
    mov     r8, r4
    bra     LpurReturn
    nop
.align 2
Lpur_one:        .long _gOppo_pursuit_one
Lpur_scale:      .long _gOppo_pursuit_velocity_scale
Lpur_zero:       .long _gOppo_render_zero
Lpur_minimum:    .long _gOppo_pursuit_minimum_velocity_ratio
Lpur_follow_aim: .long _ProcessFollowPath
LpurReverse:
    mov.l   @(8,r11), r1
    mov.w   Lpur_2200, r3
    add     r3, r1
    mov.l   @(8,r10), r2
    add     #4, r2
    mov.w   Lpur_acc, r4
    add     r10, r4
    mov.w   Lpur_brake, r5
    add     r10, r5
    fmov.s  @r2, fr1
    cmp/hs  r9, r1
    bt      1f
    fldi0   fr2
    fmov.s  fr2, @r4
    mov.l   Lpur_reverse_brake, r1
    fmov.s  @r1, fr3
    fmul    fr3, fr1
    fmov.s  fr1, @r5
    mov.l   @(8,r11), r1
    mov.w   Lpur_3000c, r3
    add     r3, r1
    cmp/hs  r9, r1
    bt      LpurReturn
    fmov.s  fr2, @r5
    PUR_SET_STATE 0
    bra     LpurReturn
    nop
1:  mov.w   Lpur_curvature, r1
    add     r10, r1
    fldi0   fr2
    fmov.s  fr2, @r1
    fmov.s  fr2, @r5
    mov.l   Lpur_reverse_acc, r1
    fmov.s  @r1, fr2
    fmul    fr2, fr1
    fmov.s  fr1, @r4
LpurReturn:
    add     #32, r15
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
Lpur_reverse_brake: .long _gOppo_pursuit_reverse_brake
Lpur_reverse_acc:   .long _gOppo_pursuit_reverse_acceleration
Lpur_2200:          .word 2200
Lpur_3000c:         .word 3000
Lpur_acc:           .word 0x12b8
Lpur_brake:         .word 0x12c0
Lpur_curvature:     .word 0x1254
.align 2
.size _ProcessPursueAndTwat, . - _ProcessPursueAndTwat
#endif
