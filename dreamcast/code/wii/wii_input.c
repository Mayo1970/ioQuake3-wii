/* Controller input: GC pads, Wiimotes + Nunchuk / Classic, Wii U GamePad and USB HID pad, all
   sent as the gamepad keys that the Dreamcast menus read, plus USB keyboard and mouse. */
#include <gccore.h>
#include <ogc/pad.h>
#include <ogc/usbmouse.h>
#include <wiikeyboard/keyboard.h>
#include <wiiuse/wpad.h>
#include <wiidrc/wiidrc.h>
#include <math.h>
#include <string.h>

#include "wii_input.h"
#include "wii_usb_hid.h"
#include "../client/client.h"

#define TRIGGER_THRESHOLD   100
#define TRIGGER_RELEASE     70      /* below the press level, so noise cannot press twice */
#define STICK_DEADZONE      0.15f
#define STICK_KEY_LEVEL     0.5f    /* deflection that counts as a stick key press */
#define STICK_KEY_RELEASE   0.35f
#define GC_STICK_RANGE      100.0f  /* a real GC stick does not reach 127 */
#define GC_CSTICK_RANGE     90.0f
#define DRC_STICK_RANGE     128.0f
#define IR_CENTER_X         320.0f
#define IR_CENTER_Y         240.0f
#define IR_STEPS_PER_SEC    36.0f   /* the default limit then turns about 200 degrees per second */

#define NUM_PADS            4
#define HOLD_FRAMES         6       /* a failed read keeps the last state for this long */
#define DISCONNECT_FRAMES   30      /* a short radio or cable error must not free the slot */

#define NUM_PAD_KEYS        (K_PAD0_RIGHTTRIGGER - K_PAD0_A + 1)
#define BIT(key)            (1u << (K_PAD0_##key - K_PAD0_A))

/* Sticks are -1..1 with right and down positive, as SDL gives them. */
typedef struct {
    u32   buttons;
    float leftX, leftY, rightX, rightY;
} padState_t;

typedef struct { u32 native, pad; } btnMap_t;
typedef struct { int key; const char *command; } padBind_t;

enum { CTRL_NONE, CTRL_GC, CTRL_WIIMOTE, CTRL_CLASSIC, CTRL_DRC, CTRL_USB, CTRL_COUNT };
enum { SRC_USB, SRC_DRC, SRC_WIIMOTE, SRC_GC = SRC_WIIMOTE + NUM_PADS, NUM_SOURCES = SRC_GC + NUM_PADS };

/* One engine gamepad. A free slot has the type CTRL_NONE. */
typedef struct {
    int      source, type, missing;
    u32      keysDown;
    int      axes[MAX_JOYSTICK_AXIS];
    qboolean aimComboHeld;
    float    aimX, aimY;        /* fine aim of the Wiimote pointer, -1..1 */
    float    turnX, turnY;      /* part of a mouse count that is left for the next frame */
    qboolean bindsPending;      /* the exec of the bind file is still in the command buffer */
    unsigned savedBinds;
} padSlot_t;

static const btnMap_t gcMap[] = {
    { PAD_BUTTON_A, BIT(A) }, { PAD_BUTTON_B, BIT(B) }, { PAD_BUTTON_X, BIT(X) }, { PAD_BUTTON_Y, BIT(Y) },
    { PAD_TRIGGER_Z, BIT(RIGHTSHOULDER) }, { PAD_BUTTON_START, BIT(START) },
    { PAD_BUTTON_UP, BIT(DPAD_UP) }, { PAD_BUTTON_DOWN, BIT(DPAD_DOWN) },
    { PAD_BUTTON_LEFT, BIT(DPAD_LEFT) }, { PAD_BUTTON_RIGHT, BIT(DPAD_RIGHT) },
};

static const btnMap_t wiimoteMap[] = {
    { WPAD_BUTTON_A, BIT(A) }, { WPAD_BUTTON_B, BIT(B) }, { WPAD_BUTTON_1, BIT(Y) },
    { WPAD_NUNCHUK_BUTTON_Z, BIT(LEFTTRIGGER) }, { WPAD_NUNCHUK_BUTTON_C, BIT(X) },
    { WPAD_BUTTON_PLUS, BIT(START) }, { WPAD_BUTTON_MINUS, BIT(BACK) },
    { WPAD_BUTTON_UP, BIT(DPAD_UP) }, { WPAD_BUTTON_DOWN, BIT(DPAD_DOWN) },
    { WPAD_BUTTON_LEFT, BIT(DPAD_LEFT) }, { WPAD_BUTTON_RIGHT, BIT(DPAD_RIGHT) },
};

