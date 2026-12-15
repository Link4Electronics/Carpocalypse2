! SH4 face loop of the Dreamcast BRender driver: cull, strip and copy the faces
! whose vertices are all in front of the near plane. Guarded by the
! C2_ASM_<name> define that cmake/DreamcastAsm.cmake sets; without it the C
! reference code in gstored.c is used.
!
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCEmitFaces
! void DCEmitFaces(dc_run* run)        r4
!
! dc_run: 0 proj (32 bytes per vertex, flags 0 = behind the near plane),
!         4 face (v11face, 16 bytes), 8 faces left, 12 out (32-byte aligned),
!         16 limit (last `out` that still takes a triangle), 20 facing,
!         24 one_sided, 28 strip a (< 0: none), 32 strip b,
!         36 min_area (a one-sided face must cover more than this, times facing)
! Returns with `left` faces unprocessed: none left, the list full, or the
! current face needs clipping.
!
! r1 proj, r2 face, r3 left, r5 out, r6 limit, r7 one_sided, r8/r9 strip,
! r10-r12 the face's vertex numbers, fr4 facing (+1 or -1), fr5 min_area.
! A face whose three outcodes (vertex offset 28) share a bit is off screen.

! Copies vertex \idx to the list. The line is allocated without being read.
    .macro  COPY idx
    mov     \idx, r13
    shll2   r13
    shll2   r13
    shll    r13
    add     r1, r13
    fschg                       ! fmov moves pairs
    fmov    @r13+, dr0
    fmov    @r13+, dr2
    fmov    @r13+, dr6
    fmov    @r13, dr8
    movca.l r0, @r5
    add     #32, r5
    fmov    dr8, @-r5
    fmov    dr6, @-r5
    fmov    dr2, @-r5
    fmov    dr0, @-r5
    add     #32, r5
    fschg
    .endm

! Sets T and leaves when vertex \idx is behind the near plane.
    .macro  VERTEX idx, ptr
    mov     \idx, \ptr
    shll2   \ptr
    shll2   \ptr
    shll    \ptr
    add     r1, \ptr
    mov.l   @\ptr, r0
    tst     r0, r0
    .endm

    .align 2
    .globl _DCEmitFaces
    .type _DCEmitFaces, @function
_DCEmitFaces:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    mov.l   r4, @-r15           ! r4 is a scratch register in the loop
    mov.l   @r4, r1
    mov.l   @(4,r4), r2
    mov.l   @(8,r4), r3
    mov.l   @(12,r4), r5
    mov.l   @(16,r4), r6
    mov     r4, r0
    add     #20, r0
    fmov.s  @r0, fr4
    mov.l   @(24,r4), r7
    mov.l   @(28,r4), r8
    mov.l   @(32,r4), r9
    mov     r4, r0
    add     #36, r0
    fmov.s  @r0, fr5

.Lface:
    tst     r3, r3
    bt      .Ldone_far
    cmp/hi  r6, r5              ! list full
    bt      .Ldone_far
    mov     r2, r0
    mov.w   @r0+, r10
    mov.w   @r0+, r11
    mov.w   @r0, r12
    extu.w  r10, r10
    extu.w  r11, r11
    extu.w  r12, r12
    VERTEX  r12, r14
    bt      .Ldone_far
    VERTEX  r11, r14
    bt      .Ldone_far
    VERTEX  r10, r13
    bf      .Lfront
.Ldone_far:
    bra     .Ldone
    nop

.Lfront:
    mov     r12, r0
    shll2   r0
    shll2   r0
    shll    r0
    add     r1, r0
    mov.l   @(28,r0), r0        ! outcode of c; 0 (the usual case): visible
    tst     r0, r0
    bt      .Lvisible
    mov.l   @(28,r13), r4
    and     r4, r0
    mov.l   @(28,r14), r4
    tst     r4, r0              ! T: no bit common to the three
    bt      .Lvisible
    bra     .Lnext
    nop
.Lvisible:
    tst     r7, r7
    bt      .Lstrip
    mov     r12, r0             ! r13 = a, r14 = b, r0 = c
    shll2   r0
    shll2   r0
    shll    r0
    add     r1, r0
    add     #4, r13
    add     #4, r14
    add     #4, r0
    fmov.s  @r13+, fr0          ! ax
    fmov.s  @r13, fr1           ! ay
    fmov.s  @r14+, fr2          ! bx
    fmov.s  @r14, fr3           ! by
    fmov.s  @r0+, fr6           ! cx
    fmov.s  @r0, fr7            ! cy
    fsub    fr0, fr2
    fsub    fr1, fr7
    fsub    fr0, fr6
    fsub    fr1, fr3
    fmul    fr7, fr2            ! (bx - ax) * (cy - ay)
    fmul    fr3, fr6            ! (cx - ax) * (by - ay)
    fsub    fr6, fr2
    fmul    fr4, fr2
    fcmp/gt fr5, fr2            ! T: faces the camera
    bt      .Lstrip
    bra     .Lnext
    nop

