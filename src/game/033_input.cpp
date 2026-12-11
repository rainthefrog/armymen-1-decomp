#include <windows.h>
#include <math.h>
#include <dinput.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/033_input.h"

/* 0x41f320 */
uint32_t ReturnConst_0_41f320(void)
{
    AM_TRACE(0x41f320);
    return 0;
}

/* 0x41f330 */
void Cursor_WarpToSavedPos(void)
{
    AM_TRACE(0x41f330);
    if (g_diMouse != NULL && g_4fe48c != 0) {
        IDirectInputDevice_Unacquire(g_diMouse);
        g_4fe48c = 0;
        HWND hWnd = (HWND)((struct ObjUntyped *)((int32_t)g_main_wnd))->CMainFrame_GetWindowHandle();
        imp_ClientToScreen(hWnd, g_4fe3e8_pt);
        imp_SetCursorPos(g_4fe3e8_x, g_4fe3ec_y);
    }
}

/* 0x41f380 */
uint32_t AM_FASTCALL ProcessMouseInput_41f380(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41f380);

    if (g_4fe448 == 0 && g_4b8a88 == 0) {
        return 0;
    }

    uint32_t pend_x = g_4fe490;
    uint32_t pend_y = g_4fe494;
    int32_t x = (int32_t)(g_4fe3e8_x + ((uint32_t)arg_1 + pend_x) * 2);
    int32_t y = (int32_t)(g_4fe3ec_y + ((uint32_t)arg_2 + pend_y) * 2);
    g_4fe490 = 0;
    g_4fe494 = 0;

    g_4fe3e8_x = x;
    g_4fe3ec_y = y;

    if (g_obj_4b41e4->fullscreen == 0 && y < 5) {
        ((struct ObjUntyped *)(0))->SetSubState_420610();
        ((struct ObjUntyped *)(1))->Cursor_SetVisible();
        return 0;
    }

    if (x < 4) {
        x = 4;
        g_4fe3e8_x = x;
    } else if (x > (int32_t)(g_main_wnd->window_width - 5)) {
        x = (int32_t)(g_main_wnd->window_width - 5);
        g_4fe3e8_x = x;
    }

    if (y < 4) {
        y = 4;
        g_4fe3ec_y = y;
    } else if (y > 0x1db) {
        y = 0x1db;
        g_4fe3ec_y = y;
    }

    g_4fe44c = (x == 4);
    g_4fe450 = (x == (int32_t)(g_main_wnd->window_width - 5));
    g_4fe454 = (y == 4);
    g_4fe458 = (y == 0x1db);

    return 0;
}

/* 0x41f480 */
uint32_t Input_UpdateMousePos(void)
{
    AM_TRACE(0x41f480);

    if (g_diMouse == NULL) {
        return 0;
    }

    imp_GetCursorPos(g_4fe3e8_pt);
    BOOL converted = imp_ScreenToClient(g_main_wnd->hwnd, g_4fe3e8_pt);

    if (g_obj_4b41e4->fullscreen == 0 && g_4fe3ec_y < 5) {
        return (uint32_t)converted;
    }

    HRESULT acquired = IDirectInputDevice_Acquire(g_diMouse);
    if (acquired == 0) {
        g_4fe48c = 1;
    }
    return (uint32_t)acquired;
}

