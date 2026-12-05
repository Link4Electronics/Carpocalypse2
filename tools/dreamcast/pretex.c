/* Disc build tool (runs on the PC): compresses the large textures of a .TWT
 * pack's PIXIES.P16 to PVR VQ, so the game loads them as they are.
 *   pretex in.twt out.twt      pretex --fonts DATA outdir      pretex --test
 * A compressed pixelmap keeps its header; its pixel block holds "DCVQ", the
 * data size (little-endian), the codebook and indices, and four original texels
 * (little-endian) at the quarter points: the underwater tint is made of them. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t br_uint_8;
typedef uint16_t br_uint_16;
typedef uint32_t br_uint_32;

/* no hurry here: exact search over every block, several passes */
#define VQ_ITERATIONS 8
#define VQ_TRAIN_BLOCKS (1 << 20)
#define VQ_PRUNE 16
#include "../../src/brender/drivers/dcrend/vq.h"
#include "../../src/brender/drivers/dcrend/fontpal.h"

static void* Need(size_t size) {
    void* p = malloc(size);

    if (p == NULL) {
        fprintf(stderr, "pretex: out of memory\n");
        exit(1);
    }
    return p;
}

static uint32_t Get32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static void Put32(uint8_t* p, uint32_t v) { p[0] = v >> 24, p[1] = v >> 16, p[2] = v >> 8, p[3] = v; }
static uint32_t Get32LE(const uint8_t* p) { return (uint32_t)p[3] << 24 | p[2] << 16 | p[1] << 8 | p[0]; }
static void Put32LE(uint8_t* p, uint32_t v) { p[3] = v >> 24, p[2] = v >> 16, p[1] = v >> 8, p[0] = v; }

static int IsPow2InRange(int v) { return v >= 8 && v <= 1024 && (v & (v - 1)) == 0; }

/* Rewrites the BRender chunks of in to out (out is never longer). Returns the
 * new length, or 0 for a layout it does not know. In a shared pack (group: no
 * race .TXT) a 640x480 picture is cut to 8x8: it is a copy of a race map under
 * the group's name, which every race pack replaces with its own; loading both
 * costs 600 K of RAM each time. */
