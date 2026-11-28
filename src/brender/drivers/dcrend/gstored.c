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
#include "drv.h"

#include "brassert.h"
#include "formats.h"
#include "sbuffer_dc.h"

static const struct br_geometry_stored_dispatch geometryStoredDispatch;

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
    ObjectContainerAddFront(gv1model->renderer_facility, (br_object*)self);
    return self;
}

/* ------------------------------------------------------------ Transform --- */

/*
 * Model space -> clip space for a run of vertices: dst[i] = (p, 1) * mvp.
 * BRender matrices are row-major with row vectors, which is the memory order
 * the SH4 FTRV instruction wants, so the assembly version (sh4/transform.S)
 * loads the 16 floats straight into XMTRX.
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

/*
 * ponytail: the per-face loop below (cull, gather, clip, perspective divide)
 * is still C; only the vertex transform is assembly. It is the next routine
 * to move to SH4 assembly once this output is validated on screen.
 * Not handled yet: environment-mapped UVs (geometry UVs are used), fog, and
 * clipping to sub-rectangle targets (mirror, map).
 */
void StoredDCRenderGroup(br_geometry_stored* self, br_renderer* renderer, dc_groupinfo* groupinfo) {
    state_cache* cache = &renderer->state.cache;
    state_stack* state = renderer->state.current;
    HVIDEO hVideo = &renderer->pixelmap->screen->asFront.video;
    struct v11group* group = groupinfo->group;
    br_renderer_state_stored* stored = groupinfo->stored;
    br_device_pixelmap* target;
    shader_data_model model = { 0 };
    br_buffer_stored* tex;
    br_boolean filter_linear, palette_dirty, blended, keyed, depth_off, one_sided, prelit;
    const br_uint_32* palette_entries;
    br_vector4* clip;
    pvr_poly_cxt_t cxt;
    pvr_list_t list;
    dc_view view;
    br_uint_32 argb, alpha_bits;
    float r, g, b, mu, mv, mtu, nu, nv, mtv;
    br_uint_8* base;
    pvr_vertex_t* out;
    size_t max_bytes;
    float facing;
    const br_vector4* planes[BR_MAX_CLIP_PLANES];
    int nplanes;
    int f;

    (void)self;
    if (group->nfaces == 0 || group->nvertices == 0) {
        return;
    }

    /* Matrices and material, as commonrend/modelrender.c sets them up. */
    StateDCUpdateModel(cache, &state->matrix);
    if (stored != NULL) {
        StateDCCopy(state, &stored->state, MASK_STATE_SURFACE | MASK_STATE_PRIMITIVE | MASK_STATE_CULL);
    } else if (groupinfo->default_state != NULL) {
        state->surface = groupinfo->default_state->state.surface;
        state->prim = groupinfo->default_state->state.prim;
        state->cull = groupinfo->default_state->state.cull;
    }
    StateDCFillModel(state, MASK_STATE_PRIMITIVE | MASK_STATE_SURFACE, &model);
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

    if (tex != NULL) {
        pvr_poly_cxt_txr(&cxt, list, tex->txr_fmt, tex->width, tex->height, tex->txr,
            filter_linear ? PVR_FILTER_BILINEAR : PVR_FILTER_NONE);
        cxt.txr.env = PVR_TXRENV_MODULATEALPHA;
    } else {
        pvr_poly_cxt_col(&cxt, list);
    }
    cxt.gen.culling = PVR_CULLING_NONE; /* back faces are rejected below, from the face plane */
    if (depth_off) {
        cxt.depth.comparison = PVR_DEPTHCMP_ALWAYS;
        cxt.depth.write = PVR_DEPTHWRITE_DISABLE;
    }

    /* Group colour, following fragmain() and main() of the shaders. */
    prelit = model.prelit && group->vertex_colours != NULL;
    if (model.lighting && !prelit) {
        if (cache->scene.num_lights == 0) {
            float k = model.ka;
            r = (model.disable_texture ? model.surface_colour.v[0] : 1.0f) * k;
            g = (model.disable_texture ? model.surface_colour.v[1] : 1.0f) * k;
            b = (model.disable_texture ? model.surface_colour.v[2] : 1.0f) * k;
        } else {
            r = model.surface_colour.v[0];
            g = model.surface_colour.v[1];
            b = model.surface_colour.v[2];
        }
    } else {
        r = g = b = 1.0f;
    }
    if (model.disable_texture) { /* the "texture" of an untextured face is the surface colour */
        r *= model.surface_colour.v[0];
        g *= model.surface_colour.v[1];
        b *= model.surface_colour.v[2];
    }
    argb = PackColour(model.alpha, r, g, b);
    alpha_bits = argb & 0xff000000;

    /* Texture coordinate transform: a br_matrix23 copied into a 4x4 by
     * BrMatrix4Copy23, translation in row 2. */
    mu = model.map_transform.m[0][0];
    mv = model.map_transform.m[1][0];
    mtu = model.map_transform.m[2][0];
    nu = model.map_transform.m[0][1];
    nv = model.map_transform.m[1][1];
    mtv = model.map_transform.m[2][1];

    /* Screen mapping for the colour target (BRender: +y up, w = -z_view). */
    target = (state->valid & BR_STATE_OUTPUT) && state->output.colour != NULL ? state->output.colour : renderer->pixelmap;
    view.hw = target->pm_width * 0.5f;
    view.hh = target->pm_height * 0.5f;
    view.cx = target->pm_base_x + view.hw;
    view.cy = target->pm_base_y + view.hh;
    view.near_w = state->matrix.hither_z > 0.001f ? state->matrix.hither_z : 0.001f;
    view.fixed_z = state->surface.force_front ? DC_Z_FRONT : state->surface.force_back ? DC_Z_BACK : 0.0f;

    nplanes = 0;
    for (f = 0; f < BR_MAX_CLIP_PLANES; f++) {
        if (state->clip[f].type == BRT_PLANE) {
            planes[nplanes++] = &state->clip[f].plane;
        }
    }

    /* Worst case: every triangle is clipped into a 4-vertex strip; each user
     * plane can add one more such triangle. */
    max_bytes = sizeof(pvr_poly_hdr_t) + (size_t)group->nfaces * (1 + nplanes) * 4 * sizeof(pvr_vertex_t);
    base = DCVideoListReserve(hVideo, list, max_bytes);
    if (base == NULL) {
        return; /* list full for this frame: the group is dropped */
    }
    pvr_poly_compile((pvr_poly_hdr_t*)base, &cxt);
    out = (pvr_vertex_t*)(base + sizeof(pvr_poly_hdr_t));

    /* Back-face test in homogeneous screen space, valid for vertices behind the
     * eye too. The sign flips when the transform mirrors the model. */
    facing = Det3(cache->model.mvp.m[0][0], cache->model.mvp.m[0][1], cache->model.mvp.m[0][3],
        cache->model.mvp.m[1][0], cache->model.mvp.m[1][1], cache->model.mvp.m[1][3],
        cache->model.mvp.m[2][0], cache->model.mvp.m[2][1], cache->model.mvp.m[2][3]);

    clip = BrScratchAllocate(group->nvertices * sizeof(br_vector4));
    DCTransformVertices(&cache->model.mvp, group->vertices, group->nvertices, clip);

    for (f = 0; f < group->nfaces; f++) {
        const v11face* face = &group->faces[f];
        dc_vertex tri[3];
        int k;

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
            tri[k].argb = prelit ? (alpha_bits | (group->vertex_colours[i] & 0x00ffffff)) : argb;
        }
        out += nplanes == 0 ? EmitTriangle(out, tri, &view)
                            : EmitClippedTriangle(out, tri, planes, nplanes, &view);
    }
    BrScratchFree(clip);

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

static br_error BR_CMETHOD_DECL(br_geometry_stored_dc, render)(br_geometry_stored* self, br_renderer* renderer,
    struct br_renderer_state_stored* default_state) {
    int i;

    for (i = 0; i < self->model->ngroups; ++i) {
        dc_groupinfo groupinfo;

        groupinfo.group = self->model->groups + i;
        groupinfo.stored = (br_renderer_state_stored*)groupinfo.group->stored;
        groupinfo.default_state = default_state;
        StoredDCRenderGroup(self, renderer, &groupinfo);
    }
    renderer->frame_stats.model_count++;
    return BRE_OK;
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
    ._renderOnScreen = BR_CMETHOD_REF(br_geometry_stored_dc, render),
};
