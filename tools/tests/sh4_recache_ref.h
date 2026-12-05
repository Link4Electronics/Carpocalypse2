/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static tPed_face_cache_0x34* Ref_RecacheAndSetFace(tPedestrian* pPed, int* pArg2, int* pArg3, br_vector3* pArg4, int pArg5, tU32 pTime) {
    br_matrix34* mat;
    tPed_cache_006944c0* cache_slot;
    tPed_face_cache_0x34* face_cache;
    tFace_ref* face;
    br_vector3* pos;
    float f3;
    float f4;
    float f5;
    float f6;
    float f7;
    float f8;
    int inside;

    *pArg2 = 0;
    *pArg3 = 0;
    mat = GetCharacterMatrixPtr(pPed->character);
    pos = (br_vector3*)mat->m[3];
    cache_slot = pPed->field_0x0c;
    face_cache = cache_slot->field_0xb0;

    if (pArg5 != 0 || face_cache == NULL
            || gPed_face_cache_margin < pos->v[0] - face_cache->bounds.max.v[0]
            || gPed_face_cache_margin < pos->v[1] - face_cache->bounds.max.v[1]
            || gPed_face_cache_margin < pos->v[2] - face_cache->bounds.max.v[2]
            || gPed_face_cache_margin < face_cache->bounds.min.v[0] - pos->v[0]
            || gPed_face_cache_margin < face_cache->bounds.min.v[1] - pos->v[1]
            || gPed_face_cache_margin < face_cache->bounds.min.v[2] - pos->v[2]) {
        CachePedestrianFaces(pPed, pArg4, pTime);
        face_cache = cache_slot->field_0xb0;
        *pArg2 = face_cache != NULL;
        *pArg3 = 1;
    } else {
        face = face_cache->field_0x30;
        inside = 1;
        if (face != NULL) {
            f6 = face->v[1].v[0] - face->v[0].v[0];
            f3 = face->v[1].v[2] - face->v[0].v[2];
            f8 = face->v[2].v[2] - face->v[0].v[2];
            f7 = face->v[2].v[0] - face->v[0].v[0];
            f4 = pos->v[2] - face->v[0].v[2];
            f5 = pos->v[0] - face->v[0].v[0];
            if (gConst_replay_rate_zero <= (f6 * f8 - f3 * f7) * (f6 * f4 - f3 * f5)
                    && gConst_replay_rate_zero <= (f7 * f3 - f8 * f6) * (f7 * f4 - f8 * f5)) {
                f3 = face->v[2].v[0] - face->v[1].v[0];
                f4 = face->v[2].v[2] - face->v[1].v[2];
                inside = ((face->v[0].v[2] - face->v[1].v[2]) * f3
                        - (face->v[0].v[0] - face->v[1].v[0]) * f4)
                        * ((pos->v[2] - face->v[1].v[2]) * f3
                        - (pos->v[0] - face->v[1].v[0]) * f4) < gConst_replay_rate_zero;
            }
        }
        if (inside) {
            if (pPed->field_0x0c != NULL) {
                mat = GetCharacterMatrixPtr(pPed->character);
                face_cache->field_0x30 = CastRayDownThruFaces((br_vector3*)mat->m[3], face_cache->field_0x0,
                        face_cache->field_0x4, GetClearanceFromCharacterInstance(pPed->character, 0), pArg4);
            }
            *pArg2 = 1;
            face = face_cache->field_0x30;
            if (face == NULL
                    || face->normal.v[0] * cache_slot->field_0x00.v[0]
                        + cache_slot->field_0x00.v[2] * face->normal.v[2]
                        + cache_slot->field_0x00.v[1] * face->normal.v[1] < gPed_face_normal_threshold) {
                *pArg3 = 1;
            }
        }
    }
    return face_cache;
}
