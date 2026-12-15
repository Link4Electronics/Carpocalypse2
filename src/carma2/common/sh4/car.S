! Car control and set-up (Dreamcast). C reference: ../car.c. Same operations,
! in the same order, as that C compiled; the offsets are asserted there.
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

! collision_info +8; its M +4, v +104, omega.v[1] +120.
! tCar_spec: curvature 0x1254, maxcurve 0x1258, turn_speed 0x125c,
! acc_force 0x12b8, keys 0x12d0 (left 0x10000, right 0x20000, acc 0x40000,
! dec 0x80000).

! fr0 = (dt / 0.04) * (0.05 / (5 + |v|)); clobbers r0, r5, fr2, fr5, fr6
.macro SPEED_TERM pool
    mov.l   @(8,r4), r5
    add     #104, r5
    fmov.s  @r5+, fr0
    fmov.s  @r5+, fr2
    fmul    fr2, fr2
    fmac    fr0, fr0, fr2
    fmov.s  @r5, fr0
    fmac    fr0, fr0, fr2
    fsqrt   fr2
    mova    \pool, r0
    fmov.s  @r0+, fr6           ! 5
    fadd    fr6, fr2
    fmov.s  @r0+, fr0           ! 0.05
    fdiv    fr2, fr0
    fmov.s  @r0, fr2            ! 0.04
    fmov    fr4, fr5
    fdiv    fr2, fr5
    fmul    fr5, fr0
.endm

! fr0 = dt * 0.01 / 0.04; r0 left at the next constants (0.5, 3.0)
.macro FIXED_TERM pool
    mova    \pool, r0
    fmov.s  @r0+, fr2           ! 0.01
    fmov    fr4, fr0
    fmul    fr2, fr0
    fmov.s  @r0+, fr2           ! 0.04
    fdiv    fr2, fr0
.endm

! entry for both: r1 &turn_speed, r7 &curvature, r3 keys >> 16,
! fr1 turn_speed, fr3 curvature, fr7 0
.macro CONTROL_ENTRY turn=LcarOfsTurn, keys=LcarOfsKeys
    mov.w   \turn, r1
    mov.w   \keys, r2
    add     r4, r1
    add     r4, r2
    mov.l   @r2, r3
    mov     r1, r7
    add     #-8, r7
    fmov.s  @r1, fr1
    fmov.s  @r7, fr3
    shlr16  r3
    fldi0   fr7
.endm

! curvature += turn_speed, clamped to +-maxcurve
.macro CONTROL_EXIT
    fmov.s  fr1, @r1
    fadd    fr1, fr3
    add     #-4, r1
    fmov.s  @r1, fr2            ! maxcurve
    fcmp/gt fr2, fr3
    bf      8f
    fmov    fr2, fr3
8:  fneg    fr2
    fcmp/gt fr3, fr2
    bf      9f
    fmov    fr2, fr3
9:  rts
    fmov.s  fr3, @r7
.endm

! acc_force from the keys; r2 &keys, r3 keys >> 16
.macro ACC_FORCE seven
    add     #-24, r2            ! &acc_force
    mov     r3, r0
    mov.l   @(8,r4), r5
    add     #4, r5              ! &M
    tst     #4, r0              ! acc
    bt.s    1f
    fmov    fr7, fr0
    mova    \seven, r0
    fmov.s  @r0, fr2
    fmov.s  @r5, fr0
    fmul    fr2, fr0
    mov     r3, r0
1:  tst     #8, r0              ! dec
    bt      2f
    mova    \seven, r0
    fmov.s  @r0, fr2
    fmov.s  @r5, fr0
    fmul    fr2, fr0
    fneg    fr0
2:  fmov.s  fr0, @r2
.endm

#ifdef C2_ASM_ControlCar2
! void ControlCar2(tCar_spec* c /* r4 */, undefined4, br_scalar dt /* fr4 */)
    .align 2
    .globl _ControlCar2
    .type _ControlCar2, @function
_ControlCar2:
    CONTROL_ENTRY
    ACC_FORCE LcarSeven
    mov     r3, r0
    tst     #3, r0
    bt      Lc2None
    tst     #1, r0
    bt      Lc2Right
    fcmp/gt fr1, fr7            ! turn_speed < 0
    bf      3f
    fmov    fr7, fr1
3:  fcmp/gt fr3, fr7            ! curvature < 0
    bf      Lc2LeftSlow
    FIXED_TERM LcarFast
    bra     Lc2LeftAdd
    nop
Lc2LeftSlow:
    SPEED_TERM LcarSlow
Lc2LeftAdd:
    mova    LcarHalf, r0
    fmov.s  @r0, fr2
    mov     r3, r0
    tst     #2, r0
    bt.s    Lc2Done
    fmac    fr0, fr2, fr1
Lc2Right:
    mov     r3, r0
    tst     #2, r0
    bt      Lc2Done
    fcmp/gt fr7, fr1            ! turn_speed > 0
    bf      4f
    fmov    fr7, fr1
4:  fcmp/gt fr7, fr3            ! curvature > 0
    bf      Lc2RightSlow
    FIXED_TERM LcarFast
    bra     Lc2RightSub
    nop
Lc2RightSlow:
    SPEED_TERM LcarSlow
Lc2RightSub:
    mova    LcarHalf, r0
    fmov.s  @r0, fr2
    fneg    fr0
    fmac    fr0, fr2, fr1
Lc2Done:
    CONTROL_EXIT
Lc2None:
    bra     Lc2Done
    fmov    fr7, fr1
#endif

#ifdef C2_ASM_ControlCar3
! void ControlCar3(tCar_spec* c /* r4 */, undefined4, br_scalar dt /* fr4 */)
    .align 2
    .globl _ControlCar3
    .type _ControlCar3, @function
_ControlCar3:
    CONTROL_ENTRY
    mov     r3, r0
    tst     #3, r0
    bt      Lc3None
    tst     #1, r0
    bt      Lc3Right
    fcmp/gt fr1, fr7            ! turn_speed < 0
    bf      3f
    fmov    fr7, fr1
3:  fcmp/gt fr3, fr7            ! curvature < 0
    bt      Lc3LeftFast
    mov.l   @(8,r4), r5
    add     #120, r5
    fmov.s  @r5, fr5            ! omega.v[1]
    fcmp/gt fr5, fr7
    bt      Lc3LeftFast
    SPEED_TERM LcarSlow
    mova    LcarHalf, r0
    fmov.s  @r0, fr2
    fmul    fr2, fr0
    mova    LcarThreeQuarters, r0
    bra     Lc3LeftAdd
    fmov.s  @r0, fr2
Lc3LeftFast:
    FIXED_TERM LcarFast
    fmov.s  @r0+, fr2           ! 0.5
    fmul    fr2, fr0
    fmov.s  @r0, fr2            ! 3
Lc3LeftAdd:
    mov     r3, r0
    tst     #2, r0
    bt.s    Lc3Done
    fmac    fr0, fr2, fr1
Lc3Right:
    mov     r3, r0
    tst     #2, r0
    bt      Lc3Done
    fcmp/gt fr7, fr1            ! turn_speed > 0
    bf      4f
    fmov    fr7, fr1
4:  fcmp/gt fr7, fr3            ! curvature > 0
    bt      Lc3RightFast
    mov.l   @(8,r4), r5
    add     #120, r5
    fmov.s  @r5, fr5
    fcmp/gt fr7, fr5
    bt      Lc3RightFast
    SPEED_TERM LcarSlow
    mova    LcarHalf, r0
    fmov.s  @r0, fr2
    fmul    fr2, fr0
    mova    LcarThreeQuarters, r0
    bra     Lc3RightSub
    fmov.s  @r0, fr2
Lc3RightFast:
    FIXED_TERM LcarFast
    fmov.s  @r0+, fr2           ! 0.5
    fmul    fr2, fr0
    fmov.s  @r0, fr2            ! 3
Lc3RightSub:
    fneg    fr0
    fmac    fr0, fr2, fr1
Lc3Done:
    CONTROL_EXIT
Lc3None:
    bra     Lc3Done
    fmov    fr7, fr1
#endif

#if defined(C2_ASM_ControlCar2) || defined(C2_ASM_ControlCar3)
    .align 1
LcarOfsTurn:    .word 0x125c
LcarOfsKeys:    .word 0x12d0
    .align 2
LcarSeven:      .long 0x40e00000
LcarFast:       .long 0x3c23d70a, 0x3d23d70a
LcarHalf:       .long 0x3f000000, 0x40400000
LcarSlow:       .long 0x40a00000, 0x3d4ccccd, 0x3d23d70a
LcarThreeQuarters: .long 0x3f400000
#endif

#ifdef C2_ASM_SetCarSuspGiveAndHeight
! void SetCarSuspGiveAndHeight(tCar_spec* pCar /* r4 */, float front /* fr4 */,
!     float rear /* fr5 */, float damping /* fr6 */, float extra_front_height
!     /* fr7 */, float extra_rear_height /* fr8 */)
! tCar_spec from 0x11fc: damping, sk[2], sb[2], steerable_suspension_give,
! susp_give, susp_height[2], ride_height, wpos[0] (0x1224), wpos[2] (0x123c).
! centre_of_mass_world_scale.v[2] +96; collision_info: M +4, bb1.min.v[1] +40,
! bb2.min.v[1] +64.
    .align 2
    .globl _SetCarSuspGiveAndHeight
    .type _SetCarSuspGiveAndHeight, @function
_SetCarSuspGiveAndHeight:
    mov.w   LsuspDamping, r1
    add     r4, r1
    fmov.s  @r1, fr0
    add     #20, r1             ! 0x1210
    fmul    fr6, fr0            ! damping
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr2            ! 0x1214
    mova    LsuspConst, r0
    fmov.s  @r0+, fr3           ! WORLD_SCALE
    fmul    fr2, fr4
    fmul    fr1, fr5
    fmul    fr3, fr4            ! front_give
    mov     r4, r2
    fmul    fr3, fr5            ! rear_give
    add     #96, r2
    fmov.s  @r2, fr6
    add     #24, r1             ! 0x122c
    fmov.s  @r1, fr2
    add     #24, r1             ! 0x1244
    fmov.s  @r1, fr1
    fsub    fr6, fr2
    fsub    fr6, fr1
    fdiv    fr1, fr2
    mov.l   @(8,r4), r2
    fabs    fr2                 ! ratio
    mov     r2, r5
    add     #4, r5
    fmov.s  @r5, fr10           ! M
    fldi1   fr1
    fmov    fr2, fr9
    fadd    fr1, fr9
    fmov    fr10, fr6
    fdiv    fr9, fr6            ! M / (ratio + 1)
    fldi1   fr11
    fdiv    fr2, fr11
    fadd    fr1, fr11
    fdiv    fr11, fr10          ! M / (1 / ratio + 1)
    fmov.s  @r0+, fr9           ! 5
    fmov.s  @r0, fr11           ! sqrtf(5)
    fmov    fr6, fr1
    fmul    fr9, fr1
    fdiv    fr5, fr1            ! sk[0]
    fmov    fr10, fr2
    fmul    fr9, fr2
    fdiv    fr4, fr2            ! sk[1]
    fmul    fr11, fr6
    fmul    fr11, fr10
    fmov    fr5, fr9
    fsqrt   fr9
    fdiv    fr9, fr6
    fmul    fr0, fr6            ! sb[0]
    fmov    fr4, fr9
    fsqrt   fr9
    fdiv    fr9, fr10
    fmul    fr0, fr10           ! sb[1]
    mov.w   LsuspSteer, r1
    add     r4, r1
    fmov.s  fr10, @-r1
    fmov.s  fr6, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1           ! 0x1200
    add     #32, r1             ! 0x1220
    fmov.s  @r1, fr1            ! ride_height
    fadd    fr1, fr5
    fadd    fr4, fr1
    fadd    fr8, fr5            ! susp_height[0]
    fadd    fr1, fr7            ! susp_height[1]
    fmov.s  fr7, @-r1
    fmov.s  fr5, @-r1           ! 0x1218
    add     #16, r1             ! wpos[0].v[1]
    fmov.s  @r1, fr1
    add     #24, r1             ! wpos[2].v[1]
    fmov.s  @r1, fr2
    fsub    fr5, fr1
    fsub    fr7, fr2
    fdiv    fr3, fr1            ! rear_min
    fdiv    fr3, fr2            ! front_min
    add     #40, r2
    fmov.s  @r2, fr3
    fcmp/gt fr3, fr1
    bf      1f
    fmov    fr3, fr1