static size_t ConvertPix(const uint8_t* in, size_t size, uint8_t* out, int group, int* converted) {
    size_t at = 0, to = 0;
    int type = 0, w = 0, h = 0, mip = 0, cut = 0;

    while (at + 8 <= size) {
        uint32_t id = Get32(in + at), length = Get32(in + at + 4);
        size_t whole = 8 + (size_t)length;

        if (id == 0x3d) { /* pixelmap header: its length field leaves the name out */
            const uint8_t* p = in + at + 8;
            const uint8_t* end;

            if (at + 8 + 14 > size || (end = memchr(p + 13, 0, size - at - 8 - 13)) == NULL) {
                return 0;
            }
            type = p[0], w = p[3] << 8 | p[4], h = p[5] << 8 | p[6], mip = p[11] << 8 | p[12];
            whole = 8 + (size_t)(end + 1 - p);
        } else if (id != 0 && id != 0x12 && id != 0x21 && id != 0x22) {
            return 0;
        }
        if (whole > size - at) {
            return 0;
        }
        if (id == 0x3d && group && w == 640 && h == 480) {
            uint8_t* p = out + to + 8;

            memcpy(out + to, in + at, whole);
            p[1] = 0, p[2] = 16, p[3] = 0, p[4] = 8, p[5] = 0, p[6] = 8;
            cut = 1;
            to += whole;
        } else if (id == 0x21 && cut) {
            Put32(out + to, 0x21);
            Put32(out + to + 4, 8 + 128);
            Put32(out + to + 8, 64);
            Put32(out + to + 12, 2);
            memset(out + to + 16, 0, 128);
            to += 16 + 128;
            cut = 0;
            (*converted)++;
        } else if (id == 0x21 && (type == 5 || type == 18) && mip == 0 && IsPow2InRange(w) && IsPow2InRange(h)
                && w * h >= VQ_MIN_TEXELS && length == 8 + (uint32_t)(w * h * 2) && Get32(in + at + 12) == 2
                && Get32(in + at + 8) == (uint32_t)(w * h)) {
            int blended = type == 18; /* RGBA 4444; the other is RGB 565 */
            uint32_t vq_size = VQ_CODES * 8 + w * h / 4;
            uint32_t data = 8 + vq_size + 8;
            uint16_t* texels = Need(w * h * 2);
            uint8_t* blob = Need(data);
            uint32_t i;

            for (i = 0; i < (uint32_t)(w * h); i++) {
                uint16_t v = in[at + 16 + i * 2] << 8 | in[at + 17 + i * 2];

                if (!blended) { /* as ConvertPixels in sbuffer.c: black is the colour key */
                    v = v == 0 ? 0 : 0x8000 | ((v >> 1) & 0x7FE0) | (v & 0x001F);
                }
                texels[i] = v;
            }
            memset(blob, 0, data);
            memcpy(blob, "DCVQ", 4);
            Put32LE(blob + 4, vq_size);
            if (!VQEncode(blob + 8, texels, w, h, blended)) {
                fprintf(stderr, "pretex: out of memory\n");
                exit(1);
            }
            for (i = 0; i < 4; i++) { /* as UpdateTintedPolyByMaterial picks them */
                int x = (i & 1) ? w - w / 4 : w / 4;
                int y = (i & 2) ? h - h / 4 : h / 4;
                const uint8_t* p = in + at + 16 + (y * w + x) * 2;

                blob[8 + vq_size + i * 2] = p[1];
                blob[8 + vq_size + i * 2 + 1] = p[0];
            }
            Put32(out + to, 0x21);
            Put32(out + to + 4, 8 + data);
            Put32(out + to + 8, data / 2);
            Put32(out + to + 12, 2);
            for (i = 0; i < data; i += 2) { /* the loader swaps each 16-bit element */
                out[to + 16 + i] = blob[i + 1];
                out[to + 17 + i] = blob[i];
            }
            to += 16 + data;
            free(texels);
            free(blob);
            (*converted)++;
        } else {
            memcpy(out + to, in + at, whole);
            to += whole;
        }
        at += whole;
    }
    return at == size ? to : 0;
}

static int ConvertPack(const char* in_path, const char* out_path) {
    FILE* f = fopen(in_path, "rb");
    long size;
    uint8_t *in, *out;
    uint32_t count, i;
    size_t at, to;
    int converted = 0, group = 1;

    if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (size = ftell(f)) < 8) {
        fprintf(stderr, "pretex: cannot read %s\n", in_path);
        return 1;
    }
    rewind(f);
    in = Need(size);
    out = Need(size);
    if (fread(in, 1, size, f) != (size_t)size) {
        fprintf(stderr, "pretex: cannot read %s\n", in_path);
        return 1;
    }
    fclose(f);
    count = Get32LE(in + 4);
    if (count > (uint32_t)(size - 8) / 56) {
        fprintf(stderr, "pretex: %s is not a pack\n", in_path);
        return 1;
    }
    /* header (total size, count), 56 bytes per file (size, name), then the data */
    at = to = 8 + (size_t)count * 56;
    memcpy(out, in, to);
    for (i = 0; i < count; i++) {
        const char* name = (const char*)in + 8 + i * 56 + 4;
        const char* dot = memchr(name, 0, 48);

        if (dot != NULL && dot - name >= 4 && (dot[-4] == '.') && (dot[-3] | 32) == 't' && (dot[-2] | 32) == 'x' && (dot[-1] | 32) == 't') {
            group = 0;
        }
    }
    for (i = 0; i < count; i++) {
        uint8_t* entry = out + 8 + i * 56;
        uint32_t length = Get32LE(entry);
        char name[49] = { 0 };
        size_t done = 0, k;

        memcpy(name, entry + 4, 48);
        for (k = 0; name[k] != 0; k++) {
            name[k] = name[k] >= 'a' && name[k] <= 'z' ? name[k] - 32 : name[k];
        }
        if (at > (size_t)size || length > (size_t)size - at) {
            fprintf(stderr, "pretex: %s is truncated\n", in_path);
            return 1;
        }
        if (strcmp(name, "PIXIES.P16") == 0) {
            done = ConvertPix(in + at, length, out + to, group, &converted);
            if (done == 0) {
                fprintf(stderr, "pretex: %s: unknown PIXIES.P16 layout, left as it is\n", in_path);
            }
        }
        if (done == 0) {
            memcpy(out + to, in + at, length);
            done = length;
        }
        Put32LE(entry, done);
        at += (length + 3) & ~(size_t)3;
        if (i + 1 < count) {
            while (done & 3) {
                out[to + done++] = 0;
            }
        }
        to += done;
    }
    Put32LE(out, to);
    f = fopen(out_path, "wb");
    if (f == NULL || fwrite(out, 1, to, f) != to || fclose(f) != 0) {
        fprintf(stderr, "pretex: cannot write %s\n", out_path);
        return 1;
    }
    printf("%s: %d textures, %ld -> %lu KB\n", in_path, converted, size / 1024, (unsigned long)(to / 1024));
    free(in);
    free(out);
    return 0;
}

