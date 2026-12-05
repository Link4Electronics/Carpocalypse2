! Joint solver (Dreamcast). C references: ../physics.c.
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_RqBackSub
! void RqBackSub(const float* pR, const float* pQ, const float* pRhs, float* pX, int pDim)
! r4 R, r5 Q, r6 B, r7 X, @r15 pDim (1..100). Solves R T = B by substitution,
! then X = Q transposed times T. Same order of additions as the C.
    .align 2
    .globl _RqBackSub
    .type _RqBackSub, @function
_RqBackSub:
    mov.l   @r15, r3            ! n
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    add     #-100, r15          ! float T[100]
    add     #-100, r15
    add     #-100, r15
    add     #-100, r15
    mov     r3, r2
    shll2   r2                  ! bytes in a row

    fmov.s  @r6, fr4
    fmov.s  @r4, fr3
    fdiv    fr3, fr4
    fmov.s  fr4, @r15           ! T[0]
    mov     #1, r1              ! i
    mov     r4, r8
    add     r2, r8              ! row i of R
    cmp/ge  r3, r1
    bt      .Lback
.Lrow:
    fldi0   fr2                 ! sum
    mov     r15, r9             ! T
    mov     r8, r10             ! R[i][0]
    mov     r1, r0
.Lsum:
    fmov.s  @r9+, fr0
    fmov.s  @r10+, fr1
    dt      r0
    bf/s    .Lsum
     fmac   fr0, fr1, fr2
    mov     r1, r0
    shll2   r0
    fmov.s  @(r0,r6), fr4
    fmov.s  @r10, fr3           ! R[i][i]
    fsub    fr2, fr4
    fdiv    fr3, fr4
    fmov.s  fr4, @(r0,r15)
    add     #1, r1
    cmp/ge  r3, r1
    bf/s    .Lrow
     add    r2, r8

.Lback:
    mov     r3, r1              ! columns left
.Lcol:
    mov     r5, r10             ! Q[0][i]
    mov     r15, r9
    fmov.s  @r10, fr2
    fmov.s  @r9+, fr0
    add     r2, r10
    fmul    fr0, fr2            ! x = Q[0][i] * T[0]
    mov     r3, r0
    add     #-1, r0
    tst     r0, r0
    bt      .Lstore
.Ldot:
    fmov.s  @r9+, fr0
    fmov.s  @r10, fr1
    add     r2, r10
    dt      r0
    bf/s    .Ldot
     fmac   fr0, fr1, fr2
.Lstore:
    fmov.s  fr2, @r7
    add     #4, r7
    dt      r1
    bf/s    .Lcol
     add    #4, r5

    add     #100, r15
    add     #100, r15
    add     #100, r15
    add     #100, r15
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
     mov.l  @r15+, r8
    .size _RqBackSub, . - _RqBackSub
#endif

#ifdef C2_ASM_FUN_004b77b0
! void FUN_004b77b0(int* pDestination, int* pJoint_data, int pCount)
! r4 right hand side, r5 joint rows, r6 count. Each joint's velocity along its
! axis. Same operations as the C as compiled. Offsets are asserted in physics.c.
    .align 2
    .globl _FUN_004b77b0
    .type _FUN_004b77b0, @function
_FUN_004b77b0:
    cmp/pl  r6
    bt      .Lvel_row
    rts
     nop
.Lvel_row:
    mov.l   @r5+, r1            ! joint
    mov     #92, r0
    mov.l   @(r0,r1), r0        ! limit type
    mov.l   @(4,r1), r2         ! object1
    mov     r2, r3
    add     #116, r3            ! omega
    fmov.s  @r3+, fr8
    fmov.s  @r3+, fr9
    fmov.s  @r3+, fr10
    cmp/eq  #11, r0
    bt      .Lvel_angle

    mov     r1, r7
    add     #20, r7             ! anchor1
    fmov.s  @r7+, fr4
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov    fr5, fr1            ! d = omega x anchor1
    fmul    fr10, fr1
    fneg    fr1
    fmov    fr6, fr0
    fmac    fr0, fr9, fr1
    fmov    fr6, fr2
    fmul    fr8, fr2
    fneg    fr2
    fmov    fr4, fr0
    fmac    fr0, fr10, fr2
    fmov    fr4, fr3
    fmul    fr9, fr3
    fneg    fr3
    fmov    fr5, fr0
    fmac    fr0, fr8, fr3
    mov.w   .Lvel_offset, r0
    add     r2, r0              ! velocity_car_space
    fmov.s  @r0+, fr0
    fadd    fr0, fr1
    fmov.s  @r0+, fr0
    fadd    fr0, fr2
    fmov.s  @r0, fr0
    fadd    fr0, fr3
    add     #12, r7             ! axis1
    fmov.s  @r7+, fr4
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov    fr3, fr11
    fmul    fr6, fr11
    fmov    fr1, fr0
    fmac    fr0, fr4, fr11
    fmov    fr2, fr0
    fmac    fr0, fr5, fr11
    fmov    fr11, fr0
    fneg    fr0
    mov.l   @(8,r1), r2         ! object2
    tst     r2, r2
    bt/s    .Lvel_next
     fmov.s fr0, @r4

    mov     r2, r3
    add     #116, r3
    fmov.s  @r3+, fr8
    fmov.s  @r3+, fr9
    fmov.s  @r3+, fr10
    mov     r1, r7
    add     #32, r7             ! anchor2
    fmov.s  @r7+, fr4
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov    fr4, fr1
    fmul    fr9, fr1
    fneg    fr1
    fmov    fr8, fr0
    fmac    fr0, fr5, fr1
    fmov    fr8, fr2
    fmul    fr6, fr2
    fneg    fr2
    fmov    fr4, fr0
    fmac    fr0, fr10, fr2
    fmov    fr5, fr3
    fmul    fr10, fr3
    fneg    fr3
    fmov    fr9, fr0
    fmac    fr0, fr6, fr3
    mov.w   .Lvel_offset, r0
    add     r2, r0
    fmov.s  @r0+, fr4           ! this side adds the velocity swapped end for end
    fmov.s  @r0+, fr5
    fmov.s  @r0, fr6
    fadd    fr6, fr1
    fadd    fr5, fr2
    fadd    fr4, fr3
    add     #12, r7             ! axis2
    fmov.s  @r7+, fr4
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov    fr2, fr7
    fmul    fr5, fr7
    fmov    fr6, fr0
    fmac    fr0, fr1, fr7
    fmov    fr4, fr0
    fmac    fr0, fr3, fr7
    fsub    fr11, fr7
    bra     .Lvel_next
     fmov.s fr7, @r4

.Lvel_angle:                    ! limit 11: angular only
    mov     r1, r7
    add     #44, r7             ! axis1
    fmov.s  @r7+, fr4
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov    fr10, fr11
    fmul    fr6, fr11
    fmov    fr8, fr0
    fmac    fr0, fr4, fr11
    fmov    fr9, fr0
    fmac    fr0, fr5, fr11
    fmov    fr11, fr0
    fneg    fr0
    mov.l   @(8,r1), r2
    tst     r2, r2
    bt/s    .Lvel_next
     fmov.s fr0, @r4
    add     #116, r2
    fmov.s  @r2+, fr8
    fmov.s  @r2+, fr9
    fmov.s  @r2+, fr10
    fmov.s  @r7+, fr4           ! axis2
    fmov.s  @r7+, fr5
    fmov.s  @r7+, fr6
    fmov    fr4, fr7
    fmul    fr8, fr7
    fmov    fr6, fr0
    fmac    fr0, fr10, fr7
    fmov    fr5, fr0
    fmac    fr0, fr9, fr7
    fsub    fr11, fr7
    fmov.s  fr7, @r4

.Lvel_next:
    dt      r6
    bt/s    .Lvel_out
     add    #4, r4
    bra     .Lvel_row
     nop
.Lvel_out:
    rts
     nop
.Lvel_offset:
    .word   424
    .size _FUN_004b77b0, . - _FUN_004b77b0
#endif

#ifdef C2_ASM_FUN_004c5830
! int FUN_004c5830(float* pMatrix, int pDim, float* pQ)
! r4 M, r5 n, r6 Q. RQ decomposition by Householder reflections, in place: M
! becomes lower triangular, Q orthonormal. 1 if some row was all zero.
! r7 bytes in a row, r8 row i of M from the diagonal, r9 row i of Q,
! r10 n-i, r11 i, r12 singular.
    .align 2
    .globl _FUN_004c5830
    .type _FUN_004c5830, @function
_FUN_004c5830:
    cmp/pl  r5
    bt      .Lrq_start
    rts
     mov    #0, r0
.Lrq_start:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov     r5, r7
    shll2   r7
    mov     r4, r8
    mov     r6, r9
    mov     r5, r10
    mov     #0, r11
    mov     #0, r12

    fldi0   fr0                 ! Q = identity
    mov     r6, r1
    mov     r5, r2
.Lrq_zero_row:
    mov     r5, r0
.Lrq_zero:
    fmov.s  fr0, @r1
    dt      r0
    bf/s    .Lrq_zero
     add    #4, r1
    dt      r2
    bf      .Lrq_zero_row
    fldi1   fr0
    mov     r6, r1
    mov     r5, r0
    mov     r7, r2
    add     #4, r2
.Lrq_one:
    fmov.s  fr0, @r1
    dt      r0
    bf/s    .Lrq_one
     add    r2, r1

.Lrq_row:
    fldi0   fr3                 ! scale = largest magnitude
    mov     r8, r1
    mov     r10, r0
.Lrq_scale:
    fmov.s  @r1+, fr1
    fabs    fr1
    fcmp/gt fr1, fr3
    bt      1f
    fmov    fr1, fr3
1:  dt      r0
    bf      .Lrq_scale
    fldi0   fr1
    fcmp/eq fr1, fr3
    bf      .Lrq_nonzero
    bra     .Lrq_next
     mov    #1, r12
.Lrq_nonzero:
    mov     r8, r1
    mov     r10, r0
.Lrq_divide:
    fmov.s  @r1, fr1
    fdiv    fr3, fr1
    fmov.s  fr1, @r1
    dt      r0
    bf/s    .Lrq_divide
     add    #4, r1
    fldi0   fr4
    mov     r8, r1
    mov     r10, r0