1:  fcmp/gt fr1, fr2
    bf      2f
    fmov    fr1, fr2
2:  add     #24, r2
    rts
    fmov.s  fr2, @r2
    .align 1
LsuspDamping:   .word 0x11fc
LsuspSteer:     .word 0x1210
    .align 2
LsuspConst:     .long 0x40dccccd, 0x40a00000, 0x400f1bbd
#endif

#ifdef C2_ASM_ControlCar5
! void ControlCar5(tCar_spec* c /* r4 */, undefined4, br_scalar dt /* fr4 */)
! As ControlCar2 with half its steering rates; with no steering key the wheels
! come back to the centre unless holdw (0x800000). Sets keys.left.
    .align 2
    .globl _ControlCar5
    .type _ControlCar5, @function
_ControlCar5:
    CONTROL_ENTRY Lc5OfsTurn, Lc5OfsKeys
    ACC_FORCE Lc5Seven
    mov     r3, r0
    tst     #3, r0
    bt      Lc5None
    tst     #1, r0
    bt      Lc5Right
    fcmp/gt fr1, fr7            ! turn_speed < 0
    bf      3f
    fmov    fr7, fr1
3:  fcmp/gt fr3, fr7            ! curvature < 0
    bf      Lc5LeftSlow
    FIXED_TERM Lc5Fast
    bra     Lc5LeftHalf
    nop
Lc5LeftSlow:
    SPEED_TERM Lc5Slow
Lc5LeftHalf:
    mova    Lc5Half, r0
    fmov.s  @r0, fr2
    fmul    fr2, fr0
    mov     r3, r0
    tst     #2, r0
    bt.s    Lc5Done
    fmac    fr0, fr2, fr1
Lc5Right:
    mov     r3, r0
    tst     #2, r0
    bt      Lc5Done
    fcmp/gt fr7, fr1            ! turn_speed > 0
    bf      4f
    fmov    fr7, fr1
4:  fcmp/gt fr7, fr3            ! curvature > 0
    bf      Lc5RightSlow
    FIXED_TERM Lc5Fast
    bra     Lc5RightHalf
    nop
Lc5RightSlow:
    SPEED_TERM Lc5Slow
Lc5RightHalf:
    mova    Lc5Half, r0
    fmov.s  @r0, fr2
    fmul    fr2, fr0
    fneg    fr0
    bra     Lc5Done
    fmac    fr0, fr2, fr1
Lc5None:
    fcmp/gt fr3, fr7            ! curvature < 0
    bf.s    Lc5NotNegative
    fmov    fr7, fr1
    mov     r3, r0
    tst     #128, r0            ! holdw
    bf      Lc5Done
    SPEED_TERM Lc5Slow
    mova    Lc5Half, r0
    fmov.s  @r0+, fr2           ! 0.5
    fmul    fr2, fr0
    fmov.s  @r0, fr2            ! 4
    fmac    fr0, fr2, fr3
    fcmp/gt fr7, fr3
    bf      Lc5Done
    bra     Lc5Done
    fmov    fr7, fr3
Lc5NotNegative:
    fcmp/gt fr7, fr3            ! curvature > 0
    bf      Lc5Done
    mov     r3, r0
    tst     #128, r0
    bf      Lc5Done
    SPEED_TERM Lc5Slow
    mova    Lc5Half, r0
    fmov.s  @r0+, fr2
    fmul    fr2, fr0
    fmov.s  @r0, fr2
    fneg    fr0
    fmac    fr0, fr2, fr3
    fcmp/gt fr3, fr7
    bf      Lc5Done
    fmov    fr7, fr3
Lc5Done:
    fmov.s  fr1, @r1
    fadd    fr1, fr3
    add     #-4, r1
    fmov.s  @r1, fr2            ! maxcurve
    fcmp/gt fr2, fr3
    bf      8f
    fmov    fr2, fr3
8:  fneg    fr2
    fcmp/gt fr3, fr2
    bf      9f
    fmov    fr2, fr3
9:  fmov.s  fr3, @r7
    mov.w   Lc5OfsKeys, r1
    add     r4, r1
    mov.l   @r1, r2
    mov     #1, r3
    shll16  r3
    or      r3, r2
    rts
    mov.l   r2, @r1
    .align 1
Lc5OfsKeys:     .word 0x12d0
Lc5OfsTurn:     .word 0x125c
    .align 2
Lc5Seven:       .long 0x40e00000
Lc5Fast:        .long 0x3c23d70a, 0x3d23d70a
Lc5Half:        .long 0x3f000000, 0x40800000
Lc5Slow:        .long 0x40a00000, 0x3d4ccccd, 0x3d23d70a
#endif

#ifdef C2_ASM_ControlCar4
! void ControlCar4(tCar_spec* c /* r4 */, undefined4, br_scalar dt /* fr4 */)
! joystick.left 0x12d4, joystick.right 0x12d8; velocity_car_space.v[2] +432.

! fr2 = 0.05 / (5 + 6.9 * |v|). The two sums of squares the C compiled differ
! in which of x and y is squared first; a and b name the registers for x and y.
.macro C4_RATE a, b
    mov.l   @(8,r4), r5
    add     #104, r5
    fmov.s  @r5+, \a
    fmov.s  @r5+, \b
    fmul    fr2, fr2
    fmac    fr0, fr0, fr2
    fmov.s  @r5, fr0
    fmac    fr0, fr0, fr2
    fsqrt   fr2
    mova    Lc4Pool, r0
    fmov.s  @r0+, fr0           ! 6.9
    fmov.s  @r0+, fr5           ! 5
    fmac    fr0, fr2, fr5
    fmov.s  @r0, fr2            ! 0.05
    fdiv    fr5, fr2
.endm

    .align 2
    .globl _ControlCar4
    .type _ControlCar4, @function
_ControlCar4:
    sts     pr, r6
    CONTROL_ENTRY Lc4OfsTurn, Lc4OfsKeys
    mov     r3, r0
    tst     #1, r0
    bt      Lc4Right
    fcmp/gt fr1, fr7            ! turn_speed < 0
    bf      1f
    fmov    fr7, fr1
1:  mov.l   @(8,r4), r5
    mov.w   Lc4OfsForward, r0
    fmov.s  @(r0,r5), fr2
    fcmp/gt fr7, fr2            ! going forwards
    bf      Lc4LeftBack
    mova    Lc4Quarter, r0
    fmov.s  @r0, fr5
    fmov    fr4, fr0
    bra     Lc4Right
    fmac    fr0, fr5, fr1
Lc4LeftBack:
    fcmp/gt fr7, fr3            ! curvature >= 0
    bt      2f
    fcmp/eq fr7, fr3
    bf      3f
2:  add     #120, r5
    fmov.s  @r5, fr2            ! omega.v[1] >= -0.001
    mova    Lc4MinusMilli, r0
    fmov.s  @r0, fr5
    fcmp/gt fr5, fr2
    bt      Lc4LeftAdd
    fcmp/eq fr5, fr2
    bt      Lc4LeftAdd
3:  fcmp/eq fr7, fr1            ! turn_speed != 0
    bf      Lc4LeftAdd
    C4_RATE fr2, fr0
    mova    Lc4TwentyFive, r0
    fmov.s  @r0, fr1
    fmul    fr4, fr1
    bsr     Lc4Spin
    fmul    fr2, fr1
    bra     Lc4Right
    nop
Lc4LeftAdd:
    C4_RATE fr0, fr2
    mova    Lc4TwentyFive, r0
    fmov.s  @r0, fr0
    fmul    fr4, fr0
    fmul    fr0, fr2
    mova    Lc4Quarter, r0
    fmov.s  @r0, fr0
    fmac    fr0, fr2, fr1
Lc4Right:
    mov     r3, r0
    tst     #2, r0
    bt      Lc4Steered
    fcmp/gt fr7, fr1            ! turn_speed > 0
    bf      1f
    fmov    fr7, fr1
1:  mov.l   @(8,r4), r5
    mov.w   Lc4OfsForward, r0
    fmov.s  @(r0,r5), fr2
    fcmp/gt fr7, fr2
    bf      Lc4RightBack
    mova    Lc4Quarter, r0
    fmov.s  @r0, fr5
    fmov    fr4, fr0
    fneg    fr0
    bra     Lc4Steered
    fmac    fr0, fr5, fr1
Lc4RightBack:
    fcmp/gt fr3, fr7            ! curvature <= 0
    bt      2f
    fcmp/eq fr7, fr3
    bf      3f
2:  add     #120, r5
    fmov.s  @r5, fr2            ! omega.v[1] <= 0.001
    mova    Lc4Milli, r0
    fmov.s  @r0, fr5
    fcmp/gt fr2, fr5
    bt      Lc4RightAdd
    fcmp/eq fr5, fr2
    bt      Lc4RightAdd
3:  fcmp/eq fr7, fr1
    bf      Lc4RightAdd
    C4_RATE fr2, fr0
    mova    Lc4MinusTwentyFive, r0
    fmov.s  @r0, fr1
    fmul    fr4, fr1
    bsr     Lc4Spin
    fmul    fr2, fr1
    bra     Lc4Steered
    nop
Lc4RightAdd:
    C4_RATE fr0, fr2
    mova    Lc4TwentyFive, r0
    fmov.s  @r0, fr0
    fmul    fr4, fr0
    fmul    fr0, fr2
    mova    Lc4Quarter, r0
    fmov.s  @r0, fr0
    fneg    fr2
    fmac    fr0, fr2, fr1
Lc4Steered:
    lds     r6, pr              ! Lc4Spin's calls overwrote pr
    mov     r3, r0
    tst     #3, r0
    bf      1f
    bra     Lc4Turned
    fmov    fr7, fr1
