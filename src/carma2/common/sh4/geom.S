! Small geometry routines (Dreamcast). C references: ../crush.c, ../pedestrn.c,
! ../finteray.c. Same operations, in the same order, as that C compiled.
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_PointEdgeDistSq
! float PointEdgeDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB)
! r4 P, r5 A, r6 B. Squared distance from P to the segment AB.
    .align 2
    .globl _PointEdgeDistSq
    .type _PointEdgeDistSq, @function
_PointEdgeDistSq:
    fmov.s  @r6+, fr1
    fmov.s  @r6+, fr2
    fmov.s  @r6, fr3
    fmov.s  @r5+, fr4           ! A
    fmov.s  @r5+, fr5
    fmov.s  @r5, fr6
    fmov.s  @r4+, fr7           ! P
    fmov.s  @r4+, fr8
    fmov.s  @r4, fr9
    fsub    fr4, fr1            ! AB
    fsub    fr5, fr2
    fsub    fr6, fr3
    fmov    fr8, fr10
    fsub    fr5, fr10
    fmul    fr2, fr10
    fmov    fr7, fr11
    fsub    fr4, fr11
    fmov    fr1, fr0
    fmac    fr0, fr11, fr10
    fmov    fr9, fr11
    fsub    fr6, fr11
    fmov    fr3, fr0
    fmac    fr0, fr11, fr10     ! AP . AB
    fmov    fr2, fr11
    fmul    fr2, fr11
    fmov    fr1, fr0
    fmac    fr0, fr0, fr11
    fmov    fr3, fr0
    fmac    fr0, fr0, fr11
    fdiv    fr11, fr10
    fldi0   fr0
    fcmp/gt fr0, fr10
    bt      .Lpe_high
    fcmp/eq fr0, fr10
    bt      .Lpe_scale
    bra     .Lpe_scale
     fmov   fr0, fr10           ! before A (or not a number)
.Lpe_high:
    fldi1   fr0
    fcmp/gt fr0, fr10
    bf      .Lpe_scale
    fmov    fr0, fr10           ! past B
.Lpe_scale:
    fmul    fr10, fr1
    fmul    fr10, fr2
    fmul    fr10, fr3
    fadd    fr1, fr4            ! the nearest point
    fadd    fr2, fr5
    fadd    fr3, fr6
    fsub    fr4, fr7
    fsub    fr5, fr8
    fsub    fr6, fr9
    fmov    fr8, fr1
    fmul    fr8, fr1
    fmov    fr7, fr0
    fmac    fr0, fr0, fr1
    fmov    fr9, fr0
    fmac    fr0, fr0, fr1
    rts
     fmov   fr1, fr0
    .size _PointEdgeDistSq, . - _PointEdgeDistSq
#endif

#ifdef C2_ASM_DRVector3SafeCross
! void DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB)
! r4 D, r5 A, r6 B. A x B; if that is all but zero, A x the unit axis A is least
! along. D may be A or B: operands are read again after each store, as the C does.
! r1 &A[1], r2 &A[2], r3 &B[1], r7 &B[2].
    .align 2
    .globl _DRVector3SafeCross
    .type _DRVector3SafeCross, @function
_DRVector3SafeCross:
    mov     r5, r1
    add     #4, r1
    mov     r5, r2
    add     #8, r2
    mov     r6, r3
    add     #4, r3
    mov     r6, r7
    add     #8, r7
    fmov.s  @r2, fr1
    fmov.s  @r3, fr2
    fmul    fr2, fr1
    fmov.s  @r1, fr0
    fmov.s  @r7, fr2
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r4            ! D0 = A1 B2 - A2 B1
    fmov.s  @r5, fr2
    fmov.s  @r7, fr3
    fmul    fr3, fr2
    fmov.s  @r2, fr0
    fmov.s  @r6, fr3
    fneg    fr2
    fmac    fr0, fr3, fr2
    mov     r4, r0
    add     #4, r0
    fmov.s  fr2, @r0            ! D1 = A2 B0 - A0 B2
    fmov.s  @r1, fr3
    fmov.s  @r6, fr4
    fmul    fr4, fr3
    fmov.s  @r5, fr0
    fmov.s  @r3, fr4
    fneg    fr3
    fmac    fr0, fr4, fr3
    mov     r4, r3
    add     #8, r3
    mov     r0, r7              ! r4 D0, r7 D1, r3 D2
    fmov.s  fr3, @r3            ! D2 = A0 B1 - A1 B0
    mova    .Lsc_epsilon, r0
    fmov.s  @r0, fr4
    fabs    fr1
    fcmp/gt fr1, fr4
    bf      .Lsc_done
    fabs    fr2
    fcmp/gt fr2, fr4
    bf      .Lsc_done
    fabs    fr3
    fcmp/gt fr3, fr4
    bf      .Lsc_done
    fmov.s  @r5, fr1            ! |A0|
    fmov.s  @r1, fr3            ! A1
    fabs    fr1
    fmov    fr3, fr2
    fabs    fr2                 ! |A1|
    fmov.s  @r2, fr0            ! A2
    fcmp/gt fr1, fr2
    bt      1f
    fcmp/eq fr1, fr2
    bf      .Lsc_not_x
1:  fmov    fr0, fr4
    fabs    fr4
    fcmp/gt fr1, fr4
    bt      .Lsc_x
    fcmp/eq fr1, fr4
    bf      .Lsc_not_x
.Lsc_x:                         ! A x (1,0,0)
    fldi0   fr2
    fmul    fr2, fr0
    fmov    fr0, fr1
    fmov    fr3, fr0
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r4
    fmov.s  @r5, fr0
    fmov.s  @r2, fr1
    fneg    fr0
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r7
    fmov.s  @r1, fr1
    fmov.s  @r5, fr0
    fneg    fr1
    fmac    fr0, fr2, fr1
    rts
     fmov.s fr1, @r3
.Lsc_not_x:                     ! flags: |A1| <= |A0| and |A1| <= |A2| picks y
    fcmp/gt fr2, fr1
    bt      2f
    fcmp/eq fr2, fr1
    bf      .Lsc_z
2:  fmov    fr0, fr1
    fabs    fr1
    fcmp/gt fr2, fr1
    bt      .Lsc_y
    fcmp/eq fr2, fr1
    bf      .Lsc_z
.Lsc_y:                         ! A x (0,1,0)
    fldi0   fr2
    fmov    fr0, fr1
    fmov    fr3, fr0
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r4
    fmov.s  @r5, fr1
    fmov.s  @r2, fr0
    fmul    fr2, fr1
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r7
    fmov.s  @r1, fr0
    fmov.s  @r5, fr1
    fneg    fr0
    fmac    fr0, fr2, fr1
    rts
     fmov.s fr1, @r3
.Lsc_z:                         ! A x (0,0,1)
    fldi0   fr2
    fneg    fr0
    fmac    fr0, fr2, fr3
    fmov.s  fr3, @r4
    fmov.s  @r2, fr0
    fmov.s  @r5, fr1
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r7
    fmov.s  @r1, fr1
    fmov.s  @r5, fr0
    fmul    fr2, fr1
    fneg    fr1
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r3
.Lsc_done:
    rts
     nop
    .align 2
.Lsc_epsilon:
    .long   0x36200001          ! PED_SCALAR_EPSILON as the compiler rounds it
    .size _DRVector3SafeCross, . - _DRVector3SafeCross
#endif

#ifdef C2_ASM_FUN_0045e020
! void FUN_0045e020(br_vector3* pVertex, br_vector3* pStart, br_vector3* pEnd,
!     br_vector3* pDirection, tCollision_shape_sphere_data* pSphere,
!     br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT)
! r4 vertex, r5 start, r7 direction; @r15 sphere, point, normal, t. Where along
! the sweep the sphere first touches the vertex; writes nothing if it does not.
    .align 2
    .globl _FUN_0045e020
    .type _FUN_0045e020, @function
_FUN_0045e020:
    mov     r4, r2
    add     #4, r2              ! &vertex[1]
    mov     r4, r3
    add     #8, r3              ! &vertex[2]
    mov     r5, r6
    add     #4, r6              ! &start[1]
    fmov.s  @r6, fr3
    fmov.s  @r2, fr1
    fsub    fr3, fr1            ! y
    mov     r5, r6
    add     #8, r6              ! &start[2]
    fmov.s  @r6, fr4
    fmov.s  @r3, fr3
    fsub    fr4, fr3            ! z
    fmov.s  @r5, fr5
    fmov.s  @r4, fr4            ! V0
    fmov    fr4, fr6
    fsub    fr5, fr6            ! x
    mov     r7, r0
    fmov.s  @r0+, fr7           ! direction
    fmov.s  @r0+, fr2
    fmov.s  @r0, fr8
    fmov    fr8, fr5
    fmul    fr8, fr5
    fmov    fr2, fr0
    fmac    fr0, fr2, fr5
    fmul    fr1, fr2
    fmov    fr7, fr0
    fmul    fr1, fr1
    fmac    fr0, fr7, fr5       ! |d|^2
    fmov    fr8, fr0
    fmac    fr0, fr3, fr2
    fmov    fr7, fr0
    fmac    fr0, fr6, fr2
    fmov    fr6, fr0
    fmac    fr0, fr6, fr1
    fmov    fr3, fr0
    fdiv    fr5, fr2            ! projection
    fmac    fr0, fr3, fr1
    fmov    fr5, fr0
    fmov    fr2, fr3
    fmul    fr2, fr3
    fneg    fr3
    fmac    fr0, fr3, fr1       ! distance^2 from the line
    mov.l   @r15, r1
    add     #16, r1
    fmov.s  @r1, fr3            ! radius^2
    fcmp/gt fr3, fr1
    bt      .Lsv_out
    fsub    fr1, fr3
    fldi0   fr1
    fdiv    fr5, fr3
    fsqrt   fr3
    fsub    fr3, fr2            ! time
    fcmp/gt fr1, fr2
    bt      1f
    fcmp/eq fr1, fr2
    bf      .Lsv_out
1:  fldi1   fr7
    fcmp/gt fr7, fr2
    bt      .Lsv_out
    mov.l   @(4,r15), r1        ! point = vertex, one at a time as the C
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  @r2, fr6
    fmov.s  fr6, @r1
    add     #4, r1
    fmov.s  @r3, fr5
    fmov.s  fr5, @r1
    mov     r7, r0
    fmov.s  @r0+, fr0           ! direction
    fmov.s  @r0+, fr11
    fmov.s  @r0, fr10
    mov     r5, r0
    fmov.s  @r0+, fr3           ! start
    fmov.s  @r0+, fr8
    fmov    fr3, fr9
    fmac    fr0, fr2, fr9       ! start + time * direction
    fmov    fr11, fr0
    fmac    fr0, fr2, fr8
    fmov.s  @r0, fr3
    fsub    fr9, fr4
    fsub    fr8, fr6
    fmov    fr10, fr0
    fmac    fr0, fr2, fr3
    fmov    fr4, fr0
    fsub    fr3, fr5            ! from there to the vertex
    fmov    fr6, fr3
    fmul    fr6, fr3
    fmac    fr0, fr4, fr3
    fmov    fr5, fr0
    fmac    fr0, fr5, fr3
    mova    .Lsv_epsilon, r0
    fmov.s  @r0, fr0
    fsqrt   fr3
    fcmp/gt fr0, fr3
    bt      .Lsv_unit
    fmov    fr1, fr3            ! no length: (1,0,0); fr1 is 0, fr7 is 1
    bra     .Lsv_store
     nop