/* The game's polygonal fonts (CreatePolyFont, font.c): pack and glyph size of each slot. */
static const struct { const char* name; int size; } gFonts[27] = {
    { "HAND15U", 16 }, { "HAND15", 16 }, { "HAND15U", 16 }, { "HAND15", 16 }, { "SERP15", 16 }, { "SERP30", 32 },
    { "SERP30U", 32 }, { "SERP30", 32 }, { "SERP38U", 64 }, { "SERP38", 64 }, { "HAND10U", 16 }, { "HAND10", 16 },
    { "TINYFONT", 8 }, { "TINYFONT", 8 }, { "TINYFONT", 8 }, { "TINYFONT", 8 }, { "BIGYELLOWTIMER", 32 },
    { "MEDIUM_HEADUP", 16 }, { "MEDIUM_HEADUP", 16 }, { "MEDIUM_HEADUP", 16 }, { "MEDIUM_HEADUP", 16 },
    { "BIG_ITALIC", 32 }, { "BIG_ITALIC", 32 }, { "BIG_ITALIC", 32 }, { "BIG_ITALIC", 32 }, { "NETPOSFONT", 16 },
    { "HAND15LO", 16 },
};

/* The corner colours of FontCol.TXT, as CreatePolyFont applies them to a glyph. */
static void Tint(uint16_t* v, int px, int py, int size, int c[4][3]) {
    float fx = (size > 1) ? (float)px / (size - 1) : 0.f;
    float fy = (size > 1) ? (float)py / (size - 1) : 0.f;
    int r, g, b; /* c: top left, top right, bottom left, bottom right */

    if ((*v >> 12) == 0) {
        return;
    }
    r = (int)((((c[0][0] * (1-fx) + c[1][0] * fx) * (1-fy)) + ((c[2][0] * (1-fx) + c[3][0] * fx) * fy)) * ((*v >> 8 & 0xF) * 17) / 255.f);
    g = (int)((((c[0][1] * (1-fx) + c[1][1] * fx) * (1-fy)) + ((c[2][1] * (1-fx) + c[3][1] * fx) * fy)) * ((*v >> 4 & 0xF) * 17) / 255.f);
    /* the game takes the bottom right blue for the top right as well */
    b = (int)((((c[0][2] * (1-fx) + c[3][2] * fx) * (1-fy)) + ((c[2][2] * (1-fx) + c[3][2] * fx) * fy)) * ((*v & 0xF) * 17) / 255.f);
    r = r > 255 ? 255 : r;
    g = g > 255 ? 255 : g;
    b = b > 255 ? 255 : b;
    *v = (uint16_t)(0xF000 | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4));
}

static uint8_t* ReadWhole(const char* path, size_t* size) {
    FILE* f = fopen(path, "rb");
    long length;
    uint8_t* data;

    if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (length = ftell(f)) < 0) {
        fprintf(stderr, "pretex: cannot read %s\n", path);
        exit(1);
    }
    rewind(f);
    data = Need(length + 1);
    if (fread(data, 1, length, f) != (size_t)length) {
        fprintf(stderr, "pretex: cannot read %s\n", path);
        exit(1);
    }
    fclose(f);
    data[length] = 0;
    *size = length;
    return data;
}

