# Pendientes de igualar con el exe (Dreamcast)

Lista generada comparando las llamadas del asm del exe con el C que se compila para Dreamcast.
Incluye falsos positivos (funciones expandidas a mas de dos niveles); cada una hay que revisarla.

## Igualadas despues de generar la lista (ignorar abajo)

- powerup.c GotPowerupX y GotPowerupEarwig, powerups.c ShitMine (C reescrito desde el asm)
- drone.c CalculateDrivingInfo, MoveThisDroneCar, MoveThisDronePlane, DoDronePerGameFrameStuff, DroneStateFuncReset,
  CheckDroneInSensiblePlace..., InitDroneCollisionObject, InitDrones (traducidas con tools/x86toc.py)

## Confirmadas como vacias o a medias

- skidmark.c ReadSpillData y world.c ReadSmashableEnvironment: sin verificar
- NOT_IMPLEMENTED: replay, red, video y camara FrozenCamera (car.c)
- crush.c: la forma de colision del auto no se deforma en Dreamcast (shortcut)

## Candidatas (llamadas del exe que el C no alcanza)

```
replay.c PollActionReplayControls [asm 423, st 1] EdgeTriggerModeOff PDGetTotalTime ARGetReplayRate PDAnyKeyDown KeyIsDown DRS3StopAllOutletSoundsExceptCDA RenderAFrame ARToggleReplay GetMiscString NewTextHeadupSlot EitherMouseButtonDown GetMousePosition PickActionReplayManualCameraTarget MovieRecordButtonPressed ChangeCameraType ARGetReplayDirection ARSetReplayDirection ARReplayPauseState ARSetPause ARSetReplayRate FUN_00403210 GetNextReplayRecordState MungeCarGraphics GrooveThoseDelics FUN_00403c70 ARGoForwards ARGoBackwards
network.c DoNetScores2 [asm 651, st 1] Flash qsort FUN_0049a410 BrMatrix34Translate BrActorAdd BrZbSceneRender BrActorRemove BrActorAllocate BrFailure BrModelAllocate BrModelAdd sprintf LoadPixelmap BrMapAdd BrMaterialAllocate BrMaterialAdd DRTextWidth PolyFontText GetMiscString TimerString BrMaterialUpdate BrZbsSceneRender
video.c CreateMovie [asm 316, st 2] FUN_0056fde0 FUN_0056c640 FUN_0056a920 FUN_0056c6e0 BeginMediaEdits FUN_00570600 FUN_005705c0 FUN_0056d7e0 FUN_00570a40 FUN_005707e0 BrMemAllocate FUN_0056d8a0 L004e1250 LoadPixelmap BrFailure dr_dprintf FUN_004e1400 FUN_0056d8c0 FUN_0056b440
netgame.c SendCarData [asm 434, st 3] NetStartBroadcastContents NetBroadcastContents NetGetToHostContents GetHierarchyNetworkSize GetHierarchyNetworkStuff FatalError NetGetToPlayerContents CompressCarDataChunk SetAllShapeStatusFlags ClearShapeStatusFlag CarShapeNeedsSendingToPlayer FUN_0043d900 EncodeNetShapeData CompressPlane SendDetachedNonCarData SendSplitHalfNonCarData SendNonCar SendLocalCarData
powerup.c GotPowerupX [asm 390, st 59] GetPedCount IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells GetHowMuchBloodAndSnotToSmearAbout ARPowerupLose NetBuildGuaranteedMessage NetGuaranteedSendMessageToAllPlayers QueueIconGoing GetMiscString sprintf ARPowerupGot BrMaterialUpdate RenderThisHeadup
input.c KeyIsDown [asm 239, st 11] PDReadJoysticks PDGetJoy1Button1 PDGetJoy1Button2 PDGetJoy1Button3 PDGetJoy1Button4 PDGetJoy2Button1 PDGetJoy2Button2 PDGetJoy2Button3 PDGetJoy2Button4 PDGetJoy1X PDGetJoy1Y PDGetJoy2X PDGetJoy2Y
input.c PDAnyKeyDown [asm 233, st 13] PDReadJoysticks PDGetJoy1Button1 PDGetJoy1Button2 PDGetJoy1Button3 PDGetJoy1Button4 PDGetJoy2Button1 PDGetJoy2Button2 PDGetJoy2Button3 PDGetJoy2Button4 PDGetJoy1X PDGetJoy1Y PDGetJoy2X PDGetJoy2Y
mainmenu.c DoVerifyQuit [asm 63, st 2] FadePaletteDown ClearEntireScreen GoingToInterfaceFromRace IRandomBetween RemoveTransientBitmaps EndMouseCursor TurnOffPanelFlics DRS3StopOutletSound LoadInterfaceStuff DoInterfaceScreen StartMouseCursor GoingBackToRaceFromInterface
replay.c PositionExternalCamera [asm 368, st 45] TestForNan SetCameraType GetRaceTime ViewNetPlayer GetRaceLeader GetMiscString NewTextHeadupSlot GeneralisedPositionExternalCamera GetCharacterMatrixPtr GetCurrentViewDroneMat GetCurrentViewDroneDirection
loading.c LoadPerRaceDroneStuff [asm 289, st 44] PathCat OpenPackFileAndSetTiffLoading LoadDroneActorsModels DRfopen FatalError PFfeof GetALineAndDontArgue LoadFunksAndGrooves PFfclose ClosePackFileAndSetTiffLoading ReadMechanicsShapes
interface.c Controls_Infunc [asm 228, st 42] LoadMenuSettings EdgeTriggerModeOff WaitForNoKeys EdgeTriggerModeOn PathCat DRfopen FatalError PFfgets BrMemAllocate PFfclose fscanf
drone.c DoDronePerGameFrameStuff [asm 224, st 12] MakeAISimpleEditSectionHere BrModelUpdate InitialiseEditModelsEtc CalcRenderBoundsCentre CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing ReallyAddDroneToPHIL DoDefaultDroneStateAction CrappyLittleVector3DPrintf StopProcessingThisDrone StartRenderingThisDrone StopRenderingThisDrone
movie.c MovieStopRecordingIfNecessary [asm 136, st 3] RenderAFrame CDSequenceEnd EndMediaEdits GetMediaDuration InsertMediaIntoTrack CloseMovieFile sprintf c2pstr FlattenMovieData PDFileDelete DisposeHandle
spark.c MungeShrapnel [asm 550, st 55] GetCarCount GetCarSpec GeneralCreateSplash CreateSplash FindNextChunk GetVelocitiesFromMatrices GetCharacterActorPtr PHILGetFirstObject PHILGetNextObject DRMatrix34PreRotateZ
pedestrn.c SpawnPedsOnFace [asm 499, st 95] floor BrMatrix34Identity BuildCharacterInstance sprintf BrMapFind FatalError BrMaterialFind BrMaterialUpdate SetPedMove SetCharacterDirectionAR
powerups.c ReadPowerupSmashables [asm 204, st 5] GetAnInt LoadSingleSound ReadShrapnelSpec ReadExplosion ReadSpillData ReadNonCarCuboidActivation ReadShrapnelSideEffects GetALineAndInterpretCommand GetAScalar GetPairOfInts
controls.c CheckOtherRacingKeys [asm 753, st 122] SetIntegerMapRenders AdjustRenderScreenSize DRS3StopOutletSound CheckHorn3D IsCarInTheSea CarWorldOffFallenCheckThingy SetFadedPalette floor CheckRecoverCost
powerups.c DoPowerupPeriodics [asm 326, st 16] IRandomBetween GotPowerupEarwig ARPowerupLose NetBuildGuaranteedMessage NetGuaranteedSendMessageToAllPlayers KeyIsDown GotPowerupX LosePowerupX KeyboardPowerupFinished
powerup.c GotPowerupEarwig [asm 325, st 10] GetPedCount IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells GetHowMuchBloodAndSnotToSmearAbout GetMiscString sprintf ARPowerupLose NetBuildGuaranteedMessage NetGuaranteedSendMessageToAllPlayers
powerups.c ShitMine [asm 289, st 87] ConfigureShitMine InitializeMineMotion PipeSingleMatrix34Type66 DRS3StartSound3D PlayExclusiveFFBEffect BrMatrix34ApplyP TestForObjectInSensiblePlace FUN_004226d0 CollideShitMine
pedestrn.c MungePedestrians [asm 2359, st 227] SetCharacterMoveAR PipeSinglePedPos SetCharacterPosition OrientationChanged AssertRootObjectsMatrix PercentageChance DoSpurt FindYVerticallyBelow
world.c ReadSmashableEnvironment [asm 362, st 63] LoadSingleSound ReadShrapnelSpec ReadExplosion ReadSpillData ReadNonCarCuboidActivation ReadShrapnelSideEffects GetPairOfInts LoadSmashableLevels
interface.c Controls_SlotActivated [asm 182, st 47] FRONTEND_Redraw BrPixelmapFill BrZbsSceneRender FRONTEND_DrawMenu PossibleLock DoMouseCursor PossibleUnlock PDScreenBufferSwap
interface.c Controls_SwitchKeymapSet [asm 106, st 5] PathCat PDFileUnlock DRfopen FatalError fprintf fputc PFfclose fscanf
pedestrn.c ReadPersonality [asm 1083, st 172] BrModelAllocate BrMaterialFind DRMaterialClone BrResStrDup BrMaterialUpdate BrModelAdd GetAVector3
loading.c LoadPanGameDroneInfo [asm 781, st 26] OpenPackFileAndSetTiffLoading OpenDroneFile strncpy GetAScalar GetThreeFloats GetPairOfFloats ClosePackFileAndSetTiffLoading
loading1.c DRfopen [asm 713, st 12] PFfopen GetALineWithNoPossibleService strchr PFfclose strstr DRfgetc2 PFungetc
pedestrn.c MungeNapalm [asm 594, st 121] SetPedMove MakePedNoise GetCharacterModelSet PipeSinglePedModelChange SetCharacterAllBonesModel GetCharacterBoneModel SetCharacterBoneModel
car.c FrozenCamera [asm 345, st 1] InitialiseExternalCamera GeneralisedPositionExternalCamera BrMatrix34ApplyP BrMatrix34PostRotateY CollideCameraWithOtherCars CollideCamera2 PointCameraAtCar
network.c NetService [asm 312, st 25] BrMemFree BrMemAllocate PDNetJoinGame NetGetContentsSize PDNetHostFinishGame PDNetLeaveGame NetSendMessageToAllPlayers
netgame.c DeclareWinner [asm 142, st 1] DoNetScores2 NetBuildGuaranteedMessage NetGuaranteedSendMessageToPlayer GetMiscString sprintf NetSendHeadupToPlayer NetGuaranteedSendMessageToAllPlayers
smash.c DoNetSmash [asm 124, st 1] GetCarSpec BrMatrix34Identity FillInBounds FindFacesInBox FUN_004f0d50 SmashEnvironment FlushSmashQueue
controls.c FUN_0045a670 [asm 92, st 1] BrActorRemove FUN_0044a8a0 ChangeHeadupFont CreateAccentPolyActor PathCat DRstrlwr PDEnumPath
piping.c ARToggleReplay [asm 86, st 1] dr_dprintf InitializeActionReplayPix GetTotalTime ARDoActionReplay S3SetSampleFilterCallbacks MovieStopRecordingIfNecessary DisposeReplayPixelmaps
controls.c FUN_0045acf0 [asm 77, st 1] BrActorRemove FUN_0044a8a0 ChangeHeadupFont CreateAccentPolyActor malloc sprintf FUN_0045a920
interface.c Controls_Outfunc [asm 61, st 7] PathCat PDFileUnlock DRfopen FatalError fprintf fputc PFfclose
interface.c FRONTEND_Setup [asm 462, st 46] LoadPixelmap GetAnInt GetAString BrModelLoad BrMatrix34Translate BrMatrix34PreScale
tokenval.c BrStringToTokenValue [asm 300, st 14] BrStrNCpy BrStrCpy BrTokenFindType BrTokenFind BrStrLen BrMemCpy
smashing.c MungeDelayedSideEffects [asm 164, st 18] GetTotalTime DoPullActorFromWorld BashObject SmashEnvironment MakeLiftGoUp ApplyInitialMovement
raycast.c FindYVerticallyBelow [asm 157, st 16] BrMatrix34Identity BrTransformToMatrix34 BrMatrix34PostTransform BrMatrix34Inverse BrMatrix34PostScale ActorPick2D
raycast.c FindBestY [asm 115, st 12] BrMatrix34Identity BrTransformToMatrix34 BrMatrix34PostTransform BrMatrix34Inverse BrMatrix34PostScale ActorPick2D
oil.c ProcessOilSpills [asm 472, st 88] IRandomBetween BrMatrix34PreRotateY FindFacesInBox CheckSingleFace NormalSideOfPlane
crush.c SwapShapesIfPossible [asm 441, st 87] CompressVector3 ExpandVector3 UpdateCollisionObject GetCarOverallBoundsMinY TestForCarInSensiblePlace
flap.c DoBending [asm 267, st 16] srand PercentageChance BendCar IRandomBetween DRS3StartSound3D
drone.c InitDrones [asm 186, st 16] InitDroneCollisionObject TestObjectOverlap PHILAddObject PHILSetObjectProperty BrMatrix34Copy
network.c DoNextJoinPoll [asm 119, st 24] PDNetJoinGame NetGetContentsSize BrMemFree PDNetHostFinishGame PDNetLeaveGame
graphics.c MapStuffBeforeRender [asm 100, st 4] PDGetTotalTime PossibleUnlock FRONTEND_Redraw DRPixelmapCopy DimRectangleClipped
interface.c LoadGameInFunc [asm 77, st 25] LoadMenuSettings FuckWithWidths EdgeTriggerModeOff WaitForNoKeys EdgeTriggerModeOn
opponent.c ProcessFollowPath [asm 1914, st 282] TurnOpponentPhysicsOff PDFatalError GetOpponentsSectionMinSpeed RematerialiseOpponentOnThisSection
crush1.c SplitCheck [asm 439, st 111] CompressVector3 DRScalarToU16 ExpandVector3 DRU16ToScalar
opponent.c MungeOpponents [asm 391, st 63] FastScalarCos CalcNegativeXVector memmove CalcDistanceFromHome
opponent.c ProcessThisOpponent [asm 252, st 18] TimeToStopStruggling GetOpponentsRealSection PipeSingleOppoRenderage RebuildActiveCarList
opponent.c ProcessReturnToStart [asm 243, st 46] PipeSingleOppoRenderage RebuildActiveCarList NewObjective FindNearestGeneralSection
powerups.c DrawPowerups [asm 227, st 4] DrawSinglePowerupIcon GetTotalTime DimRectangle DRPixelmapText
video.c FUN_004e1400 [asm 221, st 82] CloseMovieFile PDFileDelete sprintf DisposeHandle
video.c MovieRecordFrame [asm 193, st 39] CloseMovieFile PDFileDelete sprintf DisposeHandle
controls.c CheckRecoveryOfCars [asm 160, st 21] BrMatrix34ApplyP CreatePuffOfSmoke WeldCar DisableCar
input.c WaitForNoKeys [asm 146, st 4] PDGetTotalTime PDSetKeyArray SetJoystickArrays PDSetKeysFromJoystick
smashing.c MungeSmashMaterialNames [asm 144, st 8] sprintf PDFatalError BrResFree BrResStrDup
depth.c InstantDepthChange [asm 123, st 21] ProcessMaterials SwitchCarModels BrMaterialFind FogAccordingToGPSCDE
drone.c DroneStateFuncControlledMovement [asm 67, st 14] DRScalarToU16 PipeSingleDroneStraightPos PipeDroneMatrix PDEnterDebugger
controls.c ToggleMap [asm 44, st 2] GetMiscString NewTextHeadupSlot PDGetTotalTime PixelmapSwapByteOrder
world.c AddGroovidelics [asm 940, st 208] BrMemCalloc BrMemFree GetAScalar
drone.c CalculateDrivingInfo [asm 754, st 17] BrMatrix34Rotate BrMatrix34LPInverse BrMatrix34ApplyV
displays.c MapOverlay [asm 703, st 55] FancyDrawLine BrPixelmapLine sign
spark.c RenderSparks [asm 634, st 156] BrMatrix4Perspective BrMatrix4Scale BrMatrix4Mul
spark.c RenderSmoke [asm 584, st 105] GetTotalTime SRandomBetween DRMatrix34TApplyP
font.c CreatePolyFont [asm 475, st 129] BrModelAllocate ColourVertices BrModelAdd
opponent.c ProcessCurrentObjective [asm 347, st 24] CalcRaceRoute ObjectiveComplete sprintf
crush.c InitPhysMasterCrushData [asm 307, st 45] AllocateShapePolyhedron SetUpShapeLimitingStuff tolower
physics.c PrepareObject [asm 178, st 7] MakeObjectListDoSomething CheckForObjectHierachyTouchingAnotherObject CheckForObjectHierachyTouchingObjectList
input.c AnyKeyDown [asm 112, st 3] PDSetKeyArray SetJoystickArrays PDSetKeysFromJoystick
world3.c LoadTrack [asm 2349, st 415] BrResClass BrResSize
graphics.c ProcessShadow [asm 2315, st 304] MungeClipPlane BrMatrix34ApplyV
tintedpoly.c CreateTintedPoly [asm 687, st 153] BrMaterialAllocate BrMaterialAdd
interface-main.c FRONTEND_MainMenuHandler [asm 670, st 155] MungeMetaCharactersChar MungeMetaCharactersNum
loadtif.c LoadTiffTexture_Ex2 [asm 632, st 75] fread FindPaletteColour
utility.c GenerateDarkenedShadeTable [asm 597, st 51] BrPixelmapLoad BrPixelmapSave
datafile.c StructWriteTextSub [asm 545, st 83] BrFailure L0052ade0
powerups.c LoadPowerups [asm 508, st 102] BrMapFind GetAScalar
flicplay.c PlayNextFlicFrame [asm 481, st 68] DRSetPaletteEntries MemReadS16
opponent.c LoadInOppoPaths [asm 458, st 141] BrMemFree FindNearestGeneralSection
init.c InitRace [asm 378, st 113] LoadTrack NewTextHeadupSlot
datafile.c DfStructWriteBinary [asm 318, st 97] BrFailure L0052a140
opponent.c RebuildActiveCarList [asm 312, st 65] PHILGetFirstObject PHILGetNextObject
controls.c PollCarControls [asm 280, st 86] PratcamEvent PDPlayFFBEffect
utility.c PrintScreen [asm 269, st 7] BrPixelmapDirectLock BrPixelmapDirectUnlock
crush.c InitPhysCrushDataCB [asm 257, st 45] PDFatalError BrMatrix34ApplyP
crush1.c TotallyRepairACar [asm 255, st 45] ActorsGroove PipeSingleVector3
network.c NetSendHeadupToAllPlayers [asm 251, st 8] PDGetTotalTime PDNetSendMessageToAddress
smashing.c FlushSmashQueue [asm 245, st 83] GotPowerup MayQueuePowerupRespawn
drone.c DroneStateFuncReset [asm 237, st 18] PHILRemoveObject PipeDroneMatrix
world.c SaveAdditionalActors [asm 210, st 35] BrActorRemove BrActorAdd
assocarr.c BrAssociativeArraySetEntry [asm 199, st 22] BrTokenType BrResStrDup
crush.c CrushBendFlapRend [asm 191, st 63] NetStartBroadcastContents NetBroadcastContents
crush.c InitPhysModCrushData [asm 174, st 41] BrMatrix34Copy qsort
spark.c AFEModelUpdate [asm 162, st 35] DRActorEnumRecurse ForEveryCarMaterial
oppoproc.c CalcSOCs [asm 160, st 35] GetOpponentsSectionStartNodePoint GetOpponentsSectionFinishNodePoint
graphics.c FancyDrawLine [asm 152, st 3] PDGetTotalTime DRPixelmapBlendedLine
skidmark.c ReadSpillData [asm 135, st 24] BrMaterialFind FatalError
datafile.c DfStructSizeBinary [asm 123, st 32] BrFailure L0052ab30
graphics3.c CheckMapMoveKeys [asm 110, st 20] InitMap SaveOptions
devlist.c BrDevFindMany [asm 71, st 15] BrSystemConfigQueryString BrDevAddConfig
devlist.c BrDevContainedCount [asm 63, st 16] BrSystemConfigQueryString BrDevAddConfig
powerups.c MungePowerupStuff [asm 29, st 4] PipeSinglePowerupRespawn DoPowerupRespawnSmash
crush.c FUN_004f18d0 [asm 1921, st 436] L004f18d0
pedestrn.c SetUpCharacterForm [asm 1872, st 276] GetAVector3
world.c AddFunkotronics [asm 1617, st 439] BrMemCalloc
car.c IncidentCam [asm 935, st 331] L0040f790
car.c GeneralisedPositionExternalCamera [asm 906, st 179] GetRuntimeVariable
cutscene.c PlaySmackerFile [asm 870, st 268] GetRegisterSourceLocation
opponent.c RematerialiseOpponent [asm 748, st 225] BrVector3SetFloat
opponent.c ProcessPursueAndTwat [asm 736, st 136] sprintf
car.c MungeCarGraphics [asm 732, st 146] ChangeAmbientPratcam
physics.c FUN_004b8350 [asm 658, st 218] L004b8350
netgame.c CalcPlayerScores [asm 644, st 206] CancelPendingCunningStunt
drone.c MoveThisDronePlane [asm 619, st 15] BrMatrix34ApplyV
finteray.c ActorBoxPick [asm 560, st 83] L0045f8c0
pedestrn.c SetCharacterMove [asm 536, st 145] FindYVerticallyBelow2
raycast.c FUN_004228b0 [asm 522, st 124] CullPlacementFaces
datafile.c StructReadTextSub [asm 511, st 104] L0052b720
drone.c MoveThisDroneCar [asm 470, st 19] BrMatrix34ApplyV
opponent.c RecordOpponentTwattageOccurrence [asm 429, st 113] GetCarCount
sound.c InitSound [asm 418, st 85] S3StopSound
car.c ControlOurCar [asm 413, st 85] BrMatrix34Copy
loading.c LoadFunksAndGrooves [asm 407, st 55] DRActorEnumRecurse
v1dbfile.c WriteModel [asm 377, st 43] DfStructWriteArray
loading.c LoadDroneActorsModels [asm 357, st 76] DRActorEnumRecurse
structur.c CheckCheckpoints [asm 353, st 63] CheckSingleFace
audio.c S3SoundBankReadEntry [asm 353, st 83] sscanf
interface.c FRONTEND_GenericMenuHandler [asm 349, st 86] UpdateScrollPositions
drone.c LoadInDronePaths [asm 343, st 81] InitDroneSpec
displays.c DoMapOverlays [asm 332, st 55] DrawMapBlip
physics.c FUN_004b9230 [asm 324, st 76] L004b9230
datafile.c DfStructReadBinary [asm 321, st 101] L0052a610
lexer.c lexerAdvance [asm 317, st 79] BrStrICmp
crush.c InitialiseSpamCrush [asm 309, st 52] DistSq
sound.c MungeEngineNoise [asm 304, st 77] S3StopSound
crush.c SetUpShapeLimitingStuff [asm 299, st 85] DRActorEnumRecurseWithTranslation
loading1.c EncodeFile [asm 292, st 56] memmove
network.c NetSendHeadupToEverybody [asm 261, st 10] PDNetSendMessageToAddress
crush.c LoadSmashableLevels [asm 249, st 51] ReadSmashableInitialSpeed
physics.c TranslateObject [asm 243, st 86] L004c18d0
world.c DisposeTexturingMaterials [asm 240, st 12] BrModelUpdate
interface.c FRONTEND_CreateMenu [asm 239, st 62] PDGetTotalTime
drone.c CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing [asm 234, st 5] TestObjectOverlap
brucetrk.c ExtractColumns [asm 228, st 40] BrActorEnum
tintedpoly.c UpdateFirePoly [asm 228, st 54] fclose
physics.c InternalPrepareObject [asm 224, st 78] L004b99e0
physics.c MoveJointedObject [asm 212, st 39] PhysicsObjectsWeightedSquareSum
image.c BrImageReference [asm 211, st 39] HostImageLoad
opponent.c CalcRaceRoute [asm 209, st 51] FindNearestGeneralSection
sample.c S3BufferWav [asm 206, st 46] memmove
crush.c FUN_00432b80 [asm 205, st 67] DistSq
actsupt.c CameraToScreenMatrix4 [asm 204, st 29] BrMatrix4Perspective
v1dbfile.c WriteActor [asm 204, st 36] L00524400
flicplay.c StartFlic [asm 201, st 59] PFfread
piping.c PipeCarPositions [asm 195, st 53] ARAddDataToSession
pedestrn.c FUN_004cd9e0 [asm 168, st 43] L004cd9e0
opponent.c CalcReturnToStartPointRoute [asm 156, st 42] FindNearestGeneralSection
pmfile.c WritePixelmap [asm 155, st 8] L00539170
mainloop.c MungeAIWorld [asm 152, st 13] PDGetMicroseconds
utility.c GlorifyMaterial [asm 144, st 48] tolower
world.c FreeTrack [asm 142, st 60] DRActorEnumRecurse
physics.c ProcessDrag2 [asm 138, st 27] L004b6ce0
crush.c FUN_0043c7a0 [asm 135, st 40] DistSq
spark.c LoadInKevStuff [asm 130, st 10] BrMaterialFind
utility.c DRPixelmapCopy [asm 130, st 4] BrFailure
main.c ServiceGameInRace [asm 127, st 4] PDGetMicroseconds
interface.c ToggleSelection [asm 125, st 11] BrPixelmapCopy
physics.c MergeBoundsIntoParent [asm 120, st 28] L004b9ce0
car.c ApplyPhysicsToCars [asm 117, st 36] DRS3StopSound
sound.c ReadSoundGenerators [asm 116, st 30] BrModelFind
smashing.c MungeGlassFragments2 [asm 111, st 33] BrActorRemove
actsupt.c ActorToBounds [asm 104, st 20] L0051ebc0
tokenval.c templateMakeMap [asm 96, st 33] BrTokenCreate
tokenval.c BrTokenValueQueryAll [asm 93, st 34] BrTokenCreate
car.c PangToCamera [asm 84, st 23] BrMatrix34PreRotateX
controls.c CheckSystemKeys [asm 83, st 7] KeyIsDownNoMouldiness
physics.c TestPairOverlap [asm 82, st 30] L004293c0
physics.c ClampObjectSpin [asm 76, st 21] FUN_004bc8e0
network.c NetGetNextMessage [asm 75, st 5] PDGetMicroseconds
crush.c SelectCrushNetwork [asm 74, st 28] L0049cd90
pattern.c BrNamePatternMatch [asm 73, st 29] L00529860
physics.c FUN_004b9650 [asm 72, st 43] L004b9650
interface-options.c Options_Infunc [asm 67, st 33] SelectThisItemIn
powerups.c ResetPowerups [asm 67, st 25] BrActorRemove
smash.c RepairSmash [asm 63, st 7] GetTotalTime
tokenval.c BrTokenValueQueryAllSize [asm 62, st 19] BrTokenCreate
loadsave.c StartSavedGamesList [asm 62, st 19] SplungeSomeData
resource.c ResSizeTotal [asm 59, st 3] L00527ad0
audio.c S3ServiceChannel [asm 58, st 7] PDS3StopSampleChannel
utility.c FindExceptionInList [asm 57, st 5] tolower
graphics2.c SetFadedPalette [asm 55, st 9] PDSetPalette
crush.c DRActorEnumRecurseWithTranslation [asm 51, st 21] L0042b760
loadsave.c DoSaveGame [asm 48, st 24] SplungeSomeData
physics.c RepositionObjectGroup [asm 40, st 14] L004c2830
audio.c S3CalculateRandomizedFields [asm 39, st 6] S3IRandomBetweenLog__dup
datafile.c DfStructSizeText [asm 36, st 11] L0052be60
piping.c ARStartPipingSession [asm 31, st 1] EndPipingSession2
audio.c S3StopOutletSound [asm 31, st 10] S3ServiceSpatialSound
sample.c S3GetDescriptorByID [asm 28, st 11] L00565a3d
physics.c MakeObjectListDoSomething [asm 21, st 7] L004b9f40
car.c PipeNonCarObject [asm 19, st 13] AddNonCarActorToPipingSession

```