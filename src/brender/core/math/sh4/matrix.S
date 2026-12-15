! br_matrix34 operations (Dreamcast). C reference: ../matrix34.c
! The same FMUL / FMAC chain per element as GCC makes of BR_MAC3 (middle
! product first, then the first and third accumulated), so results are bit
! identical: the game's physics runs through these. No FTRV here (less precise).
! Overlapping arguments go to the C version (name + C), whose load/store order
! callers may depend on.
! Assumes FPSCR.PR=0 and FPSCR.SZ=0 (the KOS -m4-single-only default).

    .text

! continue below if [\a, \a+\asize) and [\b, \b+\bsize) are apart, else C
    .macro APART a, asize, b, bsize, fallback
    mov     \a, r0
    sub     \b, r0
    add     #\asize - 1, r0
    mov     #\asize + \bsize - 1, r1
    cmp/hs  r1, r0              ! T: apart
    bf      \fallback
    .endm

#ifdef C2_ASM_BrMatrix34Mul
! void BrMatrix34Mul(br_matrix34* A, const br_matrix34* B, const br_matrix34* C)
    ! one row of A: fr4-fr6 the row of B, fr7-fr15 the 3x3 of C by columns
    .macro MULROW
    fmov.s  @r5+, fr4
    fmov.s  @r5+, fr5
    fmov.s  @r5+, fr6
    fmov    fr8, fr1
    fmov    fr11, fr2
    fmov    fr14, fr3
    fmul    fr5, fr1
    fmul    fr5, fr2
    fmul    fr5, fr3
    fmov    fr4, fr0
    fmac    fr0, fr7, fr1
    fmac    fr0, fr10, fr2
    fmac    fr0, fr13, fr3
    fmov    fr6, fr0
    fmac    fr0, fr9, fr1
    fmac    fr0, fr12, fr2
    fmac    fr0, fr15, fr3
    .endm

    .macro MULSTORE
    fmov.s  fr3, @-r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    add     #24, r4             ! end of the next row
    .endm

    .align 2
    .globl _BrMatrix34Mul
    .type _BrMatrix34Mul, @function
_BrMatrix34Mul:
    APART   r4, 48, r5, 48, 8f
    APART   r4, 48, r6, 48, 8f
    fmov.s  fr12, @-r15         ! fr12-fr15 are callee-saved
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    fmov.s  @r6+, fr7
    fmov.s  @r6+, fr10
    fmov.s  @r6+, fr13
    fmov.s  @r6+, fr8
    fmov.s  @r6+, fr11
    fmov.s  @r6+, fr14
    fmov.s  @r6+, fr9
    fmov.s  @r6+, fr12
    fmov.s  @r6+, fr15          ! r6: the translation of C
    add     #12, r4             ! each row is stored backwards
    MULROW
    MULSTORE
    MULROW
    MULSTORE
    MULROW
    MULSTORE
    MULROW
    fmov.s  @r6+, fr0
    fadd    fr0, fr1
    fmov.s  @r6+, fr0
    fadd    fr0, fr2
    fmov.s  @r6, fr0
    fadd    fr0, fr3
    MULSTORE
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    rts
    fmov.s  @r15+, fr12         ! (delay slot)
8:  mov.l   9f, r0
    jmp     @r0
    nop
    .align 2
9:  .long   _BrMatrix34MulC
    .size _BrMatrix34Mul, .-_BrMatrix34Mul
#endif

! fr1 = B . (the C elements in fr7, fr1, fr8), B in fr4-fr6
    .macro DOT3
    fmul    fr5, fr1
    fmov    fr4, fr0
    fmac    fr0, fr7, fr1
    fmov    fr6, fr0
    fmac    fr0, fr8, fr1
    .endm

    .macro VSTORE
    fmov.s  fr1, @r4
    add     #4, r4
    .endm

! A(j) = B . column j of C; \point adds the translation
    .macro APPLY name, point
    .align 2
    .globl _\name
    .type _\name, @function
