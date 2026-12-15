! SH4 versions of the HUD's per-pixel loops. The C references are next to the
! callers (../graphics.c).

    .text

#ifdef C2_ASM_DCMaskedRow16
! void DCMaskedRow16(br_uint_16* dst,        r4
!                    const br_uint_16* src,  r5
!                    int n)                  r6
! copies the n pixels that are not 0
    .align 2
    .globl _DCMaskedRow16
    .type _DCMaskedRow16, @function
_DCMaskedRow16:
    cmp/pl  r6
    bf      3f
1:  mov.w   @r5+, r0
    tst     r0, r0
    bt      2f
    mov.w   r0, @r4
2:  dt      r6
    bf/s    1b
    add     #2, r4              ! (delay slot)
3:  rts
    nop
    .size _DCMaskedRow16, .-_DCMaskedRow16
#endif

#ifdef C2_ASM_DCRotateRow
! void DCRotateRow(br_uint_16* dst,           r4
!                  const br_uint_16* src,     r5  column the x offsets start at
!                  const tDC_rotate_row* r)   r6  { x, y, dx, dy, row_bytes, n > 0 }
! *dst++ = src[(int)y * row_bytes / 2 + (int)x]; x += dx; y -= dy;
    .align 2
    .globl _DCRotateRow
    .type _DCRotateRow, @function
_DCRotateRow:
    fmov.s  @r6+, fr0           ! x
    fmov.s  @r6+, fr1           ! y
    fmov.s  @r6+, fr2           ! dx
    fmov.s  @r6+, fr3           ! dy
    mov.l   @r6+, r2            ! row_bytes
    mov.l   @r6, r3             ! n
1:  ftrc    fr1, fpul
    fsub    fr3, fr1
    sts     fpul, r0
    ftrc    fr0, fpul
    mul.l   r2, r0
    fadd    fr2, fr0
    sts     fpul, r1
    add     r1, r1
    sts     macl, r0
    add     r1, r0
    mov.w   @(r0,r5), r1
    dt      r3
    mov.w   r1, @r4
    bf/s    1b
    add     #2, r4              ! (delay slot)
    rts
    nop
    .size _DCRotateRow, .-_DCRotateRow
#endif