static const btnMap_t classicMap[] = {
    { WPAD_CLASSIC_BUTTON_A, BIT(A) }, { WPAD_CLASSIC_BUTTON_B, BIT(B) },
    { WPAD_CLASSIC_BUTTON_X, BIT(X) }, { WPAD_CLASSIC_BUTTON_Y, BIT(Y) },
    { WPAD_CLASSIC_BUTTON_ZL, BIT(LEFTTRIGGER) }, { WPAD_CLASSIC_BUTTON_ZR, BIT(RIGHTTRIGGER) },
    { WPAD_CLASSIC_BUTTON_FULL_L, BIT(LEFTSHOULDER) }, { WPAD_CLASSIC_BUTTON_FULL_R, BIT(RIGHTSHOULDER) },
    { WPAD_CLASSIC_BUTTON_PLUS, BIT(START) }, { WPAD_CLASSIC_BUTTON_MINUS, BIT(BACK) },
    { WPAD_CLASSIC_BUTTON_UP, BIT(DPAD_UP) }, { WPAD_CLASSIC_BUTTON_DOWN, BIT(DPAD_DOWN) },
    { WPAD_CLASSIC_BUTTON_LEFT, BIT(DPAD_LEFT) }, { WPAD_CLASSIC_BUTTON_RIGHT, BIT(DPAD_RIGHT) },
};

static const btnMap_t drcMap[] = {
    { WIIDRC_BUTTON_A, BIT(A) }, { WIIDRC_BUTTON_B, BIT(B) }, { WIIDRC_BUTTON_X, BIT(X) }, { WIIDRC_BUTTON_Y, BIT(Y) },
    { WIIDRC_BUTTON_ZL, BIT(LEFTTRIGGER) }, { WIIDRC_BUTTON_ZR, BIT(RIGHTTRIGGER) },
    { WIIDRC_BUTTON_L, BIT(LEFTSHOULDER) }, { WIIDRC_BUTTON_R, BIT(RIGHTSHOULDER) },
    { WIIDRC_BUTTON_PLUS, BIT(START) }, { WIIDRC_BUTTON_MINUS, BIT(BACK) },
    { WIIDRC_BUTTON_UP, BIT(DPAD_UP) }, { WIIDRC_BUTTON_DOWN, BIT(DPAD_DOWN) },
    { WIIDRC_BUTTON_LEFT, BIT(DPAD_LEFT) }, { WIIDRC_BUTTON_RIGHT, BIT(DPAD_RIGHT) },
};

static const btnMap_t usbMap[] = {
    { USBHID_BTN_A, BIT(A) }, { USBHID_BTN_B, BIT(B) }, { USBHID_BTN_X, BIT(X) }, { USBHID_BTN_Y, BIT(Y) },
    { USBHID_BTN_LB, BIT(LEFTSHOULDER) }, { USBHID_BTN_RB, BIT(RIGHTSHOULDER) },
    { USBHID_BTN_BACK, BIT(BACK) }, { USBHID_BTN_START, BIT(START) },
    { USBHID_BTN_L3, BIT(LEFTSTICK_CLICK) }, { USBHID_BTN_R3, BIT(RIGHTSTICK_CLICK) },
    { USBHID_BTN_DUP, BIT(DPAD_UP) }, { USBHID_BTN_DDOWN, BIT(DPAD_DOWN) },
    { USBHID_BTN_DLEFT, BIT(DPAD_LEFT) }, { USBHID_BTN_DRIGHT, BIT(DPAD_RIGHT) },
};

/* START has no command here: without one the engine opens the in-game menu of the Dreamcast. */
static const padBind_t stickBinds[] = {
    { K_PAD0_LEFTSTICK_UP, "+forward" }, { K_PAD0_LEFTSTICK_DOWN, "+back" },
    { K_PAD0_LEFTSTICK_LEFT, "+moveleft" }, { K_PAD0_LEFTSTICK_RIGHT, "+moveright" },
    { K_PAD0_RIGHTSTICK_UP, "+lookup" }, { K_PAD0_RIGHTSTICK_DOWN, "+lookdown" },
    { K_PAD0_RIGHTSTICK_LEFT, "+left" }, { K_PAD0_RIGHTSTICK_RIGHT, "+right" }, { 0, NULL }
};

static const padBind_t gcBinds[] = {
    { K_PAD0_A, "+moveup" }, { K_PAD0_B, "+movedown" }, { K_PAD0_X, "weapnext" }, { K_PAD0_Y, "weapprev" },
    { K_PAD0_RIGHTSHOULDER, "+button2" }, { K_PAD0_LEFTTRIGGER, "+zoom" }, { K_PAD0_RIGHTTRIGGER, "+attack" },
    { K_PAD0_DPAD_UP, "+scores" }, { K_PAD0_DPAD_LEFT, "+moveleft" }, { K_PAD0_DPAD_RIGHT, "+moveright" }, { 0, NULL }
};

static const padBind_t wiimoteBinds[] = {
    { K_PAD0_B, "+attack" }, { K_PAD0_A, "+moveup" }, { K_PAD0_LEFTTRIGGER, "+zoom" }, { K_PAD0_X, "+movedown" },
    { K_PAD0_BACK, "+scores" }, { K_PAD0_DPAD_LEFT, "weapprev" }, { K_PAD0_DPAD_RIGHT, "weapnext" },
    { K_PAD0_Y, "+speed" }, { 0, NULL }
};

static const padBind_t classicBinds[] = {
    { K_PAD0_RIGHTTRIGGER, "+attack" }, { K_PAD0_LEFTTRIGGER, "+zoom" }, { K_PAD0_A, "+moveup" }, { K_PAD0_B, "+movedown" },
    { K_PAD0_X, "weapnext" }, { K_PAD0_Y, "weapprev" }, { K_PAD0_LEFTSHOULDER, "+speed" },
    { K_PAD0_RIGHTSHOULDER, "+button2" }, { K_PAD0_BACK, "+scores" }, { K_PAD0_DPAD_UP, "+forward" },
    { K_PAD0_DPAD_DOWN, "+back" }, { K_PAD0_DPAD_LEFT, "+moveleft" }, { K_PAD0_DPAD_RIGHT, "+moveright" }, { 0, NULL }
};

