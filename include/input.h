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

struct KeyBinding {
    uint8_t key;
    uint8_t unknown_0x01[3];
    void (AM_FASTCALL *handler)(uint8_t key, uint32_t flags);
    int mode;
    uint8_t modifier_down;
    uint8_t modifier_up;
    uint8_t unknown_0x0e[6];
    int16_t repeat_delay_ms;
    int16_t repeat_accum_ms;
};
AM_FIELD_AT(struct KeyBinding, handler, 0x04);
AM_FIELD_AT(struct KeyBinding, mode, 0x08);
AM_FIELD_AT(struct KeyBinding, modifier_down, 0x0c);
AM_FIELD_AT(struct KeyBinding, modifier_up, 0x0d);
AM_FIELD_AT(struct KeyBinding, repeat_delay_ms, 0x14);
AM_FIELD_AT(struct KeyBinding, repeat_accum_ms, 0x16);
AM_STATIC_ASSERT(sizeof(struct KeyBinding) == 0x18, "KeyBinding stride (b_v7 * 0x18)");

struct JoystickState {
    int32_t x;
    int32_t y;
    int32_t prev_x;
    int32_t prev_y;
    uint8_t btn_changed[8];
    uint8_t btn_down[8];
};
AM_FIELD_AT(struct JoystickState, x, 0x00);
AM_FIELD_AT(struct JoystickState, y, 0x04);
AM_FIELD_AT(struct JoystickState, prev_x, 0x08);
AM_FIELD_AT(struct JoystickState, prev_y, 0x0c);
AM_FIELD_AT(struct JoystickState, btn_changed, 0x10);
AM_FIELD_AT(struct JoystickState, btn_down, 0x18);
AM_STATIC_ASSERT(sizeof(struct JoystickState) == 0x20, "JoystickState is 0x20 bytes");

#define g_key_state       (*(uint8_t * *)am_addr_0x4b306c)
#define g_key_state_prev  (*(uint8_t * *)am_addr_0x4b3070)
#define g_controlInputBits          (*(int *)am_addr_0x6a547c)
#define g_joystick_state  (&(*(struct JoystickState *)am_addr_0x4fe3c8))
#define g_joy_bindings    ((struct KeyBinding *)am_addr_0x4d08c0)

#endif