/* 0x41f4e0 */
uint32_t ObjUntyped::Input_ReadMouse(void)
{
    int32_t post_messages = (int32_t)this;
    AM_TRACE(0x41f4e0);
    DWORD count = 1;
    HWND hwnd = g_main_wnd->hwnd;
    struct DIDEVICEOBJECTDATA_DX3 { DWORD dwOfs; DWORD dwData; DWORD dwSequence; DWORD uPad; } event;
    BOOL (WINAPI *post_message)(HWND, UINT, WPARAM, LPARAM);

    if (g_4fe48c == 0) {
        Input_UpdateMousePos();
    }

    post_message = imp_PostMessageA;
    for (;;) {
        HRESULT hr = IDirectInputDevice_GetDeviceData(g_diMouse, sizeof(event),
                                              (LPDIDEVICEOBJECTDATA)&event, &count, 0);
        if (hr == DIERR_INPUTLOST) {
            g_4fe48c = 0;
            Input_UpdateMousePos();
            hr = IDirectInputDevice_GetDeviceData(g_diMouse, sizeof(event),
                                                  (LPDIDEVICEOBJECTDATA)&event, &count, 0);
            if (hr == DIERR_INPUTLOST) {
                g_4fe48c = 0;
                return (uint32_t)hr;
            }
        }
        if (hr < 0 || count == 0) {
            return (uint32_t)hr;
        }
        switch (event.dwOfs) {
        case DIMOFS_X:
            g_mouse_dx += event.dwData;
            ProcessMouseInput_41f380((int32_t)event.dwData, 0);
            if (post_messages != 0) {
                post_message(hwnd, WM_MOUSEMOVE, 0, (LPARAM)((g_mouseY << 16) | g_mouseX));
            }
            break;
        case DIMOFS_Y:
            g_mouse_dy += event.dwData;
            ProcessMouseInput_41f380(0, (int32_t)event.dwData);
            if (post_messages != 0) {
                post_message(hwnd, WM_MOUSEMOVE, 0, (LPARAM)((g_mouseY << 16) | g_mouseX));
            }
            break;
        case DIMOFS_BUTTON0:
            if (event.dwData & 0x80) {
                post_message(hwnd, WM_LBUTTONDOWN, 0, (LPARAM)((g_mouseY << 16) | g_mouseX));
                g_4fe464 = 1;
            } else {
                post_message(hwnd, WM_LBUTTONUP, 0, (LPARAM)((g_mouseY << 16) | g_mouseX));
                g_4fe464 = 0;
            }
            break;
        case DIMOFS_BUTTON1:
            if (event.dwData & 0x80) {
                post_message(hwnd, WM_RBUTTONDOWN, 0, (LPARAM)((g_mouseY << 16) | g_mouseX));
                g_4fe468 = 1;
            } else {
                post_message(hwnd, WM_RBUTTONUP, 0, (LPARAM)((g_mouseY << 16) | g_mouseX));
                g_4fe468 = 0;
            }
            break;
        }
    }
}

/* 0x41f6f0 */
uint32_t AM_FASTCALL DInputDevice_SetPropertyDword(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x41f6f0);

    void **vtbl = *(void ***)arg_1;
    uint32_t prop[5] = { 0x14, 0x10, arg_3, arg_4, arg_5 };
    return ((uint32_t (AM_STDCALL *)(void *, uint32_t, uint32_t *))vtbl[6])(arg_1, arg_2, prop);
}

/* 0x41f730 */
uint32_t AM_STDCALL Joystick_EnumObjectsCallback(int32_t arg_1, uint32_t arg_2)
{
    const struct Obj696eacTextBuffer *buffer =
        (const struct Obj696eacTextBuffer *)(uintptr_t)arg_1;
    const uint8_t *dst = (const uint8_t *)a_4a0a10;
    uint32_t i;
    uint32_t equal = 1;

    (void)arg_2;
    AM_TRACE(0x41f730);
    for (i = 0; i < 0x10; ++i) {
        if ((uint8_t)buffer->text[i] != dst[i]) {
            equal = 0;
            break;
        }
    }
    if (equal)
        g_4fe484 = (uint8_t)(g_4fe484 + 1);
    return 1;
}

#ifdef __cplusplus
#define REFGUID_ARG(p) (*(const GUID *)(p))
#define DIPROP_ID(p) ((uint32_t)(uintptr_t)&(p))
#else
#define REFGUID_ARG(p) ((const GUID *)(p))
#define DIPROP_ID(p) ((uint32_t)(uintptr_t)(p))
#endif