static const padBind_t drcBinds[] = {
    { K_PAD0_RIGHTTRIGGER, "+attack" }, { K_PAD0_LEFTTRIGGER, "+zoom" }, { K_PAD0_A, "+moveup" }, { K_PAD0_B, "+movedown" },
    { K_PAD0_X, "weapprev" }, { K_PAD0_Y, "weapnext" }, { K_PAD0_LEFTSHOULDER, "+speed" },
    { K_PAD0_RIGHTSHOULDER, "+button2" }, { K_PAD0_BACK, "+scores" }, { K_PAD0_DPAD_UP, "weapnext" },
    { K_PAD0_DPAD_DOWN, "weapprev" }, { K_PAD0_DPAD_LEFT, "weapprev" }, { K_PAD0_DPAD_RIGHT, "weapnext" }, { 0, NULL }
};

static const padBind_t usbBinds[] = {
    { K_PAD0_A, "+moveup" }, { K_PAD0_B, "+movedown" }, { K_PAD0_X, "weapnext" }, { K_PAD0_Y, "weapprev" },
    { K_PAD0_LEFTSHOULDER, "+speed" }, { K_PAD0_RIGHTSHOULDER, "+button2" }, { K_PAD0_BACK, "+scores" },
    { K_PAD0_DPAD_UP, "+forward" }, { K_PAD0_DPAD_DOWN, "+back" }, { K_PAD0_DPAD_LEFT, "+moveleft" },
    { K_PAD0_DPAD_RIGHT, "+moveright" }, { K_PAD0_LEFTTRIGGER, "+zoom" }, { K_PAD0_RIGHTTRIGGER, "+attack" }, { 0, NULL }
};

static const struct { const char *name; const padBind_t *binds; } controllers[CTRL_COUNT] = {
    [CTRL_GC]      = { "gc",  gcBinds },
    [CTRL_WIIMOTE] = { "wm",  wiimoteBinds },
    [CTRL_CLASSIC] = { "cc",  classicBinds },
    [CTRL_DRC]     = { "drc", drcBinds },
    [CTRL_USB]     = { "usb", usbBinds },
};

cvar_t *ir_yawRange, *ir_pitchRange;
static cvar_t *ir_deadzone, *ir_sensitivity, *ir_maxDelta;

static padSlot_t s_slots[NUM_PADS];
static qboolean s_homePressed;
static qboolean s_ccFormatSent[NUM_PADS];
static qboolean s_keyboard, s_mouse;

static u32 MapButtons(const btnMap_t *map, int count, u32 native)
{
    u32 pad = 0;
    int i;

    for (i = 0; i < count; i++) {
        if (native & map[i].native)
            pad |= map[i].pad;
    }
    return pad;
}
#define MAP_BUTTONS(map, native)  MapButtons(map, ARRAY_LEN(map), native)

/* Ramps from zero at the edge of the dead zone. */
static float StickAxis(float value)
{
    float size = fabsf(value);

    if (size <= STICK_DEADZONE)
        return 0.0f;
    size = (size - STICK_DEADZONE) / (1.0f - STICK_DEADZONE);
    if (size > 1.0f)
        size = 1.0f;
    return value < 0.0f ? -size : size;
}

static void WiiuseStick(const struct joystick_t *js, float *x, float *y)
{
    float mag = js->mag > 1.0f ? 1.0f : js->mag;
    float angle = DEG2RAD(js->ang);

    if (!(mag > 0.0f))
        return;
    *x = sinf(angle) * mag;
    *y = -cosf(angle) * mag;
}

static const char *BindFile(int pad)
{
    const char *name = controllers[s_slots[pad].type].name;

    return pad ? va("wii_binds_%s%d.cfg", name, pad + 1) : va("wii_binds_%s.cfg", name);
}

static unsigned HashBinds(int pad)
{
    unsigned hash = 5381;
    const char *bind;
    int key;

    for (key = K_PAD0_A; key <= K_PAD0_TOUCHPAD; key++) {
        bind = Key_GetBinding(PAD_KEY(key, pad));
        while (bind && *bind)
            hash = hash * 33 + (byte)*bind++;
        hash = hash * 33 + 1;
    }
    return hash;
}

static void SaveBinds(int pad)
{
    padSlot_t *slot = &s_slots[pad];
    char name[MAX_QPATH];
    fileHandle_t f;
    int key;

    if (slot->type == CTRL_NONE || slot->bindsPending || slot->savedBinds == HashBinds(pad))
        return;
    Q_strncpyz(name, BindFile(pad), sizeof(name));
    f = FS_FOpenFileWrite_HomeConfig(name);
    if (!f) {
        Com_Printf("wii_input: could not write %s\n", name);
        return;
    }
    /* Empty binds too, so the keys of the other controller do not stay. */
    for (key = K_PAD0_A; key <= K_PAD0_TOUCHPAD; key++) {
        const char *bind = Key_GetBinding(PAD_KEY(key, pad));

        FS_Printf(f, "bind %s \"%s\"\n", Key_KeynumToString(PAD_KEY(key, pad)), bind ? bind : "");
    }
    FS_FCloseFile(f);
    slot->savedBinds = HashBinds(pad);
}

