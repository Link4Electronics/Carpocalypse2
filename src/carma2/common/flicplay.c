#include "flicplay.h"

#include "displays.h"
#include "errors.h"
#include "globvars.h"
#include "graphics.h"
#include "input.h"
#include "loading.h"
#include "main.h"
#include "sound.h"
#include "utility.h"

#include "platform.h"

#include "brender/brender.h"

#include "carpocalypse2_macros.h"

#include "c2_string.h"
#include "flicplay.h"

#include "carpocalypse2_types.h"
#include "carpocalypse2_macros.h"

#ifdef __DREAMCAST__
extern void DCHudDirty(const void* first, int w, int h); /* core/pixelmap/pmmem.c */
#else
#define DCHudDirty(first, w, h) ((void)0)
#endif
// GLOBAL: CARMA2_HW 0x00686218
tFlic_descriptor gPanel_flic[2] = { 0 };

// GLOBAL: CARMA2_HW 0x006862f8
tU32 gLast_panel_frame_time[2] = { 0 };

// GLOBAL: CARMA2_HW 0x006861f0
int gPanel_flic_left[2];

// GLOBAL: CARMA2_HW 0x00686200
int gPanel_flic_top[2];

// GLOBAL: CARMA2_HW 0x00686320
br_pixelmap* gPanel_buffer[2];

// GLOBAL: CARMA2_HW 0x00686208
br_pixelmap* gPalette;

// GLOBAL: CARMA2_HW 0x006861d8
void* gPalette_pixels;

// GLOBAL: CARMA2_HW 0x00686318
int gPlay_from_disk;

// GLOBAL: CARMA2_HW 0x00686330
char gLast_flic_name[14];

// GLOBAL: CARMA2_HW 0x00686308
int gPalette_fuck_prevention;

// GLOBAL: CARMA2_HW 0x00686310
int gTransparency_on;

// GLOBAL: CARMA2_HW 0x006861dc
extern int gTranslation_count;
// GLOBAL: CARMA2_HW 0x00686210
tTranslation_record* gTranslations;

// GLOBAL: CARMA2_HW 0x006861e0
tDR_font* gTrans_fonts[2];

// GLOBAL: CARMA2_HW 0x005964d0
extern tFlic_spec gMain_flic_list[372];
// GLOBAL: CARMA2_HW 0x00686328
tU32 gSound_time;

// GLOBAL: CARMA2_HW 0x00686300
int gSound_ID;

// GLOBAL: CARMA2_HW 0x0068630c
int gDark_mode;

// GLOBAL: CARMA2_HW 0x006861e8
extern tFlic_descriptor* gFirst_flic;
// GLOBAL: CARMA2_HW 0x006861f8
tU32 gPanel_flic_data_length[2];

// GLOBAL: CARMA2_HW 0x006861d0
tU8* gPanel_flic_data[2];

// GLOBAL: CARMA2_HW 0x00686314
int gPanel_flic_disable;

// GLOBAL: CARMA2_HW 0x0068620c
int gPending_pending_flic;

// GLOBAL: CARMA2_HW 0x005964c8
int gPending_flic = -1;

// GLOBAL: CARMA2_HW 0x0068b8b4
float gFlic_sound_delay_pre_smack;

// GLOBAL: CARMA2_HW 0x0068b8b8
float gFlic_sound_delay_post_smack;

// GLOBAL: CARMA2_HW 0x0068b8bc
float gFlic_sound_delay_not_in_demo;

// GLOBAL: CARMA2_HW 0x0068b8c0
float gFlic_sound_delay_post_demo;

// GLOBAL: CARMA2_HW 0x006861dc
int gTranslation_count;

// GLOBAL: CARMA2_HW 0x006861e8
tFlic_descriptor* gFirst_flic;

// GLOBAL: CARMA2_HW 0x005964d0
tFlic_spec gMain_flic_list[372] = {
    { "MAINSTIL.FLI", 1, 0, 0, 0, 0, 25, },
    { "DEMSTRT2.FLI", 1, 0, 0, 0, 0, 0, },
    { "DEMSTRT1.FLI", 1, 0, 0, 0, 0, 0, },
    { "NEWFLIC.FLI", 1, 0, 0, 0, 0, 0, },
    { "GOTOFLIC.FLI", 1, 0, 0, 0, 0, 0, },
    { "ENDFLIC.FLI", 1, 0, 0, 0, 0, 0, },
    { "OVERFLIC.FLI", 1, 0, 0, 0, 0, 0, },
    { "DEMO8.FLI", 1, 0, 0, 0, 0, 0, },
    { "COMPLETE.FLI", 1, 0, 0, 0, 0, 0, },
    { "DEMOEND.FLI", 1, 0, 0, 0, 0, 0, },
    { "MAINSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "MAINCNFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINCNGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINCNIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINABFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINABGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINQTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINQTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINSVFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINSVGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINLDFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINLDGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINRCFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINRCGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINARFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINARGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINOPFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINOPGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2STIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2COME.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2AWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "MAINRCGY.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAINARGY.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "SVVYSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SVVYAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "BGBUTTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "BGBUTTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SVVYOKIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "CANBUTIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "SAVECOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "SAVEAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "SMLBUTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SMLBUTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "SMLBUTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SMLBUTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "SAVECAIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NRACCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NRACAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCARCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NSUMSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NSUMAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPTCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPTAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPTDEIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT00GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT00FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "LOADSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "LOADCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "LOADAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "LOADHIFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "LOADHIGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT01GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT01FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT02GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT02FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT03GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "NEWGHLFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGHLGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGDNAV.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGDNGY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGDNFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGDNGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGDNIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWGCAIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWNSTIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWNSTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWNSTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "CHCKBXFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "CHCKBXGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "CHCKBXON.FLI", 0, 0, 0, 0, 0, 0, },
    { "CHCKBXOF.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTON.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWNCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NEWNAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "NETTCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NETTAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NETOCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NETOAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NETNCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NETNAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTOF.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT03FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "NOPT04GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT04FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT05GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILL1FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILL1GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILLIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILL2FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILL2GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILL3FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SKILL3GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHOCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHOAWAY.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHOOPIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "ERRRSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT05FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT06GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT06FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT07GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "QUT1STIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "QUT2STIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "QUT3STIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT07FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT08GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "QUITOKIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT08FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT09GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT09FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT10GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "OPTNCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "OPTNAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "NOPT10FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT11GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "OPTNSNIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "OPTNCNIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "OPTNGRIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "OPTNMSIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NOPT11FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "SNDOCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "SNDOAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "DNEBUTIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "SNDOOLFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SNDOOLGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "GRPHCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPHAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "NCHO00GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO01GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO02GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO03GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO04GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO05GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO06GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "CNTLCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTLAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "CNTLDNIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTLCAIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTLDFIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTLMRIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTLDNFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTLDNGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "CNTLSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "OTHRCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "OTHRAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "NCHO00FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO01FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO02FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO03FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO04FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO05FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NCHO06FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "STRTSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "STRTCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "STRTAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "CNTL00FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "CNTL00GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "STRTCRIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "STRTPSIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "STRTSRIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "STRTCCIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSHSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSCSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSHSTIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSHENIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSCLVIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSHSTEN.FLI", 0, 0, 0, 0, 0, 0, },
    { "NTSXSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "VWSC2IN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "VWIN2OPP.FLI", 0, 0, 0, 0, 0, 0, },
    { "VWOPP2SC.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "", },
    { "", },
    { "2BUTONFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "2BUTONGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "VWOPUPIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "VWOPDWFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "VWOPDWGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "VWOPDWIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "CHRCCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "CHRCAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "CHCRCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "CHCRAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "GRPH00GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH01GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH02GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH03GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH04GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH05GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH06GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH07GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH08GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH09GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH10GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH11GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "", },
    { "PARTARGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTARIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTPFIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTOFIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "PARTEXIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTSPIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTARGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTPFGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "PARTOFGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH00FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH01FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH02FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH03FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH04FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH05FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH06FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH07FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH08FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH09FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH10FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRPH11FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "PSRMCOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "PSRMAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "PSRMDIIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTOF.FLI", 0, 0, 0, 0, 0, 0, },
    { "RADBUTON.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "GRIDSTIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRIDAWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "GRIDLFFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRIDLFGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRIDLFIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRIDRTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRIDRTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "GRIDRTIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "DARECOME.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "DAREACIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "DARECHIN.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "SUM1STIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "SUM1AWAY.FLI", 0, 1, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "", },
    { "", },
    { "", },
    { "", },
    { "", },
    { "SUM2STIL.FLI", 0, 0, 0, 0, 0, 0, },
    { "BGBUT8GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "BGBUT8FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "DNBUT8IN.FLI", 0, 0, 0, 0, 0, 0, },
    { "BKBUT8IN.FLI", 0, 0, 0, 0, 0, 0, },
    { "BKBUTOFF.FLI", 0, 0, 0, 0, 0, 0, },
    { "BKBUTON.FLI", 0, 0, 0, 0, 0, 0, },
    { "", },
    { "", },
    { "", },
    { "MAI2QTFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2QTGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2LDFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2LDGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2N1FL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2N1GL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2NNFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2NNGL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2OPFL.FLI", 0, 0, 0, 0, 0, 0, },
    { "MAI2OPGL.FLI", 0, 0, 0, 0, 0, 0, },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
};

// GLOBAL: CARMA2_HW 0x00599920
int gFlic_bunch0[29] = {
    0, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 35, 26,
    27, 36, 28, 29, 130, 131, 132, 42, 43, 135, 45
};

// GLOBAL: CARMA2_HW 0x00599998
int gFlic_bunch1[31] = {
    140, 141, 42, 43, 144, 145, 146, 147, 45, 150, 151, 42, 43, 154, 155,
    156, 160, 161, 42, 43, 154, 170, 171, 176, 177, 172, 180, 181, 42, 43, 154
};

// GLOBAL: CARMA2_HW 0x00599a18
int gFlic_bunch2[8] = {
    70, 71, 72, 73, 74, 56, 57, 59
};

// GLOBAL: CARMA2_HW 0x00599a38
int gFlic_bunch3[13] = {
    40, 41, 42, 43, 44, 45, 50, 51, 73, 74, 56, 57, 59
};

// GLOBAL: CARMA2_HW 0x00599a70
int gFlic_bunch4[22] = {
    80, 81, 82, 83, 84, 85, 42, 43, 88, 45, 110, 111, 42, 43, 45, 115,
    116, 117, 118, 119, 120, 121
};

// GLOBAL: CARMA2_HW 0x00599ac8
int gFlic_bunch5[5] = {
    100, 101, 42, 43, 45
};

// GLOBAL: CARMA2_HW 0x00599ae0
int gFlic_bunch6[51] = {
    190, 191, 192, 42, 43, 195, 200, 201, 210, 212, 213, 220, 221, 222,
    220, 221, 225, 230, 231, 42, 43, 154, 45, 220, 221, 222, 220, 221,
    225, 250, 251, 42, 43, 254, 255, 256, 154, 42, 43, 260, 220, 221,
    222, 220, 221, 225, 280, 281, 42, 43, 284
};

// GLOBAL: CARMA2_HW 0x00599bb0
int gFlic_bunch7[7] = {
    130, 131, 132, 42, 43, 135, 45
};

// GLOBAL: CARMA2_HW 0x00599bd0
int gFlic_bunch8[16] = {
    290, 291, 292, 293, 294, 295, 296, 297, 42, 43, 154, 301, 42, 43, 304, 305
};

// GLOBAL: CARMA2_HW 0x00599c10
tFlic_bunch gFlic_bunch[9] = {
    { CARPOCALYPSE2_ASIZE(gFlic_bunch0), gFlic_bunch0 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch1), gFlic_bunch1 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch2), gFlic_bunch2 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch3), gFlic_bunch3 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch4), gFlic_bunch4 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch5), gFlic_bunch5 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch6), gFlic_bunch6 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch7), gFlic_bunch7 },
    { CARPOCALYPSE2_ASIZE(gFlic_bunch8), gFlic_bunch8 },
};

