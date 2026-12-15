/* Generated from physics.c: the C bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_FUN_004b77b0(int* pDestination, int* pJoint_data, int pCount) {
    int destination_offset;
    tPhysics_joint_data* joint_data;
    tPhysics_object* object1;
    tPhysics_object* object2;
    br_scalar* destination;
    volatile float angular_delta[3];

    if (pCount <= 0) {
        return;
    }
    destination_offset = (int)pDestination - (int)pJoint_data;
    do {
        joint_data = (tPhysics_joint_data*)(uintptr_t)*pJoint_data;
        object1 = joint_data->object1;
        /* retail: the slot, not the row it points to, indexes the result vector */
        destination = (br_scalar*)((char*)pJoint_data + destination_offset);
        if (joint_data->field_0x5c == eJoint_limit_11) {
            *destination = -(object1->omega.v[0] * joint_data->axis1.v[0]
                + joint_data->axis1.v[2] * object1->omega.v[2]
                + joint_data->axis1.v[1] * object1->omega.v[1]);
            object2 = joint_data->object2;
            if (object2 != NULL) {
                *destination = joint_data->axis2.v[2] * object2->omega.v[2]
                    + joint_data->axis2.v[0] * object2->omega.v[0]
                    + joint_data->axis2.v[1] * object2->omega.v[1]
                    + *destination;
            }
        } else {
            angular_delta[0] = (joint_data->anchor1.v[2] * object1->omega.v[1]
                    - joint_data->anchor1.v[1] * object1->omega.v[2])
                + object1->velocity_car_space.v[0];
            angular_delta[1] = (object1->omega.v[2] * joint_data->anchor1.v[0]
                    - object1->omega.v[0] * joint_data->anchor1.v[2])
                + object1->velocity_car_space.v[1];
            angular_delta[2] = (object1->omega.v[0] * joint_data->anchor1.v[1]
                    - object1->omega.v[1] * joint_data->anchor1.v[0])
                + object1->velocity_car_space.v[2];
            *destination = -(joint_data->axis1.v[0] * angular_delta[0]
                + joint_data->axis1.v[2] * angular_delta[2]
                + joint_data->axis1.v[1] * angular_delta[1]);
            object2 = joint_data->object2;
            if (object2 != NULL) {
                angular_delta[0] = (object2->omega.v[0] * joint_data->anchor2.v[1]
                        - joint_data->anchor2.v[0] * object2->omega.v[1])
                    + object2->velocity_car_space.v[2];
                angular_delta[1] = (object2->omega.v[2] * joint_data->anchor2.v[0]
                        - object2->omega.v[0] * joint_data->anchor2.v[2])
                    + object2->velocity_car_space.v[1];
                angular_delta[2] = (object2->omega.v[1] * joint_data->anchor2.v[2]
                        - joint_data->anchor2.v[1] * object2->omega.v[2])
                    + object2->velocity_car_space.v[0];
                *destination = joint_data->axis2.v[2] * angular_delta[0]
                    + joint_data->axis2.v[1] * angular_delta[1]
                    + joint_data->axis2.v[0] * angular_delta[2]
                    + *destination;
            }
        }
        pJoint_data++;
        pCount--;
    } while (pCount != 0);
}

