/*
 * The 2D layer: clearing it to the key colour, and skipping on upload the
 * 16-pixel blocks that are still key colour and already transparent in video
 * memory (most of them). C references in ../video.c
 */
    .text

#ifdef C2_ASM_DCScanClear
! int DCScanClear(const br_uint_32* row,   r4  start of the source row (4-byte aligned)
!                 const br_uint_32* clear, r5  one bit per block: transparent in video memory
!                 int x,                   r6  first block
!                 int blocks)              r7
! Returns the first block >= x that is not (all key colour and clear), or blocks.
    .align 2
    .globl _DCScanClear
    .type _DCScanClear, @function
_DCScanClear:
    mov.l   .Lkey, r3
    mov     r6, r0
    shll2   r0
    shll2   r0
    shll    r0
    add     r0, r4              ! block x, 32 bytes each
1:  cmp/ge  r7, r6
    bt      3f
    mov     r6, r0              ! clear[x >> 5] >> (x & 31)
    shlr2   r0
    shlr2   r0
    shlr    r0
    shll2   r0
    mov.l   @(r0,r5), r1
    mov     r6, r0
    and     #31, r0
    neg     r0, r2
    shld    r2, r1
    mov     r1, r0
    tst     #1, r0
    bt      3f
    mov     r4, r0
    add     #64, r0
    pref    @r0
    mov.l   @r4+, r0
    mov.l   @r4+, r1
    cmp/eq  r3, r0
    bf      3f
    cmp/eq  r3, r1
    bf      3f
    mov.l   @r4+, r0
    mov.l   @r4+, r1
    cmp/eq  r3, r0
    bf      3f
    cmp/eq  r3, r1
    bf      3f
    mov.l   @r4+, r0
    mov.l   @r4+, r1
    cmp/eq  r3, r0
    bf      3f
    cmp/eq  r3, r1
    bf      3f
    mov.l   @r4+, r0
    mov.l   @r4+, r1
    cmp/eq  r3, r0
    bf      3f
    cmp/eq  r3, r1
    bf      3f
    bra     1b
    add     #1, r6              ! (delay slot)
3:  rts
    mov     r6, r0              ! (delay slot)
    .align 2
.Lkey:
    .long   0xf81ff81f          ! DC_OVERLAY_KEY twice (video.c checks it)
    .size _DCScanClear, .-_DCScanClear
#endif

#ifdef C2_ASM_DCFillKeyLines
! void DCFillKeyLines(br_uint_32* line,  r4  32-byte aligned
!                     int lines)         r5  32 bytes each, at least 1
! Lines are allocated without being read, then stored as four pairs.
    .align 2
    .globl _DCFillKeyLines
    .type _DCFillKeyLines, @function
_DCFillKeyLines:
    mov.l   .Lfillkey, r0
    lds     r0, fpul
    fsts    fpul, fr0
    fsts    fpul, fr1
    fschg                       ! fmov moves pairs
1:  movca.l r0, @r4
    add     #32, r4             ! stores run backwards through the line
    fmov    dr0, @-r4
    fmov    dr0, @-r4
    fmov    dr0, @-r4
    dt      r5
    fmov    dr0, @-r4
    bf/s    1b
    add     #32, r4             ! (delay slot) next line
    rts
    fschg                       ! (delay slot)
    .align 2
.Lfillkey:
    .long   0xf81ff81f          ! DC_OVERLAY_KEY twice (video.c checks it)
    .size _DCFillKeyLines, .-_DCFillKeyLines
#endif

#ifdef C2_ASM_DCSumWords
! br_uint_32 DCSumWords(const br_uint_32* p,  r4  4-byte aligned
!                       int words,            r5
!                       br_uint_32 sum)       r6
! a += *p++, b += a for every word; returns a ^ swap(b). C reference in ../sbuffer.c
    .align 2
    .globl _DCSumWords
    .type _DCSumWords, @function
_DCSumWords:
    cmp/pl  r5
    mov     r6, r0              ! a
    bf/s    2f
    mov     #0, r2              ! b (delay slot)
1:  mov     r4, r3
    add     #32, r3
    pref    @r3                 ! a line ahead
    mov.l   @r4+, r1
    add     r1, r0
    dt      r5
    bf/s    1b
    add     r0, r2              ! (delay slot)
2:  swap.w  r2, r2
    rts
    xor     r2, r0
    .size _DCSumWords, .-_DCSumWords
#endif

#ifdef C2_ASM_DCFillKeyBlocks
! void DCFillKeyBlocks(br_uint_32* block,   r4  32-byte aligned
!                      br_uint_32 bits)     r5
! Fills the 32-byte blocks whose bits are set. C reference in ../video.c
    .align 2
    .globl _DCFillKeyBlocks
    .type _DCFillKeyBlocks, @function
_DCFillKeyBlocks:
    tst     r5, r5
    bt      4f
    mov.l   .Lblockkey, r0
    lds     r0, fpul
    fsts    fpul, fr0
    fsts    fpul, fr1
    fschg                       ! fmov moves pairs
1:  shlr    r5
    bf      2f
    movca.l r0, @r4
    add     #32, r4             ! stores run backwards through the line
    fmov    dr0, @-r4
    fmov    dr0, @-r4
    fmov    dr0, @-r4
    fmov    dr0, @-r4
2:  tst     r5, r5
    bf/s    1b
    add     #32, r4             ! (delay slot) next block
    fschg
4:  rts
    nop
    .align 2
.Lblockkey:
    .long   0xf81ff81f          ! DC_OVERLAY_KEY twice
    .size _DCFillKeyBlocks, .-_DCFillKeyBlocks
#endif