/* The next line that starts with `want` numbers (comment lines are skipped). */
static int Numbers(const char** text, int* out, int want) {
    while (**text != 0) {
        const char* line = *text;
        const char* end = strchr(line, '\n');
        int n = 0;

        *text = end != NULL ? end + 1 : line + strlen(line);
        while (n < want) {
            char* after;
            long v;

            line += strspn(line, " \t,");
            v = strtol(line, &after, 10);
            if (after == line || after > *text) {
                break;
            }
            out[n++] = v;
            line = after;
        }
        if (n == want) {
            return 1;
        }
    }
    return 0;
}

static const uint8_t* Member(const uint8_t* pack, size_t size, const char* wanted, size_t* length) {
    uint32_t count = Get32LE(pack + 4), i;
    size_t at = 8 + (size_t)count * 56;

    for (i = 0; i < count && at <= size; i++) {
        const uint8_t* entry = pack + 8 + i * 56;
        uint32_t n = Get32LE(entry);
        const char* a = (const char*)entry + 4;
        const char* b = wanted;

        while (*a != 0 && (*a >= 'a' && *a <= 'z' ? *a - 32 : *a) == *b) {
            a++, b++;
        }
        if (*a == 0 && *b == 0 && n <= size - at) {
            *length = n;
            return pack + at;
        }
        at += (n + 3) & ~(size_t)3;
    }
    fprintf(stderr, "pretex: no %s in a font pack\n", wanted);
    exit(1);
}

/* One font slot's pages, tinted and reduced to 4 bits, as the game would make
 * them (font.c, LoadBakedFont, reads this):
 *   "DCF1", glyph size, name[16], ASCII offset, character count, glyphs (u32 LE),
 *   16 u16 LE palette entries, per glyph its ASCII code and width, then the
 *   64x64 pages of 2 K each, glyphs in page order. */
static void BakeFont(const char* data, const char* out_dir, int slot, int colour[4][3]) {
    char path[1024];
    size_t pack_size, text_size, pix_size, at;
    uint8_t *pack, *pages, glyphs[256 * 2], header[36] = "DCF1", palette_le[32];
    const uint8_t *text, *pix, *map[256] = { 0 };
    int row[256], width[256], height[256];
    uint16_t page[64 * 64], palette[16] = { 0 };
    int size = gFonts[slot].size, per_page = (64 / size) * (64 / size);
    int head, count, offset, i, n = 0, used = 1, filled = 0, pages_used = 0, name = -1;
    const char* cursor;
    char* copy;
    FILE* f;

    snprintf(path, sizeof(path), "%s/64X48X8/FONTS/%s.TWT", data, gFonts[slot].name);
    pack = ReadWhole(path, &pack_size);
    text = Member(pack, pack_size, "FONT.TXT", &text_size);
    copy = Need(text_size + 1);
    memcpy(copy, text, text_size);
    copy[text_size] = 0;
    cursor = copy;
    /* count, spacing, ASCII offset */
    if (!Numbers(&cursor, &count, 1) || !Numbers(&cursor, &head, 1) || !Numbers(&cursor, &offset, 1)) {
        fprintf(stderr, "pretex: %s: bad FONT.TXT\n", path);
        exit(1);
    }
    pix = Member(pack, pack_size, "PIXIES.P16", &pix_size);
    for (at = 0; at + 8 <= pix_size;) {
        uint32_t id = Get32(pix + at), length = Get32(pix + at + 4);

        if (id == 0x3d) { /* its length field leaves the name out */
            const uint8_t* p = pix + at + 8;
            char* end;
            long code = strtol((const char*)p + 13, &end, 10);

            name = end != (const char*)p + 13 && *end == 0 && code >= 0 && code < 256 ? (int)code : -1;
            if (name >= 0) {
                row[name] = p[1] << 8 | p[2], width[name] = p[3] << 8 | p[4], height[name] = p[5] << 8 | p[6];
            }
            at += 8 + 13 + strlen((const char*)p + 13) + 1;
            continue;
        }
        if (id == 0x21 && name >= 0 && map[name] == NULL) {
            map[name] = pix + at + 16;
            name = -1;
        }
        at += 8 + length;
    }
    pages = Need(256 * 2048);
    memset(page, 0, sizeof(page));
    for (i = 0; i <= count; i++) {
        int ascii = offset + i, x, y, w = 1, tx, ty;

        if (filled == per_page || (i == count && filled != 0)) {
            used = FontPaletteGrow(palette, used, page, 128, 64, 64);
            FontPaletteIndex(palette, used, page, 128, 64, 64, pages + pages_used++ * 2048);
            memset(page, 0, sizeof(page));
            filled = 0;
        }
        if (i == count || ascii < 0 || ascii >= 256 || map[ascii] == NULL) {
            continue;
        }
        tx = filled % (64 / size) * size, ty = filled / (64 / size) * size;
        for (y = 0; y < size && y < height[ascii]; y++) {
            for (x = 0; x < size && x < width[ascii]; x++) {
                const uint8_t* p = map[ascii] + y * row[ascii] + x * 2;
                uint16_t v = p[0] << 8 | p[1];

                Tint(&v, x, y, size, colour);
                page[(ty + y) * 64 + tx + x] = v;
                if (v != 0 && x + 1 > w) {
                    w = x + 1;
                }
            }
        }
        glyphs[n * 2] = ascii, glyphs[n * 2 + 1] = w;
        n++, filled++;
    }
    Put32LE(header + 4, size);
    strncpy((char*)header + 8, gFonts[slot].name, 15);
    Put32LE(header + 24, offset), Put32LE(header + 28, count), Put32LE(header + 32, n);
    for (i = 0; i < 16; i++) {
        palette_le[i * 2] = palette[i], palette_le[i * 2 + 1] = palette[i] >> 8;
    }
    snprintf(path, sizeof(path), "%s/%d.DCF", out_dir, slot);
    f = fopen(path, "wb");
    if (f == NULL || fwrite(header, 1, 36, f) != 36 || fwrite(palette_le, 1, 32, f) != 32
            || fwrite(glyphs, 2, n, f) != (size_t)n || fwrite(pages, 2048, pages_used, f) != (size_t)pages_used
            || fclose(f) != 0) {
        fprintf(stderr, "pretex: cannot write %s\n", path);
        exit(1);
    }
    free(pages);
    free(copy);
    free(pack);
}