/* 0x41f760 */
uint32_t AM_STDCALL Joystick_EnumDevicesCallback(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x41f760);

    const DIDEVICEINSTANCEA *instance = (const DIDEVICEINSTANCEA *)(uintptr_t)arg_1;
    IDirectInputDeviceA *dev;
    DIPROPDWORD buffer_size;
    DIPROPRANGE range;

    if (g_joystickDevice != 0)
        return 1;

    if (IDirectInput_CreateDevice((IDirectInputA *)arg_2, REFGUID_ARG(&instance->guidInstance),
                                  &dev, NULL) != 0)
        return 1;

    if (IDirectInputDevice_SetDataFormat(dev, a_46c9a0) != 0)
        goto	release_device;

    g_4fe484 = 0;
    IDirectInputDevice_EnumObjects(dev, (LPDIENUMDEVICEOBJECTSCALLBACKA)Joystick_EnumObjectsCallback, NULL,
                                   DIDFT_BUTTON);

    if (IDirectInputDevice_SetCooperativeLevel(dev, (HWND)(uintptr_t)g_inputHwnd,
                                               DISCL_EXCLUSIVE | DISCL_FOREGROUND) != 0)
        goto	release_device;

    buffer_size.diph.dwSize = sizeof(DIPROPDWORD);
    buffer_size.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    buffer_size.diph.dwObj = 0;
    buffer_size.diph.dwHow = DIPH_DEVICE;
    buffer_size.dwData = 16;
    if (IDirectInputDevice_SetProperty(dev, DIPROP_BUFFERSIZE, &buffer_size.diph) < 0)
        goto	release_device;

    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwObj = 0;
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = -1000;
    range.lMax = 1000;
    if (IDirectInputDevice_SetProperty(dev, DIPROP_RANGE, &range.diph) != 0)
        goto	release_device;

    range.diph.dwObj = 4;
    if (IDirectInputDevice_SetProperty(dev, DIPROP_RANGE, &range.diph) != 0)
        goto	release_device;

    if (DInputDevice_SetPropertyDword(dev, DIPROP_ID(DIPROP_DEADZONE), 0, DIPH_BYOFFSET, 500) != 0)
        goto	release_device;
    if (DInputDevice_SetPropertyDword(dev, DIPROP_ID(DIPROP_DEADZONE), 4, DIPH_BYOFFSET, 500) != 0)
        goto	release_device;

    IDirectInputDevice_QueryInterface(dev, REFGUID_ARG(a_4a0970), (void **)a_4fe480);
    return 0;

release_device:
    IDirectInputDevice_Release(dev);
    return 1;
}

/* 0x41f960 */
uint32_t Joystick_AcquireDevice(void)
{
    AM_TRACE(0x41f960);

    IDirectInputDeviceA *dev = (IDirectInputDeviceA *)g_joystickDevice;
    if (dev != NULL) {
        if (dev->lpVtbl->Acquire(dev) == DI_OK) {
            g_joystickAcquired = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x41f990 */
uint32_t Input_ReadJoystickState_4fe178(void)
{
    AM_TRACE(0x41f990);
    return ((struct ObjUntyped *)(a_4fe178))->Input_ReadJoystickState();
}

/* 0x41f9a0 */
uint32_t Joystick_IsDevicePresentAndEnabled(void)
{
    AM_TRACE(0x41f9a0);
    if (g_joystickDevice != 0 && g_joystickOn != 0) {
        return 1;
    }
    return 0;
}

/* 0x41f9c0 */
uint32_t HasJoystick_41f9c0(void)
{
    AM_TRACE(0x41f9c0);
    if (g_joystickDevice != 0) {
        return 1;
    }
    return 0;
}

/* 0x41f9d0 */
uint32_t ObjUntyped::Point_SubtractGlobalPair4fe178(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x41f9d0);
    uint32_t *p = (uint32_t *)arg_1;
    uint32_t a = g_4fe178;
    uint32_t b = g_4fe17c;
    p[0] = p[0] - a;
    p[1] = p[1] - b;
    return 0;
}

/* 0x41f9f0 */
uint32_t ObjUntyped::Input_JoystickButtonName(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41f9f0);
    int32_t v1 = arg_1 - 1;
    if (v1 < 0) {
        return (uint32_t)s_4b3098;
    }
    if (v1 < 8) {
        g_4b307f = (uint8_t)(v1 + 0x31);
        return (uint32_t)s_4b3078;
    }
    if (v1 < 0xe) {
        return *(uint32_t *)(v1 * 4 + (uint32_t)a_4b3068);
    }
    return (uint32_t)s_4b3098;
}

AM_STATIC_ASSERT(sizeof(DIJOYSTATE) == 0x50, "DirectInput joystick snapshot size");
struct JoystickEvent {
    DWORD offset;
    uint8_t data[4];
    DWORD timestamp;
    DWORD sequence;
};

AM_STATIC_ASSERT(sizeof(struct JoystickEvent) == 0x10, "DirectInput event record size");

/* 0x41fa20 */
uint32_t ObjUntyped::Input_ReadJoystickState(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x41fa20);
    struct JoystickState * state = (struct JoystickState *)arg_1;
    IDirectInputDevice2A *device;
    DIJOYSTATE snapshot;
    struct JoystickEvent events[16];
    DWORD count = 16;
    HRESULT result;

    memset(state, 0, sizeof(*state));
    device = (IDirectInputDevice2A *)g_joystickDevice;
    if (device == NULL)
        return 0;

    IDirectInputDevice2A *poll_dev = device;
    if (g_joystickAcquired == 0) {
        if (Joystick_AcquireDevice() == 0)
            return 0;
        poll_dev = (IDirectInputDevice2A *)g_joystickDevice;
    }

    IDirectInputDevice2_Poll(poll_dev);
    device = (IDirectInputDevice2A *)g_joystickDevice;
    result = IDirectInputDevice2_GetDeviceState(device, sizeof(snapshot), &snapshot);
    if (result == DIERR_INPUTLOST)
        return Joystick_AcquireDevice();
    if (result != DI_OK)
        return (uint32_t)result;

    state->prev_x = state->x;
    state->prev_y = state->y;
    state->x = snapshot.lX;
    state->y = snapshot.lY;
    for (unsigned int i = 0; i < sizeof(state->btn_down); ++i)
        state->btn_down[i] = snapshot.rgbButtons[i] >> 7;

    device = (IDirectInputDevice2A *)g_joystickDevice;
    result = IDirectInputDevice2_GetDeviceData(device, sizeof(events[0]), (LPDIDEVICEOBJECTDATA)events, &count, 0);
    if (result != DI_OK)
        return (uint32_t)result;

    for (int32_t i = 0; i < (int32_t)count; ++i) {
        DWORD button = events[i].offset - DIJOFS_BUTTON0;
        if (button < sizeof(state->btn_changed))
            state->btn_changed[button] = (events[i].data[0] & 0x80) != 0;
    }

    return 0;
}

