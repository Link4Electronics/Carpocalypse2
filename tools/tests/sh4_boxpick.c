/* ActorBoxPick in sh4/ray.S against the C, bit for bit: sh sh4_run.sh
 * sh4_boxpick.c ../../src/carma2/common/sh4/ray.S ActorBoxPick */
#include "sh4_test.h"

#define BrVector3Copy(d, s) do { (d)->v[0] = (s)->v[0]; (d)->v[1] = (s)->v[1]; (d)->v[2] = (s)->v[2]; } while (0)
enum { BR_RSTYLE_DEFAULT, BR_RSTYLE_NONE };
enum { BR_ACTOR_NONE, BR_ACTOR_MODEL, BR_ACTOR_LIGHT, BR_ACTOR_CAMERA, BR_ACTOR_X, BR_ACTOR_BOUNDS, BR_ACTOR_BOUNDS_CORRECT };
typedef struct { float m[4][3]; } br_matrix34;
typedef struct { br_vector3 min, max; } br_bounds;
typedef struct { char pad[52]; br_bounds bounds; } br_model;
typedef struct { int pad; } br_material;
typedef struct br_actor br_actor;
struct br_actor {
    br_actor* next; int pad0; br_actor* children; char pad1[6]; tU8 type; tU8 pad2; char* identifier; br_model* model;
    br_material* material; tU8 render_style; char pad3[11]; struct { struct { br_matrix34 mat; } t; } t; void* type_data;
};
typedef struct { char pad[80]; } tFace_ref;
typedef struct { br_matrix34* mat; br_bounds original_bounds; br_vector3 box_centre; br_scalar radius; br_bounds real_bounds; } tBounds;
typedef struct { void* a[4]; void* (*pull_actor_from_world)(br_actor*); void (*stop_groovidelic)(br_actor*); } tWorld_callbacks;
_Static_assert(offsetof(br_actor, type) == 18 && offsetof(br_actor, render_style) == 32 && offsetof(br_actor, t) == 44
        && offsetof(br_actor, type_data) == 92 && sizeof(tBounds) == 68, "layout");

int gActorBoxPick_StopGroovidelics;

static unsigned calls[4096], count;
static void Note(unsigned x) { calls[count++ & 4095] = x; }
static void NoteData(const void* p, int words) { const unsigned* w = p; while (words--) Note(*w++); }
void BrMatrix34Mul(br_matrix34* d, br_matrix34* a, br_matrix34* b) {
    int i;
    Note(1); NoteData(a, 12); NoteData(b, 12);
    for (i = 0; i < 12; i++) (&d->m[0][0])[i] = (&a->m[0][0])[i] * 0.5f + (&b->m[0][0])[(i + 5) % 12] * 0.25f;
}
void BrMatrix34LPInverse(br_matrix34* d, br_matrix34* a) {
    int i;
    Note(2); NoteData(a, 12);
    for (i = 0; i < 12; i++) (&d->m[0][0])[i] = (&a->m[0][0])[11 - i] * 0.75f;
}
void BrMatrix34ApplyP(br_vector3* d, br_vector3* p, br_matrix34* m) {
    int i;
    Note(3); NoteData(p, 3); NoteData(m, 12);
    for (i = 0; i < 3; i++) d->v[i] = p->v[i] + m->m[3][i];
}
void GetNewBoundingBox(br_bounds* d, br_bounds* s, br_matrix34* m) {
    Note(4); NoteData(s, 6); NoteData(m, 12);
    *d = *s; d->min.v[0] += m->m[0][0]; d->max.v[2] -= m->m[1][1];
}
static unsigned dice;
static unsigned Roll(void) { dice = dice * 69069u + 1u; return dice >> 20; }
int BoundsOverlapTest__finteray(br_bounds* a, br_bounds* b) { Note(5); NoteData(a, 6); NoteData(b, 6); return Roll() % 4 != 0; }
int ModelPickBox(br_actor* a, tBounds* b, br_model* m, br_material* mat, tFace_ref* f, int max, br_matrix34* pm) {
    Note(6); Note((unsigned)a); NoteData(&b->original_bounds, 16); NoteData(b->mat, 12); Note((unsigned)m); Note((unsigned)mat);
    Note((unsigned)f); Note(max); Note(pm != NULL); if (pm != NULL) NoteData(pm, 12);
    return max - (int)(Roll() % 3);
}
static void* Pull(br_actor* a) { Note(7); Note((unsigned)a); return Roll() % 4 == 0 ? a : NULL; }
static void Stop(br_actor* a) { Note(8); Note((unsigned)a); }

static __attribute__((noinline)) int BoundsTransformTest(br_bounds* b1, br_bounds* b2, br_matrix34* M) {
    br_scalar val;
    br_vector3 o;
    int c;
    static const int order[3] = { 0, 2, 1 };
    int k;

    BrVector3Sub(&o, &b1->max, &b1->min);
    for (k = 0; k < 3; k++) {
        c = order[k];
        val = M->m[0][c] * b1->min.v[0] + M->m[1][c] * b1->min.v[1] + M->m[2][c] * b1->min.v[2] + M->m[3][c];
        if ((M->m[0][c] <= 0.0f ? 0.0f : M->m[0][c] * o.v[0]) + (M->m[1][c] <= 0.0f ? 0.0f : M->m[1][c] * o.v[1])
                + (M->m[2][c] <= 0.0f ? 0.0f : M->m[2][c] * o.v[2]) + val < b2->min.v[c]) return 0;
        if ((M->m[0][c] < 0.0f ? M->m[0][c] * o.v[0] : 0.0f) + (M->m[1][c] < 0.0f ? M->m[1][c] * o.v[1] : 0.0f)
                + (M->m[2][c] < 0.0f ? M->m[2][c] * o.v[2] : 0.0f) + val > b2->max.v[c]) return 0;
    }
    return 1;
}

