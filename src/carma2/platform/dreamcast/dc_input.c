/* Dreamcast input: maple keyboard and controller. */
#include <kos.h>
#include <stdlib.h>

#include "dc_padmap.h"
#include "globvars.h"
#include "globvrpb.h"
#include "joystick.h"
#include "platform.h"

int gJoystick_deadzone = 8000;

/* dc_stats.c */
extern int DCRaceActive(void);

/* Game key index -> USB HID scancode (what the maple keyboard reports).
 * 0 = unused, 255 = shift/alt/ctrl pairs handled by hand. Same table as
 * sdl3_input.c's gScan_code[12..], whose SDL scancodes are HID codes. */
static const unsigned char gKey_to_hid[151] = {
    255, 255, 255, 255,  57, 229, 230, 228, 225, 226, 224,  39,
     30,  31,  32,  33,  34,  35,  36,  37,  38,   4,   5,   6,
      7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,
     19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  53,
     45,  46,  42,  40,  88,  43,  56,  49,  51,  52,  55,  54,
     47,  48,   0,  41,  73,  76,  74,  77,  75,  78,  80,  79,
     82,  81,  83,  84,  85,  86,  87, 220,   0,  98,  89,  90,
     91,  92,  93,  94,  95,  96,  97,  58,  59,  60,  61,  62,
     63,  64,  65,  66,  67,  68,  69, 154,  71, 255,  44,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0
};

/* Game key indices the controller is mapped onto. */
enum { kKey_return = 51, kKey_tab = 53, kKey_escape = 63, kKey_left = 70, kKey_right = 71, kKey_up = 72, kKey_down = 73, kKey_space = 106 };

static cont_state_t* Pad(int pIndex) {
    maple_device_t* dev = maple_enum_type(pIndex, MAPLE_FUNC_CONTROLLER);
    return dev != NULL ? (cont_state_t*)maple_dev_status(dev) : NULL;
}

/* Menus draw the game's mouse cursor every frame; while they do, the analog
 * stick moves it instead of pressing the steering keys. */
static unsigned long long gCursor_drawn_at;

void DCCursorDrawn(void) {
    gCursor_drawn_at = timer_ms_gettime64();
}

/* The stick moved the pointer and the D-pad was not used since: A is then the
 * mouse button, as the menus expect (hovering alone selects nothing in some,
 * such as the main menu's race list). */
static int gPointer_used;
static int gClick; /* A is down as the mouse button */
static int gPointer_x = 320, gPointer_y = 240;
extern int gMouse_in_use;
extern tFrontend_spec* gCurrent_frontend_spec;
extern int gFrontend_selected_item_index;
extern int C2_HOOK_FASTCALL GetItemAtMousePos(tFrontend_spec* pFrontend, int pX, int pY);

/* L+R+A+X, once per press: the win chord, which in the main menu opens the race
 * selector (interface.c) */
int DCWinChord(void) {
    static int last;
    maple_device_t* dev = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    const cont_state_t* pad = dev != NULL ? (cont_state_t*)maple_dev_status(dev) : NULL;
    const int now = pad != NULL && pad->ltrig > 200 && pad->rtrig > 200 && (pad->buttons & (CONT_A | CONT_B | CONT_X)) == (CONT_A | CONT_X);
    const int fire = now && !last;

    last = now;
    return fire;
}

static int InMenu(void) {
    return gCursor_drawn_at != 0 && timer_ms_gettime64() - gCursor_drawn_at < 250;
}

int DCInMenu(void) { /* dc_options.c */
    return InMenu();
}

/* Pixels moved in dt ms: quadratic past the dead zone, for fine aim near the
 * centre and 600 pixels a second at full deflection. */
static float PointerStep(int axis, unsigned dt) {
    float t = (abs(axis) - 16) / 111.0f;

    if (t <= 0.0f) {
        return 0.0f;
    }
    t = t > 1.0f ? 1.0f : t;
    return (axis < 0 ? -t : t) * t * 0.6f * dt;
}

static int HidDown(const kbd_state_t* pKbd, int pCode) {
    if (pKbd == NULL) {
        return 0;
    }
    if (pCode >= 224) { /* modifiers: LCTRL LSHIFT LALT LGUI RCTRL RSHIFT RALT RGUI */
        return (pKbd->cond.modifiers.raw >> (pCode - 224)) & 1;
    }
    return pKbd->key_states[pCode].is_down;
}