.Lsv_unit:
    fmov    fr7, fr0
    fdiv    fr3, fr0
    fmov    fr4, fr7
    fmov    fr6, fr1
    fmov    fr5, fr3
    fmul    fr0, fr7
    fmul    fr0, fr1
    fmul    fr0, fr3
.Lsv_store:
    mov.l   @(8,r15), r1        ! normal
    fmov.s  fr7, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr3, @r1
    mov.l   @(12,r15), r1
    fmov.s  fr2, @r1
.Lsv_out:
    rts
     nop
    .align 2
.Lsv_epsilon:
    .long   0x34800000          ! 2^-22, as the compiler rounds 2.3841858e-7f
    .size _FUN_0045e020, . - _FUN_0045e020
#endif

#ifdef C2_ASM_SoftnessOfNearestPointCB
! intptr_t SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pData)
! The softness of the car's vertex nearest the context's point, if this model can
! hold a nearer one. Actor user data +96; model: vertices +8, count +16 (16 bit),
! bounds +52; vertex 28 bytes; context: point, distance, softness.
    .align 2
    .globl _SoftnessOfNearestPointCB
    .type _SoftnessOfNearestPointCB, @function
_SoftnessOfNearestPointCB:
    add     #64, r4
    mov.l   @(32,r4), r1        ! user data
    tst     r1, r1
    bt      .Lso_out
    mov.l   @(8,r1), r2         ! crush data
    tst     r2, r2
    bt      .Lso_out
    mov.l   @r1, r3             ! model
    tst     r3, r3
    bt      .Lso_out
    mov.l   @r6, r1             ! point
    fmov.s  @r1+, fr3
    fmov.s  @r1+, fr4
    fmov.s  @r1, fr5
    fmov.s  @r5+, fr0
    fsub    fr0, fr3            ! delta = point - pPoint
    fmov.s  @r5+, fr0
    fsub    fr0, fr4
    fmov.s  @r5, fr0
    fsub    fr0, fr5
    mov     r3, r1
    add     #52, r1
    fmov.s  @r1+, fr11          ! min
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr10
    fmov.s  @r1+, fr9           ! max
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr7
    fmov    fr8, fr1
    fsub    fr2, fr1
    fmov    fr9, fr0
    fsub    fr11, fr0
    fmul    fr1, fr1
    fmov    fr1, fr6
    fmac    fr0, fr0, fr6
    fmov    fr4, fr1
    fsub    fr2, fr1
    fmov    fr7, fr0
    fsub    fr10, fr0
    fmul    fr1, fr1
    fmac    fr0, fr0, fr6       ! diagonal^2
    fmov    fr3, fr0
    fsub    fr11, fr0
    fmov    fr1, fr2
    fmov    fr4, fr1
    fsub    fr8, fr1
    fmac    fr0, fr0, fr2
    fmov    fr5, fr0
    fsub    fr10, fr0
    fmul    fr1, fr1
    fmac    fr0, fr0, fr2       ! delta to min
    fmov    fr3, fr0
    fsub    fr9, fr0
    fmac    fr0, fr0, fr1
    fmov    fr5, fr0
    fsub    fr7, fr0
    fmac    fr0, fr0, fr1       ! delta to max
    fcmp/gt fr1, fr2
    bf      1f
    fmov    fr2, fr1
1:  fsub    fr6, fr1
    mov     r6, r4
    add     #4, r4
    fmov.s  @r4, fr2            ! nearest so far
    fcmp/gt fr2, fr1
    bt      .Lso_out
    mov     r3, r0
    mov.w   @(16,r0), r0
    extu.w  r0, r7              ! vertices left
    tst     r7, r7
    bt      .Lso_out
    mov.l   @(8,r3), r1
    add     #40, r2             ! &softness_factor
    add     #8, r6
.Lso_vertex:
    mov     r1, r5
    fmov.s  @r5+, fr0
    fmov.s  @r5+, fr1
    fsub    fr3, fr0
    fsub    fr4, fr1
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov.s  @r5, fr0
    fsub    fr5, fr0
    fmac    fr0, fr0, fr1
    fcmp/gt fr2, fr1
    bt      .Lso_next
    fcmp/eq fr2, fr1
    bt      .Lso_next
    fmov    fr1, fr2
    fmov.s  fr2, @r4
    mov.l   @r2, r0
    mov.l   r0, @r6
.Lso_next:
    dt      r7
    bf/s    .Lso_vertex
     add    #28, r1
.Lso_out:
    rts
     mov    #0, r0
    .size _SoftnessOfNearestPointCB, . - _SoftnessOfNearestPointCB
#endif

#ifdef C2_ASM_FUN_0045d5e0
! void FUN_0045d5e0(sphere1, sphere2, br_vector3* pStart, br_vector3* pEnd,
!     br_vector3* pNormal, float* pFactor)
! r4, r5 spheres (radius, centre), r6 start, r7 end; @r15 normal, factor. Two
! spheres in a sweep; PointSphereCollision(centre, end, radii, ...) if the line
! test cannot decide.
    .align 2
    .globl _FUN_0045d5e0
    .type _FUN_0045d5e0, @function
_FUN_0045d5e0:
    mov     r6, r2              ! start
    mov     r7, r3              ! end
    mov     r4, r1              ! sphere 1
    mov.l   @r15, r6            ! normal
    mov.l   @(4,r15), r7        ! factor
    mov.l   .Lss_hundred, r0
    mov.l   r0, @r7
    fmov.s  @r2+, fr7
    fmov.s  @r2+, fr6
    fmov.s  @r2, fr5
    mov     r3, r2
    fmov.s  @r2+, fr10
    fmov.s  @r2+, fr9
    fmov.s  @r2, fr8
    fsub    fr7, fr10           ! d = end - start
    fsub    fr6, fr9
    fsub    fr5, fr8
    fmov    fr9, fr1
    fmul    fr9, fr1
    fmov    fr8, fr0
    fmac    fr0, fr8, fr1
    fmov    fr10, fr0
    fmac    fr0, fr10, fr1      ! |d|^2
    fmov.s  @r1+, fr4
    fmov.s  @r5, fr2
    fadd    fr2, fr4            ! radii
    mov     r1, r4              ! centre 1
    mov     r3, r5
    mova    .Lss_tiny, r0
    fmov.s  @r0+, fr2
    fcmp/gt fr2, fr1
    bt      1f
    fcmp/eq fr2, fr1
    bt      1f
    bra     .Lss_point
     nop
1:  fmov.s  @r1+, fr11
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    fsub    fr2, fr6            ! c = start - centre
    fsub    fr3, fr5
    fsub    fr11, fr7
    fmov    fr9, fr2
    fmul    fr6, fr2
    fmov    fr8, fr0
    fmov    fr6, fr3
    fmul    fr6, fr3
    fmac    fr0, fr5, fr2
    fmov    fr10, fr0
    fmac    fr0, fr7, fr2       ! c . d
    fmov    fr5, fr0
    fmac    fr0, fr5, fr3
    fmov    fr7, fr0
    fdiv    fr1, fr2
    fmac    fr0, fr7, fr3
    fmov    fr1, fr0
    fmov    fr2, fr11
    fmul    fr2, fr11
    fneg    fr11
    fmac    fr0, fr11, fr3      ! distance^2 from the line
    mova    .Lss_extra, r0
    fmov.s  @r0, fr0
    fadd    fr4, fr0
    fmul    fr0, fr0
    fcmp/gt fr3, fr0
    bt      1f
    fcmp/eq fr3, fr0
    bf      .Lss_out
1:  fmov    fr4, fr0
    fmul    fr4, fr0
    fcmp/gt fr0, fr3
    bt/s    .Lss_point
     fneg   fr2                 ! projection
    fsub    fr3, fr0
    fdiv    fr1, fr0
    fldi0   fr1
    fsqrt   fr0
    fsub    fr0, fr2
    fcmp/gt fr1, fr2
    bt      1f
    fcmp/eq fr1, fr2
    bf      .Lss_point
1:  mov.l   .Lss_limit, r0
    fmov.s  @r0, fr3
    fcmp/gt fr2, fr3
    bt      1f
    fcmp/eq fr2, fr3
    bf      .Lss_point
1:  fmov    fr2, fr0
    fneg    fr0
    fneg    fr5                 ! n = d * -t - c
    fmac    fr0, fr8, fr5
    fneg    fr7
    fmac    fr0, fr10, fr7
    fneg    fr6
    fmac    fr0, fr9, fr6
    fmov    fr5, fr3
    fmul    fr5, fr3
    fmov    fr7, fr0
    fmac    fr0, fr7, fr3
    fmov    fr6, fr0
    fmac    fr0, fr6, fr3
    fmov.s  fr2, @r7            ! factor
    mova    .Lss_epsilon, r0
    fmov.s  @r0, fr2
    fsqrt   fr3
    fcmp/gt fr2, fr3
    bf      .Lss_flat
    fldi1   fr1
    fdiv    fr3, fr1
    fmul    fr1, fr7
    fmul    fr1, fr6
    bra     .Lss_store
     fmul   fr1, fr5
.Lss_flat:
    fldi1   fr7
    fmov    fr1, fr6            ! fr1 is 0 here
    fmov    fr1, fr5
.Lss_store:
    fmov.s  fr7, @r6
    add     #4, r6
    fmov.s  fr6, @r6
    add     #4, r6
    fmov.s  fr5, @r6
.Lss_out:
    rts
     nop
.Lss_point:                     ! r4..r7 and fr4 are its arguments
    mov.l   .Lss_call, r1
    jmp     @r1
     nop
    .align 2
.Lss_hundred:
    .long   0x42c80000
.Lss_tiny:
    .long   0x358637bd          ! 1e-6
.Lss_extra:
    .long   0x3b03126f          ! 0.002, added to the radii
.Lss_epsilon:
    .long   0x34800000
.Lss_limit:
    .long   _gUNK_00589fb0
.Lss_call:
    .long   _PointSphereCollision
    .size _FUN_0045d5e0, . - _FUN_0045d5e0
#endif

#ifdef C2_ASM_LineSphereColl
! int LineSphereColl(br_vector3* pStart, br_vector3* pEnd, sphere,
!     br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT)
! r4 start, r5 end, r6 sphere (radius, centre, radius^2 at +16), r7 point;
! @r15 normal (may be null), t. -1 start inside, 0 miss, 1 hit.
    .align 2
    .globl _LineSphereColl
    .type _LineSphereColl, @function