1:  fmov    fr4, fr5
    fadd    fr4, fr5
    fmul    fr3, fr5            ! 2 dt curvature
    fmov    fr5, fr6
    fabs    fr6
    fmov    fr1, fr2
    fabs    fr2
    fcmp/gt fr2, fr6
    bf      Lc4Turned
    fmov    fr1, fr2
    fmul    fr3, fr2
    fcmp/gt fr2, fr7
    bf      Lc4Turned
    fmov    fr5, fr1
    fneg    fr1
Lc4Turned:
    fmov.s  fr1, @r1
    fadd    fr1, fr3            ! curvature
    mov.w   Lc4OfsJoystick, r2
    add     r4, r2
    mov.l   @r2+, r5
    add     #-4, r1
    fmov.s  @r1, fr2            ! maxcurve
    cmp/pl  r5
    bt      2f
    mov.l   @r2, r5
    cmp/pz  r5
    bf      Lc4Clamp
    lds     r5, fpul
    float   fpul, fr3
    mova    Lc4Scale, r0
    fmov.s  @r0, fr0
    fmul    fr3, fr3
    fmul    fr0, fr3
    fneg    fr3
    bra     Lc4Clamp
    fmul    fr2, fr3
2:  lds     r5, fpul
    float   fpul, fr3
    mova    Lc4Scale, r0
    fmov.s  @r0, fr0
    fmul    fr3, fr3
    fmul    fr0, fr3
    fmul    fr2, fr3
Lc4Clamp:
    fcmp/gt fr2, fr3
    bf      8f
    fmov    fr2, fr3
8:  fneg    fr2
    fcmp/gt fr3, fr2
    bf      9f
    fmov    fr2, fr3
9:  rts
    fmov.s  fr3, @r7

! a fresh turn_speed (fr1) less a share of a fast spin to the right
Lc4Spin:
    mov.l   @(8,r4), r5
    add     #120, r5
    fmov.s  @r5, fr0            ! omega.v[1]
    mova    Lc4MinusCenti, r0
    fmov.s  @r0, fr5
    fcmp/gt fr0, fr5
    bf      1f
    mova    Lc4Quarter, r0
    fmov.s  @r0, fr2
    fneg    fr0
    fmul    fr4, fr2
    fmac    fr0, fr2, fr1
1:  rts
    nop
    .align 1
Lc4OfsForward:  .word 432
Lc4OfsJoystick: .word 0x12d4
Lc4OfsTurn:     .word 0x125c
Lc4OfsKeys:     .word 0x12d0
    .align 2
Lc4Pool:        .long 0x40dccccd, 0x40a00000, 0x3d4ccccd
Lc4TwentyFive:  .long 0x41c80000
Lc4MinusTwentyFive: .long 0xc1c80000
Lc4Quarter:     .long 0x3e800000
Lc4MinusMilli:  .long 0xba83126f
Lc4Milli:       .long 0x3a83126f
Lc4MinusCenti:  .long 0xbc23d70a
Lc4Scale:       .long 0x2f800000
#endif

#ifdef C2_ASM_ApplyNonCarTumble
! void ApplyNonCarTumble(tPhysics_object* o /* r4 */, br_vector3* v /* r5 */,
!     br_scalar factor /* fr4 */, br_scalar threshold /* fr5 */)
! Object: actor +0, M +4, I +8, bb1 +36, omega +116, disable_move_rotate +0xec,
! box_face_start +0x174, collision_flag +0x1dd. Faces are 80 bytes, normal +0x34.
    .align 2
    .globl _ApplyNonCarTumble
    .type _ApplyNonCarTumble, @function
_ApplyNonCarTumble:
    mov.w   LtumbleFlag, r0
    mov.b   @(r0,r4), r0
    tst     r0, r0
    bf      1f
    mov.w   LtumbleDisabled, r0
    mov.b   @(r0,r4), r0
    tst     r0, r0
    bf      1f
    rts
    nop
1:  mov     r5, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmul    fr1, fr1
    fmac    fr0, fr0, fr1
    fmov.s  @r1, fr0
    fmac    fr0, fr0, fr1       ! |v|^2
    fmov    fr5, fr2
    fmul    fr5, fr2
    fcmp/gt fr1, fr2
    bf      5f
    rts
    nop
5:  mov.l   r8, @-r15
    sts.l   pr, @-r15
    fmov.s  fr4, @-r15          ! 32: factor
    fmov.s  fr5, @-r15          ! 28: threshold
    fmov.s  fr1, @-r15          ! 24: |v|^2
    add     #-24, r15           ! cross at 0, out at 12
    mov     r4, r8
    mov.w   LtumbleFaces, r0
    mov.w   @(r0,r4), r0
    mov     #80, r1
    mulu.w  r1, r0
    sts     macl, r1
    mov     r5, r6
    mov.l   LtumbleNormals, r5
    add     r1, r5
    mov.l   LtumbleSafeCross, r1
    jsr     @r1
    mov     r15, r4
    mov     r15, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr0
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmov    fr0, fr3
    fmov    fr4, fr0
    fmac    fr0, fr4, fr1
    fmov    fr3, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    LtumbleEpsilon, r0
    fmov.s  @r0, fr3
    fcmp/gt fr3, fr1
    bf      2f
    mov.l   LtumbleOne, r3
    fmov.s  @r3, fr3            ! gZero (1.0)
    fdiv    fr1, fr3
    fmul    fr3, fr2
    fmul    fr3, fr4
    fmul    fr0, fr3
    bra     3f
    nop
2:  fldi0   fr2
    fldi1   fr4
    fmov    fr2, fr3
3:  mov     r15, r1
    add     #12, r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr4, @-r1
    mov.l   @r8, r6
    add     #44, r6             ! &actor->t.t.mat
    mov     r15, r5
    mov     r15, r4
    mov.l   LtumbleTApplyV, r1
    jsr     @r1
    add     #12, r4
    mov     r8, r1
    add     #116, r1
    fmov.s  @r1+, fr4           ! omega
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    mov     r15, r2
    add     #12, r2
    fmov.s  @r2+, fr6           ! out
    fmov.s  @r2+, fr7
    fmov.s  @r2+, fr8
    fmov    fr8, fr1
    fmul    fr3, fr1
    fmov    fr7, fr0
    fmac    fr0, fr2, fr1
    fmov    fr6, fr0
    fmac    fr0, fr4, fr1
    mova    LtumbleConst, r0
    fmov.s  @r0+, fr5           ! 1.5
    fcmp/gt fr5, fr1
    bt      LtumbleDone
    fmov.s  @r2+, fr9           ! |v|^2
    fsqrt   fr9
    fmov.s  @r2+, fr5           ! threshold
    fsub    fr5, fr9            ! over
    fmov.s  @r2, fr10           ! factor
    ! out[i] = out[i] * (0.5 * (max[i] - min[i])) / I[i]
    fmov.s  @r0+, fr11          ! 0.5
    mov     r8, r2
    add     #48, r2             ! bb1.max
    mov     r8, r3
    add     #36, r3             ! bb1.min
    mov     r8, r5
    add     #8, r5              ! I
.irp out, fr6, fr7, fr8
    fmov.s  @r2+, fr1
    fmov.s  @r3+, fr5
    fsub    fr5, fr1
    fmul    fr11, fr1
    fmul    \out, fr1
    fmov.s  @r5+, fr5
    fdiv    fr5, fr1
    fmov    fr1, \out
.endr
    fmov.s  @r0+, fr1           ! 0.1
    fmul    fr1, fr10
    mov     r8, r2
    add     #4, r2
    fmul    fr9, fr10
    fmov.s  @r2, fr1            ! M
    fmul    fr1, fr10
    fmov    fr6, fr0
    fmac    fr0, fr10, fr4
    fmov    fr7, fr0
    fmac    fr0, fr10, fr2
    fmov    fr8, fr0
    fmac    fr0, fr10, fr3
    fmov    fr2, fr5
    fmul    fr2, fr5
    fmov    fr4, fr0
    fmac    fr0, fr4, fr5
    fmov    fr3, fr0
    fmac    fr0, fr3, fr5
    fmov.s  @r0, fr1            ! 400
    fcmp/gt fr1, fr5
    bf      4f
    fdiv    fr5, fr1
    fsqrt   fr1
    fmul    fr1, fr4
    fmul    fr1, fr2
    fmul    fr3, fr1
    fmov    fr1, fr3
4:  mov     r8, r1
    add     #127, r1
    add     #1, r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr4, @-r1
LtumbleDone:
    add     #36, r15
    lds.l   @r15+, pr
    rts
    mov.l   @r15+, r8
    .align 1
LtumbleFlag:        .word 0x1dd
LtumbleDisabled:    .word 0xec
LtumbleFaces:       .word 0x174
    .align 2
LtumbleNormals:     .long _gFace_list__car + 0x34
LtumbleSafeCross:   .long _DRVector3SafeCross
LtumbleTApplyV:     .long _BrMatrix34TApplyV
LtumbleOne:         .long _gZero
LtumbleEpsilon:     .long 0x34800000
LtumbleConst:       .long 0x3fc00000, 0x3f000000, 0x3dcccccd, 0x43c80000
#endif

#ifdef C2_ASM_FinishCars
! void FinishCars(tU32 last_frame_time /* r4 */, tU32 time /* r5 */)
! r8 car, r9 i, r10 list, r11 wheel. Frame: 0 last frame time, 4 time,
! 8 minus k.
    .align 2
    .globl _FinishCars
    .type _FinishCars, @function
_FinishCars:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    sts.l   pr, @-r15
    add     #-20, r15
    mov.l   r4, @r15
    mov.l   Lfin_flying, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt/s    1f
    mov.l   r5, @(4,r15)
    mov.l   Lfin_view, r1
    mov     #-116, r0           ! 0x8c: the transform matrix
    mov.l   @r1, r1
    mov.l   @(8,r1), r5
    mov.l   @r5, r4
    extu.b  r0, r0
    add     r0, r5
    mov.l   Lfin_copy, r1
    jsr     @r1
    add     #44, r4
1:  mov.l   Lfin_list, r10
    bra     LfinNext
    mov     #0, r9