.Lrq_norm:
    fmov.s  @r1+, fr0
    dt      r0
    bf/s    .Lrq_norm
     fmac   fr0, fr0, fr4
    fsqrt   fr4
    fmov.s  @r8, fr1
    fldi0   fr2
    fcmp/gt fr2, fr1
    bt      1f
    fneg    fr4                 ! norm takes the diagonal's sign
1:  fadd    fr4, fr1
    fmov    fr4, fr5
    fmul    fr1, fr5            ! divisor
    fmov.s  fr1, @r8

    mov     r9, r3              ! columns 0..i of Q
    mov     r11, r2
    add     #1, r2
.Lrq_q_col:
    mov     r8, r1
    mov     r3, r0
    fldi0   fr1
    mov     r10, r4
.Lrq_q_sum:
    fmov.s  @r0, fr2
    add     r7, r0
    fmov.s  @r1+, fr0
    dt      r4
    bf/s    .Lrq_q_sum
     fmac   fr0, fr2, fr1
    fmov    fr1, fr6
    fdiv    fr5, fr6
    fneg    fr6                 ! -tau
    mov     r8, r1
    mov     r3, r0
    mov     r10, r4
.Lrq_q_update:
    fmov.s  @r1+, fr0
    fmov.s  @r0, fr1
    fmac    fr0, fr6, fr1
    fmov.s  fr1, @r0
    dt      r4
    bf/s    .Lrq_q_update
     add    r7, r0
    dt      r2
    bf/s    .Lrq_q_col
     add    #4, r3

    mov     r10, r2             ! rows i+1..n-1; r3 is already column i+1 of Q
    add     #-1, r2
    tst     r2, r2
    bt      .Lrq_row_done
    mov     r8, r5              ! r5: row j of M from column i
.Lrq_j:
    add     r7, r5
    mov     r8, r1
    mov     r5, r0
    fldi0   fr1
    mov     r10, r4
.Lrq_m_sum:
    fmov.s  @r0+, fr0
    fmov.s  @r1+, fr2
    dt      r4
    bf/s    .Lrq_m_sum
     fmac   fr0, fr2, fr1
    fmov    fr1, fr6
    fdiv    fr5, fr6
    mov     r8, r1
    mov     r3, r0
    fldi0   fr1
    mov     r10, r4
.Lrq_o_sum:
    fmov.s  @r0, fr0
    add     r7, r0
    fmov.s  @r1+, fr2
    dt      r4
    bf/s    .Lrq_o_sum
     fmac   fr0, fr2, fr1
    fmov    fr1, fr7
    fdiv    fr5, fr7
    fneg    fr6
    fneg    fr7
    mov     r8, r1
    mov     r5, r0
    mov     r10, r4
    mov     r3, r6              ! Q is not needed as a base any more
.Lrq_update:
    fmov.s  @r1+, fr0
    fmov.s  @r0, fr1
    fmac    fr0, fr6, fr1
    fmov.s  fr1, @r0
    add     #4, r0
    fmov.s  @r6, fr2
    fmac    fr0, fr7, fr2
    fmov.s  fr2, @r6
    dt      r4
    bf/s    .Lrq_update
     add    r7, r6
    dt      r2
    bf/s    .Lrq_j
     add    #4, r3

.Lrq_row_done:
    fmul    fr3, fr4
    fneg    fr4
    fmov.s  fr4, @r8            ! diagonal = -(norm * scale)
    fldi0   fr1                 ! zero what is right of it
    mov     r10, r0
    add     #-1, r0
    tst     r0, r0
    bt      .Lrq_next
    mov     r8, r1
    add     #4, r1
.Lrq_clear:
    fmov.s  fr1, @r1
    dt      r0
    bf/s    .Lrq_clear
     add    #4, r1
.Lrq_next:
    add     r7, r8              ! next diagonal
    add     #4, r8
    add     r7, r9
    add     #1, r11
    dt      r10
    bf      .Lrq_far
    mov     r12, r0
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
     mov.l  @r15+, r8
.Lrq_far:                       ! bf alone does not reach back
    bra     .Lrq_row
     nop
    .size _FUN_004c5830, . - _FUN_004c5830
#endif

#ifdef C2_ASM_FUN_004c4f40
! void FUN_004c4f40(float* pA, const float* pSource, int pCount, float* pB, const tU8* pTable)
! r4 A (100 wide), r5 source (100 wide), r6 n, r7 B (100 wide), @r15 table.
! Adds row n to the factorisation by n Givens-like reflections.
! r2 = 400, r3 rows left, r4 A[i][i], r7 row i of B, r8 &v[i], r9 row n of B,
! r10 &A[i][n].
    .align 2
    .globl _FUN_004c4f40
    .type _FUN_004c4f40, @function
_FUN_004c4f40:
    mov.l   @r15, r3            ! table
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.w   .Lgv_frame, r0
    sub     r0, r15             ! float v[101]
    mov     r15, r8
    mov.w   .Lgv_row, r2
    cmp/pz  r6
    bt      1f
    bra     .Lgv_tail_neg
     nop
1:
    mov     r6, r0
    mov.b   @(r0,r3), r1
    extu.b  r1, r1
    mulu.w  r2, r1              ! table[n] rows, in floats * 4
    mov     r6, r0
    add     #1, r0
    mov     r8, r9
    sts     macl, r1
.Lgv_gather:
    mov     r0, r11
    mov.b   @r3+, r0
    extu.b  r0, r0
    shll2   r0
    add     r1, r0
    fmov.s  @(r0,r5), fr1
    mov     r11, r0
    fmov.s  fr1, @r9
    dt      r0
    bf/s    .Lgv_gather
     add    #4, r9

    mul.l   r2, r6
    sts     macl, r1            ! n rows
    mov     r7, r9
    add     r1, r9              ! row n of B
    tst     r6, r6
    bf      1f
    bra     .Lgv_one
     nop
1:
    mov     r4, r10
    add     r1, r10             ! row n of A
    mov     r7, r5
    mov     r6, r3
.Lgv_dot_row:
    mov     r5, r0
    mov     r8, r1
    mov     r6, r11
    fldi0   fr1
.Lgv_dot:
    fmov.s  @r0+, fr0
    fmov.s  @r1+, fr2
    dt      r11
    bf/s    .Lgv_dot
     fmac   fr0, fr2, fr1
    fmov.s  fr1, @r10           ! A[n][i] = B row i . v
    add     #4, r10
    dt      r3
    bf/s    .Lgv_dot_row
     add    r2, r5

    mov     r6, r1
    shll2   r1
    mov     r7, r0
    add     r1, r0              ! B[0][n]
    mov     r9, r10
    mov     r6, r3
    fldi0   fr1
.Lgv_clear:
    fmov.s  fr1, @r0
    fmov.s  fr1, @r10
    add     #4, r10
    dt      r3
    bf/s    .Lgv_clear
     add    r2, r0
    fldi1   fr1
    fmov.s  fr1, @r10           ! B[n][n] = 1
    mov     r4, r10
    add     r1, r10             ! A[0][n]
    mov     r6, r3
    fldi0   fr7

.Lgv_i:
    fmov.s  @r8, fr3            ! v[i]
    fcmp/eq fr7, fr3
    bt/s    .Lgv_next
     fmov.s fr7, @r10           ! A[i][n] = 0
    fmov.s  @r4, fr0            ! diagonal
    fmov    fr3, fr8
    fabs    fr8
    fmov    fr0, fr1
    fabs    fr1
    fcmp/gt fr1, fr8
    bt      1f
    fmov    fr1, fr8
1:  fdiv    fr8, fr3            ! both scaled by the larger
    fdiv    fr8, fr0
    fmov.s  fr3, @r8
    fmov    fr3, fr9
    fmul    fr3, fr9
    fcmp/gt fr0, fr7
    bt/s    2f
     fmac   fr0, fr0, fr9
    fcmp/eq fr0, fr7
2:  bf/s    3f
     fsqrt  fr9
    fneg    fr9                 ! r takes the diagonal's sign
3:  fmov    fr9, fr4
    fadd    fr0, fr4            ! w = d + r
    fmov    fr9, fr1
    fmul    fr4, fr1
    fmov    fr3, fr5
    fdiv    fr1, fr5
    fmov    fr4, fr6
    fdiv    fr1, fr6
    fneg    fr5                 ! -v / (r w)
    fneg    fr6                 ! -w / (r w)

    mov     r7, r0
    mov     r9, r1
    mov     r6, r11
    add     #1, r11
.Lgv_b:
    fmov.s  @r0, fr0
    fmov    fr4, fr10
    fmul    fr0, fr10
    fmov.s  @r1, fr2
    fmov    fr2, fr0
    fmac    fr0, fr3, fr10      ! t
    fmov    fr10, fr0
    fmac    fr0, fr5, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  @r0, fr1
    fmac    fr0, fr6, fr1
    fmov.s  fr1, @r0
    dt      r11
    bf/s    .Lgv_b
     add    #4, r0

    mov     r8, r1
    add     #4, r1              ! v[i+1..n]
    mov     r4, r0
    add     r2, r0              ! A[i+1..n][i]
    mov     r3, r11
.Lgv_a:
    fmov.s  @r1, fr2
    fmov    fr2, fr1
    fmul    fr3, fr1
    fmov.s  @r0, fr10
    fmov    fr10, fr0
    fmac    fr0, fr4, fr1       ! u
    fmov    fr5, fr0
    fmac    fr0, fr1, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov    fr1, fr0
    fmac    fr0, fr6, fr10
    fmov.s  fr10, @r0
    dt      r11
    bf/s    .Lgv_a
     add    r2, r0

    fmul    fr9, fr8
    fneg    fr8
    fmov.s  fr8, @r4            ! diagonal = -(r * scale)
.Lgv_next:
    add     #4, r8
    add     r2, r10
    add     r2, r7
    add     r2, r4
    dt      r3
    bf/s    .Lgv_i
     add    #4, r4

.Lgv_last:                      ! r4 is A[n][n], r8 is &v[n]
    fmov.s  @r8, fr1
    fmov.s  fr1, @r4
    mov.w   .Lgv_frame, r0
    add     r0, r15
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
     mov.l  @r15+, r8