_LineSphereColl:
    mov     r4, r1
    fmov.s  @r1+, fr3           ! start
    fmov.s  @r1+, fr4
    fmov.s  @r1, fr5
    mov     r6, r2
    add     #4, r2
    fmov.s  @r2+, fr9           ! o = centre - start
    fmov.s  @r2+, fr10
    fmov.s  @r2, fr11
    fsub    fr3, fr9
    fsub    fr4, fr10
    fsub    fr5, fr11
    fmov    fr10, fr1
    fmul    fr10, fr1
    fmov    fr9, fr0
    fmac    fr0, fr9, fr1
    fmov    fr11, fr0
    fmac    fr0, fr11, fr1      ! |o|^2
    fmov    fr1, fr2
    mov     r6, r0
    add     #16, r0
    fmov.s  @r0, fr6            ! radius^2
    fcmp/gt fr6, fr1
    bt      1f
    fcmp/eq fr6, fr1
    bt      1f
    rts
     mov    #-1, r0
1:  fmov.s  @r5+, fr6           ! d = end - start
    fmov.s  @r5+, fr7
    fmov.s  @r5, fr8
    fsub    fr3, fr6
    fsub    fr4, fr7
    fsub    fr5, fr8
    fmov    fr7, fr1
    fmul    fr7, fr1
    fmov    fr6, fr0
    fmac    fr0, fr6, fr1
    fmov    fr8, fr0
    fmac    fr0, fr8, fr1       ! |d|^2
    mova    .Lls_tiny, r0
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr1
    bt      1f
    fcmp/eq fr0, fr1
    bt      1f
    bra     .Lls_miss
     nop
1:  fmov    fr1, fr3            ! |d|^2
    fmov    fr10, fr1
    fmul    fr7, fr1
    fmov    fr9, fr0
    fmac    fr0, fr6, fr1
    fmov    fr11, fr0
    fmac    fr0, fr8, fr1
    fdiv    fr3, fr1            ! projection
    fmov    fr1, fr0
    fmul    fr1, fr0
    fneg    fr0
    fmac    fr0, fr3, fr2       ! distance^2 from the line
    mov     r6, r0
    add     #16, r0
    fmov.s  @r0, fr4            ! radius^2
    fcmp/gt fr4, fr2
    bt      .Lls_miss
    fsub    fr2, fr4
    fdiv    fr3, fr4
    fsqrt   fr4
    fsub    fr4, fr1            ! t
    mov.l   @(4,r15), r1
    fmov.s  fr1, @r1
    fldi0   fr2
    fcmp/gt fr2, fr1
    bt      1f
    fcmp/eq fr2, fr1
    bf      .Lls_miss
1:  fldi1   fr3
    fcmp/gt fr3, fr1
    bt      .Lls_miss
    fmov    fr1, fr0            ! point = start + t d, start read as it goes
    mov     r4, r1
    fmov.s  @r1+, fr4
    fmac    fr0, fr6, fr4
    fmov.s  fr4, @r7
    mov     r7, r2
    add     #4, r2
    fmov.s  @r1+, fr4
    fmac    fr0, fr7, fr4
    fmov.s  fr4, @r2
    mov     r7, r5
    add     #8, r5
    fmov.s  @r1, fr4
    fmac    fr0, fr8, fr4
    fmov.s  fr4, @r5
    mov.l   @r15, r1            ! normal = centre - point
    tst     r1, r1
    bt      .Lls_hit
    mov     r6, r4
    add     #4, r4              ! &centre
    fmov.s  @r4+, fr5
    fmov.s  @r7, fr4
    fsub    fr4, fr5
    fmov.s  fr5, @r1
    mov     r1, r3
    add     #4, r3
    fmov.s  @r4+, fr5
    fmov.s  @r2, fr4
    fsub    fr4, fr5
    fmov.s  fr5, @r3
    fmov.s  @r4, fr4
    fmov.s  @r5, fr5
    fsub    fr5, fr4            ! z
    mov     r1, r5
    add     #8, r5
    fmov.s  @r1, fr0            ! x
    fmov.s  @r3, fr1            ! y
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov    fr4, fr0
    fmac    fr0, fr0, fr1
    fmov.s  fr4, @r5
    mova    .Lls_epsilon, r0
    fmov.s  @r0, fr4
    fsqrt   fr1
    fcmp/gt fr4, fr1
    bf      .Lls_flat
    fdiv    fr1, fr3            ! 1 / length
    fmov.s  @r3, fr1
    fmov.s  @r5, fr4
    fmov.s  @r1, fr2
    fmul    fr3, fr2
    fmul    fr3, fr1
    fmul    fr4, fr3
    fmov.s  fr2, @r1
    fmov.s  fr1, @r3
    fmov.s  fr3, @r5
.Lls_hit:
    rts
     mov    #1, r0
.Lls_flat:                      ! fr3 is 1, fr2 is 0
    fmov.s  fr3, @r1
    fmov.s  fr2, @r3
    fmov.s  fr2, @r5
    rts
     mov    #1, r0
.Lls_miss:
    rts
     mov    #0, r0
    .align 2
.Lls_tiny:
    .long   0x358637bd
.Lls_epsilon:
    .long   0x34800000
    .size _LineSphereColl, . - _LineSphereColl
#endif

#ifdef C2_ASM_FUN_0045d920
! void FUN_0045d920(const float* start /* r4 */, const float* end /* r5 */,
!     const float* edge_start /* r6 */, const float* edge_end /* r7 */,
!     const float* sphere, float* pos, float* normal, float* t,
!     tU32 start_flags, tU32 end_flags)   -- the last six on the stack
! A sphere swept along start-end against an edge: its side, then its ends.
! r8 start, r9 end, r10 edge_start, r11 edge_end. Frame: 0 outgoing arguments,
! 16 ray, 28 edge, 40 the edge's part along the ray, 52 start - edge_start.
! The incoming stack arguments are 100 bytes up.

! copy sphere, pos, normal and t to where a callee expects them
.macro EDGE_ARGS
    mov     #100, r0
    mov     r15, r2
    mov     #4, r3
1:  mov.l   @(r0,r15), r1
    mov.l   r1, @r2
    add     #4, r0
    dt      r3
    bf.s    1b
    add     #4, r2
.endm

    .align 2
    .globl _FUN_0045d920
    .type _FUN_0045d920, @function
_FUN_0045d920:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    sts.l   pr, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    add     #-64, r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov     r7, r11
    mov     #112, r0
    mov.l   @(r0,r15), r1       ! t
    mova    Ledge100, r0
    fmov.s  @r0, fr0
    fmov.s  fr0, @r1
    fmov.s  @r4+, fr1           ! start
    fmov.s  @r4+, fr2
    fmov.s  @r4, fr3
    fmov.s  @r6+, fr4           ! edge_start
    fmov.s  @r6+, fr5
    fmov.s  @r6, fr6
    fmov.s  @r7+, fr7           ! edge_end
    fmov.s  @r7+, fr8
    fmov.s  @r7, fr9
    fmov.s  @r5+, fr10          ! end
    fmov.s  @r5+, fr11
    fmov.s  @r5, fr13
    fsub    fr1, fr10           ! ray
    fsub    fr2, fr11
    fsub    fr3, fr13
    fsub    fr4, fr7            ! edge
    fsub    fr5, fr8
    fsub    fr6, fr9
    fsub    fr4, fr1            ! start - edge_start
    fsub    fr5, fr2
    fsub    fr6, fr3
    mov     r15, r1
    add     #40, r1             ! end of the edge slots
    fmov.s  fr9, @-r1
    fmov.s  fr8, @-r1
    fmov.s  fr7, @-r1
    fmov.s  fr13, @-r1
    fmov.s  fr11, @-r1
    fmov.s  fr10, @-r1
    mov     r15, r1
    add     #52, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr3, @r1
    fmov    fr11, fr12
    fmul    fr11, fr12
    fmov    fr13, fr0
    fmac    fr0, fr13, fr12
    fmov    fr10, fr0
    fmac    fr0, fr10, fr12     ! A = |ray|^2
    fmov    fr8, fr4
    fmul    fr11, fr4
    fmov    fr9, fr0
    fmac    fr0, fr13, fr4
    fmov    fr7, fr0
    fmac    fr0, fr10, fr4
    fdiv    fr12, fr4           ! k = edge . ray / A
    fmov    fr10, fr5
    fmul    fr4, fr5
    fsub    fr5, fr7            ! edge across the ray: fr7, fr8, fr9
    fmov    fr11, fr6
    fmul    fr4, fr6
    fsub    fr6, fr8
    fmul    fr13, fr4
    fsub    fr4, fr9
    mov     r15, r1
    add     #52, r1
    fmov.s  fr4, @-r1
    fmov.s  fr6, @-r1
    fmov.s  fr5, @-r1           ! 40: the part along it
    fmov    fr8, fr14
    fmul    fr8, fr14
    fmov    fr9, fr0
    fmac    fr0, fr9, fr14
    fmov    fr7, fr0
    fmac    fr0, fr7, fr14      ! C = |across|^2
    fmov    fr11, fr4
    fmul    fr2, fr4
    fmov    fr13, fr0
    fmac    fr0, fr3, fr4
    fmov    fr10, fr0
    fmac    fr0, fr1, fr4
    fdiv    fr12, fr4
    fneg    fr4                 ! m
    fmov    fr1, fr5
    fmov    fr10, fr0
    fmac    fr0, fr4, fr5
    fmov    fr2, fr6
    fmov    fr11, fr0
    fmac    fr0, fr4, fr6
    fmov    fr3, fr15
    fmov    fr13, fr0
    fmac    fr0, fr4, fr15      ! start-to-line at m: fr5, fr6, fr15
    mova    LedgeTiny, r0
    fmov.s  @r0, fr0
    fcmp/gt fr14, fr0
    bf      1f
    bra     LedgeVertex
    nop
1:  fmov    fr6, fr4
    fmul    fr8, fr4
    fmov    fr15, fr0
    fmac    fr0, fr9, fr4
    fmov    fr5, fr0
    fmac    fr0, fr7, fr4
    fdiv    fr14, fr4           ! n
    fmul    fr4, fr7
    fmul    fr4, fr8
    fmov    fr6, fr1
    fmul    fr6, fr1
    fmov    fr15, fr0
    fmac    fr0, fr15, fr1
    fmov    fr5, fr0
    fmac    fr0, fr5, fr1
    fmov    fr9, fr0
    fmul    fr4, fr0
    fmul    fr9, fr0
    fmov    fr8, fr2
    fmul    fr8, fr2
    fmac    fr0, fr4, fr2
    fmov    fr7, fr0
    fmac    fr0, fr7, fr2
    fsub    fr2, fr1            ! E: squared distance of the two lines
    mov     #100, r0
    mov.l   @(r0,r15), r1       ! sphere
    fmov.s  @r1, fr0
    mov     #16, r0
    fmov.s  @(r0,r1), fr3       ! radius squared
    mova    LedgeMargin, r0
    fmov.s  @r0+, fr2
    fmul    fr2, fr0
    fmov.s  @r0, fr7            ! 2
    fmov    fr3, fr2
    fmac    fr0, fr7, fr2
    fcmp/gt fr2, fr1
    bf      2f
    bra     LedgeDone
    nop