void Wii_Input_SaveBinds(void)
{
    int pad;

    for (pad = 0; pad < NUM_PADS; pad++)
        SaveBinds(pad);
}

/* The menus offer this number of gamepads. */
static void UpdatePadCount(void)
{
    int count = NUM_PADS;

    while (count && s_slots[count - 1].type == CTRL_NONE)
        count--;
    Cvar_Set("in_numGamepads", va("%d", count));
}

static void SetController(int pad, int type)
{
    padSlot_t *slot = &s_slots[pad];
    const padBind_t *bind;
    int key;

    if (slot->type == type)
        return;
    SaveBinds(pad);
    slot->type = type;
    slot->aimComboHeld = qfalse;
    slot->bindsPending = qtrue;

    if (FS_ReadFile(BindFile(pad), NULL) > 0) {
        Cbuf_ExecuteText(EXEC_APPEND, va("exec %s\n", BindFile(pad)));
    } else {
        for (key = K_PAD0_A; key <= K_PAD0_TOUCHPAD; key++)
            Key_SetBinding(PAD_KEY(key, pad), "");
        for (bind = stickBinds; bind->key; bind++)
            Key_SetBinding(PAD_KEY(bind->key, pad), bind->command);
        for (bind = controllers[type].binds; bind->key; bind++)
            Key_SetBinding(PAD_KEY(bind->key, pad), bind->command);
    }
    UpdatePadCount();
}

static qboolean MouseConnected(void)
{
    return s_mouse && MOUSE_IsConnected();
}

/* IR aim and a USB mouse never get aim assist. This is for the current local player. */
qboolean Wii_Input_AimAssistBlocked(void)
{
    int pad;

    for (pad = 0; pad < NUM_PADS; pad++) {
        if (s_slots[pad].type == CTRL_WIIMOTE && CL_DeviceIsLocal(1 + pad))
            return qtrue;
    }
    return MouseConnected() && CL_DeviceIsLocal(0);
}

/* The pointer position of the current local player, or qfalse without one. */
qboolean Wii_Input_PointerAim(float *x, float *y)
{
    int pad;

    for (pad = 0; pad < NUM_PADS; pad++) {
        if ((s_slots[pad].aimX || s_slots[pad].aimY) && CL_DeviceIsLocal(1 + pad)) {
            *x = s_slots[pad].aimX;
            *y = s_slots[pad].aimY;
            return qtrue;
        }
    }
    return qfalse;
}

/* Both triggers together turn aim assist on or off; they do nothing else until both are released. */
static void AimAssistCombo(padSlot_t *slot, padState_t *pad)
{
    static int lastMode = 1;
    const u32 combo = BIT(LEFTTRIGGER) | BIT(RIGHTTRIGGER);
    int mode;

    if (slot->aimComboHeld) {
        slot->aimComboHeld = (pad->buttons & combo) != 0;
    } else if ((pad->buttons & combo) == combo && slot->type != CTRL_WIIMOTE && !MouseConnected()) {
        mode = Cvar_VariableIntegerValue("cl_aimAssist");
        if (mode > 0)
            lastMode = mode;
        Cvar_SetValue("cl_aimAssist", mode > 0 ? 0 : lastMode);
        Com_Printf("%s AIM ASSIST\n", mode > 0 ? "DISABLED" : "ENABLED");
        slot->aimComboHeld = qtrue;
    }
    if (slot->aimComboHeld)
        pad->buttons &= ~combo;
}

/* A stick direction with a move or look command drives that axis; qfalse = send it as a key. */
static qboolean AnalogBind(int key, float amount, float *axes)
{
    const struct { const char *command; cvar_t *axis, *scale; int sign; } analog[] = {
        { "+forward", j_forward_axis, j_forward, 1 }, { "+back", j_forward_axis, j_forward, -1 },
        { "+moveright", j_side_axis, j_side, 1 }, { "+moveleft", j_side_axis, j_side, -1 },
        { "+lookdown", j_pitch_axis, j_pitch, 1 }, { "+lookup", j_pitch_axis, j_pitch, -1 },
        { "+left", j_yaw_axis, j_yaw, 1 }, { "+right", j_yaw_axis, j_yaw, -1 },
    };
    const char *bind = Key_GetBinding(key);
    int i;

    if (!bind)
        return qfalse;
    for (i = 0; i < ARRAY_LEN(analog); i++) {
        if (!Q_stricmp(bind, analog[i].command)) {
            axes[analog[i].axis->integer] += amount * analog[i].sign * (analog[i].scale->value < 0.0f ? -1 : 1);
            return qtrue;
        }
    }
    return qfalse;
}