.Lgv_one:                       ! n == 0
    fldi1   fr1
    bra     .Lgv_last
     fmov.s fr1, @r9
.Lgv_tail_neg:                  ! n < 0: only the two diagonal writes, as the C
    mul.l   r2, r6
    mov     r6, r1
    shll2   r1
    sts     macl, r0
    add     r1, r0
    fldi1   fr1
    fmov.s  fr1, @(r0,r7)
    add     r0, r4
    bra     .Lgv_last
     add    r1, r8
.Lgv_frame:
    .word   404
.Lgv_row:
    .word   400
    .size _FUN_004c4f40, . - _FUN_004c4f40
#endif

#ifdef C2_ASM_ProcessTetrahedronPolyhedronCollisionShape
! tPhysicsError ProcessTetrahedronPolyhedronCollisionShape(poly, tPolyhedron_edge_indexes* pEdges)
! r8 poly (counts 0 4 8, points 12, edges 16, planes 20), r9 points,
! r10 pEdges, r11 planes, r12 loop counter, r13 current plane.
! fr1 = the plane at r4 . the point at r5 (without d); leaves fr2 = plane x
.macro TET_DOT
    mov     r4, r1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr1
    mov     r5, r2
    fmov.s  @r2+, fr0
    fmov.s  @r2+, fr3
    fmul    fr3, fr1
    fmac    fr0, fr2, fr1
    fmov.s  @r2, fr3
    fmov.s  @r1, fr0
    fmac    fr0, fr3, fr1
.endm
! BrVector3Normalise of the plane at r4, in place
.macro TET_NORMALISE
    mov     r4, r1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr3
    fmul    fr1, fr1
    fmov    fr2, fr0
    fmac    fr0, fr2, fr1
    fmov    fr3, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Ltet_tiny\@, r0
    fmov.s  @r0, fr4
    fcmp/gt fr4, fr1
    bf      1f
    fldi1   fr4
    fdiv    fr1, fr4
    fmul    fr4, fr2
    fmov.s  fr2, @r4
    mov     r4, r1
    add     #4, r1
    fmov.s  @r1, fr1
    fmul    fr4, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fmul    fr4, fr1
    bra     2f
    fmov.s  fr1, @r1
.align 2
Ltet_tiny\@: .long 0x34800000
1:  fldi1   fr1
    fmov.s  fr1, @r4
    mov     r4, r1
    add     #4, r1
    fldi0   fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
2:
.endm
! negate the plane at r4 when its value at the point r5 is below 1e-6
.macro TET_FACE_IN
    TET_DOT
    mov     r4, r1
    add     #12, r1
    fmov.s  @r1, fr3
    fadd    fr3, fr1
    mova    Ltet_micro\@, r0
    fmov.s  @r0, fr3
    fcmp/gt fr1, fr3
    bf      3f
    mov     r4, r1
    fneg    fr2
    fmov.s  fr2, @r1
    add     #4, r1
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
3:  bra     4f
    nop
.align 2
Ltet_micro\@: .long 0x358637bd
4:
.endm
! d of the plane at r4: -(n . the point at r5)
.macro TET_SET_D
    TET_DOT
    fneg    fr1
    mov     r4, r1
    add     #12, r1
    fmov.s  fr1, @r1
.endm

.text
.align 2
.globl _ProcessTetrahedronPolyhedronCollisionShape
.type _ProcessTetrahedronPolyhedronCollisionShape, @function
_ProcessTetrahedronPolyhedronCollisionShape:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    sts.l   pr, @-r15
    mov     r4, r8
    mov     r5, r10
    mov.l   @(12,r4), r9
    mov.l   @(20,r4), r11
    ! the first three points in a row that are not in a line
    mov     #0, r12
    mov     r9, r13
1:  mov     r13, r4
    mov     r13, r5
    add     #12, r5
    mov     r13, r6
    mov.l   Ltet_collinear, r1
    jsr     @r1
    add     #24, r6
    tst     r0, r0
    bt      3f
    mov.l   @r8, r1
    add     #1, r12
    add     #-3, r1
    cmp/eq  r12, r1
    bf/s    1b
    add     #12, r13
    bra     LtetReturn
    mov     #1, r0
.align 2
Ltet_collinear: .long _Collinear
3:  tst     r12, r12
    bt      5f
    ! move them to the front, one value at a time
    mov     r9, r2
    mov     #9, r3
4:  mov.l   @r13+, r1
    mov.l   r1, @r2
    dt      r3
    bf/s    4b
    add     #4, r2
5:  mov.l   @(16,r8), r1
    mov     #0, r0
    mov.b   r0, @r1
    mov     #1, r0
    mov.b   r0, @(1,r1)
    mov.b   r0, @(2,r1)
    mov     #2, r0
    mov.b   r0, @(3,r1)
    mov.b   r0, @(5,r1)
    mov     #0, r0
    mov.b   r0, @(4,r1)
    ! plane 0: (p1 - p0) x (p2 - p1)
    mov     r9, r2
    add     #12, r2
    fmov.s  @r2+, fr2
    fmov.s  @r2+, fr1
    fmov.s  @r2+, fr4
    fmov.s  @r2+, fr6
    fmov.s  @r2+, fr5
    fmov.s  @r2, fr0
    fsub    fr2, fr6
    fsub    fr1, fr5
    fsub    fr4, fr0
    mov     r9, r2
    fmov.s  @r2+, fr3
    fsub    fr3, fr2
    fmov.s  @r2+, fr3
    fsub    fr3, fr1
    fmov.s  @r2, fr3
    fsub    fr3, fr4
    mov     r11, r1
    fmov    fr5, fr3
    fmul    fr4, fr3
    fneg    fr3
    fmac    fr0, fr1, fr3
    fmul    fr6, fr1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov    fr0, fr3
    fmul    fr2, fr3
    fmov    fr6, fr0
    fneg    fr3
    fmac    fr0, fr4, fr3
    fmov    fr5, fr0
    fmov.s  fr3, @r1
    add     #4, r1
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r1
    mov     r11, r4
    TET_NORMALISE
    mov     r9, r5
    TET_SET_D
    mov     #0, r0
    mov.b   r0, @(4,r10)
    mov.b   r0, @(2,r10)
    mov.b   r0, @r10
    ! the first point off that plane becomes point 3
    mov     r9, r5
    mov     #0, r12
    mov.l   @r8, r3
    cmp/pl  r3
    bf      8f
    mov     r11, r1
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr7
    fmov.s  @r1, fr4
    mova    Ltet_micro0, r0
    fmov.s  @r0, fr3
6:  mov     r5, r2
    fmov.s  @r2+, fr0
    fmov.s  @r2+, fr1
    fmul    fr6, fr1
    fmac    fr0, fr5, fr1
    fmov.s  @r2, fr2
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fadd    fr4, fr1
    fabs    fr1
    fcmp/gt fr3, fr1
    bt      9f
    add     #1, r12
    cmp/eq  r12, r3
    bf/s    6b
    add     #12, r5
8:  cmp/eq  r12, r3
    bf      9f
    bra     LtetReturn
    mov     #7, r0
.align 2
Ltet_micro0: .long 0x358637bd
9:  mov     r9, r2
    add     #36, r2
    mov     r5, r1
    mov.l   @r1+, r0
    mov.l   r0, @r2
    mov.l   @r1+, r0
    mov.l   r0, @(4,r2)
    mov.l   @r1, r0
    mov.l   r0, @(8,r2)
    mov     r11, r4
    TET_FACE_IN
    ! the three sides, each through point 3
    mov     #0, r12
    mov     r11, r13
LtetSide:
    add     #16, r13
    mov.l   @(16,r8), r1
    mov     r12, r0
    add     #3, r0
    add     r0, r0
    add     r0, r1
    mov.b   r12, @r1
    mov     #3, r0
    mov.b   r0, @(1,r1)
    ! fr8 fr9 fr10 = p3 - pi, fr1 fr7 fr2 = pj - pi, j = (i + 1) % 3
    mov     r12, r2
    shll2   r2
    mov     r2, r3
    add     r2, r2
    add     r3, r2
    add     r9, r2
    fmov.s  @r2+, fr7
    fmov.s  @r2+, fr2
    fmov.s  @r2, fr6
    mov     r9, r1
    add     #36, r1
    fmov.s  @r1+, fr8
    fmov.s  @r1+, fr9
    fmov.s  @r1, fr10
    fsub    fr7, fr8
    fsub    fr6, fr10
    fsub    fr2, fr9
    mov     r12, r0
    cmp/eq  #2, r0
    mov     r9, r1
    bt      1f
    mov     r2, r1
    add     #4, r1
1:  fmov.s  @r1+, fr1
    fsub    fr7, fr1
    fmov.s  @r1+, fr7
    fsub    fr2, fr7
    fmov.s  @r1, fr2
    fsub    fr6, fr2
    mov     r13, r1
    fmov    fr10, fr6
    fmul    fr7, fr6
    fneg    fr6
    fmov    fr9, fr0
    fmac    fr0, fr2, fr6
    fmul    fr8, fr2
    fmov.s  fr6, @r1
    add     #4, r1
    fmov    fr10, fr0
    fneg    fr2
    fmac    fr0, fr1, fr2
    fmul    fr9, fr1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov    fr8, fr0
    fneg    fr1
    fmac    fr0, fr7, fr1
    fmov.s  fr1, @r1
    mov     r13, r4
    TET_NORMALISE
    mov     r9, r5
    add     #36, r5
    TET_SET_D
    ! pEdges[i].index2 = i + 1; [3 + i] = { i + 1, 1 + (i + 2) % 3 }
    mov     r12, r1
    add     r1, r1
    add     r10, r1
    mov     r12, r0
    add     #1, r0
    mov.b   r0, @(1,r1)
    mov.b   r0, @(6,r1)
    mov     r12, r0
    tst     r0, r0
    bf      4f
    mov     #3, r0
4:  mov.b   r0, @(7,r1)
    add     #1, r12
    mov     r12, r0
    cmp/eq  #3, r0
    bt      5f
    bra     LtetSide
    nop
    ! each side must face the point of the base it does not touch
