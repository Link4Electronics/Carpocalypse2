/* DCColumnOutside against its C, and never a box left out that has a point in view. From this folder:
 *   SH_ELF=/d/DreamSDK/opt/toolchains/dc/sh-elf/bin sh sh4_run.sh sh4_colcull.c ../../src/carma2/common/sh4/colcull.S DCColumnOutside */
#include "sh4_test.h"
#include "sh4_colcull_ref.h"

int DCColumnOutside(const float*, const float*);

static float R(void) { return (int)(Next() % 2001 - 1000) / 10.0f; }

int main(void) {
    int round, i, k, p;
    unsigned in = 0, out = 0;

    for (round = 0; round < 20000; round++) {
        float planes[5][4], box[6], point[3];

        for (i = 0; i < 20; i++) (&planes[0][0])[i] = R() / 100.0f;
        if (round % 3 == 0) planes[Next() % 5][Next() % 3] = 0.0f;
        for (k = 0; k < 3; k++) {
            box[k] = R();
            box[k + 3] = box[k] + (round % 7 ? Next() % 600 / 10.0f : 0.0f);
        }
        /* a box that touches a plane exactly */
        if (round % 11 == 0) planes[0][3] = -(planes[0][0] * box[0] + planes[0][1] * box[1] + planes[0][2] * box[2]);
        i = DCColumnOutside(planes[0], box);
        if (i != DCColumnOutside_ref(planes[0], box)) return 1;
        if (i) out++; else in++;
        /* a point of the box inside every plane means the box is not outside */
        for (k = 0; k < 3; k++) point[k] = box[k] + (box[k + 3] - box[k]) * (Next() % 5) / 4.0f;
        for (p = 0; p < 5; p++) {
            if (planes[p][0] * point[0] + planes[p][1] * point[1] + planes[p][2] * point[2] + planes[p][3] > -0.1f) break;
        }
        if (p == 5 && i) return 2;
    }
    return in && out ? 0 : 3;
}
