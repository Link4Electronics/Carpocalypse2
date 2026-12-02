/* PVR setup, per-frame polygon lists and frame presentation. */
#include "drv.h"

#include <arch/cache.h>
#include <brassert.h>
#include <dc/sq.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>

/*
 * Polygon lists are buffered in main RAM and sent by DMA at the end of the
 * frame, so opaque, punch-through and translucent polygons can be submitted
 * in whatever order the scene produces them.
 *
 * shortcut: sizes are kept small so the menu fits in RAM and video memory.
 * KOS splits each buffer in two (one half per frame in flight). Races filled
 * the former 320 KB opaque half (road sections and cars went missing); it is
 * 448 KB now, and faces that share an edge are sent as strips (strip.h).
 * Races peak: translucent 66 KB, punch-through under 8 KB per frame. The three
 * halves must fit in the video memory buffer (vertex_buf_size). Geometry beyond
 * a list is dropped.
 */
static const struct {
    pvr_list_t list;
    size_t size;
} gLists[] = {
    { PVR_LIST_OP_POLY, 896 * 1024 },
    { PVR_LIST_TR_POLY, 192 * 1024 },
    { PVR_LIST_PT_POLY, 64 * 1024 },
};

#define KEY2 ((br_uint_32)DC_OVERLAY_KEY << 16 | DC_OVERLAY_KEY)
#define BLOCK_PIXELS 16 /* one store queue: 32 bytes */
_Static_assert(DC_OVERLAY_KEY == 0xF81F, "sh4/scan.S holds the key colour too");

/* one bit per block of the texture: set while it is fully transparent there */
static br_uint_32 gClear[DC_OVERLAY_ROWS][(DC_OVERLAY_STRIDE / BLOCK_PIXELS + 31) / 32];

/* one bit per block of the back buffer: it may hold something that is not the
 * key colour (core/pixelmap/pmmem.c, set by whoever writes pixels) */
extern br_uint_32 gDCHudDirty[DC_OVERLAY_ROWS][2];
extern const br_uint_8* gDCHudBase;
extern int gDCHudPitch;
_Static_assert(DC_OVERLAY_ROWS == 480 && DC_OVERLAY_STRIDE / BLOCK_PIXELS <= 64, "pmmem.c holds this size");

/* shortcut: a writer that does not report its pixels would leave them on screen
 * for good, so a few rows per frame are cleared and uploaded anyway; drop this
 * once the game has been played through with nothing flickering. */
#define HEAL_ROWS 8

static void* gListBuffers[BR_ASIZE(gLists)];

HVIDEO DCVideoOpen(HVIDEO hVideo) {
    static pvr_init_params_t params = {
        .opb_sizes = { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16 },
        .vertex_buf_size = 640 * 1024,
        .dma_enabled = 1,
        /* Room for tiles with more than 16 polygons (KallistiOS' and TRX's 3).
         * With none a console drops polygons tile by tile; Flycast does not.
         * Costs 337 KB of video memory. */
        .opb_overflow_count = 3,
    };
    size_t i;

    if (pvr_init(&params) < 0) {
        return NULL;
    }
    pvr_set_pal_format(PVR_PAL_ARGB4444); /* font pages, see sbuffer.c */
    pvr_txr_set_stride(DC_OVERLAY_STRIDE);  /* the overlay is the only stride texture */
    for (i = 0; i < BR_ASIZE(gLists); i++) {
        gListBuffers[i] = memalign(32, gLists[i].size);
        if (gListBuffers[i] == NULL) {
            DCVideoClose(hVideo);
            return NULL;
        }
        pvr_set_vertbuf(gLists[i].list, gListBuffers[i], gLists[i].size);
        /* pvr_scene_finish() appends up to a blank header and an end marker */
        hVideo->listSize[gLists[i].list] = gLists[i].size / 2 - 96;
    }
    memset(gClear, 0, sizeof(gClear));
    memset(gDCHudDirty, 0xff, sizeof(gDCHudDirty));
    hVideo->overlayTexture = pvr_mem_malloc(DC_OVERLAY_STRIDE * DC_OVERLAY_ROWS * 2);
    if (hVideo->overlayTexture == NULL) {
        DCVideoClose(hVideo);
        return NULL;
    }
    return hVideo;
}

void DCVideoClose(HVIDEO hVideo) {
    size_t i;

    if (hVideo->overlayTexture != NULL) {
        pvr_mem_free(hVideo->overlayTexture);
        hVideo->overlayTexture = NULL;
    }
    pvr_shutdown();
    for (i = 0; i < BR_ASIZE(gLists); i++) {
        free(gListBuffers[i]);
        gListBuffers[i] = NULL;
    }
}

