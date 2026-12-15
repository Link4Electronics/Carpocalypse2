/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static intptr_t Ref_SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pData) {
    tUser_crush_data* user_crush_data = pActor->user;
    tCar_crush_buffer_entry* crush_data;
    br_model* model;
    tSoftnessOfNearestPointCB_Context* context;
    const br_vector3* point;
    br_vector3 delta_point;
    float dist_bb_min;
    float dist_bb_max;
    float dist_bb_diagonal;
    float dist_p;
    int i;

    if (user_crush_data == NULL) {
        return 0;
    }
    crush_data = user_crush_data->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    model = user_crush_data->models[0];
    if (model == NULL) {
        return 0;
    }
    context = pData;
    point = context->point;
    BrVector3Sub(&delta_point, point, pPoint);
    dist_bb_diagonal = Vector3DistanceSquared(&model->bounds.max, &model->bounds.min);
    dist_bb_min = Vector3DistanceSquared(&delta_point, &model->bounds.min);
    dist_bb_max = Vector3DistanceSquared(&delta_point, &model->bounds.max);
    dist_p = dist_bb_min > dist_bb_max ? dist_bb_min : dist_bb_max;
    if (!((double)dist_p - dist_bb_diagonal > context->distance)) {
        for (i = 0; i < model->nvertices; i++) {
            float d;

            d = Vector3DistanceSquared(&model->vertices[i].p, &delta_point);
            if (!(d >= context->distance)) {
                context->distance = d;
                context->softness_factor = crush_data->softness_factor;
            }
        }
    }
    return 0;
}

__attribute__((noinline)) static void Ref_FUN_0045d5e0(tCollision_shape_sphere_data* pSphere1, tCollision_shape_sphere_data* pSphere2, br_vector3* pStart, br_vector3* pEnd, br_vector3* pNormal, float* pFactor) {
    float* start_values;
    float* end_values;
    float delta_x;
    float delta_y;
    float delta_z;
    float delta_length_squared;
    float center_delta_x;
    float center_delta_y;
    float center_delta_z;
    float radius_sum;
    float projection;
    float perpendicular_distance_squared;
    float normal_length;
    float scale;

    start_values = pStart->v;
    end_values = pEnd->v;
    *pFactor = 100.0f;
    delta_x = end_values[0] - start_values[0];
    delta_y = end_values[1] - start_values[1];
    delta_z = end_values[2] - start_values[2];
    delta_length_squared = delta_z * delta_z + delta_y * delta_y + delta_x * delta_x;
    center_delta_x = start_values[0] - pSphere1->center.v[0];
    center_delta_y = start_values[1] - pSphere1->center.v[1];
    center_delta_z = start_values[2] - pSphere1->center.v[2];
    radius_sum = pSphere1->radius + pSphere2->radius;

    if (gDouble_00589fd8 <= delta_length_squared) {
        projection = -((center_delta_z * delta_z + center_delta_y * delta_y + center_delta_x * delta_x)
            / delta_length_squared);
        perpendicular_distance_squared = center_delta_z * center_delta_z
            + center_delta_y * center_delta_y + center_delta_x * center_delta_x
            - projection * projection * delta_length_squared;
        if (!((radius_sum - gDouble_00589fe0) * (radius_sum - gDouble_00589fe0) >= perpendicular_distance_squared)) {
            return;
        }
        if (perpendicular_distance_squared > radius_sum * radius_sum) {
            goto point_collision;
        }
        projection -= sqrtf((radius_sum * radius_sum - perpendicular_distance_squared) / delta_length_squared);
        if (!(gUNK_00589fac <= projection && projection <= gUNK_00589fb0)) {
            goto point_collision;
        }
        center_delta_x = delta_x * -projection - center_delta_x;
        center_delta_y = delta_y * -projection - center_delta_y;
        center_delta_z = delta_z * -projection - center_delta_z;
        normal_length = sqrtf(center_delta_x * center_delta_x
            + center_delta_z * center_delta_z + center_delta_y * center_delta_y);
        *pFactor = projection;
        pNormal->v[0] = center_delta_x;
        pNormal->v[1] = center_delta_y;
        pNormal->v[2] = center_delta_z;
        if (gUNK_00589fc4 < normal_length) {
            scale = (float)(gDouble_00589fe8 / normal_length);
            pNormal->v[0] = scale * center_delta_x;
            pNormal->v[1] = scale * center_delta_y;
            pNormal->v[2] = scale * center_delta_z;
        } else {
            pNormal->v[0] = 1.0f;
            pNormal->v[1] = 0.0f;
            pNormal->v[2] = 0.0f;
        }
        return;
    }
point_collision:
    PointSphereCollision(&pSphere1->center, pEnd, radius_sum, pNormal, pFactor);
}