! A face holding the strip's last two vertices adds only its third one (r14).
.Lstrip:
    cmp/pz  r8
    bf      .Lnew
    cmp/eq  r10, r8
    bf      2f
    cmp/eq  r11, r9
    bt/s    .Ljoin
    mov     r12, r14
    cmp/eq  r12, r9
    bt/s    .Ljoin
    mov     r11, r14
2:  cmp/eq  r11, r8
    bf      3f
    cmp/eq  r10, r9
    bt/s    .Ljoin
    mov     r12, r14
    cmp/eq  r12, r9
    bt/s    .Ljoin
    mov     r10, r14
3:  cmp/eq  r12, r8
    bf      .Lnew
    cmp/eq  r10, r9
    bt/s    .Ljoin
    mov     r11, r14
    cmp/eq  r11, r9
    bt/s    .Ljoin
    mov     r10, r14

! A new strip: the vertex the next face lacks goes first.
.Lnew:
    mov     #1, r0
    cmp/hi  r0, r3              ! is there a next face?
    bf      .Lordered
    mov     r2, r0
    add     #16, r0
    mov.w   @r0+, r13
    mov.w   @r0+, r14
    mov.w   @r0, r0
    extu.w  r13, r13
    extu.w  r14, r14
    extu.w  r0, r0
    cmp/eq  r13, r10
    bt      1f
    cmp/eq  r14, r10
    bt      1f
    cmp/eq  r0, r10
    bf      .Lordered           ! first vertex: keep the order
1:  cmp/eq  r13, r11
    bt      2f
    cmp/eq  r14, r11
    bt      2f
    cmp/eq  r0, r11
    bt      2f
    mov     r10, r0             ! second: 11, 12, 10
    mov     r11, r10
    mov     r12, r11
    bra     .Lordered
    mov     r0, r12
2:  cmp/eq  r13, r12
    bt      .Lordered
    cmp/eq  r14, r12
    bt      .Lordered
    cmp/eq  r0, r12
    bt      .Lordered
    mov     r12, r0             ! third: 12, 10, 11
    mov     r11, r12
    mov     r10, r11
    mov     r0, r10
.Lordered:
    mov     r11, r8
    mov     r12, r9
    COPY    r10
    COPY    r11
    COPY    r12
    bra     .Lend
    nop

.Ljoin:
    mov     r9, r8
    mov     r14, r9
    mov     r5, r0              ! the vertex before is no longer the last one
    add     #-32, r0
    mov.l   .Lvertex, r13
    mov.l   r13, @r0
    COPY    r14
.Lend:
    mov     r5, r0
    add     #-32, r0
    mov.l   .Leol, r13
    mov.l   r13, @r0

.Lnext:
    add     #16, r2
    add     #-1, r3
    bra     .Lface
    nop

.Ldone:
    mov.l   @r15+, r4
    mov.l   r2, @(4,r4)
    mov.l   r3, @(8,r4)
    mov.l   r5, @(12,r4)
    mov.l   r8, @(28,r4)
    mov.l   r9, @(32,r4)
    mov.l   @r15+, r14
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8           ! (delay slot)
    .align 2
.Lvertex:
    .long   0xe0000000          ! PVR_CMD_VERTEX
.Leol:
    .long   0xf0000000          ! PVR_CMD_VERTEX_EOL
    .size _DCEmitFaces, .-_DCEmitFaces
#endif

#ifdef C2_ASM_DCMatrix4Mul
! void DCMatrix4Mul(br_matrix4* a,        r4
!                   const br_matrix4* b,  r5
!                   const br_matrix4* c)  r6   a = b * c
!
! Row vectors: each row of b goes through c, loaded into XMTRX (its memory
! order is the one FTRV wants, see transform.S).
    .align 2
    .globl _DCMatrix4Mul
    .type _DCMatrix4Mul, @function
