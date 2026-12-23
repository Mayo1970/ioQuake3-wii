// SELECT DEVICE menu of the console: each controller icon moves to the part of a player and locks in.
#include "ui_local.h"

typedef struct {
    int shader;
    int x;
    int y;
    int startX;
    int endX;
    int startY;
    int endY;
    int startTime;
    int port;
    int slot;
    int locked;
} device_t;

static void Device_Init(int arg);
static void Device_Draw(void);
static int Device_Key(int local, int key);

static int numSlots;
static int numDevices;
static device_t devices[4];
static int readyTime;

static shaderinfo_t deviceShaders[] = {
    { &g_8c525c84, "ui/device_outline" },
    { &g_8c525c88, "ui/device_texture" },
    { &g_8c525c8c, "ui/device_joy" },
    { &g_8c525c90, "ui/device_key" },
    { &g_8c525c94, "ui/device_mouse" },
    { &g_8c525c9c, "ui/device_panther" },
    { &g_8c525c18[0], "ui/player_num01" },
    { &g_8c525c18[1], "ui/player_num02" },
    { &g_8c525c18[2], "ui/player_num03" },
    { &g_8c525c18[3], "ui/player_num04" },
    { &g_8c525c38, "ui/button_a" },
    { &g_8c525c3c, "ui/button_b" },
    { &g_8c525c98, "dreamcastlogo" },
    { NULL, NULL }
};

static menu_t deviceMenu = { 1, 0, NULL, Device_Init, Device_Draw, Device_Key };

static int Device_Move(device_t *dev, int dir)
{
    int index;
    int slot;
    int oldSlot;
    int i;
    int j;
    int count;
    int shader;
    int y;
    int x;

    index = dev - devices;
    oldSlot = dev->slot;

    if (dir) {
        slot = dev->slot;
        if (slot == -1) {
            switch (index) {
            case 0:
                if (dir == 3 || dir == 1) {
                    slot = 0;
                } else if (dir == 4) {
                    slot = 1;
                } else if (dir == 2) {
                    slot = 2;
                }
                break;
            case 1:
                if (dir == 4 || dir == 1) {
                    slot = 1;
                } else if (dir == 3) {
                    slot = 0;
                } else if (dir == 2) {
                    slot = 3;
                }
                break;
            case 2:
                if (dir == 3 || dir == 2) {
                    slot = 2;
                } else if (dir == 4) {
                    slot = 3;
                } else if (dir == 1) {
                    slot = 0;
                }
                break;
            case 3:
                if (dir == 4 || dir == 2) {
                    slot = 3;
                } else if (dir == 3) {
                    slot = 2;
                } else if (dir == 1) {
                    slot = 1;
                }
                break;
            }
        } else {
            if (dir == 3) {
                if (!(slot & 1)) {
                    return 0;
                }
                slot &= ~1;
            } else if (dir == 4) {
                if (slot & 1) {
                    return 0;
                }
                slot |= 1;
            }
            if (dir == 1) {
                if (!(slot & 2)) {
                    return 0;
                }
                slot &= ~2;
            } else if (dir == 2) {
                if (slot & 2) {
                    return 0;
                }
                slot |= 2;
            }
        }

        for (i = 0; i < 2; i++) {
            if (slot > numSlots - 1 || g_8c51ecfc[slot]) {
                goto next;
            }
            shader = 0;
            count = 0;
            for (j = 0; j < numDevices; j++) {
                if (devices[j].slot == slot) {
                    shader = devices[j].shader;
                    count++;
                }
            }
            if (count < 2 && shader != dev->shader) {
                break;
            }
next:
            if (dir == 4 || dir == 3) {
                slot ^= 2;
            } else {
                slot ^= 1;
            }
        }
        if (i >= 2) {
            slot = -1;
        }
        dev->slot = slot;
    } else {
        dev->locked = 0;
        dev->slot = -1;
    }

    switch (dev->slot) {
    case -1:
        switch (index) {
        case 0:
            x = 277;
            y = 181;
            break;
        case 1:
            x = 362;
            y = 181;
            break;
        case 2:
            x = 277;
            y = 298;
            break;
        case 3:
            x = 362;
            y = 298;
            break;
        }
        break;
    case 0:
        x = 167;
        y = 120;
        break;
    case 1:
        x = 472;
        y = 120;
        break;
    case 2:
        x = 167;
        y = 360;
        break;
    case 3:
        x = 472;
        y = 360;
        break;
    }

    dev->startTime = uis.realtime;
    dev->endX = x;
    dev->endY = y;
    dev->startX = dev->x;
    dev->startY = dev->y;

    if (dev->slot != oldSlot) {
        return g_8c525c74;
    }
    return 0;
}

