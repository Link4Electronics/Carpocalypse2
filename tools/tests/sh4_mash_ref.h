/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_FUN_0043a5b0(void* pElement, void* pArg2, void* pArg3) {
    br_model* pModel = (br_model*)pElement;
    br_vector3* pOffset = (br_vector3*)pArg2;
    tU8* pFrame = (tU8*)pArg3;
    tU8* pLattice;
    tCompressed_vector3* pCompressed;
    tModel_detail_vertex_data* pDetail;
    int vector_index;
    int dirty = 0;
    int i;
    float mash[1024 * 3];

    if (pModel == NULL || pModel->user == NULL) {
        return;
    }
    pDetail = ((tUser_detail_level_model*)pModel->user)->field_0x4;
    if (pDetail == NULL) {
        return;
    }
    if (pModel->nvertices > 0x400) {
        PDFatalError("My Lord! There's a lot of vertices on that model.");
    }
    pLattice = *(tU8**)(pFrame + 0x60);
    vector_index = *(tU16*)((tU8*)pModel->user + 8);
    pCompressed = *(tCompressed_vector3**)(pLattice + 0x78);

    for (i = 0; i < pModel->nvertices; i++) {
        tU8 flags = pDetail[i].flags;
        br_vector3* pVert = &pModel->vertices[i].p;

        if ((flags & 0x8) == 0) {
            mash[i * 3 + 0] = 0.f;
            mash[i * 3 + 1] = 0.f;
            mash[i * 3 + 2] = 0.f;
            continue;
        }
        dirty = 1;
        if ((flags & 0x10) == 0) {
            br_vector3 e;
            float s;
            float t;
            float u;
            float st;
            float oldx;
            float oldy;
            float oldz;
            float dx;
            float dy;
            float dz;
            float nx;
            float ny;
            float nz;
            float fx;
            float fy;
            float fz;

            ExpandVector3(&e, &pCompressed[vector_index], -10.f, 10.f);
            vector_index++;
            s = (e.v[0] - *(float*)(pLattice + 0x24)) / *(float*)(pLattice + 0x30);
            t = (e.v[1] - *(float*)(pLattice + 0x28)) / *(float*)(pLattice + 0x34);
            u = (e.v[2] - *(float*)(pLattice + 0x2c)) / *(float*)(pLattice + 0x38);
            st = s * t;
            oldx = pVert->v[0];
            oldy = pVert->v[1];
            oldz = pVert->v[2];
            mash[i * 3 + 0] = -oldx;
            mash[i * 3 + 1] = -oldy;
            mash[i * 3 + 2] = -oldz;
            dx = e.v[0] - pOffset->v[0];
            dy = e.v[1] - pOffset->v[1];
            dz = e.v[2] - pOffset->v[2];
            nx = dx + (*(float*)(pFrame + 0x54) + *(float*)(pFrame + 0x48) * t + *(float*)(pFrame + 0x3c) * s + *(float*)(pFrame + 0x30) * st) * u;
            pVert->v[0] = nx;
            ny = dy + (*(float*)(pFrame + 0x58) + *(float*)(pFrame + 0x4c) * t + *(float*)(pFrame + 0x40) * s + *(float*)(pFrame + 0x34) * st) * u;
            pVert->v[1] = ny;
            fx = ((oldx - dx) - (*(float*)(pLattice + 0x68) + *(float*)(pLattice + 0x5c) * t + *(float*)(pLattice + 0x50) * s + *(float*)(pLattice + 0x44) * st) * u) + pVert->v[0];
            nz = dz + (*(float*)(pFrame + 0x5c) + *(float*)(pFrame + 0x50) * t + *(float*)(pFrame + 0x44) * s + *(float*)(pFrame + 0x38) * st) * u;
            pVert->v[2] = nz;
            pVert->v[0] = fx;
            fy = ((oldy - dy) - (*(float*)(pLattice + 0x6c) + *(float*)(pLattice + 0x60) * t + *(float*)(pLattice + 0x54) * s + *(float*)(pLattice + 0x48) * st) * u) + pVert->v[1];
            fz = ((oldz - dz) - (*(float*)(pLattice + 0x70) + *(float*)(pLattice + 0x64) * t + *(float*)(pLattice + 0x58) * s + *(float*)(pLattice + 0x4c) * st) * u) + pVert->v[2];
            pVert->v[1] = fy;
            pVert->v[2] = fz;
            mash[i * 3 + 0] = fx + mash[i * 3 + 0];
            mash[i * 3 + 1] = mash[i * 3 + 1] + fy;
            mash[i * 3 + 2] = mash[i * 3 + 2] + fz;
        } else {
            br_vector3 b;
            br_vector3 out;

            mash[i * 3 + 0] = -pVert->v[0];
            mash[i * 3 + 1] = -pVert->v[1];
            mash[i * 3 + 2] = -pVert->v[2];
            b.v[0] = pVert->v[0] + pOffset->v[0];
            b.v[1] = pVert->v[1] + pOffset->v[1];
            b.v[2] = pVert->v[2] + pOffset->v[2];
            BrMatrix34ApplyP(&out, &b, (br_matrix34*)pFrame);
            pVert->v[0] = out.v[0] - pOffset->v[0];
            pVert->v[1] = out.v[1] - pOffset->v[1];
            pVert->v[2] = out.v[2] - pOffset->v[2];
            mash[i * 3 + 0] = mash[i * 3 + 0] + pVert->v[0];
            mash[i * 3 + 1] = mash[i * 3 + 1] + pVert->v[1];
            mash[i * 3 + 2] = mash[i * 3 + 2] + pVert->v[2];
        }
    }

    if (dirty) {
        if ((pModel->flags & BR_MODF_CUSTOM) == 0 || pModel->user == NULL) {
            pModel->custom = JitModelUpdate;
            pModel->flags |= BR_MODF_CUSTOM;
        } else {
            *(tU32*)pModel->user = 1;
        }
        AddModelMashToPipingSession(pModel, (br_vector3*)mash);
    }
}
