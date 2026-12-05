/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_ProcessPursueAndTwat(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    tPursue_car_data* data = &pOpponent_spec->pursue_car_data;
    tCar_spec* car = pOpponent_spec->car_spec;
    tCar_spec* pursuee;
    br_vector3* pos;
    br_vector3 delta;
    br_vector3 rel_v;
    br_vector3 direction;
    br_vector3 intersect;
    br_scalar distance;
    br_scalar rel_speed;
    br_scalar ratio;
    tU32 now = gTime_stamp_for_this_munging;
    tS16 section;
    int i;

    switch (pCommand) {
    case ePOC_start:
        for (i = 0; i < 2; i++) {
            data->direct_line_nodes[i].number_of_sections = 1;
            data->direct_line_nodes[i].sections[0] = 10000;
            data->direct_line_section.node_indices[i] = 10000 + i;
            data->direct_line_section.min_speed[i] = 0;
            data->direct_line_section.max_speed[i] = 0xff;
        }
        data->direct_line_section.width = 0.5f;
        data->direct_line_section.type = 0;
        data->start_backup_time = 0;
        data->time_of_next_visibility_check = 0;
        data->time_pursuee_last_visible = 0;
        data->time_last_twatted_em = 0;
        data->time_last_away_from_pursuee = now;
        data->state = 0;
        return;
    case ePOC_run:
        break;
    default:
        return;
    }

    if (CAR_SPEC_IS_ROZZER(car) && pOpponent_spec->distance_from_home > gOppo_pursuit_precinct_distance) {
        NewObjective(pOpponent_spec, eOOT_return_to_start);
        return;
    }
    data->direct_line_section.length = pOpponent_spec->player_to_oppo_d > gOppo_pursuit_near_distance
        ? pOpponent_spec->player_to_oppo_d : gOppo_pursuit_near_distance;
    if (pOpponent_spec->player_to_oppo_d > gOppo_pursuit_near_distance) {
        data->time_last_away_from_pursuee = now;
    }
    if (pOpponent_spec->field_0xb4 != 3 && gOpponents[pOpponent_spec->index].psyche.grudge_against_player < 15) {
        pOpponent_spec->new_objective_required = 1;
        switch (pOpponent_spec->current_objective) {
        case eOOT_complete_race:
            gNum_of_opponents_completing_race--;
            break;
        case eOOT_pursue_and_twat:
            gNum_of_opponents_pursuing--;
            break;
        case eOOT_get_near_player:
            gNum_of_opponents_getting_near--;
            break;
        default:
            break;
        }
        return;
    }

    /* states: 1 follow the pursuee's trail, 2 drive straight at them, 3 back off */
    pursuee = data->pursuee;
    pos = &car->car_master_actor->t.t.translate.t;
    if (data->state != 3) {
        if (now > data->time_last_twatted_em + 1000 && now < data->time_last_twatted_em + 3000
                && BrVector3Length(&pursuee->collision_info->v) < gOppo_pursuit_stationary_speed) {
            data->start_backup_time = now;
            data->state = 3;
        } else if (now > data->time_last_away_from_pursuee + 7000 && now > data->time_last_twatted_em + 7000
                && now > data->start_backup_time + 10000) {
            data->start_backup_time = now;
            data->state = 3;
        } else {
            if (pOpponent_spec->cheating) {
                if (pOpponent_spec->player_to_oppo_d < gOppo_pursuit_cheat_distance
                        && PointVisibleFromHere(&pursuee->car_master_actor->t.t.translate.t, pos)) {
                    data->time_pursuee_last_visible = now;
                } else {
                    data->time_pursuee_last_visible = 0;
                }
            } else if (pOpponent_spec->player_in_view_now
                    || (now > data->time_of_next_visibility_check
                        && pOpponent_spec->player_to_oppo_d < gOppo_pursuit_sight_distance
                        && PointVisibleFromHere(&pursuee->car_master_actor->t.t.translate.t, pos))) {
                data->time_pursuee_last_visible = now;
                data->time_of_next_visibility_check = now + 900;
            }
            if (now < data->time_pursuee_last_visible + 3000) {
                if (data->state != 2) {
                    data->state = 2;
                    ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 1, 0);
                }
            } else {
                if (pursuee->my_trail.number_of_nodes < 2) {
                    NewObjective(pOpponent_spec, eOOT_get_near_player);
                    return;
                }
                if (data->state != 1) {
                    section = FindNearestGeneralSection(pursuee, pos, &direction, &intersect, &distance);
                    data->state = 1;
                    if (distance > gOppo_pursuit_trail_distance || section == -1) {
                        NewObjective(pOpponent_spec, eOOT_get_near_player);
                        return;
                    }
                    pOpponent_spec->follow_path_data.section_no = section;
                    ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 0, 0);
                }
            }
        }
    }

    switch (data->state) {
    case 1:
        if (pursuee->my_trail.nodes_shifted_this_frame) {
            if (pOpponent_spec->follow_path_data.section_no > 15000) {
                pOpponent_spec->follow_path_data.section_no--;
            } else {
                /* not on the trail yet: try to join it */
                section = FindNearestGeneralSection(pursuee, pos, &direction, &intersect, &distance);
                if (section == -1 || distance > gOppo_pursuit_trail_distance || !PointVisibleFromHere(&intersect, pos)) {
                    NewObjective(pOpponent_spec, eOOT_get_near_player);
                    return;
                }
                pOpponent_spec->follow_path_data.section_no = section;
                ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 0, 0);
            }
        }
        i = ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 0, 0);
        if (i == eFPR_given_up || i == eFPR_end_of_path) {
            NewObjective(pOpponent_spec, eOOT_get_near_player);
        }
        break;
    case 2:
        /* aim a straight section at where the pursuee is going to be */
        BrVector3Copy(&data->direct_line_nodes[0].pos, pos);
        BrVector3Sub(&delta, &pursuee->car_master_actor->t.t.translate.t, pos);
        BrVector3Sub(&rel_v, &pursuee->collision_info->v, &car->collision_info->v);
        distance = BrVector3Length(&delta);
        rel_speed = BrVector3Length(&rel_v);
        ratio = rel_speed < gOppo_pursuit_one ? gOppo_render_zero : distance / rel_speed * gOppo_pursuit_velocity_scale;
        BrVector3Scale(&data->direct_line_nodes[1].pos, &pursuee->collision_info->v, ratio);
        BrVector3Accumulate(&data->direct_line_nodes[1].pos, &pursuee->car_master_actor->t.t.translate.t);
        ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 1, distance < gOppo_pursuit_minimum_velocity_ratio);
        break;
    case 3:
        if (now > data->start_backup_time + 2200) {
            car->acc_force = 0.f;
            car->brake_force = car->collision_info->M * gOppo_pursuit_reverse_brake;
            if (now > data->start_backup_time + 3000) {
                car->brake_force = 0.f;
                data->state = 0;
            }
        } else {
            car->curvature = 0.f;
            car->brake_force = 0.f;
            car->acc_force = car->collision_info->M * gOppo_pursuit_reverse_acceleration;
        }
        break;
    default:
        break;
    }
}