/* set by the platform layer while the world is drawn: its polygons get table fog */
int gDCFogOn;

/* set by the game around the race's world pass (graphics.c): objects under
 * gDCSizeCull pixels are skipped, as are far translucent and tiny faces */
int gDCWorldPass;
float gDCSizeCull;
/* peak bytes of the opaque and translucent lists, for the on-screen meter */
size_t gDCListPeak[2];

/* opaque list of the current frame, for DCTrackListFull() */
static size_t gOpUsed, gOpSize = 1;

/* The track stops adding far columns here, leaving room for what is drawn
 * after it (cars, people, props). */
int DCTrackListFull(void) {
    return gOpUsed >= gOpSize / 5 * 4;
}

/* time the CPU spent waiting for the PVR and vblank, for the on-screen meter */
uint64_t gDCPvrWaitUs;
/* set while drawing a frame whose 2D layer will not be shown (see DCVideoPresent) */
int gDCHudHidden;

static void FrameBegin(HVIDEO hVideo) {
    if (hVideo->frameOpen) {
        return;
    }
    {
        uint64_t start = timer_us_gettime64();
        pvr_wait_ready();
        gDCPvrWaitUs += timer_us_gettime64() - start;
    }
    pvr_scene_begin();
    memset(hVideo->listUsed, 0, sizeof(hVideo->listUsed));
    gOpUsed = 0;
    gOpSize = hVideo->listSize[PVR_LIST_OP_POLY];
    hVideo->frameOpen = 1;
}

size_t DCVideoListRoom(HVIDEO hVideo, pvr_list_t list) {
    FrameBegin(hVideo);
    return hVideo->listSize[list] - hVideo->listUsed[list];
}

void* DCVideoListReserve(HVIDEO hVideo, pvr_list_t list, size_t bytes) {
    FrameBegin(hVideo);
    if (hVideo->listUsed[list] + bytes > hVideo->listSize[list]) {
        return NULL;
    }
    return pvr_vertbuf_tail(list);
}

void DCVideoListCommit(HVIDEO hVideo, pvr_list_t list, size_t bytes) {
    hVideo->listUsed[list] += bytes;
    if (list == PVR_LIST_OP_POLY) {
        gOpUsed = hVideo->listUsed[list];
        if (gOpUsed > gDCListPeak[0]) {
            gDCListPeak[0] = gOpUsed;
        }
    } else if (list == PVR_LIST_TR_POLY && hVideo->listUsed[list] > gDCListPeak[1]) {
        gDCListPeak[1] = hVideo->listUsed[list];
    }
    pvr_vertbuf_written(list, bytes);
}

/* Whole cache lines of key colour, allocated without being read first, which
 * halves the memory traffic. */
void DCFillKeyLines(br_uint_32* line, int lines);

#ifndef C2_ASM_DCFillKeyLines
void DCFillKeyLines(br_uint_32* line, int lines) {
    for (; lines > 0; lines--, line += 8) {
        int i;

        arch_dcache_alloc_line_with_value(line, KEY2);
        for (i = 1; i < 8; i++) {
            line[i] = KEY2;
        }
    }
}
#endif

/* The 16-pixel (one cache line) blocks whose bits are set, from block on. */
void DCFillKeyBlocks(br_uint_32* block, br_uint_32 bits);

#ifndef C2_ASM_DCFillKeyBlocks
void DCFillKeyBlocks(br_uint_32* block, br_uint_32 bits) {
    for (; bits != 0; bits >>= 1, block += 8) {
        if (bits & 1) {
            DCFillKeyLines(block, 1);
        }
    }
}
#endif

/* Fills a row with the key colour. */
static void FillKey(br_uint_16* p, int n) {
    br_uint_32* w;

    while (n > 0 && ((uintptr_t)p & 31)) {
        *p++ = DC_OVERLAY_KEY;
        n--;
    }
    w = (br_uint_32*)p;
    if (n >= 16) {
        DCFillKeyLines(w, n / 16);
        w += n / 16 * 8;
        n &= 15;
    }
    for (p = (br_uint_16*)w; n > 0; n--) {
        *p++ = DC_OVERLAY_KEY;
    }
}

/* The first 3D scene of a frame makes its rectangle of the 2D back buffer
 * transparent, so the scene shows through and whatever the game draws on top
 * afterwards (HUD) stays visible. */
