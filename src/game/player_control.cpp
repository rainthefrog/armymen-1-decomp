#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x460af0 */
uint32_t Window_PostClose(void)
{
    uint32_t reset_result = Globals696eb4_ResetIfFlag4b8a88Set();
    if (reset_result != 0) {
        return reset_result;
    }
    struct GameWnd *wnd = g_mainFrame;
    HWND window_handle = wnd->hwnd;
    return (uint32_t)imp_PostMessageA(window_handle, WM_CLOSE, 0, 0);
}

/* 0x460b10 */
uint32_t PlayerControl_SetRight(void)
{
    g_controlInputBits |= 0x20;
    return 0;
}

/* 0x460b20 */
uint32_t PlayerControl_SetLeft(void)
{
    g_controlInputBits |= 0x10;
    return 0;
}

/* 0x460b30 */
uint32_t PlayerControl_SetForwardAndStance(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->vehicle != 0) {
        g_controlInputBits |= 2;
    } else {
        g_controlInputBits |= 0x202;
    }
    return 0;
}

/* 0x460b60 */
uint32_t PlayerControl_SetRightAndStance(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->vehicle != 0) {
        g_controlInputBits |= 0x80;
    } else {
        g_controlInputBits |= 0x220;
    }
    return 0;
}

/* 0x460b90 */
uint32_t PlayerControl_SetLeftAndStance(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    int vehicle_ptr = (int)(obj->vehicle);
    if (vehicle_ptr != 0) {
        g_controlInputBits |= 0x40;
    } else {
        g_controlInputBits |= 0x210;
    }
    return 0;
}

/* 0x460bc0 */
uint32_t PlayerControl_SetAimRight(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    int vehicle_ptr = (int)(obj->vehicle);
    if (vehicle_ptr != 0) {
        g_controlInputBits |= 0x80;
    } else {
        g_controlInputBits |= 0x20;
    }
    return 0;
}

/* 0x460bf0 */
uint32_t PlayerControl_SetAimLeft(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->vehicle != 0) {
        g_controlInputBits |= 0x40;
    } else {
        g_controlInputBits |= 0x10;
    }
    return 0;
}

/* 0x460c20 */
uint32_t PlayerControl_SetForward(void)
{
    g_controlInputBits |= 2;
    return 0;
}

/* 0x460c30 */
uint32_t PlayerControl_SetForwardLeft(void)
{
    g_controlInputBits |= 0x12;
    return 0;
}

/* 0x460c40 */
uint32_t PlayerControl_SetForwardRight(void)
{
    g_controlInputBits |= 0x22;
    return 0;
}

/* 0x460c50 */
uint32_t AM_FASTCALL PlayerControl_SetBackward(uint32_t unknown_unused_argument, uint8_t handler_flags)
{
    uint32_t control_bits = g_controlInputBits | 4;
    if ((handler_flags & 2) == 0) {
        control_bits = g_controlInputBits | 0x40004;
    }
    g_controlInputBits = control_bits;
    return 0;
}

/* 0x460c70 */
uint32_t AM_FASTCALL PlayerControl_DispatchStance(uint32_t unknown_unused_argument, uint8_t handler_flags)
{
    if ((handler_flags & 6) != 0) {
        goto	swap_idle_action;
    }
    return 0;

swap_idle_action:
    return Sarge_SwapIdleActionBySequenceAction();
}

/* 0x460c80 */
uint32_t PlayerControl_SetSlow(void)
{
    g_controlInputBits |= 0x100;
    return 0;
}

/* 0x460c90 */
uint32_t PlayerControl_SetStance(void)
{
    g_controlInputBits |= 0x200;
    return 0;
}

/* 0x460ca0 */
uint32_t AM_FASTCALL PlayerControl_DispatchFire(uint32_t unknown_unused_argument, uint32_t handler_flags)
{
    (void)unknown_unused_argument;
    int32_t control_mode = (int8_t)g_sargeControlMode;
    if (control_mode == 0) {
        if ((handler_flags & 1) != 0) {
            if ((handler_flags & 2) != 0) {
                g_controlInputBits |= 0x10000;
            }
            g_controlInputBits |= 1;
            return (uint32_t)g_controlInputBits;
        }
        return 0;
    }
    if (control_mode == 2) {
        if ((handler_flags & 1) != 0 && (handler_flags & 2) != 0) {
            return Input_ActivateAtCursor();
        }
        return 0;
    }
    if ((handler_flags & 1) == 0 && (handler_flags & 2) != 0) {
        ArmySub124_Init6c70IfField2d0Zero();
        return ((struct ObjUntyped *)(1))->PlayerControl_ConfirmCursorAction();
    }
    return (uint32_t)(control_mode - 2);
}

