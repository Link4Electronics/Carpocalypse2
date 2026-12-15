/*
 * Stored geometry for version 1 models (Dreamcast).
 *
 * Replaces commonrend/gstored.c and modelrender.c: there are no GPU-side
 * vertex buffers on the PVR, so a "stored" model is only a handle on the
 * v11model. Every draw transforms the group's vertices on the CPU and writes
 * its visible triangles to a Tile Accelerator list.
 *
 * What the shader-based drivers compute per vertex/pixel is reproduced here
 * as in commonrend/brender.{vert,frag}.glsl: with DEBUG_DISABLE_LIGHTS set
 * there, a group's colour is constant unless the surface is prelit.
 */
#include <malloc.h>
#include <string.h>
#include <stdlib.h>
#include "drv.h"

#include "brassert.h"
#include "formats.h"
#include "sbuffer_dc.h"
#include "strip.h"

extern br_colour gDCWhite_vertex_colours[1]; /* core/v1db/prepmesh.c: all-white vertex colours */

/* Set by brucetrk.c while it adds a column past the far distance. */
int gDCFar_groups;

static const struct br_geometry_stored_dispatch geometryStoredDispatch;

extern int gDCFogOn;     /* video.c */
/* the game sets it over 1 to bring a perspective scene in front of the menu
 * panels drawn before it (their depths are 1..3, see fixed_z below) */
float gDCDepthBoost = 1.0f;
extern int gDCWorldPass; /* video.c */
int DCFrustumTest(const br_matrix4* model_to_screen, const br_bounds3_f* bounds); /* commonrend/onscreen.c */

/* In the world pass: translucent faces wholly beyond this part of the yon are
 * left out (the costliest list for the PVR, and the fog nearly hides them), and
 * one-sided faces covering less than half this many pixels. */
#define DC_BLEND_YON 0.8f
#define DC_MIN_AREA 0.5f

/* Model-space box of every group. Stored geometry exists only for models that
 * are not updateable (v1db/prepmesh.c), so the boxes cannot go stale. */
static br_bounds3_f* GroupBounds(br_geometry_stored* self, const struct v11model* model) {
    br_bounds3_f* bounds;
    int i, j, k;

    if (model->ngroups < 2) {
        return NULL; /* the model's own test covers it */
    }
    bounds = BrResAllocate(self, model->ngroups * sizeof(*bounds), BR_MEMORY_APPLICATION);
    for (i = 0; i < model->ngroups; i++) {
        const struct v11group* group = &model->groups[i];

        for (k = 0; k < 3; k++) {
            float lo = 0.0f, hi = 0.0f;

            for (j = 0; j < group->nvertices; j++) {
                float v = group->vertices[j].p.v[k];

                lo = j == 0 || v < lo ? v : lo;
                hi = j == 0 || v > hi ? v : hi;
            }
            bounds[i].min.v[k] = lo;
            bounds[i].max.v[k] = hi;
        }
    }
    return bounds;
}

#define F(f) offsetof(br_geometry_stored, f)
static struct br_tv_template_entry templateEntries[] = {
    { BRT(IDENTIFIER_CSTR), F(identifier), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER },
    { BRT(GEOMETRY_V1_MODEL), F(gv1model), BRTV_QUERY | BRTV_ALL, BRTV_CONV_COPY },
    { BRT(SHARED_B), F(shared), BRTV_QUERY | BRTV_ALL, BRTV_CONV_COPY },
};
#undef F

br_geometry_stored* GeometryStoredDCAllocate(br_geometry_v1_model* gv1model, const char* id, br_renderer* r, struct v11model* model) {
    br_geometry_stored* self;

    (void)r;
    self = BrResAllocate(gv1model->renderer_facility->object_list, sizeof(*self), BR_MEMORY_OBJECT);
    self->dispatch = &geometryStoredDispatch;
    self->identifier = id;
    self->device = gv1model->device;
    self->gv1model = gv1model;
    self->model = model;
    self->shared = BR_TRUE;
    self->group_bounds = GroupBounds(self, model);
    ObjectContainerAddFront(gv1model->renderer_facility, (br_object*)self);
    return self;
}

/* ------------------------------------------------------------ Transform --- */

/*
 * Model space -> clip space for a run of vertices: dst[i] = (p, 1) * mvp.
 * BRender matrices are row-major with row vectors, which is the memory order
 * the SH4 FTRV instruction wants, so the assembly version (sh4/transform.S)
 * loads the 16 floats straight into XMTRX. dst is 32-byte aligned and owns
 * whole cache lines (the assembly allocates them without reading).
 */
void DCTransformVertices(const br_matrix4* mvp, const fmt_vertex* src, int n, br_vector4* dst);

#ifndef C2_ASM_DCTransformVertices
void DCTransformVertices(const br_matrix4* mvp, const fmt_vertex* src, int n, br_vector4* dst) {
    int i, c;

    for (i = 0; i < n; i++) {
        const br_scalar* p = src[i].p.v;
        for (c = 0; c < 4; c++) {
            dst[i].v[c] = p[0] * mvp->m[0][c] + p[1] * mvp->m[1][c] + p[2] * mvp->m[2][c] + mvp->m[3][c];
        }
    }
}
#endif

/* -------------------------------------------------------------- Drawing --- */

/* A vertex on its way to the Tile Accelerator, still in clip space. */
typedef struct dc_vertex {
    float x, y, w;
    float z; /* only needed by the user clip planes */
    float u, v;
    br_uint_32 argb;
} dc_vertex;

/* Clip space -> screen for the current colour target. */
typedef struct dc_view {
    float cx, cy; /* centre of the target in screen pixels */
    float hw, hh; /* half size */
    float near_w; /* near clip distance */
    float fixed_z; /* > 0: depth forced for the whole group */
} dc_view;

/* What a vertex needs to become a screen vertex; sh4/project.S reads it in
 * this order. */