/* 0x41fbd0 */
uint32_t Input_PollKeyboardAnyKey(void)
{
    AM_TRACE(0x41fbd0);
    HRESULT result;
    uint8_t *previous;

    result = IDirectInputDevice_GetDeviceState(g_diKeyboard, 0x100, g_key_state);
    if (result != 0) {
        result = IDirectInputDevice_Acquire(g_diKeyboard);
        if (result != 0)
            return (uint32_t)result;
        result = IDirectInputDevice_GetDeviceState(g_diKeyboard, 0x100, g_key_state);
        if (result != 0)
            return (uint32_t)result;
        volatile uint32_t *previous_words = (volatile uint32_t *)g_key_state_prev;
        for (unsigned int word = 0; word < 0x40; ++word)
            previous_words[word] = 0;

        volatile uint32_t *current_words = (volatile uint32_t *)g_key_state;
        for (unsigned int word = 0; word < 0x40; ++word)
            current_words[word] = 0;
    }

    for (uint32_t key = 1; key < 0xff; ++key) {
        if ((g_key_state[key] & 0x80) && !(g_key_state_prev[key] & 0x80) &&
            g_game->input_delay == 0)
            ((struct ObjUntyped *)(key))->Input_AssignKeyCode_4605b0();
    }

    previous = g_key_state_prev;
    g_key_state_prev = g_key_state;
    g_key_state = previous;
    return (uint32_t)(uintptr_t)previous;
}

