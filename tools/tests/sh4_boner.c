/* SetBoner in sh4/ai.S against the C, bit for bit: sh sh4_run.sh sh4_boner.c
 * ../../src/carma2/common/sh4/ai.S SetBoner */
#include "sh4_test.h"

typedef struct { float m[4][3]; } br_matrix34;
typedef struct { int pad; } tPed_character_instance;

float gMutant_speed;
static unsigned calls[8];

/* stand-ins that record what they are given and write something back */
void FUN_004d6c10(tPed_character_instance* ped, undefined4 mat, char* x, char* y, char* z) {
    calls[0] = (unsigned)ped;
    calls[1] = mat;
    calls[2] = (tU8)*x << 16 | (tU8)*y << 8 | (tU8)*z;
    *x += 3;
    *y += 5;
    *z += 7;
}

void MakeRotationMatrix(br_matrix34* m, tU8 x, tU32 y, tU32 z) {
    int i;
    calls[3] = x << 16 | y << 8 | z;
    for (i = 0; i < 9; i++) (&m->m[0][0])[i] = (int)(x * (i + 1) + y * (i + 3) + z * (i + 7)) % 997 / 331.0f - 1.5f;
}

void BrMatrix34Post(br_matrix34* a, br_matrix34* b) {
    int i;
    calls[4] = (unsigned)b;
    for (i = 0; i < 12; i++) (&a->m[0][0])[i] = (&a->m[0][0])[i] * 0.75f + (&b->m[0][0])[(i * 5) % 12] * 0.5f;
}

#include "sh4_boner_ref.h"

void SetBoner(tPed_character_instance*, br_matrix34*, br_matrix34*, br_matrix34*, tU8, tU8, tU8, br_vector3*, br_vector3*);

int main(void) {
    int i, k;
    for (i = 0; i < 100000; i++) {
        br_matrix34 mat[2], parent, post, start;
        br_vector3 pivot, offset;
        tPed_character_instance ped;
        unsigned seen[8];
        tU8 x = Next(), y = Next(), z = Next();
        int alias = i % 7 == 0, with_post = i % 2;

        Fill(&start.m[0][0], 12);
        Fill(&parent.m[0][0], 12);
        Fill(&post.m[0][0], 12);
        Vectors(&pivot, 1, i);
        Vectors(&offset, 1, i);
        gMutant_speed = i % 3 ? 0.0f : 1.5f;
        for (k = 0; k < 2; k++) {
            int j;
            mat[k] = start;
            for (j = 0; j < 8; j++) calls[j] = 0;
            (k ? SetBoner : Ref_SetBoner)(&ped, &mat[k], alias ? &mat[k] : &parent, with_post ? &post : 0,
                                          x, y, z, &pivot, &offset);
            if (!k) {
                for (j = 0; j < 8; j++) seen[j] = calls[j];
            } else {
                /* the matrix argument differs between the two runs */
                if (seen[1]) seen[1] = (unsigned)&mat[1];
                if (Differ(seen, calls, sizeof(calls))) return 1;
            }
        }
        if (Differ(&mat[0], &mat[1], sizeof(br_matrix34))) return 2 + alias + 2 * with_post;
    }
    return 0;
}