typedef struct dc_projection {
    float near_w, hw, mhh, cx, cy; /* mhh: minus half the height, screen y grows down */
    float mu, mv, mtu, nu, nv, mtv;
    float fixed_z; /* > 0: depth forced for the whole group */
    br_uint_32 argb;
    float x0, x1, y0, y1; /* the target's rectangle, for the outcodes */
    float min_invw;       /* 1 / far distance; 0: none */
} dc_projection;

/* Each vertex of a group once, instead of once per face that uses it. A vertex
 * behind the near plane only gets flags = 0. */
void DCProjectVertices(pvr_vertex_t* out, const br_vector4* clip, const fmt_vertex* src, int n,
    const dc_projection* p);

#ifndef C2_ASM_DCProjectVertices
void DCProjectVertices(pvr_vertex_t* out, const br_vector4* clip, const fmt_vertex* src, int n,
    const dc_projection* p) {
    int i;

    for (i = 0; i < n; i++, out++) {
        float w = clip[i].v[3], invw;

        if (p->near_w > w) {
            out->flags = 0;
            continue;
        }
        invw = 1.0f / w;
        out->flags = PVR_CMD_VERTEX;
        out->x = p->cx + clip[i].v[0] * invw * p->hw;
        out->y = p->cy + clip[i].v[1] * invw * p->mhh;
        out->z = p->fixed_z > 0.0f ? p->fixed_z : invw;
        out->u = src[i].map.v[0] * p->mu + src[i].map.v[1] * p->mv + p->mtu;
        out->v = src[i].map.v[0] * p->nu + src[i].map.v[1] * p->nv + p->mtv;
        out->argb = p->argb;
        out->oargb = (p->x0 > out->x ? 16 : 0) | (out->x > p->x1 ? 8 : 0) | (p->y0 > out->y ? 4 : 0)
            | (out->y > p->y1 ? 2 : 0) | (p->min_invw > invw ? 1 : 0);
    }
}
#endif

/* The faces that need no clipping, in one run; sh4/emit.S reads this struct in
 * this order. */
typedef struct dc_run {
    const pvr_vertex_t* proj; /* the group's vertices, 32-byte aligned */
    const v11face* face;      /* the next face */
    int left;                 /* faces from `face` to the end of the group */
    pvr_vertex_t* out;
    pvr_vertex_t* limit; /* last `out` that still has room for a face */
    float facing;
    int one_sided;
    dc_strip strip;
    float min_area; /* one-sided faces: twice the screen area they must exceed */
} dc_run;

/* Stops with faces left when the list is full or the next one needs clipping. */
void DCEmitFaces(dc_run* run);

#ifndef C2_ASM_DCEmitFaces
void DCEmitFaces(dc_run* run) {
    for (; run->left > 0 && run->out <= run->limit; run->face++, run->left--) {
        const uint16_t* v = run->face->vertices;
        const pvr_vertex_t* a = &run->proj[v[0]];
        const pvr_vertex_t* b = &run->proj[v[1]];
        const pvr_vertex_t* c = &run->proj[v[2]];
        int order[3], n, k;

        if (!(a->flags && b->flags && c->flags)) {
            return;
        }
        if (a->oargb & b->oargb & c->oargb) {
            continue; /* all three beyond the same edge */
        }
        /* the sign of the homogeneous test below, in screen space */
        if (run->one_sided
            && !(((b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y)) * run->facing > run->min_area)) {
            continue;
        }
        n = DCStripAdd(&run->strip, v, run->left > 1 ? run->face[1].vertices : NULL, order);
        if (n == 1) {
            run->out[-1].flags = PVR_CMD_VERTEX;
        }
        for (k = 0; k < n; k++) {
            *run->out++ = run->proj[order[k]];
        }
        run->out[-1].flags = PVR_CMD_VERTEX_EOL;
    }
}
#endif

static void Emit(pvr_vertex_t* out, const dc_vertex* v, const dc_view* view, int last) {
    float invw = 1.0f / v->w;

    out->flags = last ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    out->x = view->cx + v->x * invw * view->hw;
    out->y = view->cy - v->y * invw * view->hh;
    out->z = view->fixed_z > 0.0f ? view->fixed_z : invw;
    out->u = v->u;
    out->v = v->v;
    out->argb = v->argb;
    out->oargb = 0;
}

/* Point where the edge a->b crosses the near plane (w == near_w). The colour
 * is taken from `a`; it only differs between vertices on prelit groups. */
static void ClipEdge(dc_vertex* out, const dc_vertex* a, const dc_vertex* b, float near_w) {
    float t = (near_w - a->w) / (b->w - a->w);

    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->w = near_w;
    out->u = a->u + (b->u - a->u) * t;
    out->v = a->v + (b->v - a->v) * t;
    out->argb = a->argb;
}

/* Writes one triangle, clipped against the near plane, as a 3 or 4 vertex
 * strip. Returns the number of vertices written (0 when fully behind). */
static int EmitTriangle(pvr_vertex_t* out, const dc_vertex tri[3], const dc_view* view) {
    dc_vertex poly[4];
    int n = 0, i;

    if (tri[0].w >= view->near_w && tri[1].w >= view->near_w && tri[2].w >= view->near_w) {
        Emit(out + 0, &tri[0], view, 0);
        Emit(out + 1, &tri[1], view, 0);
        Emit(out + 2, &tri[2], view, 1);
        return 3;
    }
    for (i = 0; i < 3; i++) {
        const dc_vertex* a = &tri[i];
        const dc_vertex* b = &tri[(i + 1) % 3];
        int a_in = a->w >= view->near_w;
        int b_in = b->w >= view->near_w;

        if (a_in) {
            poly[n++] = *a;
        }
        if (a_in != b_in) {
            if (a_in) {
                ClipEdge(&poly[n++], a, b, view->near_w);
            } else {
                ClipEdge(&poly[n++], b, a, view->near_w);
            }
        }
    }
    if (n < 3) {
        return 0;
    }
    /* convex polygon 0,1,2[,3] as a strip: 0,1,2 or 0,1,3,2 */
    Emit(out + 0, &poly[0], view, 0);
    Emit(out + 1, &poly[1], view, 0);
    if (n == 3) {
        Emit(out + 2, &poly[2], view, 1);
    } else {
        Emit(out + 2, &poly[3], view, 0);
        Emit(out + 3, &poly[2], view, 1);
    }
    return n;
}

