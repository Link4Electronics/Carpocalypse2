cmake_minimum_required(VERSION 3.25...4.2)

cmake_policy(SET CMP0091 NEW)

project(carpocalypse2 C)

include(CMakeDependentOption)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}" CACHE PATH "Runtime directory")

message(STATUS "Compiler: ${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}")
# Carmageddon 2 was built with Visual Studio 5 (MSVC 11.0)
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND CMAKE_C_COMPILER_VERSION VERSION_EQUAL "11.0")
    option(CARPOCALYPSE2_MATCHING "Matching build" TRUE)
else()
    set(CARPOCALYPSE2_MATCHING FALSE CACHE BOOL "Matching build")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
if(CARPOCALYPSE2_MATCHING)
    message(STATUS "Matching build")
    add_compile_definitions(-DCARPOCALYPSE2_MATCHING)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "")
    # Embed debug information (/Z7) for Debug and RelWithDebInfo configuration type
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")
#    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>")

    set(CMAKE_C_FLAGS "/W3 /GX /DWIN32 /D_WINDOWS")
    set(CMAKE_C_FLAGS_DEBUG "/Gm /Od /D_DEBUG /MLd")
    set(CMAKE_C_FLAGS_RELEASE "/O2 /Ob2 /G5 /DNDEBUG /ML /Oy")
    set(CMAKE_C_FLAGS_RELWITHDEBINFO "/O2 /Ob2 /G5 /DNDEBUG /ML /Oy")
    set(CMAKE_C_FLAGS_MINSIZEREL "/Os /DNDEBUG /ML")

    set(CMAKE_CXX_FLAGS "${CMAKE_C_FLAGS}")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")
    set(CMAKE_CXX_FLAGS_MINSIZEREL "${CMAKE_CXX_FLAGS_MINSIZEREL}")

    set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")# /OPT:REF")
    set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "/incremental:no")

    set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

    set(CMAKE_SHARED_LINKER_FLAGS "/machine:I386")
    set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
    set(CMAKE_SHARED_LINKER_FLAGS_MINSIZEREL "/incremental:no")
endif()

if(CARPOCALYPSE2_MATCHING)
    include_directories("${PROJECT_SOURCE_DIR}/src/msvc500/include")
    add_compile_definitions(-DCARPOCALYPSE2_MATCHING)
    add_compile_options(-Gr) # __fastcall calling convention
endif()

set(CARPOCALYPSE2_PLATFORM_CHOICES)
if(WIN32)
    list(APPEND CARPOCALYPSE2_PLATFORM_CHOICES "WIN32")
endif()
if(NOT CARPOCALYPSE2_MATCHING)
    list(APPEND CARPOCALYPSE2_PLATFORM_CHOICES "SDL3")
endif()
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(CARPOCALYPSE2_PLATFORM_DEFAULT "WIN32")
else()
    set(CARPOCALYPSE2_PLATFORM_DEFAULT "SDL3")
endif()
if(DREAMCAST)
    # Set by cmake/toolchains/dreamcast.cmake. New Dreamcast code is SH4 assembly.
    enable_language(ASM)
    set(CARPOCALYPSE2_PLATFORM_CHOICES "DREAMCAST")
    set(CARPOCALYPSE2_PLATFORM_DEFAULT "DREAMCAST")
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/DreamcastAsm.cmake")
    # Nothing reads errno after a math call: sqrtf becomes one fsqrt instead of
    # a library call with NaN checks in software.
    add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:-fno-math-errno>)
endif()
set(CARPOCALYPSE2_PLATFORM "${CARPOCALYPSE2_PLATFORM_DEFAULT}" CACHE STRING "carpocalypse2 platform")
set_property(CACHE CARPOCALYPSE2_PLATFORM PROPERTY STRINGS "${CARPOCALYPSE2_PLATFORM_CHOICES}")
if(NOT CARPOCALYPSE2_PLATFORM IN_LIST CARPOCALYPSE2_PLATFORM_CHOICES)
    message(FATAL_ERROR "Invalid CARPOCALYPSE2_PLATFORM=${CARPOCALYPSE2_PLATFORM} (choices=${CARPOCALYPSE2_PLATFORM_CHOICES})")
