/* Stored buffers (textures). The shared object scaffolding is in
 * commonrend/sbuffer_common.c. */
#include "drv.h"

#include <malloc.h>
#include <stdlib.h>
#include <string.h>

#include "sbuffer_dc.h"
#include "vq.h"
#include "fontpal.h"

void BufferStoredDCInitFields(struct br_buffer_stored* self) {
    self->txr = NULL;
    self->txr_fmt = 0;
    self->blended = BR_FALSE;
    self->paletted_source_dirty = BR_FALSE;
    self->palette_revision = 0;
    self->palette_pointer = NULL;
}

#define PVR_MIN_SIDE 8
#define PVR_MAX_SIDE 1024
/* shortcut: odd-sized pictures above this (screens, icon strips) are only drawn
 * in 2D and stay without a texture; raise it if a level texture shows up plain. */
#define ODD_MAX_SIDE 256

static int IsPow2InRange(int v) {
    return v >= PVR_MIN_SIDE && v <= PVR_MAX_SIDE && (v & (v - 1)) == 0;
}

/* The texture side for a picture side, or 0 if it gets no texture: the hardware
 * takes powers of two from 8, so the game's 4x4 and odd-sized ones are stretched. */
static int TextureSide(int v) {
    int side = PVR_MIN_SIDE;

    if (v < 1 || v > PVR_MAX_SIDE || (v > ODD_MAX_SIDE && (v & (v - 1)) != 0)) {
        return 0;
    }
    while (side < v) {
        side <<= 1;
    }
    return side;
}

/* Stretches a w x h image to uw x uh (uw >= w, uh >= h) in place by repeating
 * texels, backwards so that no texel is overwritten before it is read. */
static void Enlarge16(br_uint_16* p, int w, int h, int uw, int uh) {
    int x, y;

    for (y = uh - 1; y >= 0; y--) {
        for (x = uw - 1; x >= 0; x--) {
            p[y * uw + x] = p[(y * h / uh) * w + x * w / uw];
        }
    }
}

/* 8-bit-per-channel colour to ARGB1555. Pure black is the game's colour key
 * (see brender.frag.glsl) and gets alpha 0; it only matters to polygons sent
 * to the punch-through list. */
static br_uint_16 To1555(unsigned r, unsigned g, unsigned b) {
    if ((r | g | b) == 0) {
        return 0;
    }
    return 0x8000 | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
}

/* Writes the pixelmap as w * h linear texels: ARGB4444 for RGBA4444 sources,
 * ARGB1555 for the rest. */
static int ConvertPixels(struct br_buffer_stored* self, const br_pixelmap* pm, br_uint_16* tmp) {
    const br_uint_8* row;
    const br_colour* clut = self->device->clut->entries;
    int x, y, w = pm->width, h = pm->height;

    row = (const br_uint_8*)pm->pixels + pm->base_y * pm->row_bytes;
    for (y = 0; y < h; y++, row += pm->row_bytes) {
        br_uint_16* out = tmp + y * w;

        switch (pm->type) {
        case BR_PMT_INDEX_8:
            for (x = 0; x < w; x++) {
                br_colour c = clut[row[pm->base_x + x]];
                out[x] = To1555(BR_RED(c), BR_GRN(c), BR_BLU(c));
            }
            break;
        case BR_PMT_RGB_565:
            for (x = 0; x < w; x++) {
                br_uint_16 p = ((const br_uint_16*)row)[pm->base_x + x];
                out[x] = p == 0 ? 0 : (0x8000 | ((p >> 1) & 0x7FE0) | (p & 0x001F));
            }
            break;
        case BR_PMT_RGB_555:
            for (x = 0; x < w; x++) {
                br_uint_16 p = ((const br_uint_16*)row)[pm->base_x + x] & 0x7FFF;
                out[x] = p == 0 ? 0 : (0x8000 | p);
            }
            break;
        case BR_PMT_RGBA_4444:
            /* BRender RGBA4444 is stored as ARGB nibbles, the PVR layout. */
            for (x = 0; x < w; x++) {
                out[x] = ((const br_uint_16*)row)[pm->base_x + x];
            }
            break;
        case BR_PMT_RGB_888:
            for (x = 0; x < w; x++) {
                const br_uint_8* p = row + (pm->base_x + x) * 3;
                out[x] = To1555(p[0], p[1], p[2]); /* R, G, B in memory, as commonrend/pixconv.c reads it */
            }
            break;
        case BR_PMT_RGBX_888:
        case BR_PMT_RGBA_8888:
            for (x = 0; x < w; x++) {
                br_uint_32 p = ((const br_uint_32*)row)[pm->base_x + x];
                out[x] = To1555(BR_RED(p), BR_GRN(p), BR_BLU(p));
            }
            break;
        default:
            return 0;
        }
    }
    return 1;
}