5:  mov     #0, r12
    mov     r11, r13
LtetCheck:
    add     #16, r13
    ! point (i + 2) % 3
    mov     r12, r0
    tst     r0, r0
    mov     r9, r5
    bf      1f
    bra     2f
    add     #24, r5
1:  cmp/eq  #2, r0
    bf      2f
    add     #12, r5
2:  mov     r13, r4
    TET_FACE_IN
    add     #1, r12
    mov     r12, r0
    cmp/eq  #3, r0
    bt      3f
    bra     LtetCheck
    nop
3:  mov     #4, r1
    mov.l   r1, @r8
    mov.l   r1, @(8,r8)
    mov     #6, r1
    mov.l   r1, @(4,r8)
    mov     #0, r0
LtetReturn:
    lds.l   @r15+, pr
    mov.l   @r15+, r13
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
.size _ProcessTetrahedronPolyhedronCollisionShape, . - _ProcessTetrahedronPolyhedronCollisionShape
#endif

#ifdef C2_ASM_FUN_004bc190
! void FUN_004bc190(int* list, float* vectors, int count, int unused)
! r8 list, r9 outer index, r10 &list[i], r11 i, r12 outer object, r13 &vectors[i],
! r14 object of list[i], fr12 fr13 fr14 unit direction z x y.
! Frame: 0 count, 4 vectors, 8 &vectors[outer], 12 turned direction, 24 direction,
! 36 axis, 48 matrix.
.text
.align 2
.globl _FUN_004bc190
.type _FUN_004bc190, @function
_FUN_004bc190:
    cmp/pl  r6
    bt      1f
    rts
    nop
1:  mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    sts.l   pr, @-r15
    add     #-96, r15
    mov     r4, r8
    mov.l   r6, @r15
    mov.l   r5, @(4,r15)
    mov     #0, r9
LbcOuter:
    mov     r9, r0
    shll2   r0
    mov.l   @(r0,r8), r1
    mov.l   @(4,r1), r12
    mov.w   Lbc_active, r0
    mov.l   @(r0,r12), r1
    tst     r1, r1
    bf      1f
    bra     LbcOuterNext
    nop
1:  mov.l   @r15, r1
    cmp/gt  r9, r1
    bt      2f
    bra     LbcOuterNext
    nop
2:  mov     r9, r0
    shll2   r0
    mov.l   @(4,r15), r13
    add     r0, r13
    mov.l   r13, @(8,r15)
    mov     r8, r10
    add     r0, r10
    mov     r9, r11
LbcInner:
    mov.l   @r10, r1
    mov.l   @(4,r1), r14
    mov.l   @(8,r1), r1
    cmp/eq  r12, r1
    bt      1f
    bra     LbcAdvance
    nop
    ! turning slower than the limit?
1:  mov.w   Lbc_second, r1
    add     r12, r1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr0
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov    fr2, fr0
    fmac    fr0, fr2, fr1
    mov     r12, r1
    add     #116, r1
    fmov.s  @r1+, fr3
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr0
    fmul    fr2, fr2
    fmac    fr0, fr0, fr2
    fmov    fr3, fr0
    fmac    fr0, fr3, fr2
    fcmp/gt fr1, fr2
    bt      2f
    bra     LbcAdvance
    nop
2:  fmov    fr2, fr11
    ! unit vector from the other hinge point to ours
    mov.w   Lbc_hinge, r0
    mov.l   @(r0,r12), r1
    mov.l   @(r0,r14), r2
    add     #8, r1
    add     #20, r2
    fmov.s  @r1+, fr13
    fmov.s  @r2+, fr1
    fsub    fr1, fr13
    fmov.s  @r1+, fr14
    fmov.s  @r2+, fr1
    fsub    fr1, fr14
    fmov.s  @r1, fr12
    fmov.s  @r2, fr1
    fsub    fr1, fr12
    fmov    fr14, fr1
    fmul    fr14, fr1
    fmov    fr12, fr0
    fmac    fr0, fr12, fr1
    fmov    fr13, fr0
    fmac    fr0, fr13, fr1
    fsqrt   fr1
    fdiv    fr1, fr13
    fdiv    fr1, fr12
    fdiv    fr1, fr14
    mov     r12, r1
    add     #4, r1
    fmov.s  @r1, fr4
    mova    Lbc_half, r0
    fmov.s  @r0, fr0
    fmul    fr0, fr4
    mov.l   @(8,r15), r1
    fmov.s  @r1+, fr1
    fmul    fr13, fr1
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    fmov    fr12, fr0
    fmac    fr0, fr6, fr1
    fmov    fr14, fr0
    fmac    fr0, fr5, fr1
    fcmp/gt fr4, fr1
    bt      3f
    fcmp/eq fr4, fr1
    bt      3f
    bra     LbcAdvance
    nop
.align 2
Lbc_half:   .long 0x3f000000
Lbc_active: .word 0x224
Lbc_second: .word 0x1c0
Lbc_hinge:  .word 0x188
.align 2
    ! and the three bodies of the chain along it
3:  mov.l   @(8,r10), r1
    add     #56, r1
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr1
    fmul    fr13, fr5
    fmov    fr12, fr0
    fmac    fr0, fr1, fr5
    fmov    fr14, fr0
    fmac    fr0, fr2, fr5
    mov.l   @(4,r10), r1
    add     #56, r1
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr1
    fmul    fr13, fr6
    fmov    fr12, fr0
    fmac    fr0, fr1, fr6
    fmov    fr14, fr0
    fmac    fr0, fr2, fr6
    mov     r13, r1
    add     #4, r1
    fmov.s  @r1+, fr1
    fmul    fr6, fr1
    fmov.s  @r1, fr7
    fmov    fr5, fr0
    fmac    fr0, fr7, fr1
    mov.l   @r10, r1
    add     #56, r1
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmul    fr13, fr5
    fmov    fr14, fr0
    fmac    fr0, fr6, fr5
    fmov.s  @r1, fr6
    fmov    fr12, fr0
    fmac    fr0, fr6, fr5
    fmov.s  @r13, fr0
    fmac    fr0, fr5, fr1
    fcmp/gt fr4, fr1
    bt      4f
    fcmp/eq fr4, fr1
    bt      4f
    bra     LbcAdvance
    nop
    ! our spin turned into a rotation of the direction
4:  fsqrt   fr11
    mov     r12, r1
    add     #116, r1
    fmov.s  @r1+, fr1
    mov     r15, r6
    add     #36, r6
    fdiv    fr11, fr1
    fmov.s  fr1, @r6
    fmov.s  @r1+, fr1
    fdiv    fr11, fr1
    mov     r6, r2
    add     #4, r2
    fmov.s  fr1, @r2
    fmov.s  @r1, fr1
    fdiv    fr11, fr1
    add     #4, r2
    fmov.s  fr1, @r2
    mova    Lbc_turn, r0
    fmov.s  @r0+, fr0
    fmul    fr0, fr11
    fmov.s  @r0, fr0
    fmul    fr0, fr11
    ftrc    fr11, fpul
    sts     fpul, r5
    extu.w  r5, r5
    mov     r15, r4
    mov.l   Lbc_rotate, r1
    jsr     @r1
    add     #48, r4
    mov     r15, r5
    add     #24, r5
    mov     r5, r1
    fmov.s  fr13, @r1
    add     #4, r1
    fmov.s  fr14, @r1
    add     #4, r1
    fmov.s  fr12, @r1
    mov     r15, r6
    add     #48, r6
    mov     r15, r4
    mov.l   Lbc_apply, r1
    jsr     @r1
    add     #12, r4
    ! our own vectors, as a unit one
    mov.l   @(8,r15), r1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr6
    fmov.s  @r1, fr3
    fmov    fr6, fr1
    fmul    fr6, fr1
    fmov    fr3, fr0
    fmac    fr0, fr3, fr1
    fmov    fr2, fr0
    fmac    fr0, fr2, fr1
    fsqrt   fr1
    mov.l   Lbc_epsilon, r1
    fmov.s  @r1, fr4
    fcmp/gt fr1, fr4
    bt      5f
    fcmp/eq fr1, fr4
    bt      5f
    fldi1   fr4
    fdiv    fr1, fr4
    fmov    fr2, fr10
    fmul    fr4, fr10
    fmul    fr4, fr3
    bra     6f
    fmul    fr4, fr6
5:  mov.l   Lbc_zero, r1
    fmov.s  @r1, fr6
    fldi0   fr3
    fldi1   fr10
6:  fmov    fr14, fr9
    fmul    fr10, fr9
    fmov    fr12, fr1
    fmul    fr10, fr1
    mov.l   Lbc_zero, r1
    fmov.s  @r1, fr4
    mov     r15, r1
    add     #12, r1
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr2
    fmov    fr10, fr8
    fmul    fr5, fr8
    fmov    fr13, fr0
    fneg    fr9
    fmac    fr0, fr6, fr9
    fneg    fr8
    fmul    fr6, fr12
    fmov    fr6, fr0
    fmac    fr0, fr7, fr8
    fmul    fr3, fr7
    fmov    fr13, fr0
    fneg    fr0
    fmac    fr0, fr3, fr1
    fneg    fr7
    fmov    fr10, fr0
    fmac    fr0, fr2, fr7
    fmul    fr6, fr2
    fmov    fr9, fr0
    fneg    fr12
    fmul    fr7, fr1
    fneg    fr2
    fmac    fr0, fr8, fr1
    fmov    fr14, fr0
    fmac    fr0, fr3, fr12
    fmov    fr5, fr0
    fmac    fr0, fr3, fr2
    fmov    fr12, fr0
    fmac    fr0, fr2, fr1
    fcmp/gt fr1, fr4
    bf      LbcReload
    ! turning away: damp the spin and shake the joint
    mov     r12, r1
    add     #116, r1
    mova    Lbc_damp, r0
    fmov.s  @r0, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    fmul    fr0, fr2
    fmul    fr0, fr3
    fmul    fr0, fr1
    fmov.s  fr3, @r1
    add     #-4, r1
    fmov.s  fr2, @r1
    add     #-4, r1
    fmov.s  fr1, @r1
    mova    Lbc_shake, r0
    fmov.s  @r0, fr4
    mov.l   Lbc_joint, r1
    jsr     @r1
    mov     r12, r4
