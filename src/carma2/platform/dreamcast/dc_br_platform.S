! BRender platform hooks for Dreamcast (SH4, KallistiOS).

    .text
    .align 2

! void PDMapImageSection(void *base, size_t size, br_uint_32 flags)
! Changes page protection on the PC ports. KOS runs without an MMU-backed
! protection scheme for program memory, so there is nothing to do.
    .globl _PDMapImageSection
    .type _PDMapImageSection, @function
_PDMapImageSection:
    rts
    nop
    .size _PDMapImageSection, .-_PDMapImageSection
