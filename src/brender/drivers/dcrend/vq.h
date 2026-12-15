/* PVR VQ encoder, shared by the driver and tools/dreamcast/pretex.c (which
 * defines the quality macros first). Needs br_uint_8/16/32. */
#ifndef DCREND_VQ_H
#define DCREND_VQ_H

#include <stdlib.h>
#include <string.h>

/* The bits of v spread to the even positions, for twiddled addresses. */
static br_uint_32 gSpread[1024];

static void SpreadInit(void) {
    unsigned v, bit;

    if (gSpread[1] != 0) {
        return;
    }
    for (v = 0; v < 1024; v++) {
        for (bit = 0; bit < 10; bit++) {
            gSpread[v] |= (v & (1u << bit)) << bit;
        }
    }
}

/* VQ compression of world textures at load: a 2 KiB codebook of 256 blocks of
 * 2x2 texels and a byte per block, about 1/7 of the 16-bit size. */
#define VQ_CODES 256
/* shortcut: one training pass over 1024 blocks to keep loading short; use more
 * if banding shows in world textures */
#ifndef VQ_ITERATIONS
#define VQ_ITERATIONS 1
#endif
#ifndef VQ_TRAIN_BLOCKS
#define VQ_TRAIN_BLOCKS 1024
#endif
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

/* Nearest code, walking outwards from the codes with the closest sum.
 * (difference of sums)^2 <= 16 * distance, so a factor of 16 would be exact.
 * shortcut: 4 stops the walk sooner (about half the work, -0.07 dB PSNR);
 * raise it if world textures look worse */
#ifndef VQ_PRUNE
#define VQ_PRUNE 4
#endif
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
            if (d * d >= VQ_PRUNE * best_dist) {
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
    static struct {
        br_uint_32 left, right;
        int code; /* + 1; 0 is an empty slot */
    } seen[512];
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
        /* repeated blocks (flat and tiled areas) reuse the answer */
        memset(seen, 0, sizeof(seen));
        SpreadInit();
        for (i = 0; i < n; i++) {
            int x = i % bw, y = i / bw;
            const br_uint_16* t = src + y * 2 * w + x * 2;
            br_uint_32 left = t[0] | ((br_uint_32)t[w] << 16), right = t[1] | ((br_uint_32)t[w + 1] << 16);
            unsigned slot = (left * 2654435761u ^ right * 2246822519u) >> 23;

            if (seen[slot].code == 0 || seen[slot].left != left || seen[slot].right != right) {
                VQBlockAt(&b, src, w, i, blended);
                seen[slot].left = left;
                seen[slot].right = right;
                seen[slot].code = VQNearest(codes, sums, &b) + 1;
            }
            indices[(gSpread[y & (min - 1)] | (gSpread[x & (min - 1)] << 1)) + (x / min + y / min) * min * min]
                = seen[slot].code - 1;
        }
    }
    free(codes);
    free(sum);
    free(sorted);
    free(keys);
    return ok;
}

#endif