__attribute__((noinline)) static undefined4 Ref_FUN_004c5830(int param_1, int param_2, undefined4* param_3) {
    int i;
    int j;
    int k;
    int singular;
    br_scalar scale;
    br_scalar sum;
    br_scalar norm;
    br_scalar divisor;
    br_scalar matrix_sum;
    br_scalar orthogonal_sum;
    br_scalar tau;
    br_scalar tau2;
    br_scalar* row;
    br_scalar* pMatrix = (br_scalar*)param_1;
    br_scalar* pQ = (br_scalar*)param_3;
    int pDim = param_2;

    /* Using householder transformations, apply RQ decomposition on pMatrix:
     * - pMatrix is in-place converted into a lower-triangular matrix
     * - pQ is a orthonormal matrix */

    singular = 0;

    /* pQ starts as a identity matrix */
    for (i = 0; i < pDim; i++) {
        for (j = 0; j < pDim; j++) {
            pQ[i * pDim + j] = 0.0f;
        }
        pQ[i * pDim + i] = 1.0f;
    }

    for (i = 0; i < pDim; i++) {
        // Rotate i-th upper-diagonal row onto base vector

        row = &pMatrix[i * pDim];
        scale = 0.0f;
        for (j = i; j < pDim; j++) {
            scale = (br_scalar)MAX(scale, fabs(row[j]));
        }
        if (scale == gDOUBLE_0058a8c0) {
            singular = 1;
            continue;
        }
        // Only normalize the upper-vector that must be rotated onto the base vector
        // This is done for numerical stability reasons.
        for (j = i; j < pDim; j++) {
            row[j] /= scale;
        }
        // Calculate norm of the upper-diagonal row
        sum = gFLOAT_0058a8b8;
        for (j = i; j < pDim; j++) {
            sum += row[j] * row[j];
        }
        // Apply Householder reflection on pQ and the row+matrix
        norm = (br_scalar)(row[i] > gDOUBLE_0058a8c0 ? fabs(sqrt(sum)) : -fabs(sqrt(sum)));
        divisor = norm * (norm + row[i]);
        row[i] += norm;
        for (j = 0; j <= i; j++) {
            sum = gFLOAT_0058a8b8;
            for (k = i; k < pDim; k++) {
                sum += row[k] * pQ[k * pDim + j];
            }
            tau = sum / divisor;
            for (k = i; k < pDim; k++) {
                pQ[k * pDim + j] -= tau * row[k];
            }
        }
        for (j = i + 1; j < pDim; j++) {
            matrix_sum = gFLOAT_0058a8b8;
            for (k = i; k < pDim; k++) {
                matrix_sum += pMatrix[j * pDim + k] * row[k];
            }
            tau2 = matrix_sum / divisor;
            orthogonal_sum = gFLOAT_0058a8b8;
            for (k = i; k < pDim; k++) {
                orthogonal_sum += pQ[k * pDim + j] * pMatrix[i * pDim + k];
            }
            tau = orthogonal_sum / divisor;
            for (k = i; k < pDim; k++) {
                pMatrix[j * pDim + k] -= tau2 * row[k];
                pQ[k * pDim + j] -= tau * row[k];
            }
        }
        row[i] = -(norm * scale);
        // Zero upper-dialog values so what remains is lower-diagonal
        for (j = i + 1; j < pDim; j++) {
            row[j] = 0.0f;
        }
    }
    return singular;
}