/* 0x41fca0 */
uint32_t Input_PollKeyboardBindings(void)
{
    AM_TRACE(0x41fca0);
    HRESULT hr;
    uint8_t *swap;
    struct KeyBinding **list;
    struct KeyBinding *b;
    uint32_t delta;
    uint8_t idx;
    int repeat;
    repeat = 0;

    if (IDirectInputDevice_GetDeviceState(g_diKeyboard, 0x100, g_key_state) != 0) {
        hr = IDirectInputDevice_Acquire(g_diKeyboard);
        if (hr != 0)
            return (uint32_t)hr;
        hr = IDirectInputDevice_GetDeviceState(g_diKeyboard, 0x100, g_key_state);
        if (hr != 0)
            return (uint32_t)hr;
        memset(g_key_state_prev, 0, 0x100);
        memset(g_key_state, 0, 0x100);
    }

    g_controlInputBits = 0;
    delta = g_game->frame_delta_ms;
    for (list = g_key_bindings; *list != NULL; list++) {
        idx = 0;
        if ((*list)[0].handler == NULL)
            continue;
        do {
            uint8_t key;
            key = (*list)[idx].key;
            if (key != 0) {
                int down;
                down = g_key_state[key] & 0x80;
                int changed;
                changed = down != (g_key_state_prev[key] & 0x80);
                uint32_t flags;

                b = &(*list)[idx];
                if (b->repeat_delay_ms > 0) {
                    repeat = 0;
                    if (down == 0) {
                        b->repeat_accum_ms = 0;
                    } else {
                        b->repeat_accum_ms += (int16_t)delta;
                        b = &(*list)[idx];
                        if (b->repeat_accum_ms > b->repeat_delay_ms) {
                            if (!changed)
                                repeat = 1;
                            b->repeat_accum_ms = 0;
                        }
                    }
                }
                b = &(*list)[idx];
                if (b->modifier_down != 0 && (g_key_state[b->modifier_down] & 0x80) == 0)
                    goto	next;
                if (b->modifier_up != 0 && (g_key_state[b->modifier_up] & 0x80) != 0)
                    goto	next;
                flags = 0;
                if (down)
                    flags = 1;
                if (changed)
                    flags += 2;
                if (repeat)
                    flags += 4;
                if (g_game->input_delay != 0)
                    goto	next;
                switch (b->mode) {
                case KEY_WHILE_HELD:
                    if (!down)
                        goto	next;
                    break;
                case KEY_ON_PRESS:
                    if (!down || !changed)
                        goto	next;
                    break;
                case KEY_ON_RELEASE:
                    if (down || !changed)
                        goto	next;
                    break;
                case KEY_EVERY_FRAME:
                    break;
                case KEY_PRESS_REPEAT:
                    if (!down)
                        goto	next;
                    if (!changed && !repeat)
                        goto	next;
                    break;
                default:
                    goto	next;
                }
                b->handler(key, flags);
            }
next:
            idx++;
        } while ((*list)[idx].handler != NULL);
    }

    swap = g_key_state_prev;
    g_key_state_prev = g_key_state;
    g_key_state = swap;
    return (uint32_t)swap;
}

/* 0x41fef0 */
void Input_DispatchJoystickBindings(void)
{
    uint8_t cur[14];
    uint8_t edge[14];
    struct JoystickState *joy = g_joystick_state;
    struct KeyBinding *bindings = g_joy_bindings;

    AM_TRACE(0x41fef0);

    if (g_game->input_delay != 0)
        return;
    if (Joystick_IsDevicePresentAndEnabled() == 0)
        return;

    ((struct ObjUntyped *)(joy))->Input_ReadJoystickState();
    ((struct ObjUntyped *)(joy))->Point_SubtractGlobalPair4fe178();

    memset(edge, 0, sizeof(edge));
    memset(cur, 0, sizeof(cur));

    if (joy->y > 100) {
        cur[12] = 1;
        edge[12] = (joy->prev_y <= 100) ? 1 : 0;
    } else if (joy->y < -100) {
        cur[11] = 1;
        edge[11] = (joy->prev_y >= -100) ? 1 : 0;
    }

    if (joy->x > 100) {
        cur[9] = 1;
        edge[9] = (joy->prev_x <= 100) ? 1 : 0;
    } else if (joy->x < -100) {
        cur[10] = 1;
        edge[10] = (joy->prev_x >= -100) ? 1 : 0;
    }

    memcpy(&edge[1], joy->btn_changed, 8);
    memcpy(&cur[1], joy->btn_down, 8);

    if (bindings[0].handler != NULL) {
        uint8_t idx = 0;
        do {
            uint8_t key = bindings[idx].key;
            int8_t down = (int8_t)cur[key];
            uint8_t changed = edge[key];
            uint32_t flags = 0;

            if (down != 0)
                flags = 1;
            if (changed != 0)
                flags += 2;

            switch (bindings[idx].mode) {
            case KEY_WHILE_HELD:
                if (down != 0)
                    bindings[idx].handler(key, flags);
                break;
            case KEY_ON_PRESS:
                if (down != 0 && changed != 0)
                    bindings[idx].handler(key, flags);
                break;
            case KEY_ON_RELEASE:
                if (down == 0 && changed != 0)
                    bindings[idx].handler(key, flags);
                break;
            case KEY_EVERY_FRAME:
                bindings[idx].handler(key, flags);
                break;
            }

            idx++;
        } while (bindings[idx].handler != NULL);
    }
}

