/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static tPhysics_object* Ref_FUN_004becf0(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, tPhysics_object* pObject) {
    tPhysics_object* pPartner;
    tPhysics_joint* joint;
    tPhysics_joint* partner_joint;
    int i;
    float fVar1;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float local_48[4];
    float local_38;
    float local_34;
    float local_30[4];
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_4;
    br_vector3 matrix_input;
    br_vector3 matrix_output;
    pPartner = *(tPhysics_object**)(uintptr_t)(pObject->field_0x1e4 + 4);
    joint = pObject->physics_joint1;
    partner_joint = pPartner->physics_joint1;
    if (pPartner == pObject->field_0x230) {
        local_38 = joint->field_0x08.v[1] - pObject->cmpos.v[1];
        local_34 = joint->field_0x08.v[2] - pObject->cmpos.v[2];
        local_48[3] = joint->field_0x08.v[0] - pObject->cmpos.v[0];
        local_30[3] = (pAngular_delta->v[1] * local_34 - pAngular_delta->v[2] * local_38) + pLinear_delta->v[0];
        local_20 = (pAngular_delta->v[2] * local_48[3] - local_34 * pAngular_delta->v[0]) + pLinear_delta->v[1];
        local_1c = (local_38 * pAngular_delta->v[0] - pAngular_delta->v[1] * local_48[3]) + pLinear_delta->v[2];
        local_18 = -(joint->hinge_axis.v[0] * local_30[3]
            + joint->hinge_axis.v[1] * local_20
            + joint->hinge_axis.v[2] * local_1c);
        local_14 = -(joint->hinge_axis2.v[0] * pAngular_delta->v[0]
            + joint->hinge_axis2.v[1] * pAngular_delta->v[1]
            + joint->hinge_axis2.v[2] * pAngular_delta->v[2]);
        local_10 = -(joint->hinge_axis3.v[0] * pAngular_delta->v[0]
            + joint->hinge_axis3.v[1] * pAngular_delta->v[1]
            + joint->hinge_axis3.v[2] * pAngular_delta->v[2]);
        matrix_input.v[0] = local_18;
        matrix_input.v[1] = local_14;
        matrix_input.v[2] = local_10;
        BrMatrix34ApplyV(&matrix_output, &matrix_input,
            (br_matrix34*)(uintptr_t)(pObject->field_0x1e4 + 8));
        local_30[3] = matrix_output.v[0];
        local_20 = matrix_output.v[1];
        local_1c = matrix_output.v[2];
        fVar1 = local_30[3] / pObject->M;
        pLinear_delta->v[0] = joint->hinge_axis.v[0] * fVar1 + pLinear_delta->v[0];
        pLinear_delta->v[1] = joint->hinge_axis.v[1] * fVar1 + pLinear_delta->v[1];
        pLinear_delta->v[2] = joint->hinge_axis.v[2] * fVar1 + pLinear_delta->v[2];
        fVar1 = -(local_30[3] / pPartner->M);
        pLinear_delta_other->v[0] = joint->parent_bone_axis.v[0] * fVar1;
        pLinear_delta_other->v[1] = joint->parent_bone_axis.v[1] * fVar1;
        pLinear_delta_other->v[2] = joint->parent_bone_axis.v[2] * fVar1;

        local_30[0] = joint->hinge_axis2.v[0] * local_20 + joint->hinge_axis3.v[0] * local_1c;
        local_30[1] = joint->hinge_axis2.v[1] * local_20 + joint->hinge_axis3.v[1] * local_1c;
        local_30[2] = joint->hinge_axis2.v[2] * local_20 + joint->hinge_axis3.v[2] * local_1c;
        fVar1 = joint->hinge_axis.v[0] * local_30[3];
        fVar3 = joint->hinge_axis.v[1] * local_30[3];
        fVar4 = joint->hinge_axis.v[2] * local_30[3];
        local_4 = local_48[3] * fVar3 - local_38 * fVar1;
        local_48[1] = (local_34 * fVar1 - local_48[3] * fVar4) + local_30[1];
        local_48[2] = local_4 + local_30[2];
        local_48[0] = (local_38 * fVar4 - local_34 * fVar3) + local_30[0];
        for (i = 0; i < 3; i++) {
            pAngular_delta->v[i] = local_48[i] / pObject->I.v[i] + pAngular_delta->v[i];
        }
        BrMatrix34ApplyV((br_vector3*)&local_48[0], (br_vector3*)&local_30[0], &pObject->transform_matrix);
        BrMatrix34TApplyV(pAngular_delta_other, (br_vector3*)&local_48[0], &pPartner->transform_matrix);

        fVar1 = joint->parent_bone_axis.v[0] * local_30[3];
        fVar3 = joint->field_0x14.v[0] - pPartner->cmpos.v[0];
        fVar4 = joint->field_0x14.v[1] - pPartner->cmpos.v[1];
        fVar5 = joint->field_0x14.v[2] - pPartner->cmpos.v[2];
        fVar6 = joint->parent_bone_axis.v[1] * local_30[3];
        local_30[3] = joint->parent_bone_axis.v[2] * local_30[3];
        pAngular_delta_other->v[0] = (fVar4 * local_30[3] - fVar5 * fVar6) + pAngular_delta_other->v[0];
        pAngular_delta_other->v[1] = (fVar5 * fVar1 - fVar3 * local_30[3]) + pAngular_delta_other->v[1];
        pAngular_delta_other->v[2] = (fVar3 * fVar6 - fVar4 * fVar1) + pAngular_delta_other->v[2];
        for (i = 0; i < 3; i++) {
            pAngular_delta_other->v[i] = -pAngular_delta_other->v[i] / pPartner->I.v[i];
        }
        return pPartner;
    }

    local_38 = partner_joint->field_0x14.v[1] - pObject->cmpos.v[1];
    local_48[3] = partner_joint->field_0x14.v[0] - pObject->cmpos.v[0];
    local_34 = partner_joint->field_0x14.v[2] - pObject->cmpos.v[2];
    local_20 = (pAngular_delta->v[2] * local_48[3] - local_34 * pAngular_delta->v[0]) + pLinear_delta->v[1];
    local_1c = (local_38 * pAngular_delta->v[0] - pAngular_delta->v[1] * local_48[3]) + pLinear_delta->v[2];
    local_18 = partner_joint->parent_bone_axis.v[1] * local_20
        + partner_joint->parent_bone_axis.v[2] * local_1c
        + partner_joint->parent_bone_axis.v[0]
        * ((pAngular_delta->v[1] * local_34 - pAngular_delta->v[2] * local_38) + pLinear_delta->v[0]);
    BrMatrix34ApplyV((br_vector3*)&local_30[0], pAngular_delta, &pObject->transform_matrix);
    BrMatrix34TApplyV((br_vector3*)&local_48[0], (br_vector3*)&local_30[0], &pPartner->transform_matrix);
    local_14 = partner_joint->hinge_axis2.v[0] * local_48[0]
        + partner_joint->hinge_axis2.v[1] * local_48[1]
        + partner_joint->hinge_axis2.v[2] * local_48[2];
    local_10 = partner_joint->hinge_axis3.v[0] * local_48[0]
        + partner_joint->hinge_axis3.v[1] * local_48[1]
        + partner_joint->hinge_axis3.v[2] * local_48[2];
    matrix_input.v[0] = local_18;
    matrix_input.v[1] = local_14;
    matrix_input.v[2] = local_10;
    BrMatrix34ApplyV(&matrix_output, &matrix_input,
        (br_matrix34*)(uintptr_t)(pPartner->field_0x1e4 + 8));
    local_30[3] = matrix_output.v[0];
    local_20 = matrix_output.v[1];
    local_1c = matrix_output.v[2];
    fVar1 = local_30[3] / pPartner->M;
    pLinear_delta_other->v[0] = partner_joint->hinge_axis.v[0] * fVar1;
    pLinear_delta_other->v[1] = partner_joint->hinge_axis.v[1] * fVar1;
    pLinear_delta_other->v[2] = partner_joint->hinge_axis.v[2] * fVar1;
    fVar1 = -(local_30[3] / pObject->M);
    pLinear_delta->v[0] = partner_joint->parent_bone_axis.v[0] * fVar1 + pLinear_delta->v[0];
    pLinear_delta->v[1] = partner_joint->parent_bone_axis.v[1] * fVar1 + pLinear_delta->v[1];
    pLinear_delta->v[2] = partner_joint->parent_bone_axis.v[2] * fVar1 + pLinear_delta->v[2];

    pAngular_delta_other->v[0] = partner_joint->hinge_axis2.v[0] * local_20;
    pAngular_delta_other->v[1] = partner_joint->hinge_axis2.v[1] * local_20;
    pAngular_delta_other->v[2] = partner_joint->hinge_axis2.v[2] * local_20;
    pAngular_delta_other->v[0] = partner_joint->hinge_axis3.v[0] * local_1c + pAngular_delta_other->v[0];
    pAngular_delta_other->v[1] = partner_joint->hinge_axis3.v[1] * local_1c + pAngular_delta_other->v[1];
    pAngular_delta_other->v[2] = partner_joint->hinge_axis3.v[2] * local_1c + pAngular_delta_other->v[2];
    BrMatrix34ApplyV((br_vector3*)&local_48[0], pAngular_delta_other, &pPartner->transform_matrix);
    BrMatrix34TApplyV((br_vector3*)&local_30[0], (br_vector3*)&local_48[0], &pObject->transform_matrix);

    local_48[0] = partner_joint->parent_bone_axis.v[0] * local_30[3];
    local_48[1] = partner_joint->parent_bone_axis.v[1] * local_30[3];
    local_48[2] = partner_joint->parent_bone_axis.v[2] * local_30[3];
    local_30[0] = (local_38 * local_48[2] - local_34 * local_48[1]) + local_30[0];
    local_30[1] = (local_34 * local_48[0] - local_48[3] * local_48[2]) + local_30[1];
    local_30[2] = (local_48[3] * local_48[1] - local_38 * local_48[0]) + local_30[2];
    for (i = 0; i < 3; i++) {
        pAngular_delta->v[i] = pAngular_delta->v[i] - local_30[i] / pObject->I.v[i];
    }
    fVar1 = pPartner->physics_joint1->hinge_axis.v[0] * local_30[3];
    fVar3 = pPartner->physics_joint1->field_0x08.v[0] - pPartner->cmpos.v[0];
    fVar4 = pPartner->physics_joint1->field_0x08.v[1] - pPartner->cmpos.v[1];
    fVar5 = pPartner->physics_joint1->field_0x08.v[2] - pPartner->cmpos.v[2];
    fVar6 = pPartner->physics_joint1->hinge_axis.v[1] * local_30[3];
    local_30[3] = pPartner->physics_joint1->hinge_axis.v[2] * local_30[3];
    pAngular_delta_other->v[0] = (fVar4 * local_30[3] - fVar5 * fVar6) + pAngular_delta_other->v[0];
    pAngular_delta_other->v[1] = (fVar5 * fVar1 - fVar3 * local_30[3]) + pAngular_delta_other->v[1];
    pAngular_delta_other->v[2] = (fVar3 * fVar6 - fVar4 * fVar1) + pAngular_delta_other->v[2];
    for (i = 0; i < 3; i++) {
        pAngular_delta_other->v[i] = pAngular_delta_other->v[i] / pPartner->I.v[i];
    }
    return pPartner;
}
