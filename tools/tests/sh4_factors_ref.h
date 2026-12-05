/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static int Ref_FUN_004c0430(float* pFactors, void* pContact_list, int pCapacity, int pCount) {
    tCollision_contact** contacts;
    tCollision_contact* contact;
    tPhysics_object* object1;
    tPhysics_object* object2;
    br_vector3 velocity;
    br_vector3 point;
    br_vector3 world_point;
    br_vector3 local_point1;
    br_vector3 local_point2;
    br_vector3 separation;
    br_vector3 transformed_normal;
    br_vector3 normal_world;
    float value;
    float scale;
    float alternate_value;
    int has_bad_contact;
    int has_other_contact;
    int i;

    contacts = (tCollision_contact**)pContact_list;
    has_bad_contact = 0;
    if (pCount < pCapacity) {
        for (i = pCount; i < pCapacity; i++) {
            pFactors[i] = 0.0f;
        }
    }
    for (i = 0; i < pCount; i++) {
        contact = contacts[i];
        object1 = contact->object1;
        object2 = contact->object2;
        if (contact->type == 0xb) {
            value = -(object1->omega.v[2] * contact->normal.v[2]
                + contact->normal.v[1] * object1->omega.v[1]
                + contact->normal.v[0] * object1->omega.v[0]);
            if (object2 != NULL) {
                value += object2->omega.v[1] * contact->field_0x38.v[1]
                    + contact->field_0x38.v[0] * object2->omega.v[0]
                    + contact->field_0x38.v[2] * object2->omega.v[2];
            }
            pFactors[i] = value;
            if (gDOUBLE_0058a7a0 <= value) {
                has_bad_contact = 1;
            } else {
                pFactors[i] = 0.001f;
            }
        } else {
            velocity.v[2] = object1->velocity_car_space.v[2]
                + object1->omega.v[0] * contact->r1.v[1] - contact->r1.v[0] * object1->omega.v[1];
            velocity.v[1] = object1->velocity_car_space.v[1]
                + object1->omega.v[2] * contact->r1.v[0] - contact->r1.v[2] * object1->omega.v[0];
            velocity.v[0] = object1->velocity_car_space.v[0]
                + object1->omega.v[1] * contact->r1.v[2] - contact->r1.v[1] * object1->omega.v[2];
            value = -(contact->normal.v[2] * velocity.v[2] + contact->normal.v[1] * velocity.v[1]
                + contact->normal.v[0] * velocity.v[0]);
            if (object2 != NULL) {
                velocity.v[1] = object2->velocity_car_space.v[1]
                    + object2->omega.v[2] * contact->r2.v[0] - contact->r2.v[2] * object2->omega.v[0];
                velocity.v[0] = object2->velocity_car_space.v[0]
                    + object2->omega.v[1] * contact->r2.v[2] - contact->r2.v[1] * object2->omega.v[2];
                velocity.v[2] = object2->velocity_car_space.v[2]
                    + object2->omega.v[0] * contact->r2.v[1] - contact->r2.v[0] * object2->omega.v[1];
                value += contact->field_0x38.v[1] * velocity.v[1]
                    + contact->field_0x38.v[0] * velocity.v[0]
                    + contact->field_0x38.v[2] * velocity.v[2];
            }
            if (gDOUBLE_0058a798 < value) {
                has_bad_contact = 1;
            }
            if (gDOUBLE_0058a830 < value) {
                scale = (float)gDOUBLE_0058a830 - (contact->impulse - gFLOAT_0058a800);
                if (gFLOAT_0058a800 < scale) {
                    scale = gFLOAT_0058a800;
                }
                if (scale < (float)gDOUBLE_0058a830) {
                    scale = gFLOAT_0058a804;
                }
                value = scale * (value - (float)gDOUBLE_0058a830) - (float)gDOUBLE_0058a838;
            }
            if (value < gFLOAT_0058a768) {
                value = gFLOAT_0058a768;
            }
            value = (float)gDOUBLE_0058a798 - value * (float)gDOUBLE_0058a7d8;
            if ((object2 == NULL || object2->field_0x1df != 0) && object1->field_0x1df != 0) {
                value -= (float)gDOUBLE_0058a840;
            }
            pFactors[i] = value;
        }
    }
    if (!has_bad_contact) {
        has_other_contact = 0;
        for (i = 0; i < pCount; i++) {
            contact = contacts[i];
            object1 = contact->object1;
            object2 = contact->object2;
            if (contact->type == 0xb) {
                value = ((float)gDOUBLE_0058a7a0 - contact->impulse) * (float)gDOUBLE_0058a7e0;
                pFactors[i] = value;
                if ((float)gDOUBLE_0058a7a0 <= value) {
                    has_bad_contact = 1;
                } else {
                    pFactors[i] = 0.001f;
                }
            } else {
                if (object2 == NULL) {
                    point.v[0] = contact->r1.v[0] + object1->cmpos.v[0];
                    point.v[1] = contact->r1.v[1] + object1->cmpos.v[1];
                    point.v[2] = contact->r1.v[2] + object1->cmpos.v[2];
                    BrMatrix34ApplyP(&world_point, &point, &object1->actor->t.t.mat);
                    DrMatrix34ApplyLPInverse(&local_point1, &world_point, &object1->transform_matrix);
                    separation.v[0] = local_point1.v[0] - point.v[0];
                    separation.v[1] = local_point1.v[1] - point.v[1];
                    separation.v[2] = local_point1.v[2] - point.v[2];
                    pFactors[i] = (float)gDOUBLE_0058a798
                        - (contact->normal.v[0] * separation.v[0] + contact->normal.v[2] * separation.v[2]
                            + contact->normal.v[1] * separation.v[1]) * gFLOAT_0058a7c8;
                } else {
                    point.v[0] = contact->r1.v[0] + object1->cmpos.v[0];
                    point.v[1] = contact->r1.v[1] + object1->cmpos.v[1];
                    point.v[2] = contact->r1.v[2] + object1->cmpos.v[2];
                    BrMatrix34ApplyP(&world_point, &point, &object1->transform_matrix);
                    DrMatrix34ApplyLPInverse(&local_point1, &world_point, &object2->transform_matrix);
                    BrMatrix34ApplyP(&world_point, &point, &object1->actor->t.t.mat);
                    DrMatrix34ApplyLPInverse(&local_point2, &world_point, &object2->actor->t.t.mat);
                    separation.v[0] = local_point2.v[0] - local_point1.v[0];
                    separation.v[1] = local_point2.v[1] - local_point1.v[1];
                    separation.v[2] = local_point2.v[2] - local_point1.v[2];
                    pFactors[i] = -(contact->field_0x38.v[2] * separation.v[2]
                        + contact->field_0x38.v[1] * separation.v[1]
                        + contact->field_0x38.v[0] * separation.v[0]) * gFLOAT_0058a7c8;
                    if (contact->type == 5) {
                        BrMatrix34ApplyV(&transformed_normal, &contact->field_0x38, &object2->transform_matrix);
                        BrMatrix34TApplyV(&normal_world, &transformed_normal, &object2->actor->t.t.mat);
                        alternate_value = -(normal_world.v[0] * separation.v[0]
                            + normal_world.v[1] * separation.v[1] + normal_world.v[2] * separation.v[2]) * gFLOAT_0058a7c8;
                        if (pFactors[i] < alternate_value) {
                            pFactors[i] = alternate_value;
                        }
                    }
                    if (contact->field_0x10 > gFLOAT_0058a768) {
                        alternate_value = contact->field_0x10 * gFLOAT_0058a7c8;
                        if (pFactors[i] < alternate_value) {
                            pFactors[i] = alternate_value;
                        }
                    }
                }
                if (pFactors[i] <= (float)gDOUBLE_0058a830) {
                    if (pFactors[i] < gFLOAT_0058a768) {
                        pFactors[i] = gFLOAT_0058a768;
                    }
                } else {
                    scale = (float)gDOUBLE_0058a830 - (contact->impulse - gFLOAT_0058a800);
                    if (gFLOAT_0058a800 < scale) {
                        scale = gFLOAT_0058a800;
                    }
                    if (scale < (float)gDOUBLE_0058a830) {
                        scale = gFLOAT_0058a804;
                    }
                    pFactors[i] = scale * (pFactors[i] - (float)gDOUBLE_0058a830)
                        - (float)gDOUBLE_0058a838;
                }
                if ((float)gDOUBLE_0058a7a0 < pFactors[i]) {
                    has_other_contact = 1;
                }
                pFactors[i] = (float)gDOUBLE_0058a798 - pFactors[i] * (float)gDOUBLE_0058a7d8;
            }
        }
        if (!has_other_contact) {
            for (i = 0; i < pCount; i++) {
                if (contacts[i]->type != 0xb) {
                    pFactors[i] = 0.05f;
                }
            }
        }
    }
    return !has_bad_contact;
}