/* Fletcher over a row of aligned words (sh4/scan.S): a += word, b += a, from
 * a = sum, b = 0; returns a ^ b with its halves swapped. A multiply per word
 * (FNV) took twice as long on this every-frame check. */
br_uint_32 DCSumWords(const br_uint_32* p, int words, br_uint_32 sum);

#ifndef C2_ASM_DCSumWords
br_uint_32 DCSumWords(const br_uint_32* p, int words, br_uint_32 sum) {
    br_uint_32 b = 0;

    for (; words > 0; words--) {
        sum += *p++;
        b += sum;
    }
    return sum ^ (b << 16 | b >> 16);
}
#endif

/* A checksum of the visible texels: tells a real change from a repeated BrMapUpdate. */
static br_uint_32 SourceSum(const br_pixelmap* pm) {
    int bpp = pm->type == BR_PMT_INDEX_8 ? 1 : pm->type == BR_PMT_RGB_888 ? 3
        : (pm->type == BR_PMT_RGBX_888 || pm->type == BR_PMT_RGBA_8888) ? 4 : 2;
    const br_uint_8* row = (const br_uint_8*)pm->pixels + pm->base_y * pm->row_bytes + pm->base_x * bpp;
    br_uint_32 sum = 2166136261u ^ pm->type, v;
    int x, y, bytes = pm->width * bpp; /* a multiple of 4: width is at least 8 */

    for (y = 0; y < pm->height; y++, row += pm->row_bytes) {
        /* this runs on HUD textures every frame */
        if (((uintptr_t)row & 3) == 0) {
            sum = DCSumWords((const br_uint_32*)row, (bytes + 3) / 4, sum);
        } else {
            for (x = 0; x < bytes; x += 4) {
                memcpy(&v, row + x, 4);
                sum = (sum ^ v) * 16777619u;
            }
        }
    }
    return sum;
}

/* LOAD-TWIDDLE: the same layout as pvr_txr_load_ex(), which spends most of its
 * time dividing and spreading bits for every texel. Sides are powers of two. */
static void Twiddle16(const br_uint_16* src, br_uint_32* dst, int w, int h) {
    int min = w < h ? w : h, mask = min - 1, x, y;

    SpreadInit();
    for (y = 0; y < h; y += 2, src += 2 * w) {
        for (x = 0; x < w; x++) {
            /* two texels of a column are neighbours: one 32-bit write */
            unsigned i = (gSpread[y & mask] | (gSpread[x & mask] << 1)) + ((x & ~mask) + (y & ~mask)) * min;

            dst[i >> 1] = src[x] | ((br_uint_32)src[x + w] << 16);
        }
    }
}

static void Twiddle4(const br_uint_8* src, br_uint_16* dst, int w, int h) {
    int min = w < h ? w : h, mask = min - 1, x, y;

    SpreadInit();
    for (y = 0; y < h; y += 2, src += w) {
        for (x = 0; x < w; x += 2) {
            unsigned p = src[x >> 1], q = src[(x + w) >> 1];
            unsigned i = (gSpread[(y & mask) >> 1] | (gSpread[(x & mask) >> 1] << 1))
                + (((x & ~mask) + (y & ~mask)) * min >> 2);

            dst[i] = (p & 15) | ((q & 15) << 4) | ((p >> 4) << 8) | ((q >> 4) << 12);
        }
    }
}
/* END-TWIDDLE */

