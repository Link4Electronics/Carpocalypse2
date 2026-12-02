static float C2_HOOK_FASTCALL FinterayScalar(double value) {
    volatile float scalar = (float)value;
    return scalar;
}

static br_scalar C2_HOOK_FASTCALL FinterayEdgeScalar(double value) {
    br_scalar scalar = FinterayScalar(value);
    br_uint_32 bits;
    volatile br_uint_32 stored;
    memcpy(&bits, &scalar, sizeof(bits));
    stored = bits;
    bits = stored;
    memcpy(&scalar, &bits, sizeof(scalar));
    return scalar;
}

static double C2_HOOK_FASTCALL FinterayShapeLoadScalar(const br_scalar* input) {
    return *(const volatile br_scalar*)input;
}

static int C2_HOOK_FASTCALL FinterayBoxNaN(double value) {
    union { double value; tU32 words[2]; } bits;
    bits.value = value;
    return (bits.words[1] & 0x7ff00000u) == 0x7ff00000u && ((bits.words[1] & 0xfffffu) != 0 || bits.words[0] != 0);
}

static void C2_HOOK_FASTCALL FinterayBoxCopyScalar(br_scalar* output, const br_scalar* input) {
    tU32 value;
    memcpy(&value, input, sizeof(value));
    memcpy(output, &value, sizeof(value));
}

static int C2_HOOK_FASTCALL FinteraySphereFacePoint(tFace_ref* face, const volatile br_vector3* normal, const volatile br_vector3* point) {
    int axis;
    int axis_0;
    int axis_1;
    volatile br_scalar u0;
    volatile br_scalar v0;
    volatile br_scalar v1;
    volatile br_scalar v2;
    volatile br_scalar u2_scalar;
    volatile br_scalar du_scalar;
    volatile br_scalar dv;
    volatile br_scalar product_1;
    volatile br_scalar product_2;
    volatile br_scalar numerator;
    volatile br_scalar denominator;
    volatile br_scalar beta;
    double u1;
    double u2;
    double du;
    double n;
    double d;
    double ratio;

    axis = !(fabs(normal->v[0]) >= fabs(normal->v[1]));
    if (!(fabs(normal->v[axis]) >= fabs(normal->v[2]))) {
        axis = 2;
    }
    axis_0 = axis == 0 ? 1 : 0;
    axis_1 = axis == 2 ? 1 : 2;
    u0 = face->v[0].v[axis_1];
    v0 = face->v[0].v[axis_0];
    u2 = (double)face->v[2].v[axis_1] - u0;
    u1 = (double)face->v[1].v[axis_1] - u0;
    v1 = FinterayEdgeScalar((double)face->v[1].v[axis_0] - v0);
    v2 = FinterayEdgeScalar((double)face->v[2].v[axis_0] - v0);
    u2_scalar = FinterayEdgeScalar(u2);
    product_2 = FinterayEdgeScalar(u2 * v1);
    product_1 = FinterayEdgeScalar(u1 * v2);
    du = (double)point->v[axis_1] - u0;
    du_scalar = FinterayEdgeScalar(du);
    dv = FinterayEdgeScalar((double)point->v[axis_0] - v0);
    d = u2 * v1 - product_1;
    denominator = FinterayEdgeScalar(d);
    n = du * v1 - u1 * dv;
    numerator = FinterayEdgeScalar(n);
    if (!(fabs(n) <= fabs(d) * 1.0001) || FinterayBoxNaN(denominator) || denominator == 0.0f) {
        return 0;
    }
    ratio = (double)numerator / denominator;
    beta = FinterayEdgeScalar(ratio);
    if (!(ratio >= -0.0001)) {
        return 0;
    }
    d = (double)product_1 - product_2;
    denominator = FinterayEdgeScalar(d);
    n = (double)du_scalar * v2 - u2_scalar * (double)dv;
    numerator = FinterayEdgeScalar(n);
    if (!(fabs(n) <= fabs(d) * 1.0001) || FinterayBoxNaN(denominator) || denominator == 0.0f) {
        return 0;
    }
    ratio = (double)numerator / denominator;
    return ratio >= -0.0001 && !FinterayBoxNaN(ratio) && !(beta + ratio > 1.0001);
}