static int Device_Select(device_t *dev)
{
    int slot;
    int i;

    slot = dev->slot;
    if (slot < 0) {
        return g_8c525c7c;
    }
    if (g_8c51ecfc[slot]) {
        return 0;
    }
    for (i = 0, dev = devices; i < numDevices; i++, dev++) {
        if (dev->slot == slot) {
            dev->locked = 1;
        }
    }
    g_8c51ecfc[slot] = 1;
    return g_8c525c74;
}

static int Device_Unselect(device_t *dev)
{
    int slot;
    int i;

    slot = dev->slot;
    if (slot < 0) {
        return g_8c525c7c;
    }
    for (i = 0, dev = devices; i < numDevices; i++, dev++) {
        if (dev->slot == slot) {
            Device_Move(dev, 0);
        }
    }
    g_8c51ecfc[slot] = 0;
    return g_8c525c74;
}

static void Device_DrawPort(int port)
{
    int i;
    int found;
    int color;

    found = 0;
    for (i = 0; i < numDevices; i++) {
        if (devices[i].slot == port) {
            found = 1;
            break;
        }
    }

    if (port > numSlots - 1) {
        color = 0x20202000;
    } else {
        color = g_8c109b20[port][found];
    }

    switch (port) {
    case 0:
        fn_8c07c7ec(32, 33, 271, 174, 0, 0, 1, 1, color | 128, g_8c525c88);
        fn_8c07c7ec(32, 33, 271, 174, 0, 0, 1, 1, color | 255, g_8c525c84);
        fn_8c0af2bc(122, 75, 90, 90, color | 160, g_8c525c18[0]);
        if (found) {
            if (!g_8c51ecfc[0]) {
                fn_8c0af2bc(116, 42, 103, 34, -1, g_8c525c38);
            }
            fn_8c0af2bc(116, 164, 103, 34, -1, g_8c525c3c);
        }
        break;
    case 1:
        fn_8c07c7ec(337, 33, 271, 174, 1, 0, 0, 1, color | 128, g_8c525c88);
        fn_8c07c7ec(337, 33, 271, 174, 1, 0, 0, 1, color | 255, g_8c525c84);
        fn_8c0af2bc(427, 75, 90, 90, color | 160, g_8c525c18[1]);
        if (found) {
            if (!g_8c51ecfc[1]) {
                fn_8c0af2bc(421, 42, 103, 34, -1, g_8c525c38);
            }
            fn_8c0af2bc(421, 164, 103, 34, -1, g_8c525c3c);
        }
        break;
    case 2:
        fn_8c07c7ec(32, 273, 271, 174, 0, 1, 1, 0, color | 128, g_8c525c88);
        fn_8c07c7ec(32, 273, 271, 174, 0, 1, 1, 0, color | 255, g_8c525c84);
        fn_8c0af2bc(122, 315, 90, 90, color | 160, g_8c525c18[2]);
        if (found) {
            if (!g_8c51ecfc[2]) {
                fn_8c0af2bc(116, 282, 103, 34, -1, g_8c525c38);
            }
            fn_8c0af2bc(116, 404, 103, 34, -1, g_8c525c3c);
        }
        break;
    case 3:
        fn_8c07c7ec(337, 273, 271, 174, 1, 1, 0, 0, color | 128, g_8c525c88);
        fn_8c07c7ec(337, 273, 271, 174, 1, 1, 0, 0, color | 255, g_8c525c84);
        fn_8c0af2bc(427, 315, 90, 90, color | 160, g_8c525c18[3]);
        if (found) {
            if (!g_8c51ecfc[3]) {
                fn_8c0af2bc(421, 282, 103, 34, -1, g_8c525c38);
            }
            fn_8c0af2bc(421, 404, 103, 34, -1, g_8c525c3c);
        }
        break;
    }
}

static void Device_Update(void)
{
    int i;
    int count;
    int type;
    int pos;
    int color;
    float frac;
    device_t *dev;

    count = 0;
    for (i = 0; i < 4; i++) {
        type = DC_DeviceType(i);
        switch (type) {
        case 2:
            type = g_8c525c90;
            break;
        case 1:
            type = g_8c525c8c;
            break;
        case 3:
            type = g_8c525c94;
            break;
        case 4:
            type = g_8c525c9c;
            break;
        default:
            continue;
        }
        devices[count].shader = type;
        devices[count].port = i;
        count++;
    }

    if (numDevices != count) {
        if (numDevices >= 0) {
            fn_8c0ae612(g_8c525c74);
        }
        numDevices = count;
        numSlots = count;
        readyTime = 0;
        for (i = 0; i < count; i++) {
            Device_Move(&devices[i], 0);
            devices[i].startTime = 1;
        }
        for (i = 0; i < 4; i++) {
            g_8c51ecfc[i] = 0;
        }
        DC_ResetDevices(-1, qfalse);
        for (i = 0; i < count; i++) {
            DC_SetDevicePlayer(devices[i].port, i, qfalse);
        }
    }

    dev = devices;
    for (i = 0; i < numDevices; i++, dev++) {
        if (dev->startTime) {
            frac = (uis.realtime - dev->startTime) * 0.005f;
            if (frac > 1 || dev->locked) {
                frac = 1;
                dev->startTime = 0;
            }
            dev->x = dev->startX + frac * (dev->endX - dev->startX);
            dev->y = dev->startY + frac * (dev->endY - dev->startY);
        }

        pos = -1;
        if (dev->x < 256) {
            if (dev->y < 176) {
                pos = 0;
            } else if (dev->y > 304) {
                pos = 2;
            }
        } else if (dev->x > 384) {
            if (dev->y < 176) {
                pos = 1;
            } else if (dev->y > 304) {
                pos = 3;
            }
        }

        if (pos == -1 || dev->slot == -1) {
            color = 0xc0c0c0ff;
        } else {
            color = g_8c109b20[pos][1] | 255;
        }
        if (!dev->locked) {
            color = fn_8c0aed34(0.5 + 0.5 * sin(uis.realtime * (1.0f / 75)), 0x808080ff, color);
        }
        fn_8c0af296(dev->x - 32, dev->y - 32, 64, 64, color, dev->shader);
    }
}

