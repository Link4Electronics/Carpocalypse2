# Migración a asm (SH4)

Estado al 2026-12-01. Directiva: se mantiene todo lo que ya está en asm, no se descarta nada, y se respeta la lógica original.

## Regla obligatoria

**Terminar de migrar a asm SH4 y probar todo lo que está en este documento.**

- No se saltea ni se descarta ninguna función, aunque la ganancia medida sea chica.
- Una casilla se marca solo cuando la función está en asm **y** probada.
- Si alguna no se puede migrar o probar, no se pregunta ni se frena: se anota en "Pendientes para revisar al final" y se sigue.

## Pendientes para revisar al final

(vacío por ahora)

## Prioridad: las 10 más pesadas de cada categoría

Pedido del usuario (2026-12-01): hacer primero el top 10 de cada categoría, sin detenerse. "Pesada" es el conteo estático de coma flotante; entre paréntesis, ese número, las instrucciones totales y las llamadas.

**Físicas (`physics.c`)** (3 de 10 en asm)

1. `FUN_004bf490` (264, 1864 instr, 6 llamadas)
2. `RotateObjectFirstOrder` (231, 1404 instr, 23 llamadas)
3. `FUN_004b7960` (145, 990 instr, 16 llamadas)
4. `SetUpQuickHingeData` (135, 2670 instr, 65 llamadas)
5. ✔ `FUN_004becf0` (132)
6. `FUN_004be550` (131, 836 instr, 9 llamadas)
7. `GetObjectNetworkStuff` (106, 696 instr, 11 llamadas)
8. `CollectJointLimitsIntoBuffer` (103, 1100 instr, 25 llamadas)
9. ✔ `FUN_004c0430` (88)
10. ✔ `FUN_004bc190` (75)

**Físicas del auto (`car.c`)** (8 de 10 en asm)

1. `CalcForce` (666, 5258 instr, 53 llamadas)
2. `ProcessForcesCallback` (275, 3212 instr, 57 llamadas)
3. ✔ `MoveAndCollideCar` (87)
4. ✔ `ControlCar4` (83)
5. ✔ `ControlCar5` (67)
6. ✔ `MoveNonCar` (58)
7. ✔ `CalcEngineForce` (53)
8. ✔ `FinishCars` (43)
9. ✔ `ApplyNonCarTumble` (41)
10. ✔ `ControlCar3` (37)

**Colisiones** (8 de 10 en asm)

1. `FUN_004269c0` (143, 1532 instr, 37 llamadas)
2. ✔ `FUN_0045d920` (98)
3. ✔ `FUN_00427870` (85)
4. ✔ `ActorBoxPick` (84)
5. ✔ `SphereFaceCollide` (75)
6. ✔ `FUN_004236a0` (70)
7. ✔ `DRModelPick2D` (69)
8. ✔ `ProcessTetrahedronPolyhedronCollisionShape` (63)
9. `ModelPickBox` (59, 1244 instr, 8 llamadas)
10. ✔ `FUN_0045d5e0` (47)

**Impactos y deformaciones** (4 de 10 en asm)

1. `FUN_004321d0` (139, 951 instr, 13 llamadas)
2. `FUN_0042e2e0` (126, 26 instr, 0 llamadas)
3. `FUN_004f18d0` (125, 2060 instr, 34 llamadas)
4. ✔ `DamageCarInDirection` (93)
5. `FUN_004f39a0` (87, 1896 instr, 10 llamadas)
6. ✔ `FUN_00434320` (77)
7. `DoCrashEarnings` (75, 1427 instr, 22 llamadas)
8. `CreateSmashedGlassFragments` (62, 891 instr, 24 llamadas)
9. ✔ `FUN_0043a5b0` (51)
10. ✔ `PointEdgeDistSq` (49)

**Oponentes (`opponent.c`)** (5 de 8 en asm)

1. `ProcessFollowPath` (188, 1735 instr, 32 llamadas)
2. `RematerialiseOpponent` (74, 864 instr, 22 llamadas)
3. ✔ `ProcessPursueAndTwat` (37)
4. `ChooseNewObjective` (37, 949 instr, 10 llamadas)
5. ✔ `NewCalcGetNearPlayerRoute` (32)
6. ✔ `ProcessLevitate` (31)
7. ✔ `FindNearestGeneralSection` (27)
8. ✔ `RecordNextTrailNode` (26)

**Peatones (`pedestrn.c`)** (5 de 10 en asm)

1. `RescanPedProximity` (125, 2205 instr, 36 llamadas)
2. ✔ `SetCharacterDirection` (95)
3. `PedScanForObjects` (69, 1082 instr, 40 llamadas)
4. `MungeNapalm` (68, 850 instr, 19 llamadas)
5. `FUN_004d2320` (66, 732 instr, 13 llamadas)
6. ✔ `RecacheAndSetFace` (48)
7. ✔ `SetBoner` (46)
8. ✔ `SetPedXZDirection` (42)
9. `MungePedestrians` (35, 1700 instr, 58 llamadas)
10. ✔ `MorphCharacterBonePositions` (31)