2:  fcmp/gt fr1, fr3
    bt      3f
    fcmp/eq fr1, fr3
    bt      3f
    bra     LedgeVertex
    nop
3:  fsub    fr1, fr3
    fdiv    fr14, fr3
    fsqrt   fr3
    fsub    fr3, fr4            ! n: where the sphere first touches
    mov     r15, r1
    add     #40, r1
    fmov.s  @r1+, fr1           ! the part along the ray
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr3
    fmov    fr5, fr7
    fmov    fr1, fr0
    fmac    fr0, fr4, fr7
    fmov    fr6, fr8
    fmov    fr2, fr0
    fmac    fr0, fr4, fr8
    fmov    fr15, fr9
    fmov    fr3, fr0
    fmac    fr0, fr4, fr9
    fmov.s  @r1+, fr1           ! start - edge_start
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    fsub    fr1, fr7
    fsub    fr2, fr8
    fsub    fr3, fr9            ! the contact, from start
    fmov    fr11, fr1
    fmul    fr8, fr1
    fmov    fr13, fr0
    fmac    fr0, fr9, fr1
    fmov    fr10, fr0
    fmac    fr0, fr7, fr1
    fdiv    fr12, fr1           ! F: how far along the ray
    fldi0   fr2
    fcmp/gt fr2, fr1
    bt      4f
    fcmp/eq fr2, fr1
    bf      LedgeBefore
4:  mov.l   LedgeOne, r1
    fmov.s  @r1, fr3
    fcmp/gt fr1, fr3
    bt      5f
    fcmp/eq fr1, fr3
    bf      LedgeAfter
5:  fcmp/gt fr2, fr4
    bt      6f
    fcmp/eq fr2, fr4
    bf      LedgeVertex
6:  fcmp/gt fr4, fr3
    bt      7f
    fcmp/eq fr4, fr3
    bf      LedgeVertex
7:  mov     #104, r0
    mov.l   @(r0,r15), r2       ! pos
    fmov.s  @r8, fr1
    fadd    fr7, fr1
    fmov.s  fr1, @r2
    mov     #4, r0
    fmov.s  @(r0,r8), fr3
    fmov    fr8, fr2
    fadd    fr3, fr2
    fmov.s  fr2, @(r0,r2)
    mov     #8, r0
    fmov.s  @(r0,r8), fr3
    fadd    fr3, fr9
    fmov.s  fr9, @(r0,r2)
    fmov.s  @r10, fr5
    fmov.s  @r11, fr0
    fsub    fr5, fr0
    fmac    fr0, fr4, fr5
    fsub    fr5, fr1
    mov     #4, r0
    fmov.s  @(r0,r10), fr5
    fmov.s  @(r0,r11), fr0
    fsub    fr5, fr0
    fmac    fr0, fr4, fr5
    fsub    fr5, fr2
    mov     #8, r0
    fmov.s  @(r0,r10), fr5
    fmov.s  @(r0,r11), fr0
    fsub    fr5, fr0
    fmac    fr0, fr4, fr5
    fsub    fr5, fr9            ! from the edge: fr1, fr2, fr9
    fmov    fr2, fr5
    fmul    fr2, fr5
    fmov    fr9, fr0
    fmac    fr0, fr9, fr5
    fmov    fr1, fr0
    fmac    fr0, fr1, fr5
    fsqrt   fr5
    mov     #108, r0
    mov.l   @(r0,r15), r1       ! normal
    mov     #112, r0
    mov.l   @(r0,r15), r3       ! t
    mova    LedgeEpsilon, r0
    fmov.s  @r0, fr7
    fcmp/gt fr7, fr5
    bf      8f
    fldi1   fr6
    fdiv    fr5, fr6
    fmul    fr6, fr1
    fmul    fr6, fr2
    fmul    fr9, fr6
    fmov.s  fr1, @r1
    mov     #4, r0
    fmov.s  fr2, @(r0,r1)
    mov     #8, r0
    fmov.s  fr6, @(r0,r1)
    bra     LedgeDone
    fmov.s  fr4, @r3
8:  fldi1   fr6
    fmov.s  fr6, @r1
    fldi0   fr6
    mov     #4, r0
    fmov.s  fr6, @(r0,r1)
    mov     #8, r0
    fmov.s  fr6, @(r0,r1)
    bra     LedgeDone
    fmov.s  fr4, @r3

LedgeBefore:
    mov     #116, r0
    mov.l   @(r0,r15), r1       ! start_flags
    mov     r1, r0
    tst     #128, r0
    bf      LedgeVertex
    bra     LedgeEnd
    mov     r8, r1
LedgeAfter:
    mov     #120, r0
    mov.l   @(r0,r15), r1       ! end_flags
    mov     r1, r0
    tst     #128, r0
    bf      LedgeVertex
    mov     r9, r1
LedgeEnd:
    mov     r1, r4
    EDGE_ARGS
    mov     r10, r5
    mov     r11, r6
    mov     r15, r7
    mov.l   LedgeSphereVertex, r1
    jsr     @r1
    add     #28, r7
    mov     #112, r0
    mov.l   @(r0,r15), r1
    fmov.s  @r1, fr1
    mova    LedgeTwo, r0
    fmov.s  @r0, fr2
    fcmp/gt fr1, fr2
    bt      LedgeDone
LedgeVertex:
    EDGE_ARGS
    mov     r8, r4
    mov     r9, r5
    mov     r15, r6
    add     #16, r6
    fmov    fr12, fr4
    mov.l   LedgeStationary, r1
    jsr     @r1
    mov     r11, r7
LedgeDone:
    add     #64, r15
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    lds.l   @r15+, pr
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
LedgeOne:           .long _gUNK_00589fb0
LedgeSphereVertex:  .long _FUN_0045e020
LedgeStationary:    .long _StationarySphereEdgeCollide
Ledge100:           .long 0x42c80000
LedgeTiny:          .long 0x358637bd
LedgeMargin:        .long 0x3b03126f, 0x40000000
LedgeTwo:           .long 0x40000000
LedgeEpsilon:       .long 0x34800000
#endif

#ifdef C2_ASM_SphereFaceCollide
! void SphereFaceCollide(tFace_ref* face /* r4 */, br_vector3* start /* r5 */,
!     br_vector3* end /* r6 */, br_scalar radius /* fr4 */, void* unused /* r7 */,
!     br_vector3* normal /* stack */, br_scalar* t /* stack */)
! Face: material +0, v[3] +4, normal +0x34, d +0x44; material: identifier +4,
! flags +32 (two sided 0x1000). A leaf: the test of the contact point against
! the triangle is done in place. The C's NaN tests compile to nothing here
! (double is 4 bytes), so there are none.
    .align 2
    .globl _SphereFaceCollide
    .type _SphereFaceCollide, @function
_SphereFaceCollide:
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    mov.l   @(16,r15), r1       ! t
    mova    Lsface100, r0
    fmov.s  @r0, fr0
    fmov.s  fr0, @r1
    mov.l   @r4, r3             ! material
    tst     r3, r3
    bt      1f
    mov.l   @(4,r3), r1
    tst     r1, r1
    bt      1f
    mov.b   @r1, r0             ! '!', '>' and '?' names are not solid
    cmp/eq  #33, r0
    bt      7f
    cmp/eq  #62, r0
    bt      7f
    cmp/eq  #63, r0
    bf      1f
7:  bra     LsfaceOut
    nop
1:  mov     r5, r1
    fmov.s  @r1+, fr3           ! start
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr5
    mov     r4, r1
    add     #52, r1
    fmov.s  @r1+, fr6           ! face normal
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr8
    add     #4, r1
    fmov.s  @r1, fr10           ! d
    mov     r6, r1
    fmov.s  @r1+, fr9           ! end
    fmov.s  @r1+, fr11
    fmov.s  @r1, fr12
    fmov    fr2, fr1
    fmul    fr7, fr1
    fmov    fr3, fr0
    fmac    fr0, fr6, fr1
    fmov    fr5, fr0
    fmac    fr0, fr8, fr1
    fsub    fr10, fr1           ! distance of the start from the plane
    fldi0   fr0
    fcmp/gt fr0, fr1
    bt      2f
    fcmp/eq fr0, fr1
    bt      2f
    ! behind the face: only two sided ones, seen with the normal turned round
    fmov    fr4, fr0
    fneg    fr0
    fcmp/gt fr0, fr1
    bt      7b
    tst     r3, r3
    bt      7b
    mov.l   @(32,r3), r0
    mov.w   LsfaceTwoSided, r1
    tst     r1, r0
    bt      7b
    fneg    fr6
    fneg    fr7
    fneg    fr8
    fmov    fr7, fr13
    fmul    fr11, fr13
    fmov    fr12, fr0
    fmac    fr0, fr8, fr13
    fmov    fr6, fr0
    fmac    fr0, fr9, fr13
    bra     3f
    fadd    fr10, fr13
2:  fcmp/gt fr4, fr1            ! in front: not already inside the radius
    bt      4f
    fcmp/eq fr4, fr1
    bf      7b
4:  fmov    fr7, fr13
    fmul    fr11, fr13
    fmov    fr12, fr0
    fmac    fr0, fr8, fr13
    fmov    fr6, fr0
    fmac    fr0, fr9, fr13
    fsub    fr10, fr13          ! distance of the end
3:  mova    LsfaceMargin, r0
    fmov.s  @r0, fr0
    fadd    fr4, fr0
    fcmp/gt fr13, fr0
    bt      5f
    fcmp/eq fr13, fr0
    bf      7b
5:  fmov    fr4, fr0
    fsub    fr1, fr0
    fsub    fr1, fr13
    fdiv    fr13, fr0
    fmov    fr0, fr13           ! time, kept within 0..1
    fldi1   fr0
    fcmp/gt fr0, fr13
    bf      6f
    fmov    fr0, fr13
6:  fldi0   fr0
    fcmp/gt fr13, fr0
    bf      8f
    fmov    fr0, fr13
8:  fsub    fr3, fr9
    fmov    fr9, fr0
    fmac    fr0, fr13, fr3      ! centre at that time: fr3, fr2, fr5
    fsub    fr2, fr11
    fmov    fr11, fr0
    fmac    fr0, fr13, fr2
    fsub    fr5, fr12
    fmov    fr12, fr0
    fmac    fr0, fr13, fr5
    mov     r4, r1
    add     #4, r1
    fmov.s  @r1+, fr9           ! v[0]
    fmov.s  @r1+, fr10
    fmov.s  @r1, fr11
    fmov    fr10, fr1
    fsub    fr2, fr1
    fmul    fr7, fr1
    fmov    fr9, fr0
    fsub    fr3, fr0
    fmac    fr0, fr6, fr1
    fmov    fr11, fr0
    fsub    fr5, fr0
    fmac    fr0, fr8, fr1       ! how far the centre is from the plane
    fmov    fr6, fr0
    fmac    fr0, fr1, fr3       ! the point under it: fr3, fr2, fr5
    fmov    fr7, fr0
    fmac    fr0, fr1, fr2
    fmov    fr8, fr0
    fmac    fr0, fr1, fr5
    ! drop the axis the normal is longest on; the test uses the other two:
    ! a0 (r1 its offset) and a1 (r2). Gather u0 fr1, v0 fr12, point fr5, fr2.
    fmov    fr6, fr0
    fabs    fr0
    fmov    fr7, fr1
    fabs    fr1
    fmov    fr8, fr14
    fabs    fr14
    fcmp/gt fr1, fr0
    bt      LsfaceXorZ
    fcmp/eq fr1, fr0
    bt      LsfaceXorZ
    fcmp/gt fr14, fr1           ! y or z
    bt      9f
    fcmp/eq fr14, fr1
    bf      LsfaceZ