union InputPollFlags {
    struct {
        uint32_t value_0;
        uint32_t value_4;
        uint32_t value_8;
        uint16_t value_c;
        uint8_t value_e[2];
    } words;
    uint8_t bytes[0x10];
};

/* 0x4200a0 */
uint32_t Input_PollJoystickAxesAndFireBoundKeys(void)
{
    AM_TRACE(0x4200a0);
    struct Game *game = g_game;
    uint32_t result = (uint32_t)(uintptr_t)game;

    if (game->input_delay != 0) {
        return result;
    }

    result = HasJoystick_41f9c0();
    if (result == 0) {
        return result;
    }

    ((struct ObjUntyped *)(a_4fe198))->Input_ReadJoystickState();
    ((struct ObjUntyped *)(a_4fe198))->Point_SubtractGlobalPair4fe178();

    union InputPollFlags loc_c = {{0, 0, 0, 0, {0, 0}}};
    union InputPollFlags loc_1c = {{0, 0, 0, 0, {0, 0}}};
    int32_t y_axis = (int32_t)g_4fe19c;

    if (y_axis > 100) {
        loc_1c.bytes[0x0c] = 1;
        loc_c.bytes[0x0c] = (int32_t)g_4fe1a4 <= 100;
    } else if (y_axis < -100) {
        loc_1c.bytes[0x0b] = 1;
        loc_c.bytes[0x0b] = (int32_t)g_4fe1a4 >= -100;
    }

    int32_t x_axis = (int32_t)g_4fe198;
    if (x_axis > 100) {
        loc_1c.bytes[0x09] = 1;
        loc_c.bytes[0x09] = (int32_t)g_4fe1a0 <= 100;
    } else if (x_axis < -100) {
        loc_1c.bytes[0x0a] = 1;
        loc_c.bytes[0x0a] = (int32_t)g_4fe1a0 >= -100;
    }

    loc_c.words.value_0 = 0;
    loc_c.words.value_4 = 0;
    loc_1c.words.value_0 = 0;
    loc_1c.words.value_4 = 0;

    result = g_4d08c4;
    if (result != 0) {
        uint8_t index = 0;
        uint32_t ecx_base = g_4fe1b4;

        do {
            uint8_t key = g_joy_bindings[index].key;
            if (loc_1c.bytes[key] != 0 && loc_c.bytes[key] != 0) {
                ((struct ObjUntyped *)((ecx_base & ~0xffu) | key))->AssignKey_4607e0();
            }
            ++index;
        } while (g_joy_bindings[index].handler != 0);

        result = 0;
    }

    return result;
}