/* Sutherland-Hodgman against one user plane, given in clip space like the
 * vertices; the side with a negative distance is cut away. */
static int ClipToPlane(dc_vertex* out, const dc_vertex* in, int n, const br_vector4* p) {
    int i, m = 0;

    for (i = 0; i < n; i++) {
        const dc_vertex* a = &in[i];
        const dc_vertex* b = &in[(i + 1) % n];
        float da = a->x * p->v[0] + a->y * p->v[1] + a->z * p->v[2] + a->w * p->v[3];
        float db = b->x * p->v[0] + b->y * p->v[1] + b->z * p->v[2] + b->w * p->v[3];

        if (da >= 0.0f) {
            out[m++] = *a;
        }
        if ((da >= 0.0f) != (db >= 0.0f)) {
            float t = da / (da - db);
            dc_vertex* v = &out[m++];

            v->x = a->x + (b->x - a->x) * t;
            v->y = a->y + (b->y - a->y) * t;
            v->z = a->z + (b->z - a->z) * t;
            v->w = a->w + (b->w - a->w) * t;
            v->u = a->u + (b->u - a->u) * t;
            v->v = a->v + (b->v - a->v) * t;
            v->argb = a->argb;
        }
    }
    return m;
}

/* A triangle cut by the user planes, written as a fan of triangles. */
static int EmitClippedTriangle(pvr_vertex_t* out, const dc_vertex tri[3], const br_vector4* const* planes,
    int nplanes, const dc_view* view) {
    dc_vertex buffer[2][3 + BR_MAX_CLIP_PLANES];
    const dc_vertex* poly = tri;
    dc_vertex fan[3];
    int n = 3, i, written = 0;

    for (i = 0; i < nplanes && n >= 3; i++) {
        n = ClipToPlane(buffer[i & 1], poly, n, planes[i]);
        poly = buffer[i & 1];
    }
    for (i = 1; i + 1 < n; i++) {
        fan[0] = poly[0];
        fan[1] = poly[i];
        fan[2] = poly[i + 1];
        written += EmitTriangle(out + written, fan, view);
    }
    return written;
}

static inline float Det3(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
    return a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
}

static br_uint_32 PackColour(float a, float r, float g, float b) {
#define CH(f) ((br_uint_32)((f) <= 0.0f ? 0 : (f) >= 1.0f ? 255 : (f) * 255.0f))
    return (CH(a) << 24) | (CH(r) << 16) | (CH(g) << 8) | CH(b);
#undef CH
}

/* The polygon header of a group. Building one is slow, so each texture keeps the
 * last one built for it (a shared hashed table missed about one group in five);
 * the untextured ones have a slot per list and flags. */
static void PolyHeader(pvr_poly_hdr_t* hdr, pvr_list_t list, br_buffer_stored* tex, int filter_linear,
    int fog, int depth_off) {
    static br_uint_32 plain_key[5 * 4][4], plain_hdr[5 * 4][8];
    br_uint_32 key[4] = { 0, 0, 0, 0x80000000u | list | (fog << 8) | (depth_off << 9) };
    br_uint_32 *held_key, *held;
    pvr_poly_cxt_t cxt;

    if (tex != NULL) {
        key[0] = (br_uint_32)(uintptr_t)tex->txr;
        key[1] = tex->txr_fmt;
        key[2] = ((br_uint_32)tex->width << 16) | tex->height;
        key[3] |= 0x400 | (filter_linear ? 0x800 : 0);
        held_key = tex->poly_key;
        held = tex->poly_hdr;
    } else {
        held_key = plain_key[list * 4 + fog * 2 + depth_off];
        held = plain_hdr[list * 4 + fog * 2 + depth_off];
    }
    if (held_key[0] != key[0] || held_key[1] != key[1] || held_key[2] != key[2] || held_key[3] != key[3]) {
        if (tex != NULL) {
            pvr_poly_cxt_txr(&cxt, list, tex->txr_fmt, tex->width, tex->height, tex->txr,
                filter_linear ? PVR_FILTER_BILINEAR : PVR_FILTER_NONE);
            cxt.txr.env = PVR_TXRENV_MODULATEALPHA;
        } else {
            pvr_poly_cxt_col(&cxt, list);
        }
        cxt.gen.culling = PVR_CULLING_NONE; /* back faces are rejected by the caller, from the face plane */
        if (fog) {
            cxt.gen.fog_type = PVR_FOG_TABLE;
        }
        if (depth_off) {
            cxt.depth.comparison = PVR_DEPTHCMP_ALWAYS;
            cxt.depth.write = PVR_DEPTHWRITE_DISABLE;
        }
        pvr_poly_compile((pvr_poly_hdr_t*)held, &cxt);
        memcpy(held_key, key, sizeof(key));
    }
    memcpy(hdr, held, sizeof(*hdr));
}

/*
 * The vertex transform, the projection and the loop over the faces that need no
 * clipping are SH4 assembly; clipped faces take the C path below.
 * Not handled yet: environment-mapped UVs (geometry UVs are used) and
 * clipping to sub-rectangle targets (mirror, map).
 */
unsigned gDCStat[3]; /* groups, vertices, faces drawn (dc_lodtest.c, dc_stats.c) */

/*
 * Vertex normals of lit groups, which the compact vertex format has no room for:
 * the sum of the face normals as 3 signed bytes, computed when a group is first
 * drawn and kept until the race ends. A model whose vertices move (a dent) has
 * its groups computed again (prepmesh.c calls NormalsDirty).
 *
 * shortcut: a fixed open-addressed table; groups past it are drawn unlit.
 */
#define NORMAL_SLOTS 1024 /* power of two; cars only, 16 bytes each */
#define NORMAL_PROBES 16

extern void (*gDCNormalsDirty)(const void* vertices); /* core/v1db/prepmesh.c */