/* n columns of two RGB565 rows to ARGB1555 (0 stays transparent), each pair
 * written where Twiddle16() would put it (sh4/texture.S) */
void DCTwiddle565Block(const br_uint_16* top, const br_uint_16* bottom, br_uint_8* dst, const br_uint_32* spread, int n);

#ifndef C2_ASM_DCTwiddle565Block
static inline br_uint_32 From565(br_uint_32 p) {
    return p == 0 ? 0 : (0x8000 | ((p >> 1) & 0x7FE0) | (p & 0x001F));
}

void DCTwiddle565Block(const br_uint_16* top, const br_uint_16* bottom, br_uint_8* dst, const br_uint_32* spread, int n) {
    int x;

    for (x = 0; x < n; x++) {
        *(br_uint_32*)(dst + 4 * spread[x]) = From565(top[x]) | (From565(bottom[x]) << 16);
    }
}
#endif

/* the same for texels that need no conversion (RGBA4444) */
void DCTwiddle16Block(const br_uint_16* top, const br_uint_16* bottom, br_uint_8* dst, const br_uint_32* spread, int n);

#ifndef C2_ASM_DCTwiddle16Block
void DCTwiddle16Block(const br_uint_16* top, const br_uint_16* bottom, br_uint_8* dst, const br_uint_32* spread, int n) {
    int x;

    for (x = 0; x < n; x++) {
        *(br_uint_32*)(dst + 4 * spread[x]) = top[x] | ((br_uint_32)bottom[x] << 16);
    }
}
#endif

/* ConvertPixels() and Twiddle16() in one pass, for the 16-bit HUD maps the game
 * redraws during a race (RGB565 or RGBA4444) */
static void TwiddleDirect(const br_pixelmap* pm, br_uint_32* dst, int w, int h) {
    const br_uint_8* row = (const br_uint_8*)pm->pixels + pm->base_y * pm->row_bytes + pm->base_x * 2;
    int min = w < h ? w : h, mask = min - 1, x, y;

    SpreadInit();
    for (y = 0; y < h; y += 2, row += 2 * pm->row_bytes) {
        for (x = 0; x < w; x += min) {
            unsigned i = gSpread[y & mask] + (x + (y & ~mask)) * min;

            (pm->type == BR_PMT_RGB_565 ? DCTwiddle565Block : DCTwiddle16Block)((const br_uint_16*)row + x,
                (const br_uint_16*)(row + pm->row_bytes) + x, (br_uint_8*)dst + 2 * i, gSpread, min);
        }
    }
}

/*
 * Converts the source pixelmap to a 16-bit PVR format and uploads it
 * twiddled. Everything becomes ARGB1555 except RGBA4444 sources (glass,
 * smoke), which keep their alpha as ARGB4444 and are drawn blended.
 *
 * shortcut: no mipmaps. When PVR memory runs out the texture stays NULL and
 * its polygons are drawn untextured.
 */
/* The VQ data of a world texture that pretex compressed when the disc was
 * built, or NULL for ordinary pixels. */
static const br_uint_8* Precompressed(const br_pixelmap* pm, br_uint_32* size) {
    const br_uint_8* p = pm->pixels;

    if ((pm->type != BR_PMT_RGB_565 && pm->type != BR_PMT_RGBA_4444) || pm->width * pm->height < VQ_MIN_TEXELS
            || memcmp(p, "DCVQ", 4) != 0) {
        return NULL;
    }
    memcpy(size, p + 4, 4);
    return *size == (br_uint_32)(VQ_CODES * 8 + pm->width * pm->height / 4) ? p + 8 : NULL;
}

/* A track can want more textures than the video RAM holds, and a failed one is
 * tried again whenever it is drawn: KallistiOS would report each try over the
 * serial line, which stalls the frame. */
static pvr_ptr_t TextureAlloc(size_t size) {
    return pvr_mem_available() >= size + 64 ? pvr_mem_malloc(size) : NULL;
}

