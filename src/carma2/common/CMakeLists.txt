add_library(carpocalypse2_headers INTERFACE)
target_include_directories(carpocalypse2_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>"
)

add_library(c2_common STATIC
    ../include/carpocalypse2_macros.h
    ../include/carpocalypse2_types.h

    aiworld.c
    aiworld.h
    animation.c
    animation.h
    apo.c
    apo.h
    brucetrk.c
    brucetrk.h
    camera.c
    camera.h
    car.c
    car.h
    compress.c
    compress.h
    controls.c
    controls.h
    crush.c
    crush.h
    crush1.c
    crush1.h
    crush2.c
    crush2.h
    cutscene.c
    cutscene.h
    demo.c
    demo.h
    depth.c
    depth.h
    displays.c
    displays.h
    drfile.c
    drfile.h
    drmem.c
    drmem.h
    drone.c
    drone.h
    errors.c
    errors.h
    explosions.c
    explosions.h
    finteray.c
    finteray.h
    flap.c
    flap.h
    flicplay.c
    flicplay.h
    fog.c
    fog.h
    font.c
    font.h
    frontend.c
    frontend.h
    frontend_changecar.c
    frontend_changecar.h
    frontend_controls.c
    frontend_controls.h
    frontend_credits.c
    frontend_credits.h
    frontend_graphics.c
    frontend_graphics.h
    frontend_loadgame.c
    frontend_loadgame.h
    frontend_main.c
    frontend_main.h
    frontend_netsync.c
    frontend_netsync.h
    frontend_network.c
    frontend_network.h
    frontend_network_options.c
    frontend_network_options.h
    frontend_networksummary.c
    frontend_networksummary.h
    frontend_newgame.c
    frontend_newgame.h
    frontend_options.c
    frontend_options.h
    frontend_quit.c
    frontend_quit.h
    frontend_startgame.c
    frontend_startgame.h
    frontend_wrecks.c
    frontend_wrecks.h
    funk.c
    funk.h
    funks.c
    funks.h
    globvars.c
    globvars.h
    globvrbm.c
    globvrbm.h
    globvrkm.c
    globvrkm.h
    globvrme.c
    globvrme.h
    globvrpb.c
    globvrpb.h
    grafdata.c
    grafdata.h
    graphics.c
    graphics.h
    graphics1.c
    graphics1.h
    graphics2.c
    graphics2.h
    graphics3.c
    graphics3.h
    hull.c
    hull.h
    init.c
    init.h
    input.c
    input.h
    interface.c
    interface.h
    interface-changecar.c
    interface-changecar.h
    interface-graphics.c
    interface-graphics.h
    interface-main.c
    interface-main.h
    interface-netsync.c
    interface-netsync.h
    interface-network.c
    interface-network.h
    interface-network_options.c
    interface-network_options.h
    interface-networksummary.c
    interface-networksummary.h
    interface-newgame.c
    interface-newgame.h
    interface-options.c
    interface-options.h
    interface-quit.c
    interface-quit.h
    interface-scrollers.c
    interface-startgame.c
    interface-startgame.h
    interface-wrecks.c
    interface-wrecks.h
    intrface.c
    intrface.h
    istring.c
    istring.h
    joystick.c
    joystick.h
    lighting.c
    lighting.h
    loading.c
    loading.h
    loading1.c
    loading1.h
    loading2.c
    loading2.h
    loading3.c
    loading3.h
    loadsave.c
    loadsave.h
    loadtif.c
    loadtif.h
    loadtif_zlib.c
    loadtif_zlib.h
    main.c
    main.h
    mainloop.c
    mainloop.h
    mainmenu.c
    mainmenu.h
    matching_globals.c
    menuoptions.c
    menuoptions.h
    movie.c
    movie.h
    netgame.c
    netgame.h
    network.c
    network.h
    newgame.c
    newgame.h
    oil.c
    oil.h
    opponent.c
    opponent.h
    oppoproc.c
    oppoproc.h
    options.c
    options.h
    packfile.c
    packfile.h
    pedestrn.c
    pedestrn.h
    phil.c
    phil.h
    physics.c
    physics.h
    physics_collision.c
    piping.c
    piping.h
    polyfont.c
    polyfont.h
    powerup.c
    powerup.h
    powerups.c
    powerups.h
    pratcam.c
    pratcam.h
    racemem.c
    racemem.h
    racestrt.c
    racestrt.h
    racesumm.c
    racesumm.h
    radhelp.c
    radhelp.h
    raycast.c
    raycast.h
    replay.c
    replay.h
    replay_callbacks.c
    replay_callbacks.h
    replay_workers.c
    runtime.c
    runtime.h
    shrapnel.c
    shrapnel.h
    skidmark.c
    skidmark.h
    smash.c
    smash.h
    smashing.c
    smashing.h
    sound.c
    sound.h
    spark.c
    spark.h
    structur.c
    structur.h
    temp.c
    temp.h
    timer.c
    timer.h
    timers.c
    timers.h
    tinted.c
    tinted.h
    tintedpoly.c
    tintedpoly.h
    trig.c
    trig.h
    utility.c
    utility.h
    video.c
    video.h
    volume.c
    volume.h
    win95net.c
    win95net.h
    win95sys.c
    win95sys.h
    world.c
    world.h
    world1.c
    world1.h
    world2.c
    world2.h
    world3.c
    world3.h
)
target_include_directories(c2_common
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)
target_link_libraries(c2_common
    PUBLIC
        carpocalypse2_headers
        BRender::Headers
        c2_hooks
        c2_platform
        S3::S3
        TIFF::TIFF
        ZLIB::ZLIB
        QuickTime::Dummy
        Smackw32::Smackw32
)
if(CARPOCALYPSE2_PLATFORM_WIN32)
    target_link_libraries(c2_common PUBLIC DirectX::dinput)