9:  fmov    fr11, fr1           ! y is dropped: x and z
    fmov    fr9, fr12
    fmov    fr3, fr2
    mov     #0, r1
    bra     LsfaceTriangle
    mov     #8, r2
LsfaceXorZ:
    fcmp/gt fr14, fr0
    bt      9f
    fcmp/eq fr14, fr0
    bf      LsfaceZ
9:  fmov    fr11, fr1           ! x is dropped: y and z
    fmov    fr10, fr12
    mov     #4, r1
    bra     LsfaceTriangle
    mov     #8, r2
LsfaceZ:
    fmov    fr10, fr1           ! z is dropped: x and y
    fmov    fr9, fr12
    fmov    fr2, fr5
    fmov    fr3, fr2
    mov     #0, r1
    mov     #4, r2
LsfaceTriangle:
    mov     r4, r5
    add     #16, r5             ! v[1]
    mov     r4, r6
    add     #28, r6             ! v[2]
    mov     r2, r0
    fmov.s  @(r0,r5), fr3
    fmov.s  @(r0,r6), fr4
    fsub    fr1, fr3            ! u1
    fsub    fr1, fr4            ! u2
    mov     r1, r0
    fmov.s  @(r0,r5), fr9
    fmov.s  @(r0,r6), fr10
    fsub    fr12, fr9           ! v1
    fsub    fr12, fr10          ! v2
    fsub    fr1, fr5            ! du
    fsub    fr12, fr2           ! dv
    fmov    fr9, fr11
    fmul    fr4, fr11           ! u2 v1
    fmov    fr10, fr12
    fmul    fr3, fr12           ! u1 v2
    fmov    fr12, fr1
    fneg    fr1
    fmov    fr4, fr0
    fmac    fr0, fr9, fr1       ! d = u2 v1 - u1 v2
    fmul    fr2, fr3
    fneg    fr3
    fmov    fr5, fr0
    fmac    fr0, fr9, fr3       ! n = du v1 - u1 dv
    mova    LsfaceSlack, r0
    fmov.s  @r0+, fr9           ! 1.0001
    fmov    fr1, fr0
    fabs    fr0
    fmul    fr9, fr0
    fmov    fr3, fr14
    fabs    fr14
    fcmp/gt fr14, fr0
    bt      1f
    fcmp/eq fr14, fr0
    bf      LsfaceOut
1:  fldi0   fr14
    fcmp/eq fr14, fr1
    bt      LsfaceOut
    mova    LsfaceUnder, r0
    fmov.s  @r0, fr14           ! -0.0001
    fdiv    fr1, fr3            ! beta
    fcmp/gt fr14, fr3
    bt      2f
    fcmp/eq fr14, fr3
    bf      LsfaceOut
2:  fsub    fr11, fr12          ! d = u1 v2 - u2 v1
    fmul    fr2, fr4
    fneg    fr4
    fmov    fr5, fr0
    fmac    fr0, fr10, fr4      ! n = du v2 - u2 dv
    fmov    fr12, fr0
    fabs    fr0
    fmul    fr9, fr0
    fmov    fr4, fr1
    fabs    fr1
    fcmp/gt fr1, fr0
    bt      3f
    fcmp/eq fr1, fr0
    bf      LsfaceOut
3:  fldi0   fr1
    fcmp/eq fr1, fr12
    bt      LsfaceOut
    fdiv    fr12, fr4
    fcmp/gt fr14, fr4
    bt      4f
    fcmp/eq fr14, fr4
    bf      LsfaceOut
4:  fadd    fr3, fr4
    fcmp/gt fr9, fr4
    bt      LsfaceOut
    mov.l   @(16,r15), r1
    fmov.s  fr13, @r1           ! t
    mov.l   @(12,r15), r1
    mov     #4, r0
    fmov.s  fr7, @(r0,r1)
    fmov.s  fr6, @r1
    mov     #8, r0
    fmov.s  fr8, @(r0,r1)
LsfaceOut:
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    rts
    fmov.s  @r15+, fr12
    .align 1
LsfaceTwoSided:     .word 0x1000
    .align 2
Lsface100:          .long 0x42c80000
LsfaceMargin:       .long 0x3b03126f
LsfaceSlack:        .long 0x3f800347
LsfaceUnder:        .long 0xb8d1b717
#endif

#ifdef C2_ASM_FUN_0043a5b0
! void FUN_0043a5b0(br_model* model /* r4 */, br_vector3* offset /* r5 */,
!     tU8* frame /* r6 */)
! Crushes a detail model's vertices with the damage lattice.
! r8 lattice, r9 vertex, r10 frame, r11 i, r12 offset, r13 the mash slot,
! r14 detail flags. Frame: 0 model, 4 compressed vector, 8 dirty, 12 b,
! 24 e / out, 36 mash[1024 * 3].
    .align 2
    .globl _FUN_0043a5b0
    .type _FUN_0043a5b0, @function
_FUN_0043a5b0:
    tst     r4, r4
    bt      1f
    mov.l   @(40,r4), r1
    tst     r1, r1
    bt      1f
    mov.l   @(4,r1), r2
    tst     r2, r2
    bf      2f
1:  rts
    nop
2:  mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    mov.w   Lmash_frame, r3
    sub     r3, r15
    mov.l   r4, @r15
    mov     r6, r10
    mov     r5, r12
    mov     r2, r14
    add     #6, r14             ! detail[0].flags
    mov.w   @(16,r4), r0
    extu.w  r0, r7
    mov.w   Lmash_limit, r3
    cmp/hi  r3, r7
    bf      3f
    mov.l   Lmash_message, r4
    mov.l   Lmash_fatal, r3
    jsr     @r3
    nop
3:  mov     r10, r2
    add     #64, r2
    mov.l   @(32,r2), r8        ! lattice = frame + 0x60
    mov     r8, r2
    add     #64, r2
    mov.l   @(56,r2), r2        ! its compressed vectors
    mov.w   @(8,r1), r0
    extu.w  r0, r0
    mov     r0, r1              ! first index, 6 bytes each
    add     r1, r1
    add     r0, r1
    add     r1, r1
    add     r1, r2
    mov.l   r2, @(4,r15)
    mov     #0, r1
    mov.l   r1, @(8,r15)
    tst     r7, r7
    bf      4f
    bra     LmashDone
    nop
4:  mov     r15, r13
    add     #36, r13
    mov     #0, r11

LmashVertex:
    mov.l   @r15, r1
    mov.l   @(8,r1), r9
    mov     r11, r2             ! vertices are 28 bytes
    shll2   r2
    add     r2, r2
    sub     r11, r2
    shll2   r2
    add     r2, r9
    mov.b   @r14, r0
    tst     #8, r0
    bf      5f
    fldi0   fr1                 ! not crushable: no change
    mov     r13, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    bra     LmashStep
    fmov.s  fr1, @r1
5:  tst     #16, r0
    bt      LmashLattice
    bra     LmashRigid
    nop
    .align 2
Lmash_message:      .long Lmash_text
Lmash_fatal:        .long _PDFatalError
Lmash_frame:        .word 36 + 12288
Lmash_limit:        .word 0x400

LmashLattice:
    mov.l   @(4,r15), r5
    mov     r5, r1
    add     #6, r1
    mov.l   r1, @(4,r15)
    mov     r15, r4
    add     #24, r4
    mova    Lmash_minus_ten, r0
    fmov.s  @r0+, fr4
    mov.l   Lmash_expand, r1
    jsr     @r1
    fmov.s  @r0, fr5
    ! s, t, u: where the damaged point is inside the lattice cell
    mov     r15, r1
    add     #24, r1             ! e
    mov     r8, r2
    add     #36, r2             ! lattice 0x24
    mov     r8, r3
    add     #48, r3             ! lattice 0x30
    fmov.s  @r1+, fr8           ! e x
    fmov.s  @r2+, fr0
    fmov    fr8, fr5
    fsub    fr0, fr5
    fmov.s  @r3+, fr0
    fdiv    fr0, fr5            ! s
    fmov.s  @r1+, fr11          ! e y
    fmov.s  @r2+, fr0
    fmov    fr11, fr6
    fsub    fr0, fr6
    fmov.s  @r3+, fr0
    fdiv    fr0, fr6            ! t
    fmov.s  @r1, fr10           ! e z
    fmov.s  @r2, fr0
    fmov    fr10, fr7
    fsub    fr0, fr7
    fmov.s  @r3, fr0
    fdiv    fr0, fr7            ! u
    ! mash = -old
    mov     r9, r1
    fmov.s  @r1+, fr3           ! old x
    fmov.s  @r1+, fr2           ! old y
    fmov.s  @r1, fr1            ! old z
    mov     r13, r1
    fmov    fr3, fr0
    fneg    fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr2, fr0
    fneg    fr0
    fmov.s  fr0, @r1
    add     #4, r1
    fmov    fr1, fr0
    fneg    fr0
    fmov.s  fr0, @r1
    fmov    fr5, fr9
    fmul    fr6, fr9            ! s t
    ! d = e - offset, and old - d
    mov     r12, r1
    fmov.s  @r1+, fr0
    fsub    fr0, fr8            ! d x
    fmov.s  @r1+, fr0
    fsub    fr0, fr11           ! d y
    fmov.s  @r1, fr0
    fsub    fr0, fr10           ! d z
    fsub    fr8, fr3
    fsub    fr11, fr2
    fsub    fr10, fr1

    ! new x = d + (frame cell) u
    mov     #0x54, r0
    fmov.s  @(r0,r10), fr4
    mov     #0x48, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr6, fr4
    mov     #0x3c, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr5, fr4
    mov     #0x30, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr9, fr4
    fmov    fr4, fr0
    fmac    fr0, fr7, fr8
    fmov.s  fr8, @r9
    ! new y
    mov     #0x58, r0
    fmov.s  @(r0,r10), fr4
    mov     #0x4c, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr6, fr4
    mov     #0x40, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr5, fr4
    mov     #0x34, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr9, fr4
    fmov    fr4, fr0
    fmac    fr0, fr7, fr11
    mov     #4, r0
    fmov.s  fr11, @(r0,r9)
    ! fx = (old x - d x) - (lattice cell) u + new x
    mov     #0x68, r0
    fmov.s  @(r0,r8), fr4
    mov     #0x5c, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr6, fr4
    mov     #0x50, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr5, fr4
    mov     #0x44, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr9, fr4
    fmov    fr4, fr0
    fneg    fr0
    fmac    fr0, fr7, fr3
    fadd    fr8, fr3
    ! new z
    fmov    fr10, fr8
    mov     #0x5c, r0
    fmov.s  @(r0,r10), fr4
    mov     #0x50, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr6, fr4
    mov     #0x44, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr5, fr4
    mov     #0x38, r0
    fmov.s  @(r0,r10), fr0
    fmac    fr0, fr9, fr4
    fmov    fr4, fr0
    fmac    fr0, fr7, fr8
    mov     #8, r0
    fmov.s  fr8, @(r0,r9)
    fmov.s  fr3, @r9
    ! fy
    mov     #0x6c, r0
    fmov.s  @(r0,r8), fr4
    mov     #0x60, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr6, fr4
    mov     #0x54, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr5, fr4
    mov     #0x48, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr9, fr4
    fmov    fr7, fr0
    fneg    fr4
    fmac    fr0, fr4, fr2
    fadd    fr11, fr2
    ! fz
    mov     #0x70, r0
    fmov.s  @(r0,r8), fr4
    mov     #0x64, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr6, fr4
    mov     #0x58, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr5, fr4
    mov     #0x4c, r0
    fmov.s  @(r0,r8), fr0
    fmac    fr0, fr9, fr4
    mov     #4, r0
    fmov.s  fr2, @(r0,r9)
    fmov    fr4, fr0
    fneg    fr0
    fmac    fr0, fr7, fr1
    fadd    fr8, fr1
    mov     #8, r0
    fmov.s  fr1, @(r0,r9)
    ! mash += f
    mov     r13, r1
    fmov.s  @r1, fr4
    fadd    fr4, fr3
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  @r1, fr3
    fadd    fr3, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  @r1, fr2
    bra     LmashDirty
    fadd    fr2, fr1
    .align 2