static br_error UploadPrecompressed(struct br_buffer_stored* self, const br_uint_8* data, br_uint_32 size) {
    br_pixelmap* pm = self->source;
    br_uint_8* aligned = memalign(32, (size + 31) & ~31);

    if (self->txr != NULL) {
        pvr_mem_free(self->txr);
    }
    self->txr = aligned != NULL ? TextureAlloc((size + 31) & ~31) : NULL;
    if (self->txr == NULL) {
        free(aligned);
        return BRE_FAIL;
    }
    memcpy(aligned, data, size);
    pvr_txr_load(aligned, self->txr, (size + 31) & ~31);
    free(aligned);
    self->width = pm->width;
    self->height = pm->height;
    self->blended = pm->type == BR_PMT_RGBA_4444;
    self->txr_fmt = (self->blended ? PVR_TXRFMT_ARGB4444 : PVR_TXRFMT_ARGB1555) | PVR_TXRFMT_VQ_ENABLE;
    self->palette_pointer = NULL;
    self->paletted_source_dirty = BR_FALSE;
    return BRE_OK;
}

/* Effect textures (smoke, flames, splashes, oil and blood smears, the repulsor)
 * that the game loads once and only the PVR draws: their main-RAM pixels go
 * once they are in video memory. */
static int DrawnOnly(const br_pixelmap* pm) {
    static const char* const names[] = { "SMOKE", "FLM", "CSPL", "OIL", "OILSMEAR", "GIBSMEAR", "ROBSMEAR", "REPULSE" };
    const char* id = pm->identifier;
    size_t i, n;

    if (id == NULL) {
        return 0;
    }
    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        n = strlen(names[i]);
        /* "FLM" and "CSPL" are prefixes of numbered frames, the rest whole names */
        if (strncmp(id, names[i], n) == 0 && (id[n] == '\0' || id[n] == '.' || i == 1 || i == 2)) {
            return 1;
        }
    }
    return 0;
}

br_error BufferStoredDCUpload(struct br_buffer_stored* self) {
    br_pixelmap* pm = self->source;
    br_uint_16* tmp;
    br_uint_32 sum;
    int w, h, uw, uh;

    if (pm == NULL || pm->pixels == NULL) {
        return BRE_FAIL;
    }
    w = pm->width;
    h = pm->height;
    uw = TextureSide(w);
    uh = TextureSide(h);
    if (uw == 0 || uh == 0) {
        return BRE_FAIL;
    }
    {
        br_uint_32 size;
        const br_uint_8* data = Precompressed(pm, &size);

        if (data != NULL) {
            return UploadPrecompressed(self, data, size);
        }
    }
    sum = SourceSum(pm);
    /* the game updates some HUD maps every frame without changing them */
    if (self->txr != NULL && self->width == uw && self->height == uh && self->source_sum == sum
            && (pm->type != BR_PMT_INDEX_8
                || (self->palette_pointer == self->device->clut && self->palette_revision == self->device->clut->revision))) {
        self->paletted_source_dirty = BR_FALSE;
        return BRE_OK;
    }
    if (self->txr != NULL && (self->width != uw || self->height != uh)) {
        pvr_mem_free(self->txr);
        self->txr = NULL;
    }
    if (self->txr == NULL && (self->txr = TextureAlloc(uw * uh * 2)) == NULL) {
        return BRE_FAIL;
    }
    self->width = uw;
    self->height = uh;
    self->source_sum = sum;
    self->blended = pm->type == BR_PMT_RGBA_4444;
    self->txr_fmt = self->blended ? PVR_TXRFMT_ARGB4444 : PVR_TXRFMT_ARGB1555;

    if ((pm->type == BR_PMT_RGB_565 || pm->type == BR_PMT_RGBA_4444) && uw == w && uh == h) {
        TwiddleDirect(pm, (br_uint_32*)self->txr, w, h);
    } else {
        tmp = BrScratchAllocate(uw * uh * 2);
        if (!ConvertPixels(self, pm, tmp)) {
            BrScratchFree(tmp);
            pvr_mem_free(self->txr);
            self->txr = NULL;
            return BRE_FAIL;
        }
        if (uw != w || uh != h) {
            Enlarge16(tmp, w, h, uw, uh);
        }
        Twiddle16(tmp, (br_uint_32*)self->txr, uw, uh);
        BrScratchFree(tmp);
    }

    /* 8-bit textures follow the device palette: remember which revision this
     * conversion used (StateDCFillModelTexture reports when it is stale). */
    if (pm->type == BR_PMT_INDEX_8) {
        self->palette_pointer = self->device->clut;
        self->palette_revision = self->device->clut->revision;
    } else {
        self->palette_pointer = NULL;
    }
    self->paletted_source_dirty = BR_FALSE;
    if (DrawnOnly(pm)) {
        /* without pixels a later upload is a no-op: the video copy stays */
        BrResFree(pm->pixels);
        pm->pixels = NULL;
    }
    return BRE_OK;
}