LbcReload:
    mov.l   @r10, r1
    mov.l   @(4,r1), r14
LbcAdvance:
    bsr     LbcRows
    mov     r14, r4
    add     r0, r11
    shll2   r0
    add     r0, r10
    add     r0, r13
    mov.l   @r15, r1
    cmp/gt  r11, r1
    bf      LbcDone
    bra     LbcInner
    nop
LbcDone:
    mov     r9, r0
    shll2   r0
    mov.l   @(r0,r8), r1
    mov.l   @(4,r1), r12
LbcOuterNext:
    bsr     LbcRows
    mov     r12, r4
    add     r0, r9
    mov.l   @r15, r1
    cmp/gt  r9, r1
    bf      1f
    bra     LbcOuter
    nop
1:  add     #96, r15
    lds.l   @r15+, pr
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
Lbc_turn:    .long 0x3d23d70a, 0x4622f983
Lbc_damp:    .long 0x3dcccccd
Lbc_shake:   .long 0x41c80000
Lbc_rotate:  .long _BrMatrix34Rotate
Lbc_apply:   .long _BrMatrix34ApplyV
Lbc_epsilon: .long _gFLOAT_0058a7fc
Lbc_zero:    .long _gFLOAT_0058a768
Lbc_joint:   .long _FUN_004bc8e0
! r0 = the rows the hinges of the body at r4 take in the list
LbcRows:
    sts.l   pr, @-r15
    mov.l   r4, @-r15
    mov     #0, r0
    mov.l   r0, @-r15
    mov.w   Lbc_hinge2, r0
    mov.l   @(r0,r4), r1
    tst     r1, r1
    bt      3f
    mov.l   @r1, r1
    mov     r1, r2
    add     #-1, r2
    mov     #3, r3
    cmp/hi  r3, r2
    bt      2f
    ! types 1 to 4 take 5 to 2 rows
    mov     #6, r2
    sub     r1, r2
    bra     3f
    mov.l   r2, @r15
2:  mov.l   Lbc_error, r1
    mov.l   Lbc_message, r5
    jsr     @r1
    mov     #5, r4
3:  mov.l   @(4,r15), r4
    mov.w   Lbc_hinge3, r0
    mov.l   @(r0,r4), r1
    tst     r1, r1
    bt      6f
    mov.l   @r1, r0
    cmp/eq  #5, r0
    bf      4f
    bra     5f
    mov     #2, r2
4:  mov     r0, r1
    add     #-1, r1
    mov     #2, r3
    cmp/hi  r3, r1
    bt      7f
    mov     #6, r2
    sub     r0, r2
5:  mov.l   @r15, r1
    add     r2, r1
    bra     6f
    mov.l   r1, @r15
7:  mov.l   Lbc_error, r1
    mov.l   Lbc_message, r5
    jsr     @r1
    mov     #5, r4
6:  mov.l   @r15+, r0
    add     #4, r15
    lds.l   @r15+, pr
    rts
    nop
.align 2
Lbc_error:   .long _PhysicsError
Lbc_message: .long Lbc_empty
Lbc_hinge2:  .word 0x188
Lbc_hinge3:  .word 0x18c
Lbc_empty:   .byte 0
.align 2
.size _FUN_004bc190, . - _FUN_004bc190
#endif

#ifdef C2_ASM_FUN_004c0430
! int FUN_004c0430(float* factors, tCollision_contact** contacts, int capacity,
!                  int count)
! r11 factors, r12 contacts, r13 count; r8 contact, r9 and r10 its bodies,
! r14 has_bad.  Contact: impulse 0, bodies 4 8, depth 16, r1 20, r2 32,
! normal 44, normal for body 2 56, type 92.
! Frame: 0 point, 12 world, 24 and 36 in body space, 48 difference,
! 60 and 72 normal there, 84 separation, 96 has_other, 100 count, 104 factors,
! 108 contacts
.macro FAC_F base, offset, freg
    mov     \base, r1
    add     #\offset, r1
    fmov.s  @r1, \freg
.endm
.macro FAC_CONST label, freg
    mova    \label, r0
    fmov.s  @r0, \freg
.endm
! body matrix (+0x8c) of base into reg
.macro FAC_MATRIX base, reg
    mov     \base, \reg
    add     #70, \reg
    add     #70, \reg
.endm
.macro FAC_FRAME offset, reg
    mov     r15, \reg
    add     #\offset, \reg
.endm
! frame 48 = world (frame 12) - the vector at r2
.macro FAC_DIFF
    FAC_FRAME 12, r3
    FAC_FRAME 48, r1
    fmov.s  @r3+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r3+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r3, fr1
    fmov.s  @r2, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r1
.endm
! scale the excess over a tenth: f in fr0, a tenth in fr13; result in fr0
.macro FAC_SOFTEN
    fmov.s  @r8, fr2
    fldi1   fr1
    fsub    fr1, fr2
    fmov    fr13, fr1
    fsub    fr2, fr1
    fldi1   fr2
    fcmp/gt fr2, fr1
    bf      91f
    bra     93f
    fldi1   fr1
91: fcmp/gt fr1, fr13
    bf      93f
    fmov    fr13, fr1
93: fsub    fr13, fr0
    fmov    fr13, fr2
    fmac    fr0, fr1, fr2
    fmov    fr2, fr0
.endm

.text
.align 2
.globl _FUN_004c0430
.type _FUN_004c0430, @function
_FUN_004c0430:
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
    add     #-112, r15
    mov     r4, r11
    mov     r5, r12
    cmp/ge  r6, r7
    bt/s    1f
    mov     r7, r13
    sub     r7, r6
    shll2   r6
    mov     r7, r4
    shll2   r4
    add     r11, r4
    mov.l   Lfac_memset, r0
    jsr     @r0
    mov     #0, r5
1:  cmp/pl  r13
    bt      2f
    bra     LfacReturn
    mov     #1, r0
2:  FAC_CONST Lfac_one_percent, fr11
    FAC_CONST Lfac_tenth, fr12
    FAC_CONST Lfac_thousandth, fr13
    FAC_CONST Lfac_over_one, fr14
    fldi1   fr15
    mov     r12, r4
    mov     r11, r5
    mov     r13, r6
    mov     #0, r14
    bra     LfacFirst
    nop
.align 2
Lfac_memset:      .long _memset
Lfac_one_percent: .long 0x3c23d70a
Lfac_tenth:       .long 0x3dcccccd
Lfac_thousandth:  .long 0x3a83126f
Lfac_over_one:    .long 0x3f8020c5

    ! first pass: closing speed of every contact
LfacFirst:
    mov.l   @r4+, r8
    mov.l   @(4,r8), r9
    mov     r9, r1
    add     #116, r1
    fmov.s  @r1+, fr3
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr7
    FAC_F   r8, 52, fr6
    FAC_F   r8, 48, fr8
    FAC_F   r8, 44, fr5
    mov     r8, r1
    add     #92, r1
    mov.l   @r1, r0
    cmp/eq  #11, r0
    bf/s    LfacMoving
    mov.l   @(8,r8), r10
    ! a spinning contact
    fmul    fr8, fr1
    fmov    fr7, fr0
    fmac    fr0, fr6, fr1
    fmov    fr3, fr0
    tst     r10, r10
    bt/s    1f
    fmac    fr0, fr5, fr1
    mov     r10, r2
    add     #116, r2
    FAC_F   r8, 56, fr2
    fmov.s  @r2+, fr3
    fmul    fr3, fr2
    fmov.s  @r2+, fr0
    FAC_F   r8, 60, fr3
    fmac    fr0, fr3, fr2
    FAC_F   r8, 64, fr0
    fmov.s  @r2, fr3
    fmac    fr0, fr3, fr2
    bra     2f
    fsub    fr1, fr2
1:  fmov    fr1, fr2
    fneg    fr2
2:  fcmp/gt fr13, fr2
    bt      3f
    fcmp/eq fr13, fr2
    bf      4f
3:  fmov.s  fr2, @r5
    bra     LfacFirstNext
    mov     #1, r14
4:  bra     LfacFirstNext
    fmov.s  fr13, @r5

LfacMoving:
    mov.w   Lfac_vcs, r2
    add     r9, r2
    FAC_F   r8, 24, fr9
    mov     r2, r1
    add     #8, r1
    fmov.s  @r1, fr4
    fmov    fr9, fr0
    fmac    fr0, fr3, fr4
    FAC_F   r8, 20, fr10
    fmov    fr10, fr0
    fneg    fr0
    mov     r2, r1
    add     #4, r1
    fmov.s  @r1, fr2
    fmac    fr0, fr1, fr4
    fmov    fr10, fr0
    fmac    fr0, fr7, fr2
    FAC_F   r8, 28, fr10
    fmov    fr10, fr0
    fneg    fr0
    fmac    fr0, fr3, fr2
    fmov.s  @r2, fr3
    fmov    fr10, fr0
    fmac    fr0, fr1, fr3
    fmov    fr9, fr0
    fmul    fr8, fr2
    fneg    fr0
    fmac    fr0, fr7, fr3
    fmov    fr4, fr0
    fmac    fr0, fr6, fr2
    fmov    fr3, fr0
    tst     r10, r10
    bf/s    1f
    fmac    fr0, fr5, fr2
    fmov    fr2, fr1
    bra     LfacSpeed
    fneg    fr1