static int BakeFonts(const char* data, const char* out_dir) {
    char path[1024];
    size_t size;
    uint8_t* file;
    const char* cursor;
    int slot, corner, colour[4][3];

    snprintf(path, sizeof(path), "%s/FONTCOL.TXT", data);
    file = ReadWhole(path, &size);
    cursor = (const char*)file;
    for (slot = 0; slot < 27; slot++) {
        for (corner = 0; corner < 4; corner++) {
            if (!Numbers(&cursor, colour[corner], 3)) {
                fprintf(stderr, "pretex: FONTCOL.TXT is short\n");
                return 1;
            }
        }
        BakeFont(data, out_dir, slot, colour);
    }
    free(file);
    puts("pretex: 27 fonts baked");
    return 0;
}

/* A two-colour 64x64 texture survives the round trip through the chunks. */
static void Test(void) {
    static uint8_t pix[16 + 26 + 16 + 8192 + 8], out[sizeof(pix)];
    uint8_t* p = pix;
    uint8_t blob[8 + 2048 + 1024 + 8];
    int converted = 0, i;
    size_t length;

    Put32(p, 0x12), Put32(p + 4, 8), p += 16;
    Put32(p, 0x3d), Put32(p + 4, 14);
    p[8] = 5, p[10] = 128, p[12] = 64, p[14] = 64, p += 8 + 13;
    strcpy((char*)p, "TEST"), p += 5;
    Put32(p, 0x21), Put32(p + 4, 8 + 8192), Put32(p + 8, 4096), Put32(p + 12, 2), p += 16;
    for (i = 0; i < 4096; i++) {
        p[i * 2] = (i % 64) < 32 ? 0xF8 : 0x00; /* red | blue */
        p[i * 2 + 1] = (i % 64) < 32 ? 0x00 : 0x1F;
    }
    p += 8192;
    memset(p, 0, 8), p += 8; /* END */
    length = ConvertPix(pix, p - pix, out, 0, &converted);
    assert(converted == 1 && length == (size_t)(p - pix) - 8192 + sizeof(blob));
    for (i = 0; i < (int)sizeof(blob); i++) {
        blob[i] = out[16 + 26 + 16 + (i ^ 1)];
    }
    assert(memcmp(blob, "DCVQ", 4) == 0 && Get32LE(blob + 4) == 3072);
    /* the samples are the source texels: x = 16 is red, x = 48 blue */
    assert(memcmp(blob + 8 + 3072, "\x00\xF8\x1F\x00\x00\xF8\x1F\x00", 8) == 0);
    for (i = 0; i < 1024; i++) { /* twiddled: x supplies the odd bits */
        int x = 0, bit;
        uint16_t texel;

        for (bit = 0; bit < 5; bit++) {
            x |= ((i >> (bit * 2 + 1)) & 1) << bit;
        }
        memcpy(&texel, blob + 8 + blob[8 + 2048 + i] * 8, 2);
        assert(texel == (x < 16 ? 0xFC00 : 0x801F));
    }
    assert(ConvertPix(pix, 40, out, 0, &converted) == 0); /* cut short */
    pix[16 + 8 + 3] = 2, pix[16 + 8 + 4] = 128, pix[16 + 8 + 5] = 1, pix[16 + 8 + 6] = 224; /* 640x480 */
    length = ConvertPix(pix, p - pix, out, 1, &converted);
    assert(converted == 2 && length == (size_t)(p - pix) - 8192 + 128 && out[16 + 8 + 4] == 8 && out[16 + 26 + 7] == 136);
    {
        uint16_t px[4] = { 0, 0xFFFF, 0xF000, 0xFFFF }, pal[16] = { 0 };
        uint8_t idx[2];
        int colour[4][3] = { { 255, 0, 0 }, { 255, 0, 0 }, { 255, 0, 0 }, { 255, 0, 0 } };
        int used = FontPaletteGrow(pal, 1, px, 4, 2, 2);

        FontPaletteIndex(pal, used, px, 4, 2, 2, idx);
        assert(used == 3 && (idx[0] & 15) == 0 && pal[idx[0] >> 4] == 0xFFFF && pal[idx[1] & 15] == 0xF000);
        Tint(&px[1], 0, 0, 8, colour);
        assert(px[1] == 0xFF00);
    }
    puts("pretex: test ok");
}

