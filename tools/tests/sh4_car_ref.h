/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_ControlCar2(tCar_spec* c, undefined4 arg2, br_scalar dt) {
    br_scalar time_steps;

    CARPOCALYPSE2_THISCALL_UNUSED(arg2);

    c->acc_force = 0.0f;
    if (c->keys.acc) {
        c->acc_force = gFloat_005896d8 * c->collision_info->M;
    }
    if (c->keys.dec) {
        c->acc_force = -(gFloat_005896d8 * c->collision_info->M);
    }
    if (c->keys.left) {
        if (c->turn_speed < gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature < gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed + 0.01 * dt / 0.04f / 2.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed += time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) / 2.0f;
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature > gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed - 0.01 * dt / 0.04f / 2.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed -= time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * gFloat_00589650;
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.0f;
    }
    c->curvature += c->turn_speed;
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
}

__attribute__((noinline)) static void Ref_ControlCar3(tCar_spec* c, undefined4 arg2, br_scalar dt) {
    br_scalar time_steps;

    CARPOCALYPSE2_THISCALL_UNUSED(arg2);

    if (c->keys.left) {
        if (c->turn_speed < gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature < gFlyCarZero || c->collision_info->omega.v[1] < gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed + 0.01 * dt / 0.04f / 2.0 * 3.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed + time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) / 2.0f * 0.75);
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature > gFlyCarZero || c->collision_info->omega.v[1] > gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed - 0.01 * dt / 0.04f / 2.0 * 3.0);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed - time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * gFloat_00589650 * 0.75);
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.0f;
    }
    c->curvature += c->turn_speed;
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
}

__attribute__((noinline)) static void Ref_SetCarSuspGiveAndHeight(tCar_spec* pCar, float pFront_give_factor, float pRear_give_factor, float pDamping_factor, float pExtra_front_height, float pExtra_rear_height) {
    float ratio;
    float front_give;
    float rear_give;
    float damping;
    float rear_min;
    float front_min;
    float min_value;

#define UNK_SUSPENION_FACTOR 5.0f

    front_give = pCar->susp_give * pFront_give_factor * WORLD_SCALE;
    rear_give = pCar->steerable_suspension_give * pRear_give_factor * WORLD_SCALE;
    damping = pCar->damping * pDamping_factor;
    ratio = fabsf((pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]) / (pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2]));
    pCar->sk[0] = (pCar->collision_info->M / (ratio + 1.0f)) * UNK_SUSPENION_FACTOR / rear_give;
    pCar->sb[0] = (pCar->collision_info->M / (ratio + 1.0f)) * sqrtf(UNK_SUSPENION_FACTOR) / sqrtf(rear_give);
    ratio = 1.0f / ratio;
    pCar->sk[1] = (pCar->collision_info->M / (ratio + 1.0f)) * UNK_SUSPENION_FACTOR / front_give;
    pCar->sb[1] = (pCar->collision_info->M / (ratio + 1.0f)) * sqrtf(UNK_SUSPENION_FACTOR) / sqrtf(front_give);

    pCar->sb[0] *= damping;
    pCar->sb[1] *= damping;
    pCar->susp_height[0] = pCar->ride_height + rear_give + pExtra_rear_height;
    pCar->susp_height[1] = pCar->ride_height + front_give + pExtra_front_height;

    rear_min = (pCar->wpos[0].v[1] - pCar->susp_height[0]) / WORLD_SCALE;
    front_min = (pCar->wpos[2].v[1] - pCar->susp_height[1]) / WORLD_SCALE;
    min_value = pCar->collision_info->bb1.min.v[1];
    min_value = MIN(min_value, rear_min);
    min_value = MIN(min_value, front_min);
    pCar->collision_info->bb2.min.v[1] = min_value;

#undef UNK_SUSPENION_FACTOR
}