endif()
message(STATUS "CARPOCALYPSE2_PLATFORM=${CARPOCALYPSE2_PLATFORM} (choices=${CARPOCALYPSE2_PLATFORM_CHOICES})")
foreach(choice IN LISTS CARPOCALYPSE2_PLATFORM_CHOICES)
    if(CARPOCALYPSE2_PLATFORM STREQUAL "${choice}")
        set(CARPOCALYPSE2_PLATFORM_${choice} TRUE)
    else()
        set(CARPOCALYPSE2_PLATFORM_${choice} FALSE)
    endif()
endforeach()
if(CARPOCALYPSE2_PLATFORM_WIN32)
    # Also expose the platform choice to the code: common code (controls.c)
    # must tell the win32 platform apart from a Windows build of the SDL3
    # platform, because only the former compiles win32/win32_dinput.c and
    # its DirectInput joystick globals.
    add_compile_definitions(CARPOCALYPSE2_PLATFORM_WIN32)
endif()

option(KEEP_ACTIVE_IN_BACKGROUND "Keep the game active when alt-tabbing to another application" OFF)
cmake_dependent_option(CARPOCALYPSE2_VENDORED "Use vendored dependencies" ON "NOT CARPOCALYPSE2_MATCHING" ON)
option(CARPOCALYPSE2_WERROR "Treat warnings as errors" OFF)
cmake_dependent_option(CARPOCALYPSE2_FIX_BUGS "Fix carpocalypse2 bugs" ON "NOT CARPOCALYPSE2_MATCHING" OFF)

if(NOT MSVC)
    add_compile_options(-Wno-format-overflow)
endif()

option(CARPOCALYPSE2_DC_STRICT "Dreamcast test build: MMU, garbage in fresh memory, memory log" OFF)
option(CARPOCALYPSE2_DC_LODTEST "Dreamcast measurement build: track distance modes (docs/dc-culling-lod-plan.md)" OFF)
if(CARPOCALYPSE2_DC_LODTEST)
    add_compile_definitions(CARPOCALYPSE2_DC_LODTEST)
endif()
option(CARPOCALYPSE2_DC_LOADTIME "Dreamcast measurement build: where a load spends its time" OFF)
if(CARPOCALYPSE2_DC_LOADTIME)
    add_compile_definitions(CARPOCALYPSE2_DC_LOADTIME)
endif()
option(CARPOCALYPSE2_DC_PREPCHECK "Dreamcast test build: prepares every model twice (sorted and hashed) and reports differences" OFF)
if(CARPOCALYPSE2_DC_PREPCHECK)
    add_compile_definitions(CARPOCALYPSE2_DC_PREPCHECK)
endif()
option(CARPOCALYPSE2_DC_PCSAMPLE "Dreamcast measurement build: sample the program counter (with LOADTIME)" OFF)
if(CARPOCALYPSE2_DC_PCSAMPLE)
    add_compile_definitions(CARPOCALYPSE2_DC_PCSAMPLE)
endif()
option(CARPOCALYPSE2_DC_AUTOPLAY "Dreamcast test build: drives itself, no controller needed" OFF)
if(CARPOCALYPSE2_DC_AUTOPLAY)
    add_compile_definitions(CARPOCALYPSE2_DC_AUTOPLAY)
endif()
if(CARPOCALYPSE2_DC_STRICT)
    add_compile_definitions(CARPOCALYPSE2_DC_STRICT)
    add_compile_options(-ftrivial-auto-var-init=pattern)
    if(DREAMCAST)
        # out of range array indices: dc_strict.c reports them (alignment and null
        # checks do not fit in 16 MB with a race loaded)
        add_compile_options($<$<COMPILE_LANGUAGE:C>:-fsanitize=bounds-strict>)
    endif()
endif()

if(CARPOCALYPSE2_VENDORED)
    add_subdirectory(external/libtiff EXCLUDE_FROM_ALL)
    add_subdirectory(external/zlib EXCLUDE_FROM_ALL)
else()
    find_package(TIFF REQUIRED)
    find_package(ZLIB REQUIRED)
endif()

add_subdirectory(external/dummyqt)
if(NOT DREAMCAST) # Windows-only import library
    add_subdirectory(external/iforce2)
