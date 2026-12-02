/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static float Ref_PointEdgeDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB) {
    br_vector3 pAB;
    br_vector3 pAP;
    br_vector3 pProj;
    float proj;

    BrVector3Sub(&pAB, pB, pA);
    BrVector3Sub(&pAP, pP, pA);
    proj = BrVector3Dot(&pAP, &pAB) / BrVector3Dot(&pAB, &pAB);
    if (!(proj >= 0.0f)) {
        proj = 0.0f;
    } else if (proj > 1.0f) {
        proj = 1.0f;
    }
    BrVector3Scale(&pProj, &pAB, proj);
    BrVector3Add(&pProj, &pProj, pA);
    BrVector3Sub(&pProj, pP, &pProj);
    return BrVector3LengthSquared(&pProj);
}

__attribute__((noinline)) static void Ref_DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB) {

    BrVector3Cross(pDest, pA, pB);
    if (fabsf(pDest->v[0]) < PED_SCALAR_EPSILON && fabsf(pDest->v[1]) < PED_SCALAR_EPSILON && fabsf(pDest->v[2]) < PED_SCALAR_EPSILON) {
        if (fabsf(pA->v[0]) <= fabsf(pA->v[1]) && fabsf(pA->v[0]) <= fabsf(pA->v[2])) {
            BrVector3Cross(pDest, pA, &g_Ped_x_unit_vector);
        } else if (fabsf(pA->v[1]) <= fabsf(pA->v[0]) && fabsf(pA->v[1]) <= fabsf(pA->v[2])) {
            BrVector3Cross(pDest, pA, &g_Ped_y_unit_vector);
        } else {
            BrVector3Cross(pDest, pA, &g_Ped_z_unit_vector);
        }
    }
}

__attribute__((noinline)) static void Ref_FUN_0045e020(br_vector3* pVertex, br_vector3* pSphere_start, br_vector3* pSphere_end, br_vector3* pSphere_direction, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar direction_x;
    br_scalar direction_y;
    br_scalar direction_z;
    br_scalar projection;
    br_scalar distance;
    br_scalar time;
    br_scalar length;
    br_scalar scale;
    br_scalar point_z;
    br_vector3 delta;
    br_scalar direction_squared;
    br_scalar projection_scalar;
    br_scalar distance_squared;
    br_scalar time_scalar;

    (void)pSphere_end;
    direction_y = pSphere_direction->v[1];
    direction_z = pSphere_direction->v[2];
    y = pVertex->v[1] - pSphere_start->v[1];
    z = pVertex->v[2] - pSphere_start->v[2];
    direction_x = pSphere_direction->v[0];
    x = pVertex->v[0] - pSphere_start->v[0];
    delta.v[0] = x;
    delta.v[1] = y;
    delta.v[2] = z;
    direction_squared = (direction_y * direction_y + direction_z * direction_z) + direction_x * direction_x;
    projection = ((direction_z * delta.v[2] + pSphere_direction->v[1] * delta.v[1])
        + pSphere_direction->v[0] * delta.v[0]) / direction_squared;
    projection_scalar = projection;
    distance = ((x * delta.v[0] + y * delta.v[1]) + z * delta.v[2]) - (projection * projection_scalar) * direction_squared;
    distance_squared = distance;
    if (distance_squared > pSphere->radius_squared) {
        return;
    }
    time = projection_scalar - sqrtf((pSphere->radius_squared - distance_squared) / direction_squared);
    time_scalar = time;
    if (!(time >= 0.0f) || time_scalar > 1.0f) {
        return;
    }
    pPoint->v[0] = pVertex->v[0];
    pPoint->v[1] = pVertex->v[1];
    point_z = pVertex->v[2];
    pPoint->v[2] = point_z;
    direction_y = pSphere_direction->v[1] * time_scalar;
    direction_x = pSphere_direction->v[0] * time_scalar;
    direction_z = pSphere_direction->v[2] * time_scalar;
    direction_x += pSphere_start->v[0];
    direction_y += pSphere_start->v[1];
    direction_z += pSphere_start->v[2];
    x = pPoint->v[0] - direction_x;
    y = pPoint->v[1] - direction_y;
    z = point_z - direction_z;
    length = sqrtf((x * x + y * y) + z * z);
    if (length > 2.3841858e-7f) {
        scale = 1.0 / length;
        pNormal->v[0] = scale * x;
        pNormal->v[1] = scale * y;
        pNormal->v[2] = scale * z;
    } else {
        pNormal->v[0] = 1.0f;
        pNormal->v[1] = 0.0f;
        pNormal->v[2] = 0.0f;
    }
    *pT = time_scalar;
}
