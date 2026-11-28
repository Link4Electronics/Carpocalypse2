/* Dreamcast input: maple keyboard and controller. */
#include <kos.h>

#include "globvars.h"
#include "joystick.h"
#include "platform.h"

int gJoystick_deadzone = 8000;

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

static int HidDown(const kbd_state_t* pKbd, int pCode) {
    if (pKbd == NULL) {
        return 0;
    }
    if (pCode >= 224) { /* modifiers: LCTRL LSHIFT LALT LGUI RCTRL RSHIFT RALT RGUI */
        return (pKbd->cond.modifiers.raw >> (pCode - 224)) & 1;
    }
    return pKbd->key_states[pCode].is_down;
}

void C2_HOOK_FASTCALL PDSetKeyArray(int* pKeys, int pMark) {
    /* ponytail: fixed pad mapping onto menu/arrow keys; make it configurable
     * once the game's own key-binding screen is reachable on the console. */
    static const struct { unsigned int button; int key; } pad_map[] = {
        { CONT_DPAD_LEFT, kKey_left }, { CONT_DPAD_RIGHT, kKey_right },
        { CONT_DPAD_UP, kKey_up }, { CONT_DPAD_DOWN, kKey_down },
        { CONT_A, kKey_return }, { CONT_START, kKey_return },
        { CONT_B, kKey_escape }, { CONT_X, kKey_space }, { CONT_Y, kKey_tab },
    };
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
        for (j = 0; j < sizeof(pad_map) / sizeof(pad_map[0]); j++) {
            if (pad->buttons & pad_map[j].button) {
                down[pad_map[j].key] = 1;
            }
        }
        /* driving: whatever keys the game binds to steer left/right, accelerate and brake */
        {
            extern int gKey_mapping[77];
            const int drive[4] = {
                (pad->buttons & CONT_DPAD_LEFT) || pad->joyx < -48,
                (pad->buttons & CONT_DPAD_RIGHT) || pad->joyx > 48,
                (pad->buttons & CONT_DPAD_UP) || pad->rtrig > 32,
                (pad->buttons & CONT_DPAD_DOWN) || pad->ltrig > 32,
            };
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

/* No mouse: the menus are driven with the pad/keyboard. */
void C2_HOOK_FASTCALL PDGetMousePosition(int* pX, int* pY) {
    *pX = 0;
    *pY = 0;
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

/* Controllers as the game's joysticks. Axis range follows the SDL3 platform:
 * signed 16-bit value + 0x10000, -1 when absent. */
static int PadAxis(int pIndex, int pY) {
    cont_state_t* pad = Pad(pIndex);
    if (pad == NULL) {
        return -1;
    }
    return (pY ? pad->joyy : pad->joyx) * 256 + 0x10000;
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