static void Device_DrawReady(void)
{
    int port;
    int i;
    int ready;
    int color;
    int style;
    int x;
    int y;

    ready = 0;
    for (port = 0; port < 4; port++) {
        for (i = 0; i < numDevices; i++) {
            if (devices[i].slot != port) {
                continue;
            }
            if (g_8c51ecfc[port]) {
                if (ready >= 0) {
                    ready++;
                }
                color = 0xffffffa0;
                style = 8;
            } else {
                color = 0xffffff60;
                ready = -1;
                style = 24;
            }
            switch (port) {
            case 0:
                x = 167;
                y = 102;
                break;
            case 1:
                x = 472;
                y = 102;
                break;
            case 2:
                x = 167;
                y = 342;
                break;
            case 3:
                x = 472;
                y = 342;
                break;
            }
            fn_8c0aef24(x, y, &g_8c10d348, color, style, "READY");
            break;
        }
    }

    if (ready > 0 && !readyTime) {
        readyTime = uis.realtime + 500;
        DC_ResetDevices(-1, qtrue);
        for (i = 0; i < numDevices; i++) {
            DC_SetDevicePlayer(devices[i].port, devices[i].slot, qtrue);
        }
    }
}

static int Device_Key(int local, int key)
{
    device_t *dev;
    int sound;
    int i;

    if (readyTime || local >= numDevices) {
        return 0;
    }

    dev = &devices[local];
    sound = 0;

    switch (key) {
    case 208:
    case 200:
    case 183:
    case 166:
    case 131:
    case 212:
        if (!dev->locked) {
            sound = Device_Move(dev, 1);
        }
        break;
    case 209:
    case 201:
    case 184:
    case 172:
    case 132:
    case 213:
        if (!dev->locked) {
            sound = Device_Move(dev, 2);
        }
        break;
    case 210:
    case 202:
    case 185:
    case 168:
    case 133:
        if (!dev->locked) {
            sound = Device_Move(dev, 3);
        }
        break;
    case 211:
    case 203:
    case 186:
    case 170:
    case 134:
        if (!dev->locked) {
            sound = Device_Move(dev, 4);
        }
        break;
    case 191:
    case 97:
    case 65:
    case 174:
    case 13:
    case 205:
        sound = Device_Select(dev);
        break;
    case 192:
    case 98:
    case 66:
    case 127:
    case 27:
    case 207:
        sound = Device_Unselect(dev);
        for (i = 0, dev = devices; i < numDevices; i++, dev++) {
            if (dev->startTime || dev->slot >= 0) {
                break;
            }
        }
        if (i >= numDevices) {
            DC_ResetDevices(0, qtrue);
            fn_8c0ae69c(0, -1);
            sound = 0;
        }
        break;
    }
    return sound;
}

static void Device_Draw(void)
{
    int i;
    char *title;

    fn_8c0b637c();
    if (g_8c525c98) {
        fn_8c0af296(246, 166, 148, 148, -1, g_8c525c98);
    }
    title = "SELECT DEVICE";
    fn_8c0aef24(320, 216, &g_8c10d438, 0xc05900ff, 8, title);
    fn_8c0aef24(320, 216, &g_8c10d410, 255, 8, title);

    for (i = 0; i < 4; i++) {
        Device_DrawPort(i);
    }
    Device_Update();
    Device_DrawReady();

    if (readyTime && readyTime < uis.realtime) {
        fn_8c0a3fe4();
    }
}

static void Device_Init(int arg)
{
    int i;

    numDevices = -1;
    memset(devices, 0, sizeof(devices));
    for (i = 0; i < 4; i++) {
        g_8c51ecfc[i] = 0;
    }
}

void fn_8c09ce2a(void)
{
    fn_8c0ae940(deviceShaders);
    fn_8c0ae7a0(&deviceMenu, 0);
}
