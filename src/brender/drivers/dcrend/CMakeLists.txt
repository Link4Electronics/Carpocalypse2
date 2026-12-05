project(dcrend C)

# Dreamcast PowerVR driver (KallistiOS PVR API). Shares drivers/commonrend with
# glrend and sdl3gpurend; the common sources are compiled here with
# BREND_DRIVER_DC.

set(REND_COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../commonrend")
include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/commonrend.cmake)
brender_common_sources(${REND_COMMON_DIR})

# Replaced by this driver: the common model path is built around GPU vertex
# buffers and shader uniforms, and ext_procs.c around window-system callbacks.
list(REMOVE_ITEM BR_COMMON_STATE_FILES
        ${REND_COMMON_DIR}/gstored.c
        ${REND_COMMON_DIR}/modelrender.c
        )
list(REMOVE_ITEM BR_COMMON_OBJ_FILES
        ${REND_COMMON_DIR}/ext_procs.c
        )

add_library(dcrend STATIC
        ${BR_COMMON_STATE_FILES}
        ${BR_COMMON_RENDERER_FILES}
        ${BR_COMMON_OBJ_FILES}
        ${REND_COMMON_DIR}/shader_data.h
        ../glrend/compat/compat.c
        brdcrend.h
        devpixmp.c
        devpixmp.h
        drv_ip.h
        gstored.c
        gstored.h
        gv1buckt.c
        gv1buckt.h
        sbuffer.c
        sbuffer.h
        sbuffer_dc.h
        video.c
        video.h
        )

brender_common_target_setup(dcrend BREND_DRIVER_DC DC dc "DCPVR")

target_link_libraries(dcrend PRIVATE c2_hooks)
target_compile_definitions(dcrend PRIVATE BASED_FLOAT=1 BASED_FIXED=0)
target_include_directories(dcrend
        PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
        PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../glrend/compat"
        "${CMAKE_CURRENT_SOURCE_DIR}/../ddi"
        "${CMAKE_CURRENT_SOURCE_DIR}/../.."
        "${CMAKE_CURRENT_SOURCE_DIR}/../../include/brender"
        )
set_target_properties(dcrend PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED TRUE
        )

# C/asm pairs, see cmake/DreamcastAsm.cmake
c2_dc_asm(dcrend DCTransformVertices sh4/transform.S)
c2_dc_asm(dcrend DCProjectVertices sh4/project.S)
c2_dc_asm(dcrend DCCopy32 sh4/copy.S)
c2_dc_asm(dcrend DCEmitFaces sh4/emit.S)
c2_dc_asm(dcrend DCMatrix4Mul sh4/emit.S)
c2_dc_asm(dcrend DCScanClear sh4/scan.S)
c2_dc_asm(dcrend DCFillKeyLines sh4/scan.S)
c2_dc_asm(dcrend DCSumWords sh4/scan.S)
c2_dc_asm(dcrend DCTwiddle565Block sh4/texture.S)
c2_dc_asm(dcrend DCTwiddle16Block sh4/texture.S)
c2_dc_asm(dcrend DCMatrix4Mul34 sh4/emit.S)
c2_dc_asm(dcrend DCFrustumTest sh4/bounds.S)
c2_dc_asm(dcrend DCMatrix34Mul sh4/emit.S)
c2_dc_asm(dcrend DCFillKeyBlocks sh4/scan.S)
c2_dc_asm(dcrend DCLightVertices sh4/light.S)

add_library(BRender::Drivers::DCRend ALIAS dcrend)