Lmash_minus_ten:    .float -10.0
Lmash_ten:          .float 10.0
Lmash_expand:       .long _ExpandVector3

LmashRigid:
    ! rigid vertices go through the frame's matrix
    mov     r9, r1
    mov     r13, r2
    fmov.s  @r1+, fr1
    fneg    fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1+, fr1
    fneg    fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1, fr1
    fneg    fr1
    fmov.s  fr1, @r2
    mov     r9, r1
    mov     r12, r2
    mov     r15, r3
    add     #12, r3             ! b = vertex + offset
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1, fr1
    fmov.s  @r2, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r3
    mov     r15, r4
    add     #24, r4
    mov     r15, r5
    add     #12, r5
    mov.l   Lmash_apply, r1
    jsr     @r1
    mov     r10, r6
    mov     r15, r1             ! vertex = out - offset
    add     #24, r1
    mov     r12, r2
    mov     r9, r3
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr2
    fsub    fr2, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1+, fr3
    fmov.s  @r2+, fr2
    fsub    fr2, fr3
    fmov.s  fr3, @r3
    add     #4, r3
    fmov.s  @r1, fr3
    fmov.s  @r2, fr2
    fsub    fr2, fr3
    fmov.s  fr3, @r3
    mov     r13, r1             ! mash += vertex
    fmov.s  @r1, fr2
    fadd    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    mov     r9, r2
    add     #4, r2
    fmov.s  @r2+, fr2
    fmov.s  @r1, fr1
    fadd    fr2, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fmov.s  @r2, fr2
    fadd    fr2, fr1

LmashDirty:                     ! fr1 into the mash's z
    fmov.s  fr1, @r1
    mov     #1, r1
    mov.l   r1, @(8,r15)
LmashStep:
    mov.l   @r15, r1
    mov.w   @(16,r1), r0
    add     #1, r11
    add     #10, r14
    extu.w  r0, r1
    cmp/gt  r11, r1
    bf/s    LmashDone
    add     #12, r13
    bra     LmashVertex
    nop

LmashDone:
    mov.l   @(8,r15), r1
    tst     r1, r1
    bt      LmashOut
    mov.l   @r15, r4
    mov     r4, r2
    add     #32, r2
    mov.w   @r2, r0
    tst     #32, r0
    bt      7f
    mov.l   @(40,r4), r3
    tst     r3, r3
    bt      7f
    mov     #1, r1
    bra     8f
    mov.l   r1, @r3
7:  mov.l   Lmash_jit, r3
    mov.l   r3, @(36,r4)
    or      #32, r0
    mov.w   r0, @r2
8:  mov     r15, r5
    mov.l   Lmash_pipe, r1
    jsr     @r1
    add     #36, r5
LmashOut:
    mov.w   Lmash_frame2, r1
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
Lmash_frame2:       .word 36 + 12288
    .align 2
Lmash_apply:        .long _BrMatrix34ApplyP
Lmash_jit:          .long _JitModelUpdate
Lmash_pipe:         .long _AddModelMashToPipingSession
Lmash_text:         .asciz "My Lord! There's a lot of vertices on that model."
    .align 2
#endif

#ifdef C2_ASM_FUN_00434320
! int FUN_00434320(br_actor* pActor /* r4 */, int pArg2): swing a loose flap.
! r8 actor, r9 flap, r10 vertex, r11 detail flags, r12 end of vertices / model,
! r13 hinge vertex, r14 &actor matrix; fr12 hinge y, fr13 z, fr14 x, fr15 zero.
! Frame: 0 edge1, 12 edge2, 24 rotation axis, 36 local angle, 40 min, 44 max.

! fr5 = edge2 . hinge, with edge2 left in fr3 (x), fr1 (y), fr2 (z)
.macro HINGE_DOT
    fmov    fr1, fr5
    fmul    fr12, fr5
    fmov    fr3, fr0
    fmac    fr0, fr14, fr5
    fmov    fr2, fr0
    fmac    fr0, fr13, fr5
.endm
! r0 = (tU16)(int)(atan2(edge2 . axis, fr5) * k)
.macro HINGE_ANGLE pool
    mov     r15, r1
    add     #24, r1
    fmov.s  @r1+, fr6           ! axis x
    fmov.s  @r1+, fr4           ! axis y
    fmov.s  @r1, fr7            ! axis z
    fmul    fr1, fr4
    fmov    fr3, fr0
    fmac    fr0, fr6, fr4
    fmov    fr2, fr0
    fmac    fr0, fr7, fr4
    mov.l   Lflapa_atan2\@, r0
    jsr     @r0
    nop
    mova    Lflapa_scale\@, r0
    fmov.s  @r0, fr1
    fmul    fr1, fr0
    ftrc    fr0, fpul
    sts     fpul, r0
    bra     93f
    extu.w  r0, r0
    .align 2
Lflapa_atan2\@: .long _atan2
Lflapa_scale\@: .long 0x4622f983
93:
.endm
! \reg = &parent model vertices[flap u16 at \offset]
.macro PARENT_VERTEX offset, reg
    mov.l   @(12,r8), r1
    add     #64, r1
    mov.l   @(32,r1), r1        ! parent->user
    mov.l   @r1, r1             ! its model
    mov.w   @(\offset,r9), r0
    extu.w  r0, r0
    mov     #28, \reg
    mul.l   \reg, r0
    sts     macl, r0
    mov.l   @(8,r1), \reg
    add     r0, \reg
.endm

    .align 2
    .globl _FUN_00434320
    .type _FUN_00434320, @function
_FUN_00434320:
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
    add     #-48, r15
    mov     r4, r8
    mov     r4, r1
    add     #64, r1
    mov.l   @(32,r1), r1        ! user
    tst     r1, r1
    bt      9f
    mov.l   @(8,r1), r2         ! crush data
    tst     r2, r2
    bt      9f
    mov.l   @(48,r2), r9        ! flap
    tst     r9, r9
    bt      9f
    mov     r9, r2
    add     #32, r2
    mov.b   @r2, r2
    tst     r2, r2
    bf      9f
    mov.b   @r9, r2
    tst     r2, r2
    bt      9f
    mov     r9, r0
    add     #16, r0
    mov.b   @(5,r0), r0
    tst     r0, r0
    bt      9f
    mov.l   @r1, r12            ! model
    tst     r12, r12
    bt      9f
    mov.l   @(40,r12), r1
    tst     r1, r1
    bt      9f
    mov.l   @(4,r1), r11        ! detail vertices
    tst     r11, r11
    bf      1f
9:  bra     LflapaOut
    nop
1:  mov.l   @(8,r12), r10       ! vertices
    mov     #28, r2
    mov.w   @(10,r9), r0
    extu.w  r0, r0
    mul.l   r2, r0
    sts     macl, r13
    add     r10, r13            ! hinge vertex
    ! edge1 = unit(v[hinge1] - hinge)
    mov.w   @(14,r9), r0
    extu.w  r0, r0
    mul.l   r2, r0
    sts     macl, r1
    add     r10, r1
    mov     r13, r3
    fmov.s  @r1+, fr8
    fmov.s  @r3+, fr0
    fsub    fr0, fr8
    fmov.s  @r1+, fr3
    fmov.s  @r3+, fr0
    fsub    fr0, fr3
    fmov.s  @r1, fr4
    fmov.s  @r3, fr0
    fsub    fr0, fr4
    fmov    fr3, fr1
    fmul    fr3, fr1
    fmov    fr8, fr0
    fmac    fr0, fr8, fr1
    fmov    fr4, fr0
    fmac    fr0, fr4, fr1
    fsqrt   fr1
    mov.l   LflapaEpsilon, r1
    fmov.s  @r1, fr5
    fcmp/gt fr5, fr1
    bf      2f
    mov.l   LflapaUnit, r1
    fmov.s  @r1, fr0
    fdiv    fr1, fr0
    fmul    fr0, fr8
    fmul    fr0, fr3
    fmul    fr4, fr0
    bra     3f
    fmov    fr0, fr4
2:  fldi1   fr8
    fldi0   fr3
    fldi0   fr4
3:  mov     r15, r1
    fmov.s  fr8, @r1
    add     #4, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr4, @r1
    ! edge2 = unit(v[hinge2] - hinge), in fr6, fr12, fr1
    mov.w   @(16,r9), r0
    extu.w  r0, r0
    mul.l   r2, r0
    sts     macl, r1
    add     r10, r1
    mov     r13, r3
    fmov.s  @r1+, fr6
    fmov.s  @r3+, fr0
    fsub    fr0, fr6
    fmov.s  @r1+, fr12
    fmov.s  @r3+, fr0
    fsub    fr0, fr12
    fmov.s  @r1, fr7
    fmov.s  @r3, fr0
    fsub    fr0, fr7
    fmov    fr12, fr2
    fmul    fr12, fr2
    fmov    fr6, fr0
    fmac    fr0, fr6, fr2
    fmov    fr7, fr0
    fmac    fr0, fr7, fr2
    fsqrt   fr2
    fcmp/gt fr5, fr2
    bf      4f
    mov.l   LflapaUnit, r1
    fmov.s  @r1, fr1
    fdiv    fr2, fr1
    fmul    fr1, fr6
    fmul    fr1, fr12
    bra     5f
    fmul    fr7, fr1