_DCMatrix4Mul:
    frchg                       ! fr0-fr15 now name the XMTRX bank
    fmov.s  @r6+, fr0
    fmov.s  @r6+, fr1
    fmov.s  @r6+, fr2
    fmov.s  @r6+, fr3
    fmov.s  @r6+, fr4
    fmov.s  @r6+, fr5
    fmov.s  @r6+, fr6
    fmov.s  @r6+, fr7
    fmov.s  @r6+, fr8
    fmov.s  @r6+, fr9
    fmov.s  @r6+, fr10
    fmov.s  @r6+, fr11
    fmov.s  @r6+, fr12
    fmov.s  @r6+, fr13
    fmov.s  @r6+, fr14
    fmov.s  @r6+, fr15
    frchg                       ! back to the normal bank
    mov     #4, r0
    add     #16, r4             ! each row is stored backwards
1:  fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fmov.s  @r5+, fr2
    fmov.s  @r5+, fr3
    ftrv    xmtrx, fv0
    fmov.s  fr3, @-r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr0, @-r4
    dt      r0
    bf/s    1b
    add     #32, r4             ! (delay slot) end of the next row
    rts
    nop
    .size _DCMatrix4Mul, .-_DCMatrix4Mul
#endif

#ifdef C2_ASM_DCMatrix4Mul34
! void DCMatrix4Mul34(br_matrix4* a,         r4
!                     const br_matrix34* b,  r5  (4 rows of 3)
!                     const br_matrix4* c)   r6   a = b * c, b's fourth column 0,0,0,1
    .align 2
    .globl _DCMatrix4Mul34
    .type _DCMatrix4Mul34, @function
_DCMatrix4Mul34:
    frchg
    fmov.s  @r6+, fr0
    fmov.s  @r6+, fr1
    fmov.s  @r6+, fr2
    fmov.s  @r6+, fr3
    fmov.s  @r6+, fr4
    fmov.s  @r6+, fr5
    fmov.s  @r6+, fr6
    fmov.s  @r6+, fr7
    fmov.s  @r6+, fr8
    fmov.s  @r6+, fr9
    fmov.s  @r6+, fr10
    fmov.s  @r6+, fr11
    fmov.s  @r6+, fr12
    fmov.s  @r6+, fr13
    fmov.s  @r6+, fr14
    fmov.s  @r6+, fr15
    frchg
    mov     #3, r0
    add     #16, r4             ! each row is stored backwards
1:  fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fmov.s  @r5+, fr2
    fldi0   fr3
    ftrv    xmtrx, fv0
    dt      r0
    fmov.s  fr3, @-r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr0, @-r4
    bf/s    1b
    add     #32, r4             ! (delay slot) end of the next row
    fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fmov.s  @r5+, fr2
    fldi1   fr3
    ftrv    xmtrx, fv0
    fmov.s  fr3, @-r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    rts
    fmov.s  fr0, @-r4           ! (delay slot)
    .size _DCMatrix4Mul34, .-_DCMatrix4Mul34
#endif

#ifdef C2_ASM_DCMatrix34Mul
! void DCMatrix34Mul(br_matrix34* a,         r4  (4 rows of 3)
!                    const br_matrix34* b,   r5
!                    const br_matrix34* c)   r6   a = b * c; a may be c
! C reference in ../../commonrend/renderer.c
    .align 2
    .globl _DCMatrix34Mul
    .type _DCMatrix34Mul, @function
_DCMatrix34Mul:
    frchg                       ! all of c goes into XMTRX before a is written
    fmov.s  @r6+, fr0
    fmov.s  @r6+, fr1
    fmov.s  @r6+, fr2
    fldi0   fr3
    fmov.s  @r6+, fr4
    fmov.s  @r6+, fr5
    fmov.s  @r6+, fr6
    fldi0   fr7
    fmov.s  @r6+, fr8
    fmov.s  @r6+, fr9
    fmov.s  @r6+, fr10
    fldi0   fr11
    fmov.s  @r6+, fr12
    fmov.s  @r6+, fr13
    fmov.s  @r6+, fr14
    fldi1   fr15
    frchg
    mov     #3, r0
    add     #12, r4             ! each row is stored backwards
1:  fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fmov.s  @r5+, fr2
    fldi0   fr3
    ftrv    xmtrx, fv0
    dt      r0
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr0, @-r4
    bf/s    1b
    add     #24, r4             ! (delay slot) end of the next row
    fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fmov.s  @r5+, fr2
    fldi1   fr3
    ftrv    xmtrx, fv0
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    rts
    fmov.s  fr0, @-r4           ! (delay slot)
    .size _DCMatrix34Mul, .-_DCMatrix34Mul
#endif
