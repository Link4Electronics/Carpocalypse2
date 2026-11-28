/* Pixel buffers the game only reads (or copies from) can live in the video RAM
 * the PVR leaves free, which gives main RAM back to the game. */
#include <brender/brender.h>
#include <dc/pvr.h>

#include "dc_vram.h"

/* above the game's own resource classes (BR_MEMORY_APPLICATION + n) */
#define DC_MEMORY_VRAM 255

static void C2_HOOK_CDECL FreeVram(void* res, br_uint_8 res_class, br_size_t size) {
    (void)res_class;
    (void)size;
    pvr_mem_free(*(pvr_ptr_t*)res);
}

void DCPixelsToVRAM(br_pixelmap* pMap) {
    static br_resource_class vram_class = { 0, "DC_VRAM", DC_MEMORY_VRAM, FreeVram, 4 };
    static int registered;
    pvr_ptr_t* holder;
    pvr_ptr_t vram;
    size_t size;
    br_uint_32 where;

    if (pMap == NULL || pMap->pixels == NULL || pMap->row_bytes <= 0) {
        return;
    }
    where = (br_uint_32)pMap->pixels & 0x1f000000;
    if (where == 0x04000000 || where == 0x05000000) {
        return; /* already there */
    }
    if (!registered) {
        if (!BrResClassAdd(&vram_class)) {
            return;
        }
        registered = 1;
    }
    size = (size_t)pMap->height * pMap->row_bytes;
    vram = pvr_mem_malloc(size);
    if (vram == NULL) {
        return; /* stays in main RAM */
    }
    pvr_txr_load(pMap->pixels, vram, size);
    BrResFree(pMap->pixels);
    pMap->pixels = vram;
    /* a child of the pixelmap: freeing the pixelmap frees the video RAM */
    holder = BrResAllocate(pMap, sizeof(*holder), DC_MEMORY_VRAM);
    *holder = vram;
}