static struct dc_normals {
    const void* vertices;
    const void* faces;
    br_int_8* n;
    br_uint_16 nvertices, stale;
}* gNormals; /* made when a lit car is first drawn, gone with the race */
unsigned gDCNormalBytes;

static unsigned NormalSlot(const void* vertices) {
    return ((br_uint_32)(uintptr_t)vertices >> 2) * 2654435761u >> 22; /* 10 bits */
}

static void NormalsDirty(const void* vertices) {
    unsigned i, at = NormalSlot(vertices);

    for (i = 0; gNormals != NULL && i < NORMAL_PROBES; i++, at = (at + 1) & (NORMAL_SLOTS - 1)) {
        if (gNormals[at].vertices == vertices) {
            gNormals[at].stale = 1;
        }
    }
}

/* leaving a race: its models are gone */
void DCNormalsFlush(void) {
    int i;

    for (i = 0; gNormals != NULL && i < NORMAL_SLOTS; i++) {
        free(gNormals[i].n);
    }
    free(gNormals);
    gNormals = NULL;
    gDCNormalBytes = 0;
}

static const br_int_8* GroupNormals(const struct v11group* group) {
    unsigned i, at = NormalSlot(group->vertices);
    float* sum;
    br_int_8* n;
    int f, k;

    if (gNormals == NULL && (gNormals = calloc(NORMAL_SLOTS, sizeof(*gNormals))) == NULL) {
        return NULL;
    }
    for (i = 0; i < NORMAL_PROBES; i++, at = (at + 1) & (NORMAL_SLOTS - 1)) {
        if (gNormals[at].vertices == NULL
            || (gNormals[at].vertices == group->vertices && gNormals[at].faces == group->faces
                && gNormals[at].nvertices == group->nvertices)) {
            break;
        }
    }
    if (i == NORMAL_PROBES) {
        return NULL;
    }
    if (gNormals[at].vertices != NULL && !gNormals[at].stale) {
        return gNormals[at].n;
    }
    sum = calloc(group->nvertices, 3 * sizeof(float));
    n = gNormals[at].n != NULL ? gNormals[at].n : malloc(group->nvertices * 4);
    if (sum == NULL || n == NULL) {
        free(sum);
        if (gNormals[at].n == NULL) {
            free(n);
        }
        return NULL;
    }
    for (f = 0; f < group->nfaces; f++) {
        br_vector4 plane = V11FacePlane(&group->faces[f]);

        for (k = 0; k < 3; k++) {
            float* s = sum + 3 * group->faces[f].vertices[k];

            s[0] += plane.v[0];
            s[1] += plane.v[1];
            s[2] += plane.v[2];
        }
    }
    for (f = 0; f < group->nvertices; f++) {
        const float* s = sum + 3 * f;
        float len = __builtin_sqrtf(s[0] * s[0] + s[1] * s[1] + s[2] * s[2]);
        float scale = len > 0.0f ? 127.0f / len : 0.0f;

        for (k = 0; k < 3; k++) {
            n[4 * f + k] = (br_int_8)(s[k] * scale);
        }
        n[4 * f + 3] = 0;
    }
    free(sum);
    if (gNormals[at].n == NULL) {
        gDCNormalBytes += group->nvertices * 4;
    }
    gNormals[at].vertices = group->vertices;
    gNormals[at].faces = group->faces;
    gNormals[at].nvertices = group->nvertices;
    gNormals[at].stale = 0;
    gNormals[at].n = n;
    gDCNormalsDirty = NormalsDirty;
    return n;
}

/* the constants of one light, as sh4/light.S reads them */
typedef struct {
    float dir[4], scale[3], ambient[3], top;
    br_uint_32 alpha;
} dc_light_k;

void DCLightVertices(br_uint_32* argb, const br_int_8* normals, int n, const dc_light_k* k);

#ifndef C2_ASM_DCLightVertices
void DCLightVertices(br_uint_32* argb, const br_int_8* normals, int n, const dc_light_k* k) {
    for (; n > 0; n--, normals += 4, argb += 8) {
        float d = normals[0] * k->dir[0] + normals[1] * k->dir[1] + normals[2] * k->dir[2];
        br_uint_32 c = 0;
        int i;

        d = d > 0.0f ? d : 0.0f;
        for (i = 0; i < 3; i++) {
            float v = d * k->scale[i] + k->ambient[i];

            c = c << 8 | (br_uint_32)(v < k->top ? v : k->top);
        }
        *argb = k->alpha | c;
    }
}
#endif

/* BRender 1.x lighting of one vertex: ambient plus the directional lights. */
typedef struct {
    float dir[MAX_STATE_LIGHTS][3]; /* in model space, scaled to the light's strength */
    float rgb[MAX_STATE_LIGHTS][3];
    int count;
    float ambient[3], base[3];
} dc_lights;

static br_uint_32 LightVertex(const dc_lights* l, const br_int_8* n, br_uint_32 alpha_bits) {
    float c[3] = { l->ambient[0], l->ambient[1], l->ambient[2] };
    int i;

    for (i = 0; i < l->count; i++) {
        float d = n[0] * l->dir[i][0] + n[1] * l->dir[i][1] + n[2] * l->dir[i][2];

        if (d > 0.0f) {
            c[0] += d * l->rgb[i][0];
            c[1] += d * l->rgb[i][1];
            c[2] += d * l->rgb[i][2];
        }
    }
    return alpha_bits | (PackColour(0.0f, c[0] * l->base[0], c[1] * l->base[1], c[2] * l->base[2]) & 0x00ffffff);
}

#define DC_VERTEX_LIGHTING 1
/* shortcut: only car materials (ambient 0.6) are lit. The scenery (ambient 0.1-0.3) came out
 * far darker than the 3dfx captures; find out how retail lights it before widening this. */
#define DC_LIT_MIN_KA 0.5f

/* What does not change between the groups of a model: the screen mapping, the
 * user clip planes and which way a front face turns. */
typedef struct dc_model_view {
    dc_view view; /* fixed_z: 0, or the parallel camera's depth for the model */
    float facing;
    int nplanes;
    const br_vector4* planes[BR_MAX_CLIP_PLANES];
} dc_model_view;