_\name:
    APART   r4, 12, r5, 12, 8f
    APART   r4, 12, r6, 48, 8f
    fmov.s  @r5+, fr4
    fmov.s  @r5+, fr5
    fmov.s  @r5, fr6
    mov     r6, r1
    add     #12, r1
    mov     r6, r2
    add     #24, r2
    mov     r6, r3
    add     #36, r3
    .rept 3
    fmov.s  @r6+, fr7
    fmov.s  @r1+, fr1
    fmov.s  @r2+, fr8
    DOT3
    .if \point
    fmov.s  @r3+, fr0
    fadd    fr0, fr1
    .endif
    VSTORE
    .endr
    rts
    nop
8:  mov.l   9f, r0
    jmp     @r0
    nop
    .align 2
9:  .long   _\name\()C
    .size _\name, .-_\name
    .endm

! A(j) = B . row j of C, translation ignored
    .macro TAPPLY name
    .align 2
    .globl _\name
    .type _\name, @function
_\name:
    APART   r4, 12, r5, 12, 8f
    APART   r4, 12, r6, 48, 8f
    fmov.s  @r5+, fr4
    fmov.s  @r5+, fr5
    fmov.s  @r5, fr6
    .rept 3
    fmov.s  @r6+, fr7
    fmov.s  @r6+, fr1
    fmov.s  @r6+, fr8
    DOT3
    VSTORE
    .endr
    rts
    nop
8:  mov.l   9f, r0
    jmp     @r0
    nop
    .align 2
9:  .long   _\name\()C
    .size _\name, .-_\name
    .endm

#ifdef C2_ASM_BrMatrix34ApplyP
    APPLY   BrMatrix34ApplyP, 1
#endif
#ifdef C2_ASM_BrMatrix34ApplyV
    APPLY   BrMatrix34ApplyV, 0
#endif
#ifdef C2_ASM_BrMatrix34TApplyP
    TAPPLY  BrMatrix34TApplyP
#endif
#ifdef C2_ASM_BrMatrix34TApplyV
    TAPPLY  BrMatrix34TApplyV
#endif

! mattmp1 = Mul(...), then mat = mattmp1, as the C versions do. \post: mat * A,
! else A * mat. Overlap with mattmp1 is handled by BrMatrix34Mul itself.
    .macro PREPOST name, post
    .align 2
    .globl _\name
    .type _\name, @function
_\name:
    sts.l   pr, @-r15
    mov.l   r4, @-r15
    .if \post
    mov     r5, r6
    mov     r4, r5
    .else
    mov     r4, r6
    .endif
    mov.l   7f, r0
    mov.l   6f, r4              ! not in the slot: a PC relative load there
    jsr     @r0                 ! is an illegal slot instruction (EXPEVT 1a0)
    nop
    mov.l   @r15+, r1           ! mat
    mov.l   6f, r0
    .rept 3
    fmov.s  @r0+, fr0
    fmov.s  @r0+, fr1
    fmov.s  @r0+, fr2
    fmov.s  @r0+, fr3
    add     #16, r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    fmov.s  fr0, @-r1
    add     #16, r1
    .endr
    lds.l   @r15+, pr
    rts
    nop
    .align 2
6:  .long   _mattmp1
7:  .long   _BrMatrix34Mul
    .size _\name, .-_\name
    .endm

#ifdef C2_ASM_BrMatrix34Pre
    PREPOST BrMatrix34Pre, 0
#endif
#ifdef C2_ASM_BrMatrix34Post
    PREPOST BrMatrix34Post, 1
#endif

#ifdef C2_ASM_BrMatrix34Inverse
! float BrMatrix34Inverse(br_matrix34* B, const br_matrix34* A)
! a00..a22 in fr4..fr12, fr13/fr14 the positive and negative parts, fr1 det,
! fr15 1/det. The 3x3 result is built on the stack: B may be A.
    .macro ACCUM
    fldi0   fr0
    fcmp/gt fr0, fr1
    bt      1f
    fcmp/eq fr0, fr1
    bt      1f
    bra     2f
    fadd    fr1, fr14
