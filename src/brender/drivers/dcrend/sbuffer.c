/* Stored buffers (textures). The shared object scaffolding is in
 * commonrend/sbuffer_common.c. */
#include "drv.h"

#include <malloc.h>
#include <stdlib.h>
#include <string.h>

#include "sbuffer_dc.h"

void BufferStoredDCInitFields(struct br_buffer_stored* self) {
    self->txr = NULL;
    self->txr_fmt = 0;
    self->blended = BR_FALSE;
    self->paletted_source_dirty = BR_FALSE;
    self->palette_revision = 0;
    self->palette_pointer = NULL;
}

static int IsPow2InRange(int v) {
    return v >= 8 && v <= 1024 && (v & (v - 1)) == 0;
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

/* FNV-1a over the visible texels: tells a real change from a repeated BrMapUpdate. */
static br_uint_32 SourceSum(const br_pixelmap* pm) {
    int bpp = pm->type == BR_PMT_INDEX_8 ? 1 : pm->type == BR_PMT_RGB_888 ? 3
        : (pm->type == BR_PMT_RGBX_888 || pm->type == BR_PMT_RGBA_8888) ? 4 : 2;
    const br_uint_8* row = (const br_uint_8*)pm->pixels + pm->base_y * pm->row_bytes + pm->base_x * bpp;
    br_uint_32 sum = 2166136261u ^ pm->type, v;
    int x, y, bytes = pm->width * bpp; /* a multiple of 4: width is at least 8 */

    for (y = 0; y < pm->height; y++, row += pm->row_bytes) {
        for (x = 0; x < bytes; x += 4) {
            memcpy(&v, row + x, 4);
            sum = (sum ^ v) * 16777619u;
        }
    }
    return sum;
}

/*
 * Converts the source pixelmap to a 16-bit PVR format and uploads it
 * twiddled. Everything becomes ARGB1555 except RGBA4444 sources (glass,
 * smoke), which keep their alpha as ARGB4444 and are drawn blended.
 *
 * shortcut: no mipmaps. When PVR memory runs out the texture stays NULL and
 * its polygons are drawn untextured.
 */
br_error BufferStoredDCUpload(struct br_buffer_stored* self) {
    br_pixelmap* pm = self->source;
    br_uint_16* tmp;
    br_uint_32 sum;
    int w, h;

    if (pm == NULL || pm->pixels == NULL) {
        return BRE_FAIL;
    }
    w = pm->width;
    h = pm->height;
    if (!IsPow2InRange(w) || !IsPow2InRange(h)) {
        return BRE_FAIL;
    }
    sum = SourceSum(pm);
    /* the game updates some HUD maps every frame without changing them */
    if (self->txr != NULL && self->width == w && self->height == h && self->source_sum == sum
            && (pm->type != BR_PMT_INDEX_8
                || (self->palette_pointer == self->device->clut && self->palette_revision == self->device->clut->revision))) {
        self->paletted_source_dirty = BR_FALSE;
        return BRE_OK;
    }
    if (self->txr != NULL && (self->width != w || self->height != h)) {
        pvr_mem_free(self->txr);
        self->txr = NULL;
    }
    if (self->txr == NULL && (self->txr = pvr_mem_malloc(w * h * 2)) == NULL) {
        return BRE_FAIL;
    }
    self->width = w;
    self->height = h;
    self->source_sum = sum;
    self->blended = pm->type == BR_PMT_RGBA_4444;
    self->txr_fmt = self->blended ? PVR_TXRFMT_ARGB4444 : PVR_TXRFMT_ARGB1555;

    tmp = BrScratchAllocate(w * h * 2);
    if (!ConvertPixels(self, pm, tmp)) {
        BrScratchFree(tmp);
        pvr_mem_free(self->txr);
        self->txr = NULL;
        return BRE_FAIL;
    }
    pvr_txr_load_ex(tmp, self->txr, w, h, PVR_TXRLOAD_16BPP);
    BrScratchFree(tmp);

    /* 8-bit textures follow the device palette: remember which revision this
     * conversion used (StateDCFillModelTexture reports when it is stale). */
    if (pm->type == BR_PMT_INDEX_8) {
        self->palette_pointer = self->device->clut;
        self->palette_revision = self->device->clut->revision;
    } else {
        self->palette_pointer = NULL;
    }
    self->paletted_source_dirty = BR_FALSE;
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

/* Nearest opaque entry of the bank; *dist stays huge while the bank is empty. */
static int FontPaletteNearest(int bank, br_uint_16 c, int* dist) {
    int i, best = 0;

    *dist = 0x7FFFFFFF;
    for (i = 1; i < gFontPaletteUsed[bank]; i++) {
        br_uint_16 p = gFontPalettes[bank][i];
        int r = ((c >> 8) & 15) - ((p >> 8) & 15);
        int g = ((c >> 4) & 15) - ((p >> 4) & 15);
        int b = (c & 15) - (p & 15);
        if (r * r + g * g + b * b < *dist) {
            *dist = r * r + g * g + b * b;
            best = i;
        }
    }
    return best;
}

/* Gives free entries to the page colours furthest from those already in the
 * bank, until all are within one step on two channels or the bank is full. */
static void FontPaletteExtend(int bank, const br_pixelmap* pm) {
    int x, y, dist;

    while (gFontPaletteUsed[bank] < 16) {
        br_uint_16 furthest = 0;
        int worst = 2;

        for (y = 0; y < pm->height; y++) {
            const br_uint_16* row = (const br_uint_16*)((const br_uint_8*)pm->pixels + (pm->base_y + y) * pm->row_bytes) + pm->base_x;
            for (x = 0; x < pm->width; x++) {
                if (row[x] >> 12) {
                    FontPaletteNearest(bank, row[x], &dist);
                    if (dist > worst) {
                        worst = dist;
                        furthest = row[x];
                    }
                }
            }
        }
        if (furthest == 0) {
            return;
        }
        gFontPalettes[bank][gFontPaletteUsed[bank]] = furthest;
        pvr_set_pal_entry(bank * 16 + gFontPaletteUsed[bank], furthest);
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
    int x, y, w, h, dist;

    if (pm == NULL || pm->pixels == NULL || pm->type != BR_PMT_RGBA_4444) {
        return;
    }
    self = (struct br_buffer_stored*)pm->stored;
    if (self == NULL || self->txr == NULL) {
        return; /* the upload failed: keep the pixels so it can be retried */
    }
    w = pm->width;
    h = pm->height;
    small = pvr_mem_malloc(w * h / 2);
    if (small != NULL) { /* else the 16-bit copy stays in use */
        FontPaletteExtend(bank, pm);
        tmp = BrScratchAllocate(w * h / 2);
        memset(tmp, 0, w * h / 2);
        for (y = 0; y < h; y++) {
            const br_uint_16* row = (const br_uint_16*)((const br_uint_8*)pm->pixels + (pm->base_y + y) * pm->row_bytes) + pm->base_x;
            for (x = 0; x < w; x++) {
                if (row[x] >> 12) {
                    /* even x is the low nibble */
                    tmp[(y * w + x) >> 1] |= FontPaletteNearest(bank, row[x], &dist) << ((x & 1) * 4);
                }
            }
        }
        pvr_txr_load_ex(tmp, small, w, h, PVR_TXRLOAD_4BPP);
        BrScratchFree(tmp);
        pvr_mem_free(self->txr);
        self->txr = small;
        self->txr_fmt = PVR_TXRFMT_PAL4BPP | PVR_TXRFMT_4BPP_PAL(bank);
    }
    BrResFree(pm->pixels);
    pm->pixels = NULL;
}

/* VQ compression of world textures at load: a 2 KiB codebook of 256 blocks of
 * 2x2 texels and a byte per block, about 1/7 of the 16-bit size. */
#define VQ_CODES 256
#define VQ_ITERATIONS 2
#define VQ_TRAIN_BLOCKS 2048
#define VQ_MIN_TEXELS (64 * 64) /* the codebook does not pay off below this */

typedef struct {
    br_uint_8 c[16]; /* alpha, red, green, blue of 4 texels */
} tVQBlock;

static void VQUnpack(tVQBlock* out, int texel, br_uint_16 p, int blended) {
    br_uint_8* c = &out->c[texel * 4];

    if (blended) {
        c[0] = (p >> 12) * 2;
        c[1] = ((p >> 8) & 15) * 2;
        c[2] = ((p >> 4) & 15) * 2;
        c[3] = (p & 15) * 2;
    } else { /* alpha weighs double: a moved cut-out edge shows */
        c[0] = (p >> 15) * 62;
        c[1] = (p >> 10) & 31;
        c[2] = (p >> 5) & 31;
        c[3] = p & 31;
    }
}

static br_uint_16 VQPack(const tVQBlock* b, int texel, int blended) {
    const br_uint_8* c = &b->c[texel * 4];

    if (blended) {
        return ((c[0] / 2) << 12) | ((c[1] / 2) << 8) | ((c[2] / 2) << 4) | (c[3] / 2);
    }
    return c[0] > 31 ? (0x8000 | (c[1] << 10) | (c[2] << 5) | c[3]) : 0;
}

/* Reads block number index in codebook texel order: (0,0), (0,1), (1,0), (1,1). */
static void VQBlockAt(tVQBlock* b, const br_uint_16* src, int w, int index, int blended) {
    const br_uint_16* p = src + (index / (w / 2)) * 2 * w + (index % (w / 2)) * 2;

    VQUnpack(b, 0, p[0], blended);
    VQUnpack(b, 1, p[w], blended);
    VQUnpack(b, 2, p[1], blended);
    VQUnpack(b, 3, p[w + 1], blended);
}

static int VQSum(const tVQBlock* b) {
    int j, sum = 0;

    for (j = 0; j < 16; j++) {
        sum += b->c[j];
    }
    return sum;
}

/* Orders the codebook by block sum, as VQNearest needs. Training moves codes
 * little, so after the first pass the insertion sort is nearly linear. */
static void VQSort(tVQBlock* codes, int* sums) {
    int i, j;

    for (i = 0; i < VQ_CODES; i++) {
        tVQBlock code = codes[i];
        int sum = VQSum(&code);

        for (j = i; j > 0 && sums[j - 1] > sum; j--) {
            codes[j] = codes[j - 1];
            sums[j] = sums[j - 1];
        }
        codes[j] = code;
        sums[j] = sum;
    }
}

/* Squared distance, abandoned once it reaches limit. */
static inline int VQDistance(const tVQBlock* x, const tVQBlock* y, int limit) {
    int j, dist = 0;

    for (j = 0; j < 16 && dist < limit; j += 4) {
        int a = x->c[j] - y->c[j];
        int r = x->c[j + 1] - y->c[j + 1];
        int g = x->c[j + 2] - y->c[j + 2];
        int u = x->c[j + 3] - y->c[j + 3];

        dist += a * a + r * r + g * g + u * u;
    }
    return dist;
}

/* Nearest code. (difference of sums)^2 <= 16 * distance, so a walk outwards
 * from the codes with the closest sum stops as soon as that bound passes the
 * best found, usually after a small part of the codebook. */
static int VQNearest(const tVQBlock* codes, const int* sums, const tVQBlock* b) {
    int sum = VQSum(b), best = 0, best_dist = 1 << 26;
    int low = 0, high = VQ_CODES, side;
    int next[2];

    while (low < high) { /* first code with at least this sum */
        int mid = (low + high) / 2;

        if (sums[mid] < sum) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    next[0] = low - 1;
    next[1] = low;
    while (next[0] >= 0 || next[1] < VQ_CODES) {
        for (side = 0; side < 2; side++) {
            int i = next[side], d, dist;

            if (i < 0 || i >= VQ_CODES) {
                continue;
            }
            d = sums[i] - sum;
            if (d * d >= 16 * best_dist) {
                next[side] = side ? VQ_CODES : -1;
                continue;
            }
            dist = VQDistance(&codes[i], b, best_dist);
            if (dist < best_dist) {
                best_dist = dist;
                best = i;
            }
            next[side] = i + (side ? 1 : -1);
        }
    }
    return best;
}

/* The bits of v spread to the even positions, for twiddled addresses. */
static unsigned Spread(unsigned v) {
    unsigned out = 0, bit;

    for (bit = 0; bit < 10; bit++) {
        out |= (v & (1u << bit)) << bit;
    }
    return out;
}

/* Writes the codebook and twiddled indices of a w x h 16-bit texture to out
 * (2048 + w * h / 4 bytes). */
static int VQEncode(br_uint_8* out, const br_uint_16* src, int w, int h, int blended) {
    int bw = w / 2, bh = h / 2, n = bw * bh, min = bw < bh ? bw : bh;
    int step = n > VQ_TRAIN_BLOCKS ? n / VQ_TRAIN_BLOCKS : 1;
    int i, j, it;
    tVQBlock* codes = malloc(VQ_CODES * sizeof(tVQBlock));
    unsigned(*sum)[17] = malloc(VQ_CODES * sizeof(*sum));
    int* sorted = malloc(n * sizeof(int));
    br_uint_16* keys = malloc(n * sizeof(br_uint_16));
    int count[1024];
    br_uint_16* book = (br_uint_16*)out;
    br_uint_8* indices = out + VQ_CODES * 8;
    int sums[VQ_CODES];
    tVQBlock b;
    int ok = codes != NULL && sum != NULL && sorted != NULL && keys != NULL;

    if (ok) {
        /* initial codes: blocks spread evenly over the brightness order */
        memset(count, 0, sizeof(count));
        for (i = 0; i < n; i++) {
            int key = 0;

            VQBlockAt(&b, src, w, i, blended);
            for (j = 0; j < 16; j++) {
                key += b.c[j];
            }
            keys[i] = key; /* at most 4 * (62 + 3 * 31) = 620 */
            count[key]++;
        }
        for (i = 0, j = 0; i < 1024; i++) {
            int c = count[i];

            count[i] = j;
            j += c;
        }
        for (i = 0; i < n; i++) {
            sorted[count[keys[i]]++] = i;
        }
        for (i = 0; i < VQ_CODES; i++) {
            VQBlockAt(&codes[i], src, w, sorted[(i * n + n / 2) / VQ_CODES], blended);
        }
        for (it = 0; it < VQ_ITERATIONS; it++) {
            VQSort(codes, sums);
            memset(sum, 0, VQ_CODES * sizeof(*sum));
            for (i = 0; i < n; i += step) {
                int k;

                VQBlockAt(&b, src, w, i, blended);
                k = VQNearest(codes, sums, &b);
                for (j = 0; j < 16; j++) {
                    sum[k][j] += b.c[j];
                }
                sum[k][16]++;
            }
            for (i = 0; i < VQ_CODES; i++) {
                if (sum[i][16] != 0) {
                    for (j = 0; j < 16; j++) {
                        codes[i].c[j] = (sum[i][j] + sum[i][16] / 2) / sum[i][16];
                    }
                }
            }
        }
        VQSort(codes, sums);
        for (i = 0; i < VQ_CODES; i++) {
            for (j = 0; j < 4; j++) {
                book[i * 4 + j] = VQPack(&codes[i], j, blended);
            }
        }
        for (i = 0; i < n; i++) {
            int x = i % bw, y = i / bw;

            VQBlockAt(&b, src, w, i, blended);
            indices[(Spread(y & (min - 1)) | (Spread(x & (min - 1)) << 1)) + (x / min + y / min) * min * min]
                = VQNearest(codes, sums, &b);
        }
    }
    free(codes);
    free(sum);
    free(sorted);
    free(keys);
    return ok;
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
    if (w * h >= VQ_MIN_TEXELS) {
        br_uint_16* texels = malloc(w * h * 2);
        br_uint_8* vq = memalign(32, size);

        if (texels != NULL && vq != NULL && ConvertPixels(self, pm, texels) && VQEncode(vq, texels, w, h, blended)) {
            /* the 16-bit copy goes first: video memory may be nearly full */
            pvr_mem_free(self->txr);
            self->txr = pvr_mem_malloc(size);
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