/* 0x460d00 */
uint32_t PlayerControl_SelectPrimaryWeapon(void)
{
    if ((g_controlInputBits & 1) == 0) {
        struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
        Sarge_SelectWeapon((struct Sarge *)((int32_t)obj), 0);
        Range_ResetSweep();
    }
    return 0;
}

/* 0x460d20 */
uint32_t PlayerControl_SelectSecondaryWeapon(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj == NULL || obj->vehicle != 0 || (g_controlInputBits & 1) != 0) {
        return 0;
    }
    Sarge_SelectWeapon(obj, 1);
    return Range_ResetSweep();
}

/* 0x460d50 */
uint32_t PlayerControl_SelectSpecialItem(void)
{
    struct Sarge *p = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (p == NULL || p->vehicle != 0 || (g_controlInputBits & 1) != 0) {
        return 0;
    }
    Sarge_SelectWeapon(p, 2);
    return Range_ResetSweep();
}

/* 0x460d80 */
uint32_t PlayerControl_CycleWeaponSlot(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->vehicle != 0) {
        return 0;
    }
    if (g_controlInputBits & 1) {
        return 0;
    }
    ((struct Sarge *)((int32_t)obj))->CycleWeapon();
    Range_ResetSweep();
    return 0;
}

/* 0x460db0 */
uint32_t PlayerControl_SetInputBitEight(void)
{
    g_controlInputBits |= 8;
    return 0;
}

/* 0x460dc0 */
uint32_t PlayerControl_RequestFollow(void)
{
    return PlayerControl_DispatchFollow();
}

/* 0x460dd0 */
uint32_t PlayerControl_RequestAttack(void)
{
    if (g_selectedItem == 0) {
        return 0;
    }
    if ((g_controlInputBits & 0x100) != 0) {
        return ((struct ObjUntyped *)(1))->PlayerControl_SelectAttack();
    }
    return ((struct ObjUntyped *)(0))->PlayerControl_SelectAttack();
}

/* 0x460e00 */
uint32_t PlayerControl_RequestDefend(void)
{
    if (g_selectedItem == 0) {
        return 0;
    }
    if ((g_controlInputBits & 0x100) != 0) {
        return ((struct ObjUntyped *)(1))->PlayerControl_SelectDefend();
    }
    return ((struct ObjUntyped *)(0))->PlayerControl_SelectDefend();
}

/* 0x460e30 */
uint32_t PlayerControl_RequestImmediateAttack(void)
{
    if (g_selectedItem == 0) {
        return 0;
    }
    ((struct ObjUntyped *)(1))->PlayerControl_SelectAttack();
    return 0;
}

/* 0x460e50 */
uint32_t PlayerControl_RequestImmediateDefend(void)
{
    if (g_selectedItem == 0) {
        return 0;
    }
    ((struct ObjUntyped *)(1))->PlayerControl_SelectDefend();
    return 0;
}

/* 0x460e70 */
uint32_t PlayerControl_RequestBriefing(void)
{
    Sarge_ReleaseVehicleAudio();
    Overlay_ShowDefaultBriefing();
    return 0;
}

/* 0x460e80 */
uint32_t PlayerControl_ShowMap(void)
{
    return Overlay_ShowMap();
}

/* 0x460e90 */
uint32_t PlayerControl_RequestScroll(void)
{
    return PlayerControl_HandleScroll();
}

/* 0x460ea0 */
uint32_t PlayerControl_BeginChat(void)
{
    return PlayerControl_StartChat();
}

/* 0x460eb0 */
uint32_t PlayerControl_AirParatroop(void)
{
    return PlayerControl_SelectParatroop();
}

