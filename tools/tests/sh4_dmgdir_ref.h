/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_DamageCarInDirection(tCar_spec* pCar, float* pPosition, float* pImpulse, int pCollision_with_car) {
    br_bounds3 bounds;
    float impact_strength;
    float x_from_min;
    float x_from_max;
    float y_from_min;
    float y_from_max;
    float z_from_min;
    float z_from_max;
    float nearest_x;
    float nearest_y;
    float nearest_z;
    float normalized_x;
    float normalized_y;
    float normalized_z;
    int impact_location;
    int clause_index;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, softness_factor, 0x18d0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, last_impact_location, 0x6f4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, damage_programs, 0x6f8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, last_impact_position, 0x13d8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, bb1, 0x24);

    impact_strength = (float)sqrt(pImpulse[1] * pImpulse[1]
        + pImpulse[2] * pImpulse[2]
        + pImpulse[0] * pImpulse[0]);
    if (impact_strength == gFloat_00589b64 && pCollision_with_car == 0) {
        return;
    }

    bounds = pCar->collision_info->bb1;
    x_from_min = pPosition[0] - bounds.min.v[0];
    x_from_max = bounds.max.v[0] - pPosition[0];
    impact_strength = (float)(pCar->softness_factor * impact_strength * gDouble_00589b68);
    nearest_x = x_from_min;
    if (x_from_min >= x_from_max) {
        nearest_x = x_from_max;
    }

    y_from_min = pPosition[1] - bounds.min.v[1];
    y_from_max = bounds.max.v[1] - pPosition[1];
    nearest_y = y_from_min;
    if (y_from_min >= y_from_max) {
        nearest_y = y_from_max;
    }

    z_from_min = pPosition[2] - bounds.min.v[2];
    z_from_max = bounds.max.v[2] - pPosition[2];
    nearest_z = z_from_max;
    if (z_from_min < z_from_max) {
        nearest_z = z_from_min;
    }

    if (nearest_x < nearest_z || nearest_y < nearest_z) {
        if (nearest_y < nearest_x || nearest_z < nearest_x) {
            impact_location = y_from_min < y_from_max ? eImpact_bottom : eImpact_top;
            normalized_x = x_from_min / (bounds.max.v[0] - bounds.min.v[0]);
            normalized_y = y_from_min;
        } else {
            impact_location = x_from_max <= x_from_min ? eImpact_right : eImpact_left;
            normalized_x = nearest_y;
            normalized_y = y_from_min / (bounds.max.v[1] - bounds.min.v[1]);
        }
        normalized_z = z_from_min / (bounds.max.v[2] - bounds.min.v[2]);
    } else {
        impact_location = z_from_max <= z_from_min ? eImpact_back : eImpact_front;
        normalized_x = x_from_min / (bounds.max.v[0] - bounds.min.v[0]);
        normalized_y = y_from_min / (bounds.max.v[1] - bounds.min.v[1]);
        normalized_z = x_from_min;
    }
    if (pCollision_with_car != 0 && pCar->last_impact_location == eImpact_unknown) {
        pCar->last_impact_position.v[0] = normalized_x;
        pCar->last_impact_position.v[1] = normalized_y;
        pCar->last_impact_position.v[2] = normalized_z;
        pCar->last_impact_location = (tImpact_location)impact_location;
    }
    if (impact_strength == gFloat_00589b64 || pCar->invulnerable_no_damage != 0) {
        return;
    }
    if (pCollision_with_car == 0 && impact_location == eImpact_bottom) {
        impact_strength *= gFloat_00589b70;
    }

    for (clause_index = 0; clause_index < pCar->damage_programs[impact_location].clause_count; clause_index++) {
        tDamage_clause* clause = &pCar->damage_programs[impact_location].clauses[clause_index];
        int condition_index;
        int conditions_pass = 1;

        for (condition_index = 0; condition_index < clause->condition_count && conditions_pass; condition_index++) {
            tDamage_condition* condition = &clause->conditions[condition_index];
            float position_component;

            if (condition->axis_comp == eAxis_x) {
                position_component = normalized_x;
            } else if (condition->axis_comp == eAxis_y) {
                position_component = normalized_y;
            } else if (condition->axis_comp == eAxis_z) {
                position_component = normalized_z;
            } else {
                continue;
            }
            if (condition->condition_operator == eCondition_less_than) {
                conditions_pass = position_component < condition->comparitor;
            } else if (condition->condition_operator == eCondition_greater_than) {
                conditions_pass = position_component > condition->comparitor;
            }
        }
        if (conditions_pass) {
            int effect_index;

            for (effect_index = 0; effect_index < clause->effect_count; effect_index++) {
                tDamage_effect* effect = &clause->effects[effect_index];
                float damage_amount;

                if (pCar == NULL || pCar->driver < eDriver_net_human) {
                    damage_amount = effect->weakness_factor * impact_strength;
                    damage_amount *= gFloat_00589b98;
                    damage_amount *= (float)(gDouble_00589b80
                        - ((gDouble_00589b80 - (double)gCurrent_race.index / gNumber_of_races)
                            * gDouble_00589b88 * gDouble_00589b90));
                    DoDamage(pCar, effect->type, (int)damage_amount);
                } else if (gNet_mode != eNet_mode_none) {
                    damage_amount = effect->weakness_factor * impact_strength;
                    damage_amount *= gFloat_00589b74;
                    DoDamage(pCar, effect->type, (int)damage_amount);
                } else {
                    damage_amount = effect->weakness_factor * impact_strength;
                    if (PercentageChance((int)(damage_amount * gFloat_00589b78))) {
                        DoDamage(pCar, effect->type, (int)(damage_amount * gFloat_00589b7c));
                    }
                }
            }
        }
    }

    if (pCar == NULL || pCar->driver != eDriver_local_human) {
        return;
    }
    switch (impact_location) {
    case eImpact_top:
    case eImpact_bottom:
        NewScreenWobble(
            FRandomBetween(impact_strength * gFloat_00589ba8, impact_strength * gFloat_00589ba4),
            FRandomBetween(impact_strength * gFloat_00589b7c, impact_strength * gFloat_00589bb8),
            FRandomBetween(gFloat_00589bb4 / impact_strength, gFloat_00589ba8 / impact_strength));
        return;
    case eImpact_left:
        NewScreenWobble(
            FRandomBetween(impact_strength * gFloat_00589bb0, impact_strength * gFloat_00589bac),
            FRandomBetween(impact_strength * gFloat_00589ba8, impact_strength * gFloat_00589ba4),
            FRandomBetween(gFloat_00589ba0 / impact_strength, gFloat_00589b9c / impact_strength));
        return;
    case eImpact_right:
        NewScreenWobble(
            -FRandomBetween(impact_strength * gFloat_00589bb0, impact_strength * gFloat_00589bac),
            FRandomBetween(impact_strength * gFloat_00589ba8, impact_strength * gFloat_00589ba4),
            FRandomBetween(gFloat_00589ba0 / impact_strength, gFloat_00589b9c / impact_strength));
        return;
    case eImpact_front:
        NewScreenWobble(
            FRandomBetween(impact_strength * gFloat_00589ba8, impact_strength * gFloat_00589ba4),
            FRandomBetween(impact_strength * gFloat_00589bb0, impact_strength * gFloat_00589bc0),
            FRandomBetween(gFloat_00589b9c / impact_strength, gFloat_00589bbc / impact_strength));
        return;
    case eImpact_back:
        NewScreenWobble(
            FRandomBetween(impact_strength * gFloat_00589ba8, impact_strength * gFloat_00589ba4),
            FRandomBetween(impact_strength * gFloat_00589bc4, impact_strength * gFloat_00589bc0),
            FRandomBetween(gFloat_00589b9c / impact_strength, gFloat_00589bbc / impact_strength));
        return;
    }
}