// Use this function to avoid unaligned memory access.
// Added by DethRace
static void mem_write_u16(void* memory, tU16 u16) {

    memcpy(memory, &u16, sizeof(tU16));
}
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL AnyKeyDown(void);
extern void* C2_HOOK_CDECL BrMemAllocate();
extern void C2_HOOK_CDECL BrMemFree();
extern void C2_HOOK_FASTCALL DRPixelmapText(br_pixelmap* pPixelmap, int pX, int pY, const tDR_font* pFont, const char* pText, int pRight_edge);
extern tS3_sound_tag C2_HOOK_FASTCALL DRS3StartSound(tS3_outlet* pOutlet, tS3_sound_id pSound);
extern int C2_HOOK_FASTCALL DRTextWidth(const tDR_font* pFont, const char* pText);
extern int C2_HOOK_FASTCALL DoMouseCursor(void);
extern void C2_HOOK_FASTCALL EnsurePaletteUp(void);
extern int C2_HOOK_FASTCALL LoadFlic(int pIndex);
extern void C2_HOOK_FASTCALL MAMSUnlock(void** pPtr);
extern tU32 C2_HOOK_FASTCALL PDGetTotalTime(void);
extern void C2_HOOK_FASTCALL PDScreenBufferSwap(int pRendering_area_only);
extern int C2_HOOK_FASTCALL PFfclose(FILE* pFile);
extern void C2_HOOK_FASTCALL RemoveTransientBitmaps(int pGraphically_remove_them);
extern void C2_HOOK_FASTCALL ServiceGame(void);
extern void C2_HOOK_FASTCALL SwapScreen(void);
extern br_pixelmap* gBack_screen;
extern tS3_outlet* gEffects_outlet;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode);
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern tU32 C2_HOOK_FASTCALL GetFileLength(FILE* pF);
extern tU16 C2_HOOK_FASTCALL MemReadU16(char** pPtr);
extern tU32 C2_HOOK_FASTCALL MemReadU32(char** pPtr);
extern void C2_HOOK_FASTCALL MemSkipBytes(char** pPtr, int pBytes_to_skip);
extern br_size_t C2_HOOK_FASTCALL PFfread(void* buf, br_size_t size, unsigned int n, void* f);
extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);
extern tPath_name gApplication_path;
extern int gCancel_recover;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL MAMSLock(void** pPtr);
extern void C2_HOOK_FASTCALL PossibleService(void);
extern char gFile_mode_rb[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL DRSetPaletteEntries(br_pixelmap* pPalette, int pFirst_colour, int pCount);
extern tS16 C2_HOOK_FASTCALL MemReadS16(char** pPtr);
extern tS8 C2_HOOK_FASTCALL MemReadS8(char** pPtr);
extern tU8 C2_HOOK_FASTCALL MemReadU8(char** pPtr);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gString_0059ac9c[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchString_0059ac9c[];
#endif
// FUNCTION: CARMA2_HW 0x00461a40

int C2_HOOK_FASTCALL GetPanelFlicFrameIndex(int pIndex) {
    return gPanel_flic[pIndex].current_frame;
}

// FUNCTION: CARMA2_HW 0x004619a0
void C2_HOOK_FASTCALL DontLetFlicFuckWithPalettes(void) {
    gPalette_fuck_prevention = 1;
}

// FUNCTION: CARMA2_HW 0x004619b0
void C2_HOOK_FASTCALL LetFlicFuckWithPalettes(void) {
    gPalette_fuck_prevention = 0;
}

// FUNCTION: CARMA2_HW 0x004619c0
void C2_HOOK_STDCALL PlayFlicsInDarkness(void) {
    gDark_mode = 1;
}

// FUNCTION: CARMA2_HW 0x004619f0
void C2_HOOK_FASTCALL TurnFlicTransparencyOff(void) {
    gTransparency_on = 0;
}

// FUNCTION: CARMA2_HW 0x004619e0
void C2_HOOK_FASTCALL TurnFlicTransparencyOn(void) {
    gTransparency_on = 1;
}

// FUNCTION: CARMA2_HW 0x00461aa0
void C2_NAKED C2_HOOK_FASTCALL AssertFlicPixelmap(tFlic_descriptor_ptr pFlic_info, br_pixelmap* pDest_pixelmap) {
#ifndef CARPOCALYPSE2_MATCHING

    if (pDest_pixelmap != NULL) {
        pFlic_info->first_pixel = (tU8*)pDest_pixelmap->pixels
                                  + pFlic_info->x_offset
                                  + pFlic_info->y_offset * pDest_pixelmap->row_bytes;
    }
    pFlic_info->the_pixelmap = pDest_pixelmap;
#else
    __asm {
            test edx, edx
            je L00461abd
            movsx eax, word ptr [edx + 0x28]
            push esi
            mov esi, dword ptr [ecx + 0x40]
            imul esi, eax
            mov eax, dword ptr [ecx + 0x3c]
            add esi, eax
            mov eax, dword ptr [edx + 8]
            add esi, eax
            mov dword ptr [ecx + 0x28], esi
            pop esi
    L00461abd:
            mov dword ptr [ecx + 0x38], edx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00461ad0
int C2_NAKED C2_HOOK_FASTCALL StartFlic(char* pFile_name, int pIndex, tFlic_descriptor_ptr pFlic_info, tU32 pSize, tS8* pData_ptr, br_pixelmap* pDest_pixelmap, int pX_offset, int pY_offset, int pFrame_rate) {
#ifndef CARPOCALYPSE2_MATCHING
    tU16 claimed_speed;
    tU16 magic_number;
    tPath_name the_path;
    int total_size;

    if (gPlay_from_disk) {
        PathCat(the_path, gApplication_path, "ANIM");
        PathCat(the_path, the_path, pFile_name);
        pFlic_info->f = DRfopen(the_path, "rb");

        if (pFlic_info->f == NULL) {
            FatalError(kFatalError_CouldNotOpenFlicFile_S, pFile_name);
        }
        total_size = GetFileLength(pFlic_info->f);
        if (total_size >= 75000) {
            pFlic_info->bytes_in_buffer = 75000;
        } else {
            pFlic_info->bytes_in_buffer = total_size;
        }
        if (pFlic_info->data_start == NULL) {
            pFlic_info->data_start = BrMemAllocate(pFlic_info->bytes_in_buffer, kMem_misc);
        }

        pFlic_info->data = pFlic_info->data_start;
        strcpy(gLast_flic_name, pFile_name);
        fread(pFlic_info->data_start, 1, pFlic_info->bytes_in_buffer, pFlic_info->f);
        pFlic_info->bytes_still_to_be_read = total_size - pFlic_info->bytes_in_buffer;
    } else {
        pFlic_info->f = NULL;
        pFlic_info->data = (char*)pData_ptr;
    }
    pFlic_info->bytes_remaining = MemReadU32(&pFlic_info->data);
    magic_number = MemReadU16(&pFlic_info->data);
    if (magic_number == 0xaf11) {
        pFlic_info->new_format = 0;
    } else if (magic_number == 0xaf12) {
        pFlic_info->new_format = 1;
    } else {
        return -1;
    }

    pFlic_info->frames_left = MemReadU16(&pFlic_info->data);
    pFlic_info->current_frame = 0;
    pFlic_info->width = MemReadU16(&pFlic_info->data);
    pFlic_info->height = MemReadU16(&pFlic_info->data);
    if (MemReadU16(&pFlic_info->data) != 8) {
        FatalError(kFatalError_FlicFileWasNot8BitsDeep_S, gLast_flic_name);
    }
    MemSkipBytes(&pFlic_info->data, 2);
    claimed_speed = MemReadU16(&pFlic_info->data);
    MemSkipBytes(&pFlic_info->data, 0x6e);
    pFlic_info->the_pixelmap = pDest_pixelmap;

    if (pX_offset != -1) {
        pFlic_info->x_offset = pX_offset;
    } else if (pDest_pixelmap != NULL) {
        pFlic_info->x_offset = (pDest_pixelmap->width - pFlic_info->width) / 2;
    } else {
        pFlic_info->x_offset = 0;
    }
    if (pY_offset != -1) {
        pFlic_info->y_offset = pY_offset;
    } else if (pDest_pixelmap != NULL) {
        pFlic_info->y_offset = (pDest_pixelmap->height - pFlic_info->height) / 2;
    } else {
        pFlic_info->y_offset = 0;
    }

    if (pFrame_rate != 0) {
        pFlic_info->frame_period = 1000 / pFrame_rate;
    } else {
        if (claimed_speed == 0) {
            FatalError(kFatalError_CouldNotAscertainFrameRateForFlicFile, gLast_flic_name);
        }
        if (pFlic_info->new_format != 0) {
            pFlic_info->frame_period = claimed_speed;
        } else {
            pFlic_info->frame_period = 14 * claimed_speed;
        }
    }
    pFlic_info->the_index = pIndex;
    AssertFlicPixelmap(pFlic_info, pDest_pixelmap);
    return 0;
#else
    __asm {
            sub esp, 0x104
            mov eax, dword ptr [gPlay_from_disk]
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            cmp eax, edi
            mov dword ptr [esp + 0x10], edx
            mov esi, ecx
            je L00461bb3
            push offset gMatchString_0059ac9c
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x18]
            call PathCat
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x14]
            push esi
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0x14]
            call DRfopen
            mov ebx, dword ptr [esp + 0x118]
            cmp eax, edi
            mov dword ptr [ebx + 0x68], eax
            jne L00461b37
            push esi
            push 0xd
            call FatalError
            add esp, 8
    L00461b37:
            mov ecx, dword ptr [ebx + 0x68]
            call GetFileLength
            mov ebp, eax
            cmp ebp, 0x124f8
            jge L00461b4e
            mov dword ptr [ebx + 0x64], ebp
            jmp L00461b55
    L00461b4e:
            mov dword ptr [ebx + 0x64], 0x124f8
    L00461b55:
            cmp dword ptr [ebx + 4], edi
            jne L00461b6e
            mov eax, dword ptr [ebx + 0x64]
            push 0xfd
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [ebx + 4], eax
    L00461b6e:
            mov edx, dword ptr [ebx + 0x68]
            mov eax, dword ptr [ebx + 0x64]
            mov ecx, dword ptr [ebx + 4]
            push edx
            push eax
            mov edx, 1
            mov dword ptr [ebx], ecx
            call PFfread
            mov edi, esi
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gLast_flic_name
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebx + 0x64]
            sub ebp, eax
            xor edi, edi
            mov dword ptr [ebx + 0x60], ebp
            jmp L00461bc6
    L00461bb3:
            mov ebx, dword ptr [esp + 0x118]
            mov eax, dword ptr [esp + 0x120]
            mov dword ptr [ebx], eax
            mov dword ptr [ebx + 0x68], edi
    L00461bc6:
            mov ecx, ebx
            call MemReadU32
            mov ecx, ebx
            mov dword ptr [ebx + 0x2c], eax
            call MemReadU16
            cmp ax, 0xaf11
            jne L00461be2
            mov dword ptr [ebx + 0x58], edi
            jmp L00461bf3
    L00461be2:
            cmp ax, 0xaf12
            jne L00461d3d
            mov dword ptr [ebx + 0x58], 1
    L00461bf3:
            mov ecx, ebx
            call MemReadU16
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [ebx + 0x4c], eax
            mov dword ptr [ebx + 0x50], edi
            call MemReadU16
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [ebx + 0x44], eax
            call MemReadU16
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [ebx + 0x48], eax
            call MemReadU16
            cmp ax, 8
            je L00461c3f
            push offset gLast_flic_name
            push 0xf
            call FatalError
            add esp, 8
    L00461c3f:
            mov edx, 2
            mov ecx, ebx
            call MemSkipBytes
            mov ecx, ebx
            call MemReadU16
            mov edx, 0x6e
            mov ecx, ebx
            mov esi, eax
            call MemSkipBytes
            mov eax, dword ptr [esp + 0x128]
            mov ebp, dword ptr [esp + 0x124]
            cmp eax, -1
            mov dword ptr [ebx + 0x38], ebp
            jne L00461c8e
            cmp ebp, edi
            je L00461d4d
            mov edx, dword ptr [ebx + 0x44]
            xor eax, eax
            mov ax, word ptr [ebp + 0x34]
            sub eax, edx
            cdq
            sub eax, edx
            sar eax, 1
    L00461c8e:
            mov dword ptr [ebx + 0x3c], eax
    L00461c91:
            mov eax, dword ptr [esp + 0x12c]
            cmp eax, -1
            jne L00461cb8
            cmp ebp, edi
            je L00461cb3
            mov edx, dword ptr [ebx + 0x48]
            xor eax, eax
            mov ax, word ptr [ebp + 0x36]
            sub eax, edx
            cdq
            sub eax, edx
            sar eax, 1
            jmp L00461cb8
    L00461cb3:
            mov dword ptr [ebx + 0x40], edi
            jmp L00461cbb
    L00461cb8:
            mov dword ptr [ebx + 0x40], eax
    L00461cbb:
            mov ecx, dword ptr [esp + 0x130]
            cmp ecx, edi
            je L00461cd3
            mov eax, 0x3e8
            cdq
            idiv ecx
            mov dword ptr [ebx + 0x30], eax
            jmp L00461d0b
    L00461cd3:
            cmp si, di
            jne L00461ce9
            push offset gLast_flic_name
            push 0x10
            call FatalError
            add esp, 8
            jmp L00461d0b
    L00461ce9:
            cmp dword ptr [ebx + 0x58], edi
            je L00461cf9
            and esi, 0xffff
            mov dword ptr [ebx + 0x30], esi
            jmp L00461d0b
    L00461cf9:
            and esi, 0xffff
            mov ecx, esi
            shl ecx, 3
            sub ecx, esi
            shl ecx, 1
            mov dword ptr [ebx + 0x30], ecx
    L00461d0b:
            mov edx, dword ptr [esp + 0x10]
            cmp ebp, edi
            mov dword ptr [ebx + 0x54], edx
            je L00461d2b
            movsx eax, word ptr [ebp + 0x28]
            imul eax, dword ptr [ebx + 0x40]
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 0x3c]
            add eax, edx
            add eax, ecx
            mov dword ptr [ebx + 0x28], eax
    L00461d2b:
            mov dword ptr [ebx + 0x38], ebp
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret 0x1c
    L00461d3d:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            add esp, 0x104
            ret 0x1c
    L00461d4d:
            mov dword ptr [ebx + 0x3c], edi
            jmp L00461c91
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00461d60
int C2_HOOK_FASTCALL EndFlic(tFlic_descriptor_ptr pFlic_info) {
    if (pFlic_info->f != NULL) {
        BrMemFree(pFlic_info->data_start);
        pFlic_info->data_start = NULL;
        PFfclose(pFlic_info->f);
        pFlic_info->f = NULL;
    }
    if (pFlic_info->data != NULL) {
        pFlic_info->data = NULL;
    }
    return 0;
}

void C2_HOOK_FASTCALL DoColour256(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int packet_count;
    int skip_count;
    int change_count;
    int current_colour;
    tU8* palette_pixels;
    tU8 red;
    tU8 green;
    tU8 blue;

    current_colour = 0;
    palette_pixels = gPalette_pixels;

    packet_count = MemReadU16(&pFlic_info->data);
    for (i = 0; i < packet_count; i++) {
        skip_count = MemReadU8(&pFlic_info->data);
        change_count = MemReadU8(&pFlic_info->data);
        if (change_count == 0) {
            change_count = 256;
        }
        palette_pixels += skip_count * sizeof(br_int_32);
        current_colour += skip_count;
        for (j = 0; j < change_count; j++) {
            red = MemReadU8(&pFlic_info->data);
            blue = MemReadU8(&pFlic_info->data);
            green = MemReadU8(&pFlic_info->data);
            // argb
            palette_pixels[0] = green;
            palette_pixels[1] = blue;
            palette_pixels[2] = red;
            palette_pixels[3] = 0;
            palette_pixels += 4;
            // LOG_DEBUG("color %d", current_colour);
        }
        if (!gPalette_fuck_prevention) {
            DRSetPaletteEntries(gPalette, current_colour, change_count);
        }
    }
}

void C2_HOOK_FASTCALL DoDeltaTrans(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int k;
    int line_count;
    int number_of_packets;
    int skip_count;
    int size_count;
    tU8* pixel_ptr;
    tU8 the_byte;
    tU8 the_byte2;
    tU32 the_row_bytes;
    tU16* line_pixel_ptr;
    tU16 the_word;

    line_count = MemReadU16(&pFlic_info->data);
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    pixel_ptr = pFlic_info->first_pixel;

    for (i = 0; i < line_count;) {
        number_of_packets = MemReadS16(&pFlic_info->data);
        line_pixel_ptr = (tU16*)pixel_ptr;

        if (number_of_packets < 0) {
            pixel_ptr = pixel_ptr + the_row_bytes * -number_of_packets;
        } else {
            for (j = 0; j < number_of_packets; j++) {
                skip_count = MemReadU8(&pFlic_info->data);
                size_count = MemReadS8(&pFlic_info->data);
                line_pixel_ptr += skip_count / 2;
                if (size_count < 0) {
                    the_byte = *pFlic_info->data++;
                    the_byte2 = *pFlic_info->data++;

                    if (the_byte && the_byte2) {
                        the_word = *((tU16*)pFlic_info->data - 1);
                        for (k = 0; k < -size_count; k++) {
                            mem_write_u16(line_pixel_ptr, the_word);
                            line_pixel_ptr++;
                        }
                    } else {
                        for (k = 0; k < -size_count; k++) {
                            if (the_byte) {
                                *(tU8*)line_pixel_ptr = the_byte;
                            }
                            line_pixel_ptr = (tU16*)((tU8*)line_pixel_ptr + 1);
                            if (the_byte2) {
                                *(tU8*)line_pixel_ptr = the_byte2;
                            }
                            line_pixel_ptr = (tU16*)((tU8*)line_pixel_ptr + 1);
                        }
                    }
                } else {
                    for (k = 0; k < size_count; k++) {
                        the_word = *(tU16*)pFlic_info->data;
                        pFlic_info->data += 2;
                        if (the_word) {
                            mem_write_u16(line_pixel_ptr, the_word);
                        }
                        line_pixel_ptr++;
                    }
                }
            }
            pixel_ptr = pixel_ptr + the_row_bytes;
            i++;
        }
    }
}

void C2_HOOK_FASTCALL DoDeltaX(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int k;
    int line_count;
    int number_of_packets;
    int skip_count;
    int size_count;
    tU8* pixel_ptr;
    tU32 the_row_bytes;
    tU16* line_pixel_ptr;
    tU16 the_word;

    line_count = MemReadU16(&pFlic_info->data);
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    pixel_ptr = pFlic_info->first_pixel;

    for (i = 0; i < line_count;) {
        number_of_packets = MemReadS16(&pFlic_info->data);
        line_pixel_ptr = (tU16*)pixel_ptr;

        if (number_of_packets < 0) {
            pixel_ptr = pixel_ptr + the_row_bytes * -number_of_packets;
        } else {
            for (j = 0; j < number_of_packets; j++) {
                skip_count = MemReadU8(&pFlic_info->data);
                size_count = MemReadS8(&pFlic_info->data);
                line_pixel_ptr += skip_count / 2;
                if (size_count < 0) {
                    the_word = *(tU16*)pFlic_info->data;
                    pFlic_info->data += 2;
                    for (k = 0; k < -size_count; k++) {
                        *line_pixel_ptr = the_word;
                        line_pixel_ptr++;
                    }
                } else {
                    for (k = 0; k < size_count; k++) {
                        the_word = *(tU16*)pFlic_info->data;
                        pFlic_info->data += 2;
                        *line_pixel_ptr = the_word;
                        line_pixel_ptr++;
                    }
                }
            }
            pixel_ptr = pixel_ptr + the_row_bytes;
            i++;
        }
    }
}

void C2_HOOK_FASTCALL DoColourMap(tFlic_descriptor_ptr pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int packet_count;
    int skip_count;
    int change_count;
    int current_colour = 0;
    tU8* palette_pixels;
    tU8 red;
    tU8 green;
    tU8 blue;

    palette_pixels = gPalette_pixels;

    packet_count = MemReadU16(&pFlic_info->data);
    for (i = 0; i < packet_count; i++) {
        skip_count = MemReadU8(&pFlic_info->data);
        change_count = MemReadU8(&pFlic_info->data);
        if (change_count == 0) {
            change_count = 256;
        }
        palette_pixels += skip_count * sizeof(br_int_32);
        current_colour += skip_count;
        for (j = 0; j < change_count; j++) {
            red = MemReadU8(&pFlic_info->data);
            blue = MemReadU8(&pFlic_info->data);
            green = MemReadU8(&pFlic_info->data);
            // argb
            palette_pixels[0] = green * 4;
            palette_pixels[1] = blue * 4;
            palette_pixels[2] = red * 4;
            palette_pixels[3] = 0;
            palette_pixels += 4;
        }
        if (!gPalette_fuck_prevention) {
            DRSetPaletteEntries(gPalette, current_colour, change_count);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00462390
void C2_HOOK_FASTCALL DoDifferenceX(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int k;
    int skipped_lines;
    int number_of_lines;
    int number_of_packets;
    int skip_count;
    int size_count;
    tU8* pixel_ptr;
    tU8* line_pixel_ptr;
    tU8 the_byte;
    tU32 the_row_bytes;

    (void)chunk_length;
    skipped_lines = MemReadU16(&pFlic_info->data);
    number_of_lines = MemReadU16(&pFlic_info->data);
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    pixel_ptr = pFlic_info->first_pixel + skipped_lines * the_row_bytes;
    for (i = 0; i < number_of_lines; i++) {
        line_pixel_ptr = pixel_ptr;
        number_of_packets = MemReadU8(&pFlic_info->data);
        for (j = 0; j < number_of_packets; j++) {
            skip_count = MemReadU8(&pFlic_info->data);
            size_count = MemReadS8(&pFlic_info->data);
            line_pixel_ptr += skip_count;
            if (size_count >= 0) {
                for (k = 0; k < size_count; k++) {
                    *line_pixel_ptr++ = *pFlic_info->data;
                    pFlic_info->data++;
                }
            } else {
                the_byte = *pFlic_info->data;
                pFlic_info->data++;
                for (k = 0; k < -size_count; k++) {
                    *line_pixel_ptr = the_byte;
                    line_pixel_ptr++;
                }
            }
        }
        pixel_ptr += the_row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x00462480
void C2_HOOK_FASTCALL DoDifferenceTrans(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int k;
    int skipped_lines;
    int number_of_lines;
    int number_of_packets;
    int skip_count;
    int size_count;
    tU8* pixel_ptr;
    tU8* line_pixel_ptr;
    tU8 the_byte;
    tU32 the_row_bytes;

    (void)chunk_length;
    skipped_lines = MemReadU16(&pFlic_info->data);
    number_of_lines = MemReadU16(&pFlic_info->data);
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    pixel_ptr = pFlic_info->first_pixel + skipped_lines * the_row_bytes;
    for (i = 0; i < number_of_lines; i++) {
        line_pixel_ptr = pixel_ptr;
        number_of_packets = MemReadU8(&pFlic_info->data);
        for (j = 0; j < number_of_packets; j++) {
            skip_count = MemReadU8(&pFlic_info->data);
            size_count = MemReadS8(&pFlic_info->data);
            line_pixel_ptr += skip_count;
            if (size_count >= 0) {
                for (k = 0; k < size_count; k++) {
                    the_byte = *pFlic_info->data++;
                    if (the_byte != 0) {
                        *line_pixel_ptr = the_byte;
                        line_pixel_ptr++;
                    } else {
                        line_pixel_ptr++;
                    }
                }
            } else {
                the_byte = *pFlic_info->data++;
                if (the_byte != 0) {
                    for (k = 0; k < -size_count; k++) {
                        *line_pixel_ptr = the_byte;
                        line_pixel_ptr++;
                    }
                } else {
                    line_pixel_ptr += size_count;
                }
            }
        }
        pixel_ptr += the_row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x00462580
void C2_HOOK_FASTCALL DoBlack(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int the_width;
    tU8* pixel_ptr;
    tU32 the_row_bytes;
    tU32* line_pixel_ptr;

    pixel_ptr = pFlic_info->first_pixel;
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    the_width = pFlic_info->width >> 2;
    for (i = 0; i < pFlic_info->height; i++) {
        line_pixel_ptr = (tU32*)pixel_ptr;
        for (j = 0; j < the_width; j++) {
            *line_pixel_ptr = 0;
            line_pixel_ptr++;
        }
        pixel_ptr += the_row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x004625d0
void C2_HOOK_FASTCALL DoRunLengthX(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int k;
    int number_of_packets;
    int size_count;
    int the_row_bytes;
    tU8* pixel_ptr;
    tU8* line_pixel_ptr;
    tU8 the_byte;

    (void)chunk_length;
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    pixel_ptr = pFlic_info->first_pixel;
    for (i = 0; i < pFlic_info->height; i++) {
        line_pixel_ptr = pixel_ptr;
        number_of_packets = MemReadU8(&pFlic_info->data);
        for (j = 0; j < number_of_packets; j++) {
            size_count = MemReadS8(&pFlic_info->data);
            if (size_count < 0) {
                for (k = 0; k < -size_count; k++) {
                    *line_pixel_ptr = MemReadU8(&pFlic_info->data);
                    line_pixel_ptr++;
                }
            } else {
                the_byte = MemReadU8(&pFlic_info->data);
                for (k = 0; k < size_count; k++) {
                    *line_pixel_ptr = the_byte;
                    line_pixel_ptr++;
                }
            }
        }
        pixel_ptr += the_row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x004626a0
void C2_HOOK_FASTCALL DoRunLengthTrans(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int k;
    int number_of_packets;
    int size_count;
    tU8* pixel_ptr;
    tU8* line_pixel_ptr;
    tU8 the_byte;
    tU32 the_row_bytes;

    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    pixel_ptr = pFlic_info->first_pixel;
    for (i = 0; i < pFlic_info->height; i++) {
        line_pixel_ptr = pixel_ptr;
        number_of_packets = MemReadU8(&pFlic_info->data);
        for (j = 0; j < number_of_packets; j++) {
            size_count = MemReadS8(&pFlic_info->data);
            if (size_count < 0) {
                for (k = 0; k < -size_count; k++) {
                    the_byte = MemReadU8(&pFlic_info->data);
                    if (the_byte != 0) {
                        *line_pixel_ptr = the_byte;
                        line_pixel_ptr++;
                    } else {
                        line_pixel_ptr++;
                    }
                }
            } else {
                the_byte = MemReadU8(&pFlic_info->data);
                if (the_byte != 0) {
                    for (k = 0; k < size_count; k++) {
                        *line_pixel_ptr = the_byte;
                        line_pixel_ptr++;
                    }
                } else {
                    line_pixel_ptr += size_count;
                }
            }
        }
        pixel_ptr += the_row_bytes;
    }
}


// FUNCTION: CARMA2_HW 0x00462780
void C2_HOOK_FASTCALL DoUncompressed(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i = 0;
    int the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    int width_dwords = pFlic_info->width >> 2;
    tU8* pixel_ptr = pFlic_info->first_pixel;
    int j;

    for (i = 0; i < pFlic_info->height; i++) {
        tU32* dest = (tU32*)pixel_ptr;
        for (j = 0; j < width_dwords; j++) {
            *dest++ = MemReadU32(&pFlic_info->data);
        }
        pixel_ptr += the_row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x004627f0
void C2_HOOK_FASTCALL DoUncompressedTrans(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    int i;
    int j;
    int the_width;
    tU8* pixel_ptr;
    tU8* line_pixel_ptr;
    tU8 the_byte;
    tU32 the_row_bytes;

    (void)chunk_length;
    pixel_ptr = pFlic_info->first_pixel;
    the_row_bytes = pFlic_info->the_pixelmap->row_bytes;
    the_width = pFlic_info->width;
    for (i = 0; i < pFlic_info->height; i++) {
        line_pixel_ptr = pixel_ptr;
        for (j = 0; j < the_width; j++) {
            the_byte = (tU8)MemReadU32(&pFlic_info->data);
            if (the_byte != '\0') {
                *line_pixel_ptr = the_byte;
                line_pixel_ptr++;
            } else {
                line_pixel_ptr++;
            }
        }
        pixel_ptr += the_row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x00462860
void C2_NAKED C2_HOOK_FASTCALL DrawTranslations(tFlic_descriptor* pFlic_info) {
#ifndef CARPOCALYPSE2_MATCHING
    tTranslation_record* trans;
    int i;
    int x;
    int width;
    int right_edge;

    x = 0;
    right_edge = 0;
    for (i = 0; i < gTranslation_count; i++) {
        trans = &gTranslations[i];
        if (trans->flic_index == pFlic_info->the_index) {
            width = DRTextWidth(gTrans_fonts[trans->font_index], trans->text);
            switch (trans->justification) {
                case eJust_left:
                    x = pFlic_info->x_offset + trans->x;
                    right_edge = x + width;
                    break;
                case eJust_right:
                    x = pFlic_info->x_offset - width + trans->x;
                    right_edge = x;
                    break;
                case eJust_centre:
                    x = pFlic_info->x_offset + trans->x - width / 2;
                    right_edge = x + width / 2;
                    break;
            }
            DRPixelmapText(
                    pFlic_info->the_pixelmap,
                    x,
                    pFlic_info->y_offset + trans->y,
                    gTrans_fonts[trans->font_index],
                    trans->text,
                    right_edge);
        }
    }
#else
    __asm {
            push ecx
            mov eax, dword ptr [gTranslation_count]
            push ebx
            test eax, eax
            mov ebx, ecx
            mov dword ptr [esp + 4], 0
            jle L00462920
            mov eax, dword ptr [gTranslations]
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            lea edi, [eax + 4]
    L0046288c:
            mov ecx, dword ptr [edi - 4]
            mov eax, dword ptr [ebx + 0x54]
            cmp ecx, eax
            jne L00462903
            mov eax, dword ptr [edi + 8]
            mov edx, dword ptr [edi + 0x10]
            mov ecx, dword ptr [eax*4 + gTrans_fonts]
            call DRTextWidth
            mov ecx, dword ptr [edi + 0xc]
            sub ecx, 0
            je L004628d6
            dec ecx
            je L004628c9
            dec ecx
            jne L004628e0
            mov esi, dword ptr [ebx + 0x3c]
            cdq
            sub eax, edx
            mov edx, dword ptr [edi]
            sar eax, 1
            add esi, edx
            sub esi, eax
            lea ebp, [esi + eax]
            jmp L004628e0
    L004628c9:
            mov esi, dword ptr [ebx + 0x3c]
            sub esi, eax
            mov eax, dword ptr [edi]
            add esi, eax
            mov ebp, esi
            jmp L004628e0
    L004628d6:
            mov esi, dword ptr [ebx + 0x3c]
            mov ecx, dword ptr [edi]
            add esi, ecx
            lea ebp, [eax + esi]
    L004628e0:
            mov edx, dword ptr [edi + 8]
            mov ecx, dword ptr [edi + 0x10]
            push ebp
            push ecx
            mov eax, dword ptr [edx*4 + gTrans_fonts]
            mov ecx, dword ptr [ebx + 0x40]
            mov edx, dword ptr [edi + 4]
            push eax
            add ecx, edx
            mov edx, esi
            push ecx
            mov ecx, dword ptr [ebx + 0x38]
            call DRPixelmapText
    L00462903:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gTranslation_count]
            inc eax
            add edi, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L0046288c
            pop ebp
            pop esi
            pop edi
    L00462920:
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00461da0
int C2_NAKED C2_HOOK_FASTCALL PlayNextFlicFrame(tFlic_descriptor* pFlic_info) {
#ifndef CARPOCALYPSE2_MATCHING
    tU32 frame_length;
    tU32 chunk_length;
    int magic_bytes;
    int chunk_count;
    int chunk_counter;
    int chunk_type;
    int finished;
    int data_knocked_off;
    int read_amount;

    PossibleService();
    if (pFlic_info->the_pixelmap != NULL) {
        DCHudDirty(pFlic_info->first_pixel, pFlic_info->width, pFlic_info->height);
    }
    frame_length = MemReadU32(&pFlic_info->data);
    magic_bytes = MemReadU16(&pFlic_info->data);
    chunk_count = MemReadU16(&pFlic_info->data);
    MemSkipBytes(&pFlic_info->data, 8);
    if (magic_bytes == 0xf1fa) {
        for (chunk_counter = 0; chunk_counter < chunk_count; chunk_counter++) {
            chunk_length = MemReadU32(&pFlic_info->data);
            chunk_type = MemReadU16(&pFlic_info->data);
            switch (chunk_type) {
                case 4:
                    DoColour256(pFlic_info, chunk_length);
                    break;
                case 7:
                    if (gTransparency_on) {
                        DoDeltaTrans(pFlic_info, chunk_length);
                    } else {
                        DoDeltaX(pFlic_info, chunk_length);
                    }
                    break;
                case 11:
                    DoColourMap(pFlic_info, chunk_length);
                    break;
                case 12:
                    if (gTransparency_on) {
                        DoDifferenceTrans(pFlic_info, chunk_length);
                    } else {
                        DoDifferenceX(pFlic_info, chunk_length);
                    }
                    break;
                case 13:
                    DoBlack(pFlic_info, chunk_length);
                    break;
                case 15:
                    if (gTransparency_on) {
                        DoRunLengthTrans(pFlic_info, chunk_length);
                    } else {
                        DoRunLengthX(pFlic_info, chunk_length);
                    }
                    break;
                case 16:
                    if (gTransparency_on) {
                        DoUncompressedTrans(pFlic_info, chunk_length);
                    } else {
                        DoUncompressed(pFlic_info, chunk_length);
                    }
                    break;
                case 18:
                    DoMini(pFlic_info, chunk_length);
                    break;
                default:
                    MemSkipBytes(&pFlic_info->data, (int)(chunk_length - 6));
                    break;
            }
            /* Advance to the next two-byte chunk boundary. */
            pFlic_info->data = (char*)(((uintptr_t)pFlic_info->data + 1) & ~(uintptr_t)1);
        }
    } else {
        MemSkipBytes(&pFlic_info->data, (int)(frame_length - 16));
        pFlic_info->frames_left++;
        pFlic_info->current_frame--;
    }
    pFlic_info->current_frame++;
    pFlic_info->frames_left--;
    finished = pFlic_info->frames_left == 0;
    if (finished && gTranslation_count != 0) {
        DrawTranslations(pFlic_info);
    }
    if (pFlic_info->f != NULL && pFlic_info->bytes_still_to_be_read != 0) {
        data_knocked_off = (int)(pFlic_info->data - pFlic_info->data_start);
        memmove(pFlic_info->data_start, pFlic_info->data, pFlic_info->bytes_in_buffer - data_knocked_off);
        pFlic_info->data = pFlic_info->data_start;
        pFlic_info->bytes_in_buffer -= data_knocked_off;
        if (data_knocked_off < pFlic_info->bytes_still_to_be_read) {
            read_amount = data_knocked_off;
        } else {
            read_amount = pFlic_info->bytes_still_to_be_read;
        }
        if (read_amount != 0) {
            PFfread(pFlic_info->data_start + pFlic_info->bytes_in_buffer, 1, read_amount, pFlic_info->f);
        }
        pFlic_info->bytes_in_buffer += read_amount;
        pFlic_info->bytes_still_to_be_read -= read_amount;
    }
    return finished;
#else
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            call PossibleService
            mov ecx, ebp
            call MemReadU32
            mov ecx, ebp
            mov ebx, eax
            call MemReadU16
            mov si, ax
            mov ecx, ebp
            and esi, 0xffff
            call MemReadU16
            mov di, ax
            mov edx, 8
            and edi, 0xffff
            mov ecx, ebp
            mov dword ptr [esp + 0x2c], edi
            call MemSkipBytes
            cmp esi, 0xf1fa
            jne L00462296
            test edi, edi
            mov dword ptr [esp + 0x20], 0
            jle L004622ae
    L00461e03:
            mov ecx, ebp
            call MemReadU32
            mov ecx, ebp
            mov esi, eax
            call MemReadU16
            and eax, 0xffff
            add eax, -4
            cmp eax, 0xe
            ja L0046226c
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x46237c]
            jmp dword ptr [ecx*4 + 0x462358]
            mov ecx, ebp
            mov dword ptr [esp + 0x18], 0
            call MemReadU16
            and eax, 0xffff
            jle L00462276
            mov dword ptr [esp + 0x1c], eax
    L00461e51:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov esi, eax
            call MemReadU8
            and eax, 0xff
            mov ecx, eax
            mov dword ptr [esp + 0x14], ecx
            jne L00461e7c
            mov ecx, 0x100
            mov dword ptr [esp + 0x14], ecx
    L00461e7c:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [gPalette_pixels]
            add eax, esi
            test ecx, ecx
            mov dword ptr [esp + 0x18], eax
            lea esi, [edx + eax*4]
            jle L00461ec6
            mov edi, dword ptr [esp + 0x14]
    L00461e97:
            mov ecx, ebp
            call MemReadU8
            mov ecx, ebp
            mov bl, al
            call MemReadU8
            mov ecx, ebp
            mov byte ptr [esp + 0x13], al
            call MemReadU8
            mov byte ptr [esi], al
            mov al, byte ptr [esp + 0x13]
            inc esi
            mov byte ptr [esi], al
            inc esi
            mov byte ptr [esi], bl
            inc esi
            mov byte ptr [esi], 0
            inc esi
            dec edi
            jne L00461e97
    L00461ec6:
            mov eax, dword ptr [gPalette_fuck_prevention]
            test eax, eax
            jne L00461ee3
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
            push ecx
            mov ecx, dword ptr [gPalette]
            call DRSetPaletteEntries
    L00461ee3:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L00461e51
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov ecx, ebp
            test eax, eax
            je L00462043
            call MemReadU16
            mov edx, dword ptr [ebp + 0x38]
            mov di, ax
            mov eax, dword ptr [ebp + 0x28]
            and edi, 0xffff
            movsx ebx, word ptr [edx + 0x28]
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], 0
            jle L00462276
    L00461f38:
            mov esi, dword ptr [esp + 0x14]
            mov ecx, ebp
            call MemReadS16
            movsx eax, ax
            test eax, eax
            jge L00461f58
            mov ecx, ebx
            imul ecx, eax
            mov eax, esi
            sub eax, ecx
            jmp L0046202e
    L00461f58:
            jle L0046201f
            mov dword ptr [esp + 0x1c], eax
    L00461f62:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov edi, eax
            call MemReadS8
            movsx ecx, al
            mov eax, edi
            cdq
            sub eax, edx
            sar eax, 1
            test ecx, ecx
            lea esi, [esi + eax*2]
            jl L00461fb1
            jle L00462008
            mov edx, ecx
    L00461f8c:
            mov eax, dword ptr [ebp]
            mov cl, byte ptr [eax]
            inc eax
            test cl, cl
            mov dword ptr [ebp], eax
            je L00461f9b
            mov byte ptr [esi], cl
    L00461f9b:
            mov eax, dword ptr [ebp]
            inc esi
            mov cl, byte ptr [eax]
            inc eax
            test cl, cl
            mov dword ptr [ebp], eax
            je L00461fab
            mov byte ptr [esi], cl
    L00461fab:
            inc esi
            dec edx
            jne L00461f8c
            jmp L00462008
    L00461fb1:
            mov eax, dword ptr [ebp]
            mov dl, byte ptr [eax]
            inc eax
            mov dword ptr [ebp], eax
            mov bl, byte ptr [eax]
            inc eax
            test dl, dl
            mov dword ptr [ebp], eax
            je L00461ff1
            test bl, bl
            je L00461ff1
            mov ax, word ptr [eax - 2]
            mov edx, ecx
            neg edx
            test edx, edx
            jle L00462008
            mov bx, ax
            mov ecx, edx
            shl ebx, 0x10
            mov bx, ax
            mov edi, esi
            mov eax, ebx
            lea esi, [esi + edx*2]
            shr ecx, 1
            rep stosd
            adc ecx, ecx
            rep stosw
            jmp L00462008
    L00461ff1:
            neg ecx
            test ecx, ecx
            jle L00462008
    L00461ff7:
            test dl, dl
            je L00461ffd
            mov byte ptr [esi], dl
    L00461ffd:
            inc esi
            test bl, bl
            je L00462004
            mov byte ptr [esi], bl
    L00462004:
            inc esi
            dec ecx
            jne L00461ff7
    L00462008:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L00461f62
            mov edi, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x28]
    L0046201f:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            add eax, ebx
            mov dword ptr [esp + 0x18], ecx
    L0046202e:
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x18]
            cmp eax, edi
            jl L00461f38
            jmp L00462276
    L00462043:
            call MemReadU16
            mov edx, dword ptr [ebp + 0x38]
            mov di, ax
            mov eax, dword ptr [ebp + 0x28]
            and edi, 0xffff
            movsx ebx, word ptr [edx + 0x28]
            mov dword ptr [esp + 0x28], edi
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], 0
            jle L00462276
    L00462075:
            mov esi, dword ptr [esp + 0x14]
            mov ecx, ebp
            call MemReadS16
            movsx eax, ax
            test eax, eax
            jge L00462095
            mov ecx, ebx
            imul ecx, eax
            mov eax, esi
            sub eax, ecx
            jmp L00462133
    L00462095:
            jle L00462124
            mov dword ptr [esp + 0x1c], eax
    L0046209f:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov edi, eax
            call MemReadS8
            movsx ecx, al
            mov eax, edi
            cdq
            sub eax, edx
            sar eax, 1
            test ecx, ecx
            lea esi, [esi + eax*2]
            jl L004620e2
            jle L00462111
    L004620c7:
            mov edx, dword ptr [ebp]
            add esi, 2
            mov ax, word ptr [edx]
            mov word ptr [esi - 2], ax
            mov edx, dword ptr [ebp]
            add edx, 2
            dec ecx
            mov dword ptr [ebp], edx
            jne L004620c7
            jmp L00462111
    L004620e2:
            mov edx, dword ptr [ebp]
            mov ax, word ptr [edx]
            add edx, 2
            mov dword ptr [ebp], edx
            mov edx, ecx
            neg edx
            test edx, edx
            jle L00462111
            mov bx, ax
            mov ecx, edx
            shl ebx, 0x10
            mov bx, ax
            mov edi, esi
            mov eax, ebx
            lea esi, [esi + edx*2]
            shr ecx, 1
            rep stosd
            adc ecx, ecx
            rep stosw
    L00462111:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L0046209f
            mov edi, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x24]
    L00462124:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            add eax, ebx
            mov dword ptr [esp + 0x18], ecx
    L00462133:
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x18]
            cmp eax, edi
            jl L00462075
            jmp L00462276
            mov ecx, ebp
            mov dword ptr [esp + 0x18], 0
            call MemReadU16
            and eax, 0xffff
            jle L00462276
            mov ebx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x14], eax
    L0046216a:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov esi, eax
            call MemReadU8
            and eax, 0xff
            mov edi, eax
            mov dword ptr [esp + 0x1c], edi
            jne L00462195
            mov edi, 0x100
            mov dword ptr [esp + 0x1c], edi
    L00462195:
            mov ecx, dword ptr [gPalette_pixels]
            add ebx, esi
            test edi, edi
            mov dword ptr [esp + 0x18], ebx
            lea esi, [ecx + ebx*4]
            jle L004621e8
    L004621a8:
            mov ecx, ebp
            call MemReadU8
            mov bl, al
            mov ecx, ebp
            shl bl, 2
            call MemReadU8
            shl al, 2
            mov ecx, ebp
            mov byte ptr [esp + 0x13], al
            call MemReadU8
            mov dl, byte ptr [esp + 0x13]
            shl al, 2
            mov byte ptr [esi], al
            inc esi
            mov byte ptr [esi], dl
            inc esi
            mov byte ptr [esi], bl
            inc esi
            mov byte ptr [esi], 0
            inc esi
            dec edi
            jne L004621a8
            mov edi, dword ptr [esp + 0x1c]
            mov ebx, dword ptr [esp + 0x18]
    L004621e8:
            mov eax, dword ptr [gPalette_fuck_prevention]
            test eax, eax
            jne L004621ff
            mov ecx, dword ptr [gPalette]
            push edi
            mov edx, ebx
            call DRSetPaletteEntries
    L004621ff:
            mov eax, dword ptr [esp + 0x14]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0046216a
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov edx, esi
            test eax, eax
            mov ecx, ebp
            je L00462224
            call DoDifferenceTrans
            jmp L00462276
    L00462224:
            call DoDifferenceX
            jmp L00462276
            mov edx, esi
            mov ecx, ebp
            call DoBlack
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov edx, esi
            test eax, eax
            mov ecx, ebp
            je L0046224a
            call DoRunLengthTrans
            jmp L00462276
    L0046224a:
            call DoRunLengthX
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov edx, esi
            test eax, eax
            mov ecx, ebp
            je L00462265
            call DoUncompressedTrans
            jmp L00462276
    L00462265:
            call DoUncompressed
            jmp L00462276
    L0046226c:
            lea edx, [esi - 6]
            mov ecx, ebp
            call MemSkipBytes
    L00462276:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [esp + 0x2c]
            inc eax
            and al, 0xfe
            mov dword ptr [ebp], eax
            mov eax, dword ptr [esp + 0x20]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            jl L00461e03
            jmp L004622ae
    L00462296:
            lea edx, [ebx - 0x10]
            mov ecx, ebp
            call MemSkipBytes
            mov ecx, dword ptr [ebp + 0x4c]
            mov eax, dword ptr [ebp + 0x50]
            inc ecx
            dec eax
            mov dword ptr [ebp + 0x4c], ecx
            mov dword ptr [ebp + 0x50], eax
    L004622ae:
            mov edx, dword ptr [ebp + 0x50]
            mov ecx, dword ptr [ebp + 0x4c]
            inc edx
            dec ecx
            mov dword ptr [ebp + 0x4c], ecx
            mov ecx, 0
            sete cl
            mov esi, ecx
            mov dword ptr [ebp + 0x50], edx
            test esi, esi
            mov dword ptr [esp + 0x2c], esi
            je L004622de
            mov eax, dword ptr [gTranslation_count]
            test eax, eax
            je L004622de
            mov ecx, ebp
            call DrawTranslations
    L004622de:
            mov eax, dword ptr [ebp + 0x68]
            test eax, eax
            je L0046234e
            mov eax, dword ptr [ebp + 0x60]
            test eax, eax
            je L0046234e
            mov esi, dword ptr [ebp]
            mov edi, dword ptr [ebp + 4]
            mov ecx, dword ptr [ebp + 0x64]
            mov eax, esi
            sub eax, edi
            sub ecx, eax
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, dword ptr [ebp + 0x64]
            mov ecx, dword ptr [ebp + 0x60]
            mov esi, dword ptr [ebp + 4]
            sub edi, eax
            mov dword ptr [ebp + 0x64], edi
            mov ebx, edi
            cmp eax, ecx
            mov dword ptr [ebp], esi
            mov edi, ecx
            jge L00462324
            mov edi, eax
    L00462324:
            test edi, edi
            je L0046233a
            mov eax, dword ptr [ebp + 0x68]
            mov edx, 1
            push eax
            push edi
            lea ecx, [ebx + esi]
            call PFfread
    L0046233a:
            mov ecx, dword ptr [ebp + 0x64]
            mov eax, dword ptr [ebp + 0x60]
            mov esi, dword ptr [esp + 0x2c]
            add ecx, edi
            sub eax, edi
            mov dword ptr [ebp + 0x64], ecx
            mov dword ptr [ebp + 0x60], eax
    L0046234e:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret
            _emit 0x33
            _emit 0x1e
            _emit 0x46
            _emit 0x00
            _emit 0xf7
            _emit 0x1e
            _emit 0x46
            _emit 0x00
            _emit 0x48
            _emit 0x21
            _emit 0x46
            _emit 0x00
            _emit 0x10
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x2b
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x36
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x51
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x6c
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x6c
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x00
            _emit 0x08
            _emit 0x08
            _emit 0x01
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x08
            _emit 0x05
            _emit 0x06
            _emit 0x08
            _emit 0x07
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00462930
int C2_NAKED C2_HOOK_FASTCALL PlayFlic(int pIndex, tU32 pSize, tS8* pData_ptr, br_pixelmap* pDest_pixelmap, int pX_offset, int pY_offset, tPlayFlic_DoPerFrame DoPerFrame, int pInterruptable, int pFrame_rate) {
#ifndef CARPOCALYPSE2_MATCHING
    int finished_playing;
    tFlic_descriptor the_flic;
    tU32 last_frame;
    tU32 new_time;
    tU32 frame_period;

    finished_playing = 0;
    the_flic.data_start = NULL;
    if (StartFlic(gMain_flic_list[pIndex].file_name, pIndex, &the_flic, pSize, pData_ptr, pDest_pixelmap, pX_offset, pY_offset, pFrame_rate)) {
        // LOG_WARN("startflic returned error");
        return -1;
    }

    last_frame = 0;
    while ((!pInterruptable || !AnyKeyDown()) && !finished_playing) {
        new_time = PDGetTotalTime();
        frame_period = new_time - last_frame;

        if (gSound_time != 0 && new_time >= gSound_time) {
            DRS3StartSound(gEffects_outlet, gSound_ID);
            gSound_time = finished_playing;
        }
        if (frame_period >= the_flic.frame_period) {
            finished_playing = PlayNextFlicFrame(&the_flic);
            DoPerFrame();
            if (!gDark_mode) {
                EnsurePaletteUp();
            }
            ServiceGame();
            last_frame = new_time;
        }
    }
    ServiceGame();
    EndFlic(&the_flic);
    return 0;
#else
    __asm {
            sub esp, 0x70
            mov eax, dword ptr [esp + 0x8c]
            push ebx
            push edi
            push eax
            mov eax, dword ptr [esp + 0x8c]
            xor ebx, ebx
            push eax
            mov eax, dword ptr [esp + 0x8c]
            push eax
            mov eax, dword ptr [esp + 0x8c]
            push eax
            mov eax, dword ptr [esp + 0x8c]
            push eax
            push edx
            lea edx, [esp + 0x20]
            lea eax, [ecx + ecx*8]
            push edx
            mov edx, ecx
            mov ecx, dword ptr [eax*4 + gMain_flic_list]
            xor edi, edi
            mov dword ptr [esp + 0x28], ebx
            call StartFlic
            test eax, eax
            je L0046298b
            or eax, 0xffffffff
            pop edi
            pop ebx
            add esp, 0x70
            ret 0x1c
    L0046298b:
            push esi
            push ebp
            mov ebp, dword ptr [esp + 0x94]
    L00462994:
            mov eax, dword ptr [esp + 0x98]
            test eax, eax
            je L004629a8
            call AnyKeyDown
            test eax, eax
            jne L00462a07
    L004629a8:
            test edi, edi
            jne L00462a07
            call PDGetTotalTime
            mov esi, eax
            mov eax, dword ptr [gSound_time]
            test eax, eax
            je L004629d7
            cmp esi, eax
            jb L004629d7
            mov edx, dword ptr [gSound_ID]
            mov ecx, dword ptr [gEffects_outlet]
            call DRS3StartSound
            mov dword ptr [gSound_time], edi
    L004629d7:
            mov eax, dword ptr [esp + 0x40]
            mov ecx, esi
            sub ecx, ebx
            cmp ecx, eax
            jb L00462994
            lea ecx, [esp + 0x10]
            mov ebx, esi
            call PlayNextFlicFrame
            mov edi, eax
            call ebp
            mov eax, dword ptr [gDark_mode]
            test eax, eax
            jne L00462a00
            call EnsurePaletteUp
    L00462a00:
            call ServiceGame
            jmp L00462994
    L00462a07:
            call ServiceGame
            mov eax, dword ptr [esp + 0x78]
            test eax, eax
            je L00462a32
            mov edx, dword ptr [esp + 0x14]
            push edx
            call BrMemFree
            mov ecx, dword ptr [esp + 0x7c]
            add esp, 4
            mov dword ptr [esp + 0x14], 0
            call PFfclose
    L00462a32:
            pop ebp
            pop esi
            pop edi
            xor eax, eax
            pop ebx
            add esp, 0x70
            ret 0x1c
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00462c10
void C2_HOOK_FASTCALL SwapScreen(void) {
    PDScreenBufferSwap(0);
}

// FUNCTION: CARMA2_HW 0x00462a90
int C2_NAKED C2_HOOK_FASTCALL LoadFlicData(char* pName, tU8** pData, tU32* pData_length) {
#ifndef CARPOCALYPSE2_MATCHING
    FILE* f;
    tPath_name the_path;

    if (*pData == NULL) {
        if (!gPlay_from_disk) {
            PossibleService();
            PathCat(the_path, gApplication_path, "ANIM");
            PathCat(the_path, the_path, pName);
            f = DRfopen(the_path, "rb");
            if (f == NULL) {
                return 0;
            }
            *pData_length = GetFileLength(f);
            *pData = BrMemAllocate(*pData_length, kMem_misc);
            if (*pData == NULL) {
                PFfclose(f);
                return 0;
            }
            PFfread(*pData, 1, *pData_length, f);
            PFfclose(f);
        }
    } else {
        MAMSLock((void**)pData);
    }
    return 1;
#else
    __asm {
            sub esp, 0x100
            push ebx
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            cmp dword ptr [edi], 0
            jne L00462b5a
            mov eax, dword ptr [gPlay_from_disk]
            test eax, eax
            jne L00462b61
            call PossibleService
            mov edx, offset gApplication_path
            lea ecx, [esp + 0xc]
            push offset gMatchString_0059ac9c
            call PathCat
            lea edx, [esp + 0xc]
            lea ecx, [esp + 0xc]
            push esi
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0xc]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L00462af9
            pop edi
            pop esi
            pop ebx
            add esp, 0x100
            ret 4
    L00462af9:
            mov ecx, esi
            call GetFileLength
            mov ebx, dword ptr [esp + 0x110]
            push 0xfd
            push eax
            mov dword ptr [ebx], eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [edi], eax
            test eax, eax
            jne L00462b32
            mov ecx, esi
            call PFfclose
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x100
            ret 4
    L00462b32:
            mov ecx, dword ptr [ebx]
            push esi
            push ecx
            mov edx, 1
            mov ecx, eax
            call PFfread
            mov ecx, esi
            call PFfclose
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x100
            ret 4
    L00462b5a:
            mov ecx, edi
            call MAMSLock
    L00462b61:
            pop edi
            pop esi
            mov eax, 1
            pop ebx
            add esp, 0x100
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00462b80
void C2_HOOK_FASTCALL FreeFlic(int pIndex) {
    PossibleService();
    if (gMain_flic_list[pIndex].data_ptr != NULL) {
        BrMemFree(gMain_flic_list[pIndex].data_ptr);
        gMain_flic_list[pIndex].data_ptr = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00462bb0
void C2_NAKED C2_HOOK_FASTCALL RunFlicAt(int pIndex, int pX, int pY) {
#ifndef CARPOCALYPSE2_MATCHING

    LoadFlic(pIndex);
    PlayFlic(
            pIndex,
            gMain_flic_list[pIndex].the_size,
            gMain_flic_list[pIndex].data_ptr,
            gBack_screen,
            pX,
            pY,
            SwapScreen,
            0,
            0);
    UnlockFlic(pIndex);
#else
    __asm {
            push ebx
            push esi
            push edi
            mov ebx, edx
            mov esi, ecx
            call LoadFlic
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [gBack_screen]
            lea eax, [esi + esi*8]
            push 0
            shl eax, 2
            push 0
            push offset SwapScreen
            lea edi, [eax + gMain_flic_list+0x1c]
            push ecx
            push ebx
            push edx
            mov ecx, dword ptr [edi]
            mov edx, dword ptr [eax + gMain_flic_list+0x20]
            push ecx
            mov ecx, esi
            call PlayFlic
            test esi, esi
            jl L00462bfe
            cmp dword ptr [edi], 0
            je L00462bfe
            mov ecx, edi
            call MAMSUnlock
    L00462bfe:
            pop edi
            pop esi
            pop ebx
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00462c20
void C2_HOOK_FASTCALL RunFlic(int pIndex) {
}

// FUNCTION: CARMA2_HW 0x00462c30
void C2_HOOK_FASTCALL PreloadBunchOfFlics(int pBunch_index) {
}

// FUNCTION: CARMA2_HW 0x00462c40
void C2_HOOK_FASTCALL UnlockBunchOfFlics(int pBunch_index) {
    int i;

    for (i = 0; i < gFlic_bunch[pBunch_index].count; i++) {
        UnlockFlic(gFlic_bunch[pBunch_index].indexes[i]);
    }
}

// FUNCTION: CARMA2_HW 0x00462c90
void C2_HOOK_FASTCALL FlushAllFlics(int pBunch_index) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gMain_flic_list); i++) {
        FreeFlic(i);
    }
}

// FUNCTION: CARMA2_HW 0x00462cd0
int C2_HOOK_FASTCALL FlicQueueFinished(void) {
    tFlic_descriptor* the_flic;

    the_flic = gFirst_flic;
    while (the_flic != NULL) {
        if (the_flic->must_finish) {
            return 0;
        }
        the_flic = the_flic->next;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00462d00
void C2_HOOK_FASTCALL ProcessFlicQueue(tU32 pInterval) {
    tFlic_descriptor* the_flic;
    tFlic_descriptor* last_flic;
    tFlic_descriptor* doomed_flic;
    tU32 new_time;
    int finished_playing;

    (void)pInterval;
    DontLetFlicFuckWithPalettes();
    TurnFlicTransparencyOn();
    the_flic = gFirst_flic;
    new_time = PDGetTotalTime();
    last_flic = NULL;
    while (the_flic != NULL) {
        if (new_time - the_flic->last_frame >= the_flic->frame_period) {
            the_flic->last_frame = new_time;
            finished_playing = PlayNextFlicFrame(the_flic);
        } else {
            finished_playing = 0;
        }
        if (finished_playing) {
            EndFlic(the_flic);
            if (last_flic != NULL) {
                last_flic->next = the_flic->next;
            } else {
                gFirst_flic = the_flic->next;
            }
            doomed_flic = the_flic;
            the_flic = the_flic->next;
            BrMemFree(doomed_flic);
        } else {
            last_flic = the_flic;
            the_flic = the_flic->next;
        }
    }
    TurnFlicTransparencyOff();
    LetFlicFuckWithPalettes();
}

// FUNCTION: CARMA2_HW 0x00462f00
void C2_NAKED C2_HOOK_FASTCALL AddToFlicQueue(int pIndex, int pX, int pY, int pMust_finish) {
#ifndef CARPOCALYPSE2_MATCHING
    tFlic_descriptor* the_flic = NULL;
    tFlic_descriptor* new_flic = NULL;
    tFlic_descriptor* last_flic = NULL;
    tFlic_descriptor* doomed_flic = NULL;

    the_flic = gFirst_flic;
    while (the_flic != NULL) {
        if (pX == the_flic->x_offset && pY == the_flic->y_offset) {
            doomed_flic = the_flic;
            break;
        }
        last_flic = the_flic;
        the_flic = the_flic->next;
    }

    if (doomed_flic != NULL) {
        EndFlic(doomed_flic);
        if (last_flic != NULL) {
            last_flic->next = doomed_flic->next;
        } else {
            gFirst_flic = doomed_flic->next;
        }
        BrMemFree(doomed_flic);
    }

    C2_HOOK_BUG_ON(sizeof(tFlic_descriptor) != 0x70);

    LoadFlic(pIndex);
    new_flic = BrMemAllocate(sizeof(tFlic_descriptor), kMem_misc);
    new_flic->next = NULL;
    the_flic = gFirst_flic;
    if (gFirst_flic != NULL) {
        while (the_flic->next != NULL) {
            the_flic = the_flic->next;
        }
        the_flic->next = new_flic;
    } else {
        gFirst_flic = new_flic;
    }
    new_flic->last_frame = 0;
    new_flic->data_start = NULL;
    new_flic->the_index = pIndex;
    new_flic->must_finish = pMust_finish;

    StartFlic(
            gMain_flic_list[pIndex].file_name,
            pIndex,
            new_flic,
            gMain_flic_list[pIndex].the_size,
            gMain_flic_list[pIndex].data_ptr,
            gBack_screen,
            pX >= 0 ? pX : gMain_flic_list[pIndex].x_offset,
            pY >= 0 ? pY : gMain_flic_list[pIndex].y_offset,
            20);
#else
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [gFirst_flic]
            push edi
            xor ebp, ebp
            xor edi, edi
            cmp esi, ebp
            mov dword ptr [esp + 0x10], edx
            mov ebx, ecx
            je L00462f76
    L00462f19:
            cmp dword ptr [esi + 0x3c], edx
            jne L00462f29
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esi + 0x40]
            cmp ecx, eax
            je L00462f34
    L00462f29:
            mov edi, esi
            mov esi, dword ptr [esi + 0x6c]
            cmp esi, ebp
            jne L00462f19
            jmp L00462f76
    L00462f34:
            cmp dword ptr [esi + 0x68], ebp
            je L00462f53
            mov ecx, dword ptr [esi + 4]
            push ecx
            call BrMemFree
            mov ecx, dword ptr [esi + 0x68]
            add esp, 4
            mov dword ptr [esi + 4], ebp
            call PFfclose
            mov dword ptr [esi + 0x68], ebp
    L00462f53:
            cmp dword ptr [esi], ebp
            je L00462f59
            mov dword ptr [esi], ebp
    L00462f59:
            cmp edi, ebp
            je L00462f65
            mov edx, dword ptr [esi + 0x6c]
            mov dword ptr [edi + 0x6c], edx
            jmp L00462f6d
    L00462f65:
            mov eax, dword ptr [esi + 0x6c]
            mov dword ptr [gFirst_flic], eax
    L00462f6d:
            push esi
            call BrMemFree
            add esp, 4
    L00462f76:
            mov ecx, ebx
            call LoadFlic
            push 0xfd
            push 0x70
            call BrMemAllocate
            mov dword ptr [eax + 0x6c], ebp
            mov edx, dword ptr [gFirst_flic]
            add esp, 8
            cmp edx, ebp
            jne L00462fa0
            mov dword ptr [gFirst_flic], eax
            jmp L00462fb3
    L00462fa0:
            mov ecx, dword ptr [edx + 0x6c]
            cmp ecx, ebp
            je L00462fb0
    L00462fa7:
            mov edx, ecx
            mov ecx, dword ptr [edx + 0x6c]
            cmp ecx, ebp
            jne L00462fa7
    L00462fb0:
            mov dword ptr [edx + 0x6c], eax
    L00462fb3:
            mov esi, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
            cmp esi, ebp
            mov dword ptr [eax + 0x34], ebp
            mov dword ptr [eax + 0x54], ebx
            mov dword ptr [eax + 0x5c], ecx
            mov dword ptr [eax + 4], ebp
            jge L00462fd5
            lea edx, [ebx + ebx*8]
            mov esi, dword ptr [edx*4 + gMain_flic_list+0x18]
    L00462fd5:
            mov edx, dword ptr [esp + 0x10]
            cmp edx, ebp
            jge L00462fe7
            lea ecx, [ebx + ebx*8]
            mov edx, dword ptr [ecx*4 + gMain_flic_list+0x14]
    L00462fe7:
            push 0x14
            lea ecx, [ebx + ebx*8]
            push esi
            push edx
            mov edx, dword ptr [gBack_screen]
            shl ecx, 2
            push edx
            mov edx, dword ptr [ecx + gMain_flic_list+0x1c]
            push edx
            mov edx, dword ptr [ecx + gMain_flic_list+0x20]
            mov ecx, dword ptr [ecx + gMain_flic_list]
            push edx
            push eax
            mov edx, ebx
            call StartFlic
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 8
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00463020
void C2_HOOK_FASTCALL InitialiseFlicPanel(int pIndex, int pLeft, int pTop, int pWidth, int pHeight) {
    void* the_pixels;

    gPanel_flic[pIndex].data = NULL;
    gPanel_flic_left[pIndex] = pLeft;
    gPanel_flic_top[pIndex] = pTop;
    the_pixels = BrMemAllocate(pHeight * ((pWidth + 3) & ~3), kMem_misc);
    if (gScreen->row_bytes < 0) {
        BrFatal(
                "C:\\Carma2\\Source\\Common\\Flicplay.c",
                2082,
                "Bruce bug at line %d, file C:\\Carma2\\Source\\Common\\Flicplay.c",
                2082);
    }
    gPanel_buffer[pIndex] = DRPixelmapAllocate(BR_PMT_INDEX_8, pWidth, pHeight, the_pixels, 0);
}

// FUNCTION: CARMA2_HW 0x004630b0
void C2_HOOK_FASTCALL DisposeFlicPanel(int pIndex) {
    EndFlic(&gPanel_flic[pIndex]);
    BrMemFree(gPanel_buffer[pIndex]->pixels);
    BrPixelmapFree(gPanel_buffer[pIndex]);
    gPanel_buffer[pIndex] = NULL;
}

// FUNCTION: CARMA2_HW 0x00463130
void C2_HOOK_FASTCALL ServicePanelFlics(int pCopy_to_buffer) {
    tU32 time_diff;
    tU32 the_time;
    tU32 old_last_time[CARPOCALYPSE2_ASIZE(gPanel_flic)];
    int i;
    int j;
    int iteration_count;
    int finished;

    if (gPanel_flic_disable) {
        return;
    }
    the_time = PDGetTotalTime();
    DontLetFlicFuckWithPalettes();
    TurnFlicTransparencyOn();

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gPanel_flic); i++) {
        old_last_time[i] = gLast_panel_frame_time[i];
        if (gPanel_buffer[i] != NULL && gPanel_flic[i].data != NULL) {
            if (old_last_time[i] != 0) {
                time_diff = the_time - old_last_time[i];
                iteration_count = time_diff / gPanel_flic[i].frame_period;
            } else {
                iteration_count = 1;
            }
            for (j = 0; j < iteration_count; j++) {
                finished = PlayNextFlicFrame(&gPanel_flic[i]);
                if (finished) {
                    EndFlic(&gPanel_flic[i]);
                    StartFlic(
                            gPanel_flic[i].file_name,
                            gPanel_flic[i].the_index,
                            &gPanel_flic[i],
                            gPanel_flic_data_length[i],
                            (tS8*)gPanel_flic_data[i],
                            gPanel_buffer[i],
                            0,
                            0,
                            0);
                }
                gLast_panel_frame_time[i] = the_time;
            }
            if (pCopy_to_buffer) {
                BrPixelmapRectangleCopy(
                        gBack_screen,
                        gPanel_flic_left[i],
                        gPanel_flic_top[i],
                        gPanel_buffer[i],
                        0,
                        0,
                        gPanel_buffer[i]->width,
                        gPanel_buffer[i]->height);
            }
        }
    }
    LetFlicFuckWithPalettes();
    TurnFlicTransparencyOff();
}

// FUNCTION: CARMA2_HW 0x00463270
void C2_HOOK_FASTCALL ChangePanelFlic(int pIndex, tU8* pData, tU32 pData_length) {
    EndFlic(&gPanel_flic[pIndex]);
    gPanel_flic_data_length[pIndex] = pData_length;
    gPanel_flic_data[pIndex] = pData;
    BrPixelmapFill(gPanel_buffer[pIndex], 0);
    StartFlic(
            gPanel_flic[pIndex].file_name,
            pIndex,
            &gPanel_flic[pIndex],
            gPanel_flic_data_length[pIndex],
            (tS8*)gPanel_flic_data[pIndex],
            gPanel_buffer[pIndex],
            0,
            0,
            0);
    gLast_panel_frame_time[pIndex] = 0;
    ServicePanelFlics(0);
}

// FUNCTION: CARMA2_HW 0x00463330
br_pixelmap* C2_HOOK_FASTCALL GetPanelPixelmap(int pIndex) {
    return gPanel_buffer[pIndex];
}

// FUNCTION: CARMA2_HW 0x00463700
void C2_HOOK_FASTCALL SuspendPendingFlic(void) {
    gPending_pending_flic = gPending_flic;
    gPending_flic = -1;
}

// FUNCTION: CARMA2_HW 0x00463720
void C2_HOOK_FASTCALL ResumePendingFlic(void) {
    gPending_flic = gPending_pending_flic;
}

// FUNCTION: CARMA2_HW 0x00461a00
void C2_HOOK_FASTCALL PlayFlicsFromDisk(void) {
    gPlay_from_disk = 1;
}

// FUNCTION: CARMA2_HW 0x00461a10
void C2_HOOK_FASTCALL PlayFlicsFromMemory(void) {
    gPlay_from_disk = 0;
}

// FUNCTION: CARMA2_HW 0x00461a20
void C2_HOOK_FASTCALL TurnOffPanelFlics(void) {
    gPanel_flic_disable = 1;
}

// FUNCTION: CARMA2_HW 0x00461a30
void C2_HOOK_FASTCALL TurnOnPanelFlics(void) {
    gPanel_flic_disable = 0;
}
// FUNCTION: CARMA2_HW 0x00461990
int C2_HOOK_FASTCALL TranslationMode(void) {
    return gTranslation_count;
}

// DontLetFlicFuckWithPalettes

// LetFlicFuckWithPalettes

// TurnFlicTransparencyOn

// TurnFlicTransparencyOff

// PlayFlicsFromDisk

// TurnOffPanelFlics

// TurnOnPanelFlics

// FUNCTION: CARMA2_HW 0x00461a60
void C2_HOOK_FASTCALL FlicPaletteAllocate(void) {
    gPalette_pixels = BrMemAllocate(256 * sizeof(br_uint_32), kMem_misc);
    gPalette = DRPixelmapAllocate(BR_PMT_RGBX_888, 1, 256, gPalette_pixels, 0);
}

// AssertFlicPixelmap

// StartFlic

// EndFlic

// DoColourMap

// DoDifferenceX

// DoDifferenceTrans

// DoColour256

// DoDeltaTrans

// DoBlack

// DoRunLengthTrans

// DoUncompressed

// DoUncompressedTrans

// DoMini
void C2_HOOK_FASTCALL DoMini(tFlic_descriptor* pFlic_info, tU32 chunk_length) {
    MemSkipBytes(&pFlic_info->data, (int)(chunk_length - 6));
}

// DrawTranslations

// PlayNextFlicFrame

// FUNCTION: CARMA2_HW 0x00462a40
void C2_HOOK_FASTCALL InitFlics(void) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gMain_flic_list); i++) {
        gMain_flic_list[i].data_ptr = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00462a60
int C2_HOOK_FASTCALL LoadFlic(int pIndex) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x00462a70
void C2_HOOK_FASTCALL UnlockFlic(int pIndex) {
    if (pIndex >= 0 && gMain_flic_list[pIndex].data_ptr != NULL) {
        MAMSUnlock((void**)&gMain_flic_list[pIndex].data_ptr);
    }
}

// LoadFlicData

// FUNCTION: CARMA2_HW 0x00462cc0
void C2_HOOK_FASTCALL InitFlicQueue(void) {
    gFirst_flic = NULL;
}

// FlicQueueFinished

// ProcessFlicQueue

// FUNCTION: CARMA2_HW 0x00462dc0
void C2_NAKED C2_HOOK_FASTCALL FlushFlicQueue(void) {
#ifndef CARPOCALYPSE2_MATCHING
    tFlic_descriptor* the_flic;
    tFlic_descriptor* doomed_flic;

    while (!FlicQueueFinished()) {
        RemoveTransientBitmaps(1);
        ProcessFlicQueue(gFrame_period);
        DoMouseCursor();
        PDScreenBufferSwap(0);
    }
    /* Optional animations can remain after all required ones have finished. */
    the_flic = gFirst_flic;
    while (the_flic != NULL) {
        EndFlic(the_flic);
        doomed_flic = the_flic;
        the_flic = the_flic->next;
        BrMemFree(doomed_flic);
    }
    gFirst_flic = NULL;
#else
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            xor ebx, ebx
    L00462dc6:
            mov esi, dword ptr [gFirst_flic]
            cmp esi, ebx
            mov eax, esi
            je L00462ef1
    L00462dd6:
            cmp dword ptr [eax + 0x5c], ebx
            jne L00462de8
            mov eax, dword ptr [eax + 0x6c]
            cmp eax, ebx
            je L00462eb4
            jmp L00462dd6
    L00462de8:
            mov esi, 1
            mov ecx, esi
            call RemoveTransientBitmaps
            mov dword ptr [gPalette_fuck_prevention], esi
            mov dword ptr [gTransparency_on], esi
            mov esi, dword ptr [gFirst_flic]
            call PDGetTotalTime
            xor edi, edi
            cmp esi, ebx
            mov ebp, eax
            je L00462e97
    L00462e17:
            mov edx, dword ptr [esi + 0x34]
            mov ecx, dword ptr [esi + 0x30]
            mov eax, ebp
            sub eax, edx
            cmp eax, ecx
            jb L00462e31
            mov ecx, esi
            mov dword ptr [esi + 0x34], ebp
            call PlayNextFlicFrame
            jmp L00462e33
    L00462e31:
            xor eax, eax
    L00462e33:
            cmp eax, ebx
            je L00462e8e
            cmp dword ptr [esi + 0x68], ebx
            je L00462e56
            mov ecx, dword ptr [esi + 4]
            push ecx
            call BrMemFree
            mov ecx, dword ptr [esi + 0x68]
            add esp, 4
            mov dword ptr [esi + 4], ebx
            call PFfclose
            mov dword ptr [esi + 0x68], ebx
    L00462e56:
            cmp dword ptr [esi], ebx
            je L00462e5c
            mov dword ptr [esi], ebx
    L00462e5c:
            cmp edi, ebx
            je L00462e76
            mov edx, dword ptr [esi + 0x6c]
            mov eax, esi
            mov dword ptr [edi + 0x6c], edx
            mov esi, dword ptr [esi + 0x6c]
            push eax
            call BrMemFree
            add esp, 4
            jmp L00462e93
    L00462e76:
            mov eax, dword ptr [esi + 0x6c]
            mov dword ptr [gFirst_flic], eax
            mov eax, esi
            mov esi, dword ptr [esi + 0x6c]
            push eax
            call BrMemFree
            add esp, 4
            jmp L00462e93
    L00462e8e:
            mov edi, esi
            mov esi, dword ptr [esi + 0x6c]
    L00462e93:
            cmp esi, ebx
            jne L00462e17
    L00462e97:
            mov dword ptr [gTransparency_on], ebx
            mov dword ptr [gPalette_fuck_prevention], ebx
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            jmp L00462dc6
    L00462eb4:
            cmp esi, ebx
            je L00462ef1
    L00462eb8:
            mov eax, dword ptr [esi + 0x68]
            mov edi, esi
            cmp eax, ebx
            je L00462edb
            mov ecx, dword ptr [esi + 4]
            push ecx
            call BrMemFree
            mov ecx, dword ptr [esi + 0x68]
            add esp, 4
            mov dword ptr [esi + 4], ebx
            call PFfclose
            mov dword ptr [esi + 0x68], ebx
    L00462edb:
            cmp dword ptr [esi], ebx
            je L00462ee1
            mov dword ptr [esi], ebx
    L00462ee1:
            mov esi, dword ptr [esi + 0x6c]
            push edi
            call BrMemFree
            add esp, 4
            cmp esi, ebx
            jne L00462eb8
    L00462ef1:
            pop edi
            pop esi
            mov dword ptr [gFirst_flic], ebx
            pop ebp
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00463340
void C2_HOOK_FASTCALL LoadInterfaceStrings(void) {
    FILE* f;
    char s[256];
    char s2[256];
    char* str;
    char ch;
    tPath_name the_path;
    int i;
    int j;

    gTranslation_count = 0;
    PathCat(the_path, gApplication_path, "TRNSLATE.TXT");
    f = PFfopen(the_path, "rt");
    if (f == NULL) {
        return;
    }
    while (!PFfeof(f)) {
        GetALineAndDontArgue(f, s);
        gTranslation_count++;
    }
    PFrewind(f);
    gTranslations = BrMemAllocate(gTranslation_count * sizeof(tTranslation_record), kMem_misc);
    for (i = 0; i < gTranslation_count; i++) {
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        strcpy(s2, str);
        strtok(s2, ".");
        strcat(s2, ".FLI");
        gTranslations[i].flic_index = -1;
        for (j = 0; j < (int)CARPOCALYPSE2_ASIZE(gMain_flic_list); j++) {
            if (strcmp(gMain_flic_list[j].file_name, s2) == 0) {
                gTranslations[i].flic_index = j;
                break;
            }
        }
        if (gTranslations[i].flic_index < 0) {
            FatalError(kFatalError_CannotFindFlicReferencedTranslation_S, s2);
        }
        str[strlen(str)] = ',';
        strtok(s, "\t ,/");
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &gTranslations[i].x);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &gTranslations[i].y);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &gTranslations[i].font_index);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%c", &ch);
        switch (ch) {
            case 'L':
            case 'l':
                gTranslations[i].justification = eJust_left;
                break;
            case 'R':
            case 'r':
                gTranslations[i].justification = eJust_right;
                break;
            case 'C':
            case 'c':
                gTranslations[i].justification = eJust_centre;
                break;
        }
        str += strlen(str) + 1;
        gTranslations[i].text = BrMemAllocate(strlen(str) + 1, kMem_misc);
        strcpy(gTranslations[i].text, str);
    }
    LoadFont(1);
    LoadFont(2);
    gTrans_fonts[0] = &gFonts[1];
    gTrans_fonts[1] = &gFonts[2];

}

// SuspendPendingFlic

// FUNCTION: CARMA2_HW 0x00461980
void C2_HOOK_FASTCALL FUN_00461980(int pSound_ID, tU32 pSound_time) {
    gSound_ID = pSound_ID;
    gSound_time = pSound_time;
}