/* 0x460ec0 */
uint32_t ObjUntyped::PlayerControl_RequestAirRecon(void)
{
    uint32_t self_ = (uint32_t)this;
    return ((struct ObjUntyped *)(self_))->PlayerControl_QueueAirReconAtCursor();
}

/* 0x460ed0 */
uint32_t PlayerControl_RequestAirStrike(void)
{
    return PlayerControl_SelectAirStrike();
}

/* 0x460ee0 */
uint32_t PlayerControl_SelectNextUnit(void)
{
    return Army_SelectNextUnitAndCenter();
}

/* 0x460ef0 */
uint32_t Cursor_ToggleColor(void)
{
    uint32_t previous_color = g_cursorWhite;
    g_cursorWhite = previous_color == 0;
    return ((struct ObjUntyped *)(previous_color))->Cursor_SaveColor();
}

/* 0x460f10 */
uint32_t Mouse_ToggleRightAction(void)
{
    uint32_t previous_action = g_rightMouseMoves;
    g_rightMouseMoves = (uint32_t)(previous_action == 0);
    return ((struct ObjUntyped *)(previous_action))->Mouse_SaveRightAction();
}

/* 0x460f30 */
uint32_t Cursor_LoadColor(void)
{
    {
        uint8_t setting_buffer[16];
        uint32_t buffer_size;
        buffer_size = 0x10;
        uint32_t read_result;

        read_result = ((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_cursorColorRegistryKey, (uint32_t)setting_buffer, (uint32_t)&buffer_size);
        if (read_result == 0) {
            ((struct ObjUntyped *)(0))->Cursor_SaveColor();
        } else {
            const char *expected_byte_ptr = g_whiteCursorLabel;
            uint8_t * setting_byte_ptr;
            setting_byte_ptr = setting_buffer;
            uint8_t setting_byte;
            uint32_t compare_result;

            do {
                setting_byte = *setting_byte_ptr;
                if (setting_byte != (uint8_t)*expected_byte_ptr) {
                    uint32_t byte_is_less;
                    byte_is_less = (uint32_t)(setting_byte < (uint8_t)*expected_byte_ptr);
                    compare_result = (1 - byte_is_less) - (uint32_t)(byte_is_less != 0);
                    goto	LAB_00460f91;
                }
                if (setting_byte == 0) break;
                setting_byte = setting_byte_ptr[1];
                if (setting_byte != (uint8_t)expected_byte_ptr[1]) {
                    uint32_t byte_is_less;
                    byte_is_less = (uint32_t)(setting_byte < (uint8_t)expected_byte_ptr[1]);
                    compare_result = (1 - byte_is_less) - (uint32_t)(byte_is_less != 0);
                    goto	LAB_00460f91;
                }
                setting_byte_ptr += 2;
                expected_byte_ptr += 2;
            } while (setting_byte != 0);
            compare_result = 0;
LAB_00460f91:
            if (compare_result == 0) {
                g_cursorWhite = 1;
                return 0;
            }
        }
    }
    return 0;
}

/* 0x460fb0 */
uint32_t Mouse_LoadRightAction(void)
{
    {
        uint8_t setting_buffer[16];
        uint32_t buffer_size;
        buffer_size = 0x10;
        uint32_t read_result;

        read_result = ((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_rightMouseActionRegistryKey, (uint32_t)setting_buffer, (uint32_t)&buffer_size);
        if (read_result == 0) {
            ((struct ObjUntyped *)(0))->Mouse_SaveRightAction();
        } else {
            const char *expected_byte_ptr = g_rightMouseMoveLabel;
            uint8_t * setting_byte_ptr;
            setting_byte_ptr = setting_buffer;
            uint8_t setting_byte;
            uint32_t compare_result;

            do {
                setting_byte = *setting_byte_ptr;
                if (setting_byte != (uint8_t)*expected_byte_ptr) {
                    uint32_t byte_is_less;
                    byte_is_less = (uint32_t)(setting_byte < (uint8_t)*expected_byte_ptr);
                    compare_result = (1 - byte_is_less) - (uint32_t)(byte_is_less != 0);
                    goto	LAB_00461011;
                }
                if (setting_byte == 0) break;
                setting_byte = setting_byte_ptr[1];
                if (setting_byte != (uint8_t)expected_byte_ptr[1]) {
                    uint32_t byte_is_less;
                    byte_is_less = (uint32_t)(setting_byte < (uint8_t)expected_byte_ptr[1]);
                    compare_result = (1 - byte_is_less) - (uint32_t)(byte_is_less != 0);
                    goto	LAB_00461011;
                }
                setting_byte_ptr += 2;
                expected_byte_ptr += 2;
            } while (setting_byte != 0);
            compare_result = 0;
LAB_00461011:
            if (compare_result == 0) {
                g_rightMouseMoves = 1;
                return 0;
            }
        }
    }
    return 0;
}

/* 0x461030 */
uint32_t ObjUntyped::Cursor_SaveColor(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    const char *color_string;
    uint32_t remaining_length;
    const char *string_end;

    color_string = g_whiteCursorLabel;
    if (g_cursorWhite == 0) {
        color_string = (const char *)g_redCursorLabel;
    }
    remaining_length = 0xffffffff;
    string_end = color_string;
    while (remaining_length != 0) {
        remaining_length--;
        if (*string_end == '\0') break;
        string_end++;
    }
    return (uint32_t)((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((unsigned int)(g_cursorColorRegistryKey), (uint32_t)color_string, ~remaining_length);
}

/* 0x461070 */
uint32_t ObjUntyped::Mouse_SaveRightAction(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    const char *action_string;
    if (g_rightMouseMoves != 0) {
        action_string = g_rightMouseMoveLabel;
    } else {
        action_string = g_rightMouseWeaponLabel;
    }
    uint32_t remaining_length = 0xffffffff;
    const char *string_end = action_string;
    while (remaining_length != 0 && *string_end != '\0') {
        remaining_length--;
        string_end++;
    }
    if (remaining_length != 0 && *string_end == '\0') {
        remaining_length--;
    }
    return (uint32_t)((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((unsigned int)(g_rightMouseActionRegistryKey), (unsigned int)(action_string), ~remaining_length);
}

/* 0x4610b0 */
uint32_t Joystick_LoadEnabled(void)
{
    {
        uint8_t setting_buffer[16];
        uint32_t buffer_size = 0x10;
        const uint8_t *setting_byte_ptr;
        const uint8_t *expected_byte_ptr;

        if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_joystickEnabledRegistryKey, (uint32_t)setting_buffer, (uint32_t)&buffer_size) == 0) {
            Joystick_SaveEnabled();
            return 0;
        }

        setting_byte_ptr = setting_buffer;
        expected_byte_ptr = (const uint8_t *)g_joystickEnabledLabel;
        while (*setting_byte_ptr == *expected_byte_ptr && *setting_byte_ptr != 0) {
            setting_byte_ptr++;
            expected_byte_ptr++;
        }
        g_joystickEnabled = (*setting_byte_ptr == *expected_byte_ptr) ? 1u : 0u;
    }
    return 0;
}

/* 0x461140 */
uint32_t Joystick_SaveEnabled(void)
{
    const char *enabled_string = (g_joystickEnabled != 0) ? (const char *)g_joystickEnabledLabel : (const char *)g_joystickDisabledLabel;
    uint32_t string_size = (uint32_t)(strlen(enabled_string) + 1);
    return ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((uint32_t)g_joystickEnabledRegistryKey, (uint32_t)enabled_string, string_size);
}

/* 0x461180 */
uint32_t ObjUntyped::PlayerControl_DispatchEscape(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    return (uint32_t)Game_HandleEscapeKey();
}

/* 0x4611a0 */
uint32_t PlayerControl_RequestItemDrop(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    int32_t item_slot = ((struct ObjUntyped *)(0))->Army_GetSargeWeaponIndex();

    Sarge_SendSlotItemMessage(obj, item_slot, obj->position);
    return Range_ResetSweep();
}

/* 0x4611d0 */
uint32_t PlayerControl_ToggleVehicle(void)
{
    if (g_controlInputBits & 1) {
        return 0;
    }
    Sarge_ToggleVehicle();
    return 0;
}

/* 0x4611e0 */
uint32_t PlayerControl_ClearInputBits(void)
{
    g_controlInputBits = 0;
    return 0;
}

/* 0x4611f0 */
uint32_t ObjUntyped::Input_LoadBindingConfig(void)
{
    int32_t config_index = (int32_t)this;

    static const unsigned binding_byte[] = {2, 3, 0};
    const char *config_filename;
    uint8_t config_version;

    g_controlConfigIndex = (uint32_t)config_index;
    uint32_t chdir_result = ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();

    switch (config_index) {
    case 0: config_filename = g_defaultOneConfigFilename; break;
    case 1: config_filename = g_defaultTwoConfigFilename; break;
    case 2: config_filename = g_customConfigReadFilename; break;
    case 3: config_filename = g_joystickConfigReadFilename; break;
    default: return chdir_result;
    }

    uint32_t config_file = lib_fopen((uint32_t)(uintptr_t)config_filename, (uint32_t)(uintptr_t)s_rb);
    if (config_file == 0) {
        return ((struct ObjUntyped *)(config_index))->Input_WriteBindingConfig();
    }

    lib_fread((uint32_t)(uintptr_t)&config_version, 1, 1, config_file);
    if (config_version != g_bindingConfigVersion) {
        lib_fclose((int32_t)config_file);
        return ((struct ObjUntyped *)(config_index))->Input_WriteBindingConfig();
    }

    if (config_index == 3) {
        struct BindingConfigRecord *record = (struct BindingConfigRecord *)g_joystickBindingRows;
        int8_t binding_count;

        lib_fread((uint32_t)(uintptr_t)&binding_count, 1, 1, config_file);
        for (int i = 0; record->handler != 0 && i < binding_count; ++record, ++i) {
            uint8_t *key_ptr = &record->key_codes[0];
            lib_fread((uint32_t)(uintptr_t)key_ptr, 1, 1, config_file);
            lib_fread((uint32_t)(uintptr_t)&record->key_codes[1], 1, 1, config_file);

            if (*key_ptr != 0 && *key_ptr <= 8 && *key_ptr > (int8_t)g_joystickButtonCount) {
                *key_ptr = 0;
            }

            for (struct InputBinding *binding = g_joystickPollBindings; binding->handler != NULL; ++binding) {
                if ((uintptr_t)binding->handler == record->handler) {
                    binding->input_code = *key_ptr;
                    break;
                }
            }
        }
    } else {
        struct BindingConfigRecord *const tables[] = {
            (struct BindingConfigRecord *)g_sargeBindingRows,
            (struct BindingConfigRecord *)g_gameplayBindingRows,
        };
        uint8_t discarded_key;

        for (unsigned table = 0; table < sizeof(tables) / sizeof(tables[0]); ++table) {
            struct BindingConfigRecord *record = tables[table];
            int8_t binding_count;

            lib_fread((uint32_t)(uintptr_t)&binding_count, 1, 1, config_file);
            for (int i = 0; record->handler != 0 && i < binding_count; ++record, ++i) {
                uint8_t *key_ptr = &record->key_codes[binding_byte[config_index]];
                lib_fread((uint32_t)(uintptr_t)key_ptr, 1, 1, config_file);
                lib_fread((uint32_t)(uintptr_t)&discarded_key, 1, 1, config_file);
            }
        }

        lib_fread((uint32_t)(uintptr_t)&g_mouseDeltaRotate, 1, 1, config_file);
        lib_fread((uint32_t)(uintptr_t)&g_mouseTurret, 1, 1, config_file);
    }

    return lib_fclose((int32_t)config_file);
}

/* 0x461480 */
uint32_t ObjUntyped::Input_WriteBindingConfig(void)
{
    int32_t config_index = (int32_t)this;

    const struct BindingConfigRecord *joystick_records = g_joystickBindingRecords;
    const struct BindingConfigRecord *binding_record;
    int32_t has_report = 0;
    int8_t joystick_button_count = 0;
    int8_t sarge_key_count = 0;
    int8_t gameplay_key_count = 0;
    uint32_t config_file;
    uint32_t report_file;
    uint32_t close_result;
    int32_t binding_index;

    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();

    if (config_index == 3) {
        joystick_button_count = 0;
        if (joystick_records[0].handler != 0) {
            int8_t count_index = 0;
            do {
                count_index = (int8_t)(count_index + 1);
            } while (joystick_records[count_index].handler != 0);
            joystick_button_count = count_index;
        }

        config_file = lib_fopen((uint32_t)(uintptr_t)g_joystickConfigWriteFilename, (uint32_t)(uintptr_t)g_binaryWriteMode);
        if (config_file == 0) {
            return 0;
        }

        report_file = lib_fopen((uint32_t)(uintptr_t)g_joystickConfigReportFilename, (uint32_t)(uintptr_t)g_textWriteMode);
        if (report_file != 0) {
            has_report = 1;
        }
    } else {
        sarge_key_count = 0;
        if (g_sargeBindingRecords[0].handler != 0) {
            int8_t count_index = 0;
            do {
                count_index = (int8_t)(count_index + 1);
            } while (g_sargeBindingRecords[count_index].handler != 0);
            sarge_key_count = count_index;
        }

        gameplay_key_count = 0;
        if (g_gameplayBindingRecords[0].handler != 0) {
            int8_t count_index = 0;
            do {
                count_index = (int8_t)(count_index + 1);
            } while (g_gameplayBindingRecords[count_index].handler != 0);
            gameplay_key_count = count_index;
        }

        config_file = lib_fopen((uint32_t)(uintptr_t)g_customConfigWriteFilename, (uint32_t)(uintptr_t)g_binaryWriteMode);
        if (config_file == 0) {
            return 0;
        }

        report_file = lib_fopen((uint32_t)(uintptr_t)g_customConfigReportFilename, (uint32_t)(uintptr_t)g_textWriteMode);
        if (report_file != 0) {
            has_report = 1;
        }
    }

    lib_fwrite((uint32_t)(uintptr_t)&g_bindingConfigVersion, 1, 1, config_file);
    if (has_report != 0) {
        crt_fprintf((void *)(uintptr_t)report_file, g_configVersionFormat, (int32_t)(int8_t)g_bindingConfigVersion);
        lib_fflush((int32_t)report_file);
    }

    if (config_index == 3) {
        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_joystickButtonReportHeading);
            lib_fflush((int32_t)report_file);
        }

        lib_fwrite((uint32_t)(uintptr_t)&joystick_button_count, 1, 1, config_file);
        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_joystickButtonCountFormat, (int32_t)joystick_button_count);
            lib_fflush((int32_t)report_file);
        }

        binding_index = 0;
        binding_record = joystick_records;
        if (binding_record->handler != 0) {
            while (binding_index < (int32_t)joystick_button_count) {
                lib_fwrite((uint32_t)(uintptr_t)&binding_record->key_codes[0], 1, 1, config_file);
                if (has_report != 0) {
                    crt_fprintf((void *)(uintptr_t)report_file, g_joystickBindingLabelFormat, binding_index,
                                binding_record->label,
                                (uint32_t)binding_record->key_codes[0]);
                    lib_fflush((int32_t)report_file);
                }

                lib_fwrite((uint32_t)(uintptr_t)&binding_record->key_codes[1], 1, 1, config_file);
                if (has_report != 0) {
                    crt_fprintf((void *)(uintptr_t)report_file, g_fixedInputCodeFormat,
                                (uint32_t)binding_record->key_codes[1]);
                    lib_fflush((int32_t)report_file);
                }

                binding_record++;
                binding_index++;
                if (binding_record->handler == 0) {
                    break;
                }
            }
        }
    } else {
        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_sargeKeyReportHeading);
            lib_fflush((int32_t)report_file);
        }

        lib_fwrite((uint32_t)(uintptr_t)&sarge_key_count, 1, 1, config_file);
        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_sargeKeyCountFormat, (int32_t)sarge_key_count);
            lib_fflush((int32_t)report_file);
        }

        binding_index = 0;
        binding_record = g_sargeBindingRecords;
        if (binding_record->handler != 0) {
            while (binding_index < (int32_t)sarge_key_count) {
                lib_fwrite((uint32_t)(uintptr_t)&binding_record->key_codes[0], 1, 1, config_file);
                if (has_report != 0) {
                    uint32_t active_key_label = ((struct ObjUntyped *)((uint32_t)binding_record->key_codes[0]))->Input_GetKeyName();
                    crt_fprintf((void *)(uintptr_t)report_file, g_keyBindingLabelFormat, binding_index,
                                binding_record->label,
                                (uint32_t)binding_record->key_codes[0],
                                (const char *)(uintptr_t)active_key_label);
                    lib_fflush((int32_t)report_file);
                }

                lib_fwrite((uint32_t)(uintptr_t)&binding_record->key_codes[1], 1, 1, config_file);
                if (has_report != 0) {
                    uint32_t fixed_key_label = ((struct ObjUntyped *)((uint32_t)binding_record->key_codes[1]))->Input_GetKeyName();
                    crt_fprintf((void *)(uintptr_t)report_file, g_fixedKeyLabelFormat,
                                (uint32_t)binding_record->key_codes[1],
                                (const char *)(uintptr_t)fixed_key_label);
                    lib_fflush((int32_t)report_file);
                }

                binding_record++;
                binding_index++;
                if (binding_record->handler == 0) {
                    break;
                }
            }
        }

        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_gameplayKeyReportHeading);
            lib_fflush((int32_t)report_file);
        }

        lib_fwrite((uint32_t)(uintptr_t)&gameplay_key_count, 1, 1, config_file);
        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_gameplayKeyCountFormat, (int32_t)gameplay_key_count);
            lib_fflush((int32_t)report_file);
        }

        binding_index = 0;
        binding_record = g_gameplayBindingRecords;
        if (binding_record->handler != 0) {
            while (binding_index < (int32_t)gameplay_key_count) {
                lib_fwrite((uint32_t)(uintptr_t)&binding_record->key_codes[0], 1, 1, config_file);
                if (has_report != 0) {
                    uint32_t active_key_label = ((struct ObjUntyped *)((uint32_t)binding_record->key_codes[0]))->Input_GetKeyName();
                    crt_fprintf((void *)(uintptr_t)report_file, g_keyBindingLabelFormat, binding_index,
                                binding_record->label,
                                (uint32_t)binding_record->key_codes[0],
                                (const char *)(uintptr_t)active_key_label);
                    lib_fflush((int32_t)report_file);
                }

                lib_fwrite((uint32_t)(uintptr_t)&binding_record->key_codes[1], 1, 1, config_file);
                if (has_report != 0) {
                    uint32_t fixed_key_label = ((struct ObjUntyped *)((uint32_t)binding_record->key_codes[0]))->Input_GetKeyName();
                    crt_fprintf((void *)(uintptr_t)report_file, g_fixedKeyLabelFormat,
                                (uint32_t)binding_record->key_codes[1],
                                (const char *)(uintptr_t)fixed_key_label);
                    lib_fflush((int32_t)report_file);
                }

                binding_record++;
                binding_index++;
                if (binding_record->handler == 0) {
                    break;
                }
            }
        }

        if (has_report != 0) {
            crt_fprintf((void *)(uintptr_t)report_file, g_mouseDeltaRotateReportFormat, (int32_t)(int8_t)g_mouseDeltaRotate);
            crt_fprintf((void *)(uintptr_t)report_file, g_mouseTurretReportFormat, (int32_t)(int8_t)g_mouseTurret);
            lib_fflush((int32_t)report_file);
        }

        lib_fwrite((uint32_t)(uintptr_t)&g_mouseDeltaRotate, 1, 1, config_file);
        lib_fwrite((uint32_t)(uintptr_t)&g_mouseTurret, 1, 1, config_file);
    }

    close_result = lib_fclose((int32_t)config_file);
    if (has_report != 0) {
        close_result = lib_fclose((int32_t)report_file);
    }
    return close_result;
}