LfinCar:
    mov.l   @r10+, r8
    mov.l   @(16,r8), r6
    mov     r8, r4
    mov.l   @(8,r8), r5
    add     #76, r4
    add     #44, r6
    mov.l   Lfin_applyp, r1
    jsr     @r1
    add     #20, r5
    mov.l   @(8,r8), r2
    add     #104, r2            ! r2 = &v
    fmov.s  @r2+, fr0
    add     #4, r2
    fmov.s  @r2, fr1
    mov     r8, r3
    add     #124, r3
    fmul    fr1, fr1
    fmov.s  @r3, fr4            ! speed before
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Lfin_thousand, r0
    fmov.s  @r0+, fr2
    fdiv    fr2, fr1
    fmov.s  fr1, @r3
    fmov.s  @r0, fr5            ! 0.0001
    ! minus k = -(the car matrix's z row)
    mov.l   @(16,r8), r1
    add     #68, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    fneg    fr0
    fneg    fr2
    fneg    fr3
    mov     r15, r1
    add     #8, r1
    fmov.s  fr0, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fcmp/gt fr4, fr5
    bf/s    2f
    fmov.s  fr3, @r1
    fcmp/gt fr5, fr1            ! it was still: creep at most
    bf      LfinStill
    bra     LfinStill
    fmov.s  fr5, @r3
2:  fcmp/gt fr5, fr1
    bf      LfinStill
    ! direction = v normalised
    mov     r2, r1
    add     #-8, r1
    fmov.s  @r1+, fr2           ! r1 = &v.y
    fmov.s  @r1, fr1
    fmov    fr2, fr0
    fmul    fr1, fr1
    fmac    fr0, fr2, fr1
    fmov.s  @r2, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Lfin_epsilon, r0
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr1
    mov     r8, r3
    bf/s    3f
    add     #112, r3
    fldi1   fr3
    fdiv    fr1, fr3
    fmov    fr2, fr1
    fmul    fr3, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r1, fr1
    fmul    fr3, fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fmov.s  @r2, fr1
    fmul    fr3, fr1
    bra     LfinDriver
    fmov.s  fr1, @r3
3:  fldi1   fr1
    fmov.s  fr1, @r3
    add     #4, r3
    fldi0   fr1
    fmov.s  fr1, @r3
    add     #4, r3
    bra     LfinDriver
    fmov.s  fr1, @r3

LfinStill:
    ! point along the car, forwards or backwards (fr0, fr2, fr3: minus k)
    mov     r8, r1
    add     #116, r1
    fmov.s  @r1, fr1
    add     #-4, r1
    fmul    fr1, fr2
    fmov.s  @r1+, fr1
    add     #4, r1
    fmac    fr0, fr1, fr2
    fmov.s  @r1, fr1
    fmov    fr3, fr0
    fmac    fr0, fr1, fr2
    fldi0   fr1
    fcmp/gt fr2, fr1
    bt/s    4f
    fldi1   fr6
    fneg    fr6
4:  mov     r15, r4
    add     #8, r4
    fldi0   fr5
    mov.l   Lfin_set, r2
    jsr     @r2
    fmov    fr5, fr4
    mov     r8, r4
    add     #112, r4
    mov     r15, r5
    add     #8, r5
    mov.l   @(16,r8), r6
    mov.l   Lfin_applyv, r1
    jsr     @r1
    add     #44, r6

LfinDriver:
    mov.l   @(12,r8), r2
    mov     #5, r1
    cmp/hi  r1, r2
    bf      LfinDone
    mov     r15, r1
    add     #8, r1
    mov.l   @(8,r8), r2
    add     #104, r2
    fmov.s  @r1+, fr3           ! minus k
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr4           ! v
    fmov.s  @r2+, fr5
    fmul    fr5, fr1
    fmov    fr3, fr0
    fmac    fr0, fr4, fr1
    fmov.s  @r2, fr2
    fmov.s  @r1, fr0
    fmac    fr0, fr2, fr1
    mova    Lfin_thousand, r0
    fmov.s  @r0, fr2
    fdiv    fr2, fr1
    mov.w   Lfin_speedo, r1
    add     r8, r1
    fmov.s  fr1, @r1
    mov.l   Lfin_wheelgfx, r1
    jsr     @r1
    mov     r8, r4
    mov     #0, r11
LfinWheel:
    mov     r11, r1
    shll2   r1
    add     r8, r1
    mov.w   Lfin_oldd, r0
    add     r0, r1
    fmov.s  @r1, fr1            ! old d
    mov     r11, r0
    shar    r0
    mov.w   Lfin_susp, r2
    add     r2, r0
    shll2   r0
    fmov.s  @(r0,r8), fr2       ! suspension height of this axle
    fcmp/gt fr1, fr2
    bf      5f
    mov.l   @(16,r1), r2        ! material index
    mov     #40, r3
    mul.l   r3, r2
    sts     macl, r2
    mov.l   Lfin_race, r3
    add     r3, r2
    mov.w   Lfin_smoke, r0
    add     r0, r2
    mov.l   @r2, r2
    mov     #1, r3
    cmp/gt  r3, r2
    bf      5f
    mov.l   @(8,r8), r1
    mov.w   Lfin_frozen, r0
    mov.b   @(r0,r1), r0
    tst     r0, r0
    bf      5f
    mov     r11, r5
    mov     r8, r4
    mov.l   Lfin_smoker, r1
    jsr     @r1
    mov.l   @(4,r15), r6
5:  add     #1, r11
    mov     r11, r0
    cmp/eq  #4, r0
    bf      LfinWheel

LfinDone:
    add     #1, r9
LfinNext:
    mov.l   Lfin_count, r1
    mov.l   @r1, r1
    cmp/gt  r9, r1
    bf      6f
    bra     LfinCar
    nop

6:  mov.l   Lfin_last, r1
    mov.l   @r1, r7
    mov.l   @r15, r1
    cmp/hi  r1, r7
    bf      LfinOut
    mov.l   Lfin_view, r2
    mov.l   @r2, r2
    mov     r2, r1
    add     #124, r1
    mova    Lfin_creep, r0
    fmov.s  @r0, fr1
    fmov.s  @r1, fr2
    fcmp/gt fr1, fr2
    bf      LfinOut
    mov     r7, r1
    mov.l   @r15, r3
    sub     r3, r1
    cmp/pz  r1                  ! unsigned to float
    bf      7f
    lds     r1, fpul
    bra     8f
    float   fpul, fr1
7:  mov     r1, r0
    shlr    r1
    and     #1, r0
    or      r1, r0
    lds     r0, fpul
    float   fpul, fr1
    fadd    fr1, fr1
8:  mova    Lfin_forty, r0
    fmov.s  @r0, fr2
    fdiv    fr2, fr1            ! dt
    mov.l   @(8,r2), r1
    add     #104, r1
    fmov.s  @r1+, fr4           ! v
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr3
    mov.l   Lfin_original, r3
    fmov.s  @r3+, fr0
    fmov.s  @r3+, fr6
    fmov.s  @r3, fr5
    fsub    fr2, fr6
    fsub    fr4, fr0
    fsub    fr3, fr5
    fmac    fr0, fr1, fr4
    fmov    fr6, fr0
    fmac    fr0, fr1, fr2
    fmov    fr5, fr0
    fmac    fr0, fr1, fr3
    mova    Lfin_epsilon, r0
    fmov.s  @r0, fr5
    fmov    fr4, fr0
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmac    fr0, fr4, fr1
    fmov    fr3, fr0
    fmac    fr0, fr3, fr1
    fsqrt   fr1
    fcmp/gt fr5, fr1
    add     #112, r2
    bf      9f
    fldi1   fr5
    fdiv    fr1, fr5
    fmul    fr5, fr4
    fmul    fr5, fr2
    fmul    fr3, fr5
    fmov.s  fr4, @r2
    add     #4, r2
    fmov.s  fr2, @r2
    add     #4, r2
    bra     LfinOut
    fmov.s  fr5, @r2
9:  fldi1   fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fldi0   fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  fr1, @r2
LfinOut:
    add     #20, r15
    lds.l   @r15+, pr
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
Lfin_speedo:        .word 0x4a4
Lfin_oldd:          .word 0x1264
Lfin_susp:          .word 0x486
Lfin_smoke:         .word 0xf28
Lfin_frozen:        .word 0xec
    .align 2
Lfin_thousand:      .float 1000.0
Lfin_creep:         .long 0x38d1b717
Lfin_epsilon:       .long 0x34800000
Lfin_forty:         .float 40.0
Lfin_flying:        .long _gCar_flying
Lfin_view:          .long _gCar_to_view
Lfin_copy:          .long _BrMatrix34Copy
Lfin_list:          .long _gActive_car_list
Lfin_applyp:        .long _BrMatrix34ApplyP
Lfin_set:           .long _BrVector3SetFloat
Lfin_applyv:        .long _BrMatrix34ApplyV
Lfin_wheelgfx:      .long _CalcGraphicalWheelStuff
Lfin_race:          .long _gCurrent_race
Lfin_smoker:        .long _GenerateContinuousSmoke
Lfin_count:         .long _gNum_cars_and_non_cars
Lfin_last:          .long _gPHIL_last_physics_tick
Lfin_original:      .long _gCar_to_view_original_v
#endif

#ifdef C2_ASM_CalcEngineForce
! void CalcEngineForce(tCar_spec* pCar /* r4 */, br_scalar pDt /* fr4 */)   (leaf)
! r1 pCar+0x12ac: initial brake 0, increase 4, acc_force 12, torque 16,
!   brake_force 20, traction 24, keys 36, joystick acc 48, dec 52.
! r2 pCar+0x133c: revs 4, target 8, gear 32, speed/revs 44, force/torque 48.
! keys: acc 0x40000, dec 0x80000, backwards 0x1000000.
! fr1 speed until the pedals are settled, fr2 revs, r6 gear, r7 joystick acc.

.macro SWAP_STICK
    mov.l   @(48,r1), r0
    mov.l   @(52,r1), r5
    mov.l   r5, @(48,r1)
    mov.l   r0, @(52,r1)
.endm
! backwards = !backwards, and the pedals change places
.macro SWAP_PEDALS
    mov     r3, r0
    shlr    r0
    xor     r3, r0
    mov.l   LengineAcc, r5
    tst     r5, r0
    bt      91f
    mov.l   LengineBoth, r5
    xor     r5, r3
91: mov.l   LengineBack, r0
    xor     r0, r3
    mov.l   r3, @(36,r1)
    SWAP_STICK
.endm

    .align 2
    .globl _CalcEngineForce
    .type _CalcEngineForce, @function
_CalcEngineForce:
    mov.w   LengineOfsBrake, r1
    mov.w   LengineOfsRevs, r2
    mov.l   @(8,r4), r5         ! collision info
    add     r4, r1
    add     r4, r2
    mov.w   LengineOfsSpeed, r0
    fmov.s  @(r0,r5), fr1
    mova    Lengine_mph, r0
    fmov.s  @r0, fr2
    fneg    fr1
    fmul    fr2, fr1            ! speed
    fldi0   fr3
    mov     #12, r0
    fmov.s  fr3, @(r0,r1)       ! acc_force = 0
    mov     #4, r0
    fmov.s  @(r0,r2), fr2       ! revs
    fcmp/eq fr3, fr2
    bf      1f
    mov     #0, r0
    mov.l   r0, @(32,r2)
1:  mov.l   @(36,r1), r3
    mov.l   LengineBack, r0
    tst     r0, r3
    bf      3f
    mov.l   @(32,r2), r6
    cmp/pz  r6
    bf      2f
    tst     r6, r6
    bf      3f
    mova    Lengine_minus_half, r0
    fmov.s  @r0, fr0
    fcmp/gt fr1, fr0
    bf      3f
2:  SWAP_PEDALS
3:  mov.l   @(36,r1), r3
    mov.l   LengineBack, r0
    tst     r0, r3
    bt      5f
    mov.l   @(32,r2), r6
    cmp/pl  r6
    bt      4f
    tst     r6, r6
    bf      5f
    mova    Lengine_half, r0
    fmov.s  @r0, fr0
    fcmp/gt fr0, fr1
    bf      5f
4:  SWAP_PEDALS
    ! standing still with only the brake pressed: reverse
5:  mov.l   @(32,r2), r6
    tst     r6, r6
    bf      LengineTorque
    mov.l   @(36,r1), r3
    mov.l   LengineAcc, r0
    tst     r0, r3
    bf      LengineTorque
    mov.l   @(48,r1), r0
    cmp/pl  r0
    bt      LengineTorque
    mov.l   LengineDec, r0
    tst     r0, r3
    bf      6f
    mov.l   @(52,r1), r0
    cmp/pl  r0
    bf      LengineTorque
6:  mov.l   LengineBack, r0
    tst     r0, r3
    bf      LengineTorque
    fmov    fr1, fr0
    fabs    fr0
    mov.l   LengineOne, r0
    fmov.s  @r0, fr3
    fcmp/gt fr0, fr3
    bf      LengineTorque
    mov.l   LengineDec, r0
    tst     r0, r3
    bt      7f
    mov.l   LengineBoth, r0
    xor     r0, r3
7:  mov.l   LengineBack, r0
    or      r0, r3
    mov.l   r3, @(36,r1)
    SWAP_STICK

LengineTorque:
    mova    Lengine_drag, r0
    fmov.s  @r0+, fr5           ! -1e-8
    fmov.s  @r0, fr3            ! -0.2
    fmov    fr2, fr0
    fmul    fr2, fr0
    fmac    fr0, fr5, fr3
    mov     #16, r0
    fmov.s  fr3, @(r0,r1)
    mov.l   @(32,r2), r6
    mov.l   @(36,r1), r3
    mov.l   @(48,r1), r7
    mov.l   LengineAcc, r0
    tst     r0, r3
    bf      LengineThrottle
    cmp/pz  r7
    bt      LengineThrottle
    mov     #1, r0
    bra     LengineBrake
    mov.l   r0, @(24,r1)        ! traction control on

LengineOfsBrake:  .word 0x12ac
LengineOfsRevs:   .word 0x133c
LengineOfsSpeed:  .word 0x01b0

LengineThrottle:
    mov     r1, r5
    add     #-88, r5
    fmov.s  @r5+, fr5           ! curvature
    fmov.s  @r5, fr6            ! maxcurve
    fabs    fr5
    mova    Lengine_half, r0
    fmov.s  @r0, fr0
    fmul    fr0, fr6
    fcmp/gt fr6, fr5
    bf      1f
    mov     #1, r0
    cmp/gt  r0, r6
    bt      1f
    tst     r6, r6
    bt      1f
    mov.l   @(24,r1), r0
    tst     r0, r0
    bt      1f
    cmp/pz  r7
    bt      1f
    mova    Lengine_slip, r0
    bra     3f
    fmov.s  @r0, fr0
1:  cmp/pz  r7
    bf      2f
    lds     r7, fpul
    float   fpul, fr0
    mova    Lengine_stick, r0
    fmov.s  @r0, fr5
    bra     3f
    fmul    fr5, fr0
2:  mova    Lengine_full, r0
    fmov.s  @r0, fr0
3:  mov.w   LengineOfsPower, r0
    fmov.s  @(r0,r4), fr5
    fmul    fr5, fr0
    mov.w   LengineOfsLevel, r0
    mov.l   @(r0,r4), r0
    mov.l   LenginePowers, r5
    shll2   r0
    fmov.s  @(r0,r5), fr5
    fmul    fr0, fr5
    mov.w   LengineOfsDamage, r0
    mov.l   @(r0,r4), r0
    mov     #10, r5
    cmp/gt  r5, r0
    bf      4f
    add     #-10, r0
    lds     r0, fpul
    float   fpul, fr0
    mov.l   LengineOne, r0
    fmov.s  @r0, fr6
    mova    Lengine_hundredth, r0
    fmov.s  @r0, fr7
    fneg    fr0
    fmac    fr0, fr7, fr6
    fmul    fr6, fr5
4:  fadd    fr3, fr5
    mov     #16, r0
    fmov.s  fr5, @(r0,r1)

LengineBrake:
    mov.l   @(36,r1), r3
    mov.l   LengineDec, r0
    tst     r0, r3
    bf      LengineBraking
    mov.l   LengineAcc, r0
    tst     r0, r3
    bt      1f
    tst     r6, r6
    bt      LengineBraking
1:  mov.l   @(52,r1), r0
    cmp/pl  r0
    bt      LengineBraking
    cmp/pl  r7
    bf      2f
    tst     r6, r6
    bt      LengineBraking
2:  bra     LengineStore
    fldi0   fr1

LengineBraking:
    fmov.s  @r1, fr1            ! initial brake
    mov.l   @(52,r1), r5
    cmp/pl  r5
    bf      1f
    mov     #4, r0
    fmov.s  @(r0,r1), fr0
    shlr16  r5                  ! the C divides the integers
    lds     r5, fpul
    float   fpul, fr5
    fmov    fr1, fr3
    bra     2f
    fmac    fr0, fr5, fr3
1:  mov     #20, r0
    fmov.s  @(r0,r1), fr3
2:  fldi0   fr5
    fcmp/eq fr5, fr3
    bt      LengineStore
    mov     #4, r0
    fmov.s  @(r0,r1), fr0
    fmac    fr0, fr4, fr3
    fadd    fr0, fr1
    fcmp/gt fr1, fr3
    bt      LengineStore
    fmov    fr3, fr1
LengineStore:
    mov     #20, r0
    fmov.s  fr1, @(r0,r1)
    tst     r6, r6
    bt      LengineOut
    mov     #48, r0
    fmov.s  @(r0,r2), fr5       ! force/torque ratio
    mov     #16, r0
    fmov.s  @(r0,r1), fr0       ! torque
    lds     r6, fpul
    float   fpul, fr6
    fmov    fr5, fr3
    fmul    fr0, fr3
    fdiv    fr6, fr3
    mov     #12, r0
    fmov.s  fr3, @(r0,r1)
    fldi0   fr8
    fcmp/eq fr8, fr1
    mov     #8, r0
    bt/s    1f
    fmov.s  @(r0,r2), fr7       ! target revs
    mov     #4, r0              ! braking: the revs follow the target
    rts
    fmov.s  fr7, @(r0,r2)
1:  mov.l   LengineOne, r0
    fmov.s  @r0, fr8
    fmov    fr2, fr1
    fsub    fr8, fr1
    fcmp/gt fr7, fr1
    bt      2f
    fldi1   fr1
    fadd    fr2, fr1
    fcmp/gt fr1, fr7
    bf      LengineOut
2:  mov.l   @(8,r4), r5
    add     #4, r5
    fmov.s  @r5, fr1            ! M
    fmul    fr4, fr0
    mov.l   LengineZero, r0
    fmov.s  @r0, fr8
    fsub    fr7, fr2
    mov     #44, r0
    fmov.s  @(r0,r2), fr9
    mova    Lengine_inertia, r0
    fmov.s  @r0+, fr7           ! 5000
    fmac    fr0, fr7, fr2
    fmov.s  @r0, fr7            ! 0.0002
    fmul    fr1, fr9
    fmov    fr8, fr1
    fmul    fr7, fr5
    fmov    fr6, fr0
    fdiv    fr9, fr1
    fdiv    fr5, fr8
    fdiv    fr6, fr1
    fmac    fr0, fr8, fr1
    fmul    fr4, fr1
    fdiv    fr1, fr2
    fadd    fr3, fr2
    mov     #12, r0
    rts
    fmov.s  fr2, @(r0,r1)
LengineOut:
    rts
    nop

LengineOfsPower:  .word 0x04d4
LengineOfsLevel:  .word 0x18ac
LengineOfsDamage: .word 0x04e0
    .align 2
LengineAcc:         .long 0x00040000
LengineDec:         .long 0x00080000
LengineBoth:        .long 0x000c0000
LengineBack:        .long 0x01000000
LengineOne:         .long _gOne
LengineZero:        .long _gZero
LenginePowers:      .long _gPower_starting_value
Lengine_mph:        .long 0x40dccccd    ! 6.9
Lengine_minus_half: .long 0xbf000000
Lengine_half:       .long 0x3f000000
Lengine_drag:       .long 0xb22bcc77, 0xbe4ccccd
Lengine_slip:       .long 0x3f333333    ! 0.7
Lengine_full:       .long 0x3f99999a    ! 1.2
Lengine_stick:      .long 0x379999d7    ! 1 / 54613
Lengine_hundredth:  .long 0x3c23d70a
Lengine_inertia:    .long 0x459c4000, 0x3951b717
    .size _CalcEngineForce, . - _CalcEngineForce
#endif

#ifdef C2_ASM_MoveNonCar
! void MoveNonCar(tNon_car_spec* pNon_car /* r4 */, br_scalar pDt /* fr4 */)
! r8 car, r9 collision info, r10 special volume, r11 translation params,
! r12 car+0xfc (flags at +4). fr12 dt, drag, then scale; fr13 acceleration.
! Frame: drag[0..11], projected axis[12..23].

! r0 = \value (128..255)
.macro UBYTE value
    mov     #(\value - 256), r0
    extu.b  r0, r0
.endm
! the pair of vectors at info v and omega zeroed through the C helper
.macro ZERO_AT offset
    mov     r9, r4
    add     #\offset, r4
    fldi0   fr4
    fldi0   fr5
    mov.l   Lnoncar_set\@, r1
    jsr     @r1
    fldi0   fr6
    bra     92f
    nop
    .align 2
Lnoncar_set\@: .long _BrVector3SetFloat
92:
.endm

    .align 2
    .globl _MoveNonCar
    .type _MoveNonCar, @function
_MoveNonCar:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    sts.l   pr, @-r15
    add     #-24, r15
    mov     r4, r8
    UBYTE   0xfc
    mov     r0, r12
    add     r8, r12
    mov.l   @(8,r8), r1
    mov.w   LnoncarOfsVolume, r0
    mov.l   @(r0,r1), r10
    mov.l   LnoncarBusy, r1
    mov.l   @(4,r12), r0
    or      r1, r0
    mov.l   r0, @(4,r12)
    mov.l   LnoncarFlying, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt/s    1f
    fmov    fr4, fr12
    mov.l   LnoncarView, r1
    mov.l   @r1, r1
    cmp/eq  r8, r1
    bf      1f
    bra     LnoncarOut
    nop
1:  mov.l   @(16,r8), r1
    mov.l   @(20,r1), r1
    mov.b   @(3,r1), r0
    cmp/eq  #33, r0
    bf      1f
    bra     LnoncarGravity
    nop
1:  mov     #38, r0
    mov.b   r0, @(3,r1)
    mov.l   @(8,r8), r9
    mov.w   LnoncarOfsJoint, r0
    mov.l   @(r0,r9), r1
    tst     r1, r1
    bt      LnoncarLoose
    ! still jointed: held in place
    ZERO_AT 104
    ZERO_AT 116
    mov.w   LnoncarOfsRotate, r4
    add     r9, r4
    fldi0   fr4
    fldi0   fr5
    mov.l   LnoncarSet, r1
    jsr     @r1
    fldi0   fr6
    UBYTE   0xec
    mov     #1, r1
    mov.b   r1, @(r0,r9)
    bra     LnoncarCheck
    nop

LnoncarOfsVolume: .word 0x0258
LnoncarOfsJoint:  .word 0x018c
LnoncarOfsRotate: .word 0x01c0
    .align 2
LnoncarBusy:   .long 0x00100000
LnoncarFlying: .long _gCar_flying
LnoncarView:   .long _gCar_to_view
LnoncarSet:    .long _BrVector3SetFloat

LnoncarLoose:
    mov.l   @r9, r1
    mov.l   @(20,r1), r1
    mov     #33, r0
    mov.b   r0, @(3,r1)
    fldi0   fr1
    mov     r9, r1
    add     #104, r1
    fmov.s  fr1, @r1            ! v, omega
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    UBYTE   0xcc
    fmov.s  @(r0,r8), fr1       ! free mass
    mov     #4, r0
    fmov.s  fr1, @(r0,r9)
    UBYTE   0xed
    mov     #1, r1
    mov.b   r1, @(r0,r9)
    UBYTE   0xe4
    mov     r0, r1
    add     r8, r1              ! I over M
    mov     r9, r2
    add     #8, r2
    mov     #4, r0
    fmov.s  @r1+, fr1
    fmov.s  @(r0,r9), fr2
    fmul    fr2, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1+, fr1
    fmov.s  @(r0,r9), fr2
    fmul    fr2, fr1
    fmov.s  fr1, @r2
    add     #4, r2
    fmov.s  @r1, fr1
    fmov.s  @(r0,r9), fr2
    fmul    fr2, fr1
    fmov.s  fr1, @r2
    mov.w   LnoncarOfsPush, r0
    mov.l   @(r0,r9), r0
    tst     r0, r0
    bt      LnoncarCheck
    mov.w   LnoncarOfsOwner, r1
    add     r0, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      LnoncarCheck
    mov.w   LnoncarOfsKind, r2
    add     r2, r0
    mov.b   @r0, r0
    cmp/eq  #1, r0
    bf      LnoncarCheck
    cmp/eq  r8, r1
    bt      LnoncarCheck
    mov     r9, r4
    mov     r8, r5
    add     #76, r5
    mov     r9, r6
    add     #104, r6
    mov.l   LnoncarUp, r7
    mov.l   LnoncarPush, r1
    jsr     @r1
    nop
LnoncarCheck:
    mov.l   @(16,r8), r1
    mov.l   @(20,r1), r1
    mov.b   @(3,r1), r0
    cmp/eq  #33, r0
    bt      LnoncarGravity
    bra     LnoncarOut
    nop

LnoncarOfsPush:   .word 0x01d8
LnoncarOfsOwner:  .word 0x023c
LnoncarOfsKind:   .word 0x0238
    .align 2
LnoncarUp:     .long _gUp_vector__car
LnoncarPush:   .long _PushObject

LnoncarGravity:
    tst     r10, r10
    bt      1f
    mova    Lnoncar_ten, r0
    fmov.s  @r0, fr1
    fmul    fr12, fr1
    UBYTE   0x88
    fmov.s  @(r0,r10), fr2
    fmul    fr2, fr1
    mova    Lnoncar_unit, r0
    fmov.s  @r0, fr2
    bra     2f
    fmul    fr2, fr1
1:  mova    Lnoncar_gravity, r0
    fmov.s  @r0, fr1
    fmul    fr12, fr1
2:  mov.l   @(8,r8), r9
    mov     r9, r1
    add     #84, r1
    fldi0   fr2
    fmov    fr1, fr3
    fneg    fr3
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    mov     r9, r1
    add     #108, r1
    fmov.s  @r1, fr2
    fsub    fr1, fr2
    fmov.s  fr2, @r1
    ! drag on the velocity
    mov     r9, r4
    add     #104, r4
    fmov.s  @r4+, fr3
    fmov.s  @r4+, fr2
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmov    fr3, fr0
    fmac    fr0, fr3, fr1
    fmov.s  @r4, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Lnoncar_mph, r0
    fmov.s  @r0, fr4
    fmul    fr4, fr1
    tst     r10, r10
    bt      3f
    UBYTE   0x8c
    fmov.s  @(r0,r10), fr4
    fmul    fr4, fr1
3:  mova    Lnoncar_drag, r0
    fmov.s  @r0, fr4
    fmul    fr4, fr12           ! drag
    fmul    fr12, fr1
    mov     #4, r0
    fmov.s  @(r0,r9), fr4
    fdiv    fr4, fr1
    fmul    fr1, fr3
    fmul    fr1, fr2
    fmul    fr0, fr1
    mov     r15, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    mov     r9, r4
    add     #104, r4
    mov.l   LnoncarDiminish, r1
    jsr     @r1
    mov     r15, r5
    ! and on the spin
    mov.l   @(8,r8), r9
    mov     r9, r4
    add     #116, r4
    fmov.s  @r4+, fr3
    fmov.s  @r4+, fr2
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmov    fr3, fr0
    fmac    fr0, fr3, fr1
    fmov.s  @r4, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Lnoncar_mph, r0
    fmov.s  @r0, fr4
    fmul    fr4, fr1
    tst     r10, r10
    bt      4f
    UBYTE   0x8c
    fmov.s  @(r0,r10), fr4
    fmul    fr4, fr1
4:  fmul    fr12, fr1
    fmul    fr1, fr3
    fmul    fr1, fr2
    fmul    fr0, fr1
    mov     r15, r1
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    mov     r9, r4
    mov.l   LnoncarWater, r1
    jsr     @r1
    mov     r15, r5
    UBYTE   0xdc
    fmov.s  @(r0,r8), fr4       ! tumble factor
    fldi0   fr1
    fcmp/eq fr1, fr4
    bt      5f
    mov.l   @(8,r8), r4
    UBYTE   0xe0
    fmov.s  @(r0,r8), fr5
    mov     r4, r5
    mov.l   LnoncarTumble, r1
    jsr     @r1
    add     #104, r5
5:  mov.l   @(4,r12), r1
    mov.l   Lnoncar10000, r0
    tst     r0, r1
    bf      6f
    bra     LnoncarOut
    nop

    .align 2
LnoncarDiminish: .long _DRVector3Diminish
LnoncarWater:    .long _ApplyWaterOmegaBrake
LnoncarTumble:   .long _ApplyNonCarTumble
Lnoncar10000:    .long 0x00010000
Lnoncar_ten:     .long 0x41200000
Lnoncar_unit:    .long 0x3e146801    ! 0.144928
Lnoncar_gravity: .long 0x3fb98202    ! 1.44928
Lnoncar_mph:     .long 0x40dccccd    ! 6.9
Lnoncar_drag:    .long 0x3a03126f    ! 0.0005

6:  mov.l   @(8,r8), r6
    UBYTE   0x8c
    add     r0, r6
    UBYTE   0xf0
    mov.l   @(r0,r8), r5
    add     #56, r5
    mov     r15, r4
    mov.l   LnoncarApplyV, r1
    jsr     @r1
    add     #12, r4
    mov.l   @(8,r8), r9
    UBYTE   0xf0
    mov.l   @(r0,r8), r1
    add     #56, r1             ! hinge axis
    fmov.s  @r1+, fr3
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    mov.w   LnoncarOfsLocal, r1
    add     r9, r1
    fmov.s  @r1+, fr0           ! velocity in car space
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr7
    fmul    fr5, fr2
    fmac    fr0, fr3, fr2
    fmov    fr7, fr0
    fmac    fr0, fr6, fr2       ! along
    mov     r15, r2
    add     #12, r2
    fmov.s  @r2+, fr4           ! projected axis
    fmov.s  @r2+, fr5
    fmov.s  @r2, fr6
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1, fr7
    fmul    fr5, fr1
    fmac    fr0, fr4, fr1
    fmov    fr7, fr0
    fmac    fr0, fr6, fr1
    UBYTE   0xf4
    mov.l   @(r0,r8), r11
    mov     #8, r0
    fmov.s  @(r0,r11), fr12     ! forward resistance
    fadd    fr12, fr1
    fmov    fr2, fr4
    fsub    fr1, fr4            ! speed
    fldi0   fr13
    mov.l   @(4,r12), r1
    mov.l   Lnoncar20000, r0
    tst     r0, r1
    bt      7f
    mov.w   LnoncarOfsHit, r0
    mov.b   @(r0,r9), r0
    tst     #2, r0
    bt      7f
    extu.w  r1, r0
    tst     r0, r0
    bf      7f
    UBYTE   0xf8
    mov.l   @(r0,r8), r0
    tst     r0, r0
    bf      7f
    mov.l   LnoncarNet, r0
    mov.l   @r0, r0
    cmp/eq  #3, r0
    bt      7f
    mov     #1, r1
    mov.l   r1, @(4,r12)
7:  mov.l   @(4,r12), r1
    extu.b  r1, r0
    tst     r0, r0
    bf      8f
    UBYTE   0xec
    mov.b   @(r0,r9), r2        ! disable move/rotate
    UBYTE   0xf8
    mov.l   @(r0,r8), r3
    tst     r2, r2
    bf      1f
    tst     r3, r3
    bf      8f
1:  mov.w   LnoncarFF00, r0     ! sign extends: test the byte alone
    extu.w  r0, r0
    tst     r0, r1
    bf      LnoncarReverse
    tst     r2, r2
    bf      2f
    tst     r3, r3
    bf      2f
    bra     LnoncarReverse
    nop
2:  bra     LnoncarApply
    nop
8:  bra     LnoncarForward
    nop

LnoncarOfsLocal: .word 0x01a8
LnoncarOfsHit:   .word 0x01dd
LnoncarFF00:     .word 0xff00
    .align 2
LnoncarApplyV:   .long _BrMatrix34ApplyV
Lnoncar20000:    .long 0x00020000
LnoncarNet:      .long _gNet_mode

LnoncarReverse:
    mov     #4, r0
    fmov.s  @(r0,r11), fr13
    fneg    fr13
    mova    Lnoncar_push, r0
    fmov.s  @r0, fr1
    fmul    fr1, fr13
    mov     #12, r0
    fmov.s  @(r0,r11), fr12     ! reverse resistance
    mova    Lnoncar_back, r0
    fmov.s  @r0+, fr1           ! 0.05
    fcmp/gt fr4, fr1
    bt      1f
    fcmp/eq fr4, fr1
    bt      1f
    fmov.s  @r0, fr1            ! -0.005
    fcmp/gt fr2, fr1
    bt      1f
    fcmp/eq fr2, fr1
    bt      1f
    mov.l   @(4,r12), r1
    mov     r1, r2
    shlr8   r2
    UBYTE   0xfd
    mov.b   @(r0,r8), r0
    extu.b  r0, r0
    cmp/hs  r0, r2
    bt      2f
    mov.w   LnoncarOfsHit2, r0
    mov.b   @(r0,r9), r0
    tst     #2, r0
    bt      2f
    mov.l   LnoncarNotFF00, r0
    and     r0, r1
    mov.w   Lnoncar100, r0
    or      r0, r1
    mov.l   r1, @(4,r12)
1:  bra     LnoncarApply
    nop
2:  mov.l   LnoncarNotFF00, r0
    bra     LnoncarStop
    and     r0, r1

LnoncarForward:
    mova    Lnoncar_push, r0
    fmov.s  @r0+, fr1
    fmov.s  @r11, fr13
    fmul    fr1, fr13
    fmov.s  @r0+, fr1           ! -0.05
    fcmp/gt fr1, fr4
    bt      1b
    fcmp/eq fr1, fr4
    bt      1b
    fmov.s  @r0, fr1            ! 0.005
    fcmp/gt fr1, fr2
    bt      1b
    fcmp/eq fr1, fr2
    bt      1b
    UBYTE   0xf8
    mov.l   @(r0,r8), r1
    tst     r1, r1
    bt      3f
    mov.l   @(4,r12), r0
    extu.b  r0, r0
    cmp/eq  #1, r0
    bf      4f
3:  mov.l   LnoncarTime, r0
    jsr     @r0
    nop
    mov.l   @(16,r11), r1       ! pause at the top
    add     r0, r1
    UBYTE   0xf8
    mov.l   r1, @(r0,r8)
4:  mov.l   @(4,r12), r1
    extu.b  r1, r2
    UBYTE   0xfd
    mov.b   @(r0,r8), r0
    extu.b  r0, r0
    cmp/hs  r0, r2
    bt      5f
    mov.w   LnoncarOfsHit2, r0
    mov.b   @(r0,r9), r0
    tst     #2, r0
    bt      5f
    tst     r2, r2
    bt      1b
    mov     r1, r2
    add     #1, r2
    extu.b  r2, r2
    mov.w   LnoncarFF00b, r0    ! 0xffffff00
    and     r0, r1
    or      r2, r1
    bra     LnoncarApply
    mov.l   r1, @(4,r12)
5:  mov.w   LnoncarFF00b, r0
    and     r0, r1

LnoncarStop:                    ! r1 the new flags
    mov.l   r1, @(4,r12)
    UBYTE   0xec
    mov     #1, r1
    mov.b   r1, @(r0,r9)
    ZERO_AT 104
    ZERO_AT 116
    fldi0   fr13

LnoncarApply:
    mov     r9, r1
    add     #104, r1
    UBYTE   0xf0
    mov.l   @(r0,r8), r2
    add     #56, r2
    fmov    fr13, fr0
    fmov.s  @r2+, fr3
    fmov.s  @r1, fr2
    fmac    fr0, fr3, fr2
    fmul    fr12, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  @r2+, fr3
    fmov.s  @r1, fr2
    fmac    fr0, fr3, fr2
    fmul    fr12, fr2
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  @r2, fr3
    fmov.s  @r1, fr2
    fmac    fr0, fr3, fr2
    fmul    fr12, fr2
    fmov.s  fr2, @r1
LnoncarOut:
    add     #24, r15
    lds.l   @r15+, pr
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8

LnoncarOfsHit2: .word 0x01dd
Lnoncar100:     .word 0x0100
LnoncarFF00b:   .word 0xff00
    .align 2
LnoncarNotFF00: .long 0xffff00ff
LnoncarTime:    .long _GetRaceTime
Lnoncar_push:   .long 0x3d6d7300, 0xbd4ccccd, 0x3ba3d70a
Lnoncar_back:   .long 0x3d4ccccd, 0xbba3d70a
    .size _MoveNonCar, . - _MoveNonCar
#endif

#ifdef C2_ASM_MoveAndCollideCar
! void MoveAndCollideCar(tCar_spec* car, br_scalar dt)
! r8 car, r9 car+0x12bc (torque 0, traction 8, keys 20, joystick 32 36,
! wheels 44; acc_force at -4), r10 car+0x133c (revs 4, target 8, gear 32,
! just changed 36, top gear 40, speed ratio 44, force ratio 48), r11 ci,
! r13 &omega, r14 key bits; fr12 dt, fr13 ts.  Frame: a vector.
! omega +/-= the vector at r15 when the key bit is set
.macro MCC_TURN bit, op
    mov.l   \bit, r1
    tst     r1, r14
    bt      98f
    mov     r13, r1
    mov     r15, r2
    fmov.s  @r1, fr3
    fmov.s  @r2+, fr0
    \op     fr0, fr3
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  @r1, fr3
    fmov.s  @r2+, fr0
    \op     fr0, fr3
    fmov.s  fr3, @r1
    add     #4, r1
    fmov.s  @r1, fr3
    fmov.s  @r2, fr0
    \op     fr0, fr3
    fmov.s  fr3, @r1
98:
.endm
! r15's vector = (fr4, fr2, fr0) made unit length with gZero over its length
.macro MCC_UNIT
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmov    fr0, fr5
    fmov    fr4, fr0
    fmac    fr0, fr4, fr1
    fmov    fr5, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Lmcc_tiny\@, r0
    fmov.s  @r0, fr3
    fcmp/gt fr3, fr1
    bf      1f
    mov.l   Lmcc_one\@, r1
    fmov.s  @r1, fr3
    fdiv    fr1, fr3
    fmov    fr5, fr1
    fmul    fr3, fr4
    fmul    fr3, fr2
    bra     2f
    fmul    fr3, fr1
.align 2
Lmcc_tiny\@: .long 0x34800000
Lmcc_one\@:  .long _gZero
1:  fldi0   fr2
    fldi1   fr4
    fmov    fr2, fr1
2:  mov     r15, r1
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr1, @r1
.endm
.macro MCC_SCALE_POSITION constant
    mova    \constant, r0
    fmov.s  @r0, fr2
    mov.l   @(16,r8), r1
    add     #80, r1
    fmov.s  @r1, fr1
    fmul    fr2, fr1
    fmov.s  fr1, @r1
    mov.l   @(16,r8), r1
    add     #84, r1
    fmov.s  @r1, fr1
    fmul    fr2, fr1
    fmov.s  fr1, @r1
    mov.l   @(16,r8), r1
    add     #88, r1
    fmov.s  @r1, fr1
    fmul    fr2, fr1
    fmov.s  fr1, @r1
.endm

.text
.align 2
.globl _MoveAndCollideCar
.type _MoveAndCollideCar, @function
_MoveAndCollideCar:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    sts.l   pr, @-r15
    add     #-12, r15
    mov     r4, r8
    mov     r4, r1
    add     #98, r1
    add     #98, r1
    fmov.s  @r1, fr12
    fldi0   fr1
    fcmp/gt fr1, fr12
    bt      1f
    fcmp/eq fr1, fr12
    bt      1f
    fmov    fr4, fr12
1:  fcmp/eq fr1, fr12
    bt      2f
    mov.l   Lmcc_flying, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      3f
    mov.l   Lmcc_view, r1
    mov.l   @r1, r1
    cmp/eq  r8, r1
    bf      3f
2:  bra     LmccReturn
    nop
3:  mov.w   Lmcc_skidding, r0
    mov     #0, r1
    mov.l   r1, @(r0,r8)
    mov.l   @(8,r8), r4
    mov.w   Lmcc_water, r0
    fmov.s  @(r0,r4), fr2
    mova    Lmcc_dry, r0
    fmov.s  @r0, fr1
    fcmp/eq fr1, fr2
    bt      4f
    mov.l   Lmcc_auto, r1
    jsr     @r1
    nop
4:  mov.l   Lmcc_munge, r1
    jsr     @r1
    mov.l   @(8,r8), r4
    MCC_SCALE_POSITION Lmcc_world
    mov.w   Lmcc_group_a, r9
    add     r8, r9
    mov.w   Lmcc_group_b, r10
    add     r8, r10
    mov.w   Lmcc_mode, r0
    mov.b   @(r0,r8), r0
    tst     r0, r0
    bt      LmccDriven
    bra     LmccFree
    extu.b  r0, r12
.align 2
Lmcc_flying:   .long _gCar_flying
Lmcc_view:     .long _gCar_to_view
Lmcc_auto:     .long _TestAutoSpecialVolume
Lmcc_munge:    .long _MungeSpecialVolume
Lmcc_dry:      .long 0x461c4000
Lmcc_world:    .long 0x40dccccd
Lmcc_skidding: .word 0x159c
Lmcc_water:    .word 0x250
Lmcc_group_a:  .word 0x12bc
Lmcc_group_b:  .word 0x133c
Lmcc_mode:     .word 0x18c8
.align 2
LmccDriven:
    mov.l   @(12,r8), r0
    mov     #6, r1
    cmp/hi  r1, r0
    bt      1f
    mov.l   Lmcc_force, r1
    mov     r8, r4
    jsr     @r1
    fmov    fr12, fr4
    bra     LmccPlace
    nop
1:  mov.l   Lmcc_flying2, r1
    mov.l   @r1, r1
    tst     r1, r1
    bt      2f
    cmp/eq  #8, r0
    bf      2f
    mov     r9, r1
    add     #-4, r1
    fldi0   fr1
    bra     3f
    fmov.s  fr1, @r1
2:  mov.l   Lmcc_engine, r1
    mov     r8, r4
    jsr     @r1
    fmov    fr12, fr4
3:  mov.l   Lmcc_force, r1
    mov     r8, r4
    jsr     @r1
    fmov    fr12, fr4
    ! road speed along the car, then the revs the gear would give
    mov.l   @(8,r8), r1
    mov.l   @(16,r8), r5
    add     #104, r1
    add     #68, r5
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r5+, fr2
    fmov.s  @r5+, fr3
    fmul    fr3, fr1
    fmac    fr0, fr2, fr1
    fmov.s  @r1, fr0
    fmov.s  @r5, fr2
    fmac    fr0, fr2, fr1
    mova    Lmcc_world2, r0
    fmov.s  @r0, fr2
    fneg    fr1
    fmul    fr2, fr1
    fmov    fr1, fr13
    mov.l   @(32,r10), r1
    tst     r1, r1
    bt/s    4f
    fldi0   fr2
    fmov    fr13, fr2
    mov     r10, r2
    add     #44, r2
    fmov.s  @r2, fr3
    fdiv    fr3, fr2
    lds     r1, fpul
    float   fpul, fr3
    fdiv    fr3, fr2
4:  mov     r10, r2
    add     #8, r2
    fmov.s  fr2, @r2
    fldi0   fr3
    fcmp/gt fr2, fr3
    bf      5f
    fmov.s  fr3, @r2
    mov     #0, r1
    mov.l   r1, @(32,r10)
5:  ! the torque left over turns the engine: fr5 base, fr2 spin force
    fmov.s  @r9, fr2
    mov     r10, r2
    add     #48, r2
    fmov.s  @r2, fr3
    fmul    fr3, fr2
    fmov    fr2, fr5
    mov.l   @(44,r9), r2
    tst     r2, r2
    bt      6f
    mov     r9, r2
    add     #-4, r2
    lds     r1, fpul
    float   fpul, fr4
    fmov.s  @r2, fr0
    fneg    fr4
    fmac    fr0, fr4, fr2
6:  mov     r10, r2
    add     #4, r2
    fmov.s  @r2, fr4
    mov.l   @(20,r9), r14
    tst     r1, r1
    bf      LmccInGear
    ! out of gear: engage first or reverse
    mov.l   Lmcc_idle, r2
    fmov.s  @r2, fr1
    fcmp/gt fr1, fr4
    bf      LmccNeutralSpin
    mov.l   Lmcc_brake, r2
    tst     r2, r14
    bf      LmccNeutralSpin
    mov.l   Lmcc_accelerate, r2
    tst     r2, r14
    bf      7f
    mov.l   @(32,r9), r2
    cmp/pl  r2
    bf      LmccNeutralSpin
7:  mov.l   Lmcc_countdown, r2
    mov.l   @r2, r2
    tst     r2, r2
    bf      LmccNeutralSpin
    mov     #1, r1
    fldi1   fr6
    mov.l   Lmcc_backwards, r2
    tst     r2, r14
    bt      8f
    mov     #-1, r1
    fneg    fr6
8:  mov.l   r1, @(32,r10)
    mov     r10, r2
    add     #44, r2
    fmov.s  @r2, fr3
    fmov    fr13, fr1
    fdiv    fr3, fr1
    fdiv    fr6, fr1
    mov     r10, r2
    add     #8, r2
    fmov.s  fr1, @r2
LmccNeutralSpin:
    bra     LmccSpin
    fmov    fr5, fr2
LmccInGear:
    mov     #1, r2
    cmp/gt  r2, r1
    bt      LmccSpin
    mov.l   Lmcc_dec, r2
    tst     r2, r14
    bf      9f
    mov.l   @(36,r9), r2
    cmp/pl  r2
    bf      LmccSpin
9:  fmov    fr13, fr1
    fabs    fr1
    fldi1   fr3
    fcmp/gt fr1, fr3
    bf      LmccSpin
    mov.l   Lmcc_idle, r2
    fmov.s  @r2, fr1
    fcmp/gt fr1, fr4
    bf      LmccSpin
    neg     r1, r1
    mov.l   r1, @(32,r10)
LmccSpin:
    mov     r10, r2
    add     #48, r2
    fmov.s  @r2, fr3
    fmov    fr2, fr0
    fdiv    fr3, fr0
    fmul    fr12, fr0
    mova    Lmcc_rate, r0
    fmov.s  @r0, fr1
    fmac    fr0, fr1, fr4
    mov.l   @(8,r9), r2
    tst     r2, r2
    bt      1f
    fldi0   fr1
    fcmp/gt fr1, fr2
    bf      1f
    mov     r10, r2
    add     #8, r2
    fmov.s  @r2, fr1
    fcmp/gt fr1, fr4
    bf      1f
    tst     r1, r1
    bt      1f
    mov.l   Lmcc_idle, r2
    fmov.s  @r2, fr2
    fcmp/gt fr2, fr1
    bf      1f
    fmov    fr1, fr4
1:  fldi0   fr1
    fcmp/gt fr4, fr1
    bt      2f
    fcmp/eq fr4, fr1
    bf      3f
2:  fmov    fr1, fr4
3:  mov     r10, r2
    add     #4, r2
    bra     LmccShiftUp
    fmov.s  fr4, @r2
.align 2
Lmcc_force:      .long _CalcForce
Lmcc_engine:     .long _CalcEngineForce
Lmcc_flying2:    .long _gCar_flying
Lmcc_idle:       .long _gF1000
Lmcc_countdown:  .long _gCountdown
Lmcc_brake:      .long 0x100000
Lmcc_accelerate: .long 0x40000
Lmcc_dec:        .long 0x80000
Lmcc_backwards:  .long 0x1000000
Lmcc_world2:     .long 0x40dccccd
Lmcc_rate:       .long 0x459c4000
LmccShiftUp:
    ! r1 gear, r3 wheel slip bit
    mov.w   Lmcc_slip, r0
    mov.l   @(r0,r8), r0
    tst     #2, r0
    bf      LmccShiftDown
    mov     r10, r2
    add     #8, r2
    mova    Lmcc_6000, r0
    fmov.s  @r0, fr3
1:  fmov.s  @r2, fr1
    fcmp/gt fr3, fr1
    bf      LmccShiftDown
    mov.l   @(40,r10), r3
    cmp/gt  r1, r3
    bf      LmccShiftDown
    cmp/pl  r1
    bf      LmccShiftDown
    mov.l   @(36,r10), r3
    tst     r3, r3
    bf      LmccShiftDown
    lds     r1, fpul
    float   fpul, fr2
    add     #1, r1
    lds     r1, fpul
    fmul    fr2, fr1
    float   fpul, fr2
    fdiv    fr2, fr1
    fmov.s  fr1, @r2
    bra     1b
    mov.l   r1, @(32,r10)
.align 2
Lmcc_6000: .long 0x45bb8000
Lmcc_slip: .word 0x11f8
.align 2
LmccShiftDown:
    mov     r10, r2
    add     #8, r2
    mova    Lmcc_3000, r0
    fmov.s  @r0, fr3
1:  mov     #1, r3
    cmp/gt  r3, r1
    bf      LmccStall
    fmov.s  @r2, fr1
    fcmp/gt fr1, fr3
    bf      LmccStall
    mov.l   @(36,r10), r3
    tst     r3, r3
    bf      LmccStall
    lds     r1, fpul
    float   fpul, fr2
    add     #-1, r1
    lds     r1, fpul
    fmul    fr2, fr1
    float   fpul, fr2
    fdiv    fr2, fr1
    fmov.s  fr1, @r2
    bra     1b
    mov.l   r1, @(32,r10)
LmccStall:
    ! fr4 revs, r2 &target, r1 gear, fr3 3000
    mova    Lmcc_200, r0
    fmov.s  @r0, fr1
    fcmp/gt fr4, fr1
    bf      1f
    fmov.s  @r2, fr2
    fcmp/gt fr2, fr1
    bf      1f
    mov     #1, r3
    cmp/gt  r3, r1
    bt      1f
    mov.l   Lmcc_accelerate2, r3
    tst     r3, r14
    bf      1f
    mov.l   @(32,r9), r3
    cmp/pl  r3
    bt      1f
    mov.l   @(36,r10), r3
    tst     r3, r3
    bf      1f
    mov     #0, r1
    mov.l   r1, @(32,r10)
1:  ! a gear change is over once the revs settle
    mov.l   @(36,r10), r3
    tst     r3, r3
    bt      3f
    mova    Lmcc_6000b, r0
    fmov.s  @r0, fr2
    fcmp/gt fr4, fr2
    bf      3f
    fcmp/gt fr1, fr4
    bf      3f
    mov     #1, r3
    cmp/gt  r3, r1
    bf      2f
    fcmp/gt fr3, fr4
    bt      2f
    fcmp/eq fr3, fr4
    bf      3f
2:  mov     #0, r3
    mov.l   r3, @(36,r10)
3:  mova    Lmcc_6000b, r0
    fmov.s  @r0, fr2
    fcmp/gt fr2, fr4
    bt      4f
    fcmp/eq fr2, fr4
    bf      6f
4:  mov.l   Lmcc_accelerate2, r3
    tst     r3, r14
    bf      5f
    mov.l   @(32,r9), r3
    cmp/pl  r3
    bf      6f
5:  mov     #0, r3
    bra     LmccPlace
    mov.l   r3, @(36,r10)
6:  bra     LmccPlace
    nop
.align 2
Lmcc_accelerate2: .long 0x40000
Lmcc_3000:        .long 0x453b8000
Lmcc_200:         .long 0x43480000
Lmcc_6000b:       .long 0x45bb8000
    ! a car that is flying or being steered by hand; r12 the mode
LmccFree:
    mov.l   @(8,r8), r11
    mov     r11, r1
    add     #118, r1
    add     #118, r1
    mov.b   @r1, r1
    tst     r1, r1
    bf      3f
    mova    Lmcc_10, r0
    fmov.s  @r0, fr1
    fmul    fr1, fr12
    mov     r11, r3
    add     #108, r3
    fmov.s  @r3, fr1
    mov.w   Lmcc_volume, r0
    mov.l   @(r0,r11), r1
    tst     r1, r1
    bt      2f
    mov.w   Lmcc_gravity, r0
    fmov.s  @(r0,r1), fr2
    fmul    fr2, fr12
2:  mova    Lmcc_over_world, r0
    fmov.s  @r0, fr2
    fmov    fr12, fr0
    fneg    fr0
    fmac    fr0, fr2, fr1
    fmov.s  fr1, @r3
3:  mov     r12, r0
    cmp/eq  #2, r0
    bt      4f
    bra     LmccPlace
    nop
4:  mov.l   Lmcc_camera, r1
    mov.l   @r1, r5
    add     #44, r5
    mov.l   @r11, r6
    add     #44, r6
    mov.l   Lmcc_apply, r1
    jsr     @r1
    mov     r15, r4
    mov     r15, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr0
    bra     5f
    nop
.align 2
Lmcc_camera:     .long _gCamera
Lmcc_apply:      .long _BrMatrix34TApplyV
Lmcc_10:         .long 0x41200000
Lmcc_over_world: .long 0x3e1467e2
Lmcc_volume:     .word 0x258
Lmcc_gravity:    .word 0x88
.align 2
5:  MCC_UNIT
    mov     r11, r13
    add     #116, r13
    mov.l   @(20,r9), r14
    MCC_TURN Lmcc_dec2, fadd
    mov.l   @(20,r9), r14
    MCC_TURN Lmcc_acc2, fsub
    mov.w   Lmcc_car_space, r1
    add     r11, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr2
    fmov.s  @r1, fr0
    bra     6f
    nop
.align 2
Lmcc_dec2:      .long 0x80000
Lmcc_acc2:      .long 0x40000
Lmcc_car_space: .word 0x1a8
.align 2
6:  MCC_UNIT
    mov.l   @(20,r9), r14
    MCC_TURN Lmcc_right, fadd
    mov.l   @(20,r9), r14
    MCC_TURN Lmcc_left, fsub
    mov.l   @(20,r9), r14
    mov.l   Lmcc_brake2, r1
    tst     r1, r14
    bt      LmccPlace
    fldi0   fr1
    mov     r13, r1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  fr1, @r1
    add     #4, r1
    bra     LmccPlace
    fmov.s  fr1, @r1
.align 2
Lmcc_right:  .long 0x20000
Lmcc_left:   .long 0x10000
Lmcc_brake2: .long 0x100000
LmccPlace:
    MCC_SCALE_POSITION Lmcc_inverse
    mov.l   @(8,r8), r5
    mov.w   Lmcc_matrix, r6
    add     r5, r6
    add     #20, r5
    mov     r8, r4
    mov.l   Lmcc_point, r1
    jsr     @r1
    add     #76, r4
    mov     #0, r9
1:  mov     r9, r5
    mov.l   Lmcc_skid, r1
    jsr     @r1
    mov     r8, r4
    add     #1, r9
    mov     r9, r0
    cmp/eq  #4, r0
    bf      1b
LmccReturn:
    add     #12, r15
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
.align 2
Lmcc_inverse: .long 0x3e1467e2
Lmcc_point:   .long _BrMatrix34ApplyP
Lmcc_skid:    .long _SkidMark
Lmcc_matrix:  .word 0x8c
.align 2
.size _MoveAndCollideCar, . - _MoveAndCollideCar
#endif
