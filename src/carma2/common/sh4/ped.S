! Pedestrians: SH4 versions of routines in pedestrn.c

#ifdef C2_ASM_SetCharacterDirection
! void SetCharacterDirection(tPed_character_instance* ped, br_vector3* dir,
!                            br_vector3* up)
! r8 ped, r9 dir, r10 up, r11 character matrix, r12 ped+0x8c, r13 move,
! r14 address of ped->field_0xbc.  Frame (304): 0 position, 12 keep,
! 16 dir, 28 up, 40 cross, 52 move axis, 64 rotation axis, 76 axis on plane,
! 88 its unit direction, 100 dir on plane, 112 inverse, 160 whole matrix,
! 208 and 256 two rotations
.macro SCD_AT offset, reg
    mov     r15, \reg
    add     #\offset, \reg
.endm
.macro SCD_FAR first, second, reg
    mov     r15, \reg
    add     #\first, \reg
    add     #\second, \reg
.endm
! (fr4, fr2, fr5) made unit length in (fr4, fr2, fr6), else (1, 0, 0)
.macro SCD_UNIT
    fmov    fr2, fr1
    fmul    fr2, fr1
    fmov    fr4, fr0
    fmac    fr0, fr4, fr1
    fmov    fr5, fr0
    fmac    fr0, fr0, fr1
    fsqrt   fr1
    mova    Lscd_tiny\@, r0
    fmov.s  @r0, fr3
    fcmp/gt fr3, fr1
    bf      1f
    fldi1   fr3
    fdiv    fr1, fr3
    fmul    fr3, fr4
    fmul    fr3, fr2
    fmov    fr3, fr6
    bra     2f
    fmul    fr5, fr6
.align 2
Lscd_tiny\@: .long 0x34800000
1:  fldi1   fr4
    fldi0   fr2
    fldi0   fr6
2:
.endm
.macro SCD_LOAD3 reg
    fmov.s  @\reg+, fr4
    fmov.s  @\reg+, fr2
    fmov.s  @\reg, fr5
.endm
.macro SCD_STORE3 offset
    SCD_AT  \offset, r1
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr6, @r1
.endm
! fr4 = dot of the frame vectors at two offsets
.macro SCD_DOT a, b
    SCD_AT  \a, r1
    SCD_AT  \b, r2
    add     #4, r1
    add     #4, r2
    fmov.s  @r1, fr4
    fmov.s  @r2, fr0
    fmul    fr0, fr4
    add     #-4, r1
    add     #-4, r2
    fmov.s  @r1, fr0
    fmov.s  @r2, fr1
    fmac    fr0, fr1, fr4
    add     #8, r1
    add     #8, r2
    fmov.s  @r1, fr0
    fmov.s  @r2, fr1
    fmac    fr0, fr1, fr4
.endm

.text
.align 2
.globl _SetCharacterDirection
.type _SetCharacterDirection, @function
_SetCharacterDirection:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    mov.l   r13, @-r15
    mov.l   r14, @-r15
    sts.l   pr, @-r15
    add     #-128, r15
    add     #-128, r15
    add     #-48, r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov.b   @(7,r8), r0
    cmp/pz  r0
    bf      1f
    mov     r0, r13
    mov.l   @(20,r8), r0
    tst     #4, r0
    bt      2f
    mov.l   Lscd_replay, r1
    mov.l   @r1, r1
    tst     r1, r1
    bf      2f
1:  bra     LscdReturn
    nop
.align 2
Lscd_replay: .long _gPed_676914
2:  mov.w   Lscd_8c, r12
    add     r8, r12
    tst     r9, r9
    bf      3f
    mov     r12, r9
    add     #52, r9
    mov     r9, r10
    add     #12, r10
    bra     LscdMove
    mov     #1, r1