endif()

if(NOT MSVC)
    # the decompiled code reads floats through int pointers: no aliasing assumptions
    target_compile_options(c2_common PRIVATE -fpermissive -w -fno-strict-aliasing)
endif()

if(DREAMCAST)
    # no network game on the console: dc_nonet.c stands in
    get_target_property(c2_sources c2_common SOURCES)
    list(FILTER c2_sources EXCLUDE REGEX "(netgame|network|win95net|frontend_net[a-z_]*|interface-net[a-z_]*)\.c$")
    set_property(TARGET c2_common PROPERTY SOURCES ${c2_sources} dc_nonet.c)
endif()

if(DREAMCAST)
    # 16 MB of RAM: size over speed, except the code that runs every race frame
    target_compile_options(c2_common PRIVATE -Os)
    set_source_files_properties(car.c crush.c finteray.c physics.c pedestrn.c raycast.c brucetrk.c world.c
        font.c graphics.c graphics2.c world3.c drone.c utility.c opponent.c controls.c displays.c depth.c input.c spark.c skidmark.c flap.c
        PROPERTIES COMPILE_OPTIONS -O2)
endif()

if(DREAMCAST)
    c2_dc_asm(c2_common PointEdgeDistSq sh4/geom.S)
    c2_dc_asm(c2_common DRVector3SafeCross sh4/geom.S)
    c2_dc_asm(c2_common FUN_0045e020 sh4/geom.S)
    c2_dc_asm(c2_common SoftnessOfNearestPointCB sh4/geom.S)
    c2_dc_asm(c2_common FUN_0045d5e0 sh4/geom.S)
    c2_dc_asm(c2_common LineSphereColl sh4/geom.S)
    c2_dc_asm(c2_common ControlCar2 sh4/car.S)
    c2_dc_asm(c2_common ControlCar3 sh4/car.S)
    c2_dc_asm(c2_common SetCarSuspGiveAndHeight sh4/car.S)
    c2_dc_asm(c2_common ControlCar4 sh4/car.S)
    c2_dc_asm(c2_common ControlCar5 sh4/car.S)
    c2_dc_asm(c2_common ApplyNonCarTumble sh4/car.S)
    c2_dc_asm(c2_common FUN_0045d920 sh4/geom.S)
    c2_dc_asm(c2_common SphereFaceCollide sh4/geom.S)
    c2_dc_asm(c2_common SetBoner sh4/ai.S)
    c2_dc_asm(c2_common RecacheAndSetFace sh4/ai.S)
    c2_dc_asm(c2_common FindNearestGeneralSection sh4/ai.S)
    c2_dc_asm(c2_common ProcessLevitate sh4/ai.S)
    c2_dc_asm(c2_common RecordNextTrailNode sh4/ai.S)
    c2_dc_asm(c2_common FinishCars sh4/car.S)
    c2_dc_asm(c2_common FUN_0043a5b0 sh4/geom.S)
    c2_dc_asm(c2_common SetPedXZDirection sh4/ai.S)
    c2_dc_asm(c2_common MorphCharacterBonePositions sh4/ai.S)
    c2_dc_asm(c2_common CalcEngineForce sh4/car.S)
    c2_dc_asm(c2_common MoveNonCar sh4/car.S)
    c2_dc_asm(c2_common FUN_00434320 sh4/geom.S)
    c2_dc_asm(c2_common ActorBoxPick sh4/ray.S)
    c2_dc_asm(c2_common FUN_004236a0 sh4/ray.S)
    c2_dc_asm(c2_common NewCalcGetNearPlayerRoute sh4/ai.S)
    c2_dc_asm(c2_common ProcessPursueAndTwat sh4/ai.S)
    c2_dc_asm(c2_common ProcessTetrahedronPolyhedronCollisionShape sh4/physics.S)
    c2_dc_asm(c2_common FUN_004bc190 sh4/physics.S)
    c2_dc_asm(c2_common FUN_004c0430 sh4/physics.S)
    c2_dc_asm(c2_common FUN_004becf0 sh4/physics.S)
    c2_dc_asm(c2_common FUN_00427870 sh4/ray.S)
    c2_dc_asm(c2_common DamageCarInDirection sh4/geom.S)
    c2_dc_asm(c2_common MoveAndCollideCar sh4/car.S)
    c2_dc_asm(c2_common SetCharacterDirection sh4/ped.S)
    c2_dc_asm(c2_common RqBackSub sh4/physics.S)
    c2_dc_asm(c2_common FUN_004b77b0 sh4/physics.S)
    c2_dc_asm(c2_common FUN_004c5830 sh4/physics.S)
    c2_dc_asm(c2_common FUN_004c4f40 sh4/physics.S)
    c2_dc_asm(c2_common DCRotateRow sh4/hud.S)
    c2_dc_asm(c2_common DCMaskedRow16 sh4/hud.S)
    c2_dc_asm(c2_common DCBoxPickScan sh4/pick.S)
    c2_dc_asm(c2_common DCRayPickScan sh4/pick.S)
    c2_dc_asm(c2_common DCPedCull sh4/ai.S)
    c2_dc_asm(c2_common DCPedSkip sh4/ai.S)
    c2_dc_asm(c2_common DCSectionScan sh4/ai.S)
    c2_dc_asm(c2_common DCColumnOutside sh4/colcull.S)
    c2_dc_asm(c2_common FUN_00424990 sh4/ray.S)
    c2_dc_asm(c2_common FUN_00425630 sh4/ray.S)
    c2_dc_asm(c2_common PickBoundsTestRay__raycast sh4/ray.S)
    c2_dc_asm(c2_common PickBoundsTestRay__finteray sh4/ray.S)
    c2_dc_asm(c2_common FUN_00423320 sh4/ray.S)
    c2_dc_asm(c2_common FUN_00423ed0 sh4/ray.S)
    c2_dc_asm(c2_common FUN_00424140 sh4/ray.S)
    c2_dc_asm(c2_common FUN_00424270 sh4/ray.S)
    c2_dc_asm(c2_common ActorPick2D sh4/ray.S)
    c2_dc_asm(c2_common DRModelPick2D_raycast sh4/ray.S)
    c2_dc_asm(c2_common FUN_004228b0 sh4/ray.S)
    c2_dc_asm(c2_common GetNewBoundingBox sh4/ray.S)
    c2_dc_asm(c2_common BoundsOverlapTest__finteray sh4/ray.S)
    c2_dc_asm(c2_common CheckSingleFace sh4/ray.S)
    c2_dc_asm(c2_common MultiRayCheckSingleFace sh4/ray.S)
endif()
