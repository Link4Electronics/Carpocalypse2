/* FUN_004bc190 in sh4/physics.S against the C, bit for bit: sh sh4_run.sh
 * sh4_hinge.c ../../src/carma2/common/sh4/physics.S FUN_004bc190 */
#include "sh4_test.h"

typedef unsigned short br_angle;
typedef struct { float m[4][3]; } br_matrix34;
typedef void tPhysics_object;
typedef int tPhysicsError;
enum { ePhysicsError_UnknownHingeType = 5 };
#define C2_HOOK_FASTCALL

float gFLOAT_0058a768 = 0.0f, gFLOAT_0058a7fc = 2.384185791015625e-7f;
const double gDOUBLE_0058a780 = 1.0, gDOUBLE_0058a7f0 = 0.5, gDOUBLE_0058a770 = 10430.378350470453;
const float gFLOAT_0058a7f8 = 0.04f, gFLOAT_0058a800 = 1.0f, gFLOAT_0058a804 = 0.1f;

static unsigned calls[512], count;
static void Note(unsigned x) { calls[count++ & 511] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
static float Small(void) { return ((int)(Roll() % 41) - 20) / 8.0f; }
static int shakes, errors, rotations;
void BrMatrix34Rotate(br_matrix34* m, br_angle a, br_vector3* axis) {
    int i;
    rotations++;
    Note(1); Note(a); NoteData(axis, 3);
    for (i = 0; i < 12; i++) (&m->m[0][0])[i] = Small();
}
void BrMatrix34ApplyV(br_vector3* d, br_vector3* a, br_matrix34* m) {
    int i;
    Note(2); NoteData(a, 3); NoteData(m, 12);
    for (i = 0; i < 3; i++) d->v[i] = Small();
}
void FUN_004bc8e0(tPhysics_object* o, float s) { shakes++; Note(3); Note((unsigned)o); NoteData(&s, 1); NoteData((char*)o + 0x74, 3); }
void PhysicsError(tPhysicsError e, const char* m) { errors++; Note(4); Note(e); Note(*m); }

#include "sh4_hinge_ref.h"

void FUN_004bc190(int*, float*, int, int);

#define OBJECTS 4
#define ROWS 40
typedef struct { int type; int pad; float a[3], b[3]; } Hinge;
static struct Object { char bytes[0x228]; } objects[OBJECTS], start[OBJECTS], first[OBJECTS];
static struct Entry { char bytes[68]; } entries[ROWS + 8];
static Hinge hinges[OBJECTS][2];
static int* list[ROWS + 8];
static float vectors[ROWS + 8];

#define F(p, off) (*(float*)((char*)(p) + (off)))
#define P(p, off) (*(void**)((char*)(p) + (off)))

int main(void) {
    static unsigned seen[512];
    int i, j, k, total_rot = 0, total_shake = 0, total_err = 0, inner = 0, quiet = 0;

    for (i = 0; i < 6000; i++) {
        unsigned seen_count = 0;
        int rows = i % 37 == 0 ? 0 : 1 + Next() % ROWS;

        for (j = 0; j < OBJECTS; j++) {
            struct Object* o = &objects[j];
            int has = 1 + Next() % 3;
            for (k = 0; k < 2; k++) {
                static const int types[2][6] = { { 1, 2, 3, 4, 4, 1 }, { 1, 2, 3, 5, 5, 1 } };
                hinges[j][k].type = types[k][Next() % 6];
                Vectors((br_vector3*)hinges[j][k].a, 1, i);
                Vectors((br_vector3*)hinges[j][k].b, 1, i);
            }
            if (has == 3 && Next() % 4 == 0) hinges[j][Next() % 2].type = Next() % 2 ? 7 : 0;
            if (has == 3 && hinges[j][1].type == 4) hinges[j][0].type = 2;
            P(o, 0x188) = has & 1 ? &hinges[j][0] : NULL;
            P(o, 0x18c) = has & 2 ? &hinges[j][1] : NULL;
            F(o, 4) = Small() - 1.0f;
            Vectors((br_vector3*)&F(o, 0x74), 1, i);
            F(o, 0x74) *= 2.0f; F(o, 0x78) *= 2.0f;
            Vectors((br_vector3*)&F(o, 0x1c0), 1, i);
            *(int*)(o->bytes + 0x224) = Next() % 6 != 0;
            start[j] = *o;
        }
        for (j = 0; j < ROWS + 8; j++) {
            int self = Next() % OBJECTS;
            list[j] = (int*)&entries[j];
            P(&entries[j], 4) = &objects[self];
            P(&entries[j], 8) = &objects[Next() % 3 ? self : (int)(Next() % OBJECTS)];
            Vectors((br_vector3*)&F(&entries[j], 0x38), 1, i);
            vectors[j] = i % 3 == 2 ? (float)((int)(Next() % 5) - 2) : Rnd();
            if (i % 9 == 0) vectors[j] *= 1.0e-8f;
        }
        gFLOAT_0058a768 = i % 11 == 0 ? 0.5f : 0.0f;
        k = Next();
        for (j = 0; j < 2; j++) {
            memcpy(objects, start, sizeof(objects));
            count = 0;
            memset(calls, 0, sizeof(calls));
            dice = k;
            rotations = shakes = errors = 0;
            if (j) FUN_004bc190((int*)list, vectors, rows, 7);
            else {
                Ref_FUN_004bc190((int*)list, vectors, rows, 7);
                memcpy(first, objects, sizeof(objects));
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(first, objects, sizeof(objects))) return 2;
        total_rot += rotations;
        total_shake += shakes;
        total_err += errors;
        quiet += rows > 8 && rotations == 0;
        inner += rotations > 2;
    }
    return total_rot < 2000 ? 3 : total_shake < 600 ? 4 : total_err < 200 ? 5 : inner < 200 ? 6 : quiet < 100 ? 7 : 0;
}