1:  mov     r10, r1
    add     #116, r1
    fmov.s  @r1+, fr8       ! omega x, y, z of body 2
    fmov.s  @r1+, fr6
    fmov.s  @r1, fr3
    FAC_F   r8, 32, fr5
    mov.w   Lfac_vcs, r2
    add     r10, r2
    fmov    fr3, fr0
    fneg    fr3
    mov     r2, r1
    add     #4, r1
    fmov.s  @r1, fr4
    FAC_F   r8, 40, fr7
    fmac    fr0, fr5, fr4
    fmov    fr7, fr1
    fneg    fr1
    fmov    fr8, fr0
    fmac    fr0, fr1, fr4
    fmov.s  @r2, fr1
    fmov    fr7, fr0
    FAC_F   r8, 36, fr7
    fmac    fr0, fr6, fr1
    fmov    fr7, fr0
    fmac    fr0, fr3, fr1
    add     #8, r2
    fmov.s  @r2, fr3
    fmov    fr8, fr0
    fmac    fr0, fr7, fr3
    fneg    fr5
    fmov    fr6, fr0
    fmac    fr0, fr5, fr3
    FAC_F   r8, 56, fr5
    fmov    fr4, fr0
    fmul    fr5, fr1
    FAC_F   r8, 60, fr5
    FAC_F   r8, 64, fr4
    fmac    fr0, fr5, fr1
    fmov    fr3, fr0
    fmac    fr0, fr4, fr1
    fsub    fr2, fr1
LfacSpeed:
    ! fr1 the closing speed
    fcmp/gt fr11, fr1
    bf      3f
    mov     #1, r14
    fcmp/gt fr12, fr1
    bf      3f
    fmov.s  @r8, fr3
    fmov    fr12, fr2
    fsub    fr15, fr3
    fsub    fr3, fr2
    fcmp/gt fr15, fr2
    bf      1f
    bra     2f
    fldi1   fr2
1:  fcmp/gt fr2, fr12
    bf      2f
    fmov    fr12, fr2
2:  fmov    fr1, fr0
    fsub    fr12, fr0
    fmov    fr12, fr1
    fmac    fr0, fr2, fr1
3:  mov.l   Lfac_floor, r1
    fmov.s  @r1, fr0
    fcmp/gt fr1, fr0
    bt      4f
    fmov    fr1, fr0
4:  fmov    fr11, fr1
    tst     r10, r10
    bt/s    5f
    fmac    fr0, fr14, fr1
    mov.w   Lfac_resting, r0
    mov.b   @(r0,r10), r0
    tst     r0, r0
    bt      6f
5:  mov.w   Lfac_resting, r0
    mov.b   @(r0,r9), r0
    tst     r0, r0
    bt      6f
    FAC_CONST Lfac_less, fr0
    fsub    fr0, fr1
6:  fmov.s  fr1, @r5
LfacFirstNext:
    dt      r6
    bt/s    1f
    add     #4, r5
    bra     LfacFirst
    nop
1:  tst     r14, r14
    bt      LfacSecondStart
    bra     LfacReturn
    mov     #0, r0
.align 2
Lfac_floor:   .long _gFLOAT_0058a768
Lfac_less:    .long 0x3c22339c
Lfac_vcs:     .word 0x1a8
Lfac_resting: .word 0x1df
.align 2

    ! second pass: penetration instead of speed
LfacSecondStart:
    mov     #96, r0
    mov     #0, r1
    mov.l   r1, @(r0,r15)
    add     #4, r0
    mov.l   r13, @(r0,r15)
    add     #4, r0
    mov.l   r11, @(r0,r15)
    add     #4, r0
    mov.l   r12, @(r0,r15)
    FAC_CONST Lfac_tenth2, fr13
    FAC_CONST Lfac_thousandth2, fr14
    FAC_CONST Lfac_25, fr15
LfacSecond:
    mov.l   @r12+, r8
    mov     r8, r1
    add     #92, r1
    mov.l   @r1, r0
    mov.l   @(4,r8), r9
    cmp/eq  #11, r0
    bf/s    LfacBody
    mov.l   @(8,r8), r10
    fmov.s  @r8, fr2
    fmov    fr14, fr1
    fsub    fr2, fr1
    fmul    fr15, fr1
    fcmp/gt fr14, fr1
    bt      1f
    fcmp/eq fr14, fr1
    bt      1f
    bra     LfacSecondNext
    fmov.s  fr14, @r11
1:  fmov.s  fr1, @r11
    bra     LfacSecondNext
    mov     #1, r14
LfacBody:
    ! the contact point in body 1
    mov     r8, r2
    add     #20, r2
    mov     r9, r3
    add     #20, r3
    mov     r15, r1
    fmov.s  @r2+, fr3
    fmov.s  @r3+, fr1
    fadd    fr1, fr3
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  @r2+, fr2
    fmov.s  @r3+, fr1
    fadd    fr1, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  @r2, fr1
    fmov.s  @r3, fr4
    fadd    fr4, fr1
    fmov.s  fr1, @r1
    tst     r10, r10
    bf      1f
    bra     LfacOne
    nop
1:  ! where the same point is now and was before, in body 2
    FAC_FRAME 12, r4
    mov     r15, r5
    FAC_MATRIX r9, r6
    mov.l   Lfac_applyp, r1
    jsr     @r1
    nop
    FAC_MATRIX r10, r2
    add     #36, r2
    FAC_DIFF
    FAC_FRAME 24, r4
    FAC_FRAME 48, r5
    FAC_MATRIX r10, r6
    mov.l   Lfac_tapply, r1
    jsr     @r1
    nop
    FAC_FRAME 12, r4
    mov     r15, r5
    mov.l   @r9, r6
    add     #44, r6
    mov.l   Lfac_applyp, r1
    jsr     @r1
    nop
    mov.l   @r10, r2
    add     #80, r2
    FAC_DIFF
    FAC_FRAME 36, r4
    FAC_FRAME 48, r5
    mov.l   @r10, r6
    add     #44, r6
    mov.l   Lfac_tapply, r1
    jsr     @r1
    nop
    FAC_FRAME 36, r2
    FAC_FRAME 24, r3
    FAC_FRAME 84, r1
    fmov.s  @r2+, fr2
    fmov.s  @r3+, fr1
    fsub    fr1, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  @r2+, fr12
    fmov.s  @r3+, fr1
    fsub    fr1, fr12
    fmov.s  fr12, @r1
    add     #4, r1
    fmov.s  @r2, fr2
    fmov.s  @r3, fr1
    fsub    fr1, fr2
    fmov.s  fr2, @r1
    FAC_F   r8, 60, fr1
    fmul    fr12, fr1
    fmov    fr2, fr0
    FAC_F   r8, 64, fr2
    fmac    fr0, fr2, fr1
    FAC_F   r8, 56, fr2
    FAC_FRAME 84, r1
    fmov.s  @r1, fr0
    fmac    fr0, fr2, fr1
    fmov    fr1, fr0
    fneg    fr0
    fmul    fr15, fr0
    fmov.s  fr0, @r11
    mov     r8, r1
    add     #92, r1
    mov.l   @r1, r0
    cmp/eq  #5, r0
    bf      LfacDepth
    FAC_FRAME 60, r4
    mov     r8, r5
    add     #56, r5
    FAC_MATRIX r10, r6
    mov.l   Lfac_apply, r1
    jsr     @r1
    nop
    FAC_FRAME 72, r4
    FAC_FRAME 60, r5
    mov.l   @r10, r6
    add     #44, r6
    mov.l   Lfac_tapply, r1
    jsr     @r1
    nop
    FAC_FRAME 84, r2
    fmov.s  @r2, fr0
    FAC_FRAME 76, r1
    fmov.s  @r1, fr1
    fmul    fr1, fr12
    add     #-4, r1
    fmov.s  @r1, fr1
    add     #8, r1
    fmov.s  @r1, fr2
    fmac    fr0, fr1, fr12
    add     #8, r2
    fmov.s  @r2, fr0
    fmov    fr12, fr1
    fmac    fr0, fr2, fr1
    fmov.s  @r11, fr0
    fneg    fr1
    fmul    fr15, fr1
    fcmp/gt fr0, fr1
    bf      LfacDepth
    fmov.s  fr1, @r11
    fmov    fr1, fr0
LfacDepth:
    ! fr0 the factor so far
    FAC_F   r8, 16, fr1
    mov.l   Lfac_floor2, r1
    fmov.s  @r1, fr2
    fcmp/gt fr2, fr1
    bf      LfacLimit
    fmul    fr15, fr1
    fcmp/gt fr0, fr1
    bf      LfacLimit
    fmov.s  fr1, @r11
    bra     LfacLimit
    fmov    fr1, fr0
.align 2
Lfac_applyp:      .long _BrMatrix34ApplyP
Lfac_tapply:      .long _BrMatrix34TApplyV
Lfac_apply:       .long _BrMatrix34ApplyV
Lfac_floor2:      .long _gFLOAT_0058a768
Lfac_tenth2:      .long 0x3dcccccd
Lfac_thousandth2: .long 0x3a83126f
Lfac_25:          .long 0x41c80000
LfacOne:
    ! a single body: how far the point moved, along the normal
    FAC_FRAME 12, r4
    mov     r15, r5
    mov.l   @r9, r6
    add     #44, r6
    mov.l   Lfac_applyp2, r1
    jsr     @r1
    nop
    FAC_MATRIX r9, r2
    add     #36, r2
    FAC_DIFF
    FAC_FRAME 24, r4
    FAC_FRAME 48, r5
    FAC_MATRIX r9, r6
    mov.l   Lfac_tapply2, r1
    jsr     @r1
    nop
    FAC_FRAME 24, r3
    mov     r15, r2
    add     #4, r3
    add     #4, r2
    fmov.s  @r3, fr2        ! y
    fmov.s  @r2, fr1
    add     #-4, r3
    fmov.s  @r3, fr0        ! x
    fsub    fr1, fr2
    mov     r15, r1
    fmov.s  @r1, fr1
    add     #4, r2
    fmov.s  @r2, fr3
    fsub    fr1, fr0
    add     #8, r3
    fmov.s  @r3, fr1        ! z
    fsub    fr3, fr1
    FAC_F   r8, 52, fr3
    fmul    fr3, fr1
    FAC_F   r8, 44, fr3
    fmac    fr0, fr3, fr1
    FAC_F   r8, 48, fr3
    fmov    fr2, fr0
    FAC_CONST Lfac_one_percent2, fr2
    fmac    fr0, fr3, fr1
    fmov    fr1, fr0
    fmov    fr15, fr1
    fneg    fr0
    fmac    fr0, fr1, fr2
    fmov.s  fr2, @r11
    fmov    fr2, fr0
LfacLimit:
    fcmp/gt fr0, fr13
    bt      1f
    fcmp/eq fr0, fr13
    bt      1f
    FAC_SOFTEN
    bra     2f
    nop