/* The main menu's picture (INTRFACE/Backdrop/main.TWT, 640x480 RGB 565) as one VQ
 * texture of 1024x512, for the video memory: "DCBK", the data size (LE), the data. */
static int BakeBackdrop(const char* in_path, const char* out_path) {
    size_t size, length, at = 0;
    uint8_t* pack = ReadWhole(in_path, &size);
    const uint8_t* pix = Member(pack, size, "PIXIES.P16", &length);
    uint16_t* texels = Need(1024 * 512 * 2);
    uint32_t vq_size = VQ_CODES * 8 + 1024 * 512 / 4;
    uint8_t* out = Need(8 + vq_size);
    int x, y, w = 0, h = 0;
    FILE* f;

    while (at + 8 <= length) {
        uint32_t id = Get32(pix + at), len = Get32(pix + at + 4);
        size_t whole = 8 + (size_t)len;

        if (id == 0x3d) {
            const uint8_t* p = pix + at + 8;

            w = p[3] << 8 | p[4], h = p[5] << 8 | p[6];
            whole = 8 + (size_t)((const uint8_t*)memchr(p + 13, 0, length - at - 21) + 1 - p);
        } else if (id == 0x21 && w == 640 && h == 480 && len == 8 + 640 * 480 * 2) {
            break;
        }
        at += whole;
    }
    if (at + 16 + 640 * 480 * 2 > length) {
        fprintf(stderr, "pretex: no 640x480 picture in %s\n", in_path);
        return 1;
    }
    memset(texels, 0, 1024 * 512 * 2);
    for (y = 0; y < 480; y++) {
        for (x = 0; x < 640; x++) {
            const uint8_t* p = pix + at + 16 + (y * 640 + x) * 2;
            uint16_t v = p[0] << 8 | p[1];

            texels[y * 1024 + x] = 0x8000 | ((v >> 1) & 0x7FE0) | (v & 0x001F); /* 565 to 1555 */
        }
    }
    memcpy(out, "DCBK", 4);
    Put32LE(out + 4, vq_size);
    if (!VQEncode(out + 8, texels, 1024, 512, 0)) {
        fprintf(stderr, "pretex: out of memory\n");
        return 1;
    }
    f = fopen(out_path, "wb");
    if (f == NULL || fwrite(out, 1, 8 + vq_size, f) != 8 + vq_size || fclose(f) != 0) {
        fprintf(stderr, "pretex: cannot write %s\n", out_path);
        return 1;
    }
    printf("%s: %lu KB\n", out_path, (unsigned long)((8 + vq_size) / 1024));
    return 0;
}