#include "sh4_boxpick_ref.h"

int ActorBoxPick(tBounds*, br_actor*, br_model*, br_material*, tFace_ref*, int, br_matrix34*, tWorld_callbacks*);

#define NODES 10
static br_actor nodes[NODES];
static br_model models[NODES + 1];
static br_bounds type_bounds[NODES];
static br_material materials[NODES + 1];
static tFace_ref faces[200];

static void Box(br_bounds* b, float spread) {
    int k;
    for (k = 0; k < 3; k++) {
        b->min.v[k] = -((int)(Next() % 100)) / 10.0f * spread;
        b->max.v[k] = b->min.v[k] + (Next() % 100) / 10.0f * spread;
    }
}

int main(void) {
    static char names[NODES][4];
    static br_matrix34 box_mat, parent_mat;
    static tBounds bounds;
    static tWorld_callbacks callbacks;
    int i, j, k, picked = 0, stopped = 0, pulled = 0, tested = 0, rejected = 0, deep = 0;

    for (i = 0; i < 8000; i++) {
        static unsigned seen[4096];
        unsigned seen_count = 0;
        int result, first = 0;
        int total = 1 + Next() % NODES;
        tWorld_callbacks* cb;
        br_matrix34* pm;

        for (j = 0; j < total; j++) {
            br_actor* a = &nodes[j];
            a->next = a->children = NULL;
        }
        for (j = 1; j < total; j++) {
            br_actor* parent = &nodes[Next() % j];
            nodes[j].next = parent->children;
            parent->children = &nodes[j];
        }
        for (j = 0; j < total; j++) {
            br_actor* a = &nodes[j];
            static const tU8 types[6] = { BR_ACTOR_NONE, BR_ACTOR_MODEL, BR_ACTOR_MODEL, BR_ACTOR_MODEL, BR_ACTOR_BOUNDS, BR_ACTOR_BOUNDS_CORRECT };
            a->type = types[Next() % 6];
            names[j][0] = Next() % 3 ? '&' : 'a';
            names[j][1] = Next() % 3 == 0 ? '0' + Next() % 10 : Next() % 2 ? '/' : ':';
            a->identifier = Next() % 8 == 0 ? NULL : names[j];
            a->model = Next() % 6 == 0 ? NULL : &models[j];
            a->material = Next() % 3 == 0 ? NULL : &materials[j];
            a->render_style = Next() % 12 == 0 ? BR_RSTYLE_NONE : BR_RSTYLE_DEFAULT;
            for (k = 0; k < 12; k++) (&a->t.t.mat.m[0][0])[k] = ((int)(Next() % 201) - 100) / 100.0f;
            if (i % 5 == 0) for (k = 0; k < 12; k++) if (Next() % 2) (&a->t.t.mat.m[0][0])[k] = 0.0f;
            a->type_data = &type_bounds[j];
            Box(&type_bounds[j], 1.0f);
            Box(&models[j].bounds, 1.0f);
        }
        Box(&models[NODES].bounds, 1.0f);
        bounds.mat = &box_mat;
        Fill(&box_mat.m[0][0], 12);
        Fill(&parent_mat.m[0][0], 12);
        Box(&bounds.original_bounds, 1.0f);
        Vectors(&bounds.box_centre, 1, i);
        bounds.radius = Rnd();
        Box(&bounds.real_bounds, i % 2 ? 3.0f : 1.0f);
        gActorBoxPick_StopGroovidelics = Next() % 6 != 0;
        callbacks.pull_actor_from_world = Next() % 3 ? Pull : NULL;
        callbacks.stop_groovidelic = Next() % 3 ? Stop : NULL;
        cb = Next() % 5 ? &callbacks : NULL;
        pm = Next() % 2 ? &parent_mat : NULL;
        k = Next();
        for (j = 0; j < 2; j++) {
            count = 0;
            memset(calls, 0, sizeof(calls));
            dice = k;
            result = (j ? ActorBoxPick : Ref_ActorBoxPick)(&bounds, &nodes[0], i % 4 ? &models[NODES] : NULL,
                    &materials[NODES], faces, 100, pm, cb);
            if (!j) {
                first = result;
                memcpy(seen, calls, sizeof(calls));
                seen_count = count;
            }
        }
        if (result != first) return 1;
        if (seen_count != count || Differ(seen, calls, sizeof(calls))) return 2;
        picked += first < 100;
        for (j = 0; j < (int)seen_count && j < 4096; j++) {
            stopped += seen[j] == 8;
            pulled += seen[j] == 7;
        }
        tested += nodes[0].identifier != NULL && names[0][0] == '&' && nodes[0].children == NULL && seen_count > 0;
        rejected += nodes[0].identifier != NULL && names[0][0] == '&' && nodes[0].children == NULL && seen_count == 0;
        deep += seen_count > 400;
    }
    return picked < 800 ? 3 : stopped < 200 ? 4 : pulled < 80 ? 5 : tested < 60 ? 6 : rejected < 60 ? 7 : deep < 40 ? 8 : 0;
}