static void ModelView(dc_model_view* out, br_renderer* renderer) {
    const state_cache* cache = &renderer->state.cache;
    const state_stack* state = renderer->state.current;
    const br_device_pixelmap* target;
    int f, parallel;

    /* Screen mapping for the colour target (BRender: +y up, w = -z_view). */
    target = (state->valid & BR_STATE_OUTPUT) && state->output.colour != NULL ? state->output.colour : renderer->pixelmap;
    out->view.hw = target->pm_width * 0.5f;
    out->view.hh = target->pm_height * 0.5f;
    out->view.cx = target->pm_base_x + out->view.hw;
    out->view.cy = target->pm_base_y + out->view.hh;
    out->view.near_w = state->matrix.hither_z > 0.001f ? state->matrix.hither_z : 0.001f;
    out->view.fixed_z = 0.0f;

    out->nplanes = 0;
    for (f = 0; f < BR_MAX_CLIP_PLANES; f++) {
        if (state->clip[f].type == BRT_PLANE) {
            out->planes[out->nplanes++] = &state->clip[f].plane;
        }
    }

    /* Back-face test in homogeneous screen space, valid for vertices behind the
     * eye too. The sign flips when the transform mirrors the model. */
    out->facing = Det3(cache->model.mvp.m[0][0], cache->model.mvp.m[0][1], cache->model.mvp.m[0][3],
        cache->model.mvp.m[1][0], cache->model.mvp.m[1][1], cache->model.mvp.m[1][3],
        cache->model.mvp.m[2][0], cache->model.mvp.m[2][1], cache->model.mvp.m[2][3]);
    /* A parallel camera (menus, 2D panels) leaves w out of the axes, which made
     * the determinant 0 and dropped every one-sided face: take z for w there,
     * negated because z grows towards the eye where w grows away from it. */
    parallel = cache->model.mvp.m[0][3] == 0.0f && cache->model.mvp.m[1][3] == 0.0f && cache->model.mvp.m[2][3] == 0.0f;
    if (parallel) {
        out->facing = -Det3(cache->model.mvp.m[0][0], cache->model.mvp.m[0][1], cache->model.mvp.m[0][2],
            cache->model.mvp.m[1][0], cache->model.mvp.m[1][1], cache->model.mvp.m[1][2],
            cache->model.mvp.m[2][0], cache->model.mvp.m[2][1], cache->model.mvp.m[2][2]);
        /* and w is 1 everywhere, which leaves the PVR no depth to order them by:
         * one depth per model from its origin (z -1..1, larger is nearer). */
        out->view.fixed_z = 2.0f + cache->model.mvp.m[3][2];
    }
}