/* Controller buttons, in dc_padmap.h's order, and the key each one presses
 * outside a race. */
static const struct { unsigned int button; int menu_key; } kPad_map[PAD_BUTTONS] = {
    { CONT_START,      kKey_return },
    { CONT_A,          kKey_return },
    { CONT_B,          kKey_escape },
    { CONT_X,          kKey_space },
    { CONT_Y,          kKey_tab },
    { CONT_DPAD_UP,    kKey_up },
    { CONT_DPAD_DOWN,  kKey_down },
    { CONT_DPAD_LEFT,  kKey_left },
    { CONT_DPAD_RIGHT, kKey_right },
};

/* The key of a driving action, -1 if it has none. */
static int ActionKey(int pAction) {
    extern int gKey_mapping[77];
    int key = pAction == PAD_PAUSE ? kKey_escape : gKey_mapping[pAction];

    return key >= 0 && key < 151 ? key : -1;
}

/* far below INT_MAX, so that what a race still adds to it cannot overflow */
#define CHEAT_CREDITS 999999999

/* Cheats, with both triggers fully down: A+B wastes every opponent and fills the
 * credits, A+X wins the race. Called once a race frame (dc_stats.c). */
void DCCheats(void) {
    extern int C2_HOOK_FASTCALL GetCarCount(tVehicle_type pCategory);
    extern tCar_spec* C2_HOOK_FASTCALL GetCarSpec(tVehicle_type pCategory, int pIndex);
    extern void C2_HOOK_FASTCALL KnackerThisCar(tCar_spec* pCar);
    extern void C2_HOOK_FASTCALL RaceCompleted(tRace_over_reason pReason);
    extern int gAction_replay_mode;
    static unsigned int last;
    cont_state_t* pad = Pad(0);
    const unsigned int chord = pad != NULL && pad->ltrig > 200 && pad->rtrig > 200
        ? pad->buttons & (CONT_A | CONT_B | CONT_X) : 0;
    const int fresh = chord != last;
    int i;

    last = chord;
    if (!fresh || gRace_finished || gAction_replay_mode || gNet_mode != eNet_mode_none) {
        return;
    }
    if (chord == (CONT_A | CONT_B)) {
        /* first the credits: the last wreck ends the race, which notes them */
        gProgram_state.credits = CHEAT_CREDITS;
        for (i = 0; i < GetCarCount(eVehicle_opponent); i++) {
            tCar_spec* car = GetCarSpec(eVehicle_opponent, i);

            if (!car->knackered) {
                KnackerThisCar(car);
            }
        }
    } else if (chord == (CONT_A | CONT_X)) {
        RaceCompleted(eRace_over_0);
    }
}

/* Fog tuner (dc_fog.c): with both triggers down, Y turns it on and off, up/down choose the value,
 * left/right change it (faster when held), X goes back to the level's. Called once a race frame. */
void DCFogTuneEdit(int pToggle, int pSel, int pAdjust, int pReset, float pMult);
void DCFogTuneInput(void) {
    static unsigned last;
    static unsigned long long next, since;
    cont_state_t* pad = Pad(0);
    const unsigned long long t = timer_ms_gettime64();
    unsigned b, pressed;

    if (pad == NULL || pad->ltrig <= 200 || pad->rtrig <= 200) {
        last = 0;
        return;
    }
    b = pad->buttons;
    pressed = b & ~last;
    last = b;
    if (pressed & CONT_Y) {
        DCFogTuneEdit(1, 0, 0, 0, 1.0f);
    }
    if ((pressed & CONT_B) && !(b & CONT_A)) { /* A+B is the waste-all cheat */
        extern int gDCMeterOn; /* dc_stats.c */

        gDCMeterOn = !gDCMeterOn;
    }
    if ((pressed & CONT_X) && !(b & (CONT_A | CONT_B))) {
        DCFogTuneEdit(0, 0, 0, 1, 1.0f);
    }
    if (pressed & CONT_DPAD_UP) {
        DCFogTuneEdit(0, -1, 0, 0, 1.0f);
    }
    if (pressed & CONT_DPAD_DOWN) {
        DCFogTuneEdit(0, 1, 0, 0, 1.0f);
    }
    if (b & (CONT_DPAD_LEFT | CONT_DPAD_RIGHT)) {
        if (pressed & (CONT_DPAD_LEFT | CONT_DPAD_RIGHT)) {
            since = next = t;
        }
        if (t >= next) {
            DCFogTuneEdit(0, 0, (b & CONT_DPAD_RIGHT) ? 1 : -1, 0, t - since > 600 ? 8.0f : 1.0f);
            next = t + 80;
        }
    }
}

