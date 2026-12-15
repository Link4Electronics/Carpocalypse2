/* Generated from the C sources: the bodies the assembly is held to. */
__attribute__((noinline)) static void Ref_FUN_004bc190(int* pObject_list, float* pVectors, int pCount, int pUnused) {
  int *piVar1;
  float *pfVar2;
  float *pfVar3;
  double fVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  int iVar14;
  float *pfVar15;
  float *pfVar16;
  int *piVar17;
  float *pfVar18;
  int *piVar19;
  int *local_a0;
  float *local_9c;
  int local_98;
  int local_90;
  br_vector3 local_60;
  float local_48;
  br_vector3 local_3c;
  br_vector3 local_24;
  float local_20;
  br_matrix34 local_matrix;

  (void)pUnused;
  local_98 = 0;
  local_90 = 0;
  if (0 < pCount) {
    do {
      piVar1 = pObject_list + local_98;
      iVar6 = *(int *)(pObject_list[local_98] + 4);
      iVar14 = local_98;
      if ((*(int *)(iVar6 + 0x224) != 0) && (local_98 < pCount)) {
        pfVar2 = pVectors + local_98;
        pfVar3 = pVectors + 2 + local_98;
        piVar17 = pObject_list + 2 + local_98;
        iVar14 = local_98 * 4 + 4;
        pfVar15 = pVectors + local_98 + 1;
        piVar19 = pObject_list + local_98 + 1;
        pfVar16 = pfVar15;
        pfVar18 = pfVar2;
        local_a0 = piVar1;
        local_9c = pfVar3;
        do {
          iVar14 = *local_a0;
          if ((*(int *)(iVar14 + 8) == iVar6) &&
             (*(float *)(iVar6 + 0x1c8) * *(float *)(iVar6 + 0x1c8) +
              *(float *)(iVar6 + 0x1c4) * *(float *)(iVar6 + 0x1c4) +
              *(float *)(iVar6 + 0x1c0) * *(float *)(iVar6 + 0x1c0) <
              *(float *)(iVar6 + 0x7c) * *(float *)(iVar6 + 0x7c) +
              *(float *)(iVar6 + 0x78) * *(float *)(iVar6 + 0x78) +
              *(float *)(iVar6 + 0x74) * *(float *)(iVar6 + 0x74))) {
            iVar7 = *(int *)(iVar14 + 4);
            fVar10 = *(float *)(*(int *)(iVar6 + 0x188) + 8) -
                     *(float *)(*(int *)(iVar7 + 0x188) + 0x14);
            fVar11 = *(float *)(*(int *)(iVar6 + 0x188) + 0xc) -
                     *(float *)(*(int *)(iVar7 + 0x188) + 0x18);
            fVar12 = *(float *)(*(int *)(iVar6 + 0x188) + 0x10) -
                     *(float *)(*(int *)(iVar7 + 0x188) + 0x1c);
            fVar4 = sqrt(fVar12 * fVar12 + fVar11 * fVar11 + fVar10 * fVar10);
            fVar10 = fVar10 / fVar4;
            fVar11 = fVar11 / fVar4;
            fVar12 = fVar12 / fVar4;
            fVar4 = *(float *)(iVar6 + 4) * gDOUBLE_0058a7f0;
            if (fVar4 <= *pfVar3 * fVar12 + *pfVar2 * fVar10 + *pfVar15 * fVar11) {
              iVar7 = *piVar19;
              iVar8 = *piVar17;
              if (fVar4 <= (*(float *)(iVar8 + 0x40) * fVar12 +
                           *(float *)(iVar8 + 0x38) * fVar10 + *(float *)(iVar8 + 0x3c) * fVar11) *
                           *local_9c +
                           *pfVar16 *
                           (*(float *)(iVar7 + 0x40) * fVar12 +
                           *(float *)(iVar7 + 0x38) * fVar10 + *(float *)(iVar7 + 0x3c) * fVar11) +
                           *pfVar18 *
                           (*(float *)(iVar14 + 0x3c) * fVar11 +
                           *(float *)(iVar14 + 0x38) * fVar10 + *(float *)(iVar14 + 0x40) * fVar12))
              {
                local_20 = sqrt(*(float *)(iVar6 + 0x7c) * *(float *)(iVar6 + 0x7c) +
                                 *(float *)(iVar6 + 0x78) * *(float *)(iVar6 + 0x78) +
                                 *(float *)(iVar6 + 0x74) * *(float *)(iVar6 + 0x74));
                local_3c.v[0] = *(float *)(iVar6 + 0x74) / local_20;
                local_3c.v[1] = *(float *)(iVar6 + 0x78) / local_20;
                local_3c.v[2] = *(float *)(iVar6 + 0x7c) / local_20;
                BrMatrix34Rotate(&local_matrix, (br_angle)(local_20 * gFLOAT_0058a7f8 * gDOUBLE_0058a770), &local_3c);
                local_24.v[0] = fVar10;
                local_24.v[1] = fVar11;
                local_24.v[2] = fVar12;
                BrMatrix34ApplyV(&local_60, &local_24, &local_matrix);
                fVar4 = *pfVar2;
                fVar5 = *pfVar15;
                local_48 = *pfVar3;
                fVar13 = sqrt(local_48 * local_48 + fVar5 * fVar5 + fVar4 * fVar4);
                if (fVar13 <= gFLOAT_0058a7fc) {
                  local_48 = 0.0;
                  fVar4 = gFLOAT_0058a800;
                  fVar5 = gFLOAT_0058a768;
                }
                else {
                  fVar13 = (float)gDOUBLE_0058a780 / fVar13;
                  local_48 = fVar13 * local_48;
                  fVar4 = fVar13 * fVar4;
                  fVar5 = fVar13 * fVar5;
                }
                if ((fVar10 * fVar5 - fVar11 * fVar4) * (fVar5 * local_60.v[0] - fVar4 * local_60.v[1]) +
                    (fVar12 * fVar4 - fVar10 * local_48) * (fVar4 * local_60.v[2] - local_48 * local_60.v[0])
                    + (fVar11 * local_48 - fVar12 * fVar5) *
                      (local_48 * local_60.v[1] - fVar5 * local_60.v[2]) < gFLOAT_0058a768) {
                  fVar10 = *(float *)(iVar6 + 0x78) * gFLOAT_0058a804;
                  fVar4 = *(float *)(iVar6 + 0x7c) * gFLOAT_0058a804;
                  *(float *)(iVar6 + 0x74) = *(float *)(iVar6 + 0x74) * gFLOAT_0058a804;
                  *(float *)(iVar6 + 0x78) = fVar10;
                  *(float *)(iVar6 + 0x7c) = fVar4;
                  FUN_004bc8e0((tPhysics_object*)iVar6, 25.0f);
                }
              }
            }
          }
          iVar14 = *local_a0;
          puVar9 = *(undefined4 **)(*(int *)(iVar14 + 4) + 0x188);
          if (puVar9 != (undefined4 *)0x0) {
            switch(*puVar9) {
            case 1:
              pfVar18 = pfVar18 + 5;
              local_98 = local_98 + 5;
              piVar19 = piVar19 + 5;
              local_9c = local_9c + 5;
              pfVar16 = pfVar16 + 5;
              piVar17 = piVar17 + 5;
              local_a0 = local_a0 + 5;
              break;
            case 2:
              pfVar18 = pfVar18 + 4;
              local_98 = local_98 + 4;
              piVar19 = piVar19 + 4;
              local_9c = local_9c + 4;
              pfVar16 = pfVar16 + 4;
              piVar17 = piVar17 + 4;
              local_a0 = local_a0 + 4;
              break;
            case 3:
              pfVar18 = pfVar18 + 3;
              local_98 = local_98 + 3;
              piVar19 = piVar19 + 3;
              local_9c = local_9c + 3;
              pfVar16 = pfVar16 + 3;
              piVar17 = piVar17 + 3;
              local_a0 = local_a0 + 3;
              break;
            case 4:
              pfVar18 = pfVar18 + 2;
              local_98 = local_98 + 2;
              piVar19 = piVar19 + 2;
              local_9c = local_9c + 2;
              pfVar16 = pfVar16 + 2;
              piVar17 = piVar17 + 2;
              local_a0 = local_a0 + 2;
              break;
            default:
              ((void (*)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
            }
          }
          puVar9 = *(undefined4 **)(*(int *)(iVar14 + 4) + 0x18c);
          if (puVar9 != (undefined4 *)0x0) {
            switch(*puVar9) {
            case 1:
              local_98 = local_98 + 5;
              iVar14 = 0x14;
              break;
            case 2:
              local_98 = local_98 + 4;
              iVar14 = 0x10;
              break;
            case 3:
              local_98 = local_98 + 3;
              iVar14 = 0xc;
              break;
            default:
              ((void (*)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
              goto LAB_004bc7a6;
            case 5:
              local_98 = local_98 + 2;
              iVar14 = 8;
            }
            pfVar18 = (float *)((int)pfVar18 + iVar14);
            local_9c = (float *)((int)local_9c + iVar14);
            piVar19 = (int *)((int)piVar19 + iVar14);
            pfVar16 = (float *)((int)pfVar16 + iVar14);
            piVar17 = (int *)((int)piVar17 + iVar14);
            local_a0 = (int *)((int)local_a0 + iVar14);
          }
LAB_004bc7a6:
          iVar14 = local_90;
        } while (local_98 < pCount);
      }
      iVar6 = *piVar1;
      puVar9 = *(undefined4 **)(*(int *)(iVar6 + 4) + 0x188);
      if (puVar9 != (undefined4 *)0x0) {
        switch(*puVar9) {
        case 1:
          iVar14 = iVar14 + 5;
          local_90 = iVar14;
          break;
        case 2:
          iVar14 = iVar14 + 4;
          local_90 = iVar14;
          break;
        case 3:
          iVar14 = iVar14 + 3;
          local_90 = iVar14;
          break;
        case 4:
          iVar14 = iVar14 + 2;
          local_90 = iVar14;
          break;
        default:
          ((void (*)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
          iVar14 = local_90;
        }
      }
      puVar9 = *(undefined4 **)(*(int *)(iVar6 + 4) + 0x18c);
      local_98 = iVar14;
      if (puVar9 != (undefined4 *)0x0) {
        switch(*puVar9) {
        case 1:
          local_98 = iVar14 + 5;
          local_90 = local_98;
          break;
        case 2:
          local_98 = iVar14 + 4;
          local_90 = local_98;
          break;
        case 3:
          local_98 = iVar14 + 3;
          local_90 = local_98;
          break;
        default:
          ((void (*)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
          local_98 = local_90;
          break;
        case 5:
          local_98 = iVar14 + 2;
          local_90 = local_98;
        }
      }
    } while (local_98 < pCount);
  }
  return;
}
