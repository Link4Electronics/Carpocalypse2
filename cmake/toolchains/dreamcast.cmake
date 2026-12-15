# Dreamcast (SH4, KallistiOS) toolchain file.
#
# KOS ships its own toolchain file, but it points CMake at the kos-cc shell
# wrappers, which a native Windows CMake cannot execute. This one calls
# sh-elf-gcc directly with the same flags.
#
#   KOS_BASE=<kos dir> KOS_CC_BASE=<sh-elf dir> \
#   cmake -S . -B build-dc -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/dreamcast.cmake
if(NOT DEFINED ENV{KOS_BASE} OR NOT DEFINED ENV{KOS_CC_BASE})
    message(FATAL_ERROR "Set KOS_BASE and KOS_CC_BASE")
endif()
file(TO_CMAKE_PATH "$ENV{KOS_BASE}" KOS_BASE)
file(TO_CMAKE_PATH "$ENV{KOS_CC_BASE}" KOS_CC_BASE)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR sh4)
set(DREAMCAST TRUE)

find_program(CMAKE_C_COMPILER sh-elf-gcc PATHS "${KOS_CC_BASE}/bin" NO_DEFAULT_PATH REQUIRED)
set(CMAKE_ASM_COMPILER "${CMAKE_C_COMPILER}")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)

# -m4-single-only: `double` is 32-bit. The stock DreamSDK toolchain has no
# m4-single multilib; switch here if the toolchain is rebuilt with one.
set(dc_flags "-m4-single-only -ml -mfsrra -mfsca -ffunction-sections -fdata-sections -matomic-model=soft-gusa -ftls-model=local-exec -fno-PIC -fno-PIE -D__DREAMCAST__ -D_arch_dreamcast=1 -isystem ${KOS_BASE}/include -isystem ${KOS_BASE}/kernel/arch/dreamcast/include -isystem ${KOS_BASE}/addons/include -isystem ${KOS_BASE}/../kos-ports/include")
set(CMAKE_C_FLAGS_INIT "${dc_flags}")
set(CMAKE_ASM_FLAGS_INIT "${dc_flags}")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-nostdlib -T${KOS_BASE}/utils/ldscripts/shlelf.xc -L${KOS_BASE}/lib/dreamcast -L${KOS_BASE}/addons/lib/dreamcast -L${KOS_BASE}/../kos-ports/lib -Wl,--gc-sections")
set(CMAKE_C_STANDARD_LIBRARIES "-Wl,--start-group -lkallisti -lm -lc -lgcc -Wl,--end-group")