void C2_HOOK_FASTCALL PDSetKeyArray(int* pKeys, int pMark) {
    /* shortcut: fixed layout; make it configurable once the game's own
     * key-binding screen is reachable on the console. */
    /* what was chosen when the button went down, 0 while it is up: key index + 1,
     * -1 no key (the mouse button), PAD_SHIFT a held shift. Start opens the
     * pause menu without then activating an item in it */
    static int held[PAD_BUTTONS];
    static tPad_shift shift = PAD_SHIFT_INIT;
    static tFrontend_spec* clicked_menu;
    static int clicked_selected; /* the click was on the item already selected */
    static unsigned long long return_until;
    maple_device_t* dev = maple_enum_type(0, MAPLE_FUNC_KEYBOARD);
    const kbd_state_t* kbd = dev != NULL ? (kbd_state_t*)maple_dev_status(dev) : NULL;
    cont_state_t* pad = Pad(0);
    unsigned char down[151];
    int i, item;
    unsigned int j;

    for (i = 0; i < 151; i++) {
        int code = gKey_to_hid[i];
        if (code == 255) {
            /* 0: either shift, 1: either alt, 2 and 3: either ctrl */
            static const unsigned char pair[4][2] = { { 225, 229 }, { 226, 230 }, { 224, 228 }, { 224, 228 } };
            down[i] = i < 4 && (HidDown(kbd, pair[i][0]) || HidDown(kbd, pair[i][1]));
        } else {
            down[i] = code != 0 && HidDown(kbd, code);
        }
    }
    if (pad != NULL) {
        extern int gKey_mapping[77];
        extern int gMap_view;
        const int racing = DCRaceActive() && !InMenu();
        const unsigned long long now = timer_ms_gettime64();

        const int chording = pad->ltrig > 200 && pad->rtrig > 200; /* a cheat chord: no menu key */

        if (gPointer_used && !racing) {
            gMouse_in_use = 1; /* the pointer stays on screen across menu changes */
        }
        for (j = 0; j < PAD_BUTTONS; j++) {
            if (!(pad->buttons & kPad_map[j].button)) {
                if (held[j] == PAD_SHIFT) {
                    DCPadRelease(&shift, j, now);
                }
                held[j] = 0;
                if (kPad_map[j].button == CONT_A && gClick) {
                    gClick = 0;
                    /* some items are only marked by a click and wait for Return: if it opened no
                     * other menu, send it, but only when the click was on the item already selected
                     * (a click on another race of the list selects it, it does not start the old one) */
                    if (!racing && gCurrent_frontend_spec == clicked_menu && clicked_selected) {
                        return_until = now + 60;
                    }
                }
                continue;
            }
            if (held[j] == 0 && !racing && chording) {
                continue;
            }
            if (held[j] == 0 && !racing) {
                if (kPad_map[j].button & (CONT_DPAD_UP | CONT_DPAD_DOWN | CONT_DPAD_LEFT | CONT_DPAD_RIGHT)) {
                    gPointer_used = 0;
                } else if (kPad_map[j].button == CONT_A && gPointer_used
                        && gCurrent_frontend_spec != NULL && (item = GetItemAtMousePos(gCurrent_frontend_spec, gPointer_x, gPointer_y)) != -1) {
                    /* menus clear gMouse_in_use when they change: the first tap would
                     * then go as Return and needed a second one */
                    gMouse_in_use = 1;
                    held[j] = -1; /* no key until let go */
                    gClick = 1;
                    clicked_menu = gCurrent_frontend_spec;
                    clicked_selected = item == gFrontend_selected_item_index;
                } else if (kPad_map[j].button == CONT_A) {
                    gPointer_used = 0; /* the pointer is over nothing: A is Return, as Start is */
                }
            }
            if (held[j] == 0) {
                int key = kPad_map[j].menu_key;
                /* the race is over and the bonus counts up: A skips it (Return) */
                if (racing && !(gRace_finished && kPad_map[j].button == CONT_A)) {
                    int action = DCPadPress(&shift, j, gMap_view == 2);
                    if (action == PAD_SHIFT) {
                        held[j] = PAD_SHIFT;
                        continue;
                    }
                    key = ActionKey(action);
                }
                held[j] = key < 0 ? -1 : key + 1;
            }
            if (held[j] > 0 && held[j] <= 151) {
                down[held[j] - 1] = 1;
            }
        }
        if (!racing && now < return_until) {
            down[kKey_return] = 1;
        }
        if (racing && now < shift.tap_until && ActionKey(shift.tap) >= 0) {
            down[ActionKey(shift.tap)] = 1;
        }
        /* driving, on the stick and triggers only: whatever keys the game binds
         * to steer left/right, accelerate and brake */
        if (racing) {
            const int drive[4] = { pad->joyx < -32, pad->joyx > 32, pad->rtrig > 32, pad->ltrig > 32 };
            for (i = 0; i < 4; i++) {
                int key = gKey_mapping[47 + i];
                if (drive[i] && key >= 0 && key < 151) {
                    down[key] = 1;
                }
            }
        }
    }

#ifdef CARPOCALYPSE2_DC_AUTOPLAY
    /* Unattended test drive: Return through the menus, then full throttle with
     * the wheel changing and a spell of reverse every so often. */
    {
        extern int gKey_mapping[77];
        const unsigned long long t = timer_ms_gettime64();

        if (!DCRaceActive() || InMenu() || gRace_finished) {
            down[kKey_return] = t % 1500 < 150;
        } else {
            const int back = t % 17000 > 14500;
            const unsigned turn = (unsigned)(t / 2300) % 5; /* 1 left, 3 right */
            const int keys[3] = { turn == 1 ? gKey_mapping[47] : turn == 3 ? gKey_mapping[48] : -1,
                back ? -1 : gKey_mapping[49], back ? gKey_mapping[50] : -1 };

            for (i = 0; i < 3; i++) {
                if (keys[i] >= 0 && keys[i] < 151) {
                    down[keys[i]] = 1;
                }
            }
        }
    }
#endif
    gKeys_pressed = 0;
    for (i = 0; i < 151; i++) {
        if (gKey_to_hid[i] == 0) {
            continue;
        }
        if (down[i]) {
            pKeys[i] = pMark;
            if (gKey_to_hid[i] != 255) {
                gKeys_pressed = gKeys_pressed << 8 | (i + 1);
            }
        } else if (pKeys[i] == pMark) {
            pKeys[i] = 0;
        }
    }
}