## Cómo se prueba

1. `tools/tests/sh4_run.sh`: la rutina en asm contra su C, bit a bit, en el simulador SH4.
2. Carrera en el emulador estricto (MMU) sin errores.
3. La prueba en consola la hace el usuario.

## Cómo leer las listas

- El número entre paréntesis es la cantidad de instrucciones de coma flotante en el código compilado (`build-dc`).
- Es un conteo estático: **no** mide cuántas veces se ejecuta cada función. Falta medirlo en el emulador antes de ordenar el trabajo.
- Quedan afuera cámaras, chispas, marcas en el piso, rutinas que por el nombre parecen de carga y las de menos de 25 instrucciones de coma flotante (salvo las anotadas antes). No se revisó cuáles trabajan sobre todo con enteros.

## Ya en asm

| Área | Rutinas | Archivo |
|---|---|---|
| Matrices y vectores BRender | `BrVector3Dot`, `BrMatrix34Mul`, `Pre`, `Post`, `Inverse`, `ApplyP`, `ApplyV`, `TApplyP`, `TApplyV`, `LPNormalise`, `Translate`, `PreTranslate` | `src/brender/core/math/sh4/` |
| Render | `DCTransformVertices`, `DCProjectVertices`, `DCCopy32`, `DCEmitFaces`, `DCMatrix4Mul`, `DCMatrix4Mul34`, `DCMatrix34Mul`, `DCScanClear`, `DCFillKeyLines`, `DCFillKeyBlocks`, `DCSumWords`, `DCTwiddle565Block`, `DCTwiddle16Block`, `DCFrustumTest` | `src/brender/drivers/dcrend/sh4/` |
| Física | `RqBackSub`, `FUN_004b77b0`, `FUN_004c5830`, `FUN_004c4f40`, `FUN_004bc190`, `FUN_004c0430`, `FUN_004becf0` | `src/carma2/common/sh4/physics.S` |
| Auto | `ControlCar2`, `ControlCar3`, `ControlCar4`, `ControlCar5`, `SetCarSuspGiveAndHeight`, `ApplyNonCarTumble`, `FinishCars`, `CalcEngineForce`, `MoveNonCar`, `MoveAndCollideCar` | `src/carma2/common/sh4/car.S` |
| HUD | `DCRotateRow`, `DCMaskedRow16` | `src/carma2/common/sh4/hud.S` |
| Búsqueda de objetos | `DCBoxPickScan`, `DCRayPickScan` | `src/carma2/common/sh4/pick.S` |
| Peatones y oponentes | `DCPedCull`, `DCPedSkip`, `DCSectionScan`, `SetBoner`, `RecacheAndSetFace`, `FindNearestGeneralSection`, `ProcessLevitate`, `RecordNextTrailNode`, `SetPedXZDirection`, `MorphCharacterBonePositions`, `NewCalcGetNearPlayerRoute`, `ProcessPursueAndTwat`, `SetCharacterDirection` | `src/carma2/common/sh4/ai.S` |
| Rayos y colisiones | `FUN_00424990`, `FUN_00425630`, `FUN_00423320`, `FUN_00423ed0`, `FUN_00424140`, `FUN_00424270`, `FUN_004228b0`, `ActorPick2D`, `DRModelPick2D` (raycast), `PickBoundsTestRay` (raycast y finteray), `GetNewBoundingBox`, `BoundsOverlapTest` (finteray), `CheckSingleFace`, `MultiRayCheckSingleFace`, `ActorBoxPick`, `FUN_004236a0`, `ProcessTetrahedronPolyhedronCollisionShape`, `FUN_00427870` | `src/carma2/common/sh4/ray.S` |
| Geometría | `PointEdgeDistSq`, `DRVector3SafeCross`, `SoftnessOfNearestPointCB`, `FUN_0045d5e0`, `FUN_0045e020`, `LineSphereColl`, `FUN_0045d920`, `SphereFaceCollide`, `FUN_0043a5b0`, `FUN_00434320`, `DamageCarInDirection` | `src/carma2/common/sh4/geom.S` |

## Candidatas en C

### Físicas (`physics.c`)

Anotadas antes:

- [x] `FUN_004becf0` (132)
- [ ] `FUN_004be550` (131)
- [ ] `AddDoubleTorqueToMatrix` (59)
- [x] `FUN_004b77b0` (32)
- [x] `FUN_004c4f40` (25)
- [x] `FUN_004c5830` (21)

Nuevas:

