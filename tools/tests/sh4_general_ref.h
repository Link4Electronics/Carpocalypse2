/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static tS16 Ref_FindNearestGeneralSection(tCar_spec* pCar, const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance) {
    tS16 nearest_node_section_no;
    tS16 nearest_node;
    float t;
    br_vector3 delta;

    WeightedFindNearestNodeAndSection(pCar, pActor_coords, &nearest_node_section_no, &nearest_node, &t, 2.f);

    if (pCar != NULL) {
        BrVector3Sub(&delta,
                &pCar->my_trail.trail_nodes[nearest_node_section_no + 1],
                &pCar->my_trail.trail_nodes[nearest_node_section_no + 0]);
    } else {
        BrVector3Sub(&delta,
            &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[1]].pos,
            &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[0]].pos);
    }
    if (nearest_node >= 0) {
        /* retail 0x4a85f4: the node, not the section, indexes both arrays */
        BrVector3Copy(pIntersect, pCar != NULL ? &pCar->my_trail.trail_nodes[nearest_node] : &gProgram_state.AI_vehicles.path_nodes[nearest_node].pos);
    } else {
        BrVector3Scale(pIntersect, &delta, t);
        BrVector3Accumulate(pIntersect, &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[0]].pos);
    }
    BrVector3InvScale(pPath_direction, &delta, BrVector3Length(&delta));
    *pDistance = Vector3Distance(pActor_coords, pIntersect);
    if (pCar != NULL) {
        nearest_node_section_no += 15000;
    }
    return nearest_node_section_no;
}
