/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static int Ref_FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision) {
    br_vector3 object_center;
    tFace_ref* faces;
    int face_count;
    int edge_index;

    (void)pMax_collisions;
    (void)pScratch;
    if (pShape->common.type == kCollisionShapeType_Sphere) {
        return pCollision_count;
    }

    faces = &gFace_list__car[pObject->box_face_start];
    face_count = pObject->box_face_end - pObject->box_face_start;
    BrMatrix34ApplyP(&object_center, &pObject->cmpos, &pObject->transform_matrix);
    for (edge_index = 0; edge_index < pShape_data->edge_count; edge_index++) {
        tPolyhedron_edge_indexes* edge;
        br_vector3* edge_start;
        br_vector3* edge_end;
        br_vector3 forward;
        br_vector3 reverse;
        br_vector3 forward_normal;
        br_vector3 reverse_normal;
        br_vector3 forward_hit;
        br_vector3 reverse_hit;
        br_vector3* hit;
        br_vector3* normal;
        br_vector3 relative_hit;
        br_vector3 object_local_hit;
        br_vector3 world_hit;
        br_vector3 world_normal;
        br_scalar forward_t;
        br_scalar reverse_t;
        br_scalar center_distance;
        br_scalar forward_dot;
        br_scalar reverse_dot;
        br_scalar dx;
        br_scalar dy;
        br_scalar dz;
        br_scalar length;
        tFace_ref* forward_face;
        tFace_ref* reverse_face;
        tFace_ref* hit_face;

        edge = &pShape_data->edges[edge_index];
        edge_start = &pShape_data->points[edge->index1];
        edge_end = &pShape_data->points[edge->index2];
        forward.v[0] = edge_end->v[0] - edge_start->v[0];
        forward.v[1] = edge_end->v[1] - edge_start->v[1];
        forward.v[2] = edge_end->v[2] - edge_start->v[2];
        forward_face = RayCastThruFaceList(edge_start, &forward, &forward_normal, &forward_t, &forward_hit, faces, face_count);
        reverse.v[0] = edge_start->v[0] - edge_end->v[0];
        reverse.v[1] = edge_start->v[1] - edge_end->v[1];
        reverse.v[2] = edge_start->v[2] - edge_end->v[2];
        if (forward_face == NULL) {
            reverse_face = RayCastThruFaceList(edge_end, &reverse, &forward_normal, &forward_t, &forward_hit, faces, face_count);
            if (reverse_face == NULL) {
                continue;
            }
            hit = &forward_hit;
            normal = &forward_normal;
            hit_face = reverse_face;
            dx = object_center.v[0] - hit->v[0];
            dy = object_center.v[1] - hit->v[1];
            dz = object_center.v[2] - hit->v[2];
            length = (br_scalar)sqrt(dx * dx + dy * dy + dz * dz);
            if (gFLOAT_005899a8 < length) {
                length = (br_scalar)(gDouble_005899b0 / length);
                dx *= length;
                dy *= length;
                dz *= length;
            } else {
                dx = gFLOAT_0058996c;
                dy = gFLOAT_00589978;
                dz = gFLOAT_00589978;
            }
            if (gFLOAT_005899b8 <= dz * normal->v[2] + dy * normal->v[1] + dx * normal->v[0]) {
                pShape_data->point_flags[edge->index1] = 1;
            } else {
                continue;
            }
        } else {
            dx = object_center.v[0] - forward_hit.v[0];
            dy = object_center.v[1] - forward_hit.v[1];
            dz = object_center.v[2] - forward_hit.v[2];
            length = (br_scalar)sqrt(dx * dx + dy * dy + dz * dz);
            if (gFLOAT_005899a8 < length) {
                length = (br_scalar)(gDouble_005899b0 / length);
                dx *= length;
                dy *= length;
                dz *= length;
            } else {
                dx = gFLOAT_0058996c;
                dy = gFLOAT_00589978;
                dz = gFLOAT_00589978;
            }
            forward_dot = dz * forward_normal.v[2] + dy * forward_normal.v[1] + dx * forward_normal.v[0];
            reverse_face = RayCastThruFaceList(edge_end, &reverse, &reverse_normal, &reverse_t, &reverse_hit, faces, face_count);
            if (reverse_face == NULL) {
                if (gFLOAT_005899b8 < forward_dot) {
                    pShape_data->point_flags[edge->index2] = 1;
                    hit = &forward_hit;
                    normal = &forward_normal;
                    hit_face = forward_face;
                } else {
                    continue;
                }
            } else {
                dx = object_center.v[0] - reverse_hit.v[0];
                dy = object_center.v[1] - reverse_hit.v[1];
                dz = object_center.v[2] - reverse_hit.v[2];
                length = (br_scalar)sqrt(dx * dx + dy * dy + dz * dz);
                if (gFLOAT_005899a8 < length) {
                    length = (br_scalar)(gDouble_005899b0 / length);
                    dx *= length;
                    dy *= length;
                    dz *= length;
                } else {
                    dx = gFLOAT_0058996c;
                    dy = gFLOAT_00589978;
                    dz = gFLOAT_00589978;
                }
                reverse_dot = dz * reverse_normal.v[2] + dy * reverse_normal.v[1] + dx * reverse_normal.v[0];
                if (gFLOAT_005899bc <= forward_dot || gFLOAT_005899bc <= reverse_dot) {
                    if (reverse_dot <= forward_dot) {
                        pShape_data->point_flags[edge->index2] = 1;
                        hit = &forward_hit;
                        normal = &forward_normal;
                        hit_face = forward_face;
                    } else {
                        pShape_data->point_flags[edge->index1] = 1;
                        hit = &reverse_hit;
                        normal = &reverse_normal;
                        hit_face = reverse_face;
                    }
                } else {
                    continue;
                }
            }
        }

        relative_hit.v[0] = hit->v[0] - pObject->transform_matrix.m[3][0];
        relative_hit.v[1] = hit->v[1] - pObject->transform_matrix.m[3][1];
        relative_hit.v[2] = hit->v[2] - pObject->transform_matrix.m[3][2];
        BrMatrix34TApplyV(&object_local_hit, &relative_hit, &pObject->transform_matrix);
        BrMatrix34ApplyP(&world_hit, &object_local_hit, (br_matrix34*)((tU8*)pObject->actor + 0x2c));
        center_distance = (hit->v[0] - world_hit.v[0]) * normal->v[0]
            + (hit->v[1] - world_hit.v[1]) * normal->v[1]
            + (hit->v[2] - world_hit.v[2]) * normal->v[2];
        if (gFLOAT_00589978 < center_distance) {
            BrMatrix34TApplyV(&world_normal, normal, &pObject->actor->t.t.mat);
            pCollision_count = FUN_00422fe0((float*)pCollision_slot, (float*)&object_local_hit, gFLOAT_00589978,
                    (float*)&world_normal, *(undefined4*)&center_distance, pCollision_count, pObject, 1, hit_face, NULL);
        }
        *pHas_collision = 1;
    }
    return pCollision_count;
}