int C2_HOOK_FASTCALL PDGetKeyboardCharacter(void) {
    maple_device_t* dev = maple_enum_type(0, MAPLE_FUNC_KEYBOARD);
    int key = dev != NULL ? kbd_queue_pop(dev, true) : -1;
    return key > 0 && key < 256 ? key : 0;
}

void C2_HOOK_FASTCALL PDClearKeyboardBuffer(void) {
    maple_device_t* dev = maple_enum_type(0, MAPLE_FUNC_KEYBOARD);
    while (dev != NULL && kbd_queue_pop(dev, true) != -1) {
    }
}

/* The analog stick is the mouse (A is its button, see PDSetKeyArray). */
void C2_HOOK_FASTCALL PDGetMousePosition(int* pX, int* pY) {
    static float x = 320.0f, y = 240.0f;
    static unsigned long long last;
    unsigned long long now = timer_ms_gettime64();
    unsigned dt = now - last > 50 ? 50 : (unsigned)(now - last); /* no jumps after a pause */
    cont_state_t* pad = Pad(0);

    last = now;
    if (pad != NULL) {
        float dx = PointerStep(pad->joyx, dt), dy = PointerStep(pad->joyy, dt);

        gPointer_used |= (dx != 0.0f || dy != 0.0f) && !(DCRaceActive() && !InMenu());
        x += dx;
        y += dy;
        x = x < 0.0f ? 0.0f : x > 639.0f ? 639.0f : x;
        y = y < 0.0f ? 0.0f : y > 479.0f ? 479.0f : y;
    }
    *pX = gPointer_x = (int)x;
    *pY = gPointer_y = (int)y;
}

void C2_HOOK_FASTCALL PDMouseButtons(int* pLeftButtonDown, int* pRightButtonDown) {
    *pLeftButtonDown = gClick;
    if (pRightButtonDown != NULL) {
        *pRightButtonDown = 0;
    }
}

