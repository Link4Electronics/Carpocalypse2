#include "modrend.h"

#include "dbsetup.h"

// GLOBAL: CARMA2_HW 0x00665090
render_style_cbfn RenderStyleCalls[] = {
    renderFaces,                /* BR_RSTYLE_DEFAULT			*/
    nullRender,                 /* BR_RSTYLE_NONE				*/
    renderPoints,               /* BR_RSTYLE_POINTS				*/
    renderEdges,                /* BR_RSTYLE_EDGES				*/
    renderFaces,                /* BR_RSTYLE_FACES				*/
    boundingBoxRenderPoints,    /* BR_RSTYLE_BOUNDING_POINTS	*/
    boundingBoxRenderEdges,     /* BR_RSTYLE_BOUNDING_EDGES		*/
    boundingBoxRenderFaces,     /* BR_RSTYLE_BOUNDING_FACES		*/
};

// GLOBAL: CARMA2_HW 0x00664e98
#ifdef __DREAMCAST__
v11face bounds_faces[] = {
    { { 5, 6, 7 }, { 32766, 0, 0 }, 1.0f },
    { { 5, 4, 6 }, { 32766, 0, 0 }, 1.0f },
    { { 7, 6, 2 }, { 0, 32766, 0 }, 1.0f },
    { { 7, 2, 3 }, { 0, 32766, 0 }, 1.0f },
    { { 1, 5, 7 }, { 0, 0, 32766 }, 1.0f },
    { { 1, 7, 3 }, { 0, 0, 32766 }, 1.0f },
    { { 3, 0, 1 }, { -32766, 0, 0 }, 1.0f },
    { { 3, 2, 0 }, { -32766, 0, 0 }, 1.0f },
    { { 1, 0, 4 }, { 0, -32766, 0 }, 1.0f },
    { { 1, 4, 5 }, { 0, -32766, 0 }, 1.0f },
    { { 0, 6, 4 }, { 0, 0, -32766 }, 1.0f },
    { { 0, 2, 6 }, { 0, 0, -32766 }, 1.0f },
};
#else
v11face bounds_faces[] = {
    { { 5, 6, 7 }, { 0, 13, 14 }, { { 1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 5, 4, 6 }, { 3, 4, 0 }, { { 1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 7, 6, 2 }, { 13, 6, 0 }, { { 0.0f, 1.0f, 0.0f, 1.0f } } },
    { { 7, 2, 3 }, { 0, 5, 16 }, { { 0.0f, 1.0f, 0.0f, 1.0f } } },
    { { 1, 5, 7 }, { 11, 14, 0 }, { { 0.0f, 0.0f, 1.0f, 1.0f } } },
    { { 1, 7, 3 }, { 0, 16, 12 }, { { 0.0f, 0.0f, 1.0f, 1.0f } } },
    { { 3, 0, 1 }, { 0, 8, 12 }, { { -1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 3, 2, 0 }, { 5, 1, 0 }, { { -1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 1, 0, 4 }, { 8, 9, 0 }, { { 0.0f, -1.0f, 0.0f, 1.0f } } },
    { { 1, 4, 5 }, { 0, 3, 11 }, { { 0.0f, -1.0f, 0.0f, 1.0f } } },
    { { 0, 6, 4 }, { 0, 4, 9 }, { { 0.0f, 0.0f, -1.0f, 1.0f } } },
    { { 0, 2, 6 }, { 1, 6, 0 }, { { 0.0f, 0.0f, -1.0f, 1.0f } } },
};
#endif

// GLOBAL: CARMA2_HW 0x006ad4f0
br_colour bounds_colours[12] = { 0 };

// GLOBAL: CARMA2_HW 0x00664d98
fmt_vertex bounds_vertices[] = {
#ifdef __DREAMCAST__
    { { { -1.0f, -1.0f, -1.0f } }, { { 0.0f, 0.0f } } },
    { { { -1.0f, -1.0f, 1.0f } }, { { 0.0f, 0.0f } } },
    { { { -1.0f, 1.0f, -1.0f } }, { { 0.0f, 1.0f } } },
    { { { -1.0f, 1.0f, 1.0f } }, { { 0.0f, 1.0f } } },
    { { { 1.0f, -1.0f, -1.0f } }, { { 1.0f, 0.0f } } },
    { { { 1.0f, -1.0f, 1.0f } }, { { 1.0f, 0.0f } } },
    { { { 1.0f, 1.0f, -1.0f } }, { { 1.0f, 1.0f } } },
    { { { 1.0f, 1.0f, 1.0f } }, { { 1.0f, 1.0f } } },
#else
    { { { -1.0f, -1.0f, -1.0f } }, { { 0.0f, 0.0f } }, { { -0.666f, -0.333f, -0.666f } } },
    { { { -1.0f, -1.0f, 1.0f } }, { { 0.0f, 0.0f } }, { { -0.333f, -0.666f, 0.666f } } },
    { { { -1.0f, 1.0f, -1.0f } }, { { 0.0f, 1.0f } }, { { -0.408f, 0.816f, -0.408f } } },
    { { { -1.0f, 1.0f, 1.0f } }, { { 0.0f, 1.0f } }, { { -0.816f, 0.408f, 0.408f } } },
    { { { 1.0f, -1.0f, -1.0f } }, { { 1.0f, 0.0f } }, { { 0.408f, -0.816f, -0.408f } } },
    { { { 1.0f, -1.0f, 1.0f } }, { { 1.0f, 0.0f } }, { { 0.816f, -0.408f, 0.408f } } },
    { { { 1.0f, 1.0f, -1.0f } }, { { 1.0f, 1.0f } }, { { 0.666f, 0.333f, -0.666f } } },
    { { { 1.0f, 1.0f, 1.0f } }, { { 1.0f, 1.0f } }, { { 0.333f, 0.666f, 0.666f } } },
#endif
};

// GLOBAL: CARMA2_HW 0x00664fe8
v11group bounds_face_groups[] = {
    { NULL, bounds_faces, {(void*)bounds_colours}, NULL, bounds_vertices, bounds_colours, NULL, BR_ASIZE(bounds_faces), BR_ASIZE(bounds_vertices), 18 },
};

// GLOBAL: CARMA2_HW 0x00665010
v11model bounds_prepared = {
    0, 0, BR_ASIZE(bounds_face_groups), { { 0 } }, bounds_face_groups,
};


// GLOBAL: CARMA2_HW 0x00665030
br_model bounds_model = {
    0,
    "Bounds",
    NULL,
    NULL,
    0,
    0,
    { { 0.f, 0.f, 0.f } },
    0,
    NULL,
    NULL,
    0,
    0.f,
    { { { 0.f, 0.f, 0.f } }, { { 0.f, 0.f, 0.f } } },
    &bounds_prepared,
    NULL,
    0,
    NULL,
};

// FUNCTION: CARMA2_HW 0x00525fc0
void C2_HOOK_STDCALL renderFaces(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {
    // br_geometry_stored* stored_geometry;
    // br_geometry_v1_model* v1_model;

    if (model->stored != NULL) {
        // stored_geometry = (br_geometry_stored*)model->stored;
#ifndef CARPOCALYPSE2_MATCHING
        /* Port (from the Vita/hardware port): BRender 1.4's stored-geometry
         * render call takes the actor material's stored state as the default
         * state for groups without their own. The 1.2 call passes only two
         * arguments, so the hardware drivers (glrend/sdl3gpurend) received a
         * garbage default state and drew every group untextured. */
        {
            typedef br_error C2_HOOK_CDECL stored_render_fn(br_geometry_stored*, br_renderer*, void*);
            br_geometry_stored* gs = (br_geometry_stored*)model->stored;
            stored_render_fn* fn = (stored_render_fn*)(on_screen == BRT_ACCEPT
                    ? (void*)gs->dispatch->_renderOnScreen
                    : (void*)gs->dispatch->_render);
            fn(gs, v1db.renderer, material != NULL ? material->stored : NULL);
        }
#else
        if (on_screen == BRT_ACCEPT) {
            ((br_geometry_stored*)model->stored)->dispatch->_renderOnScreen((br_geometry_stored*)model->stored, v1db.renderer);
        } else {
            ((br_geometry_stored*)model->stored)->dispatch->_render((br_geometry_stored*)model->stored, v1db.renderer);
        }
#endif
    } else if (model->prepared != NULL) {
        // v1_model = (br_geometry_v1_model*)v1db.format_model;
        if (on_screen == BRT_ACCEPT) {
            ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderOnScreenF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_TRIANGLE);
        } else {
            ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_TRIANGLE);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00526040
void C2_HOOK_STDCALL renderEdges(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    if (on_screen == BRT_ACCEPT) {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderOnScreenF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_LINE);
    } else {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_LINE);
    }
}

// FUNCTION: CARMA2_HW 0x00526090
void C2_HOOK_STDCALL renderPoints(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {
    if (on_screen == BRT_ACCEPT) {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderOnScreenF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_POINT);
    } else {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_POINT);
    }
}

// FUNCTION: CARMA2_HW 0x005260e0
void C2_HOOK_STDCALL nullRender(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

}

// FUNCTION: CARMA2_HW 0x00526150
C2_NAKED br_model* C2_HOOK_STDCALL makeMeshFromBounds(br_bounds* b) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;

    // 1. Modify vertex points
    bounds_vertices[0].p.v[0] = b->min.v[0];
    bounds_vertices[0].p.v[1] = b->min.v[1];
    bounds_vertices[0].p.v[2] = b->min.v[2];

    bounds_vertices[1].p.v[0] = b->min.v[0];
    bounds_vertices[1].p.v[1] = b->min.v[1];
    bounds_vertices[1].p.v[2] = b->max.v[2];

    bounds_vertices[2].p.v[0] = b->min.v[0];
    bounds_vertices[2].p.v[1] = b->max.v[1];
    bounds_vertices[2].p.v[2] = b->min.v[2];

    bounds_vertices[3].p.v[0] = b->min.v[0];
    bounds_vertices[3].p.v[1] = b->max.v[1];
    bounds_vertices[3].p.v[2] = b->max.v[2];

    bounds_vertices[4].p.v[0] = b->max.v[0];
    bounds_vertices[4].p.v[1] = b->min.v[1];
    bounds_vertices[4].p.v[2] = b->min.v[2];

    bounds_vertices[5].p.v[0] = b->max.v[0];
    bounds_vertices[5].p.v[1] = b->min.v[1];
    bounds_vertices[5].p.v[2] = b->max.v[2];

    bounds_vertices[6].p.v[0] = b->max.v[0];
    bounds_vertices[6].p.v[1] = b->max.v[1];
    bounds_vertices[6].p.v[2] = b->min.v[2];

    bounds_vertices[7].p.v[0] = b->max.v[0];
    bounds_vertices[7].p.v[1] = b->max.v[1];
    bounds_vertices[7].p.v[2] = b->max.v[2];

    // 2. Modify d in the face equation (a*x+b*y+c*y+d=0)
    for (i = 0; i < BR_ASIZE(bounds_faces) / 4; i++) {
#ifdef __DREAMCAST__
        bounds_faces[2 * i + 0].d = b->min.v[i];
        bounds_faces[2 * i + 1].d = b->min.v[i];
        bounds_faces[2 * i + 6].d = b->max.v[i];
        bounds_faces[2 * i + 7].d = b->max.v[i];
#else
        bounds_faces[2 * i + 0].eqn.v[3] = b->min.v[i];
        bounds_faces[2 * i + 1].eqn.v[3] = b->min.v[i];
        bounds_faces[2 * i + 6].eqn.v[3] = b->max.v[i];
        bounds_faces[2 * i + 7].eqn.v[3] = b->max.v[i];
#endif
    }

    // 3. Copy bounds
    bounds_model.bounds = *b;

    return &bounds_model;
#else
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            push edi
            mov eax, dword ptr [esi]
            mov dword ptr [bounds_vertices], eax
            fld dword ptr [esi + 4]
            fstp dword ptr [bounds_vertices+0x4]
            fld dword ptr [esi + 8]
            fstp dword ptr [bounds_vertices+0x8]
            mov ecx, dword ptr [esi]
            mov dword ptr [bounds_vertices+0x20], ecx
            mov ecx, esi
            fld dword ptr [esi + 4]
            fstp dword ptr [bounds_vertices+0x24]
            fld dword ptr [esi + 0x14]
            fstp dword ptr [bounds_vertices+0x28]
            mov edx, dword ptr [esi]
            mov dword ptr [bounds_vertices+0x40], edx
            fld dword ptr [esi + 0x10]
            fstp dword ptr [bounds_vertices+0x44]
            fld dword ptr [esi + 8]
            fstp dword ptr [bounds_vertices+0x48]
            mov eax, dword ptr [esi]
            mov dword ptr [bounds_vertices+0x60], eax
            mov eax, offset bounds_faces+0x18
            fld dword ptr [esi + 0x10]
            fstp dword ptr [bounds_vertices+0x64]
            fld dword ptr [esi + 0x14]
            fstp dword ptr [bounds_vertices+0x68]
            fld dword ptr [esi + 0xc]
            fstp dword ptr [bounds_vertices+0x80]
            fld dword ptr [esi + 4]
            fstp dword ptr [bounds_vertices+0x84]
            fld dword ptr [esi + 8]
            fstp dword ptr [bounds_vertices+0x88]
            fld dword ptr [esi + 0xc]
            fstp dword ptr [bounds_vertices+0xa0]
            fld dword ptr [esi + 4]
            fstp dword ptr [bounds_vertices+0xa4]
            fld dword ptr [esi + 0x14]
            fstp dword ptr [bounds_vertices+0xa8]
            fld dword ptr [esi + 0xc]
            fstp dword ptr [bounds_vertices+0xc0]
            fld dword ptr [esi + 0x10]
            fstp dword ptr [bounds_vertices+0xc4]
            fld dword ptr [esi + 8]
            fstp dword ptr [bounds_vertices+0xc8]
            fld dword ptr [esi + 0xc]
            fstp dword ptr [bounds_vertices+0xe0]
            fld dword ptr [esi + 0x10]
            fstp dword ptr [bounds_vertices+0xe4]
            fld dword ptr [esi + 0x14]
            fstp dword ptr [bounds_vertices+0xe8]
    L0052622f:
            fld dword ptr [ecx + 0xc]
            add ecx, 4
            fst dword ptr [eax + 0x1c]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx - 4]
            fchs
            fst dword ptr [eax + 0xc4]
            fstp dword ptr [eax + 0xa8]
            add eax, 0x38
            cmp eax, offset bounds_faces+0xc0
            jl L0052622f
            mov ecx, 6
            mov edi, offset bounds_model+0x34
            rep movsd
            pop edi
            mov eax, offset bounds_model
            pop esi
            ret 4
    }
#endif
}

// FUNCTION: CARMA2_HW 0x005260f0
void C2_HOOK_STDCALL boundingBoxRenderPoints(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    renderPoints(actor, makeMeshFromBounds(&model->bounds), material, render_data, style, on_screen);
}

// FUNCTION: CARMA2_HW 0x00526270
void C2_HOOK_STDCALL boundingBoxRenderEdges(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    renderEdges(actor, makeMeshFromBounds(&model->bounds), material, render_data, style, on_screen);
}

// FUNCTION: CARMA2_HW 0x005262d0
void C2_HOOK_STDCALL boundingBoxRenderFaces(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    renderFaces(actor, makeMeshFromBounds(&model->bounds), material, render_data, style, on_screen);
}