/* Font pages are kept as 4-bit textures: one PVR palette bank of 16 ARGB4444
 * colours per font slot, entry 0 transparent.
 * shortcut: 15 colours per font, mostly taken from its first page, so gradient
 * fonts are approximated. Build the bank from all pages if text shows bands. */
static br_uint_16 gFontPalettes[64][16];
static int gFontPaletteUsed[64];

void BufferStoredDCResetPalette(int bank) {
    gFontPaletteUsed[bank] = 1;
    pvr_set_pal_entry(bank * 16, 0);
}

/* A baked font brings its whole palette (font.c). */
void BufferStoredDCSetPalette(int bank, const br_uint_16* pal) {
    int i;

    gFontPaletteUsed[bank] = 1;
    for (i = 1; i < 16 && pal[i] != 0; i++) {
        gFontPalettes[bank][i] = pal[i];
        pvr_set_pal_entry(bank * 16 + i, pal[i]);
        gFontPaletteUsed[bank]++;
    }
}

/* For a finished ARGB4444 font page: replaces its video copy with a 4-bit one
 * and frees the main-RAM pixels. The game never reads or redraws a finished
 * page, and without pixels a later upload is a no-op. */
void BufferStoredDCCompactPage(br_pixelmap* pm, int bank) {
    struct br_buffer_stored* self;
    pvr_ptr_t small;
    br_uint_8* tmp;
    const br_uint_16* pixels;
    int i, used, w, h;

    if (pm == NULL || pm->pixels == NULL || pm->type != BR_PMT_RGBA_4444) {
        return;
    }
    self = (struct br_buffer_stored*)pm->stored;
    if (self == NULL || self->txr == NULL) {
        return; /* the upload failed: keep the pixels so it can be retried */
    }
    w = pm->width;
    h = pm->height;
    if (w != self->width || h != self->height) {
        return; /* a stretched page: the 16-bit copy stays in use */
    }
    small = TextureAlloc(w * h / 2);
    if (small != NULL) { /* else the 16-bit copy stays in use */
        pixels = (const br_uint_16*)((const br_uint_8*)pm->pixels + pm->base_y * pm->row_bytes) + pm->base_x;
        used = FontPaletteGrow(gFontPalettes[bank], gFontPaletteUsed[bank], pixels, pm->row_bytes, w, h);
        for (i = gFontPaletteUsed[bank]; i < used; i++) {
            pvr_set_pal_entry(bank * 16 + i, gFontPalettes[bank][i]);
        }
        gFontPaletteUsed[bank] = used;
        tmp = BrScratchAllocate(w * h / 2);
        FontPaletteIndex(gFontPalettes[bank], used, pixels, pm->row_bytes, w, h, tmp);
        Twiddle4(tmp, (br_uint_16*)small, w, h);
        BrScratchFree(tmp);
        pvr_mem_free(self->txr);
        self->txr = small;
        self->txr_fmt = PVR_TXRFMT_PAL4BPP | PVR_TXRFMT_4BPP_PAL(bank);
    }
    BrResFree(pm->pixels);
    pm->pixels = NULL;
}

/* The game still reads four texels of a water texture (the underwater tint):
 * pretex stored them behind compressed data, else they come from the pixels. */