- [ ] `FUN_004bf490` (264)
- [ ] `RotateObjectFirstOrder` (231)
- [ ] `FUN_004b7960` (145)
- [ ] `SetUpQuickHingeData` (135)
- [ ] `GetObjectNetworkStuff` (106)
- [ ] `CollectJointLimitsIntoBuffer` (103)
- [x] `FUN_004c0430` (88)
- [x] `FUN_004bc190` (75)
- [ ] `FUN_004b8350` (73)
- [ ] `SetObjectNetworkStuff` (45)
- [ ] `FUN_004c4850` (42)
- [ ] `TestAutoSpecialVolume` (42)
- [ ] `TranslateObject` (41)
- [ ] `RotateObject` (39)
- [ ] `FUN_004c3b60` (39)
- [ ] `FUN_004be0e0` (36)
- [ ] `FUN_004b8fe0` (31)

### Físicas del auto (`car.c`)

- [ ] `CalcForce` (666)
- [ ] `ProcessForcesCallback` (275)
- [x] `MoveAndCollideCar` (87)
- [x] `ControlCar4` (83)
- [x] `ControlCar5` (67)
- [x] `MoveNonCar` (58)
- [x] `CalcEngineForce` (53)
- [x] `FinishCars` (43)
- [x] `ApplyNonCarTumble` (41)
- [x] `ControlCar3` (37)
- [x] `ControlCar2` (34)

### Colisiones

`finteray.c`:

- [ ] `FUN_004269c0` (143)
- [x] `FUN_0045d920` (98)
- [x] `FUN_00427870` (85)
- [x] `ActorBoxPick` (84)
- [x] `SphereFaceCollide` (75)
- [x] `DRModelPick2D` (69)
- [ ] `ModelPickBox` (59)
- [x] `FUN_0045d5e0` (47)
- [ ] `FUN_00425ca0` (47)
- [x] `LineSphereColl` (45)
- [ ] `FUN_00427fd0` (44)
- [ ] `FUN_0045e4e0` (44)
- [x] `FUN_0045e020` (38)
- [ ] `FillInBounds` (35)
- [ ] `FUN_0045e200` (33)
- [ ] `StationarySphereEdgeCollide` (29)
- [ ] `LinePolyColl` (29)

`raycast.c`:

- [x] `FUN_004236a0` (70)
- [ ] `FUN_00422fe0` (40)

Formas de colisión (`physics.c`):

- [x] `ProcessTetrahedronPolyhedronCollisionShape` (63)
- [ ] `PolyhedronCollisionShape_AddPoint` (46)
- [ ] `AddPolyhedronCollisionShapePlanes` (37)

### Impactos y deformaciones

`crush.c`:

- [ ] `FUN_004321d0` (139)
- [ ] `FUN_0042e2e0` (126)
- [ ] `FUN_004f18d0` (125)
- [x] `DamageCarInDirection` (93)
- [ ] `FUN_004f39a0` (87)
- [x] `FUN_00434320` (77)
- [ ] `DoCrashEarnings` (75)
- [x] `FUN_0043a5b0` (51)
- [x] `PointEdgeDistSq` (49)
- [ ] `FUN_00435960` (47)
- [ ] `SphericizeCar` (46)
- [ ] `TotallySpamTheModel` (44)
- [ ] `CrushCar` (37)
- [ ] `FUN_004f0d50` (35)
- [x] `SoftnessOfNearestPointCB` (32)
- [ ] `FUN_00434f60` (32)
- [ ] `FUN_00435550` (31)
- [ ] `ComputeCarImpact` (31)
- [ ] `SetFlapCheckVertices` (30)
- [ ] `FUN_0043a150` (27)
- [ ] `FUN_00435110` (25)
- [ ] `CrushCarActorCbfn` (25)

`smashing.c`:

- [ ] `CreateSmashedGlassFragments` (62)
- [ ] `ApplyInitialMovement` (45)
- [ ] `FUN_004eb6a0` (34)
- [ ] `FUN_004eff30` (25)

### Oponentes (`opponent.c`)

- [ ] `ProcessFollowPath` (188)
- [ ] `RematerialiseOpponent` (74)
- [x] `ProcessPursueAndTwat` (37)
- [ ] `ChooseNewObjective` (37)
- [x] `NewCalcGetNearPlayerRoute` (32)
- [x] `ProcessLevitate` (31)
- [x] `FindNearestGeneralSection` (27)
- [x] `RecordNextTrailNode` (26)

### Peatones (`pedestrn.c`)

- [ ] `RescanPedProximity` (125)
- [x] `SetCharacterDirection` (95)
- [ ] `PedScanForObjects` (69)
- [ ] `MungeNapalm` (68)
- [ ] `FUN_004d2320` (66)
- [x] `RecacheAndSetFace` (48)
- [x] `SetBoner` (46)
- [x] `SetPedXZDirection` (42)
- [ ] `MungePedestrians` (35)
- [x] `MorphCharacterBonePositions` (31)
- [x] `DRVector3SafeCross` (29)
- [ ] `CheckForAvoidingAction` (29)
- [ ] `RepulseIt` (27)
- [ ] `ScoreForKilledPedestrian` (27)
