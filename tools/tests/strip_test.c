/* Host check for dcrend/strip.h: the strips hold exactly the input triangles.
 *   gcc -I src/brender/drivers/dcrend tools/tests/strip_test.c -o strip_test && ./strip_test */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "strip.h"

static int Same(const int* t, const uint16_t* f) {
    int i, j, used = 0;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (!(used & (1 << j)) && t[i] == f[j]) {
                used |= 1 << j;
                break;
            }
        }
    }
    return used == 7;
}

int main(void) {
    unsigned round, total = 0, tris = 0;

    srand(1);
    for (round = 0; round < 20000; round++) {
        uint16_t faces[64][3];
        int nfaces = 1 + rand() % 64, range = 3 + rand() % 12, f, i;
        int strip[3 * 64], len = 0;
        dc_strip s = { -1, -1 };

        for (f = 0; f < nfaces; f++) { /* repeats and degenerate faces included */
            for (i = 0; i < 3; i++) {
                faces[f][i] = rand() % range;
            }
        }
        for (f = 0; f < nfaces; f++) {
            int order[3], n;

            if (rand() % 5 == 0) { /* culled: the strip stays open */
                continue;
            }
            n = DCStripAdd(&s, faces[f], f + 1 < nfaces ? faces[f + 1] : 0, order);
            if (n == 3) {
                len = 0;
            }
            for (i = 0; i < n; i++) {
                strip[len++] = order[i];
            }
            assert(len >= 3 && Same(&strip[len - 3], faces[f]));
            total += n;
            tris++;
        }
    }
    {
        const uint16_t quad[2][3] = { { 0, 1, 2 }, { 0, 2, 3 } };
        dc_strip s = { -1, -1 };
        int order[3];

        assert(DCStripAdd(&s, quad[0], quad[1], order) == 3);
        assert(DCStripAdd(&s, quad[1], 0, order) == 1 && order[0] == 3);
    }
    printf("ok: %u triangles in %u vertices\n", tris, total);
    return 0;
}