__attribute__((noinline)) static int Ref_LineSphereColl(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    br_vector3 offset;
    br_vector3 direction;
    double x;
    double y;
    double z;
    double squared;
    float offset_squared;
    float direction_squared;
    double projection;
    double perpendicular;
    float t;
    double point_x;
    double point_y;
    double point_z;
    double length;
    double scale;

    x = (double)pSphere->center.v[0] - pStart->v[0];
    y = (double)pSphere->center.v[1] - pStart->v[1];
    z = (double)pSphere->center.v[2] - pStart->v[2];
    offset.v[0] = FinterayScalar(x);
    offset.v[1] = FinterayScalar(y);
    offset.v[2] = FinterayScalar(z);
    squared = (x * FinterayShapeLoadScalar(&offset.v[0]) + y * FinterayShapeLoadScalar(&offset.v[1])) + FinterayShapeLoadScalar(&offset.v[2]) * FinterayShapeLoadScalar(&offset.v[2]);
    offset_squared = FinterayScalar(squared);
    if (!(squared >= pSphere->radius_squared)) {
        return -1;
    }
    x = (double)pEnd->v[0] - pStart->v[0];
    y = (double)pEnd->v[1] - pStart->v[1];
    z = (double)pEnd->v[2] - pStart->v[2];
    direction.v[0] = FinterayScalar(x);
    direction.v[1] = FinterayScalar(y);
    direction.v[2] = FinterayScalar(z);
    squared = (x * FinterayShapeLoadScalar(&direction.v[0]) + y * FinterayShapeLoadScalar(&direction.v[1])) + FinterayShapeLoadScalar(&direction.v[2]) * FinterayShapeLoadScalar(&direction.v[2]);
    direction_squared = FinterayScalar(squared);
    if (!(squared >= 1e-6)) {
        return 0;
    }
    projection = ((FinterayShapeLoadScalar(&offset.v[0]) * FinterayShapeLoadScalar(&direction.v[0]) + FinterayShapeLoadScalar(&offset.v[1]) * FinterayShapeLoadScalar(&direction.v[1])) + FinterayShapeLoadScalar(&offset.v[2]) * FinterayShapeLoadScalar(&direction.v[2])) / FinterayShapeLoadScalar(&direction_squared);
    perpendicular = FinterayShapeLoadScalar(&offset_squared) - projection * projection * FinterayShapeLoadScalar(&direction_squared);
    if (perpendicular > pSphere->radius_squared) {
        return 0;
    }
    t = FinterayScalar(projection - sqrt(((double)pSphere->radius_squared - perpendicular) / FinterayShapeLoadScalar(&direction_squared)));
    FinterayBoxStoreScalar(pT, &t);
    if (!(t >= 0.0f) || t > 1.0f) {
        return 0;
    }
    point_x = FinterayShapeLoadScalar(&direction.v[0]) * t + pStart->v[0];
    point_y = FinterayShapeLoadScalar(&direction.v[1]) * t;
    point_z = FinterayShapeLoadScalar(&direction.v[2]) * t;
    pPoint->v[0] = FinterayScalar(point_x);
    pPoint->v[1] = FinterayScalar(point_y + pStart->v[1]);
    pPoint->v[2] = FinterayScalar(point_z + pStart->v[2]);
    if (pNormal != NULL) {
        pNormal->v[0] = FinterayScalar(FinterayShapeLoadScalar(&pSphere->center.v[0]) - FinterayShapeLoadScalar(&pPoint->v[0]));
        pNormal->v[1] = FinterayScalar(FinterayShapeLoadScalar(&pSphere->center.v[1]) - FinterayShapeLoadScalar(&pPoint->v[1]));
        z = FinterayShapeLoadScalar(&pSphere->center.v[2]) - FinterayShapeLoadScalar(&pPoint->v[2]);
        x = FinterayShapeLoadScalar(&pNormal->v[0]);
        y = FinterayShapeLoadScalar(&pNormal->v[1]);
        length = sqrt((x * x + y * y) + z * FinterayScalar(z));
        pNormal->v[2] = FinterayScalar(z);
        if (length > 2.3841858e-7f) {
            scale = 1.0 / length;
            y = FinterayShapeLoadScalar(&pNormal->v[1]);
            z = FinterayShapeLoadScalar(&pNormal->v[2]);
            pNormal->v[0] = FinterayScalar(scale * FinterayShapeLoadScalar(&pNormal->v[0]));
            pNormal->v[1] = FinterayScalar(y * scale);
            pNormal->v[2] = FinterayScalar(z * scale);
        } else {
            pNormal->v[0] = 1.0f;
            pNormal->v[1] = 0.0f;
            pNormal->v[2] = 0.0f;
        }
    }
    return 1;
}
