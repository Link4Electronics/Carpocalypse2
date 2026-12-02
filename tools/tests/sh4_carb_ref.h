/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_ControlCar4(tCar_spec* c, undefined4 pArg2, br_scalar dt) {

    CARPOCALYPSE2_THISCALL_UNUSED(pArg2);

    if (c->keys.left) {
        if (c->turn_speed < 0.f) {
            c->turn_speed = 0.f;
        }
        if (c->collision_info->velocity_car_space.v[2] > 0.f) {
            c->turn_speed += .25f * dt;
        } else if ((c->curvature >= 0.f && c->collision_info->omega.v[1] >= -.001f) || c->turn_speed != 0.f) {
            c->turn_speed += 25.f * dt * (0.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v))) * .25f;
        } else {
            c->turn_speed = 25.f * dt * (.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v)));
            if (c->collision_info->omega.v[1] < -.01f) {
                c->turn_speed -= .25f * dt * c->collision_info->omega.v[1];
            }
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > 0.f) {
            c->turn_speed = 0.f;
        }
        if (c->collision_info->velocity_car_space.v[2] > 0.f) {
            c->turn_speed -= .25f * dt;
        } else if ((c->curvature <= 0.f && c->collision_info->omega.v[1] <= .001f) || c->turn_speed != 0.f) {
            c->turn_speed -= 25.f * dt * (.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v))) * .25f;
        } else {
            c->turn_speed = -25.f * dt * (.05f / (5.f + WORLD_SCALE * BrVector3Length(&c->collision_info->v)));
            if (c->collision_info->omega.v[1] < -.01f) {
                c->turn_speed -= .25f * dt * c->collision_info->omega.v[1];
            }
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.f;
    } else if (fabsf(c->turn_speed) < fabsf(2.f * dt * c->curvature) && c->curvature * c->turn_speed < 0.f) {
        c->turn_speed = -(2.f * dt * c->curvature);
    }
    c->curvature += c->turn_speed;
    if (c->joystick.left > 0) {
        c->curvature = (float)c->joystick.left * (float)c->joystick.left / 4294967300.f * c->maxcurve;
    } else if (c->joystick.right >= 0) {
        c->curvature = -((float)c->joystick.right * (float)c->joystick.right / 4294967300.f) * c->maxcurve;
    }
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
}

__attribute__((noinline)) static void Ref_ControlCar5(tCar_spec* c, undefined4 arg2, br_scalar dt) {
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
            c->turn_speed = (float)(c->turn_speed + 0.01 * dt / 0.04f / 2.0 * 0.5);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed + time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) / 2.0f * gDouble_00589638);
        }
    }
    if (c->keys.right) {
        if (c->turn_speed > gFlyCarZero) {
            c->turn_speed = 0.0f;
        }
        if (c->curvature > gFlyCarZero) {
            c->turn_speed = (float)(c->turn_speed - 0.01 * dt / 0.04f / 2.0 * 0.5);
        } else {
            time_steps = dt / 0.04f;
            c->turn_speed = (float)(c->turn_speed - time_steps * (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * gFloat_00589650 * gDouble_00589638);
        }
    }
    if (!c->keys.left && !c->keys.right) {
        c->turn_speed = 0.0f;
        if (c->curvature < gFlyCarZero && !c->keys.holdw) {
            time_steps = dt / 0.04f;
            c->curvature = (float)(c->curvature + (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * time_steps / 2.0f * 4.0);
            if (c->curvature > gFlyCarZero) {
                c->curvature = 0.0f;
            }
        } else if (c->curvature > gFlyCarZero && !c->keys.holdw) {
            time_steps = dt / 0.04f;
            c->curvature = (float)(c->curvature - (0.05f / (5.0f + BrVector3Length(&c->collision_info->v))) * time_steps * gFloat_00589650 * 4.0);
            if (c->curvature < gFlyCarZero) {
                c->curvature = 0.0f;
            }
        }
    }
    c->curvature += c->turn_speed;
    if (c->curvature > c->maxcurve) {
        c->curvature = c->maxcurve;
    }
    if (c->curvature < -c->maxcurve) {
        c->curvature = -c->maxcurve;
    }
    c->keys.left = 1;
}