void DCVideoSceneBegin(HVIDEO hVideo, int x, int y, int w, int h) {
    FrameBegin(hVideo);
    if (hVideo->sceneCount++ == 0 && !hVideo->hudSkip && hVideo->lockedPixels != NULL
        && hVideo->pm_type == BR_PMT_RGB_565) {
        int row;

        if (x < 0) { w += x; x = 0; }
        if (y < 0) { h += y; y = 0; }
        if (x + w > hVideo->pm_width) { w = hVideo->pm_width - x; }
        if (y + h > hVideo->pm_height) { h = hVideo->pm_height - y; }
        gDCHudBase = hVideo->lockedPixels;
        gDCHudPitch = hVideo->pm_row_bytes;
        /* only the blocks written since they were last cleared */
        for (row = y; row < y + h && row < DC_OVERLAY_ROWS; row++) {
            br_uint_16* line = (br_uint_16*)((br_uint_8*)hVideo->lockedPixels + row * hVideo->pm_row_bytes);
            int word;

            for (word = 0; word < 2; word++) {
                br_uint_32 bits = gDCHudDirty[row][word];
                int block = word * 32;
                /* blocks of this word that lie wholly inside the rectangle */
                int lo = (x + BLOCK_PIXELS - 1) / BLOCK_PIXELS - block;
                int hi = (x + w) / BLOCK_PIXELS - block;
                br_uint_32 inside = (lo <= 0 ? ~0u : lo >= 32 ? 0u : ~0u << lo)
                    & (hi >= 32 ? ~0u : hi <= 0 ? 0u : (1u << hi) - 1);

                if (bits == 0) {
                    continue;
                }
                DCFillKeyBlocks((br_uint_32*)(line + block * BLOCK_PIXELS), bits & inside);
                gDCHudDirty[row][word] &= ~inside;
                /* cut by the rectangle: they stay marked */
                for (bits &= ~inside; bits != 0; bits >>= 1, block++) {
                    int left = block * BLOCK_PIXELS, right = left + BLOCK_PIXELS;

                    if (!(bits & 1)) {
                        continue;
                    }
                    left = left < x ? x : left;
                    right = right > x + w ? x + w : right;
                    if (right > left) {
                        FillKey(line + left, right - left);
                    }
                }
            }
        }
        /* marked after the clearing: uploaded this frame, cleared the next */
        {
            static int heal;

            for (row = heal; row < heal + HEAL_ROWS; row++) {
                gDCHudDirty[row][0] = gDCHudDirty[row][1] = 0xffffffffu;
            }
            heal = (heal + HEAL_ROWS) % DC_OVERLAY_ROWS;
        }
    }
}

/*
 * Copies the 2D back buffer into the overlay texture. With a 3D scene under it
 * the texture is ARGB1555 and key-coloured pixels get alpha 0; otherwise the
 * RGB565 rows are uploaded as they are.
 *
 * During a race almost all of the buffer is key colour (only the HUD is drawn),
 * so the keyed path works on 16-pixel blocks: it reads only the ones written
 * since the last clear or still opaque in video memory.
 */
/* two RGB565 pixels to ARGB1555, key colour becoming transparent */
static inline br_uint_32 Keyed1555(br_uint_32 w) {
    br_uint_32 out = 0x80008000u | ((w >> 1) & 0x7fe07fe0u) | (w & 0x001f001fu);

    if ((w & 0xffffu) == DC_OVERLAY_KEY) {
        out &= 0xffff0000u;
    }
    if ((w >> 16) == DC_OVERLAY_KEY) {
        out &= 0x0000ffffu;
    }
    return out;
}

/* First block from x on that is not (all key colour and already transparent in
 * video memory), or blocks. */
int DCScanClear(const br_uint_32* row, const br_uint_32* clear, int x, int blocks);

#ifndef C2_ASM_DCScanClear
int DCScanClear(const br_uint_32* row, const br_uint_32* clear, int x, int blocks) {
    for (; x < blocks; x++) {
        const br_uint_32* s = row + x * 8;
        int i;

        if (!(clear[x >> 5] & (1u << (x & 31)))) {
            break;
        }
        __builtin_prefetch(s + 16);
        for (i = 0; i < 8 && s[i] == KEY2; i++) {
        }
        if (i < 8) {
            break;
        }
    }
    return x;
}
#endif