4:  fldi1   fr6
    fldi0   fr12
    fldi0   fr1
5:  ! axis = unit(edge1 x edge2), in fr11, fr10, fr9
    fmov    fr6, fr10
    fmul    fr4, fr10
    fmov    fr6, fr9
    fmul    fr3, fr9
    fmov    fr6, fr2
    fmul    fr8, fr2
    fmov    fr4, fr11
    fmul    fr12, fr11
    fmov    fr3, fr0
    fneg    fr9
    fneg    fr11
    fmac    fr0, fr1, fr11
    fmov    fr8, fr0
    fneg    fr0
    fmac    fr0, fr1, fr10
    fmov    fr8, fr0
    fmac    fr0, fr12, fr9
    fmov    fr11, fr0
    fmov    fr10, fr7
    fmul    fr10, fr7
    fmac    fr0, fr11, fr7
    fmov    fr9, fr0
    fmac    fr0, fr9, fr7
    fsqrt   fr7
    fcmp/gt fr5, fr7
    bf      6f
    mov.l   LflapaUnit, r1
    fmov.s  @r1, fr0
    fdiv    fr7, fr0
    fmul    fr0, fr11
    fmul    fr0, fr10
    bra     7f
    fmul    fr0, fr9
6:  fldi1   fr11
    fldi0   fr10
    fldi0   fr9
7:  mov     r15, r1
    add     #24, r1
    fmov.s  fr11, @r1
    add     #4, r1
    fmov.s  fr10, @r1
    add     #4, r1
    fmov.s  fr9, @r1
    ! hinge = unit(edge2 - edge1 * (edge1 . edge2))
    fmov    fr3, fr0
    fmac    fr0, fr12, fr2
    fmov    fr4, fr0
    fmac    fr0, fr1, fr2
    fmov    fr2, fr0
    fneg    fr0
    fmac    fr0, fr3, fr12
    fmac    fr0, fr8, fr6
    fmac    fr0, fr4, fr1
    fmov    fr12, fr2
    fmul    fr12, fr2
    fmov    fr6, fr0
    fmac    fr0, fr6, fr2
    fmov    fr1, fr0
    fmac    fr0, fr1, fr2
    fsqrt   fr2
    fcmp/gt fr5, fr2
    bf      1f
    mov.l   LflapaUnit, r1
    fmov.s  @r1, fr13
    fdiv    fr2, fr13
    fmov    fr6, fr14
    fmul    fr13, fr14
    fmul    fr13, fr12
    bra     2f
    fmul    fr1, fr13
1:  fldi1   fr14
    fldi0   fr12
    fldi0   fr13
2:  mov     r8, r14
    add     #44, r14
    PARENT_VERTEX 18, r5
    mov     r14, r6
    mov     r15, r4
    mov.l   LflapaInverse, r1
    jsr     @r1
    add     #12, r4
    mov     r15, r1
    add     #12, r1
    mov     r13, r3
    fmov.s  @r1, fr3
    fmov.s  @r3+, fr0
    fsub    fr0, fr3
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fmov.s  @r3+, fr0
    fsub    fr0, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr2
    fmov.s  @r3, fr0
    fsub    fr0, fr2
    fmov.s  fr2, @r1
    HINGE_DOT
    mov.l   LflapaZero, r1
    fmov.s  @r1, fr15
    fcmp/eq fr5, fr15
    bt/s    3f
    mov     #0, r0
    HINGE_ANGLE
3:  mov.l   r0, @(36,r15)       ! local angle
    mov.w   LflapaStart, r0
    mov.l   r0, @(44,r15)       ! max
    mov.l   LflapaStartMin, r0
    mov.l   r0, @(40,r15)       ! min
    mov.w   @(16,r12), r0
    extu.w  r0, r0
    tst     r0, r0
    bt      LflapaApply
    mov     #28, r1
    mul.l   r1, r0
    sts     macl, r12
    add     r10, r12
    bra     LflapaVertex
    add     #6, r11

    .align 2
LflapaEpsilon:  .long _gFLOAT_00589a5c
LflapaUnit:     .long _gDOUBLE_00589a60
LflapaInverse:  .long _DrMatrix34ApplyLPInverse
LflapaZero:     .long _gCrushZero
LflapaStartMin: .long 0x0000c004
LflapaStart:    .word 0x3ffc

LflapaVertex:
    mov.b   @r11, r0
    tst     #2, r0
    bt      LflapaNext
    mov     r10, r1
    mov     r13, r3
    mov     r15, r2
    add     #12, r2
    fmov.s  @r1+, fr3
    fmov.s  @r3+, fr0
    fsub    fr0, fr3
    fmov.s  fr3, @r2
    add     #4, r2
    fmov.s  @r1+, fr1
    fmov.s  @r3+, fr0
    fsub    fr0, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1, fr2
    fmov.s  @r3, fr0
    fsub    fr0, fr2
    fmov.s  fr2, @r2
    HINGE_DOT
    fcmp/eq fr5, fr15
    bt      LflapaNext
    HINGE_ANGLE
    mov.w   LflapaSpan, r2      ! 0x7ff7
    mov.l   @(40,r15), r1
    mov     r0, r3
    sub     r1, r3
    extu.w  r3, r3
    cmp/hi  r2, r3
    bt      1f
    mov.l   r0, @(40,r15)
1:  mov.l   @(44,r15), r1
    sub     r0, r1
    extu.w  r1, r1
    cmp/hi  r2, r1
    bt      LflapaNext
    mov.l   r0, @(44,r15)
LflapaNext:
    add     #28, r10
    cmp/eq  r12, r10
    bf/s    LflapaVertex
    add     #10, r11

LflapaApply:
    mov.w   @(4,r9), r0
    extu.w  r0, r3              ! current angle
    mov.l   @(36,r15), r2
    add     r3, r2
    mov     r2, r6
    mov.l   @(44,r15), r1
    sub     r1, r6
    extu.w  r6, r6              ! new min
    mov.w   LflapaStart2, r7
    add     r2, r7
    mov.l   @(40,r15), r1
    sub     r1, r7
    extu.w  r7, r7              ! new max
    mov     r6, r0
    mov.w   r0, @(2,r9)
    mov     r7, r0
    mov.w   r0, @(6,r9)
    mov     r7, r0
    sub     r6, r0
    extu.w  r0, r0
    mov.w   r0, @(8,r9)
    mov     r3, r1
    sub     r6, r1
    extu.w  r1, r1
    cmp/hi  r0, r1
    bf      3f
    mov     r3, r1
    sub     r7, r1
    extu.w  r1, r1
    mov.w   LflapaSpan, r2
    cmp/hi  r2, r1
    bt      1f
    sub     r3, r7
    extu.w  r7, r5
    mov.l   LflapaPipe, r1
    jsr     @r1
    mov     r8, r4
    mov.w   @(6,r9), r0
    bra     2f
    nop
1:  sub     r3, r6
    extu.w  r6, r5
    mov.l   LflapaPipe, r1
    jsr     @r1
    mov     r8, r4
    mov.w   @(2,r9), r0
2:  mov.w   r0, @(4,r9)
3:  mov     r13, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    fneg    fr4
    fneg    fr5
    fneg    fr6
    mov.l   LflapaTranslate, r1
    jsr     @r1
    mov     r14, r4
    mov.w   @(4,r9), r0
    extu.w  r0, r5
    mov     r15, r6
    mov.l   LflapaRotate, r1
    jsr     @r1
    mov     r14, r4
    PARENT_VERTEX 12, r2
    fmov.s  @r2+, fr4
    fmov.s  @r2+, fr5
    fmov.s  @r2, fr6
    mov.l   LflapaPost, r1
    jsr     @r1
    mov     r14, r4
LflapaOut:
    add     #48, r15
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
    mov     #0, r0
    rts
    mov.l   @r15+, r8

LflapaSpan:   .word 0x7ff7
LflapaStart2: .word 0x3ffc
    .align 2
LflapaPipe:      .long _PipeSingleFlap
LflapaTranslate: .long _BrMatrix34Translate
LflapaRotate:    .long _BrMatrix34PostRotate
LflapaPost:      .long _BrMatrix34PostTranslate
    .size _FUN_00434320, . - _FUN_00434320
#endif

#ifdef C2_ASM_DamageCarInDirection
! void DamageCarInDirection(tCar_spec* car, float* position, float* impulse, int with_car)
! r8 condition, r9 effect, r10 effect index, r11 clause, r12 car, r13 clause index,
! r14 &damage_programs[location] - 0x6bc; fr12 strength, fr13 damage, fr14 fr15
! normalised x y.  Frame: 0 normalised z, 4 location.
.macro DCD_FLOAT reg, label
    mova    \label, r0
    fmov.s  @r0, \reg
.endm
.text
.align 2
.globl _DamageCarInDirection
.type _DamageCarInDirection, @function
_DamageCarInDirection:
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
    add     #-8, r15
    mov     r4, r12
    mov     r6, r1
    add     #4, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1, fr1
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov.s  @r6, fr0
    fmov    fr1, fr12
    fmac    fr0, fr0, fr12
    fsqrt   fr12
    fldi0   fr1
    fcmp/eq fr1, fr12
    bf      1f
    tst     r7, r7
    bf      1f
    bra     LdcdReturn
    nop
1:  mov.l   @(8,r12), r1
    add     #36, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr8
    fmov.s  @r1, fr9
    fmov.s  @r5+, fr10
    fmov.s  @r5+, fr15
    fmov.s  @r5, fr13
    fmov    fr7, fr11
    fsub    fr10, fr11
    fsub    fr4, fr10
    fmov    fr8, fr1
    fsub    fr15, fr1
    fsub    fr5, fr15
    fmov    fr9, fr2
    fsub    fr13, fr2
    fsub    fr6, fr13
    mov.w   Ldcd_softness, r0
    fmov.s  @(r0,r12), fr0
    fmul    fr0, fr12
    DCD_FLOAT fr0, Ldcd_scale
    fmul    fr0, fr12
    ! nearest face on each axis: fr3 x, fr0 y, fr14 z
    fcmp/gt fr11, fr10
    bt      2f
    fcmp/eq fr11, fr10
2:  bf/s    3f
    fmov    fr10, fr3
    fmov    fr11, fr3
3:  fcmp/gt fr1, fr15
    bt      4f
    fcmp/eq fr1, fr15
4:  bf/s    5f
    fmov    fr15, fr0
    fmov    fr1, fr0
5:  fcmp/gt fr13, fr2
    bf/s    6f
    fmov    fr2, fr14
    fmov    fr13, fr14
6:  fcmp/gt fr3, fr14
    bt      LdcdNotEnd
    fcmp/gt fr0, fr14
    bt      LdcdNotEnd
    ! back or front
    fcmp/gt fr2, fr13
    bt      7f
    fcmp/eq fr2, fr13
7:  movt    r1
    add     #4, r1
    fsub    fr4, fr7
    fsub    fr5, fr8
    fmov.s  fr10, @r15
    fmov    fr10, fr14
    fdiv    fr7, fr14
    bra     LdcdPlaced
    fdiv    fr8, fr15
