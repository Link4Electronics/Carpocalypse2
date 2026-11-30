/* Disc build tool (runs on the PC): compresses the large textures of a .TWT
 * pack's PIXIES.P16 to PVR VQ, so the game loads them as they are.
 *   pretex in.twt out.twt      pretex --test
 * A compressed pixelmap keeps its header; its pixel block holds "DCVQ", the
 * data size (little-endian) and the codebook and indices. */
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
 * new length, or 0 for a layout it does not know. */
static size_t ConvertPix(const uint8_t* in, size_t size, uint8_t* out, int* converted) {
    size_t at = 0, to = 0;
    int type = 0, w = 0, h = 0, mip = 0;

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
        if (id == 0x21 && (type == 5 || type == 18) && mip == 0 && IsPow2InRange(w) && IsPow2InRange(h)
                && w * h >= VQ_MIN_TEXELS && length == 8 + (uint32_t)(w * h * 2) && Get32(in + at + 12) == 2
                && Get32(in + at + 8) == (uint32_t)(w * h)) {
            int blended = type == 18; /* RGBA 4444; the other is RGB 565 */
            uint32_t vq_size = VQ_CODES * 8 + w * h / 4;
            uint32_t data = (8 + vq_size + 1) & ~1u;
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
    int converted = 0;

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
            done = ConvertPix(in + at, length, out + to, &converted);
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

/* A two-colour 64x64 texture survives the round trip through the chunks. */
static void Test(void) {
    static uint8_t pix[16 + 26 + 16 + 8192 + 8], out[sizeof(pix)];
    uint8_t* p = pix;
    uint8_t blob[8 + 2048 + 1024];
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
    length = ConvertPix(pix, p - pix, out, &converted);
    assert(converted == 1 && length == (size_t)(p - pix) - 8192 + sizeof(blob));
    for (i = 0; i < (int)sizeof(blob); i++) {
        blob[i] = out[16 + 26 + 16 + (i ^ 1)];
    }
    assert(memcmp(blob, "DCVQ", 4) == 0 && Get32LE(blob + 4) == 3072);
    for (i = 0; i < 1024; i++) { /* twiddled: x supplies the odd bits */
        int x = 0, bit;
        uint16_t texel;

        for (bit = 0; bit < 5; bit++) {
            x |= ((i >> (bit * 2 + 1)) & 1) << bit;
        }
        memcpy(&texel, blob + 8 + blob[8 + 2048 + i] * 8, 2);
        assert(texel == (x < 16 ? 0xFC00 : 0x801F));
    }
    assert(ConvertPix(pix, 40, out, &converted) == 0); /* cut short */
    puts("pretex: test ok");
}

int main(int argc, char** argv) {
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        Test();
        return 0;
    }
    if (argc != 3) {
        fprintf(stderr, "usage: pretex in.twt out.twt\n");
        return 2;
    }
    return ConvertPack(argv[1], argv[2]);
}