static void StoredDCRenderGroup(br_geometry_stored* self, br_renderer* renderer, dc_groupinfo* groupinfo,
    const dc_model_view* shared) {
    state_cache* cache = &renderer->state.cache;
    state_stack* state = renderer->state.current;
    HVIDEO hVideo = &renderer->pixelmap->screen->asFront.video;
    struct v11group* group = groupinfo->group;
    struct v11group far_group;
    br_renderer_state_stored* stored = groupinfo->stored;
    shader_data_model model; /* only what FillModelTexture writes is used */
    br_buffer_stored* tex;
    br_boolean filter_linear, palette_dirty, blended, keyed, depth_off, one_sided, prelit;
    const br_uint_32* palette_entries;
    br_vector4* clip;
    static br_uint_8* work; /* clip-space and projected vertices, grow-only */
    static size_t work_size;
    size_t need;
    const state_surface* surf;
    br_boolean lighting;
    pvr_list_t list;
    dc_view view;
    br_uint_32 argb, alpha_bits;
    float r, g, b, mu, mv, mtu, nu, nv, mtv;
    br_uint_8* base;
    pvr_vertex_t* out;
    pvr_vertex_t* end;
    pvr_vertex_t* proj = NULL;
    dc_run emit;
    size_t room, tri_bytes;
    int tri_max;
    float facing;
    const br_vector4* const* planes = shared->planes;
    int nplanes = shared->nplanes;
    int f;
    const br_int_8* normals = NULL;
    dc_lights lights;
    float boost = gDCDepthBoost;

    /* skid marks lie on the track: a little nearer, or they flicker against it */
    if (self->model->flags & 0x2000) { /* DC_MODF_SKID */
        boost *= 1.01f;
    }
    /* A far column (brucetrk.c DCFarPrepare): the group's first faces and vertices
     * are those of its far model; unused_0x22 holds their count plus one, nedges the vertices'. */
    if (gDCFar_groups && group->unused_0x22 != 0) {
        far_group = *group;
        far_group.nfaces = group->unused_0x22 - 1;
        far_group.nvertices = group->nedges;
        group = &far_group;
    }
    if (group->nfaces == 0 || group->nvertices == 0) {
        return;
    }
    gDCStat[0]++;
    gDCStat[1] += group->nvertices;
    gDCStat[2] += group->nfaces;

    /* Material, as commonrend/modelrender.c sets it up. The caller has run
     * StateDCUpdateModel(): the groups of a model share it. */
    if (stored != NULL) {
        StateDCCopy(state, &stored->state, MASK_STATE_SURFACE | MASK_STATE_PRIMITIVE | MASK_STATE_CULL);
    } else if (groupinfo->default_state != NULL) {
        state->surface = groupinfo->default_state->state.surface;
        state->prim = groupinfo->default_state->state.prim;
        state->cull = groupinfo->default_state->state.cull;
    }
    StateDCFillModelTexture(state, MASK_STATE_PRIMITIVE | MASK_STATE_SURFACE, &model, &tex, &filter_linear,
        &palette_dirty, &palette_entries);
    if (tex != NULL && (palette_dirty || tex->txr == NULL)) {
        BufferStoredDCUpload(tex);
    }
    if (tex != NULL && tex->txr == NULL) {
        tex = NULL;
        model.disable_texture = 1;
    }

    /* Which list, and how the polygons combine with what is behind them. */
    blended = (state->prim.flags & PRIMF_BLEND) || (tex != NULL && tex->blended) || model.alpha < 1.0f;
    keyed = tex != NULL && !model.disable_colour_key;
    list = blended ? PVR_LIST_TR_POLY : keyed ? PVR_LIST_PT_POLY : PVR_LIST_OP_POLY;

    depth_off = state->surface.force_front || state->surface.force_back
        || ((state->valid & BR_STATE_OUTPUT) && state->output.depth == NULL);
    one_sided = (state->valid & MASK_STATE_CULL) && state->cull.type == BRT_ONE_SIDED;

    /* Group colour, following fragmain() and main() of the shaders and
     * StateFillModel() of commonrend, read straight from the state: filling its
     * block (matrix included) for every group showed in profiles. An invalid
     * surface part counts as all zero. */
    surf = (state->valid & MASK_STATE_SURFACE) ? &state->surface : NULL;
    prelit = surf != NULL && (surf->prelighting || surf->colour_source == BRT_GEOMETRY) && group->vertex_colours != NULL;
    lighting = surf != NULL && surf->lighting;
    r = g = b = 1.0f;
    if (model.disable_texture || (lighting && !prelit)) {
        float sr = 0.0f, sg = 0.0f, sb = 0.0f;

        if (surf != NULL) {
            sr = sg = sb = 1.0f;
            if (surf->colour_source == BRT_SURFACE) {
                sr = BR_RED(surf->colour) * (1.0f / 255.0f);
                sg = BR_GRN(surf->colour) * (1.0f / 255.0f);
                sb = BR_BLU(surf->colour) * (1.0f / 255.0f);
            }
        }
        if (lighting && !prelit) {
            if (cache->scene.num_lights == 0) {
                float k = surf->ka;
                r = (model.disable_texture ? sr : 1.0f) * k;
                g = (model.disable_texture ? sg : 1.0f) * k;
                b = (model.disable_texture ? sb : 1.0f) * k;
            } else {
                r = sr;
                g = sg;
                b = sb;
            }
        }
        if (DC_VERTEX_LIGHTING && lighting && !prelit && surf != NULL && surf->ka >= DC_LIT_MIN_KA && cache->scene.num_lights != 0
            && (normals = GroupNormals(group)) != NULL) {
            const br_matrix34* m = &state->matrix.model_to_view;
            int i, j;

            lights.count = 0;
            lights.ambient[0] = lights.ambient[1] = lights.ambient[2] = surf->ka;
            lights.base[0] = model.disable_texture ? sr * sr : 1.0f; /* as the constant colour below */
            lights.base[1] = model.disable_texture ? sg * sg : 1.0f;
            lights.base[2] = model.disable_texture ? sb * sb : 1.0f;
            for (i = 0; i < (int)cache->scene.num_lights; i++) {
                const shader_data_light* light = &cache->scene.lights[i];
                float v[3], len;

                if (light->colour.v[3] != 0.0f) { /* ambient */
                    for (j = 0; j < 3; j++) {
                        lights.ambient[j] += surf->ka * light->iclq.v[0] * light->colour.v[j];
                    }
                    continue;
                }
                if (light->position.v[3] != 0.0f) {
                    continue; /* point and spot lights: not done */
                }
                /* view to model: the transpose of the rotation, for a unit vector */
                for (j = 0; j < 3; j++) {
                    v[j] = m->m[j][0] * light->direction.v[0] + m->m[j][1] * light->direction.v[1]
                        + m->m[j][2] * light->direction.v[2];
                }
                len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
                if (len <= 0.0f) {
                    continue;
                }
                len = surf->kd * light->iclq.v[0] / (len * 127.0f);
                for (j = 0; j < 3; j++) {
                    lights.dir[lights.count][j] = v[j] * len;
                    lights.rgb[lights.count][j] = light->colour.v[j];
                }
                lights.count++;
            }
        }
        if (model.disable_texture) { /* the "texture" of an untextured face is the surface colour */
            r *= sr;
            g *= sg;
            b *= sb;
        }
    }
    argb = PackColour(model.alpha, r, g, b);
    alpha_bits = argb & 0xff000000;

    /* Texture coordinate transform: a br_matrix23, translation in row 2. */
    mu = mv = mtu = nu = nv = mtv = 0.0f;
    if (surf != NULL) {
        mu = surf->map_transform.m[0][0];
        mv = surf->map_transform.m[1][0];
        mtu = surf->map_transform.m[2][0];
        nu = surf->map_transform.m[0][1];
        nv = surf->map_transform.m[1][1];
        mtv = surf->map_transform.m[2][1];
    }

    view = shared->view;
    if (state->surface.force_front) {
        view.fixed_z = DC_Z_FRONT;
    } else if (state->surface.force_back) {
        view.fixed_z = DC_Z_BACK;
    }

    /* Worst case of one triangle: clipped into a 4-vertex strip, and each user
     * plane can add one more such triangle. The group is written face by face
     * until the list is full: asking for the worst case of all its faces up
     * front dropped whole road sections and cars with the list far from full. */
    tri_max = (1 + nplanes) * 4;
    tri_bytes = (size_t)tri_max * sizeof(pvr_vertex_t);
    need = group->nvertices * (sizeof(br_vector4) + sizeof(pvr_vertex_t)) + 32;
    if (need > work_size) {
        free(work);
        work = memalign(32, need);
        work_size = work != NULL ? need : 0;
        if (work == NULL) {
            return;
        }
    }
    room = DCVideoListRoom(hVideo, list);
    if (room < sizeof(pvr_poly_hdr_t) + tri_bytes) {
        return; /* list full for this frame */
    }
    base = DCVideoListReserve(hVideo, list, room);
    PolyHeader((pvr_poly_hdr_t*)base, list, tex, tex != NULL && filter_linear,
        gDCFogOn && !depth_off && !state->surface.force_front && !state->surface.force_back, depth_off);
    out = (pvr_vertex_t*)(base + sizeof(pvr_poly_hdr_t));
    end = out + (room - sizeof(pvr_poly_hdr_t)) / sizeof(pvr_vertex_t);

    facing = shared->facing;

    clip = (br_vector4*)work;
    if (boost != 1.0f) {
        /* the whole clip vector scaled: same place on screen, 1/w larger */
        br_matrix4 mvp = cache->model.mvp;
        int i, j;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                mvp.m[i][j] /= boost;
            }
        }
        view.near_w /= boost;
        DCTransformVertices(&mvp, group->vertices, group->nvertices, clip);
    } else {
        DCTransformVertices(&cache->model.mvp, group->vertices, group->nvertices, clip);
    }
    if (nplanes == 0) {
        dc_projection p = { view.near_w, view.hw, -view.hh, view.cx, view.cy,
            mu, mv, mtu, nu, nv, mtv, view.fixed_z, argb,
            view.cx - view.hw, view.cx + view.hw, view.cy - view.hh, view.cy + view.hh, 0.0f };
        int i;

        /* nothing beyond the yon: the PVR has no far plane of its own */
        if (view.fixed_z <= 0.0f && !depth_off && state->matrix.yon_z > 0.0f) {
            p.min_invw = 1.0f
                / (state->matrix.yon_z / boost * (gDCWorldPass && list == PVR_LIST_TR_POLY ? DC_BLEND_YON : 1.0f));
        }

        proj = (pvr_vertex_t*)(((uintptr_t)(clip + group->nvertices) + 31) & ~(uintptr_t)31);
        DCProjectVertices(proj, clip, group->vertices, group->nvertices, &p);
        if (normals != NULL && lights.count == 1) {
            dc_light_k k;

            for (i = 0; i < 3; i++) {
                k.dir[i] = lights.dir[0][i];
                k.scale[i] = lights.rgb[0][i] * lights.base[i] * 255.0f;
                k.ambient[i] = lights.ambient[i] * lights.base[i] * 255.0f;
            }
            k.dir[3] = 0.0f;
            k.top = 255.0f;
            k.alpha = alpha_bits;
            DCLightVertices(&proj[0].argb, normals, group->nvertices, &k);
        } else if (normals != NULL) {
            for (i = 0; i < group->nvertices; i++) {
                proj[i].argb = LightVertex(&lights, normals + 4 * i, alpha_bits);
            }
        } else if (prelit) {
            if (group->vertex_colours == gDCWhite_vertex_colours) {
                for (i = 0; i < group->nvertices; i++) {
                    proj[i].argb = alpha_bits | 0x00ffffff;
                }
            } else {
                for (i = 0; i < group->nvertices; i++) {
                    proj[i].argb = alpha_bits | (group->vertex_colours[i] & 0x00ffffff);
                }
            }
        }
    }

    emit.proj = proj;
    /* sign only, so that min_area is in pixels */
    emit.facing = facing > 0.0f ? 1.0f : facing < 0.0f ? -1.0f : 0.0f;
    emit.min_area = gDCWorldPass && !depth_off && view.fixed_z <= 0.0f ? DC_MIN_AREA : 0.0f;
    emit.one_sided = one_sided;
    emit.strip.a = emit.strip.b = -1;
    for (f = 0; f < group->nfaces; f++) {
        const v11face* face;
        dc_vertex tri[3];
        int k;

        if (out + tri_max > end) {
            break; /* list full for this frame */
        }
        if (proj != NULL) {
            emit.face = &group->faces[f];
            emit.left = group->nfaces - f;
            emit.out = out;
            emit.limit = end - tri_max;
            DCEmitFaces(&emit);
            out = emit.out;
            f = group->nfaces - emit.left;
            if (f >= group->nfaces || out + tri_max > end) {
                break;
            }
            emit.strip.a = -1; /* the clipped triangle below ends the strip */
        }
        face = &group->faces[f];

        if (one_sided) {
            const br_vector4* a = &clip[face->vertices[0]];
            const br_vector4* c1 = &clip[face->vertices[1]];
            const br_vector4* c2 = &clip[face->vertices[2]];

            if (Det3(a->v[0], a->v[1], a->v[3], c1->v[0], c1->v[1], c1->v[3], c2->v[0], c2->v[1], c2->v[3]) * facing >= 0.0f) {
                continue;
            }
        }
        for (k = 0; k < 3; k++) {
            int i = face->vertices[k];
            const fmt_vertex* sv = &group->vertices[i];

            tri[k].x = clip[i].v[0];
            tri[k].y = clip[i].v[1];
            tri[k].z = clip[i].v[2];
            tri[k].w = clip[i].v[3];
            tri[k].u = sv->map.v[0] * mu + sv->map.v[1] * mv + mtu;
            tri[k].v = sv->map.v[0] * nu + sv->map.v[1] * nv + mtv;
            tri[k].argb = prelit ? (alpha_bits | (group->vertex_colours == gDCWhite_vertex_colours ? 0x00ffffff
                : group->vertex_colours[i] & 0x00ffffff))
                : normals != NULL ? LightVertex(&lights, normals + 4 * i, alpha_bits) : argb;
        }
        out += nplanes == 0 ? EmitTriangle(out, tri, &view)
                            : EmitClippedTriangle(out, tri, planes, nplanes, &view);
    }

    /* A header with no vertices after it would corrupt the list. */
    if ((br_uint_8*)out > base + sizeof(pvr_poly_hdr_t)) {
        DCVideoListCommit(hVideo, list, (size_t)((br_uint_8*)out - base));
    }

    renderer->scene_stats.face_group_count++;
    renderer->scene_stats.triangles_rendered_count += group->nfaces;
    renderer->scene_stats.triangles_drawn_count += group->nfaces;
    renderer->scene_stats.vertices_rendered_count += group->nfaces * 3;
}

