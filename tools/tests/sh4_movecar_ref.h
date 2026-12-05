/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_MoveAndCollideCar(tCar_spec* pCar, br_scalar pDt) {
    br_scalar wheel_spin_force;
    br_scalar ts;
    int new_gear;
    br_vector3 v;
    br_scalar scale;
    br_scalar k;
    int i;

    if (pCar->dt >= 0.f) {
        pDt = pCar->dt;
    }
    if (pDt == 0.f) {
        return;
    }
    if (gCar_flying && pCar == gCar_to_view) {
        return;
    }

    pCar->new_skidding = 0;
    if (pCar->collision_info->water_d != 10000.f) {
        TestAutoSpecialVolume(pCar->collision_info);
    }
    MungeSpecialVolume(pCar->collision_info);
    BrVector3Scale((br_vector3*)&pCar->car_master_actor->t.t.mat.m[3],
        (br_vector3*)&pCar->car_master_actor->t.t.mat.m[3], WORLD_SCALE);

    if (pCar->field_0x18c8 != 0) {
        if (pCar->collision_info->disable_move_rotate == 0) {
            k = pDt * 10.f;
            if (pCar->collision_info->last_special_volume != NULL) {
                k *= pCar->collision_info->last_special_volume->gravity_multiplier;
                pCar->collision_info->v.v[1] = pCar->collision_info->v.v[1] - k * (1.0 / 6.9);
            } else {
                pCar->collision_info->v.v[1] = pCar->collision_info->v.v[1] - k * (1.0 / 6.9);
            }
        }
        if (pCar->field_0x18c8 == 2) {
            BrMatrix34TApplyV(&v, (br_vector3*)&gCamera->t.t.mat,
                &pCar->collision_info->actor->t.t.mat);
            scale = BR_LENGTH3(v.v[0], v.v[1], v.v[2]);
            if (scale > BR_SCALAR_EPSILON * 2) {
                scale = gZero / scale;
                v.v[0] = v.v[0] * scale;
                v.v[1] = v.v[1] * scale;
                v.v[2] = v.v[2] * scale;
            } else {
                v.v[0] = 1.f;
                v.v[1] = 0.f;
                v.v[2] = 0.f;
            }
            if (pCar->keys.dec) {
                pCar->collision_info->omega.v[0] += v.v[0];
                pCar->collision_info->omega.v[1] += v.v[1];
                pCar->collision_info->omega.v[2] += v.v[2];
            }
            if (pCar->keys.acc) {
                pCar->collision_info->omega.v[0] -= v.v[0];
                pCar->collision_info->omega.v[1] -= v.v[1];
                pCar->collision_info->omega.v[2] -= v.v[2];
            }
            scale = BR_LENGTH3(pCar->collision_info->velocity_car_space.v[0],
                pCar->collision_info->velocity_car_space.v[1],
                pCar->collision_info->velocity_car_space.v[2]);
            if (scale > BR_SCALAR_EPSILON * 2) {
                scale = gZero / scale;
                ts = pCar->collision_info->velocity_car_space.v[0];
                v.v[0] = ts * scale;
                ts = pCar->collision_info->velocity_car_space.v[1];
                v.v[1] = ts * scale;
                ts = pCar->collision_info->velocity_car_space.v[2];
                v.v[2] = ts * scale;
            } else {
                v.v[0] = 1.f;
                v.v[1] = 0.f;
                v.v[2] = 0.f;
            }
            if (pCar->keys.right) {
                pCar->collision_info->omega.v[0] += v.v[0];
                pCar->collision_info->omega.v[1] += v.v[1];
                pCar->collision_info->omega.v[2] += v.v[2];
            }
            if (pCar->keys.left) {
                pCar->collision_info->omega.v[0] -= v.v[0];
                pCar->collision_info->omega.v[1] -= v.v[1];
                pCar->collision_info->omega.v[2] -= v.v[2];
            }
            if (pCar->keys.brake) {
                pCar->collision_info->omega.v[0] = 0.f;
                pCar->collision_info->omega.v[1] = 0.f;
                pCar->collision_info->omega.v[2] = 0.f;
            }
        }
    } else if (pCar == NULL || pCar->driver < eDriver_net_human) {
        CalcForce(pCar, pDt);
    } else {
        if (gCar_flying && pCar->driver == eDriver_local_human) {
            pCar->acc_force = 0.f;
        } else {
            CalcEngineForce(pCar, pDt);
        }
        CalcForce(pCar, pDt);

        ts = -BrVector3Dot(&pCar->collision_info->v, (br_vector3*)&pCar->car_master_actor->t.t.mat.m[2]) * 6.9;
        pCar->target_revs = (pCar->gear == 0) ? 0.f : (float)(ts / pCar->speed_revs_ratio / (double)pCar->gear);
        if (pCar->target_revs < 0.f) {
            pCar->target_revs = 0.f;
            pCar->gear = 0;
        }
        if (!pCar->number_of_wheels_on_ground || ((pCar->wheel_slip & 2) + 1) != 0 || !pCar->gear) {
            if (!pCar->number_of_wheels_on_ground) {
                wheel_spin_force = pCar->torque * pCar->force_torque_ratio;
            } else {
                wheel_spin_force = pCar->torque * pCar->force_torque_ratio
                    - pCar->gear * pCar->acc_force;
            }
            if (pCar->gear == 0) {
                if (pCar->revs > gF1000 && !pCar->keys.brake
                        && (pCar->keys.acc || pCar->joystick.acc > 0)
                        && gCountdown == 0) {
                    new_gear = pCar->keys.backwards ? -1 : 1;
                    pCar->gear = new_gear;
                    pCar->target_revs = ts / pCar->speed_revs_ratio / (double)new_gear;
                }
                wheel_spin_force = pCar->torque * pCar->force_torque_ratio;
            } else if (pCar->gear < 2 && (pCar->keys.dec || pCar->joystick.dec > 0)
                    && fabsf(ts) < 1.f && pCar->revs > gF1000) {
                pCar->gear = -pCar->gear;
            }
            pCar->revs = pCar->revs
                - wheel_spin_force / pCar->force_torque_ratio * pDt * -5000.;
            if (pCar->traction_control && wheel_spin_force > 0.f) {
                if (pCar->revs > pCar->target_revs && pCar->gear != 0
                        && pCar->target_revs > gF1000) {
                    pCar->revs = pCar->target_revs;
                }
            }
            if (pCar->revs <= 0.f) {
                pCar->revs = 0.f;
            }
        }
        while ((pCar->wheel_slip & 2) == 0 && pCar->target_revs > 6000.f
                && pCar->gear < pCar->max_gear && pCar->gear > 0
                && !pCar->just_changed_gear) {
            pCar->target_revs = pCar->target_revs * pCar->gear / (pCar->gear + 1);
            pCar->gear++;
        }
        while (pCar->gear > 1 && pCar->target_revs < 3000.f
                && !pCar->just_changed_gear) {
            pCar->target_revs = pCar->target_revs * pCar->gear / (pCar->gear - 1);
            pCar->gear--;
        }
        if (pCar->revs < 200.f && pCar->target_revs < 200.f && pCar->gear <= 1
                && !pCar->keys.acc && pCar->joystick.acc <= 0
                && !pCar->just_changed_gear) {
            pCar->gear = 0;
        }
        if (pCar->just_changed_gear && pCar->revs < 6000.f && pCar->revs > 200.f
                && (pCar->gear < 2 || pCar->revs >= 3000.f)) {
            pCar->just_changed_gear = 0;
        }
        if (pCar->revs >= 6000.f && (pCar->keys.acc || pCar->joystick.acc > 0)) {
            pCar->just_changed_gear = 0;
        }
    }

    BrVector3InvScale((br_vector3*)&pCar->car_master_actor->t.t.mat.m[3],
        (br_vector3*)&pCar->car_master_actor->t.t.mat.m[3], WORLD_SCALE);
    BrMatrix34ApplyP(&pCar->pos, &pCar->collision_info->cmpos,
        &pCar->collision_info->transform_matrix);
    for (i = 0; i < 4; i++) {
        SkidMark(pCar, i);
    }
}
