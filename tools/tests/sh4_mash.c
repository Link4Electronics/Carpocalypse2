/* FUN_0043a5b0 in sh4/geom.S against the C, bit for bit: sh sh4_run.sh
 * sh4_mash.c ../../src/carma2/common/sh4/geom.S FUN_0043a5b0 */
#include "sh4_test.h"

#define BR_MODF_CUSTOM 0x20
typedef struct { br_vector3 p; float pad[4]; } br_vertex;
typedef struct br_model {
    int pad0[2]; br_vertex* vertices; int pad1; tU16 nvertices; tU16 pad2[7]; tU16 flags; tU16 pad3;
    void (*custom)(void); void* user;
} br_model;
typedef struct { short v[3]; } tCompressed_vector3;
typedef struct { tU8 pad[6]; tU8 flags; tU8 pad2[3]; } tModel_detail_vertex_data;
typedef struct { tU32 changed; tModel_detail_vertex_data* field_0x4; tU16 first; } tUser_detail_level_model;
typedef struct { float m[4][3]; } br_matrix34;
_Static_assert(sizeof(br_vertex) == 28 && sizeof(tModel_detail_vertex_data) == 10 && offsetof(br_model, nvertices) == 16
        && offsetof(br_model, flags) == 32 && offsetof(br_model, user) == 40, "layout");

static unsigned calls[8];
static float seen_mash[40 * 3];

void ExpandVector3(br_vector3* d, const tCompressed_vector3* c, float low, float high) {
    int i;
    calls[0]++;
    calls[1] = (unsigned)c;
    for (i = 0; i < 3; i++) d->v[i] = low + (high - low) * ((tU16)c->v[i] / 65535.0f);
}
void BrMatrix34ApplyP(br_vector3* d, br_vector3* p, br_matrix34* m) {
    int i;
    calls[2]++;
    for (i = 0; i < 3; i++) d->v[i] = p->v[0] * m->m[0][i] + p->v[1] * m->m[1][i] + p->v[2] * m->m[2][i] + m->m[3][i];
}
void JitModelUpdate(void) {}
void AddModelMashToPipingSession(br_model* m, br_vector3* mash) {
    calls[3]++;
    calls[4] = (unsigned)m;
    memcpy(seen_mash, mash, m->nvertices * 12);
}
__attribute__((noreturn)) void PDFatalError(const char* s) { (void)s; for (;;) {} }

#include "sh4_mash_ref.h"

void FUN_0043a5b0(void*, void*, void*);

static br_vertex vertices[40], start_vertices[40], first_vertices[40];
static tModel_detail_vertex_data detail[40];
static tCompressed_vector3 compressed[80];
static float frame[26], lattice[32];

int main(void) {
    br_model model, start_model, first_model;
    tUser_detail_level_model user;
    br_vector3 offset;
    int i, k, j, rigid = 0, bent = 0, clean = 0;

    for (i = 0; i < 6000; i++) {
        static float first_mash[40 * 3];
        unsigned seen[8], first_user = 0;
        int n = i % 31 == 0 ? 0 : (int)(Next() % 40) + 1;
        int mode = Next() % 6;

        memset(&model, 0, sizeof(model));
        model.vertices = vertices;
        model.nvertices = n;
        model.flags = Next() % 2 ? 0x20 : 0x1;
        model.user = i % 17 == 0 ? NULL : &user;
        user.changed = 7;
        user.field_0x4 = i % 19 == 0 ? NULL : detail;
        user.first = Next() % 20;
        for (j = 0; j < 40; j++) {
            Fill(vertices[j].p.v, 3);
            detail[j].flags = mode == 0 ? Next() & ~8 : mode == 1 ? Next() | 0x18 : Next();
        }
        for (j = 0; j < 80; j++) for (k = 0; k < 3; k++) compressed[j].v[k] = Next();
        Fill(frame, 24);
        Fill(lattice + 9, 20);
        for (k = 12; k < 15; k++) if (lattice[k] == 0.0f) lattice[k] = 1.0f;
        *(float**)&frame[24] = lattice;
        *(tCompressed_vector3**)&lattice[30] = compressed;
        Vectors(&offset, 1, i);
        start_model = model;
        memcpy(start_vertices, vertices, sizeof(vertices));
        for (k = 0; k < 2; k++) {
            model = start_model;
            memcpy(vertices, start_vertices, sizeof(vertices));
            user.changed = 7;
            for (j = 0; j < 8; j++) calls[j] = 0;
            Fill1234(seen_mash, 120);
            (k ? FUN_0043a5b0 : Ref_FUN_0043a5b0)(&model, &offset, frame);
            if (!k) {
                for (j = 0; j < 8; j++) seen[j] = calls[j];
                first_model = model;
                first_user = user.changed;
                memcpy(first_vertices, vertices, sizeof(vertices));
                memcpy(first_mash, seen_mash, sizeof(seen_mash));
            }
        }
        if (Differ(seen, calls, sizeof(calls))) return 1;
        if (Differ(&first_model, &model, sizeof(model)) || first_user != user.changed) return 2;
        if (Differ(first_vertices, vertices, sizeof(vertices))) return 3;
        if (Differ(first_mash, seen_mash, sizeof(seen_mash))) return 4;
        rigid += calls[2] != 0;
        bent += calls[0] != 0;
        clean += calls[3] == 0;
    }
    FUN_0043a5b0(NULL, &offset, frame);
    return rigid < 300 || bent < 300 || clean < 100 ? 5 : 0;
}
