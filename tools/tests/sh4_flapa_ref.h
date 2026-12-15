/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static int Ref_FUN_00434320(br_actor* pActor, int pArg2) {
    tUser_crush_data* user;
    tCar_crush_buffer_entry* crush_data;
    tModel_detail_vertex_data* detail_vertices;
    tCar_crush_flap_data* flap;
    br_model* model;
    br_model* parent_model;
    br_vertex* vertices;
    br_vertex* hinge_vertex;
    br_vector3 edge1;
    br_vector3 edge2;
    br_vector3 rotation_axis;
    br_vector3 hinge_axis;
    float length;
    float dot;
    int local_angle;
    tU16 min_angle;
    tU16 max_angle;
    tU16 vertex_angle;
    tU16 new_min_angle;
    tU16 new_max_angle;
    tU16 current_flap_angle;
    tU16 i;

    user = pActor->user;
    if (user != NULL
            && (crush_data = user->crush_data) != NULL
            && (flap = crush_data->flap_data) != NULL
            && flap->kev_o_flap == 0
            && flap->field_0x0 != 0
            && flap->field_0x15 != 0
            && (model = user->models[0]) != NULL
            && model->user != NULL
            && (detail_vertices = ((tUser_detail_level_model*)model->user)->field_0x4) != NULL) {
        vertices = model->vertices;
        hinge_vertex = &vertices[flap->hinge0];
        edge1.v[0] = vertices[flap->hinge1].p.v[0] - hinge_vertex->p.v[0];
        edge1.v[1] = vertices[flap->hinge1].p.v[1] - hinge_vertex->p.v[1];
        edge1.v[2] = vertices[flap->hinge1].p.v[2] - hinge_vertex->p.v[2];
        length = (float)sqrt((double)(edge1.v[0] * edge1.v[0] + edge1.v[1] * edge1.v[1] + edge1.v[2] * edge1.v[2]));
        if (length > gFLOAT_00589a5c) {
            length = (float)gDOUBLE_00589a60 / length;
            edge1.v[0] *= length;
            edge1.v[1] *= length;
            edge1.v[2] *= length;
        } else {
            edge1.v[0] = 1.f;
            edge1.v[1] = 0.f;
            edge1.v[2] = 0.f;
        }

        edge2.v[0] = vertices[flap->hinge2].p.v[0] - hinge_vertex->p.v[0];
        edge2.v[1] = vertices[flap->hinge2].p.v[1] - hinge_vertex->p.v[1];
        edge2.v[2] = vertices[flap->hinge2].p.v[2] - hinge_vertex->p.v[2];
        length = (float)sqrt((double)(edge2.v[0] * edge2.v[0] + edge2.v[1] * edge2.v[1] + edge2.v[2] * edge2.v[2]));
        if (length > gFLOAT_00589a5c) {
            length = (float)gDOUBLE_00589a60 / length;
            edge2.v[0] *= length;
            edge2.v[1] *= length;
            edge2.v[2] *= length;
        } else {
            edge2.v[0] = 1.f;
            edge2.v[1] = 0.f;
            edge2.v[2] = 0.f;
        }

        rotation_axis.v[0] = edge2.v[2] * edge1.v[1] - edge2.v[1] * edge1.v[2];
        rotation_axis.v[1] = edge2.v[0] * edge1.v[2] - edge2.v[2] * edge1.v[0];
        rotation_axis.v[2] = edge2.v[1] * edge1.v[0] - edge2.v[0] * edge1.v[1];
        length = (float)sqrt((double)(rotation_axis.v[0] * rotation_axis.v[0] + rotation_axis.v[1] * rotation_axis.v[1] + rotation_axis.v[2] * rotation_axis.v[2]));
        if (length > gFLOAT_00589a5c) {
            length = (float)gDOUBLE_00589a60 / length;
            rotation_axis.v[0] *= length;
            rotation_axis.v[1] *= length;
            rotation_axis.v[2] *= length;
        } else {
            rotation_axis.v[0] = 1.f;
            rotation_axis.v[1] = 0.f;
            rotation_axis.v[2] = 0.f;

        }

        dot = edge2.v[0] * edge1.v[0] + edge2.v[1] * edge1.v[1] + edge2.v[2] * edge1.v[2];
        hinge_axis.v[0] = edge2.v[0] - edge1.v[0] * dot;
        hinge_axis.v[1] = edge2.v[1] - edge1.v[1] * dot;
        hinge_axis.v[2] = edge2.v[2] - edge1.v[2] * dot;
        length = (float)sqrt((double)(hinge_axis.v[0] * hinge_axis.v[0] + hinge_axis.v[1] * hinge_axis.v[1] + hinge_axis.v[2] * hinge_axis.v[2]));
        if (length > gFLOAT_00589a5c) {
            length = (float)gDOUBLE_00589a60 / length;
            hinge_axis.v[0] *= length;
            hinge_axis.v[1] *= length;
            hinge_axis.v[2] *= length;
        } else {
            hinge_axis.v[0] = 1.f;
            hinge_axis.v[1] = 0.f;
            hinge_axis.v[2] = 0.f;
        }

        parent_model = ((tUser_crush_data*)pActor->parent->user)->models[0];
        DrMatrix34ApplyLPInverse(&edge2, &parent_model->vertices[flap->field_0x12].p, &pActor->t.t.mat);
        edge2.v[0] = edge2.v[0] - hinge_vertex->p.v[0];
        edge2.v[1] = edge2.v[1] - hinge_vertex->p.v[1];
        edge2.v[2] = edge2.v[2] - hinge_vertex->p.v[2];
        dot = edge2.v[0] * hinge_axis.v[0] + edge2.v[1] * hinge_axis.v[1] + edge2.v[2] * hinge_axis.v[2];
        if (dot == gCrushZero) {
            local_angle = 0;
        } else {
            local_angle = (int)(atan2((double)(edge2.v[0] * rotation_axis.v[0] + edge2.v[1] * rotation_axis.v[1] + edge2.v[2] * rotation_axis.v[2]), (double)dot) * gDOUBLE_00589ad0);
        }

        max_angle = 0x3ffc;
        min_angle = -0x3ffc;
        for (i = 0; i < model->nvertices; i++) {
            if ((detail_vertices[i].flags & 2) != 0) {
                edge2.v[0] = vertices[i].p.v[0] - hinge_vertex->p.v[0];
                edge2.v[1] = vertices[i].p.v[1] - hinge_vertex->p.v[1];
                edge2.v[2] = vertices[i].p.v[2] - hinge_vertex->p.v[2];
                dot = edge2.v[0] * hinge_axis.v[0] + edge2.v[1] * hinge_axis.v[1] + edge2.v[2] * hinge_axis.v[2];
                if (dot != gCrushZero) {
                    vertex_angle = (int)(atan2((double)(edge2.v[0] * rotation_axis.v[0] + edge2.v[1] * rotation_axis.v[1] + edge2.v[2] * rotation_axis.v[2]), (double)dot) * gDOUBLE_00589ad0);
                    if ((tU16)(vertex_angle - min_angle) < 0x7ff8) {
                        min_angle = vertex_angle;
                    }
                    if ((tU16)(max_angle - vertex_angle) < 0x7ff8) {
                        max_angle = vertex_angle;
                    }
                }
            }
        }

        current_flap_angle = flap->field_0x4;
        new_min_angle = local_angle + current_flap_angle - max_angle;
        new_max_angle = local_angle + current_flap_angle - min_angle + 0x3ffc;
        flap->field_0x2 = (tU16)new_min_angle;
        flap->field_0x6 = (tU16)new_max_angle;
        flap->field_0x8 = (tU16)(new_max_angle - new_min_angle);
        if ((tU16)(current_flap_angle - new_min_angle) > (tU16)(new_max_angle - new_min_angle)) {
            if ((tU16)(current_flap_angle - new_max_angle) < 0x7ff8) {
                PipeSingleFlap((uintptr_t)pActor, (tU16)(new_max_angle - current_flap_angle));
                flap->field_0x4 = flap->field_0x6;
            } else {
                PipeSingleFlap((uintptr_t)pActor, (tU16)(new_min_angle - current_flap_angle));
                flap->field_0x4 = flap->field_0x2;
            }
        }
        BrMatrix34Translate(&pActor->t.t.mat,
            -hinge_vertex->p.v[0], -hinge_vertex->p.v[1], -hinge_vertex->p.v[2]);
        BrMatrix34PostRotate(&pActor->t.t.mat, flap->field_0x4, &edge1);
        parent_model = ((tUser_crush_data*)pActor->parent->user)->models[0];
        BrMatrix34PostTranslate(&pActor->t.t.mat,
            parent_model->vertices[flap->field_0xc].p.v[0],
            parent_model->vertices[flap->field_0xc].p.v[1],
            parent_model->vertices[flap->field_0xc].p.v[2]);
    }
    return 0;
}
