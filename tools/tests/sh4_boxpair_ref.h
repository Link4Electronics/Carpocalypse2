/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static int Ref_FUN_00427870(tPhysics_object* pObject1, tPhysics_object* pObject2, tPhysics_shape* pShape1, tPhysics_shape* pShape2, const br_vector3* pVertices1, const br_vector3* pVertices2, int pCount1, int pCount2, void* pRecords, int pRecord_count, undefined4 pArg11) {
    int count_before;
    int count_after;
    int i;
    int collided;
    tU8 local_80[64];
    tU8 local_40[64];
    tU8 common1;
    tU8 common2;
    char bit0;
    char bit1;
    char bit2;
    char bit3;
    char bit4;
    char bit5;
    tU8 code;
    const float* vertex;
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    br_vector3 center1;
    br_vector3 center2;
    br_vector3 transformed1;
    br_vector3 transformed_vector;
    br_vector3 normal;
    br_vector3 world_normal;
    float length;
    float scale;
    union {
        const br_vector3* pointer;
        float scalar;
    } vertices_arg;

    common1 = 0xff;
    common2 = 0xff;
    i = 0;
    if (pCount2 > 0) {
        fVar1 = pShape1->common.bb.min.v[0] - gFLOAT_00589a10;
        fVar2 = pShape1->common.bb.min.v[1] - gFLOAT_00589a10;
        fVar3 = pShape1->common.bb.min.v[2] - gFLOAT_00589a10;
        fVar4 = pShape1->common.bb.max.v[0] - gFLOAT_00589a14;
        fVar5 = pShape1->common.bb.max.v[1] - gFLOAT_00589a14;
        fVar6 = pShape1->common.bb.max.v[2] - gFLOAT_00589a14;
        vertex = (const float*)((const tU8*)pVertices2 + 4);
        do {
            if (fVar1 <= vertex[-1] || fVar1 <= vertex[2]) bit0 = 0; else bit0 = 1;
            if (fVar2 <= vertex[0] || fVar2 <= vertex[3]) bit1 = 0; else bit1 = 1;
            if (fVar3 <= vertex[1] || fVar3 <= vertex[4]) bit2 = 0; else bit2 = 1;
            if (vertex[-1] <= fVar4 || vertex[2] <= fVar4) bit3 = 0; else bit3 = 1;
            if (vertex[0] <= fVar5 || vertex[3] <= fVar5) bit4 = 0; else bit4 = 1;
            if (vertex[1] <= fVar6 || vertex[4] <= fVar6) bit5 = 0; else bit5 = 1;
            code = (((((bit5 * 2 + bit4) * 2 + bit3) * 2 + bit2) * 2 + bit1) * 2 + bit0);
            local_80[i] = code;
            common2 &= code;
            vertex += 6;
            i++;
        } while (i < pCount2);
    }
    if (common2 != 0) return pRecord_count;

    i = 0;
    if (pCount1 > 0) {
        fVar1 = pShape2->common.bb.min.v[0] - gFLOAT_00589a10;
        fVar2 = pShape2->common.bb.min.v[1] - gFLOAT_00589a10;
        fVar3 = pShape2->common.bb.min.v[2] - gFLOAT_00589a10;
        fVar4 = pShape2->common.bb.max.v[0] - gFLOAT_00589a14;
        fVar5 = pShape2->common.bb.max.v[1] - gFLOAT_00589a14;
        fVar6 = pShape2->common.bb.max.v[2] - gFLOAT_00589a14;
        vertex = (const float*)((const tU8*)pVertices1 + 4);
        do {
            if (fVar1 <= vertex[-1] || fVar1 <= vertex[2]) bit0 = 0; else bit0 = 1;
            if (fVar2 <= vertex[0] || fVar2 <= vertex[3]) bit1 = 0; else bit1 = 1;
            if (fVar3 <= vertex[1] || fVar3 <= vertex[4]) bit2 = 0; else bit2 = 1;
            if (vertex[-1] <= fVar4 || vertex[2] <= fVar4) bit3 = 0; else bit3 = 1;
            if (vertex[0] <= fVar5 || vertex[3] <= fVar5) bit4 = 0; else bit4 = 1;
            if (vertex[1] <= fVar6 || vertex[4] <= fVar6) bit5 = 0; else bit5 = 1;
            code = (((((bit5 * 2 + bit4) * 2 + bit3) * 2 + bit2) * 2 + bit1) * 2 + bit0);
            local_40[i] = code;
            common1 &= code;
            vertex += 6;
            i++;
        } while (i < pCount1);
    }
    if (common1 != 0) return pRecord_count;

    count_before = pRecord_count;
    if (((pObject1->flags | pObject2->flags) & 0x100) != 0) {
        center1.v[0] = (pObject1->bb1.min.v[0] + pObject1->bb1.max.v[0]) * gFLOAT_00589a1c;
        center1.v[1] = (pObject1->bb1.min.v[1] + pObject1->bb1.max.v[1]) * gFLOAT_00589a1c;
        center1.v[2] = (pObject1->bb1.min.v[2] + pObject1->bb1.max.v[2]) * gFLOAT_00589a1c;
        BrMatrix34ApplyP(&transformed1, &center1, &pObject1->transform_matrix);
        center2.v[0] = transformed1.v[0] - pObject2->transform_matrix.m[3][0];
        center2.v[1] = transformed1.v[1] - pObject2->transform_matrix.m[3][1];
        center2.v[2] = transformed1.v[2] - pObject2->transform_matrix.m[3][2];
        BrMatrix34TApplyV(&transformed_vector, &center2, &pObject2->transform_matrix);
        normal.v[0] = transformed_vector.v[0] - (pObject2->bb1.min.v[0] + pObject2->bb1.max.v[0]) * gFLOAT_00589a1c;
        normal.v[1] = transformed_vector.v[1] - (pObject2->bb1.min.v[1] + pObject2->bb1.max.v[1]) * gFLOAT_00589a1c;
        normal.v[2] = transformed_vector.v[2] - (pObject2->bb1.min.v[2] + pObject2->bb1.max.v[2]) * gFLOAT_00589a1c;
        length = sqrtf(normal.v[0] * normal.v[0] + normal.v[1] * normal.v[1] + normal.v[2] * normal.v[2]);
        if (length <= gFLOAT_005899a8) {
            normal.v[0] = 1.0f;
            normal.v[1] = 0.0f;
            normal.v[2] = 0.0f;
        } else {
            scale = (float)(gDouble_005899b0 / length);
            normal.v[0] *= scale;
            normal.v[1] *= scale;
            normal.v[2] *= scale;
        }
        collided = 0;
        count_after = FUN_00427fd0(pObject1, pObject2, pShape1, pShape2, (int)pVertices1, (float*)pRecords, pRecord_count, pArg11, local_40, &collided, normal.v);
        BrMatrix34ApplyV(&world_normal, &normal, &pObject1->transform_matrix);
        BrMatrix34TApplyV(&normal, &world_normal, &pObject2->transform_matrix);
        normal.v[0] = -normal.v[0];
        normal.v[1] = -normal.v[1];
        normal.v[2] = -normal.v[2];
        count_after = FUN_00427fd0(pObject2, pObject1, pShape2, pShape1, (int)pVertices2, (float*)pRecords, count_after, pArg11, local_80, &collided, normal.v);
        if (collided != 0) {
            pObject1->flags |= 0x200;
            pObject2->flags |= 0x200;
            if (pObject1->parent != NULL && pObject1->parent == pObject2->parent) return count_before;
            return count_after;
        }
    }

    if (pShape2->common.type != 2) {
        vertices_arg.pointer = pVertices1;
        pRecord_count = FUN_00428530(pObject1, pObject2, pShape1, pShape2, vertices_arg.scalar, pCount1, (float*)pRecords, pRecord_count, pArg11, local_40);
    }
    if (pShape1->common.type != 2) {
        vertices_arg.pointer = pVertices2;
        pRecord_count = FUN_00428530(pObject2, pObject1, pShape2, pShape1, vertices_arg.scalar, pCount2, (float*)pRecords, pRecord_count, pArg11, local_80);
    }
    if (pRecord_count != 0 && pObject1 != *(tPhysics_object**)((tU8*)pRecords + count_before * 0x60 + 4)) {
        return FUN_004287a0(pObject2, pObject1, pShape2, pShape1, pVertices2, pVertices1, pRecords, pRecord_count, pArg11, local_80, local_40);
    }
    return FUN_004287a0(pObject1, pObject2, pShape1, pShape2, pVertices1, pVertices2, pRecords, pRecord_count, pArg11, local_40, local_80);
}