/* 0x420200 */
uint32_t ObjUntyped::Input_InitDirectInput(void)
{
    uint32_t hwnd = (uint32_t)this;
    AM_TRACE(0x420200);
    struct AfxModuleState *module_state;
    HRESULT hr;

    module_state = (struct AfxModuleState *)(uintptr_t)lib_AfxGetModuleState();
    hr = fn_46da68_create((HINSTANCE)module_state->hInstance, 0x500, &g_directinput, NULL);
    if (hr != 0)
        return ReturnConst_0_41f320();

#ifdef _MSC_VER
    hr = IDirectInput_CreateDevice(g_directinput, *(const GUID *)a_4a0a50, &g_diMouse, NULL);
#else
    hr = IDirectInput_CreateDevice(g_directinput, (REFGUID)a_4a0a50, &g_diMouse, NULL);
#endif
    if (hr != 0)
        return ReturnConst_0_41f320();
    hr = IDirectInputDevice_SetDataFormat(g_diMouse, a_46da50);
    if (hr != 0)
        return ReturnConst_0_41f320();
    hr = IDirectInputDevice_SetCooperativeLevel(g_diMouse, (HWND)(uintptr_t)hwnd,
                                                DISCL_EXCLUSIVE | DISCL_FOREGROUND);
    if (hr != 0)
        return ReturnConst_0_41f320();
    hr = IDirectInputDevice_SetProperty(g_diMouse, DIPROP_BUFFERSIZE,
                                        (const DIPROPHEADER *)a_4b3050);
    if (hr != 0)
        return ReturnConst_0_41f320();

#ifdef _MSC_VER
    hr = IDirectInput_CreateDevice(g_directinput, *(const GUID *)a_4a0a60, &g_diKeyboard, NULL);
#else
    hr = IDirectInput_CreateDevice(g_directinput, (REFGUID)a_4a0a60, &g_diKeyboard, NULL);
#endif
    if (hr != 0)
        return ReturnConst_0_41f320();
    hr = IDirectInputDevice_SetDataFormat(g_diKeyboard, a_46d9c0);
    if (hr != 0)
        return ReturnConst_0_41f320();
    hr = IDirectInputDevice_SetCooperativeLevel(g_diKeyboard, (HWND)(uintptr_t)hwnd,
                                                DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    if (hr != 0)
        return ReturnConst_0_41f320();

    g_inputHwnd = hwnd;
    IDirectInput_EnumDevices(g_directinput, DIDEVTYPE_JOYSTICK,
                             (LPDIENUMDEVICESCALLBACKA)Joystick_EnumDevicesCallback, g_directinput,
                             DIEDFL_ATTACHEDONLY);
    memset(a_4fe2c8, 0, 0x100);
    memset(a_4fe1c8, 0, 0x100);
    return 1;
}

/* 0x420370 */
uint32_t Objs4fe474_ReleaseAll(void)
{
    AM_TRACE(0x420370);
    if (g_directinput != 0) {
        if (g_diMouse != 0) {
            g_diMouse->lpVtbl->Unacquire(g_diMouse);
            g_diMouse->lpVtbl->Release(g_diMouse);
            g_diMouse = 0;
        }
        if (g_joystickDevice != 0) {
            (*(IDirectInputDeviceA **)a_4fe480)->lpVtbl->Unacquire(*(IDirectInputDeviceA **)a_4fe480);
            (*(IDirectInputDeviceA **)a_4fe480)->lpVtbl->Release(*(IDirectInputDeviceA **)a_4fe480);
            *(IDirectInputDeviceA **)a_4fe480 = 0;
        }
        if (g_diKeyboard != 0) {
            g_diKeyboard->lpVtbl->Unacquire(g_diKeyboard);
            g_diKeyboard->lpVtbl->Release(g_diKeyboard);
            g_diKeyboard = 0;
        }
        g_directinput->lpVtbl->Release(g_directinput);
        g_directinput = 0;
    }
    return 0;
}

/* 0x4203f0 */
uint32_t Set_g_4fe46c_ToAddr_4d0c98_4203f0(void)
{
    AM_TRACE(0x4203f0);
    g_key_bindings = g_key_bindings_4d0c98;
    return 0;
}

/* 0x420400 */
uint32_t Cursor_Init(void)
{
    AM_TRACE(0x420400);

    if (g_cursorImage == 0) {
        ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
        Image_Load((struct Image *)(&g_cursorImage), s_4ab1d4, 0x40);
    }

    if (g_cursorSaveSurface == 0) {
        g_cursorSaveSurface = DDraw_CreateOffscreenSurface(16, 16, 0x40, 0);
    }

    return g_cursorSaveSurface;
}

/* 0x420440 */
void Globals4fe3f8_ReleaseImageAndReleaseObj4fe49c(void)
{
    AM_TRACE(0x420440);

    if (g_cursorImage != 0) {
        ((struct Image *)((struct Image *)&g_cursorImage))->Image_Release();
    }

    if (g_4fe49c_save != NULL) {
        IDirectDrawSurface_Release(g_4fe49c_save);
    }

    g_4fe49c_save = NULL;
}

/* 0x420470 */
void Gfx_BltSavedRectToSurface4e2e48(void)
{
    AM_TRACE(0x420470);
    DDBLTFX fx;
    fx.dwSize = sizeof fx;
    if (g_4fe498_saved == 0)
        return;
    RECT r, clipped;
    r.left = g_4fe168_rect->left + g_4e2dd8_rect->left;
    r.top = g_4fe168_rect->top + g_4e2dd8_rect->top;
    r.right = g_4fe168_rect->right + g_4e2dd8_rect->left;
    r.bottom = g_4fe168_rect->bottom + g_4e2dd8_rect->top;
    if (Rect_Intersect(&r, g_4e2dd8_rect, &clipped) == 0)
        return;
    IDirectDrawSurface_Blt(g_primarySurface, &clipped, g_4fe49c_save, g_4b30a8_rect, DDBLT_WAIT, &fx);
}

/* 0x420510 */
void Gfx_Save16x16BlockToSurface4fe49c(void)
{
    AM_TRACE(0x420510);
    DDBLTFX fx;
    RECT r, clipped;
    int32_t x = g_4fe3e8_x, y = g_4fe3ec_y;
    g_4fe168_rect->left = x;
    g_4fe168_rect->top = y;
    g_4fe168_rect->right = x + 16;
    g_4fe168_rect->bottom = y + 16;
    r.left = x + g_4e2dd8_rect->left;
    r.top = y + g_4e2dd8_rect->top;
    r.right = x + 16 + g_4e2dd8_rect->left;
    r.bottom = y + 16 + g_4e2dd8_rect->top;
    fx.dwSize = sizeof fx;
    if (Rect_Intersect(&r, g_4e2dd8_rect, &clipped) == 0)
        return;
    IDirectDrawSurface_Blt(g_4fe49c_save, g_4b30a8_rect, g_primarySurface, &clipped, DDBLT_WAIT, &fx);
    g_4fe498_saved = 1;
}

/* 0x4205c0 */
uint32_t ObjUntyped::Gfx_BltSavedRectIfOverlapping(void)
{
    uint32_t arg_1 = (uint32_t)this;
    uint32_t hit;

    AM_TRACE(0x4205c0);
    if (g_4fe448 == 0)
        return 0;
    hit = Rect_Intersect((const RECT *)(uintptr_t)arg_1, g_4fe168_rect, 0);
    if (hit == 0)
        return 0;
    Gfx_BltSavedRectToSurface4e2e48();
    g_4fe448 = 0;
    return hit;
}

/* 0x4205f0 */
uint32_t Init4fe448_RunOnce(void)
{
    AM_TRACE(0x4205f0);
    if (g_4fe448 == 0) {
        Gfx_Save16x16BlockToSurface4fe49c();
    }
    g_4fe448 = 1;
    return 0;
}

/* 0x420610 */
uint32_t ObjUntyped::SetSubState_420610(void)
{
    int32_t substate = (int32_t)this;
    AM_TRACE(0x420610);
    if (substate == 0) {
        uint32_t previous = g_4fe448;
        if (previous != 0) {
            Gfx_BltSavedRectToSurface4e2e48();
        }
        g_4fe448 = 0;
        return previous;
    }
    if (substate == 1) {
        uint32_t result = g_4fe448;
        if (result == 0) {
            result = ((struct ObjUntyped *)(0))->Cursor_SetVisible();
            g_4fe498_saved = 0;
        }
        g_4fe448 = 1;
        return result;
    }
    return 0;
}

/* 0x420660 */
uint32_t ObjUntyped::Cursor_SetVisible(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x420660);
    uint32_t result;
    int32_t eax;

    if (arg_1 == 0) {
        eax = imp_ShowCursor(0);
        while (eax >= 0) {
            eax = imp_ShowCursor(0);
        }
        result = 0;
    } else if (arg_1 == 1) {
        Cursor_WarpToSavedPos();
        eax = imp_ShowCursor(1);
        if (eax < 0) {
            do {
                eax = imp_ShowCursor(1);
            } while (eax < 0);
        }
        result = 0;
    } else {
        result = 0;
    }

    return result;
}

/* 0x4206a0 */
uint32_t Gfx_RefreshSavedRectThenBlt(void)
{
    AM_TRACE(0x4206a0);
    if (g_4fe448 == 0)
        return 0;
    if (g_4fe168 != g_mouseX || g_4fe16c != g_mouseY) {
        Gfx_BltSavedRectToSurface4e2e48();
        Gfx_Save16x16BlockToSurface4fe49c();
    } else if (g_4fe498 == 0) {
        Gfx_Save16x16BlockToSurface4fe49c();
    }
    return Image_BltToPrimaryClipped_413610((struct Image *)(a_4fe3f8), (int32_t)g_mouseX, (int32_t)g_mouseY);
}
