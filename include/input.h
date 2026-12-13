#ifndef AM_INPUT_H
#define AM_INPUT_H
#include "am.h"

enum KeyBindingMode {
    KEY_WHILE_HELD = 1,
    KEY_ON_PRESS = 2,
    KEY_ON_RELEASE = 3,
    KEY_EVERY_FRAME = 4,
    KEY_PRESS_REPEAT = 5,
};

struct InputBinding {
    uint8_t input_code;
    uint8_t unknown_0x01[3];
    void (AM_FASTCALL *handler)(uint8_t key, uint32_t flags);
    int trigger;
    uint8_t required_down_key;
    uint8_t required_up_key;
    uint8_t unknown_0x0e[6];
    int16_t repeat_delay_ms;
    int16_t repeat_elapsed_ms;
};
AM_FIELD_AT(struct InputBinding, handler, 0x04);
AM_FIELD_AT(struct InputBinding, trigger, 0x08);
AM_FIELD_AT(struct InputBinding, required_down_key, 0x0c);
AM_FIELD_AT(struct InputBinding, required_up_key, 0x0d);
AM_FIELD_AT(struct InputBinding, repeat_delay_ms, 0x14);
AM_FIELD_AT(struct InputBinding, repeat_elapsed_ms, 0x16);
AM_STATIC_ASSERT(sizeof(struct InputBinding) == 0x18, "KeyBinding stride (b_v7 * 0x18)");

struct JoystickState {
    int32_t x;
    int32_t y;
    int32_t previous_x;
    int32_t previous_y;
    uint8_t button_edges[8];
    uint8_t buttons_down[8];
};
AM_FIELD_AT(struct JoystickState, x, 0x00);
AM_FIELD_AT(struct JoystickState, y, 0x04);
AM_FIELD_AT(struct JoystickState, previous_x, 0x08);
AM_FIELD_AT(struct JoystickState, previous_y, 0x0c);
AM_FIELD_AT(struct JoystickState, button_edges, 0x10);
AM_FIELD_AT(struct JoystickState, buttons_down, 0x18);
AM_STATIC_ASSERT(sizeof(struct JoystickState) == 0x20, "JoystickState is 0x20 bytes");

#define g_currentKeyboardState       (*(uint8_t * *)am_addr_0x4b306c)
#define g_previousKeyboardState  (*(uint8_t * *)am_addr_0x4b3070)
#define g_controlInputBits          (*(int *)am_addr_0x6a547c)
#define g_joystickDispatchState  (&(*(struct JoystickState *)am_addr_0x4fe3c8))
#define g_joystickPollBindings    ((struct InputBinding *)am_addr_0x4d08c0)

#endif