__attribute__((noinline)) static void Ref_FUN_004c4f40(void* pA, undefined4 pArg1, int pCount, void* pB, void* pTableArg) {
    const tU8* pbVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar7;
    float fVar8;
    float fVar9;
    float fVar10;
    float fVar11;
    tU8 bVar5;
    int bVar6;
    int iVar12;
    float* pfVar13;
    float* pfVar14;
    float* pfVar15;
    int iVar16;
    float* pfVar17;
    int iVar18;
    int iVar19;
    const float* pSource = (const float*)(uintptr_t)pArg1;
    const tU8* pTable = (const tU8*)pTableArg;
    int local_1b4;
    float* local_1b0;
    float* local_1a4;
    float local_190[101];

    iVar12 = 0;
    if (-1 < pCount) {
        bVar5 = pTable[pCount];
        pfVar13 = local_190;
        do {
            pbVar1 = pTable + iVar12;
            iVar12++;
            *pfVar13 = pSource[(tU32)*pbVar1 + (tU32)bVar5 * 100];
            pfVar13++;
        } while (iVar12 <= pCount);
    }
    iVar12 = 0;
    pfVar13 = (float*)pB;
    if (0 < pCount) {
        do {
            pfVar17 = local_190;
            pfVar14 = pfVar13;
            iVar16 = pCount;
            fVar8 = gFLOAT_0058a8b8;
            do {
                fVar2 = *pfVar14;
                fVar3 = *pfVar17;
                pfVar14++;
                pfVar17++;
                iVar16--;
                fVar8 = fVar2 * fVar3 + fVar8;
            } while (iVar16 != 0);
            iVar16 = iVar12 + pCount * 100;
            iVar12++;
            ((float*)pA)[iVar16] = fVar8;
            pfVar13 += 100;
        } while (iVar12 < pCount);
    }
    ((float*)pB)[pCount * 0x65] = 1.0f;
    if (0 < pCount) {
        pfVar13 = (float*)pB + pCount;
        pfVar17 = (float*)pB + pCount * 100;
        iVar12 = pCount;
        do {
            *pfVar13 = 0.0f;
            *pfVar17 = 0.0f;
            pfVar13 += 100;
            pfVar17++;
            iVar12--;
        } while (iVar12 != 0);
        if (0 < pCount) {
            local_1a4 = (float*)pB;
            iVar16 = (int)((float*)pB + pCount * 100) - (int)pB;
            local_1b0 = (float*)pA + pCount;
            pfVar13 = local_190;
            local_1b4 = 400;
            iVar12 = 1;
            pfVar17 = (float*)pA;
            do {
                fVar8 = fabsf(*pfVar13);
                *local_1b0 = 0.0f;
                if ((double)fVar8 != gDOUBLE_0058a8c0) {
                    fVar2 = fabsf(*pfVar17);
                    if (fVar2 < fVar8) {
                        fVar2 = fVar8;
                    }
                    fVar8 = *pfVar13 / fVar2;
                    fVar3 = *pfVar17 / fVar2;
                    *pfVar13 = fVar8;
                    fVar9 = fabsf(sqrtf(fVar3 * fVar3 + fVar8 * fVar8));
                    if ((double)fVar3 <= gDOUBLE_0058a8c0) {
                        fVar9 = -fVar9;
                    }
                    iVar19 = pCount + 1;
                    fVar3 = fVar3 + fVar9;
                    fVar10 = fVar8 / (fVar3 * fVar9);
                    fVar11 = fVar3 / (fVar3 * fVar9);
                    pfVar14 = local_1a4;
                    iVar18 = iVar19;
                    if (0 < iVar19) {
                        do {
                            fVar4 = fVar8 * *(float*)(iVar16 + (int)pfVar14) + fVar3 * *pfVar14;
                            iVar18--;
                            *(float*)(iVar16 - 4 + (int)(pfVar14 + 1)) = *(float*)(iVar16 + (int)pfVar14) - fVar10 * fVar4;
                            *pfVar14 = *pfVar14 - fVar11 * fVar4;
                            pfVar14++;
                        } while (iVar18 != 0);
                    }
                    if (iVar12 < iVar19) {
                        iVar19 -= iVar12;
                        pfVar15 = (float*)((int)pA + (local_1b4 - (int)local_190) + (int)pfVar13);
                        pfVar14 = pfVar13;
                        do {
                            pfVar14++;
                            fVar7 = fVar3 * *pfVar15 + fVar8 * *pfVar14;
                            iVar19--;
                            fVar4 = *pfVar15;
                            *pfVar14 = *pfVar14 - fVar10 * fVar7;
                            *pfVar15 = fVar4 - fVar11 * fVar7;
                            pfVar15 += 100;
                        } while (iVar19 != 0);
                    }
                    *pfVar17 = -(fVar9 * fVar2);
                }
                local_1b0 += 100;
                iVar16 -= 400;
                local_1b4 += 400;
                pfVar13++;
                local_1a4 += 100;
                pfVar17 += 0x65;
                bVar6 = iVar12 < pCount;
                iVar12++;
            } while (bVar6);
        }
    }
    ((float*)pA)[pCount * 0x65] = local_190[pCount];
}