static void UploadKeyed(HVIDEO hVideo, int rows, int blocks) {
    const br_uint_8* src = hVideo->lockedPixels;
    uintptr_t dst = ((uintptr_t)hVideo->overlayTexture & 0xffffff) | PVR_TA_TEX_MEM;
    uint32_t* sq = sq_lock((void*)dst);
    int x, y, i;

    for (y = 0; y < rows; y++, src += hVideo->pm_row_bytes, sq += DC_OVERLAY_STRIDE * 2 / 4) {
        const br_uint_32* row = (const br_uint_32*)src;
        int word;

        for (word = 0; word * 32 < blocks; word++) {
            /* written in main memory, or not yet transparent in video memory */
            br_uint_32 bits = gDCHudDirty[y][word] | ~gClear[y][word];
            int start = word * 32;
            int limit = blocks - start < 32 ? blocks - start : 32;

            if (limit < 32) {
                bits &= (1u << limit) - 1;
            }
            while (bits != 0) {
                int end;

                for (; !(bits & 1); bits >>= 1) {
                    start++;
                }
                for (end = start; bits & 1; bits >>= 1) {
                    end++;
                }
                for (x = start; (x = DCScanClear(row, gClear[y], x, end)) < end; x++) {
                    const br_uint_32* s = row + x * 8;
                    uint32_t* d = sq + x * 8;
                    br_uint_32 bit = 1u << (x & 31);

                    if (((s[0] ^ KEY2) | (s[1] ^ KEY2) | (s[2] ^ KEY2) | (s[3] ^ KEY2)
                            | (s[4] ^ KEY2) | (s[5] ^ KEY2) | (s[6] ^ KEY2) | (s[7] ^ KEY2)) == 0) {
                        if (gClear[y][x >> 5] & bit) {
                            continue;
                        }
                        gClear[y][x >> 5] |= bit;
                        for (i = 0; i < 8; i++) {
                            d[i] = 0;
                        }
                    } else {
                        gClear[y][x >> 5] &= ~bit;
                        for (i = 0; i < 8; i++) {
                            d[i] = Keyed1555(s[i]);
                        }
                    }
                    sq_flush(d);
                }
                start = end;
            }
        }
    }
    sq_wait();
    sq_unlock();
}

/* the rows of a full picture that changed since the last upload: all of them,
 * unless the loading screens say otherwise (dc_loading.c) */
int gDCOverlayTop, gDCOverlayBottom = DC_OVERLAY_ROWS;

static void UploadOverlay(HVIDEO hVideo, int keyed) {
    const br_uint_8* src = hVideo->lockedPixels;
    br_uint_8* dst = (br_uint_8*)hVideo->overlayTexture;
    int rows = hVideo->pm_height < DC_OVERLAY_ROWS ? hVideo->pm_height : DC_OVERLAY_ROWS;
    int cols = hVideo->pm_width < DC_OVERLAY_STRIDE ? hVideo->pm_width : DC_OVERLAY_STRIDE;
    int y;

    if (keyed) {
        ASSERT(((uintptr_t)src & 3) == 0 && (hVideo->pm_row_bytes & 3) == 0 && cols % BLOCK_PIXELS == 0);
        UploadKeyed(hVideo, rows, cols / BLOCK_PIXELS);
        return;
    }
    memset(gClear, 0, sizeof(gClear));
    memset(gDCHudDirty, 0xff, sizeof(gDCHudDirty)); /* a full picture is in the buffer */
    src += gDCOverlayTop * hVideo->pm_row_bytes;
    dst += gDCOverlayTop * DC_OVERLAY_STRIDE * 2;
    for (y = gDCOverlayTop; y < rows && y < gDCOverlayBottom; y++) {
        pvr_txr_load(src, dst, cols * 2);
        src += hVideo->pm_row_bytes;
        dst += DC_OVERLAY_STRIDE * 2;
    }
}

static pvr_ptr_t gBackdropTxr;
static char gBackdropPath[128];

void DCBackdrop(const char* pPath) {
    FILE* f;
    uint8_t head[8];
    uint32_t size;
    uint8_t* data;

    if (pPath == NULL || strcmp(pPath, gBackdropPath) != 0) {
        if (gBackdropTxr != NULL) {
            pvr_mem_free(gBackdropTxr);
            gBackdropTxr = NULL;
        }
        gBackdropPath[0] = ' ';
    }
    if (pPath == NULL || gBackdropPath[0] != ' ' || strlen(pPath) >= sizeof(gBackdropPath)) {
        return;
    }
    strcpy(gBackdropPath, pPath); /* tried once, loaded or not */
    f = fopen(pPath, "rb");
    if (f == NULL) {
        return;
    }
    if (fread(head, 1, 8, f) == 8 && memcmp(head, "DCBK", 4) == 0) {
        size = head[4] | head[5] << 8 | head[6] << 16 | (uint32_t)head[7] << 24;
        data = size > 0 && size < 1024 * 1024 ? memalign(32, (size + 31) & ~31) : NULL;
        if (data != NULL && fread(data, 1, size, f) == size && pvr_mem_available() >= size + 4096) {
            gBackdropTxr = pvr_mem_malloc((size + 31) & ~31);
            if (gBackdropTxr != NULL) {
                pvr_txr_load(data, gBackdropTxr, (size + 31) & ~31);
            }
        }
        free(data);
    }
    fclose(f);
}

