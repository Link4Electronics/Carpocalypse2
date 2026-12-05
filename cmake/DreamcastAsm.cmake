# C/asm selection for the Dreamcast port (debug aid).
#
# Every hand-written SH4 routine replaces a C function that stays in the tree
# as the reference implementation. Register the pair with:
#
#     c2_dc_asm(<target> <NAME> <file.S>)
#
# and guard the C function with `#ifndef C2_ASM_<NAME>`.
#
#   -DCARPOCALYPSE2_DC_ASM=OFF            build everything from C
#   -DCARPOCALYPSE2_DC_ASM_SKIP="A;B"     use C only for routines A and B
#                                         (bisect a misbehaving asm routine)
option(CARPOCALYPSE2_DC_ASM "Use hand-written SH4 assembly instead of the C reference code" ON)
set(CARPOCALYPSE2_DC_ASM_SKIP "" CACHE STRING "Routine names that use the C reference code even when CARPOCALYPSE2_DC_ASM is ON")

function(c2_dc_asm target name source)
    if(CARPOCALYPSE2_DC_ASM AND NOT name IN_LIST CARPOCALYPSE2_DC_ASM_SKIP)
        target_sources(${target} PRIVATE "${source}")
        target_compile_definitions(${target} PRIVATE "C2_ASM_${name}")
        message(STATUS "Dreamcast: ${name} = asm")
    else()
        message(STATUS "Dreamcast: ${name} = C")
    endif()
endfunction()
