! SH4 view volume test of a bounding box (Dreamcast BRender driver).
! C reference: DCFrustumTest in commonrend/onscreen.c
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

#ifdef C2_ASM_DCFrustumTest
! int DCFrustumTest(const br_matrix4* m,        r4
!                   const br_bounds3_f* bounds)  r5  (min[3], max[3])
! Returns 0 (outside), 1 (crosses a plane) or 2 (inside). With gDCSizeCull > 0,
! a box whose projection is under that many pixels (half size) counts as outside.
!
! fr7-fr9 min, fr10-fr15 max / plane: fr4 W, fr5 highest and fr6 lowest value
! of the plane equation over the box.

! One axis of the plane (sign op, column offset \col): the equation coefficient
! times both ends of the box, added to the lowest and highest sums.
    .macro  AXIS op, col, row, min, max, first
    mov     #(\row * 16 + 12), r0
    fmov.s  @(r0,r4), fr0
    mov     #(\row * 16 + \col), r0
    fmov.s  @(r0,r4), fr1
    \op    fr1, fr0
    fmov    fr0, fr1
    fmul    \min, fr0
    fmul    \max, fr1
    fcmp/gt fr1, fr0            ! T: fr0 > fr1
    bf      8f
    flds    fr0, fpul
    fmov    fr1, fr0
    fsts    fpul, fr1
8:
    .if \first
    fmov    fr0, fr6
    fmov    fr1, fr5
    .else
    fadd    fr0, fr6
    fadd    fr1, fr5
    .endif
    .endm

    .macro  PLANE op, col
    AXIS    \op, \col, 0, fr7, fr10, 1
    AXIS    \op, \col, 1, fr8, fr11, 0
    AXIS    \op, \col, 2, fr9, fr12, 0
    mov     #60, r0
    fmov.s  @(r0,r4), fr4
    mov     #(48 + \col), r0
    fmov.s  @(r0,r4), fr1
    \op    fr1, fr4
    fneg    fr4
    fcmp/gt fr5, fr4            ! T: even the highest is outside
    bf      7f
    bra     .Lreject
    nop
7:  fcmp/gt fr6, fr4            ! T: part of the box is outside
    bf      6f
    mov     #1, r2
6:
    .endm

! |column \col| . D, in pixels; goes to .Lkept unless it is under the limit.
    .macro  EXTENT col, half
    mov     #\col, r0
    fmov.s  @(r0,r4), fr0
    fabs    fr0
    fmul    fr7, fr0
    fmov    fr0, fr4
    mov     #(16 + \col), r0
    fmov.s  @(r0,r4), fr0
    fabs    fr0
    fmac    fr0, fr8, fr4
    mov     #(32 + \col), r0
    fmov.s  @(r0,r4), fr0
    fabs    fr0
    fmac    fr0, fr9, fr4
    mova    \half, r0
    fmov.s  @r0, fr0
    fmul    fr0, fr4
    fcmp/gt fr4, fr5            ! T: under the limit
    bf      .Lkept
    .endm

    .align 2
    .globl _DCFrustumTest
    .type _DCFrustumTest, @function
_DCFrustumTest:
    fmov.s  fr12, @-r15         ! fr12-fr15 are callee-saved
    fmov.s  @r5+, fr7
    fmov.s  @r5+, fr8
    fmov.s  @r5+, fr9
    fmov.s  @r5+, fr10
    fmov.s  @r5+, fr11
    fmov.s  @r5, fr12
    mov     #2, r2
    PLANE   fadd, 0             ! left
    PLANE   fsub, 0             ! right
    PLANE   fadd, 4             ! bottom
    PLANE   fsub, 4             ! top
    PLANE   fadd, 8             ! yon
    PLANE   fsub, 8             ! hither

    mov.l   .Lsize, r1
    fmov.s  @r1, fr6            ! gDCSizeCull
    fldi0   fr0
    fcmp/gt fr0, fr6
    bf      .Lkept
! S = min + max and D = max - min (twice the centre and the half size), so
! extent / w below is half size over centre depth.
    fmov    fr10, fr0
    fsub    fr7, fr0
    fadd    fr7, fr10
    fmov    fr0, fr7            ! fr10 Sx, fr7 Dx
    fmov    fr11, fr0
    fsub    fr8, fr0
    fadd    fr8, fr11
    fmov    fr0, fr8            ! fr11 Sy, fr8 Dy
    fmov    fr12, fr0
    fsub    fr9, fr0
    fadd    fr9, fr12
    fmov    fr0, fr9            ! fr12 Sz, fr9 Dz
    mov     #60, r0
    fmov.s  @(r0,r4), fr5
    fadd    fr5, fr5            ! 2 * m33
    mov     #12, r0
    fmov.s  @(r0,r4), fr0
    fmac    fr0, fr10, fr5
    mov     #28, r0
    fmov.s  @(r0,r4), fr0
    fmac    fr0, fr11, fr5
    mov     #44, r0
    fmov.s  @(r0,r4), fr0
    fmac    fr0, fr12, fr5      ! fr5: twice the centre's w
    fldi0   fr0
    fcmp/gt fr0, fr5
    bf      .Lkept              ! centre behind the eye
    fmul    fr6, fr5            ! the limit

    EXTENT  0, .Lhalf_width
    EXTENT  4, .Lhalf_height
    bra     .Lreject
    nop
.Lkept:
    fmov.s  @r15+, fr12
    rts
    mov     r2, r0              ! (delay slot)
.Lreject:
    fmov.s  @r15+, fr12
    rts
    mov     #0, r0              ! (delay slot)
    .align 2
.Lsize:
    .long   _gDCSizeCull
.Lhalf_width:
    .float  320.0
.Lhalf_height:
    .float  240.0
    .size _DCFrustumTest, .-_DCFrustumTest
#endif