/* 0x461970 */
void ObjUntyped::Input_ApplyBindingPreset(void)
{
    int32_t preset_index = (int32_t)this;
    struct BindingPresetRow *entry;

    if (preset_index != 3) {
        entry = (struct BindingPresetRow *)g_sargeBindingRows;
        while (entry->handler != 0U) {
            if (preset_index == 0) {
                entry->active_key = entry->preset_one_key;
            } else if (preset_index == 1) {
                entry->active_key = entry->preset_two_key;
            } else {
                return;
            }
            entry++;
        }
        entry = (struct BindingPresetRow *)g_gameplayBindingRows;
        while (entry->handler != 0U) {
            if (preset_index == 0) {
                entry->active_key = entry->preset_one_key;
            } else if (preset_index == 1) {
                entry->active_key = entry->preset_two_key;
            } else {
                return;
            }
            entry++;
        }
        Input_RefreshKeyboardBindingRows(g_screen, 2U, 0);
        return;
    }

    entry = (struct BindingPresetRow *)g_joystickBindingRows;
    while (entry->handler != 0U) {
        entry->active_key = entry->preset_one_key;
        entry++;
    }
    Input_RefreshJoystickBindingRows(g_screen, 3U, 0);
}

/* 0x461a20 */
uint32_t ObjUntyped::Input_InstallKeyboardConfig(void)
{
    int32_t config_index = (int32_t)this;
    const struct BindingConfigRecord *binding_lists[2];
    struct InputBinding *targets[2];
    const char *config_label;
    const uint8_t *selected_key_ptr;
    int32_t list_index;
    int32_t i;

    g_controlConfigIndex = (uint32_t)config_index;
    switch (config_index) {
    case 0: config_label = g_defaultOneConfigLabel; break;
    case 1: config_label = g_defaultTwoConfigLabel; break;
    case 2: config_label = g_customConfigLabel; break;
    default: return (uint32_t)config_index - 2;
    }
    ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((uint32_t)(uintptr_t)g_configRegistryKey, (uint32_t)(uintptr_t)config_label, (uint32_t)strlen(config_label) + 1);

    binding_lists[0] = g_sargeBindingRecords;
    binding_lists[1] = g_gameplayBindingRecords;
    targets[0] = (struct InputBinding *)g_sargeBindings;
    targets[1] = (struct InputBinding *)g_gameplayBindings;
    for (list_index = 0; list_index < 2; list_index++) {
        const struct BindingConfigRecord *binding_record;
        for (binding_record = binding_lists[list_index]; binding_record->handler != 0; binding_record++) {
            struct InputBinding *binding;
            switch (config_index) {
            case 0: selected_key_ptr = &binding_record->key_codes[2]; break;
            case 1: selected_key_ptr = &binding_record->key_codes[3]; break;
            default: selected_key_ptr = &binding_record->key_codes[0]; break;
            }
            for (binding = targets[list_index]; binding->handler != 0; binding++) {
                if ((uintptr_t)binding->handler == binding_record->handler) {
                    binding->input_code = (*selected_key_ptr == binding_record->key_codes[1]) ? 0 : *selected_key_ptr;
                    break;
                }
            }
        }
    }
    return 0;
}

