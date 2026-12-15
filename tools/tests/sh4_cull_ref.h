/* generated from gstored.c and onscreen.c */
typedef struct dc_projection {
    float near_w, hw, mhh, cx, cy; /* mhh: minus half the height, screen y grows down */
    float mu, mv, mtu, nu, nv, mtv;
    float fixed_z; /* > 0: depth forced for the whole group */
    br_uint_32 argb;
    float x0, x1, y0, y1; /* the target's rectangle, for the outcodes */
    float min_invw;       /* 1 / far distance; 0: none */
} dc_projection;

void RefProject(pvr_vertex_t* out, const br_vector4* clip, const fmt_vertex* src, int n,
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

void RefEmit(dc_run* run) {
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
#define MAKE_EQN(sign, row)                                                     \
    {                                                                           \
        eqn.v[X] = model_to_screen->m[0][3] sign model_to_screen->m[0][row];    \
        eqn.v[Y] = model_to_screen->m[1][3] sign model_to_screen->m[1][row];    \
        eqn.v[Z] = model_to_screen->m[2][3] sign model_to_screen->m[2][row];    \
        eqn.v[W] = -(model_to_screen->m[3][3] sign model_to_screen->m[3][row]); \
    }

#define TEST_NOT_IN                                                                          \
    (BR_MAC3(eqn.v[X], ((eqn.v[X] > 0) ? (bounds->min.v[X]) : (bounds->max.v[X])), eqn.v[Y], \
             ((eqn.v[Y] > 0) ? (bounds->min.v[Y]) : (bounds->max.v[Y])), eqn.v[Z],           \
             ((eqn.v[Z] > 0) ? (bounds->min.v[Z]) : (bounds->max.v[Z]))) < eqn.v[W])

#define TEST_OUT                                                                             \
    (BR_MAC3(eqn.v[X], ((eqn.v[X] > 0) ? (bounds->max.v[X]) : (bounds->min.v[X])), eqn.v[Y], \
             ((eqn.v[Y] > 0) ? (bounds->max.v[Y]) : (bounds->min.v[Y])), eqn.v[Z],           \
             ((eqn.v[Z] > 0) ? (bounds->max.v[Z]) : (bounds->min.v[Z]))) < eqn.v[W])

int RefFrustum(const br_matrix4* model_to_screen, const br_bounds3_f* bounds) {
    int accept = 1;
    br_vector4 eqn;
    int k;

    for (k = 0; k < 6; k++) {
        if (k & 1) {
            MAKE_EQN(-, k >> 1);
        } else {
            MAKE_EQN(+, k >> 1);
        }
        if (TEST_OUT)
            return 0;
        if (accept && TEST_NOT_IN)
            accept = 0;
    }
    if (gDCSizeCull > 0.0f) { /* too small on screen to be seen */
        float s[3], d[3], w, limit, ex, ey;

        for (k = 0; k < 3; k++) {
            s[k] = bounds->min.v[k] + bounds->max.v[k];
            d[k] = bounds->max.v[k] - bounds->min.v[k];
        }
        w = model_to_screen->m[3][3] + model_to_screen->m[3][3];
        for (k = 0; k < 3; k++) {
            w += model_to_screen->m[k][3] * s[k];
        }
        if (w > 0.0f) {
            limit = w * gDCSizeCull;
            ex = __builtin_fabsf(model_to_screen->m[0][0]) * d[0];
            ey = __builtin_fabsf(model_to_screen->m[0][1]) * d[0];
            for (k = 1; k < 3; k++) {
                ex += __builtin_fabsf(model_to_screen->m[k][0]) * d[k];
                ey += __builtin_fabsf(model_to_screen->m[k][1]) * d[k];
            }
            if (limit > ex * 320.0f && limit > ey * 240.0f) {
                return 0;
            }
        }
    }
    return accept ? 2 : 1;
}