static void SendPad(int num, padState_t *pad, qboolean inGame)
{
    const struct { float value; int negKey, posKey; } sticks[] = {
        { pad->leftX, K_PAD0_LEFTSTICK_LEFT, K_PAD0_LEFTSTICK_RIGHT },
        { pad->leftY, K_PAD0_LEFTSTICK_UP, K_PAD0_LEFTSTICK_DOWN },
        { pad->rightX, K_PAD0_RIGHTSTICK_LEFT, K_PAD0_RIGHTSTICK_RIGHT },
        { pad->rightY, K_PAD0_RIGHTSTICK_UP, K_PAD0_RIGHTSTICK_DOWN },
    };
    padSlot_t *slot = &s_slots[num];
    float axes[MAX_JOYSTICK_AXIS] = { 0 };
    u32 changed, bit;
    int i, value;

    if (inGame)
        AimAssistCombo(slot, pad);

    for (i = 0; i < ARRAY_LEN(sticks); i++) {
        float amount = StickAxis(sticks[i].value);
        int key = amount < 0.0f ? sticks[i].negKey : sticks[i].posKey;

        if (amount == 0.0f || (inGame && AnalogBind(PAD_KEY(key, num), fabsf(amount), axes)))
            continue;
        bit = 1u << (key - K_PAD0_A);
        if (fabsf(amount) > ((slot->keysDown & bit) ? STICK_KEY_RELEASE : STICK_KEY_LEVEL))
            pad->buttons |= bit;
    }

    changed = pad->buttons ^ slot->keysDown;
    for (i = 0; i < NUM_PAD_KEYS; i++) {
        if (changed & (1u << i))
            Com_QueueEvent(0, SE_KEY, PAD_KEY(K_PAD0_A + i, num), (pad->buttons >> i) & 1, 0, NULL);
    }
    slot->keysDown = pad->buttons;

    /* A held stick is sent every frame, because a map change clears the axes in the engine.
     * A stick at rest is sent once, so it does not stop another pad of the same player. */
    for (i = 0; i < MAX_JOYSTICK_AXIS; i++) {
        value = (int)(Com_Clamp(-1.0f, 1.0f, axes[i]) * 32767.0f);
        if (value || slot->axes[i])
            Com_QueueEvent(0, SE_JOYSTICK_AXIS, i + num * MAX_JOYSTICK_AXIS, value, 0, NULL);
        slot->axes[i] = value;
    }
}

static float ClampedStep(float delta, float deadzone, float scale, float limit)
{
    return fabsf(delta) < deadzone ? 0.0f : Com_Clamp(-limit, limit, delta * scale);
}

/* The pointer moves the aim directly, and turns the view while it is outside the dead zone. */
static void PointerAim(int pad, const struct ir_t *ir)
{
    padSlot_t *slot = &s_slots[pad];
    float dx, dy, steps;
    int mx, my, local = cl_local;

    if (!ir->valid && !ir->smooth_valid)
        return;
    dx = (ir->smooth_valid ? ir->sx : ir->x) - IR_CENTER_X;
    dy = (ir->smooth_valid ? ir->sy : ir->y) - IR_CENTER_Y;
    s_slots[pad].aimX = Com_Clamp(-1.0f, 1.0f, dx / IR_CENTER_X);
    s_slots[pad].aimY = Com_Clamp(-1.0f, 1.0f, dy / IR_CENTER_Y);

    /* A mouse event always goes to the player of the mouse, so this adds the turn directly. */
    steps = MIN(cls.frametime, 100) * 0.001f * IR_STEPS_PER_SEC;
    slot->turnX += steps * ClampedStep(dx, ir_deadzone->value, ir_sensitivity->value, ir_maxDelta->value);
    slot->turnY += steps * ClampedStep(dy, ir_deadzone->value, ir_sensitivity->value, ir_maxDelta->value);
    mx = (int)slot->turnX;
    my = (int)slot->turnY;
    slot->turnX -= mx;
    slot->turnY -= my;
    CL_SetDevice(1 + pad);
    if (!cl_deviceIdle) {
        cl.mouseDx[cl.mouseIndex] += mx;
        cl.mouseDy[cl.mouseIndex] += my;
    }
    CL_SetLocal(local);
}

static int FindSlot(int source, qboolean join);

static u32 TriggerButtons(int source, int left, int right)
{
    int pad = FindSlot(source, qfalse);
    u32 held = pad < 0 ? 0 : s_slots[pad].keysDown, buttons = 0;

    if (left > ((held & BIT(LEFTTRIGGER)) ? TRIGGER_RELEASE : TRIGGER_THRESHOLD))
        buttons |= BIT(LEFTTRIGGER);
    if (right > ((held & BIT(RIGHTTRIGGER)) ? TRIGGER_RELEASE : TRIGGER_THRESHOLD))
        buttons |= BIT(RIGHTTRIGGER);
    return buttons;
}

static int ReadGC(int chan, u32 connected, padState_t *pad)
{
    if (!(connected & (1u << chan)))
        return CTRL_NONE;
    pad->buttons = MAP_BUTTONS(gcMap, PAD_ButtonsHeld(chan));
    pad->buttons |= TriggerButtons(SRC_GC + chan, PAD_TriggerL(chan), PAD_TriggerR(chan));
    pad->leftX = PAD_StickX(chan) / GC_STICK_RANGE;
    pad->leftY = -PAD_StickY(chan) / GC_STICK_RANGE;
    pad->rightX = PAD_SubStickX(chan) / GC_CSTICK_RANGE;
    pad->rightY = -PAD_SubStickY(chan) / GC_CSTICK_RANGE;
    return CTRL_GC;
}

