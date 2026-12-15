/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_FUN_0045d920(br_scalar* pStart, br_scalar* pEnd, br_scalar* pEdge_start, br_scalar* pEdge_end, br_scalar* pSphere, br_scalar* pCollision_pos, br_scalar* pNormal, br_scalar* pT, tU32 pStart_flags, tU32 pEnd_flags) {
    volatile br_vector3 ray_delta;
    volatile br_vector3 edge_delta;
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    volatile float local_3c;
    volatile float local_38;
    volatile float local_34;
    volatile float local_30;
    volatile float local_2c;
    volatile float local_28;
    volatile float local_24;
    volatile float local_20;
    volatile float local_1c;
    volatile float local_c;
    volatile float local_8;
    volatile float local_4;

    *pT = 100.0f;
    ray_delta.v[0] = pEnd[0] - pStart[0];
    ray_delta.v[1] = pEnd[1] - pStart[1];
    edge_delta.v[0] = pEdge_end[0] - pEdge_start[0];
    edge_delta.v[1] = pEdge_end[1] - pEdge_start[1];
    ray_delta.v[2] = pEnd[2] - pStart[2];
    edge_delta.v[2] = pEdge_end[2] - pEdge_start[2];
    fVar1 = ray_delta.v[2] * ray_delta.v[2] + ray_delta.v[1] * ray_delta.v[1] + ray_delta.v[0] * ray_delta.v[0];
    local_4 = (edge_delta.v[2] * ray_delta.v[2] + edge_delta.v[1] * ray_delta.v[1] + edge_delta.v[0] * ray_delta.v[0]) / fVar1;
    local_c = ray_delta.v[0] * local_4;
    local_3c = edge_delta.v[0] - local_c;
    local_8 = ray_delta.v[1] * local_4;
    local_38 = edge_delta.v[1] - local_8;
    local_4 = ray_delta.v[2] * local_4;
    local_24 = pStart[0] - pEdge_start[0];
    local_34 = edge_delta.v[2] - local_4;
    local_20 = pStart[1] - pEdge_start[1];
    local_1c = pStart[2] - pEdge_start[2];
    fVar3 = local_34 * local_34 + local_38 * local_38 + local_3c * local_3c;
    fVar2 = -((local_1c * ray_delta.v[2] + local_20 * ray_delta.v[1] + local_24 * ray_delta.v[0]) / fVar1);
    local_30 = ray_delta.v[0] * fVar2 + local_24;
    local_2c = ray_delta.v[1] * fVar2 + local_20;
    local_28 = ray_delta.v[2] * fVar2 + local_1c;
    if (fVar3 < (float)gDouble_00589fd8) {
        StationarySphereEdgeCollide((const br_vector3*)pStart, (const br_vector3*)pEnd, (br_vector3*)&ray_delta, fVar1, (const br_vector3*)pEdge_end, (const tCollision_shape_sphere_data*)pSphere, (br_vector3*)pCollision_pos, (br_vector3*)pNormal, pT);
        return;
    }
    fVar2 = (local_28 * local_34 + local_2c * local_38 + local_30 * local_3c) / fVar3;
    local_3c = local_3c * fVar2;
    local_38 = local_38 * fVar2;
    fVar4 = (local_28 * local_28 + local_2c * local_2c + local_30 * local_30)
        - (local_34 * fVar2 * local_34 * fVar2 + local_38 * local_38 + local_3c * local_3c);
    if (pSphere[4] - pSphere[0] * gFLOAT_00589ff4 * gFLOAT_00589ff8 < fVar4) {
        return;
    }
    if (fVar4 <= pSphere[4]) {
        fVar2 = fVar2 - sqrtf((pSphere[4] - fVar4) / fVar3);
        local_c = (local_c * fVar2 + local_30) - local_24;
        local_8 = (local_8 * fVar2 + local_2c) - local_20;
        local_4 = (local_4 * fVar2 + local_28) - local_1c;
        fVar3 = (local_4 * ray_delta.v[2] + local_8 * ray_delta.v[1] + local_c * ray_delta.v[0]) / fVar1;
        if (gUNK_00589fac <= fVar3) {
            if (fVar3 <= gUNK_00589fb0) {
                if (gUNK_00589fac <= fVar2 && fVar2 <= gUNK_00589fb0) {
                    pCollision_pos[0] = pStart[0] + local_c;
                    pCollision_pos[1] = local_8 + pStart[1];
                    fVar1 = pStart[2];
                    pCollision_pos[2] = local_4 + fVar1;
                    fVar5 = pCollision_pos[0] - (pEdge_start[0] + (pEdge_end[0] - pEdge_start[0]) * fVar2);
                    fVar3 = pCollision_pos[1] - ((pEdge_end[1] - pEdge_start[1]) * fVar2 + pEdge_start[1]);
                    fVar4 = (local_4 + fVar1) - ((pEdge_end[2] - pEdge_start[2]) * fVar2 + pEdge_start[2]);
                    fVar1 = sqrtf(fVar4 * fVar4 + fVar3 * fVar3 + fVar5 * fVar5);
                    if (gUNK_00589fc4 < fVar1) {
                        fVar1 = (float)(gDouble_00589fe8 / fVar1);
                        pNormal[0] = fVar1 * fVar5;
                        pNormal[1] = fVar1 * fVar3;
                        pNormal[2] = fVar1 * fVar4;
                        *pT = fVar2;
                        return;
                    }
                    pNormal[0] = 1.0f;
                    pNormal[1] = 0.0f;
                    pNormal[2] = 0.0f;
                    *pT = fVar2;
                    return;
                }
                goto collision_fallback;
            }
            if ((pEnd_flags & 0x80) == 0) {
                FUN_0045e020((const br_vector3*)pEnd, (const br_vector3*)pEdge_start, (const br_vector3*)pEdge_end, (const br_vector3*)&edge_delta, (const tCollision_shape_sphere_data*)pSphere, (br_vector3*)pCollision_pos, (br_vector3*)pNormal, pT);
            }
        } else if ((pStart_flags & 0x80) == 0) {
            FUN_0045e020((const br_vector3*)pStart, (const br_vector3*)pEdge_start, (const br_vector3*)pEdge_end, (const br_vector3*)&edge_delta, (const tCollision_shape_sphere_data*)pSphere, (br_vector3*)pCollision_pos, (br_vector3*)pNormal, pT);
            if (*pT < gFloat_00589fd0) {
                return;
            }
            goto collision_fallback;
        }
        if (*pT < gFloat_00589fd0) {
            return;
        }
    }
collision_fallback:
    StationarySphereEdgeCollide((const br_vector3*)pStart, (const br_vector3*)pEnd, (br_vector3*)&ray_delta, fVar1, (const br_vector3*)pEdge_end, (const tCollision_shape_sphere_data*)pSphere, (br_vector3*)pCollision_pos, (br_vector3*)pNormal, pT);
}