endif()
add_subdirectory(external/smackw32)

if(MSVC AND CARPOCALYPSE2_VENDORED)
    add_subdirectory(external/dxsdk EXCLUDE_FROM_ALL)
else()
    if(MSVC)
        set(dxsdk_path "${CMAKE_CURRENT_SOURCE_DIR}/external/dxsdk/dxsdk/lib")

        add_library(DirectX::dinput SHARED IMPORTED)
        find_library(DINPUT_LIBRARY NAMES dinput PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::dinput PROPERTY IMPORTED_IMPLIB "${DINPUT_LIBRARY}")

        add_library(DirectX::dxguid SHARED IMPORTED)
        find_library(DXGUID_LIBRARY NAMES dxguid PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::dxguid PROPERTY IMPORTED_IMPLIB "${DXGUID_LIBRARY}")

        add_library(DirectX::d3dim SHARED IMPORTED)
        find_library(D3DIM_LIBRARY NAMES d3dim PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::d3dim PROPERTY IMPORTED_IMPLIB "${D3DIM_LIBRARY}")
    else()
        add_library(DirectX_dinput INTERFACE)
        target_link_libraries(DirectX_dinput INTERFACE "dinput")
        add_library(DirectX::dinput ALIAS DirectX_dinput)

        add_library(DirectX_dxguid INTERFACE)
        target_link_libraries(DirectX_dxguid INTERFACE "dxguid")
        add_library(DirectX::dxguid ALIAS DirectX_dxguid)

        add_library(DirectX_d3dim INTERFACE)
        target_link_libraries(DirectX_d3dim INTERFACE "d3dim")
        add_library(DirectX::d3dim ALIAS DirectX_d3dim)
    endif()
endif()

if(CARPOCALYPSE2_WERROR)
    if(MSVC)
        add_compile_options(/WX)
    else()
        add_compile_options(-Werror)
    endif()
endif()

# clang 15/16 made these errors by default rather than warnings, which means
# the tree does not compile with clang at all today -- with or without
# CARPOCALYPSE2_WERROR -- and that is the whole toolchain behind the macOS and
# Android CI legs. Downgrade them to warnings so those legs build and still
# report the sites: an implicit declaration of a not-yet-recovered function,
# callback signatures that disagree on a 64-bit return type, pointer types at
# car.c call sites, a pointer passed where an unsigned int was declared, and a
# `return 0;` in a void function the original compiler accepted and the
# matching build must keep (deleting it would change codegen). gcc already
# treats all of these as warnings, so its leg keeps CARPOCALYPSE2_WERROR
# meaningful. Remove entries as the sites are fixed; `-Wno-error` on its own
# does not downgrade a diagnostic clang makes an error by default, each
# category has to be named.
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    add_compile_options(
        -Wno-error=implicit-function-declaration
        -Wno-error=incompatible-function-pointer-types
        -Wno-error=incompatible-pointer-types
        -Wno-error=return-mismatch
        -Wno-error=int-conversion
    )
endif()

if(KEEP_ACTIVE_IN_BACKGROUND)
    add_compile_definitions(KEEP_ACTIVE_IN_BACKGROUND)
endif()

if(NOT CARPOCALYPSE2_MATCHING)
    if(MSVC)
        add_compile_options(/GL- /W3)
        add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    else()
        add_compile_options(-Wall -Wno-format-overflow)
    endif()
endif()

add_subdirectory(src/brender)
add_subdirectory(src/carma2)

set(CARM2_LOCATION "" CACHE FILEPATH "Path of Carmageddon II")
if(CARM2_LOCATION)
    add_custom_target(copy_carpocalypse2
        COMMEND "Copying carpocalypse2 to \"${CARM2_LOCATION}\""
        COMMAND "${CMAKE_COMMAND}" -E copy "$<TARGET_FILE_NAME:carpocalypse2>" "${CARM2_LOCATION}/$<TARGET_FILE_NAME:carpocalypse2>"
    )
endif()

if(CARPOCALYPSE2_MATCHING)
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/reccmp.cmake")

    reccmp_add_target(carpocalypse2 ID CARMA2_HW)
    reccmp_add_target(brender_driver_d3d ID D3D)

    reccmp_configure()
endif()