1:  mov.l   Lfac_floor3, r1
    fmov.s  @r1, fr1
    fcmp/gt fr0, fr1
    bf      2f
    fmov    fr1, fr0
2:  fcmp/gt fr14, fr0
    bf      3f
    mov     #96, r0
    mov     #1, r1
    mov.l   r1, @(r0,r15)
3:  FAC_CONST Lfac_one_percent2, fr1
    FAC_CONST Lfac_over_one2, fr2
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r11
LfacSecondNext:
    ! r14 has_bad, still zero from the first pass until set here
    dt      r13
    bt/s    LfacDone
    add     #4, r11
    bra     LfacSecond
    nop
.align 2
Lfac_applyp2:      .long _BrMatrix34ApplyP
Lfac_tapply2:      .long _BrMatrix34TApplyV
Lfac_floor3:       .long _gFLOAT_0058a768
Lfac_one_percent2: .long 0x3c23d70a
Lfac_over_one2:    .long 0x3f8020c5
LfacDone:
    mov     #96, r0
    mov.l   @(r0,r15), r1
    tst     r1, r1
    bf      3f
    ! nothing moving: give every other contact the same small factor
    mov     #100, r0
    mov.l   @(r0,r15), r1
    add     #4, r0
    mov.l   @(r0,r15), r6
    add     #4, r0
    mov.l   @(r0,r15), r5
    mov.l   Lfac_small, r7
1:  mov.l   @r5+, r2
    add     #92, r2
    mov.l   @r2, r0
    cmp/eq  #11, r0
    bt      2f
    mov.l   r7, @r6
2:  dt      r1
    bf/s    1b
    add     #4, r6
3:  mov     #1, r0
    xor     r14, r0
LfacReturn:
    add     #112, r15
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
Lfac_small: .long 0x3d4ccccd
.size _FUN_004c0430, . - _FUN_004c0430
#endif

#ifdef C2_ASM_FUN_004becf0
! tPhysics_object* FUN_004becf0(br_vector3* ang, br_vector3* lin,
!     br_vector3* ang_other, br_vector3* lin_other, tPhysics_object* obj)
! r8..r11 the four deltas, r12 obj, r13 partner, r14 the joint in use.
! fr12..fr14 the arm y, z, x.  Frame: 0 matrix input, 12 matrix output,
! 24 and 36 vectors, 48 the impulse along the axis
! Joint: point 8, other point 20, axis2 32, axis3 44, axis 56, bone 68
.macro JI_F base, offset, freg
    mov     \base, r1
    add     #\offset, r1
    fmov.s  @r1, \freg
.endm
.macro JI_S freg, base, offset
    mov     \base, r1
    add     #\offset, r1
    fmov.s  \freg, @r1
.endm
.macro JI_FRAME offset, reg
    mov     r15, \reg
    add     #\offset, \reg
.endm
.macro JI_MATRIX body, reg
    mov     \body, \reg
    add     #70, \reg
    add     #70, \reg
.endm
! reg = body->field_0x1e4
.macro JI_LINK body, reg
    mov     \body, r1
    add     #121, r1
    add     #121, r1
    add     #121, r1
    add     #121, r1
    mov.l   @r1, \reg
.endm
! reg = body->physics_joint1 (0x188)
.macro JI_JOINT body, reg
    mov     \body, r1
    add     #98, r1
    add     #98, r1
    add     #98, r1
    add     #98, r1
    mov.l   @r1, \reg
.endm
! call(frame dest, frame or register source, matrix already in r6)
.macro JI_CALL label
    mov.l   \label, r1
    jsr     @r1
    nop
.endm
! ang[i] = ang[i] -/+ ... for one component: r2 vector, r3 divisor
.macro JI_DIVADD
    fmov.s  @r1+, fr1
    fmov.s  @r3+, fr3
    fdiv    fr3, fr1
    fmov.s  @r2, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r2
    add     #4, r2
.endm
.macro JI_DIVSUB
    fmov.s  @r1+, fr3
    fmov.s  @r3+, fr4
    fdiv    fr4, fr3
    fmov.s  @r2, fr2
    fsub    fr3, fr2
    fmov.s  fr2, @r2
    add     #4, r2
.endm

.text
.align 2
.globl _FUN_004becf0
.type _FUN_004becf0, @function
_FUN_004becf0:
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
    sts.l   pr, @-r15
    mov.l   @(44,r15), r12
    add     #-52, r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov     r7, r11
    JI_LINK r12, r2
    mov.l   @(4,r2), r13        ! the partner
    mov     r12, r1
    add     #112, r1
    add     #112, r1
    add     #112, r1
    add     #112, r1
    add     #112, r1
    mov.l   @r1, r1             ! obj->field_0x230
    cmp/eq  r13, r1
    bf      1f
    bra     LjiParent
    nop
    ! the partner's joint hangs from us
1:  JI_JOINT r13, r14
    mov     r8, r1
    fmov.s  @r1+, fr6           ! ang
    fmov.s  @r1+, fr3
    fmov.s  @r1, fr1
    mov     r9, r1
    fmov.s  @r1+, fr4           ! lin
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr7
    JI_F    r14, 24, fr12
    JI_F    r12, 24, fr0
    fsub    fr0, fr12
    JI_F    r14, 20, fr14
    JI_F    r12, 20, fr0
    fsub    fr0, fr14
    JI_F    r14, 28, fr13
    JI_F    r12, 28, fr0
    fsub    fr0, fr13
    fmov    fr14, fr2
    fmul    fr3, fr2
    fmov    fr13, fr5
    fmul    fr6, fr5
    fneg    fr2
    fneg    fr5
    fmov    fr14, fr0
    fmac    fr0, fr1, fr5
    fmov    fr12, fr0
    fmac    fr0, fr6, fr2
    fmul    fr12, fr1
    fadd    fr8, fr5            ! speed y
    fadd    fr7, fr2            ! speed z
    fneg    fr1
    fmov    fr13, fr0
    fmac    fr0, fr3, fr1
    fadd    fr4, fr1            ! speed x
    JI_F    r14, 76, fr3
    fmul    fr3, fr2
    JI_F    r14, 72, fr0
    fmac    fr0, fr5, fr2
    JI_F    r14, 68, fr0
    fmac    fr0, fr1, fr2
    fmov.s  fr2, @r15
    JI_FRAME 24, r4
    ! the arm x stays in fr14 across the calls
    mov     r8, r5
    JI_MATRIX r12, r6
    JI_CALL Lji_apply
    JI_FRAME 36, r4
    JI_FRAME 24, r5
    JI_MATRIX r13, r6
    JI_CALL Lji_tapply
    JI_FRAME 36, r2
    fmov.s  @r2+, fr4
    fmov.s  @r2+, fr1
    fmov.s  @r2, fr3
    JI_F    r14, 36, fr2
    fmul    fr1, fr2
    JI_F    r14, 32, fr0
    fmac    fr0, fr4, fr2
    JI_F    r14, 40, fr0
    fmac    fr0, fr3, fr2
    JI_F    r14, 48, fr5
    fmul    fr5, fr1
    JI_F    r14, 44, fr5
    fmov    fr4, fr0
    fmac    fr0, fr5, fr1
    JI_F    r14, 52, fr4
    fmov    fr3, fr0
    fmac    fr0, fr4, fr1
    JI_S    fr2, r15, 4
    JI_S    fr1, r15, 8
    JI_FRAME 12, r4
    mov     r15, r5
    JI_LINK r13, r6
    add     #8, r6
    JI_CALL Lji_apply
    JI_FRAME 12, r2
    fmov.s  @r2+, fr1           ! the impulse x, y, z
    fmov.s  @r2+, fr4
    fmov.s  @r2, fr5
    JI_S    fr1, r15, 48
    fmov    fr1, fr3
    JI_F    r13, 4, fr2
    fdiv    fr2, fr3
    JI_F    r14, 56, fr2
    fmul    fr3, fr2
    fmov.s  fr2, @r11
    JI_F    r14, 60, fr2
    fmul    fr3, fr2
    JI_S    fr2, r11, 4
    JI_F    r14, 64, fr2
    fmul    fr3, fr2
    JI_S    fr2, r11, 8
    JI_F    r14, 68, fr0
    JI_F    r12, 4, fr2
    fdiv    fr2, fr1
    fmov.s  @r9, fr2
    fneg    fr1
    fmac    fr0, fr1, fr2
    fmov.s  fr2, @r9
    JI_F    r14, 72, fr0
    JI_F    r9, 4, fr2
    fmac    fr0, fr1, fr2
    JI_S    fr2, r9, 4
    JI_F    r14, 76, fr0
    JI_F    r9, 8, fr2
    fmac    fr0, fr1, fr2
    JI_S    fr2, r9, 8
    JI_F    r14, 32, fr3
    fmul    fr4, fr3
    JI_F    r14, 36, fr2
    fmul    fr4, fr2
    JI_F    r14, 40, fr1
    fmul    fr4, fr1
    JI_F    r14, 44, fr0
    fmac    fr0, fr5, fr3
    JI_F    r14, 48, fr0
    fmac    fr0, fr5, fr2
    JI_F    r14, 52, fr0
    fmac    fr0, fr5, fr1
    fmov.s  fr3, @r10
    JI_S    fr2, r10, 4
    JI_S    fr1, r10, 8
    JI_FRAME 36, r4
    mov     r10, r5
    JI_MATRIX r13, r6
    JI_CALL Lji_apply
    JI_FRAME 24, r4
    JI_FRAME 36, r5
    JI_MATRIX r12, r6
    JI_CALL Lji_tapply
    JI_F    r15, 48, fr1        ! impulse x
    JI_F    r14, 72, fr4
    fmul    fr1, fr4
    JI_F    r15, 24, fr5
    JI_F    r14, 76, fr0
    fmul    fr1, fr0
    fmov    fr4, fr3
    fmul    fr13, fr3
    JI_F    r14, 68, fr2
    fmul    fr1, fr2
    fneg    fr3
    fmac    fr0, fr12, fr3
    fadd    fr5, fr3
    JI_F    r15, 28, fr5
    JI_S    fr3, r15, 24
    fmov    fr0, fr3
    fmul    fr14, fr3
    fmov    fr2, fr0
    fmul    fr12, fr2
    fneg    fr3
    fmac    fr0, fr13, fr3
    fneg    fr2
    fmov    fr4, fr0
    fmac    fr0, fr14, fr2
    fadd    fr5, fr3
    JI_S    fr3, r15, 28
    JI_F    r15, 32, fr3
    fadd    fr3, fr2
    JI_S    fr2, r15, 32
    JI_FRAME 24, r1
    mov     r8, r2
    mov     r12, r3
    add     #8, r3
    JI_DIVSUB
    JI_DIVSUB
    JI_DIVSUB
    ! now the partner's own joint, about its centre of mass
    JI_F    r15, 48, fr1
    JI_JOINT r13, r2
    JI_F    r2, 56, fr6
    JI_F    r2, 8, fr5
    JI_F    r13, 20, fr2
    fsub    fr2, fr5
    JI_F    r2, 12, fr2
    JI_F    r13, 24, fr3
    fmul    fr1, fr6
    fsub    fr3, fr2
    JI_F    r13, 28, fr3
    JI_F    r2, 16, fr7
    JI_F    r2, 60, fr4
    fsub    fr3, fr7
    JI_F    r2, 64, fr3
    fmul    fr1, fr4
    fmul    fr3, fr1
    fmov    fr7, fr3
    fmul    fr4, fr3
    fmov    fr1, fr0
    fmul    fr5, fr1
    fneg    fr3
    fmac    fr0, fr2, fr3
    fmov.s  @r10, fr0
    fmul    fr6, fr2
    fneg    fr1
    fadd    fr0, fr3
    fmov    fr6, fr0
    fmac    fr0, fr7, fr1
    fmov.s  fr3, @r10
    JI_F    r10, 4, fr7
    fmov    fr5, fr0
    fadd    fr7, fr1
    fneg    fr2
    fmac    fr0, fr4, fr2
    JI_S    fr1, r10, 4
    JI_F    r10, 8, fr4
    fadd    fr4, fr2
    JI_S    fr2, r10, 8
    mov     r13, r1
    add     #8, r1
    fmov.s  @r1+, fr4
    fdiv    fr4, fr3
    fmov.s  fr3, @r10
    fmov.s  @r1+, fr3
    fdiv    fr3, fr1
    JI_S    fr1, r10, 4
    mov     r13, r1
    add     #16, r1
    fmov.s  @r1, fr1
    fdiv    fr1, fr2
    JI_S    fr2, r10, 8
    bra     LjiReturn
    nop