/* --------------------------------------------------------------- Object --- */

static void BR_CMETHOD_DECL(br_geometry_stored_dc, free)(br_object* _self) {
    br_geometry_stored* self = (br_geometry_stored*)_self;

    ObjectContainerRemove(self->gv1model->renderer_facility, (br_object*)self);
    BrResFreeNoCallback(self);
}

static char* BR_CMETHOD_DECL(br_geometry_stored_dc, identifier)(br_object* self) {
    return (char*)((br_geometry_stored*)self)->identifier;
}

static br_device* BR_CMETHOD_DECL(br_geometry_stored_dc, device)(br_object* self) {
    return ((br_geometry_stored*)self)->device;
}

static br_token BR_CMETHOD_DECL(br_geometry_stored_dc, type)(br_object* self) {
    (void)self;
    return BRT_GEOMETRY_STORED;
}

static br_boolean BR_CMETHOD_DECL(br_geometry_stored_dc, isType)(br_object* self, br_token t) {
    (void)self;
    return (t == BRT_GEOMETRY_STORED) || (t == BRT_GEOMETRY) || (t == BRT_OBJECT);
}

static br_int_32 BR_CMETHOD_DECL(br_geometry_stored_dc, space)(br_object* self) {
    (void)self;
    return (br_int_32)sizeof(br_geometry_stored);
}