static int ReadUSB(padState_t *pad)
{
    s16 lx, ly, rx, ry;
    u8 lt, rt;

    if (!USBHID_Active())
        return CTRL_NONE;
    USBHID_GetAxes(&lx, &ly, &rx, &ry, &lt, &rt);
    pad->buttons = MAP_BUTTONS(usbMap, USBHID_GetButtonMask());
    pad->buttons |= TriggerButtons(SRC_USB, lt, rt);
    /* USBHID_GetAxes() already gives up as negative. */
    pad->leftX = lx / 32767.0f;
    pad->leftY = ly / 32767.0f;
    pad->rightX = rx / 32767.0f;
    pad->rightY = ry / 32767.0f;
    return CTRL_USB;
}

static int ReadDRC(padState_t *pad)
{
    const struct WiiDRCData *drc;

    if (!WiiDRC_Inited() || !WiiDRC_Connected())
        return CTRL_NONE;
    WiiDRC_ScanPads();
    drc = WiiDRC_Data();
    if ((drc->button & WIIDRC_BUTTON_HOME) || WiiDRC_ShutdownRequested())
        s_homePressed = qtrue;
    pad->buttons = MAP_BUTTONS(drcMap, drc->button);
    pad->leftX = drc->xAxisL / DRC_STICK_RANGE;
    pad->leftY = -drc->yAxisL / DRC_STICK_RANGE;
    pad->rightX = drc->xAxisR / DRC_STICK_RANGE;
    pad->rightY = -drc->yAxisR / DRC_STICK_RANGE;
    return CTRL_DRC;
}

static int ReadWiimote(int chan, padState_t *pad, const struct ir_t **ir)
{
    const WPADData *data;
    u32 expansion = WPAD_EXP_NONE;

    /* WPAD_Data() keeps old data after a disconnect; only WPAD_Probe() reports it. */
    if (WPAD_Probe(chan, &expansion) != WPAD_ERR_NONE)
        return CTRL_NONE;
    data = WPAD_Data(chan);
    if (!data || data->err != WPAD_ERR_NONE)
        return CTRL_NONE;
    if (data->btns_h & WPAD_BUTTON_HOME)
        s_homePressed = qtrue;

    if (expansion == WPAD_EXP_CLASSIC) {
        /* The Classic handshake races the format request, so it is sent again on detection. */
        if (!s_ccFormatSent[chan]) {
            s_ccFormatSent[chan] = qtrue;
            WPAD_SetDataFormat(chan, WPAD_FMT_BTNS_ACC_IR);
        }
        if (data->btns_h & WPAD_CLASSIC_BUTTON_HOME)
            s_homePressed = qtrue;
        pad->buttons = MAP_BUTTONS(classicMap, data->btns_h);
        WiiuseStick(&data->exp.classic.ljs, &pad->leftX, &pad->leftY);
        WiiuseStick(&data->exp.classic.rjs, &pad->rightX, &pad->rightY);
        return CTRL_CLASSIC;
    }

    s_ccFormatSent[chan] = qfalse;
    pad->buttons = MAP_BUTTONS(wiimoteMap, data->btns_h);
    if (expansion == WPAD_EXP_NUNCHUK)
        WiiuseStick(&data->exp.nunchuk.js, &pad->leftX, &pad->leftY);
    *ir = &data->ir;
    return CTRL_WIIMOTE;
}

/* The slot of a controller. A new controller gets the first free slot when a button is pressed. */
static int FindSlot(int source, qboolean join)
{
    int pad;

    for (pad = 0; pad < NUM_PADS; pad++) {
        if (s_slots[pad].type != CTRL_NONE && s_slots[pad].source == source)
            return pad;
    }
    for (pad = 0; join && pad < NUM_PADS; pad++) {
        if (s_slots[pad].type == CTRL_NONE) {
            s_slots[pad].source = source;
            return pad;
        }
    }
    return -1;
}

static void UpdateSource(int source, u32 gcConnected, qboolean inGame)
{
    padState_t state = { 0 };
    const struct ir_t *ir = NULL;
    int type, pad;

    if (source == SRC_USB)
        type = ReadUSB(&state);
    else if (source == SRC_DRC)
        type = ReadDRC(&state);
    else if (source < SRC_GC)
        type = ReadWiimote(source - SRC_WIIMOTE, &state, &ir);
    else
        type = ReadGC(source - SRC_GC, gcConnected, &state);

    pad = FindSlot(source, type != CTRL_NONE && state.buttons);
    if (pad < 0)
        return;
    /* A lost expansion also reads as another type for a moment. */
    if (s_slots[pad].type != CTRL_NONE && type != s_slots[pad].type && ++s_slots[pad].missing <= HOLD_FRAMES)
        return;
    if (type != CTRL_NONE) {
        s_slots[pad].missing = 0;
        SetController(pad, type);
        if (ir && inGame)
            PointerAim(pad, ir);
    }
    SendPad(pad, &state, inGame);

    if (type == CTRL_NONE && s_slots[pad].missing > DISCONNECT_FRAMES) {
        SaveBinds(pad);
        Com_Memset(&s_slots[pad], 0, sizeof(s_slots[pad]));
        UpdatePadCount();
    }
}

