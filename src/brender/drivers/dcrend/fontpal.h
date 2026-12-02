/* The 16-colour palette of a font's pages (ARGB4444, entry 0 transparent):
 * used by the driver and by the disc build tool, which bakes the pages. */
#ifndef FONTPAL_H
#define FONTPAL_H

/* Nearest opaque entry of the first `used`; *dist stays huge while there is none. */
static int FontPaletteNearest(const br_uint_16* pal, int used, br_uint_16 c, int* dist) {
    int i, best = 0;

    *dist = 0x7FFFFFFF;
    for (i = 1; i < used; i++) {
        br_uint_16 p = pal[i];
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

/* Gives free entries to the page colours furthest from those already there,
 * until all are within one step on two channels or all 16 are taken. Returns
 * the new count. */
static int FontPaletteGrow(br_uint_16* pal, int used, const br_uint_16* pixels, int row_bytes, int w, int h) {
    int x, y, dist;

    while (used < 16) {
        br_uint_16 furthest = 0, previous = 0;
        int worst = 2;

        for (y = 0; y < h; y++) {
            const br_uint_16* row = (const br_uint_16*)((const br_uint_8*)pixels + y * row_bytes);
            for (x = 0; x < w; x++) {
                if ((row[x] >> 12) && row[x] != previous) { /* runs of one colour are common */
                    previous = row[x];
                    FontPaletteNearest(pal, used, row[x], &dist);
                    if (dist > worst) {
                        worst = dist;
                        furthest = row[x];
                    }
                }
            }
        }
        if (furthest == 0) {
            break;
        }
        pal[used++] = furthest;
    }
    return used;
}

/* The page's 4-bit indices, row after row, even x in the low nibble. */
static void FontPaletteIndex(const br_uint_16* pal, int used, const br_uint_16* pixels, int row_bytes, int w, int h, br_uint_8* out) {
    int x, y, dist, nearest = 0;
    br_uint_16 previous = 0;

    memset(out, 0, w * h / 2);
    for (y = 0; y < h; y++) {
        const br_uint_16* row = (const br_uint_16*)((const br_uint_8*)pixels + y * row_bytes);
        for (x = 0; x < w; x++) {
            if (row[x] >> 12) {
                if (row[x] != previous) {
                    previous = row[x];
                    nearest = FontPaletteNearest(pal, used, row[x], &dist);
                }
                out[(y * w + x) >> 1] |= nearest << ((x & 1) * 4);
            }
        }
    }
}

#endif
