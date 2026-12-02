/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_RecordNextTrailNode(tCar_spec* pPursuee) {
    tPursuee_trail* trail;
    br_scalar length;
    br_vector3 car_to_last_point_v;
    br_vector3 offset_v;
    br_vector3 start1;
    br_vector3 finish1;
    br_vector3 start2;
    br_vector3 finish2;
    int visible;

    trail = &pPursuee->my_trail;
    trail->nodes_shifted_this_frame = 0;
    if (trail->time_of_next_recording >= gTime_stamp_for_this_munging) {
        return;
    }
    trail->time_of_next_recording = gTime_stamp_for_this_munging + 500;
    if (BrVector3Dot(&pPursuee->direction, &trail->base_heading) < FastScalarCos(30)) {
        trail->has_deviated_recently = 1;
    }
    BrVector3Sub(&car_to_last_point_v, &trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t);
    length = BrVector3Length(&car_to_last_point_v);
    if (length < .3f) {
        return;
    }
    CalcNegativeXVector(&offset_v, &trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t, .5f);

    BrVector3Add(&start1, &trail->trail_nodes[trail->number_of_nodes - 2], &offset_v);
    BrVector3Add(&finish1, &pPursuee->car_master_actor->t.t.translate.t, &offset_v);
    BrVector3Sub(&start2, &trail->trail_nodes[trail->number_of_nodes - 2], &offset_v);
    BrVector3Sub(&finish2, &pPursuee->car_master_actor->t.t.translate.t, &offset_v);
    visible = 1;
    if (!pPursuee->my_trail.has_deviated_recently) {
        visible = PointVisibleFromHere(&start1, &finish1);
        if (!visible) {
            visible = PointVisibleFromHere(&start2, &finish2);
        }
        if (!visible) {
            visible = PointVisibleFromHere(&trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t);
        }
    }

    C2_HOOK_BUG_ON(sizeof(pPursuee->my_trail.trail_nodes) != 0x12c);

    if (pPursuee->my_trail.has_deviated_recently || !visible) {
        if ((visible && length > 2.0f) || (!visible && length > 1.5f)) {
            if (pPursuee->my_trail.number_of_nodes < CARPOCALYPSE2_ASIZE(pPursuee->my_trail.trail_nodes)) {
                pPursuee->my_trail.number_of_nodes += 1;
            } else {
                memmove(&pPursuee->my_trail.trail_nodes[0], &pPursuee->my_trail.trail_nodes[1], sizeof(pPursuee->my_trail.trail_nodes) - sizeof(pPursuee->my_trail.trail_nodes[0]));
                pPursuee->my_trail.nodes_shifted_this_frame = 1;
            }
            pPursuee->my_trail.has_deviated_recently = 0;
            BrVector3Copy(&trail->base_heading, &pPursuee->direction);
        }
    }
    BrVector3Copy(&trail->trail_nodes[trail->number_of_nodes - 1], &pPursuee->car_master_actor->t.t.translate.t);
}
