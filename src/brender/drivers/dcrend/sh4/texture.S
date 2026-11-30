! Texture conversion for the maps the game updates while it runs.

    .text

#ifdef C2_ASM_DCTwiddle565Block
! void DCTwiddle565Block(const br_uint_16* top,     r4
!                        const br_uint_16* bottom,  r5
!                        br_uint_8* dst,            r6  4-byte aligned (video memory)
!                        const br_uint_32* spread,  r7
!                        int n)                     @r15, > 0
! RGB565 to ARGB1555 (0 stays transparent), two rows of a block at once, written
! twiddled. C reference in ../sbuffer.c
    .align 2
    .globl _DCTwiddle565Block
    .type _DCTwiddle565Block, @function
_DCTwiddle565Block:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    mov.l   r11, @-r15
    mov.l   @(16,r15), r3       ! n
    mov.l   .Lrg, r8
    mov.l   .Lb, r9
    mov.l   .La, r10
1:  mov.w   @r4+, r0
    mov.w   @r5+, r1
    extu.w  r0, r0
    shll16  r1
    or      r1, r0              ! r0 = top | bottom << 16
    mov     r0, r1
    shlr    r1
    mov     r0, r2
    and     r8, r1
    and     r9, r2
    or      r10, r1
    extu.w  r0, r11
    or      r2, r1              ! r1 = both converted
    tst     r11, r11
    bf      2f
    shlr16  r1                  ! the top texel was 0
    shll16  r1
2:  shlr16  r0
    tst     r0, r0
    bf      3f
    extu.w  r1, r1              ! the bottom texel was 0
3:  mov.l   @r7+, r0
    shll2   r0
    dt      r3
    bf/s    1b
    mov.l   r1, @(r0,r6)        ! (delay slot)
    mov.l   @r15+, r11
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
    .align 2
.Lrg:
    .long   0x7fe07fe0
.Lb:
    .long   0x001f001f
.La:
    .long   0x80008000
    .size _DCTwiddle565Block, .-_DCTwiddle565Block
#endif

#ifdef C2_ASM_DCTwiddle16Block
! void DCTwiddle16Block(top r4, bottom r5, dst r6, spread r7, int n @r15 > 0)
! as DCTwiddle565Block, texels copied unchanged. C reference in ../sbuffer.c
    .align 2
    .globl _DCTwiddle16Block
    .type _DCTwiddle16Block, @function
_DCTwiddle16Block:
    mov.l   @r15, r3            ! n
1:  mov.w   @r4+, r0
    mov.w   @r5+, r1
    extu.w  r0, r0
    shll16  r1
    or      r0, r1
    mov.l   @r7+, r0
    shll2   r0
    dt      r3
    bf/s    1b
    mov.l   r1, @(r0,r6)        ! (delay slot)
    rts
    nop
    .size _DCTwiddle16Block, .-_DCTwiddle16Block
#endif
