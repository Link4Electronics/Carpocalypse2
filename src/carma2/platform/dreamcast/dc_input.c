/* Dreamcast input: maple keyboard and controller. */
#include <kos.h>
#include <stdlib.h>

#include "globvars.h"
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

static int InMenu(void) {
    return gCursor_drawn_at != 0 && timer_ms_gettime64() - gCursor_drawn_at < 250;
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

/* Controller buttons: the key each one presses outside a race, the game action
 * (index into gKey_mapping) it triggers while driving, and the one it triggers
 * with the full map open. kPause is the Escape key itself. */
enum { kPause = -1 };
static const struct { unsigned int button; int menu_key, race, map; } kPad_map[] = {
    { CONT_START,      kKey_return, kPause, kPause },
    { CONT_A,          kKey_return, 54, 54 }, /* handbrake */
    { CONT_B,          kKey_escape, 45, 45 }, /* repair (hold) */
    { CONT_X,          kKey_space,  72, 72 }, /* camera */
    { CONT_Y,          kKey_tab,    57, 57 }, /* map */
    { CONT_DPAD_UP,    kKey_up,     60, 31 }, /* recover car; map window up */
    { CONT_DPAD_DOWN,  kKey_down,   46, 32 }, /* cockpit view */
    { CONT_DPAD_LEFT,  kKey_left,   35, 33 }, /* minimap */
    { CONT_DPAD_RIGHT, kKey_right,  76, 34 }, /* HUD detail */
};
#define PAD_BUTTONS (sizeof(kPad_map) / sizeof(kPad_map[0]))

void C2_HOOK_FASTCALL PDSetKeyArray(int* pKeys, int pMark) {
    /* ponytail: fixed layout; make it configurable once the game's own
     * key-binding screen is reachable on the console. */
    /* key index + 1 chosen when the button went down, 0 while it is up: Start
     * opens the pause menu without then activating an item in it */
    static int held[PAD_BUTTONS];
    maple_device_t* dev = maple_enum_type(0, MAPLE_FUNC_KEYBOARD);
    const kbd_state_t* kbd = dev != NULL ? (kbd_state_t*)maple_dev_status(dev) : NULL;
    cont_state_t* pad = Pad(0);
    unsigned char down[151];
    int i;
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

        for (j = 0; j < PAD_BUTTONS; j++) {
            if (!(pad->buttons & kPad_map[j].button)) {
                held[j] = 0;
                continue;
            }
            if (held[j] == 0) {
                int key = kPad_map[j].menu_key;
                if (racing) {
                    int action = gMap_view == 2 ? kPad_map[j].map : kPad_map[j].race;
                    key = action == kPause ? kKey_escape : gKey_mapping[action];
                }
                held[j] = key + 1;
            }
            if (held[j] > 0 && held[j] <= 151) {
                down[held[j] - 1] = 1;
            }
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

/* The analog stick is the mouse; A presses what it points at, since the menus
 * select on hover and A is also Return. */
void C2_HOOK_FASTCALL PDGetMousePosition(int* pX, int* pY) {
    static float x = 320.0f, y = 240.0f;
    static unsigned long long last;
    unsigned long long now = timer_ms_gettime64();
    unsigned dt = now - last > 50 ? 50 : (unsigned)(now - last); /* no jumps after a pause */
    cont_state_t* pad = Pad(0);

    last = now;
    if (pad != NULL) {
        x += PointerStep(pad->joyx, dt);
        y += PointerStep(pad->joyy, dt);
        x = x < 0.0f ? 0.0f : x > 639.0f ? 639.0f : x;
        y = y < 0.0f ? 0.0f : y > 479.0f ? 479.0f : y;
    }
    *pX = (int)x;
    *pY = (int)y;
}

void C2_HOOK_FASTCALL PDMouseButtons(int* pLeftButtonDown, int* pRightButtonDown) {
    *pLeftButtonDown = 0;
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