static int KB_SymToQ3Key(u16 sym)
{
    if (sym >= KS_space && sym <= KS_asciitilde) {
        int ch = (int)sym;
        if (ch >= 'A' && ch <= 'Z')
            ch = ch - 'A' + 'a';
        return ch;
    }

    switch (sym) {
    case KS_BackSpace:  return K_BACKSPACE;
    case KS_Tab:        return K_TAB;
    case KS_Return:     return K_ENTER;
    case KS_Escape:     return K_ESCAPE;
    case KS_Delete:     return K_DEL;

    /* Arrow / navigation */
    case KS_Up:         return K_UPARROW;
    case KS_Down:       return K_DOWNARROW;
    case KS_Left:       return K_LEFTARROW;
    case KS_Right:      return K_RIGHTARROW;
    case KS_Home:       return K_HOME;
    case KS_End:        return K_END;
    case KS_Prior:      return K_PGUP;
    case KS_Next:       return K_PGDN;
    case KS_Insert:     return K_INS;
    case KS_Pause:      return K_PAUSE;

    /* Modifiers */
    case KS_Shift_L:
    case KS_Shift_R:    return K_SHIFT;
    case KS_Control_L:
    case KS_Control_R:  return K_CTRL;
    case KS_Alt_L:
    case KS_Alt_R:      return K_ALT;
    case KS_Caps_Lock:  return K_CAPSLOCK;

    /* Function keys */
    case KS_f1:  case KS_F1:  return K_F1;
    case KS_f2:  case KS_F2:  return K_F2;
    case KS_f3:  case KS_F3:  return K_F3;
    case KS_f4:  case KS_F4:  return K_F4;
    case KS_f5:  case KS_F5:  return K_F5;
    case KS_f6:  case KS_F6:  return K_F6;
    case KS_f7:  case KS_F7:  return K_F7;
    case KS_f8:  case KS_F8:  return K_F8;
    case KS_f9:  case KS_F9:  return K_F9;
    case KS_f10: case KS_F10: return K_F10;
    case KS_f11: case KS_F11: return K_F11;
    case KS_f12: case KS_F12: return K_F12;

    /* Keypad */
    case KS_KP_Enter:    return K_KP_ENTER;
    case KS_KP_Add:      return K_KP_PLUS;
    case KS_KP_Subtract: return K_KP_MINUS;
    case KS_KP_Multiply: return K_KP_STAR;
    case KS_KP_Divide:   return K_KP_SLASH;
    case KS_KP_Equal:    return K_KP_EQUALS;
    case KS_KP_Delete:   return K_KP_DEL;
    case KS_KP_Insert:   return K_KP_INS;
    case KS_KP_Home:     return K_KP_HOME;
    case KS_KP_End:      return K_KP_END;
    case KS_KP_Up:       return K_KP_UPARROW;
    case KS_KP_Down:     return K_KP_DOWNARROW;
    case KS_KP_Left:     return K_KP_LEFTARROW;
    case KS_KP_Right:    return K_KP_RIGHTARROW;
    case KS_KP_Prior:    return K_KP_PGUP;
    case KS_KP_Next:     return K_KP_PGDN;
    case KS_KP_Begin:    return K_KP_5;
    case KS_Num_Lock:    return K_KP_NUMLOCK;
    case KS_KP_0:        return K_KP_INS;
    case KS_KP_1:        return K_KP_END;
    case KS_KP_2:        return K_KP_DOWNARROW;
    case KS_KP_3:        return K_KP_PGDN;
    case KS_KP_4:        return K_KP_LEFTARROW;
    case KS_KP_5:        return K_KP_5;
    case KS_KP_6:        return K_KP_RIGHTARROW;
    case KS_KP_7:        return K_KP_HOME;
    case KS_KP_8:        return K_KP_UPARROW;
    case KS_KP_9:        return K_KP_PGUP;
    case KS_KP_Decimal:  return K_KP_DEL;

    default: return 0;
    }
}

static void USB_Keyboard_Frame(void)
{
    keyboard_event evt;
    int max_events = 32;

    while (max_events-- > 0 && KEYBOARD_GetEvent(&evt) > 0) {
        if (evt.type == KEYBOARD_PRESSED || evt.type == KEYBOARD_RELEASED) {
            qboolean down = (evt.type == KEYBOARD_PRESSED) ? qtrue : qfalse;

            /* Grave/tilde is the standard console key, but it doesn't exist on
             * every layout (e.g. Italian keyboards), so F1 is also a toggle. */
            if (down && (evt.symbol == KS_grave || evt.symbol == KS_asciitilde ||
                         evt.symbol == KS_f1 || evt.symbol == KS_F1)) {
                Com_QueueEvent(0, SE_KEY, K_CONSOLE, qtrue, 0, NULL);
                Com_QueueEvent(0, SE_KEY, K_CONSOLE, qfalse, 0, NULL);
                continue;
            }

            int q3key = KB_SymToQ3Key(evt.symbol);
            if (q3key == 0)
                continue;

            Com_QueueEvent(0, SE_KEY, q3key, down, 0, NULL);

            /* On key press, also send SE_CHAR for text input */
            if (down) {
                if (q3key == K_BACKSPACE) {
                    Com_QueueEvent(0, SE_CHAR, 8, 0, 0, NULL); /* Ctrl-H */
                } else if (evt.symbol >= KS_space && evt.symbol <= KS_asciitilde) {
                    /* Send the original symbol (preserving case/shift) */
                    Com_QueueEvent(0, SE_CHAR, (int)evt.symbol, 0, 0, NULL);
                } else if (q3key == K_ENTER || q3key == K_KP_ENTER) {
                    Com_QueueEvent(0, SE_CHAR, '\r', 0, 0, NULL);
                } else if (q3key == K_TAB) {
                    Com_QueueEvent(0, SE_CHAR, '\t', 0, 0, NULL);
                }
            }
        }
    }
}