LdcdNotEnd:
    fcmp/gt fr0, fr3
    bt      LdcdFlat
    fcmp/gt fr14, fr3
    bt      LdcdFlat
    ! right or left
    fcmp/gt fr11, fr10
    bt      8f
    fcmp/eq fr11, fr10
8:  movt    r1
    add     #2, r1
    fsub    fr5, fr8
    fmov    fr0, fr14
    fdiv    fr8, fr15
    fsub    fr6, fr9
    fdiv    fr9, fr13
    bra     LdcdPlaced
    fmov.s  fr13, @r15
LdcdFlat:
    ! bottom or top
    fcmp/gt fr15, fr1
    movt    r1
    fsub    fr4, fr7
    fmov    fr10, fr14
    fdiv    fr7, fr14
    fsub    fr6, fr9
    fdiv    fr9, fr13
    fmov.s  fr13, @r15
LdcdPlaced:
    mov.l   r1, @(4,r15)
    tst     r7, r7
    bt      1f
    mov.w   Ldcd_location, r0
    mov.l   @(r0,r12), r2
    mov     r2, r0
    cmp/eq  #7, r0
    bf      1f
    mov.w   Ldcd_location, r0
    mov.l   r1, @(r0,r12)
    mov.w   Ldcd_impact, r2
    add     r12, r2
    fmov.s  fr14, @r2
    add     #4, r2
    fmov.s  fr15, @r2
    add     #4, r2
    fmov.s  @r15, fr0
    fmov.s  fr0, @r2
1:  fldi0   fr0
    fcmp/eq fr0, fr12
    bt      2f
    mov.w   Ldcd_invulnerable, r0
    mov.l   @(r0,r12), r2
    tst     r2, r2
    bt      3f
2:  bra     LdcdReturn
    nop
3:  tst     r7, r7
    bf      4f
    mov     r1, r0
    cmp/eq  #1, r0
    bf      4f
    DCD_FLOAT fr0, Ldcd_bottom
    fmul    fr0, fr12
4:  mov     r1, r14
    shll2   r14
    add     r14, r14
    add     r12, r14
    mov     #0, r13
    bra     LdcdNextClause
    nop
.align 2
Ldcd_scale:        .long 0x3fb6db6e
Ldcd_bottom:       .long 0x3f000000
Ldcd_softness:     .word 0x18d0
Ldcd_location:     .word 0x6f4
Ldcd_impact:       .word 0x13d8
Ldcd_invulnerable: .word 0x1b8
.align 2
LdcdClause:
    mov.w   Ldcd_clauses, r0
    mov.l   @(r0,r14), r11
    mov     r13, r1
    mov     #6, r2
    shld    r2, r1
    add     r1, r11
    ! every condition has to hold
    mov.l   @(28,r11), r3
    cmp/pl  r3
    bf      LdcdEffects
    mov     #0, r2
    mov     r11, r8
LdcdCondition:
    mov.l   @r8, r0
    tst     r0, r0
    bf      1f
    bra     3f
    fmov    fr14, fr1
1:  cmp/eq  #1, r0
    bf      2f
    bra     3f
    fmov    fr15, fr1
2:  cmp/eq  #2, r0
    bf      LdcdSkip
    fmov.s  @r15, fr1
3:  mov     r8, r1
    add     #8, r1
    fmov.s  @r1, fr2
    mov.l   @(4,r8), r0
    tst     r0, r0
    bf      4f
    bra     5f
    fcmp/gt fr1, fr2
4:  cmp/eq  #1, r0
    bf      LdcdSkip
    fcmp/gt fr2, fr1
5:  bf      LdcdNext
LdcdSkip:
    add     #1, r2
    cmp/ge  r3, r2
    bf/s    LdcdCondition
    add     #12, r8
LdcdEffects:
    mov.l   @(24,r11), r1
    cmp/pl  r1
    bf      LdcdNext
    mov     r11, r9
    add     #32, r9
    mov     #0, r10
LdcdEffect:
    mov     r9, r1
    add     #4, r1
    fmov.s  @r1, fr13
    fmul    fr12, fr13
    mov.l   @(12,r12), r1
    mov     #6, r2
    cmp/hi  r2, r1
    bt      LdcdHuman
    ! computer driven: the damage grows with the races played
    DCD_FLOAT fr1, Ldcd_ten
    fmul    fr1, fr13
    mov.l   Ldcd_race, r1
    mov.l   @r1, r1
    lds     r1, fpul
    float   fpul, fr1
    mov.l   Ldcd_races, r1
    mov.l   @r1, r1
    lds     r1, fpul
    float   fpul, fr2
    fdiv    fr2, fr1
    fldi1   fr0
    fsub    fr1, fr0
    DCD_FLOAT fr1, Ldcd_ninety_nine
    fmul    fr1, fr0
    DCD_FLOAT fr2, Ldcd_twentieth
    fldi1   fr1
    fmac    fr0, fr2, fr1
    bra     LdcdDo
    fmul    fr13, fr1
LdcdHuman:
    mov.l   Ldcd_net, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      1f
    DCD_FLOAT fr1, Ldcd_fifteen
    fmul    fr1, fr13
    bra     LdcdDo
    fmov    fr13, fr1
1:  DCD_FLOAT fr1, Ldcd_chance
    fmul    fr13, fr1
    ftrc    fr1, fpul
    mov.l   Ldcd_percentage, r1
    jsr     @r1
    sts     fpul, r4
    tst     r0, r0
    bt      LdcdDone
    DCD_FLOAT fr1, Ldcd_thirty
    fmul    fr1, fr13
    fmov    fr13, fr1
LdcdDo:
    ftrc    fr1, fpul
    mov.l   @r9, r5
    sts     fpul, r6
    mov.l   Ldcd_do_damage, r1
    jsr     @r1
    mov     r12, r4
LdcdDone:
    mov.l   @(24,r11), r1
    add     #1, r10
    cmp/gt  r10, r1
    bt/s    LdcdEffect
    add     #8, r9
LdcdNext:
    add     #1, r13
LdcdNextClause:
    mov.w   Ldcd_count, r0
    mov.l   @(r0,r14), r1
    cmp/gt  r13, r1
    bf      1f
    bra     LdcdClause
    nop
1:  mov.l   @(12,r12), r0
    cmp/eq  #8, r0
    bt      2f
    bra     LdcdReturn
    nop
    ! shake the screen: the driver is us
2:  mov.l   @(4,r15), r0
    cmp/eq  #2, r0
    bf      3f
    bra     LdcdLeft
    nop
3:  cmp/eq  #3, r0
    bf      4f
    bra     LdcdRight
    nop
4:  cmp/eq  #4, r0
    bf      5f
    bra     LdcdFront
    nop
5:  cmp/eq  #5, r0
    bf      LdcdTop
    bra     LdcdBack
    nop
.align 2
Ldcd_ten:         .long 0x41200000
Ldcd_ninety_nine: .long 0x42c60000
Ldcd_twentieth:   .long 0x3d4ccccd
Ldcd_fifteen:     .long 0x41700000
Ldcd_chance:      .long 0x44bb8000
Ldcd_thirty:      .long 0x41f00000
Ldcd_race:        .long _gCurrent_race
Ldcd_races:       .long _gNumber_of_races
Ldcd_net:         .long _gNet_mode
Ldcd_percentage:  .long _PercentageChance
Ldcd_do_damage:   .long _DoDamage
Ldcd_clauses:     .word 0x6fc
Ldcd_count:       .word 0x6f8
.align 2
! FRandomBetween(strength * a, strength * b), a in fr4 and b in fr5
.macro DCD_RANDOM a, b
    DCD_FLOAT fr1, \b
    fmov    fr12, fr5
    fmul    fr1, fr5
    DCD_FLOAT fr1, \a
    fmov    fr12, fr4
    jsr     @r8
    fmul    fr1, fr4
.endm
! FRandomBetween(a / strength, b / strength)
.macro DCD_RANDOM_OVER a, b
    DCD_FLOAT fr5, \b
    DCD_FLOAT fr4, \a
    fdiv    fr12, fr5
    jsr     @r8
    fdiv    fr12, fr4
.endm
LdcdTop:
    mov.l   Ldcd_random, r8
    DCD_RANDOM Ldcd_5, Ldcd_20
    fmov    fr0, fr14
    DCD_RANDOM Ldcd_30, Ldcd_60
    fmov    fr0, fr15
    ! 1 / strength and 5 / strength
    fldi1   fr4
    DCD_FLOAT fr5, Ldcd_5
    fdiv    fr12, fr5
    jsr     @r8
    fdiv    fr12, fr4
    bra     LdcdWobble
    nop
LdcdLeft:
    mov.l   Ldcd_random, r8
    DCD_RANDOM Ldcd_50, Ldcd_100
    fmov    fr0, fr14
    DCD_RANDOM Ldcd_5, Ldcd_20
    fmov    fr0, fr15
    DCD_RANDOM_OVER Ldcd_4, Ldcd_7
    bra     LdcdWobble
    nop
LdcdRight:
    mov.l   Ldcd_random, r8
    DCD_RANDOM Ldcd_50, Ldcd_100
    fmov    fr0, fr14
    DCD_RANDOM Ldcd_5, Ldcd_20
    fmov    fr0, fr15
    DCD_RANDOM_OVER Ldcd_4, Ldcd_7
    bra     LdcdWobble
    fneg    fr14
LdcdFront:
    mov.l   Ldcd_random, r8
    DCD_RANDOM Ldcd_5, Ldcd_20
    fmov    fr0, fr14
    DCD_RANDOM Ldcd_50, Ldcd_150
    fmov    fr0, fr15
    DCD_RANDOM_OVER Ldcd_7, Ldcd_25
    bra     LdcdWobble
    nop
LdcdBack:
    mov.l   Ldcd_random, r8
    DCD_RANDOM Ldcd_5, Ldcd_20
    fmov    fr0, fr14
    DCD_RANDOM Ldcd_minus_50, Ldcd_150
    fmov    fr0, fr15
    DCD_RANDOM_OVER Ldcd_7, Ldcd_25
LdcdWobble:
    fmov    fr15, fr5
    fmov    fr0, fr6
    fmov    fr14, fr4
    mov.l   Ldcd_wobble, r1
    add     #8, r15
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
    jmp     @r1
    mov.l   @r15+, r8
.align 2
Ldcd_random:   .long _FRandomBetween
Ldcd_wobble:   .long _NewScreenWobble
Ldcd_4:        .long 0x40800000
Ldcd_5:        .long 0x40a00000
Ldcd_7:        .long 0x40e00000
Ldcd_20:       .long 0x41a00000
Ldcd_25:       .long 0x41c80000
Ldcd_30:       .long 0x41f00000
Ldcd_50:       .long 0x42480000
Ldcd_minus_50: .long 0xc2480000
Ldcd_60:       .long 0x42700000
Ldcd_100:      .long 0x42c80000
Ldcd_150:      .long 0x43160000
LdcdReturn:
    add     #8, r15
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
.size _DamageCarInDirection, . - _DamageCarInDirection
#endif