3:  ! keep the new direction and up vector
    mov     r9, r1
    SCD_LOAD3 r1
    SCD_UNIT
    mov     r12, r1
    add     #52, r1
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr6, @r1
    mov     r10, r2
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2+, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r2, fr1
    fmov.s  fr1, @r1
    mov     #0, r1
LscdMove:
    mov.l   r1, @(12,r15)
    mov     r13, r0
    shll2   r0
    add     r0, r0
    mov.l   @r8, r5
    mov.l   @(40,r5), r5
    mov     r5, r4
    add     #64, r4
    mov.l   @r4, r4
    add     r0, r4
    mov.l   @(4,r4), r13
    mov.w   Lscd_bc, r14
    add     r8, r14
    mov.b   @(4,r8), r0
    cmp/pz  r0
    bt      1f
    mov     r8, r11
    bra     3f
    add     #44, r11
1:  mov.l   @(44,r14), r11
    tst     r11, r11
    bf      3f
    mov.l   @(48,r5), r6
    shll2   r0
    add     r0, r0
    add     r6, r0
    mov.l   @(4,r0), r6
    mov.l   @r6, r11
    add     #44, r11
3:  SCD_AT  112, r4
    mov.l   Lscd_inverse, r1
    jsr     @r1
    mov     r12, r5
    ! take the position out while the rotation is built
    mov     r11, r1
    add     #36, r1
    mov     r15, r2
    fldi0   fr1
    fmov.s  @r1, fr0
    fmov.s  fr1, @r1
    fmov.s  fr0, @r2
    add     #4, r1
    add     #4, r2
    fmov.s  @r1, fr0
    fmov.s  fr1, @r1
    fmov.s  fr0, @r2
    add     #4, r1
    add     #4, r2
    fmov.s  @r1, fr0
    fmov.s  fr1, @r1
    fmov.s  fr0, @r2
    SCD_FAR 100, 60, r4
    mov     r11, r5
    SCD_AT  112, r6
    mov.l   Lscd_mul, r1
    jsr     @r1
    nop
    mov     r10, r1
    SCD_LOAD3 r1
    SCD_UNIT
    SCD_STORE3 28
    mov     r9, r1
    SCD_LOAD3 r1
    SCD_UNIT
    SCD_STORE3 16
    mov     r13, r1
    add     #64, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr3
    fmov.s  @r1, fr6
    mov.l   @r14, r1
    tst     r1, r1
    bt      LscdPlain
    ! blend the move's axis with the morph's
    fmov.s  @r1, fr2
    add     #32, r1
    fldi1   fr5
    fmov    fr5, fr1
    fsub    fr2, fr1
    fmov    fr4, fr0
    fmov.s  @r1+, fr4
    fmul    fr1, fr4
    fmac    fr0, fr2, fr4
    fmov    fr3, fr0
    fmov.s  @r1+, fr3
    fmul    fr1, fr3
    fmac    fr0, fr2, fr3
    fmov.s  @r1, fr7
    fmul    fr7, fr1
    fmov    fr6, fr0
    fmac    fr0, fr2, fr1
    fmov    fr1, fr5
    fmov    fr3, fr2
    SCD_UNIT
    bra     LscdAxis
    nop
LscdPlain:
    fmov    fr3, fr2
LscdAxis:
    SCD_STORE3 52
    bra     4f
    nop
