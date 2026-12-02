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

static int RegisterClass(void) {
    static br_resource_class vram_class = { 0, "DC_VRAM", DC_MEMORY_VRAM, FreeVram, 4 };
    static int registered;

    if (!registered) {
        registered = BrResClassAdd(&vram_class) != 0;
    }
    return registered;
}

/* a child of the pixelmap: freeing the pixelmap frees the video RAM */
static void Own(br_pixelmap* pMap, pvr_ptr_t pVram) {
    pvr_ptr_t* holder = BrResAllocate(pMap, sizeof(*holder), DC_MEMORY_VRAM);

    pMap->pixels = pVram;
    *holder = pVram;
}

void DCPixelsToVRAM(br_pixelmap* pMap) {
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
    if (!RegisterClass()) {
        return;
    }
    size = (size_t)pMap->height * pMap->row_bytes;
    vram = pvr_mem_malloc(size);
    if (vram == NULL) {
        return; /* stays in main RAM */
    }
    pvr_txr_load(pMap->pixels, vram, size);
    BrResFree(pMap->pixels);
    Own(pMap, vram);
}

/* BRender core/fw: file.h, bswap.h */
int C2_HOOK_CDECL BrFileRead(void* buf, int size, int n, void* f);
void* C2_HOOK_CDECL BrSwapBlock(void* block, int count, int size);

/* The pixel block of a pixelmap file (element count, element size, big-endian
 * 16-bit texels) read straight into video RAM, so that the 600 K race map never
 * needs a block of main RAM: after a few races the 16 MB heap has none that big.
 * Takes pCount texels, all of the block; 0, with nothing read, without room. */
int DCReadPixelsToVRAM(br_pixelmap* pMap, void* pFile, int pCount) {
    static br_uint_16 chunk[4096] __attribute__((aligned(32)));
    pvr_ptr_t vram;
    int header[2];
    int done;

    if (!RegisterClass() || (vram = pvr_mem_malloc(pCount * 2)) == NULL) {
        return 0;
    }
    BrFileRead(header, 4, 2, pFile);
    if (BrSwap32(header[0]) != (br_uint_32)pCount || BrSwap32(header[1]) != 2) {
        BrFailure("DCReadPixelsToVRAM: unexpected block");
    }
    for (done = 0; done < pCount; done += 4096) {
        int n = pCount - done < 4096 ? pCount - done : 4096;

        BrFileRead(chunk, 2, n, pFile);
        BrSwapBlock(chunk, n, 2);
        pvr_txr_load(chunk, (uint8_t*)vram + done * 2, n * 2);
    }
    Own(pMap, vram);
    return 1;
}