/* A loose TIFF's pixels (RGB or RGBA bytes) as the ready file loadtif.c reads: "C2VQ", width, height and
 * BRender type (16 bits each, little-endian), 0, then the pixel block of a compressed pixelmap. The texels
 * are made as LoadTiff16bit makes them. */
static int BakeImage(int w, int h, int channels, const char* in_path, const char* out_path) {
    size_t size;
    uint8_t* in = ReadWhole(in_path, &size);
    int blended = channels == 4, i;
    uint32_t vq_size = VQ_CODES * 8 + w * h / 4, total = 12 + 8 + vq_size + 8;
    uint16_t *source, *texels;
    uint8_t* out;
    FILE* f;

    if (in == NULL || !IsPow2InRange(w) || !IsPow2InRange(h) || w * h < VQ_MIN_TEXELS || (channels != 3 && channels != 4)
            || size != (size_t)w * h * channels) {
        fprintf(stderr, "pretex: cannot convert %s\n", out_path);
        return 1;
    }
    source = Need(w * h * 2);
    texels = Need(w * h * 2);
    out = Need(total);
    for (i = 0; i < w * h; i++) {
        const uint8_t* p = in + i * channels;
        uint16_t v = blended ? (p[3] >> 4) << 12 | (p[0] >> 4) << 8 | (p[1] >> 4) << 4 | p[2] >> 4
                             : (p[0] >> 3) << 11 | (p[1] >> 2) << 5 | p[2] >> 3;

        source[i] = v;
        texels[i] = blended ? v : v == 0 ? 0 : 0x8000 | ((v >> 1) & 0x7FE0) | (v & 0x001F);
    }
    memset(out, 0, total);
    memcpy(out, "C2VQ", 4);
    out[4] = w, out[5] = w >> 8, out[6] = h, out[7] = h >> 8, out[8] = blended ? 18 : 5;
    memcpy(out + 12, "DCVQ", 4);
    Put32LE(out + 16, vq_size);
    if (!VQEncode(out + 20, texels, w, h, blended)) {
        fprintf(stderr, "pretex: out of memory\n");
        return 1;
    }
    for (i = 0; i < 4; i++) { /* as ConvertPix */
        uint16_t v = source[((i & 2) ? h - h / 4 : h / 4) * w + ((i & 1) ? w - w / 4 : w / 4)];

        out[20 + vq_size + i * 2] = v;
        out[20 + vq_size + i * 2 + 1] = v >> 8;
    }
    f = fopen(out_path, "wb");
    if (f == NULL || fwrite(out, 1, total, f) != total || fclose(f) != 0) {
        fprintf(stderr, "pretex: cannot write %s\n", out_path);
        return 1;
    }
    free(in), free(source), free(texels), free(out);
    return 0;
}

int main(int argc, char** argv) {
    if (argc == 7 && strcmp(argv[1], "--image") == 0) {
        return BakeImage(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]), argv[5], argv[6]);
    }
    if (argc == 4 && strcmp(argv[1], "--backdrop") == 0) {
        return BakeBackdrop(argv[2], argv[3]);
    }
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        Test();
        return 0;
    }
    if (argc == 4 && strcmp(argv[1], "--fonts") == 0) {
        return BakeFonts(argv[2], argv[3]);
    }
    if (argc != 3) {
        fprintf(stderr, "usage: pretex in.twt out.twt\n");
        return 2;
    }
    return ConvertPack(argv[1], argv[2]);
}