static struct br_tv_template* BR_CMETHOD_DECL(br_geometry_stored_dc, templateQuery)(br_object* _self) {
    br_geometry_stored* self = (br_geometry_stored*)_self;

    if (self->device->templates.geometryStoredTemplate == NULL) {
        self->device->templates.geometryStoredTemplate = BrTVTemplateAllocate(self->device, templateEntries,
            BR_ASIZE(templateEntries));
    }
    return self->device->templates.geometryStoredTemplate;
}

/* All the groups; with `bounds`, those outside the view are skipped before
 * their vertices are transformed. */
static void RenderGroups(br_geometry_stored* self, br_renderer* renderer,
    struct br_renderer_state_stored* default_state, const br_bounds3_f* bounds) {
    dc_model_view shared;
    int i;

    StateDCUpdateModel(&renderer->state.cache, &renderer->state.current->matrix);
    ModelView(&shared, renderer);
    for (i = 0; i < self->model->ngroups; ++i) {
        dc_groupinfo groupinfo;

        if (bounds != NULL && DCFrustumTest(&renderer->state.cache.model.mvp, &bounds[i]) == 0) {
            continue;
        }
        groupinfo.group = self->model->groups + i;
        groupinfo.stored = (br_renderer_state_stored*)groupinfo.group->stored;
        groupinfo.default_state = default_state;
        if (i + 1 < self->model->ngroups && self->model->groups[i + 1].stored != NULL) {
            /* the next group's material, copied in after this group's work */
            br_renderer_state_stored* next = (br_renderer_state_stored*)self->model->groups[i + 1].stored;
            __builtin_prefetch(&next->state.surface);
            __builtin_prefetch(&next->state.prim);
            __builtin_prefetch(&next->state.prim.colour_map);
        }
        StoredDCRenderGroup(self, renderer, &groupinfo, &shared);
    }
    renderer->frame_stats.model_count++;
}

/* The model crosses the edge of the view: its groups are tested one by one. */
static br_error BR_CMETHOD_DECL(br_geometry_stored_dc, render)(br_geometry_stored* self, br_renderer* renderer,
    struct br_renderer_state_stored* default_state) {
    RenderGroups(self, renderer, default_state, self->group_bounds);
    return BRE_OK;
}

static br_error BR_CMETHOD_DECL(br_geometry_stored_dc, renderOnScreen)(br_geometry_stored* self,
    br_renderer* renderer, struct br_renderer_state_stored* default_state) {
    RenderGroups(self, renderer, default_state, NULL);
    return BRE_OK;
}

static const struct br_geometry_stored_dispatch geometryStoredDispatch;

/* A model drawn straight from its prepared data (HUD letters, crushed cars,
 * people: dozens per frame). The temporary stored geometry lives on the stack:
 * allocating it, listing it in the facility and freeing it cost more than the
 * drawing of a letter. render() keeps no pointer to it. */
br_error GeometryStoredDCRenderImmediate(br_geometry_v1_model* gv1model, br_renderer* r, struct v11model* model,
    struct br_renderer_state_stored* default_state) {
    br_geometry_stored self;

    self.dispatch = &geometryStoredDispatch;
    self.identifier = "IMMEDIATE";
    self.device = gv1model->device;
    self.gv1model = gv1model;
    self.model = model;
    self.shared = BR_TRUE;
    self.group_bounds = NULL; /* these change shape between draws */
    return BR_CMETHOD_REF(br_geometry_stored_dc, render)(&self, r, default_state);
}

static const struct br_geometry_stored_dispatch geometryStoredDispatch = {
    .__reserved0 = NULL,
    .__reserved1 = NULL,
    .__reserved2 = NULL,
    .__reserved3 = NULL,
    ._free = BR_CMETHOD_REF(br_geometry_stored_dc, free),
    ._identifier = BR_CMETHOD_REF(br_geometry_stored_dc, identifier),
    ._type = BR_CMETHOD_REF(br_geometry_stored_dc, type),
    ._isType = BR_CMETHOD_REF(br_geometry_stored_dc, isType),
    ._device = BR_CMETHOD_REF(br_geometry_stored_dc, device),
    ._space = BR_CMETHOD_REF(br_geometry_stored_dc, space),

    ._templateQuery = BR_CMETHOD_REF(br_geometry_stored_dc, templateQuery),
    ._query = BR_CMETHOD_REF(br_object, query),
    ._queryBuffer = BR_CMETHOD_REF(br_object, queryBuffer),
    ._queryMany = BR_CMETHOD_REF(br_object, queryMany),
    ._queryManySize = BR_CMETHOD_REF(br_object, queryManySize),
    ._queryAll = BR_CMETHOD_REF(br_object, queryAll),
    ._queryAllSize = BR_CMETHOD_REF(br_object, queryAllSize),

    ._render = BR_CMETHOD_REF(br_geometry_stored_dc, render),
    ._renderOnScreen = BR_CMETHOD_REF(br_geometry_stored_dc, renderOnScreen),
};