1:  fadd    fr1, fr13
2:
    .endm
    .macro TERM a, b, c, negate
    fmov    \a, fr1
    .if \negate
    fneg    fr1
    .endif
    fmul    \b, fr1
    fmul    \c, fr1
    ACCUM
    .endm
    ! \out = (-(\a * \b) + \c * \d) [negated] * idet, stored at \off
    .macro COF off, out, a, b, c, d, negate
    fmov    \a, \out
    fmul    \b, \out
    fneg    \out
    fmov    \c, fr0
    fmac    fr0, \d, \out
    .if \negate
    fneg    \out
    .endif
    fmul    fr15, \out
    mov     #\off, r0
    fmov.s  \out, @(r0,r15)
    .endm
    ! \out = a31 * B1k + a30 * B0k + a32 * B2k, negated
    .macro TRANS out, k
    mov     #12+\k, r0
    fmov.s  @(r0,r15), \out
    fmul    fr5, \out
    mov     #\k, r0
    fmov.s  @(r0,r15), fr8
    fmov    fr4, fr0
    fmac    fr0, fr8, \out
    mov     #24+\k, r0
    fmov.s  @(r0,r15), fr8
    fmov    fr6, fr0
    fmac    fr0, fr8, \out
    fneg    \out
    .endm

    .align 5
    .globl _BrMatrix34Inverse
    .type _BrMatrix34Inverse, @function
_BrMatrix34Inverse:
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    add     #-36, r15
    mov     r5, r1
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr8
    fmov.s  @r1+, fr9
    fmov.s  @r1+, fr10
    fmov.s  @r1+, fr11
    fmov.s  @r1, fr12
    fldi0   fr13
    fldi0   fr14
    TERM    fr4, fr8, fr12, 0
    TERM    fr5, fr9, fr10, 0
    TERM    fr6, fr7, fr11, 0
    TERM    fr6, fr8, fr10, 1
    TERM    fr5, fr7, fr12, 1
    TERM    fr4, fr9, fr11, 1
    fmov    fr13, fr1
    fadd    fr14, fr1           ! det
    fmov    fr1, fr0
    fabs    fr0
    mova    3f, r0
    fmov.s  @r0, fr2
    fcmp/gt fr0, fr2            ! |det| <= 1e-15
    bt      4f
    fcmp/eq fr0, fr2
    bt      4f
    fsub    fr14, fr13
    fmov    fr1, fr0
    fdiv    fr13, fr0
    fabs    fr0
    fcmp/gt fr0, fr2            ! |det / (pos - neg)| < 1e-15
    bf      5f
4:  bra     9f
    fldi0   fr0
    .align 2
3:  .long   0x26901D7D          ! 1e-15
5:  fldi1   fr15
    fdiv    fr1, fr15
    COF     0, fr2, fr9, fr11, fr8, fr12, 0
    COF     12, fr3, fr9, fr10, fr7, fr12, 1
    COF     24, fr13, fr8, fr10, fr7, fr11, 0
    COF     4, fr14, fr6, fr11, fr5, fr12, 1
    COF     16, fr2, fr6, fr10, fr4, fr12, 0
    COF     28, fr3, fr10, fr5, fr4, fr11, 1
    fmov    fr6, fr13           ! B02 = (a01 a12 - a02 a11) idet
    fneg    fr13
    fmul    fr8, fr13
    fmov    fr5, fr0
    fmul    fr9, fr0
    fadd    fr0, fr13
    fmul    fr15, fr13
    mov     #8, r0
    fmov.s  fr13, @(r0,r15)
    fmov    fr4, fr14           ! B12 = -(a00 a12 - a02 a10) idet
    fmul    fr9, fr14
    fmov    fr6, fr0
    fmul    fr7, fr0
    fsub    fr0, fr14
    fneg    fr14
    fmul    fr15, fr14
    mov     #20, r0
    fmov.s  fr14, @(r0,r15)
    fmov    fr5, fr12           ! B22 = (a00 a11 - a01 a10) idet
    fneg    fr12
    fmul    fr7, fr12
    fmov    fr4, fr0
    fmul    fr8, fr0
    fadd    fr0, fr12
    fmul    fr15, fr12
    mov     #32, r0
    fmov.s  fr12, @(r0,r15)
    mov     r5, r1
    add     #36, r1
    fmov.s  @r1+, fr4           ! the translation of A
    fmov.s  @r1+, fr5
    fmov.s  @r1, fr6
    TRANS   fr7, 0
    TRANS   fr9, 4
    TRANS   fr10, 8
    mov     r15, r1
    mov     r4, r2
    .rept 9
    mov.l   @r1+, r0
    mov.l   r0, @r2
    add     #4, r2
    .endr
    add     #12, r2
    fmov.s  fr10, @-r2
    fmov.s  fr9, @-r2
    fmov.s  fr7, @-r2
    fmov    fr1, fr0