static void KeepSamples(struct br_buffer_stored* self, const br_pixelmap* pm) {
    br_uint_32 size;
    const br_uint_8* data = Precompressed(pm, &size);
    int i, bpp = pm->type == BR_PMT_INDEX_8 ? 1 : 2;

    if (data != NULL) {
        memcpy(self->samples, data + size, sizeof(self->samples));
    } else if (pm->type == BR_PMT_INDEX_8 || pm->type == BR_PMT_RGB_565 || pm->type == BR_PMT_RGB_555
            || pm->type == BR_PMT_RGBA_4444) {
        for (i = 0; i < 4; i++) {
            int x = (i & 1) ? pm->width - pm->width / 4 : pm->width / 4;
            int y = (i & 2) ? pm->height - pm->height / 4 : pm->height / 4;
            const br_uint_8* p = (const br_uint_8*)pm->pixels + (pm->base_y + y) * pm->row_bytes + (pm->base_x + x) * bpp;

            self->samples[i] = bpp == 1 ? *p : *(const br_uint_16*)p;
        }
    } else {
        return;
    }
    self->sampled = BR_TRUE;
}

int BufferStoredDCSamples(const br_pixelmap* pm, br_uint_16 out[4]) {
    const struct br_buffer_stored* self = pm != NULL ? (const struct br_buffer_stored*)pm->stored : NULL;

    if (self == NULL || !self->sampled) {
        return 0;
    }
    memcpy(out, self->samples, sizeof(self->samples));
    return 1;
}

/* For a loaded world texture the game only draws: replaces its video copy with
 * a VQ one and frees the main-RAM pixels.
 * shortcut: palette changes no longer reach 8-bit textures compacted here. */
void BufferStoredDCCompressTexture(br_pixelmap* pm) {
    struct br_buffer_stored* self;
    int w, h, size, blended;

    if (pm == NULL || pm->pixels == NULL) {
        return;
    }
    self = (struct br_buffer_stored*)pm->stored;
    if (self == NULL || self->txr == NULL) {
        return; /* not uploaded: keep the pixels so it can be retried */
    }
    w = pm->width;
    h = pm->height;
    size = (VQ_CODES * 8 + w * h / 4 + 31) & ~31;
    blended = pm->type == BR_PMT_RGBA_4444;
    if (w * h >= VQ_MIN_TEXELS && IsPow2InRange(w) && IsPow2InRange(h) && !(self->txr_fmt & PVR_TXRFMT_VQ_ENABLE)) {
        br_uint_16* texels = malloc(w * h * 2);
        br_uint_8* vq = memalign(32, size);

        if (texels != NULL && vq != NULL && ConvertPixels(self, pm, texels) && VQEncode(vq, texels, w, h, blended)) {
            /* the 16-bit copy goes first: video memory may be nearly full */
            pvr_mem_free(self->txr);
            self->txr = TextureAlloc(size);
            if (self->txr != NULL) {
                pvr_txr_load(vq, self->txr, size);
                self->txr_fmt = (blended ? PVR_TXRFMT_ARGB4444 : PVR_TXRFMT_ARGB1555) | PVR_TXRFMT_VQ_ENABLE;
            }
        }
        free(texels);
        free(vq);
        if (self->txr == NULL) {
            BufferStoredDCUpload(self);
            return;
        }
    }
    self->palette_pointer = NULL;
    KeepSamples(self, pm);
    BrResFree(pm->pixels);
    pm->pixels = NULL;
}

br_error BR_CMETHOD_DECL(br_buffer_stored_dc, update)(struct br_buffer_stored* self, struct br_device_pixelmap* pm,
    br_token_value* tv) {
    (void)tv;
    self->source = (br_pixelmap*)pm;
    self->source_flags = pm->pm_flags;
    /* A texture that cannot be uploaded is still a valid object: its
     * polygons are drawn untextured. */
    BufferStoredDCUpload(self);
    return BRE_OK;
}

void BR_CMETHOD_DECL(br_buffer_stored_dc, free)(br_object* _self) {
    struct br_buffer_stored* self = (struct br_buffer_stored*)_self;

    ObjectContainerRemove(self->renderer, (br_object*)self);
    if (self->txr != NULL) {
        pvr_mem_free(self->txr);
    }
    BrResFreeNoCallback(self);
}