/* 0x461b60 */
void Keyboard_SyncBindingKeys(void)
{

    uint32_t *target_handler_ptr;
    uint32_t *sarge_handler_ptr;
    uint32_t *gameplay_handler_ptr;
    uint32_t sarge_handler;
    uint32_t gameplay_handler;

    uint32_t first_target_handler = g_firstSyncTargetHandler;
    if (first_target_handler == 0) {
        return;
    }

    uint32_t first_sarge_handler = g_firstSargeHandler;
    uint32_t first_gameplay_handler = g_firstGameplayHandler;

    target_handler_ptr = (uint32_t *)g_syncTargetHandlerColumn;

    do {
        if (first_sarge_handler != 0) {
            sarge_handler_ptr = (uint32_t *)g_sargeHandlerColumn;
            sarge_handler = first_sarge_handler;
            do {
                if (*target_handler_ptr == sarge_handler) {
                    ((uint8_t *)target_handler_ptr)[-4] = ((uint8_t *)sarge_handler_ptr)[-4];
                }
                sarge_handler_ptr += 6;
                sarge_handler = *sarge_handler_ptr;
            } while (sarge_handler != 0);
        }

        if (first_gameplay_handler != 0) {
            gameplay_handler_ptr = (uint32_t *)g_gameplayHandlerColumn;
            gameplay_handler = first_gameplay_handler;
            do {
                if (*target_handler_ptr == gameplay_handler) {
                    ((uint8_t *)target_handler_ptr)[-4] = ((uint8_t *)gameplay_handler_ptr)[-4];
                }
                gameplay_handler_ptr += 6;
                gameplay_handler = *gameplay_handler_ptr;
            } while (gameplay_handler != 0);
        }

        target_handler_ptr += 6;
    } while (*target_handler_ptr != 0);
}