9:  add     #36, r15
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    rts
    fmov.s  @r15+, fr12
    .size _BrMatrix34Inverse, .-_BrMatrix34Inverse
#endif

#ifdef C2_ASM_BrMatrix34LPNormalise
! void BrMatrix34LPNormalise(br_matrix34* A, const br_matrix34* B)
    .align 5
    .globl _BrMatrix34LPNormalise
    .type _BrMatrix34LPNormalise, @function
_BrMatrix34LPNormalise:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   r12, @-r15
    sts.l   pr, @-r15
    mov     r4, r8
    mov     r5, r9
    mov     r4, r10
    add     #24, r10             ! A row 2
    mov.l   1f, r12
    mov.l   2f, r11
    mov     r10, r4
    jsr     @r12                 ! normalise B row 2
    add     #24, r5
    mov     r8, r4
    mov     r9, r5
    add     #12, r5
    jsr     @r11                 ! A0 = B1 x A2
    mov     r10, r6
    mov     r8, r4
    jsr     @r12
    mov     r8, r5
    mov     r8, r4
    add     #12, r4
    mov     r10, r5
    jsr     @r11                 ! A1 = A2 x A0
    mov     r8, r6
    add     #36, r9
    add     #36, r8
    fmov.s  @r9+, fr0
    fmov.s  fr0, @r8
    add     #4, r8
    fmov.s  @r9+, fr0
    fmov.s  fr0, @r8
    add     #4, r8
    fmov.s  @r9, fr0
    fmov.s  fr0, @r8
    lds.l   @r15+, pr
    mov.l   @r15+, r12
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
1:  .long   _BrVector3Normalise
2:  .long   _BrVector3Cross
    .size _BrMatrix34LPNormalise, .-_BrMatrix34LPNormalise
#endif

#ifndef C2_TRANSLATE_BODY
#define C2_TRANSLATE_BODY
    .macro TRANSLATE_BODY
    add     #48, r4
    fmov.s  fr6, @-r4
    fmov.s  fr5, @-r4
    fmov.s  fr4, @-r4
    fldi1   fr2
    fldi0   fr1
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr2, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr1, @-r4
    fmov.s  fr2, @-r4
    .endm
#endif

#ifdef C2_ASM_BrMatrix34Translate
! void BrMatrix34Translate(br_matrix34* mat, float dx, float dy, float dz)
    .align 5
    .globl _BrMatrix34Translate
    .type _BrMatrix34Translate, @function
_BrMatrix34Translate:
    TRANSLATE_BODY
    rts
    nop
    .size _BrMatrix34Translate, .-_BrMatrix34Translate
#endif

#ifdef C2_ASM_BrMatrix34PreTranslate
! void BrMatrix34PreTranslate(br_matrix34* mat, float x, float y, float z)
    .align 5
    .globl _BrMatrix34PreTranslate
    .type _BrMatrix34PreTranslate, @function
_BrMatrix34PreTranslate:
    mov.l   r8, @-r15
    sts.l   pr, @-r15
    mov     r4, r8
    mov.l   2f, r4               ! mattmp2 = translation
    TRANSLATE_BODY
    mov     r4, r5
    mov.l   1f, r4
    mov.l   3f, r1
    jsr     @r1                  ! mattmp1 = mattmp2 * mat
    mov     r8, r6
    mov.l   1f, r1
    .irp r, fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11
    fmov.s  @r1+, \r
    .endr
    add     #48, r8
    .irp r, fr11, fr10, fr9, fr8, fr7, fr6, fr5, fr4, fr3, fr2, fr1, fr0
    fmov.s  \r, @-r8
    .endr
    lds.l   @r15+, pr
    rts
    mov.l   @r15+, r8
    .align 2
1:  .long   _mattmp1
2:  .long   _mattmp2
3:  .long   _BrMatrix34Mul
    .size _BrMatrix34PreTranslate, .-_BrMatrix34PreTranslate
#endif