.align 2
Lscd_inverse: .long _BrMatrix34Inverse
Lscd_mul:     .long _BrMatrix34Mul
Lscd_8c:      .word 0x8c
Lscd_bc:      .word 0xbc
.align 2
4:  mov.l   Lscd_drop, r14
    SCD_AT  16, r4
    SCD_AT  28, r5
    SCD_AT  100, r6
    jsr     @r14
    nop
    SCD_AT  52, r4
    SCD_AT  28, r5
    SCD_AT  76, r6
    jsr     @r14
    nop
    SCD_AT  100, r1
    SCD_LOAD3 r1
    SCD_UNIT
    SCD_STORE3 88
    SCD_AT  76, r1
    SCD_LOAD3 r1
    SCD_UNIT
    SCD_STORE3 76
    SCD_AT  40, r4
    SCD_AT  76, r5
    mov.l   Lscd_orthogonal, r1
    SCD_AT  88, r6
    jsr     @r1
    nop
    SCD_AT  40, r1
    SCD_LOAD3 r1
    SCD_UNIT
    SCD_STORE3 64
    SCD_DOT 88, 76
    mov     r12, r4
    mov.l   Lscd_rotate, r1
    SCD_AT  64, r5
    jsr     @r1
    nop
    ! tilt towards the up vector
    SCD_AT  28, r1
    fmov.s  @r1, fr4
    fneg    fr4
    fldi0   fr2
    add     #8, r1
    fmov.s  @r1, fr5
    SCD_AT  40, r1
    fmov.s  fr4, @r1
    add     #4, r1
    fmov.s  fr2, @r1
    add     #4, r1
    fmov.s  fr5, @r1
    SCD_UNIT
    fldi0   fr2
    SCD_STORE3 64
    SCD_AT  32, r1
    fmov.s  @r1, fr4
    SCD_FAR 104, 104, r4
    mov.l   Lscd_rotate, r1
    SCD_AT  64, r5
    jsr     @r1
    nop
    mov     r12, r4
    mov.l   Lscd_pre, r1
    SCD_FAR 104, 104, r5
    jsr     @r1
    nop
    SCD_AT  40, r4
    SCD_AT  88, r5
    mov.l   Lscd_cross, r1
    SCD_AT  16, r6
    jsr     @r1
    nop
    SCD_AT  40, r1
    SCD_LOAD3 r1
    SCD_UNIT
    SCD_STORE3 64
    SCD_DOT 88, 16
    SCD_FAR 127, 127, r4
    add     #2, r4
    mov.l   Lscd_rotate, r1
    SCD_AT  64, r5
    jsr     @r1
    nop
    mov     r8, r4
    add     #92, r4
    mov     r12, r5
    SCD_FAR 127, 127, r6
    mov.l   Lscd_mul2, r1
    jsr     @r1
    add     #2, r6
    SCD_FAR 100, 60, r4
    mov.l   Lscd_post, r1
    jsr     @r1
    mov     r12, r5
    ! put the position back
    SCD_FAR 98, 98, r1
    mov     r15, r2
    fmov.s  @r1, fr1
    fmov.s  @r2+, fr0
    fadd    fr0, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fmov.s  @r2+, fr0
    fadd    fr0, fr1
    fmov.s  fr1, @r1
    add     #4, r1
    fmov.s  @r1, fr1
    fmov.s  @r2, fr0
    fadd    fr0, fr1
    fmov.s  fr1, @r1
    mov     r11, r4
    mov.l   Lscd_normalise, r1
    SCD_FAR 100, 60, r5
    jsr     @r1
    nop
    mov.l   @(12,r15), r1
    tst     r1, r1
    bf      LscdReturn
    mov     r8, r4
    mov     #3, r5
    mov.l   Lscd_bones, r1
    jsr     @r1
    mov     #0, r6
LscdReturn:
    add     #127, r15
    add     #127, r15
    add     #50, r15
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
Lscd_drop:       .long _DropPointOntoPlane
Lscd_orthogonal: .long _OrthogonalVector
Lscd_rotate:     .long _DRMatrix34RotateCos
Lscd_pre:        .long _BrMatrix34Pre
Lscd_cross:      .long _DRVector3SafeCross
Lscd_mul2:       .long _BrMatrix34Mul
Lscd_post:       .long _BrMatrix34Post
Lscd_normalise:  .long _BrMatrix34LPNormalise
Lscd_bones:      .long _SetCharacterBonePositions
.size _SetCharacterDirection, . - _SetCharacterDirection
#endif
