/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_SetPedXZDirection(tPedestrian* pPed, br_vector3* pDir, float pArg3, tU32 pTime) {
    tPed_cache_006944c0* ped_cache;
    tPed_face_cache_0x34* face_cache;
    tPed_character_instance* character;
    tPhysics_object* collision_info;
    br_vector3 direction_work[2];
    float length;
    float scale;
    float turn_duration;
    float turn_speed;
    int row;

    face_cache = pPed->field_0x0c->field_0xb0;
    if (face_cache == NULL) {
        return;
    }
    if (face_cache->field_0x30 == NULL) {
        return;
    }

    DRVector3SafeCross(&direction_work[0], &y_unit_vector, pDir);
    DRVector3SafeCross(&direction_work[1], &direction_work[0], &face_cache->field_0x30->normal);
    length = sqrtf(direction_work[1].v[0] * direction_work[1].v[0]
            + direction_work[1].v[1] * direction_work[1].v[1]
            + direction_work[1].v[2] * direction_work[1].v[2]);
    if (length > gPed_direction_length_epsilon) {
        scale = (float)(gPed_kill_min_height / length);
        direction_work[0].v[0] = scale * direction_work[1].v[0];
        direction_work[0].v[1] = scale * direction_work[1].v[1];
        direction_work[0].v[2] = scale * direction_work[1].v[2];
    } else {
        direction_work[0].v[0] = 1.0f;
        direction_work[0].v[1] = 0.0f;
        direction_work[0].v[2] = 0.0f;
    }

    if (pPed->field_0x0c->field_0x6c != 0
            && (pPed->field_0x0c->field_0x48.v[1] * direction_work[0].v[1]
                + pPed->field_0x0c->field_0x48.v[2] * direction_work[0].v[2]
                + pPed->field_0x0c->field_0x48.v[0] * direction_work[0].v[0]) > gPed_direction_hold_dot) {
        return;
    }

    pPed->field_0x0c->field_0x48.v[0] = direction_work[0].v[0];
    pPed->field_0x0c->field_0x48.v[1] = direction_work[0].v[1];
    pPed->field_0x0c->field_0x48.v[2] = direction_work[0].v[2];
    character = pPed->character;
    ped_cache = pPed->field_0x0c;
    if (pArg3 != gConst_replay_rate_zero) {
        BrVector3Copy(&ped_cache->field_0x54, &ped_cache->field_0x48);
        ped_cache->field_0x6c = pTime;
        turn_speed = sqrtf(character->field_0xd8.v[0] * character->field_0xd8.v[0]
                + character->field_0xd8.v[1] * character->field_0xd8.v[1]
                + character->field_0xd8.v[2] * character->field_0xd8.v[2]);
        turn_duration = (pArg3 / turn_speed) * (tS16)character->field_0x1e;
        turn_duration *= gPed_turn_seconds_per_frame;
        if (turn_duration > gPed_kill_relative_speed_ratio) {
            turn_duration = gPed_kill_relative_speed_ratio;
        }
        ped_cache->field_0x70 = (tU32)((double)pTime - (double)(turn_duration * gPed_milliseconds_scale));
        ped_cache->field_0x60 = character->field_0xc0;
        return;
    }

    ped_cache->field_0x6c = 0;
    if ((character->field_0x14 & 1) != 0) {
        collision_info = character->personality->form->simple_physicing[(tU8)character->field_0x5].collision_info;
    } else {
        collision_info = GetRootObject(character);
    }
    if (gAction_replay_mode == 0 || gBOOL_00744804 != 0) {
        if ((character->field_0x14 & 4) == 0 && gProgram_state.racing != 0) {
            PipeSinglePedDir((character->ped->field_0x06 << 16) | (character->ped - gPedestrian_array),
                    &ped_cache->field_0x48);
        }
        SetCharacterDirection(character, &ped_cache->field_0x48, &character->field_0xcc);
        if (gProgram_state.racing != 0
                && ORIENTATION_CHANGED(&collision_info->transform_matrix, &collision_info->actor->t.t.mat, gPed_matrix_orientation_threshold)) {
            for (row = 0; row < 9; row++) {
                ((float*)collision_info->transform_matrix.m)[row] = ((float*)collision_info->actor->t.t.mat.m)[row];
            }
            collision_info->flags |= 0x100;
        }
    }
}
