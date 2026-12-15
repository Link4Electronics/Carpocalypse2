/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_ApplyNonCarTumble(tPhysics_object* pObject, br_vector3* pV, br_scalar pTumbleFactor, br_scalar pTumbleThreshold) {
    br_vector3 cross;
    br_vector3 out;
    br_vector3 size;
    br_scalar len2;
    br_scalar speed;
    br_scalar over;
    br_scalar scale;
    br_scalar k;
    br_scalar nx;
    br_scalar ny;
    br_scalar nz;
    br_scalar new_len2;
    int i;

    if (pObject->collision_flag == 0 && pObject->disable_move_rotate == 0) {
        return;
    }

    len2 = BrVector3LengthSquared(pV);
    if (len2 < pTumbleThreshold * pTumbleThreshold) {
        return;
    }

    DRVector3SafeCross(&cross, &gFace_list__car[pObject->box_face_start].normal, pV);

    scale = BR_LENGTH3(cross.v[0], cross.v[1], cross.v[2]);
    if (scale > BR_SCALAR_EPSILON * 2) {
        scale = gZero / scale;
        cross.v[0] = cross.v[0] * scale;
        cross.v[1] = cross.v[1] * scale;
        cross.v[2] = cross.v[2] * scale;
    } else {
        cross.v[0] = 1.f;
        cross.v[1] = 0.f;
        cross.v[2] = 0.f;
    }

    BrMatrix34TApplyV(&out, &cross, &pObject->actor->t.t.mat);

    if (out.v[1] * pObject->omega.v[1] + out.v[2] * pObject->omega.v[2]
            + out.v[0] * pObject->omega.v[0] > 1.5) {
        return;
    }

    speed = sqrt(len2);
    BrVector3Sub(&size, &pObject->bb1.max, &pObject->bb1.min);
    over = speed - pTumbleThreshold;

    for (i = 0; i < 3; i++) {
        out.v[i] = out.v[i] * (0.5f * size.v[i]) / pObject->I.v[i];
    }

    k = 0.1f * pTumbleFactor * over * pObject->M;
    nx = out.v[0] * k + pObject->omega.v[0];
    ny = out.v[1] * k + pObject->omega.v[1];
    nz = out.v[2] * k + pObject->omega.v[2];

    new_len2 = nx * nx + ny * ny + nz * nz;
    pObject->omega.v[0] = nx;
    pObject->omega.v[1] = ny;
    pObject->omega.v[2] = nz;
    if (new_len2 > 400.f) {
        scale = sqrt(400.f / new_len2);
        pObject->omega.v[0] = nx * scale;
        pObject->omega.v[1] = ny * scale;
        pObject->omega.v[2] = nz * scale;
    }
}