/* The picture behind everything: farthest depth, where the overlay is clear. */
static void BackdropQuad(HVIDEO hVideo) {
    struct {
        pvr_poly_hdr_t hdr;
        pvr_vertex_t v[4];
    } *quad = DCVideoListReserve(hVideo, PVR_LIST_OP_POLY, sizeof(*quad));
    pvr_poly_cxt_t cxt;
    int i;

    if (quad == NULL) {
        return;
    }
    pvr_poly_cxt_txr(&cxt, PVR_LIST_OP_POLY, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_VQ_ENABLE, 1024, 512, gBackdropTxr, PVR_FILTER_NONE);
    pvr_poly_compile(&quad->hdr, &cxt);
    for (i = 0; i < 4; i++) {
        pvr_vertex_t* v = &quad->v[i];

        v->flags = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        v->x = (i & 1) ? 640.0f : 0.0f;
        v->y = (i & 2) ? 480.0f : 0.0f;
        v->z = 0.0002f; /* KOS draws its background plane at 0.0001: DC_Z_BACK is behind it */
        v->u = (i & 1) ? 640.0f / 1024 : 0.0f;
        v->v = (i & 2) ? 480.0f / 512 : 0.0f;
        v->argb = 0xffffffff;
        v->oargb = 0;
    }
    DCVideoListCommit(hVideo, PVR_LIST_OP_POLY, sizeof(*quad));
}

void DCVideoPresent(HVIDEO hVideo) {
    struct {
        pvr_poly_hdr_t hdr;
        pvr_vertex_t v[4];
    } *quad;
    static pvr_poly_hdr_t headers[2]; /* [keyed] */
    static void* headerTexture[2];
    int keyed = hVideo->sceneCount > 0;
    pvr_list_t list = keyed ? PVR_LIST_PT_POLY : PVR_LIST_OP_POLY;
    int i;

    FrameBegin(hVideo);
    if (keyed && gBackdropTxr != NULL) {
        BackdropQuad(hVideo);
    }
    if (hVideo->lockedPixels != NULL && hVideo->pm_type == BR_PMT_RGB_565
        && (quad = DCVideoListReserve(hVideo, list, sizeof(*quad))) != NULL) {
        float u = (float)hVideo->pm_width / DC_OVERLAY_TEX_W;
        float t = (float)hVideo->pm_height / DC_OVERLAY_TEX_H;

        /* In a race the 2D layer (the HUD) is refreshed every other frame:
         * clearing and copying 600 KB cost about 7 ms of each one. A skipped
         * frame is neither cleared nor copied, the texture keeps the last HUD. */
        if (!keyed || !hVideo->hudSkip) {
            UploadOverlay(hVideo, keyed);
        }
        if (headerTexture[keyed] != hVideo->overlayTexture) {
            pvr_poly_cxt_t cxt;

            pvr_poly_cxt_txr(&cxt, list,
                (keyed ? PVR_TXRFMT_ARGB1555 : PVR_TXRFMT_RGB565) | PVR_TXRFMT_NONTWIDDLED | PVR_TXRFMT_X32_STRIDE,
                DC_OVERLAY_TEX_W, DC_OVERLAY_TEX_H, hVideo->overlayTexture, PVR_FILTER_NONE);
            cxt.depth.comparison = PVR_DEPTHCMP_ALWAYS;
            pvr_poly_compile(&headers[keyed], &cxt);
            headerTexture[keyed] = hVideo->overlayTexture;
        }
        quad->hdr = headers[keyed];
        for (i = 0; i < 4; i++) { /* strip: top-left, top-right, bottom-left, bottom-right */
            pvr_vertex_t* v = &quad->v[i];
            v->flags = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
            v->x = (i & 1) ? 640.0f : 0.0f;
            v->y = (i & 2) ? 480.0f : 0.0f;
            v->z = DC_Z_OVERLAY;
            v->u = (i & 1) ? u : 0.0f;
            v->v = (i & 2) ? t : 0.0f;
            v->argb = 0xffffffff;
            v->oargb = 0;
        }
        DCVideoListCommit(hVideo, list, sizeof(*quad));
    }
    pvr_scene_finish();
    hVideo->hudSkip = keyed && !hVideo->hudSkip;
    gDCHudHidden = hVideo->hudSkip;
    hVideo->frameOpen = 0;
    hVideo->sceneCount = 0;
}
