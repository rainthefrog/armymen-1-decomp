#include <windows.h>
#include <math.h>
#include <dinput.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x41f320 */
uint32_t Input_ReturnInitFailure(void)
{
    return 0;
}

/* 0x41f330 */
void Mouse_ReleaseCaptureAndWarpCursor(void)
{
    if (g_mouseDevice != NULL && g_mouseAcquired != 0) {
        IDirectInputDevice_Unacquire(g_mouseDevice);
        g_mouseAcquired = 0;
        HWND window_handle = (HWND)((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_GetWindowHandle();
        imp_ClientToScreen(window_handle, g_cursorScreenPoint);
        imp_SetCursorPos(g_cursorX, g_cursorY);
    }
}

/* 0x41f380 */
uint32_t AM_FASTCALL Cursor_ApplyMouseDelta(int32_t delta_x, int32_t delta_y)
{

    if (g_softwareCursorMode == 0 && g_sargeControlMode == 0) {
        return 0;
    }

    uint32_t pending_delta_x = g_pendingMouseDeltaX;
    uint32_t pending_delta_y = g_pendingMouseDeltaY;
    int32_t cursor_x = (int32_t)(g_cursorX + ((uint32_t)delta_x + pending_delta_x) * 2);
    int32_t cursor_y = (int32_t)(g_cursorY + ((uint32_t)delta_y + pending_delta_y) * 2);
    g_pendingMouseDeltaX = 0;
    g_pendingMouseDeltaY = 0;

    g_cursorX = cursor_x;
    g_cursorY = cursor_y;

    if (g_displayMode->fullscreen == 0 && cursor_y < 5) {
        ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
        ((struct ObjUntyped *)(1))->Cursor_SetSystemVisibility();
        return 0;
    }

    if (cursor_x < 4) {
        cursor_x = 4;
        g_cursorX = cursor_x;
    } else if (cursor_x > (int32_t)(g_mainFrame->window_width - 5)) {
        cursor_x = (int32_t)(g_mainFrame->window_width - 5);
        g_cursorX = cursor_x;
    }

    if (cursor_y < 4) {
        cursor_y = 4;
        g_cursorY = cursor_y;
    } else if (cursor_y > 0x1db) {
        cursor_y = 0x1db;
        g_cursorY = cursor_y;
    }

    g_cursorAtLeftEdge = (cursor_x == 4);
    g_cursorAtRightEdge = (cursor_x == (int32_t)(g_mainFrame->window_width - 5));
    g_cursorAtTopEdge = (cursor_y == 4);
    g_cursorAtBottomEdge = (cursor_y == 0x1db);

    return 0;
}

/* 0x41f480 */
uint32_t Mouse_CaptureFromCursor(void)
{

    if (g_mouseDevice == NULL) {
        return 0;
    }

    imp_GetCursorPos(g_cursorScreenPoint);
    BOOL conversion_result = imp_ScreenToClient(g_mainFrame->hwnd, g_cursorScreenPoint);

    if (g_displayMode->fullscreen == 0 && g_cursorY < 5) {
        return (uint32_t)conversion_result;
    }

    HRESULT acquire_result = IDirectInputDevice_Acquire(g_mouseDevice);
    if (acquire_result == 0) {
        g_mouseAcquired = 1;
    }
    return (uint32_t)acquire_result;
}

/* 0x41f4e0 */
uint32_t ObjUntyped::Mouse_DrainEvents(void)
{
    int32_t post_move_messages = (int32_t)this;
    DWORD event_count = 1;
    HWND window_handle = g_mainFrame->hwnd;
    struct DIDEVICEOBJECTDATA_DX3 { DWORD dwOfs; DWORD dwData; DWORD dwSequence; DWORD uPad; } event;
    BOOL (WINAPI *post_message)(HWND, UINT, WPARAM, LPARAM);

    if (g_mouseAcquired == 0) {
        Mouse_CaptureFromCursor();
    }

    post_message = imp_PostMessageA;
    for (;;) {
        HRESULT hr = IDirectInputDevice_GetDeviceData(g_mouseDevice, sizeof(event),
                                              (LPDIDEVICEOBJECTDATA)&event, &event_count, 0);
        if (hr == DIERR_INPUTLOST) {
            g_mouseAcquired = 0;
            Mouse_CaptureFromCursor();
            hr = IDirectInputDevice_GetDeviceData(g_mouseDevice, sizeof(event),
                                                  (LPDIDEVICEOBJECTDATA)&event, &event_count, 0);
            if (hr == DIERR_INPUTLOST) {
                g_mouseAcquired = 0;
                return (uint32_t)hr;
            }
        }
        if (hr < 0 || event_count == 0) {
            return (uint32_t)hr;
        }
        switch (event.dwOfs) {
        case DIMOFS_X:
            g_mouseDeltaX += event.dwData;
            Cursor_ApplyMouseDelta((int32_t)event.dwData, 0);
            if (post_move_messages != 0) {
                post_message(window_handle, WM_MOUSEMOVE, 0, (LPARAM)((g_cursorMessageY << 16) | g_cursorMessageX));
            }
            break;
        case DIMOFS_Y:
            g_mouseDeltaY += event.dwData;
            Cursor_ApplyMouseDelta(0, (int32_t)event.dwData);
            if (post_move_messages != 0) {
                post_message(window_handle, WM_MOUSEMOVE, 0, (LPARAM)((g_cursorMessageY << 16) | g_cursorMessageX));
            }
            break;
        case DIMOFS_BUTTON0:
            if (event.dwData & 0x80) {
                post_message(window_handle, WM_LBUTTONDOWN, 0, (LPARAM)((g_cursorMessageY << 16) | g_cursorMessageX));
                g_mouseFireDown = 1;
            } else {
                post_message(window_handle, WM_LBUTTONUP, 0, (LPARAM)((g_cursorMessageY << 16) | g_cursorMessageX));
                g_mouseFireDown = 0;
            }
            break;
        case DIMOFS_BUTTON1:
            if (event.dwData & 0x80) {
                post_message(window_handle, WM_RBUTTONDOWN, 0, (LPARAM)((g_cursorMessageY << 16) | g_cursorMessageX));
                g_mouseAlternateDown = 1;
            } else {
                post_message(window_handle, WM_RBUTTONUP, 0, (LPARAM)((g_cursorMessageY << 16) | g_cursorMessageX));
                g_mouseAlternateDown = 0;
            }
            break;
        }
    }
}

/* 0x41f6f0 */
uint32_t AM_FASTCALL Device_SetDwordProperty(void *device, uint32_t property_id, uint32_t object_id, uint32_t object_selector, uint32_t property_dword)
{

    void **device_vtable = *(void ***)device;
    uint32_t property_record[5] = { 0x14, 0x10, object_id, object_selector, property_dword };
    return ((uint32_t (AM_STDCALL *)(void *, uint32_t, uint32_t *))device_vtable[6])(device, property_id, property_record);
}

/* 0x41f730 */
uint32_t AM_STDCALL Joystick_CountButtonObject(int32_t object_record, uint32_t unknown_unused_argument)
{
    const struct TextLineBuffer *buffer =
        (const struct TextLineBuffer *)(uintptr_t)object_record;
    const uint8_t *button_guid = (const uint8_t *)g_joystickButtonGuid;
    uint32_t byte_index;
    uint32_t guid_matches = 1;

    (void)unknown_unused_argument;
    for (byte_index = 0; byte_index < 0x10; ++byte_index) {
        if ((uint8_t)buffer->text[byte_index] != button_guid[byte_index]) {
            guid_matches = 0;
            break;
        }
    }
    if (guid_matches)
        g_joystickButtonCount = (uint8_t)(g_joystickButtonCount + 1);
    return 1;
}

#define REFGUID_ARG(p) (*(const GUID *)(p))
#define DIPROP_ID(p) ((uint32_t)(uintptr_t)&(p))

/* 0x41f760 */
uint32_t AM_STDCALL Joystick_ConfigureEnumeratedDevice(int32_t instance_ptr, void *input_interface)
{

    const DIDEVICEINSTANCEA *device_instance = (const DIDEVICEINSTANCEA *)(uintptr_t)instance_ptr;
    IDirectInputDeviceA *joystick_device;
    DIPROPDWORD buffer_property;
    DIPROPRANGE axis_range;

    if (g_joystickDevice != 0)
        return 1;

    if (IDirectInput_CreateDevice((IDirectInputA *)input_interface, REFGUID_ARG(&device_instance->guidInstance),
                                  &joystick_device, NULL) != 0)
        return 1;

    if (IDirectInputDevice_SetDataFormat(joystick_device, g_joystickDataFormat) != 0)
        goto	release_device;

    g_joystickButtonCount = 0;
    IDirectInputDevice_EnumObjects(joystick_device, (LPDIENUMDEVICEOBJECTSCALLBACKA)Joystick_CountButtonObject, NULL,
                                   DIDFT_BUTTON);

    if (IDirectInputDevice_SetCooperativeLevel(joystick_device, (HWND)(uintptr_t)g_inputWindowHandle,
                                               DISCL_EXCLUSIVE | DISCL_FOREGROUND) != 0)
        goto	release_device;

    buffer_property.diph.dwSize = sizeof(DIPROPDWORD);
    buffer_property.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    buffer_property.diph.dwObj = 0;
    buffer_property.diph.dwHow = DIPH_DEVICE;
    buffer_property.dwData = 16;
    if (IDirectInputDevice_SetProperty(joystick_device, DIPROP_BUFFERSIZE, &buffer_property.diph) < 0)
        goto	release_device;

    axis_range.diph.dwSize = sizeof(DIPROPRANGE);
    axis_range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    axis_range.diph.dwObj = 0;
    axis_range.diph.dwHow = DIPH_BYOFFSET;
    axis_range.lMin = -1000;
    axis_range.lMax = 1000;
    if (IDirectInputDevice_SetProperty(joystick_device, DIPROP_RANGE, &axis_range.diph) != 0)
        goto	release_device;

    axis_range.diph.dwObj = 4;
    if (IDirectInputDevice_SetProperty(joystick_device, DIPROP_RANGE, &axis_range.diph) != 0)
        goto	release_device;

    if (Device_SetDwordProperty(joystick_device, DIPROP_ID(DIPROP_DEADZONE), 0, DIPH_BYOFFSET, 500) != 0)
        goto	release_device;
    if (Device_SetDwordProperty(joystick_device, DIPROP_ID(DIPROP_DEADZONE), 4, DIPH_BYOFFSET, 500) != 0)
        goto	release_device;

    IDirectInputDevice_QueryInterface(joystick_device, REFGUID_ARG(g_joystickDeviceInterfaceGuid), (void **)g_joystickDeviceAddress);
    return 0;

release_device:
    IDirectInputDevice_Release(joystick_device);
    return 1;
}

/* 0x41f960 */
uint32_t Joystick_AcquireDevice(void)
{

    IDirectInputDeviceA *joystick_device = (IDirectInputDeviceA *)g_joystickDevice;
    if (joystick_device != NULL) {
        if (joystick_device->lpVtbl->Acquire(joystick_device) == DI_OK) {
            g_joystickAcquired = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x41f990 */
uint32_t Joystick_SampleBaseline(void)
{
    return ((struct ObjUntyped *)(g_joystickBaselineState))->Joystick_ReadState();
}

/* 0x41f9a0 */
uint32_t Joystick_IsEnabledAndPresent(void)
{
    if (g_joystickDevice != 0 && g_joystickEnabled != 0) {
        return 1;
    }
    return 0;
}

/* 0x41f9c0 */
uint32_t Joystick_IsPresent(void)
{
    if (g_joystickDevice != 0) {
        return 1;
    }
    return 0;
}

/* 0x41f9d0 */
uint32_t ObjUntyped::Joystick_SubtractBaseline(void)
{
    void * state_ptr = (void *)this;
    uint32_t *axis_pair = (uint32_t *)state_ptr;
    uint32_t baseline_x = g_joystickBaselineX;
    uint32_t baseline_y = g_joystickBaselineY;
    axis_pair[0] = axis_pair[0] - baseline_x;
    axis_pair[1] = axis_pair[1] - baseline_y;
    return 0;
}

/* 0x41f9f0 */
uint32_t ObjUntyped::Joystick_GetInputLabel(void)
{
    int32_t input_code = (int32_t)this;
    int32_t label_index = input_code - 1;
    if (label_index < 0) {
        return (uint32_t)g_undefinedInputLabel;
    }
    if (label_index < 8) {
        g_joystickButtonDigit = (uint8_t)(label_index + 0x31);
        return (uint32_t)g_joystickButtonLabel;
    }
    if (label_index < 0xe) {
        return *(uint32_t *)(label_index * 4 + (uint32_t)g_joystickLabelTableBase);
    }
    return (uint32_t)g_undefinedInputLabel;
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
uint32_t ObjUntyped::Joystick_ReadState(void)
{
    void * state_ptr = (void *)this;
    struct JoystickState * state = (struct JoystickState *)state_ptr;
    IDirectInputDevice2A *joystick_device;
    DIJOYSTATE device_snapshot;
    struct JoystickEvent events[16];
    DWORD event_count = 16;
    HRESULT device_result;

    memset(state, 0, sizeof(*state));
    joystick_device = (IDirectInputDevice2A *)g_joystickDevice;
    if (joystick_device == NULL)
        return 0;

    IDirectInputDevice2A *polling_device = joystick_device;
    if (g_joystickAcquired == 0) {
        if (Joystick_AcquireDevice() == 0)
            return 0;
        polling_device = (IDirectInputDevice2A *)g_joystickDevice;
    }

    IDirectInputDevice2_Poll(polling_device);
    joystick_device = (IDirectInputDevice2A *)g_joystickDevice;
    device_result = IDirectInputDevice2_GetDeviceState(joystick_device, sizeof(device_snapshot), &device_snapshot);
    if (device_result == DIERR_INPUTLOST)
        return Joystick_AcquireDevice();
    if (device_result != DI_OK)
        return (uint32_t)device_result;

    state->previous_x = state->x;
    state->previous_y = state->y;
    state->x = device_snapshot.lX;
    state->y = device_snapshot.lY;
    for (unsigned int i = 0; i < sizeof(state->buttons_down); ++i)
        state->buttons_down[i] = device_snapshot.rgbButtons[i] >> 7;

    joystick_device = (IDirectInputDevice2A *)g_joystickDevice;
    device_result = IDirectInputDevice2_GetDeviceData(joystick_device, sizeof(events[0]), (LPDIDEVICEOBJECTDATA)events, &event_count, 0);
    if (device_result != DI_OK)
        return (uint32_t)device_result;

    for (int32_t i = 0; i < (int32_t)event_count; ++i) {
        DWORD button_index = events[i].offset - DIJOFS_BUTTON0;
        if (button_index < sizeof(state->button_edges))
            state->button_edges[button_index] = (events[i].data[0] & 0x80) != 0;
    }

    return 0;
}

/* 0x41fbd0 */
uint32_t Keyboard_PollAssignmentPresses(void)
{
    HRESULT device_result;
    uint8_t *previous_state;

    device_result = IDirectInputDevice_GetDeviceState(g_keyboardDevice, 0x100, g_currentKeyboardState);
    if (device_result != 0) {
        device_result = IDirectInputDevice_Acquire(g_keyboardDevice);
        if (device_result != 0)
            return (uint32_t)device_result;
        device_result = IDirectInputDevice_GetDeviceState(g_keyboardDevice, 0x100, g_currentKeyboardState);
        if (device_result != 0)
            return (uint32_t)device_result;
        volatile uint32_t *previous_state_words = (volatile uint32_t *)g_previousKeyboardState;
        for (unsigned int word = 0; word < 0x40; ++word)
            previous_state_words[word] = 0;

        volatile uint32_t *current_state_words = (volatile uint32_t *)g_currentKeyboardState;
        for (unsigned int word = 0; word < 0x40; ++word)
            current_state_words[word] = 0;
    }

    for (uint32_t key = 1; key < 0xff; ++key) {
        if ((g_currentKeyboardState[key] & 0x80) && !(g_previousKeyboardState[key] & 0x80) &&
            g_game->input_delay == 0)
            ((struct ObjUntyped *)(key))->Input_AssignKeyboardBinding();
    }

    previous_state = g_previousKeyboardState;
    g_previousKeyboardState = g_currentKeyboardState;
    g_currentKeyboardState = previous_state;
    return (uint32_t)(uintptr_t)previous_state;
}

/* 0x41fca0 */
uint32_t Keyboard_DispatchBindings(void)
{
    HRESULT device_result;
    uint8_t *previous_state;
    struct InputBinding **list;
    struct InputBinding *b;
    uint32_t frame_delta;
    uint8_t binding_index;
    int did_repeat;
    did_repeat = 0;

    if (IDirectInputDevice_GetDeviceState(g_keyboardDevice, 0x100, g_currentKeyboardState) != 0) {
        device_result = IDirectInputDevice_Acquire(g_keyboardDevice);
        if (device_result != 0)
            return (uint32_t)device_result;
        device_result = IDirectInputDevice_GetDeviceState(g_keyboardDevice, 0x100, g_currentKeyboardState);
        if (device_result != 0)
            return (uint32_t)device_result;
        memset(g_previousKeyboardState, 0, 0x100);
        memset(g_currentKeyboardState, 0, 0x100);
    }

    g_controlInputBits = 0;
    frame_delta = g_game->frame_delta_ms;
    for (list = g_activeBindingLists; *list != NULL; list++) {
        binding_index = 0;
        if ((*list)[0].handler == NULL)
            continue;
        do {
            uint8_t key_code;
            key_code = (*list)[binding_index].input_code;
            if (key_code != 0) {
                int is_down;
                is_down = g_currentKeyboardState[key_code] & 0x80;
                int did_change;
                did_change = is_down != (g_previousKeyboardState[key_code] & 0x80);
                uint32_t handler_flags;

                b = &(*list)[binding_index];
                if (b->repeat_delay_ms > 0) {
                    did_repeat = 0;
                    if (is_down == 0) {
                        b->repeat_elapsed_ms = 0;
                    } else {
                        b->repeat_elapsed_ms += (int16_t)frame_delta;
                        b = &(*list)[binding_index];
                        if (b->repeat_elapsed_ms > b->repeat_delay_ms) {
                            if (!did_change)
                                did_repeat = 1;
                            b->repeat_elapsed_ms = 0;
                        }
                    }
                }
                b = &(*list)[binding_index];
                if (b->required_down_key != 0 && (g_currentKeyboardState[b->required_down_key] & 0x80) == 0)
                    goto	next;
                if (b->required_up_key != 0 && (g_currentKeyboardState[b->required_up_key] & 0x80) != 0)
                    goto	next;
                handler_flags = 0;
                if (is_down)
                    handler_flags = 1;
                if (did_change)
                    handler_flags += 2;
                if (did_repeat)
                    handler_flags += 4;
                if (g_game->input_delay != 0)
                    goto	next;
                switch (b->trigger) {
                case KEY_WHILE_HELD:
                    if (!is_down)
                        goto	next;
                    break;
                case KEY_ON_PRESS:
                    if (!is_down || !did_change)
                        goto	next;
                    break;
                case KEY_ON_RELEASE:
                    if (is_down || !did_change)
                        goto	next;
                    break;
                case KEY_EVERY_FRAME:
                    break;
                case KEY_PRESS_REPEAT:
                    if (!is_down)
                        goto	next;
                    if (!did_change && !did_repeat)
                        goto	next;
                    break;
                default:
                    goto	next;
                }
                b->handler(key_code, handler_flags);
            }
next:
            binding_index++;
        } while ((*list)[binding_index].handler != NULL);
    }

    previous_state = g_previousKeyboardState;
    g_previousKeyboardState = g_currentKeyboardState;
    g_currentKeyboardState = previous_state;
    return (uint32_t)previous_state;
}

/* 0x41fef0 */
void Joystick_DispatchBindings(void)
{
    uint8_t inputs_down[14];
    uint8_t inputs_changed[14];
    struct JoystickState *joy = g_joystickDispatchState;
    struct InputBinding *bindings = g_joystickPollBindings;

    if (g_game->input_delay != 0)
        return;
    if (Joystick_IsEnabledAndPresent() == 0)
        return;

    ((struct ObjUntyped *)(joy))->Joystick_ReadState();
    ((struct ObjUntyped *)(joy))->Joystick_SubtractBaseline();

    memset(inputs_changed, 0, sizeof(inputs_changed));
    memset(inputs_down, 0, sizeof(inputs_down));

    if (joy->y > 100) {
        inputs_down[12] = 1;
        inputs_changed[12] = (joy->previous_y <= 100) ? 1 : 0;
    } else if (joy->y < -100) {
        inputs_down[11] = 1;
        inputs_changed[11] = (joy->previous_y >= -100) ? 1 : 0;
    }

    if (joy->x > 100) {
        inputs_down[9] = 1;
        inputs_changed[9] = (joy->previous_x <= 100) ? 1 : 0;
    } else if (joy->x < -100) {
        inputs_down[10] = 1;
        inputs_changed[10] = (joy->previous_x >= -100) ? 1 : 0;
    }

    memcpy(&inputs_changed[1], joy->button_edges, 8);
    memcpy(&inputs_down[1], joy->buttons_down, 8);

    if (bindings[0].handler != NULL) {
        uint8_t binding_index = 0;
        do {
            uint8_t key = bindings[binding_index].input_code;
            int8_t is_down = (int8_t)inputs_down[key];
            uint8_t did_change = inputs_changed[key];
            uint32_t handler_flags = 0;

            if (is_down != 0)
                handler_flags = 1;
            if (did_change != 0)
                handler_flags += 2;

            switch (bindings[binding_index].trigger) {
            case KEY_WHILE_HELD:
                if (is_down != 0)
                    bindings[binding_index].handler(key, handler_flags);
                break;
            case KEY_ON_PRESS:
                if (is_down != 0 && did_change != 0)
                    bindings[binding_index].handler(key, handler_flags);
                break;
            case KEY_ON_RELEASE:
                if (is_down == 0 && did_change != 0)
                    bindings[binding_index].handler(key, handler_flags);
                break;
            case KEY_EVERY_FRAME:
                bindings[binding_index].handler(key, handler_flags);
                break;
            }

            binding_index++;
        } while (bindings[binding_index].handler != NULL);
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
uint32_t Joystick_PollAxisAssignments(void)
{
    struct Game *game = g_game;
    uint32_t poll_result = (uint32_t)(uintptr_t)game;

    if (game->input_delay != 0) {
        return poll_result;
    }

    poll_result = Joystick_IsPresent();
    if (poll_result == 0) {
        return poll_result;
    }

    ((struct ObjUntyped *)(g_joystickAssignmentState))->Joystick_ReadState();
    ((struct ObjUntyped *)(g_joystickAssignmentState))->Joystick_SubtractBaseline();

    union InputPollFlags axis_flags = {{0, 0, 0, 0, {0, 0}}};
    union InputPollFlags axis_held_flags = {{0, 0, 0, 0, {0, 0}}};
    int32_t axis_y = (int32_t)g_joystickAssignmentY;

    if (axis_y > 100) {
        axis_held_flags.bytes[0x0c] = 1;
        axis_flags.bytes[0x0c] = (int32_t)g_joystickAssignmentPreviousY <= 100;
    } else if (axis_y < -100) {
        axis_held_flags.bytes[0x0b] = 1;
        axis_flags.bytes[0x0b] = (int32_t)g_joystickAssignmentPreviousY >= -100;
    }

    int32_t axis_x = (int32_t)g_joystickAssignmentX;
    if (axis_x > 100) {
        axis_held_flags.bytes[0x09] = 1;
        axis_flags.bytes[0x09] = (int32_t)g_joystickAssignmentPreviousX <= 100;
    } else if (axis_x < -100) {
        axis_held_flags.bytes[0x0a] = 1;
        axis_flags.bytes[0x0a] = (int32_t)g_joystickAssignmentPreviousX >= -100;
    }

    axis_flags.words.value_0 = 0;
    axis_flags.words.value_4 = 0;
    axis_held_flags.words.value_0 = 0;
    axis_held_flags.words.value_4 = 0;

    poll_result = g_firstJoystickHandler;
    if (poll_result != 0) {
        uint8_t binding_index = 0;
        uint32_t ecx_base = g_joystickAssignmentArgument;

        do {
            uint8_t key = g_joystickPollBindings[binding_index].input_code;
            if (axis_held_flags.bytes[key] != 0 && axis_flags.bytes[key] != 0) {
                ((struct ObjUntyped *)((ecx_base & ~0xffu) | key))->Input_AssignJoystickBinding();
            }
            ++binding_index;
        } while (g_joystickPollBindings[binding_index].handler != 0);

        poll_result = 0;
    }

    return poll_result;
}

/* 0x420200 */
uint32_t ObjUntyped::Input_InitDirectInput(void)
{
    uint32_t window_handle = (uint32_t)this;
    struct AfxModuleState *module_state;
    HRESULT setup_result;

    module_state = (struct AfxModuleState *)(uintptr_t)lib_AfxGetModuleState();
    setup_result = DirectInputCreateA_Thunk((HINSTANCE)module_state->instance_handle, 0x500, &g_directInput, NULL);
    if (setup_result != 0)
        return Input_ReturnInitFailure();

    setup_result = IDirectInput_CreateDevice(g_directInput, *(const GUID *)g_systemMouseGuid, &g_mouseDevice, NULL);
    if (setup_result != 0)
        return Input_ReturnInitFailure();
    setup_result = IDirectInputDevice_SetDataFormat(g_mouseDevice, g_mouseDataFormat);
    if (setup_result != 0)
        return Input_ReturnInitFailure();
    setup_result = IDirectInputDevice_SetCooperativeLevel(g_mouseDevice, (HWND)(uintptr_t)window_handle,
                                                DISCL_EXCLUSIVE | DISCL_FOREGROUND);
    if (setup_result != 0)
        return Input_ReturnInitFailure();
    setup_result = IDirectInputDevice_SetProperty(g_mouseDevice, DIPROP_BUFFERSIZE,
                                        (const DIPROPHEADER *)g_mouseBufferProperty);
    if (setup_result != 0)
        return Input_ReturnInitFailure();

    setup_result = IDirectInput_CreateDevice(g_directInput, *(const GUID *)g_systemKeyboardGuid, &g_keyboardDevice, NULL);
    if (setup_result != 0)
        return Input_ReturnInitFailure();
    setup_result = IDirectInputDevice_SetDataFormat(g_keyboardDevice, g_keyboardDataFormat);
    if (setup_result != 0)
        return Input_ReturnInitFailure();
    setup_result = IDirectInputDevice_SetCooperativeLevel(g_keyboardDevice, (HWND)(uintptr_t)window_handle,
                                                DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    if (setup_result != 0)
        return Input_ReturnInitFailure();

    g_inputWindowHandle = window_handle;
    IDirectInput_EnumDevices(g_directInput, DIDEVTYPE_JOYSTICK,
                             (LPDIENUMDEVICESCALLBACKA)Joystick_ConfigureEnumeratedDevice, g_directInput,
                             DIEDFL_ATTACHEDONLY);
    memset(g_keyboardStateBufferB, 0, 0x100);
    memset(g_keyboardStateBufferA, 0, 0x100);
    return 1;
}

/* 0x420370 */
uint32_t Input_ReleaseDirectInput(void)
{
    if (g_directInput != 0) {
        if (g_mouseDevice != 0) {
            g_mouseDevice->lpVtbl->Unacquire(g_mouseDevice);
            g_mouseDevice->lpVtbl->Release(g_mouseDevice);
            g_mouseDevice = 0;
        }
        if (g_joystickDevice != 0) {
            (*(IDirectInputDeviceA **)g_joystickDeviceAddress)->lpVtbl->Unacquire(*(IDirectInputDeviceA **)g_joystickDeviceAddress);
            (*(IDirectInputDeviceA **)g_joystickDeviceAddress)->lpVtbl->Release(*(IDirectInputDeviceA **)g_joystickDeviceAddress);
            *(IDirectInputDeviceA **)g_joystickDeviceAddress = 0;
        }
        if (g_keyboardDevice != 0) {
            g_keyboardDevice->lpVtbl->Unacquire(g_keyboardDevice);
            g_keyboardDevice->lpVtbl->Release(g_keyboardDevice);
            g_keyboardDevice = 0;
        }
        g_directInput->lpVtbl->Release(g_directInput);
        g_directInput = 0;
    }
    return 0;
}

/* 0x4203f0 */
uint32_t Keyboard_InstallAssignmentBindings(void)
{
    g_activeBindingLists = g_assignmentBindingLists;
    return 0;
}

/* 0x420400 */
uint32_t Cursor_LoadResources(void)
{

    if (g_cursorImage == 0) {
        ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
        Image_LoadBitmap((struct Image *)(&g_cursorImage), g_cursorBitmapFilename, 0x40);
    }

    if (g_cursorBackgroundSurfaceHandle == 0) {
        g_cursorBackgroundSurfaceHandle = Surface_CreateOffscreenKeyed(16, 16, 0x40, 0);
    }

    return g_cursorBackgroundSurfaceHandle;
}

/* 0x420440 */
void Cursor_ReleaseResources(void)
{

    if (g_cursorImage != 0) {
        ((struct Image *)((struct Image *)&g_cursorImage))->Release();
    }

    if (g_cursorBackgroundSurface != NULL) {
        IDirectDrawSurface_Release(g_cursorBackgroundSurface);
    }

    g_cursorBackgroundSurface = NULL;
}

/* 0x420470 */
void Cursor_RestoreBackground(void)
{
    DDBLTFX blit_effects;
    blit_effects.dwSize = sizeof blit_effects;
    if (g_cursorBackgroundSaved == 0)
        return;
    RECT r, clipped;
    r.left = g_cursorBackgroundRect->left + g_primaryRect->left;
    r.top = g_cursorBackgroundRect->top + g_primaryRect->top;
    r.right = g_cursorBackgroundRect->right + g_primaryRect->left;
    r.bottom = g_cursorBackgroundRect->bottom + g_primaryRect->top;
    if (Rect_Intersect(&r, g_primaryRect, &clipped) == 0)
        return;
    IDirectDrawSurface_Blt(g_primarySurface, &clipped, g_cursorBackgroundSurface, g_cursorBackupSurfaceRect, DDBLT_WAIT, &blit_effects);
}

/* 0x420510 */
void Cursor_SaveBackground(void)
{
    DDBLTFX blit_effects;
    RECT r, clipped;
    int32_t cursor_x = g_cursorX, y = g_cursorY;
    g_cursorBackgroundRect->left = cursor_x;
    g_cursorBackgroundRect->top = y;
    g_cursorBackgroundRect->right = cursor_x + 16;
    g_cursorBackgroundRect->bottom = y + 16;
    r.left = cursor_x + g_primaryRect->left;
    r.top = y + g_primaryRect->top;
    r.right = cursor_x + 16 + g_primaryRect->left;
    r.bottom = y + 16 + g_primaryRect->top;
    blit_effects.dwSize = sizeof blit_effects;
    if (Rect_Intersect(&r, g_primaryRect, &clipped) == 0)
        return;
    IDirectDrawSurface_Blt(g_cursorBackgroundSurface, g_cursorBackupSurfaceRect, g_primarySurface, &clipped, DDBLT_WAIT, &blit_effects);
    g_cursorBackgroundSaved = 1;
}

/* 0x4205c0 */
uint32_t ObjUntyped::Cursor_RestoreOverlappingBackground(void)
{
    uint32_t redraw_rect = (uint32_t)this;
    uint32_t intersects;

    if (g_softwareCursorMode == 0)
        return 0;
    intersects = Rect_Intersect((const RECT *)(uintptr_t)redraw_rect, g_cursorBackgroundRect, 0);
    if (intersects == 0)
        return 0;
    Cursor_RestoreBackground();
    g_softwareCursorMode = 0;
    return intersects;
}

/* 0x4205f0 */
uint32_t Cursor_EnsureBackgroundSaved(void)
{
    if (g_softwareCursorMode == 0) {
        Cursor_SaveBackground();
    }
    g_softwareCursorMode = 1;
    return 0;
}

/* 0x420610 */
uint32_t ObjUntyped::Cursor_SetSoftwareMode(void)
{
    int32_t software_mode = (int32_t)this;
    if (software_mode == 0) {
        uint32_t previous_mode = g_softwareCursorMode;
        if (previous_mode != 0) {
            Cursor_RestoreBackground();
        }
        g_softwareCursorMode = 0;
        return previous_mode;
    }
    if (software_mode == 1) {
        uint32_t entry_result = g_softwareCursorMode;
        if (entry_result == 0) {
            entry_result = ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
            g_cursorBackgroundSaved = 0;
        }
        g_softwareCursorMode = 1;
        return entry_result;
    }
    return 0;
}

/* 0x420660 */
uint32_t ObjUntyped::Cursor_SetSystemVisibility(void)
{
    int32_t show_cursor = (int32_t)this;
    uint32_t visibility_result;
    int32_t display_count;

    if (show_cursor == 0) {
        display_count = imp_ShowCursor(0);
        while (display_count >= 0) {
            display_count = imp_ShowCursor(0);
        }
        visibility_result = 0;
    } else if (show_cursor == 1) {
        Mouse_ReleaseCaptureAndWarpCursor();
        display_count = imp_ShowCursor(1);
        if (display_count < 0) {
            do {
                display_count = imp_ShowCursor(1);
            } while (display_count < 0);
        }
        visibility_result = 0;
    } else {
        visibility_result = 0;
    }

    return visibility_result;
}

/* 0x4206a0 */
uint32_t Cursor_DrawSoftwareImage(void)
{
    if (g_softwareCursorMode == 0)
        return 0;
    if (g_cursorBackgroundLeft != g_cursorMessageX || g_cursorBackgroundTop != g_cursorMessageY) {
        Cursor_RestoreBackground();
        Cursor_SaveBackground();
    } else if (g_cursorBackgroundSavedFlag == 0) {
        Cursor_SaveBackground();
    }
    return Image_BlitClippedToPrimary((struct Image *)(g_cursorImageAddress), (int32_t)g_cursorMessageX, (int32_t)g_cursorMessageY);
}