static u8 s_mouse_old_buttons = 0;

static void USB_Mouse_Frame(void)
{
    mouse_event evt;
    int dx = 0, dy = 0;
    u8 cur_buttons = s_mouse_old_buttons;
    int max_events = 64;

    while (max_events-- > 0 && MOUSE_GetEvent(&evt) > 0) {
        dx += evt.rx;
        dy += evt.ry;
        cur_buttons = evt.button;

        if (evt.rz > 0)
            for (int i = 0; i < evt.rz; i++) {
                Com_QueueEvent(0, SE_KEY, K_MWHEELUP, qtrue, 0, NULL);
                Com_QueueEvent(0, SE_KEY, K_MWHEELUP, qfalse, 0, NULL);
            }
        else if (evt.rz < 0)
            for (int i = 0; i < -evt.rz; i++) {
                Com_QueueEvent(0, SE_KEY, K_MWHEELDOWN, qtrue, 0, NULL);
                Com_QueueEvent(0, SE_KEY, K_MWHEELDOWN, qfalse, 0, NULL);
            }
    }

    /* Movement */
    if (dx != 0 || dy != 0)
        Com_QueueEvent(0, SE_MOUSE, dx, dy, 0, NULL);

    /* Buttons: bit 0 = left, bit 1 = right, bit 2 = middle */
    static const int mouse_keys[] = { K_MOUSE1, K_MOUSE2, K_MOUSE3 };
    int i;
    for (i = 0; i < 3; i++) {
        qboolean was = (s_mouse_old_buttons & (1 << i)) ? qtrue : qfalse;
        qboolean now = (cur_buttons & (1 << i)) ? qtrue : qfalse;
        if (was != now)
            Com_QueueEvent(0, SE_KEY, mouse_keys[i], now, 0, NULL);
    }
    s_mouse_old_buttons = cur_buttons;
}

void Wii_Input_Init(void)
{
    int chan;

    PAD_Init();
    WPAD_Init();
    for (chan = 0; chan < NUM_PADS; chan++) {
        WPAD_SetDataFormat(chan, WPAD_FMT_BTNS_ACC_IR);
        WPAD_SetVRes(chan, 640, 480);
    }
    WPAD_SetIdleTimeout(300);
    /* Does nothing on a real Wii: the GamePad exists only on vWii. */
    WiiDRC_Init();

    s_keyboard = KEYBOARD_Init(NULL) >= 0;
    s_mouse = MOUSE_Init() >= 0;
}

/* Call after Wii_Net_Init(): the raw USB stack hangs the console when it starts earlier. */
void Wii_Input_USBHIDInit(void)
{
    USBHID_Init();
}

static void RegisterCvars(void)
{
    if (ir_deadzone)
        return;
    Cvar_Get("in_numGamepads", "0", CVAR_ROM);
    ir_yawRange    = Cvar_Get("wii_ir_yawrange",    "50",   CVAR_ARCHIVE);
    ir_pitchRange  = Cvar_Get("wii_ir_pitchrange",  "30",   CVAR_ARCHIVE);
    ir_sensitivity = Cvar_Get("wii_ir_sensitivity", "0.30", CVAR_ARCHIVE);
    ir_maxDelta    = Cvar_Get("wii_ir_maxdelta",    "50",   CVAR_ARCHIVE);
    ir_deadzone    = Cvar_Get("wii_ir_deadzone",    "40",   CVAR_ARCHIVE);
}

void Wii_Input_Frame(void)
{
    qboolean inGame = Key_GetCatcher() == 0;
    u32 gcConnected;
    int i;

    RegisterCvars();
    s_homePressed = qfalse;
    for (i = 0; i < NUM_PADS; i++) {
        s_slots[i].aimX = s_slots[i].aimY = 0.0f;
        if (s_slots[i].bindsPending) {
            s_slots[i].bindsPending = qfalse;
            s_slots[i].savedBinds = HashBinds(i);
        }
    }

    USBHID_Poll();
    WPAD_ScanPads();
    gcConnected = PAD_ScanPads();
    for (i = 0; i < NUM_SOURCES; i++)
        UpdateSource(i, gcConnected, inGame);

    if (s_keyboard)
        USB_Keyboard_Frame();
    if (s_mouse)
        USB_Mouse_Frame();
}

qboolean Wii_Input_HomePressed(void)
{
    return s_homePressed;
}

void Wii_Input_Shutdown(void)
{
    USBHID_Shutdown();
}