/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_SphereFaceCollide(tFace_ref* pFace, br_vector3* pStart, br_vector3* pEnd, br_scalar pRadius, void* pUnused_point, br_vector3* pNormal, br_scalar* pT) {
    br_material* material;
    volatile br_vector3 normal;
    volatile br_vector3 center;
    volatile br_vector3 point;
    volatile br_scalar start_scalar;
    volatile br_scalar time;
    volatile br_scalar plane_offset;
    double distance;
    double end_distance;
    double ratio;
    double x;
    double y;
    double z;

    (void)pUnused_point;
    *pT = 100.0f;
    material = pFace->material;
    if (material != NULL && material->identifier != NULL
        && (material->identifier[0] == '!' || material->identifier[0] == '>' || material->identifier[0] == '?')) {
        return;
    }
    distance = ((FinterayShapeLoadScalar(&pFace->normal.v[0]) * pStart->v[0]
        + (double)pStart->v[1] * pFace->normal.v[1]) + (double)pStart->v[2] * pFace->normal.v[2]) - pFace->d;
    start_scalar = FinterayEdgeScalar(distance);
    if (!(distance >= 0.0)) {
        if (start_scalar > -(double)pRadius && !FinterayBoxNaN(start_scalar) && !FinterayBoxNaN(pRadius)) {
            return;
        }
        if (material == NULL || !(material->flags & BR_MATF_TWO_SIDED)) {
            return;
        }
        normal.v[1] = FinterayEdgeScalar(-FinterayShapeLoadScalar(&pFace->normal.v[1]));
        normal.v[2] = FinterayEdgeScalar(-FinterayShapeLoadScalar(&pFace->normal.v[2]));
        normal.v[0] = FinterayEdgeScalar(-FinterayShapeLoadScalar(&pFace->normal.v[0]));
        end_distance = (((double)pEnd->v[2] * normal.v[2] + (double)pEnd->v[1] * normal.v[1])
            + normal.v[0] * (double)pEnd->v[0]) + pFace->d;
    } else {
        if (!(start_scalar >= pRadius)) {
            return;
        }
        normal.v[2] = FinterayEdgeScalar(FinterayShapeLoadScalar(&pFace->normal.v[2]));
        normal.v[1] = pFace->normal.v[1];
        normal.v[0] = FinterayEdgeScalar(FinterayShapeLoadScalar(&pFace->normal.v[0]));
        end_distance = (((double)pEnd->v[2] * normal.v[2] + (double)pEnd->v[1] * normal.v[1])
            + normal.v[0] * (double)pEnd->v[0]) - pFace->d;
    }
    if (FinterayBoxNaN(end_distance) || FinterayBoxNaN(pRadius) || !(end_distance <= (double)pRadius + 0.002)) {
        return;
    }
    ratio = ((double)pRadius - start_scalar) / (end_distance - start_scalar);
    time = FinterayEdgeScalar(ratio);
    if (!FinterayBoxNaN(ratio) && ratio > 1.0) {
        time = 1.0f;
    }
    if (time < 0.0f || FinterayBoxNaN(time)) {
        time = 0.0f;
    }
    x = ((double)pEnd->v[0] - pStart->v[0]) * time + pStart->v[0];
    y = ((double)pEnd->v[1] - pStart->v[1]) * time + pStart->v[1];
    z = ((double)pEnd->v[2] - pStart->v[2]) * time + pStart->v[2];
    center.v[0] = FinterayEdgeScalar(x);
    center.v[1] = FinterayEdgeScalar(y);
    center.v[2] = FinterayEdgeScalar(z);
    plane_offset = FinterayEdgeScalar((((double)pFace->v[0].v[0] - center.v[0]) * normal.v[0]
        + ((double)pFace->v[0].v[1] - center.v[1]) * normal.v[1]) + ((double)pFace->v[0].v[2] - center.v[2]) * normal.v[2]);
    point.v[0] = FinterayEdgeScalar(normal.v[0] * (double)plane_offset + center.v[0]);
    point.v[1] = FinterayEdgeScalar(normal.v[1] * (double)plane_offset + center.v[1]);
    point.v[2] = FinterayEdgeScalar(normal.v[2] * (double)plane_offset + center.v[2]);
    if (FinteraySphereFacePoint(pFace, &normal, &point)) {
        *pT = time;
        FinterayBoxCopyScalar(&pNormal->v[1], (const br_scalar*)&normal.v[1]);
        pNormal->v[0] = FinterayEdgeScalar(normal.v[0]);
        FinterayBoxCopyScalar(&pNormal->v[2], (const br_scalar*)&normal.v[2]);
    }
}