int C2_HOOK_FASTCALL PDGetMouseClickPosition(int* pX_coord, int* pY_coord) {
    (void)pX_coord;
    (void)pY_coord;
    return 0;
}

/* Controllers as the game's joysticks: 0 to 0xFFFF with the centre at 0x8000,
 * -1 when absent. */
static int PadAxis(int pIndex, int pY) {
    cont_state_t* pad = Pad(pIndex);
    /* In a race the stick steers through the keys below: the game then turns and
     * recentres the wheels gradually. Also reading it as an analog axis snapped
     * them to the stick position (to zero on release) within one frame.
     * shortcut: no proportional steering; add a rate-limited analog path if asked. */
    if (pad == NULL || (!pY && pIndex == 0 && DCRaceActive() && !InMenu())) {
        return -1;
    }
    int axis = pY ? pad->joyy : pad->joyx;
    return 0x8000 + (abs(axis) > 16 ? axis * 256 : 0); /* a worn stick rests off centre */
}

static tU32 PadButton(int pIndex, unsigned int pMask) {
    cont_state_t* pad = Pad(pIndex);
    return pad != NULL && (pad->buttons & pMask) != 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button1(void) { return PadButton(0, CONT_A); }
tU32 C2_HOOK_FASTCALL PDGetJoy1Button2(void) { return PadButton(0, CONT_B); }
tU32 C2_HOOK_FASTCALL PDGetJoy1Button3(void) { return PadButton(0, CONT_X); }
tU32 C2_HOOK_FASTCALL PDGetJoy1Button4(void) { return PadButton(0, CONT_Y); }
int C2_HOOK_FASTCALL PDGetJoy1X(void) { return PadAxis(0, 0); }
int C2_HOOK_FASTCALL PDGetJoy1Y(void) { return PadAxis(0, 1); }
tU32 C2_HOOK_FASTCALL PDGetJoy2Button1(void) { return PadButton(1, CONT_A); }
tU32 C2_HOOK_FASTCALL PDGetJoy2Button2(void) { return PadButton(1, CONT_B); }
tU32 C2_HOOK_FASTCALL PDGetJoy2Button3(void) { return PadButton(1, CONT_X); }
tU32 C2_HOOK_FASTCALL PDGetJoy2Button4(void) { return PadButton(1, CONT_Y); }
int C2_HOOK_FASTCALL PDGetJoy2X(void) { return PadAxis(1, 0); }
int C2_HOOK_FASTCALL PDGetJoy2Y(void) { return PadAxis(1, 1); }

int C2_HOOK_FASTCALL PDIsJoystickAvailable(int pIndex) {
    return pIndex >= 0 && Pad(pIndex) != NULL;
}

void C2_HOOK_FASTCALL PDReadJoysticks(void) {}
void C2_HOOK_FASTCALL PDInitJoysticks(void) {}
void C2_HOOK_FASTCALL FUN_0045a0c0(void) {}
int C2_HOOK_FASTCALL PDEnableJoysticks(void) { return 0; }
int C2_HOOK_FASTCALL PDIsJoystickDPadEnabled(void) { return 0; }
int C2_HOOK_FASTCALL ToggleJoystickYInvert(void) { return 0; }
tButtonJoystickInfo* C2_HOOK_FASTCALL PDGetCurrentJoystickData(void) { return NULL; }
const char* C2_HOOK_FASTCALL GetCurrentJoystickName(void) { return ""; }
void C2_HOOK_FASTCALL PDSetKeysFromJoystick(int* keys) { (void)keys; }

/* Force feedback: not wired to the purupuru pack yet. */
void C2_HOOK_FASTCALL PDPlayFFBEffect(const char* effectName) { (void)effectName; }
int C2_HOOK_FASTCALL SetJoystickFFBCollisionForce(long pMagnitude, long pDirection) { (void)pMagnitude; (void)pDirection; return 0; }
void C2_HOOK_FASTCALL SetAllFFBEffectsGain(int pGain) { (void)pGain; }
int C2_HOOK_FASTCALL SetJoystickFFBForce(int pMagnitude) { (void)pMagnitude; return 0; }
int C2_HOOK_FASTCALL SetJoystickFFBSteeringForce(int pMagnitude) { (void)pMagnitude; return 0; }
int C2_HOOK_FASTCALL IncreaseJoystickFFBGain(void) { return 0; }