.align 2
Lji_apply:  .long _BrMatrix34ApplyV
Lji_tapply: .long _BrMatrix34TApplyV

    ! our joint hangs from the partner
LjiParent:
    JI_JOINT r12, r14
    mov     r9, r1
    fmov.s  @r1+, fr4           ! lin
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr7
    mov     r8, r1
    fmov.s  @r1+, fr6           ! ang
    fmov.s  @r1+, fr3
    fmov.s  @r1, fr1
    JI_F    r14, 12, fr12
    JI_F    r12, 24, fr0
    fsub    fr0, fr12
    JI_F    r14, 16, fr13
    JI_F    r12, 28, fr0
    fsub    fr0, fr13
    JI_F    r14, 8, fr14
    JI_F    r12, 20, fr0
    fsub    fr0, fr14
    fmov    fr12, fr2
    fmul    fr1, fr2
    fmov    fr13, fr0
    fmov    fr14, fr5
    fmul    fr3, fr5
    fneg    fr2
    fmac    fr0, fr3, fr2
    fmov    fr14, fr0
    fneg    fr5
    fadd    fr2, fr4            ! speed x
    fmov    fr13, fr2
    fmul    fr6, fr2
    fneg    fr2
    fmac    fr0, fr1, fr2
    fmov    fr12, fr0
    fmac    fr0, fr6, fr5
    fadd    fr8, fr2            ! speed y
    fadd    fr7, fr5            ! speed z
    JI_F    r14, 60, fr7
    fmul    fr7, fr2
    fmov    fr4, fr0
    JI_F    r14, 56, fr7
    fmac    fr0, fr7, fr2
    JI_F    r14, 64, fr0
    fmac    fr0, fr5, fr2
    JI_F    r14, 36, fr5
    fmul    fr3, fr5
    JI_F    r14, 32, fr0
    fmac    fr0, fr6, fr5
    JI_F    r14, 40, fr0
    fmac    fr0, fr1, fr5
    JI_F    r14, 48, fr4
    fmul    fr4, fr3
    JI_F    r14, 44, fr0
    fmac    fr0, fr6, fr3
    JI_F    r14, 52, fr0
    fmac    fr0, fr1, fr3
    fneg    fr2
    fneg    fr5
    fneg    fr3
    fmov.s  fr2, @r15
    JI_S    fr5, r15, 4
    JI_S    fr3, r15, 8
    JI_FRAME 12, r4
    mov     r15, r5
    JI_LINK r12, r6
    add     #8, r6
    JI_CALL Lji_apply2
    JI_FRAME 12, r2
    fmov.s  @r2+, fr2           ! the impulse x, y, z
    fmov.s  @r2+, fr4
    fmov.s  @r2, fr1
    JI_F    r12, 4, fr3
    fmov    fr2, fr5
    fdiv    fr3, fr5
    JI_S    fr2, r15, 48
    JI_F    r14, 56, fr0
    fmov.s  @r9, fr3
    fmac    fr0, fr5, fr3
    fmov.s  fr3, @r9
    JI_F    r14, 60, fr0
    JI_F    r9, 4, fr3
    fmac    fr0, fr5, fr3
    JI_S    fr3, r9, 4
    JI_F    r14, 64, fr0
    JI_F    r9, 8, fr3
    fmac    fr0, fr5, fr3
    JI_S    fr3, r9, 8
    JI_F    r13, 4, fr5
    fmov    fr2, fr3
    fdiv    fr5, fr3
    fneg    fr3
    JI_F    r14, 68, fr5
    fmul    fr3, fr5
    fmov.s  fr5, @r11
    JI_F    r14, 72, fr5
    fmul    fr3, fr5
    JI_S    fr5, r11, 4
    JI_F    r14, 76, fr5
    fmul    fr5, fr3
    JI_S    fr3, r11, 8
    JI_F    r14, 44, fr5
    JI_F    r14, 32, fr0
    fmul    fr1, fr5
    fmac    fr0, fr4, fr5
    JI_F    r14, 48, fr7
    JI_F    r14, 36, fr0
    fmul    fr1, fr7
    fmac    fr0, fr4, fr7
    JI_F    r14, 52, fr3
    JI_F    r14, 40, fr0
    fmul    fr3, fr1
    fmov    fr1, fr6
    fmac    fr0, fr4, fr6
    JI_S    fr5, r15, 24
    JI_S    fr7, r15, 28
    JI_S    fr6, r15, 32
    JI_F    r14, 56, fr8
    fmul    fr2, fr8
    fmov    fr14, fr0
    JI_F    r14, 60, fr1
    fmov    fr0, fr4
    fmul    fr2, fr1
    JI_F    r14, 64, fr3
    fmul    fr3, fr2
    fmov    fr12, fr3
    fmul    fr8, fr3
    fmul    fr2, fr4
    fneg    fr3
    fmac    fr0, fr1, fr3
    fmov    fr13, fr0
    fmul    fr13, fr1
    fneg    fr4
    fmac    fr0, fr8, fr4
    fmov    fr12, fr0
    fadd    fr3, fr6
    fneg    fr1
    fmac    fr0, fr2, fr1
    fadd    fr4, fr7
    fadd    fr1, fr5
    JI_S    fr5, r15, 36
    JI_S    fr7, r15, 40
    JI_S    fr6, r15, 44
    JI_FRAME 36, r1
    mov     r8, r2
    mov     r12, r3
    add     #8, r3
    JI_DIVADD
    JI_DIVADD
    JI_DIVADD
    JI_FRAME 36, r4
    JI_FRAME 24, r5
    JI_MATRIX r12, r6
    JI_CALL Lji_apply2
    mov     r10, r4
    JI_FRAME 36, r5
    JI_MATRIX r13, r6
    JI_CALL Lji_tapply2
    ! the partner's side of the joint
    JI_F    r14, 20, fr4
    JI_F    r13, 20, fr1
    JI_F    r14, 24, fr2
    fsub    fr1, fr4
    JI_F    r13, 24, fr1
    fsub    fr1, fr2
    JI_F    r15, 48, fr0
    JI_F    r13, 28, fr1
    JI_F    r14, 28, fr6
    JI_F    r14, 72, fr3
    fsub    fr1, fr6
    JI_F    r14, 76, fr1
    fmul    fr0, fr3
    JI_F    r14, 68, fr5
    fmov.s  @r10, fr7
    fmul    fr0, fr5
    fmul    fr1, fr0
    fmov    fr6, fr1
    fmul    fr3, fr1
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmul    fr5, fr2
    fadd    fr7, fr1
    fneg    fr2
    fmov.s  fr1, @r10
    fmov    fr0, fr1
    fmul    fr4, fr1
    fmov    fr5, fr0
    fneg    fr1
    fmac    fr0, fr6, fr1
    JI_F    r10, 4, fr6
    fmov    fr4, fr0
    fmac    fr0, fr3, fr2
    fadd    fr6, fr1
    JI_S    fr1, r10, 4
    JI_F    r10, 8, fr1
    fadd    fr1, fr2
    JI_S    fr2, r10, 8
    mov     r10, r2
    mov     r13, r3
    add     #8, r3
    mov     #3, r4
1:  fmov.s  @r2, fr1
    fmov.s  @r3+, fr2
    fneg    fr1
    fdiv    fr2, fr1
    fmov.s  fr1, @r2
    dt      r4
    bf/s    1b
    add     #4, r2
LjiReturn:
    mov     r13, r0
    add     #52, r15
    lds.l   @r15+, pr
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
Lji_apply2:  .long _BrMatrix34ApplyV
Lji_tapply2: .long _BrMatrix34TApplyV
.size _FUN_004becf0, . - _FUN_004becf0
#endif
