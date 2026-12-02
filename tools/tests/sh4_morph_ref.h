/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static int Ref_MorphCharacterBonePositions(tPed_character_instance* pPed, tU32 pArg2) {
    tPed_morph* morph;
    tPed_personality* personality;
    tPed_form* form;
    tPed_form_actor_set* actor_set;
    tPed_form_bone* form_bone;
    tPed_personality_bone* personality_bone;
    tS8* morph_angles;
    br_matrix34 inverse;
    br_matrix34 rotation;
    br_vector3 original_pos;
    br_vector3 move;
    br_vector3 delta;
    int i;
    float frame_time;

    frame_time = (float)pArg2;
    pPed->field_0xbc->field_0x0 += pPed->field_0xbc->field_0x4 * frame_time;
    if (pPed->field_0xbc->field_0x0 >= gFloat_0058935c) {
        pPed->field_0xbc->field_0x4 = 0.f;
        if (pPed->field_0xbc->field_0x2c != 0) {
            br_matrix34* character_matrix;
            tPed_move_frame* move_frame;

            personality = pPed->personality;
            form = personality->form;
            if (pPed->field_0x4 < 0) {
                character_matrix = &pPed->field_0x2c;
            } else if (pPed->field_0xe8 != NULL) {
                character_matrix = pPed->field_0xe8;
            } else {
                character_matrix = &form->actor_sets[pPed->field_0x4].actors[0]->t.t.mat;
            }
            move_frame = &form->moves[pPed->field_0x7].move->frames[(tS16)pPed->field_0x1c];
            BrMatrix34LPInverse(&inverse, &move_frame->mat);
            BrMatrix34Mul(&pPed->field_0x8c, &inverse, character_matrix);
            BrVector3Set((br_vector3*)pPed->field_0x8c.m[3], 0.f, 0.f, 0.f);
        }
        pPed->field_0xbc = NULL;
        SetCharacterBonePositions(pPed, 0, 0);
        return 0;
    }

    morph = pPed->field_0xbc;
    personality = pPed->personality;
    form = personality->form;
    if (pPed->field_0x4 >= 0) {
        actor_set = &form->actor_sets[pPed->field_0x4];
    } else {
        actor_set = NULL;
    }
    form_bone = form->bones;
    personality_bone = personality->bones;
    morph_angles = &morph->field_0x2d[0][0];
    for (i = 0; i < form->count_bones; i++) {
        int parent_index;

        parent_index = form_bone->indices[0];
        if (parent_index < 0) {
            if (!(pPed->field_0x14 & 0x4) && morph->field_0x2c == 0) {
                br_matrix34* character_matrix;

                if (pPed->field_0x4 < 0) {
                    character_matrix = &pPed->field_0x2c;
                } else if (pPed->field_0xe8 != NULL) {
                    character_matrix = pPed->field_0xe8;
                } else {
                    character_matrix = &form->actor_sets[pPed->field_0x4].actors[0]->t.t.mat;
                }
                BrVector3Copy(&original_pos, (br_vector3*)character_matrix->m[3]);
                MakeRotationMatrix(&rotation,
                    (tU8)((float)morph_angles[0] + (float)morph_angles[3] * morph->field_0x0),
                    (tU32)((float)morph_angles[1] + (float)morph_angles[4] * morph->field_0x0),
                    (tU32)((float)morph_angles[2] + (float)morph_angles[5] * morph->field_0x0));
                BrMatrix34Mul(character_matrix, &rotation, &pPed->field_0x8c);

                move.v[0] = (morph->field_0x8.v[0] * (1.f - morph->field_0x0)
                    + morph->field_0x14.v[0] * morph->field_0x0) * frame_time;
                move.v[1] = (morph->field_0x8.v[1] * (1.f - morph->field_0x0)
                    + morph->field_0x14.v[1] * morph->field_0x0) * frame_time;
                move.v[2] = (morph->field_0x8.v[2] * (1.f - morph->field_0x0)
                    + morph->field_0x14.v[2] * morph->field_0x0) * frame_time;
                BrMatrix34ApplyV(&delta, &move, &pPed->field_0x5c);
                BrVector3Add((br_vector3*)character_matrix->m[3], &original_pos, &delta);
            }
        } else if (!(gPow2_array[i] & pPed->field_0xc)
                && !(gPow2_array[parent_index] & pPed->field_0xc)
                && actor_set != NULL) {
            br_matrix34* mat;
            br_matrix34* parent_mat;

            if (pPed->field_0xe8 != NULL) {
                mat = &pPed->field_0xe8[i];
                parent_mat = &pPed->field_0xe8[i];
            } else {
                mat = &actor_set->actors[i]->t.t.mat;
                parent_mat = &actor_set->actors[parent_index]->t.t.mat;
            }
            SetBoner(pPed, mat, parent_mat, &pPed->field_0x8c,
                (tU8)((float)morph_angles[0] + (float)morph_angles[3] * morph->field_0x0),
                (tU8)((float)morph_angles[1] + (float)morph_angles[4] * morph->field_0x0),
                (tU8)((float)morph_angles[2] + (float)morph_angles[5] * morph->field_0x0),
                &personality_bone->field_0x20, &personality_bone->field_0x2c);
        }
        form_bone++;
        personality_bone++;
        morph_angles += 6;
    }
    return 1;
}
