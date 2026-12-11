#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/119_control.h"

/* 0x460af0 */
uint32_t MainWnd_PostClose_460af0(void)
{
    AM_TRACE(0x460af0);
    uint32_t r = Globals696eb4_ResetIfFlag4b8a88Set();
    if (r != 0) {
        return r;
    }
    struct GameWnd *wnd = g_main_wnd;
    HWND hwnd = wnd->hwnd;
    imp_PostMessageA(hwnd, 0x10, 0, 0);
    return r;
}

/* 0x460b10 */
uint32_t Control_Right(void)
{
    AM_TRACE(0x460b10);
    g_controlInputBits |= 0x20;
    return 0;
}

/* 0x460b20 */
uint32_t Control_Left(void)
{
    AM_TRACE(0x460b20);
    g_controlInputBits |= 0x10;
    return 0;
}

/* 0x460b30 */
uint32_t Control_Dive(void)
{
    AM_TRACE(0x460b30);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->vehicle != 0) {
        g_controlInputBits |= 2;
    } else {
        g_controlInputBits |= 0x202;
    }
    return 0;
}

/* 0x460b60 */
uint32_t Control_RollRight(void)
{
    AM_TRACE(0x460b60);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->vehicle != 0) {
        g_controlInputBits |= 0x80;
    } else {
        g_controlInputBits |= 0x220;
    }
    return 0;
}

/* 0x460b90 */
uint32_t Control_RollLeft(void)
{
    AM_TRACE(0x460b90);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    int val = (int)(obj->vehicle);
    if (val != 0) {
        g_controlInputBits |= 0x40;
    } else {
        g_controlInputBits |= 0x210;
    }
    return 0;
}

/* 0x460bc0 */
uint32_t Control_GunRight(void)
{
    AM_TRACE(0x460bc0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    int val = (int)(obj->vehicle);
    if (val != 0) {
        g_controlInputBits |= 0x80;
    } else {
        g_controlInputBits |= 0x20;
    }
    return 0;
}

/* 0x460bf0 */
uint32_t Control_GunLeft(void)
{
    AM_TRACE(0x460bf0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->vehicle != 0) {
        g_controlInputBits |= 0x40;
    } else {
        g_controlInputBits |= 0x10;
    }
    return 0;
}

/* 0x460c20 */
uint32_t Control_Forward(void)
{
    AM_TRACE(0x460c20);
    g_controlInputBits |= 2;
    return 0;
}

/* 0x460c30 */
uint32_t fn_460c30(void)
{
    AM_TRACE(0x460c30);
    g_controlInputBits |= 0x12;
    return 0;
}

/* 0x460c40 */
uint32_t fn_460c40(void)
{
    AM_TRACE(0x460c40);
    g_controlInputBits |= 0x22;
    return 0;
}

/* 0x460c50 */
uint32_t AM_FASTCALL Control_Back(uint32_t arg_1, uint8_t arg_2)
{
    AM_TRACE(0x460c50);
    uint32_t v = g_controlInputBits | 4;
    if ((arg_2 & 2) == 0) {
        v = g_controlInputBits | 0x40004;
    }
    g_controlInputBits = v;
    return 0;
}

/* 0x460c70 */
uint32_t AM_FASTCALL Control_KneelProne(uint32_t arg_1, uint8_t arg_2)
{
    AM_TRACE(0x460c70);
    if ((arg_2 & 6) != 0) {
        goto	label_4473a0;
    }
    return 0;

label_4473a0:
    return ArmySub124_UpdateFields6c70ByTable4b83b0Entry8_4473a0();
}

/* 0x460c80 */
uint32_t Control_Slow(void)
{
    AM_TRACE(0x460c80);
    g_controlInputBits |= 0x100;
    return 0;
}

/* 0x460c90 */
uint32_t SetBits_g_6a547c_460c90(void)
{
    AM_TRACE(0x460c90);
    g_controlInputBits |= 0x200;
    return 0;
}

/* 0x460ca0 */
uint32_t AM_FASTCALL Control_Fire(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x460ca0);
    (void)arg_1;
    int32_t eax = (int8_t)g_4b8a88;
    if (eax == 0) {
        if ((arg_2 & 1) != 0) {
            if ((arg_2 & 2) != 0) {
                g_controlInputBits |= 0x10000;
            }
            g_controlInputBits |= 1;
            return (uint32_t)g_controlInputBits;
        }
        return 0;
    }
    if (eax == 2) {
        if ((arg_2 & 1) != 0 && (arg_2 & 2) != 0) {
            return Obj696eac_ActivateAtPoint_440940();
        }
        return 0;
    }
    if ((arg_2 & 1) == 0 && (arg_2 & 2) != 0) {
        ArmySub124_Init6c70IfField2d0Zero();
        return ((struct ObjUntyped *)(1))->Control_FireDispatch_441000();
    }
    return (uint32_t)(eax - 2);
}

/* 0x460d00 */
uint32_t Control_MainWeapon(void)
{
    AM_TRACE(0x460d00);
    if ((g_controlInputBits & 1) == 0) {
        struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
        SetCurrentWeapon((struct Obj4490d0 *)((int32_t)obj), 0);
        Globals6969e0_Clear();
    }
    return 0;
}

/* 0x460d20 */
uint32_t Control_HeavyWeapon(void)
{
    AM_TRACE(0x460d20);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj == NULL || obj->vehicle != 0 || (g_controlInputBits & 1) != 0) {
        return 0;
    }
    SetCurrentWeapon(obj, 1);
    return Globals6969e0_Clear();
}

/* 0x460d50 */
uint32_t Control_SpecialItem(void)
{
    AM_TRACE(0x460d50);
    struct Obj4490d0 *p = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (p == NULL || p->vehicle != 0 || (g_controlInputBits & 1) != 0) {
        return 0;
    }
    SetCurrentWeapon(p, 2);
    return Globals6969e0_Clear();
}

/* 0x460d80 */
uint32_t Army_CycleWeaponSlotIfNotLocked(void)
{
    AM_TRACE(0x460d80);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->vehicle != 0) {
        return 0;
    }
    if (g_controlInputBits & 1) {
        return 0;
    }
    ((struct Obj4490d0 *)((int32_t)obj))->Army_CycleWeaponSlotUntilSet();
    Globals6969e0_Clear();
    return 0;
}

/* 0x460db0 */
uint32_t fn_460db0(void)
{
    AM_TRACE(0x460db0);
    g_controlInputBits |= 8;
    return 0;
}

/* 0x460dc0 */
uint32_t Control_Follow(void)
{
    AM_TRACE(0x460dc0);
    return Sarge_FollowIfActive_440d00();
}

/* 0x460dd0 */
uint32_t Control_Attack(void)
{
    AM_TRACE(0x460dd0);
    if (g_69195c == 0) {
        return 0;
    }
    if ((g_controlInputBits & 0x100) != 0) {
        return ((struct ObjUntyped *)(1))->Attack_RandText_440be0();
    }
    return ((struct ObjUntyped *)(0))->Attack_RandText_440be0();
}

/* 0x460e00 */
uint32_t Control_Defend(void)
{
    AM_TRACE(0x460e00);
    if (g_69195c == 0) {
        return 0;
    }
    if ((g_controlInputBits & 0x100) != 0) {
        return ((struct ObjUntyped *)(1))->DefendNow_AddTextAndSelectSlot_440c70();
    }
    return ((struct ObjUntyped *)(0))->DefendNow_AddTextAndSelectSlot_440c70();
}

/* 0x460e30 */
uint32_t Control_AttackNow(void)
{
    AM_TRACE(0x460e30);
    if (g_69195c == 0) {
        return 0;
    }
    ((struct ObjUntyped *)(1))->Attack_RandText_440be0();
    return 0;
}

/* 0x460e50 */
uint32_t Control_DefendNow(void)
{
    AM_TRACE(0x460e50);
    if (g_69195c == 0) {
        return 0;
    }
    ((struct ObjUntyped *)(1))->DefendNow_AddTextAndSelectSlot_440c70();
    return 0;
}

/* 0x460e70 */
uint32_t Control_Objective(void)
{
    AM_TRACE(0x460e70);
    ReleaseLoopedAudio_418aa0();
    Game_SetFlagsAndSendPacket_441ef0();
    return 0;
}

/* 0x460e80 */
uint32_t Control_ViewMap(void)
{
    AM_TRACE(0x460e80);
    return Map_ReleaseAndLoadImageThenInstallHandlerTable_441f70();
}

/* 0x460e90 */
uint32_t Control_Scroll(void)
{
    AM_TRACE(0x460e90);
    return Control_Scroll_Perform();
}

/* 0x460ea0 */
uint32_t Control_Chat(void)
{
    AM_TRACE(0x460ea0);
    return Control_ChatHandler();
}

/* 0x460eb0 */
uint32_t Control_AirParatroop(void)
{
    AM_TRACE(0x460eb0);
    return Army_AddTextSelectSlot_440d30();
}

/* 0x460ec0 */
uint32_t ObjUntyped::Control_AirRecon(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x460ec0);
    return ((struct ObjUntyped *)(self_))->AirRecon_QueueEventAtCursor_440e50();
}

/* 0x460ed0 */
uint32_t Control_AirStrike(void)
{
    AM_TRACE(0x460ed0);
    return AirStrike_AirSupportCheck_440dc0();
}

/* 0x460ee0 */
uint32_t Control_NextUnit(void)
{
    AM_TRACE(0x460ee0);
    return ArmySelection_SelectNextAndCenterViewport();
}

/* 0x460ef0 */
uint32_t Input_ToggleCursorColor(void)
{
    AM_TRACE(0x460ef0);
    uint32_t original = g_cursorColor;
    g_cursorColor = original == 0;
    return ((struct ObjUntyped *)(original))->Input_SaveCursorColor();
}

/* 0x460f10 */
uint32_t Input_ToggleMouseRight(void)
{
    AM_TRACE(0x460f10);
    uint32_t old = g_mouseRight;
    g_mouseRight = (uint32_t)(old == 0);
    return ((struct ObjUntyped *)(old))->Input_SaveMouseRight();
}

/* 0x460f30 */
uint32_t Input_LoadCursorColor(void)
{
    AM_TRACE(0x460f30);
    {
        uint8_t loc_10[16];
        uint32_t loc_14;
        loc_14 = 0x10;
        uint32_t result;

        result = ((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4d0da0, (uint32_t)loc_10, (uint32_t)&loc_14);
        if (result == 0) {
            ((struct ObjUntyped *)(0))->Input_SaveCursorColor();
        } else {
            const char *pc_v4 = s_4d0d98;
            uint8_t * pb_v3;
            pb_v3 = loc_10;
            uint8_t b_v1;
            uint32_t i_v2;

            do {
                b_v1 = *pb_v3;
                if (b_v1 != (uint8_t)*pc_v4) {
                    uint32_t b_v5;
                    b_v5 = (uint32_t)(b_v1 < (uint8_t)*pc_v4);
                    i_v2 = (1 - b_v5) - (uint32_t)(b_v5 != 0);
                    goto	LAB_00460f91;
                }
                if (b_v1 == 0) break;
                b_v1 = pb_v3[1];
                if (b_v1 != (uint8_t)pc_v4[1]) {
                    uint32_t b_v5;
                    b_v5 = (uint32_t)(b_v1 < (uint8_t)pc_v4[1]);
                    i_v2 = (1 - b_v5) - (uint32_t)(b_v5 != 0);
                    goto	LAB_00460f91;
                }
                pb_v3 += 2;
                pc_v4 += 2;
            } while (b_v1 != 0);
            i_v2 = 0;
LAB_00460f91:
            if (i_v2 == 0) {
                g_cursorColor = 1;
                return 0;
            }
        }
    }
    return 0;
}

/* 0x460fb0 */
uint32_t Input_LoadMouseRight(void)
{
    AM_TRACE(0x460fb0);
    {
        uint8_t buffer[16];
        uint32_t buf_len;
        buf_len = 0x10;
        uint32_t result;

        result = ((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4d0db0, (uint32_t)buffer, (uint32_t)&buf_len);
        if (result == 0) {
            ((struct ObjUntyped *)(0))->Input_SaveMouseRight();
        } else {
            const char *expected = s_4d0da8;
            uint8_t * current;
            current = buffer;
            uint8_t byte;
            uint32_t cmp_result;

            do {
                byte = *current;
                if (byte != (uint8_t)*expected) {
                    uint32_t is_less;
                    is_less = (uint32_t)(byte < (uint8_t)*expected);
                    cmp_result = (1 - is_less) - (uint32_t)(is_less != 0);
                    goto	LAB_00461011;
                }
                if (byte == 0) break;
                byte = current[1];
                if (byte != (uint8_t)expected[1]) {
                    uint32_t is_less;
                    is_less = (uint32_t)(byte < (uint8_t)expected[1]);
                    cmp_result = (1 - is_less) - (uint32_t)(is_less != 0);
                    goto	LAB_00461011;
                }
                current += 2;
                expected += 2;
            } while (byte != 0);
            cmp_result = 0;
LAB_00461011:
            if (cmp_result == 0) {
                g_mouseRight = 1;
                return 0;
            }
        }
    }
    return 0;
}

/* 0x461030 */
uint32_t ObjUntyped::Input_SaveCursorColor(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x461030);
    const char *pc_v3;
    uint32_t u_v2;
    const char *pc_v4;

    pc_v3 = s_4d0d98;
    if (g_cursorColor == 0) {
        pc_v3 = (const char *)a_4d0dbc;
    }
    u_v2 = 0xffffffff;
    pc_v4 = pc_v3;
    while (u_v2 != 0) {
        u_v2--;
        if (*pc_v4 == '\0') break;
        pc_v4++;
    }
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((unsigned int)(s_4d0da0), (uint32_t)pc_v3, ~u_v2);
    return 0;
}

/* 0x461070 */
uint32_t ObjUntyped::Input_SaveMouseRight(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x461070);
    const char *edx;
    if (g_mouseRight != 0) {
        edx = s_4d0da8;
    } else {
        edx = s_4d0dc0;
    }
    uint32_t ecx = 0xffffffff;
    const char *edi = edx;
    while (ecx != 0 && *edi != '\0') {
        ecx--;
        edi++;
    }
    if (ecx != 0 && *edi == '\0') {
        ecx--;
    }
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((unsigned int)(s_4d0db0), (unsigned int)(edx), ~ecx);
    return 0;
}

/* 0x4610b0 */
uint32_t Input_LoadJoystickOn(void)
{
    AM_TRACE(0x4610b0);
    {
        uint8_t buf[16];
        uint32_t size = 0x10;
        const uint8_t *p1;
        const uint8_t *p2;

        if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4d0dd0, (uint32_t)buf, (uint32_t)&size) == 0) {
            Input_SaveJoystickOn();
            return 0;
        }

        p1 = buf;
        p2 = (const uint8_t *)a_4d0dcc;
        while (*p1 == *p2 && *p1 != 0) {
            p1++;
            p2++;
        }
        g_joystickOn = (*p1 == *p2) ? 1u : 0u;
    }
    return 0;
}

/* 0x461140 */
uint32_t Input_SaveJoystickOn(void)
{
    AM_TRACE(0x461140);
    const char *val = (g_joystickOn != 0) ? (const char *)a_4d0dcc : (const char *)a_4d0ddc;
    uint32_t len = (uint32_t)(strlen(val) + 1);
    return ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((uint32_t)s_4d0dd0, (uint32_t)val, len);
}

/* 0x461180 */
uint32_t ObjUntyped::Game_HandleEscapeKey_KeyEntry_461180(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x461180);
    Game_HandleEscapeKey();
    return 0;
}

/* 0x4611a0 */
uint32_t Control_DropItem(void)
{
    AM_TRACE(0x4611a0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    int32_t slot = ((struct ObjUntyped *)(0))->ArmySub124_GetField2c4ByArmyIndex();

    Army_SendMsgType0x19ForSlot_4496b0(obj, slot, obj->field_0x004);
    return Globals6969e0_Clear();
}

/* 0x4611d0 */
uint32_t Control_EnterVehicle(void)
{
    AM_TRACE(0x4611d0);
    if (g_controlInputBits & 1) {
        return 0;
    }
    Sarge_EnterOrExitVehicle_418910();
    return 0;
}

/* 0x4611e0 */
uint32_t Set_g_6a547c_Zero_4611e0(void)
{
    AM_TRACE(0x4611e0);
    g_controlInputBits = 0;
    return 0;
}

/* 0x4611f0 */
uint32_t ObjUntyped::Input_LoadKeyConfig(void)
{
    int32_t config_id = (int32_t)this;
    AM_TRACE(0x4611f0);

    static const unsigned binding_byte[] = {2, 3, 0};
    const char *name;
    uint8_t version;

    g_controlConfigIndex = (uint32_t)config_id;
    uint32_t directory_result = ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();

    switch (config_id) {
    case 0: name = s_4d0e0c; break;
    case 1: name = s_4d0dfc; break;
    case 2: name = s_4d0df0; break;
    case 3: name = s_4d0de0; break;
    default: return directory_result;
    }

    uint32_t file = lib_fopen((uint32_t)(uintptr_t)name, (uint32_t)(uintptr_t)a_4abaf8);
    if (file == 0) {
        return ((struct ObjUntyped *)(config_id))->Input_WriteKeyConfig();
    }

    lib_fread((uint32_t)(uintptr_t)&version, 1, 1, file);
    if (version != g_4d0bc0) {
        lib_fclose((int32_t)file);
        return ((struct ObjUntyped *)(config_id))->Input_WriteKeyConfig();
    }

    if (config_id == 3) {
        struct InputBindingRecord *record = (struct InputBindingRecord *)a_4d0a40;
        int8_t count;

        lib_fread((uint32_t)(uintptr_t)&count, 1, 1, file);
        for (int i = 0; record->code != 0 && i < count; ++record, ++i) {
            uint8_t *key = &record->key_codes[0];
            lib_fread((uint32_t)(uintptr_t)key, 1, 1, file);
            lib_fread((uint32_t)(uintptr_t)&record->key_codes[1], 1, 1, file);

            if (*key != 0 && *key <= 8 && *key > (int8_t)g_4fe484) {
                *key = 0;
            }

            for (struct KeyBinding *binding = g_joy_bindings; binding->handler != NULL; ++binding) {
                if ((uintptr_t)binding->handler == record->code) {
                    binding->key = *key;
                    break;
                }
            }
        }
    } else {
        struct InputBindingRecord *const tables[] = {
            (struct InputBindingRecord *)a_4d0710,
            (struct InputBindingRecord *)a_4d0380,
        };
        uint8_t discard;

        for (unsigned table = 0; table < sizeof(tables) / sizeof(tables[0]); ++table) {
            struct InputBindingRecord *record = tables[table];
            int8_t count;

            lib_fread((uint32_t)(uintptr_t)&count, 1, 1, file);
            for (int i = 0; record->code != 0 && i < count; ++record, ++i) {
                uint8_t *key = &record->key_codes[binding_byte[config_id]];
                lib_fread((uint32_t)(uintptr_t)key, 1, 1, file);
                lib_fread((uint32_t)(uintptr_t)&discard, 1, 1, file);
            }
        }

        lib_fread((uint32_t)(uintptr_t)&g_4b8a94, 1, 1, file);
        lib_fread((uint32_t)(uintptr_t)&g_696eb8, 1, 1, file);
    }

    return lib_fclose((int32_t)file);
}

/* 0x461480 */
uint32_t ObjUntyped::Input_WriteKeyConfig(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x461480);

    const struct InputBindingRecord *joy_bindings = g_4d0a40_bindings;
    const struct InputBindingRecord *rec;
    int32_t has_txt = 0;
    int8_t joy_count = 0;
    int8_t sarge_count = 0;
    int8_t gameplay_count = 0;
    uint32_t file_cfg;
    uint32_t file_txt;
    uint32_t ret;
    int32_t idx;

    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();

    if (arg_1 == 3) {
        joy_count = 0;
        if (joy_bindings[0].code != 0) {
            int8_t c = 0;
            do {
                c = (int8_t)(c + 1);
            } while (joy_bindings[c].code != 0);
            joy_count = c;
        }

        file_cfg = lib_fopen((uint32_t)(uintptr_t)s_4d0f64, (uint32_t)(uintptr_t)a_4abb30);
        if (file_cfg == 0) {
            return 0;
        }

        file_txt = lib_fopen((uint32_t)(uintptr_t)s_4d0f50, (uint32_t)(uintptr_t)a_4d0f60);
        if (file_txt != 0) {
            has_txt = 1;
        }
    } else {
        sarge_count = 0;
        if (g_4d0710_bindings[0].code != 0) {
            int8_t c = 0;
            do {
                c = (int8_t)(c + 1);
            } while (g_4d0710_bindings[c].code != 0);
            sarge_count = c;
        }

        gameplay_count = 0;
        if (g_4d0380_bindings[0].code != 0) {
            int8_t c = 0;
            do {
                c = (int8_t)(c + 1);
            } while (g_4d0380_bindings[c].code != 0);
            gameplay_count = c;
        }

        file_cfg = lib_fopen((uint32_t)(uintptr_t)s_4d0f44, (uint32_t)(uintptr_t)a_4abb30);
        if (file_cfg == 0) {
            return 0;
        }

        file_txt = lib_fopen((uint32_t)(uintptr_t)s_4d0f38, (uint32_t)(uintptr_t)a_4d0f60);
        if (file_txt != 0) {
            has_txt = 1;
        }
    }

    lib_fwrite((uint32_t)(uintptr_t)&g_4d0bc0, 1, 1, file_cfg);
    if (has_txt != 0) {
        crt_fprintf((void *)(uintptr_t)file_txt, s_4d0f28, (int32_t)(int8_t)g_4d0bc0);
        lib_fflush((int32_t)file_txt);
    }

    if (arg_1 == 3) {
        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0f14);
            lib_fflush((int32_t)file_txt);
        }

        lib_fwrite((uint32_t)(uintptr_t)&joy_count, 1, 1, file_cfg);
        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0ef0, (int32_t)joy_count);
            lib_fflush((int32_t)file_txt);
        }

        idx = 0;
        rec = joy_bindings;
        if (rec->code != 0) {
            while (idx < (int32_t)joy_count) {
                lib_fwrite((uint32_t)(uintptr_t)&rec->key_codes[0], 1, 1, file_cfg);
                if (has_txt != 0) {
                    crt_fprintf((void *)(uintptr_t)file_txt, s_4d0ee0, idx,
                                rec->label,
                                (uint32_t)rec->key_codes[0]);
                    lib_fflush((int32_t)file_txt);
                }

                lib_fwrite((uint32_t)(uintptr_t)&rec->key_codes[1], 1, 1, file_cfg);
                if (has_txt != 0) {
                    crt_fprintf((void *)(uintptr_t)file_txt, s_4d0ed4,
                                (uint32_t)rec->key_codes[1]);
                    lib_fflush((int32_t)file_txt);
                }

                rec++;
                idx++;
                if (rec->code == 0) {
                    break;
                }
            }
        }
    } else {
        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0ec4);
            lib_fflush((int32_t)file_txt);
        }

        lib_fwrite((uint32_t)(uintptr_t)&sarge_count, 1, 1, file_cfg);
        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0ea8, (int32_t)sarge_count);
            lib_fflush((int32_t)file_txt);
        }

        idx = 0;
        rec = g_4d0710_bindings;
        if (rec->code != 0) {
            while (idx < (int32_t)sarge_count) {
                lib_fwrite((uint32_t)(uintptr_t)&rec->key_codes[0], 1, 1, file_cfg);
                if (has_txt != 0) {
                    uint32_t key_name = ((struct ObjUntyped *)((uint32_t)rec->key_codes[0]))->Input_KeyName();
                    crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e90, idx,
                                rec->label,
                                (uint32_t)rec->key_codes[0],
                                (const char *)(uintptr_t)key_name);
                    lib_fflush((int32_t)file_txt);
                }

                lib_fwrite((uint32_t)(uintptr_t)&rec->key_codes[1], 1, 1, file_cfg);
                if (has_txt != 0) {
                    uint32_t fixed_name = ((struct ObjUntyped *)((uint32_t)rec->key_codes[1]))->Input_KeyName();
                    crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e80,
                                (uint32_t)rec->key_codes[1],
                                (const char *)(uintptr_t)fixed_name);
                    lib_fflush((int32_t)file_txt);
                }

                rec++;
                idx++;
                if (rec->code == 0) {
                    break;
                }
            }
        }

        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e6c);
            lib_fflush((int32_t)file_txt);
        }

        lib_fwrite((uint32_t)(uintptr_t)&gameplay_count, 1, 1, file_cfg);
        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e4c, (int32_t)gameplay_count);
            lib_fflush((int32_t)file_txt);
        }

        idx = 0;
        rec = g_4d0380_bindings;
        if (rec->code != 0) {
            while (idx < (int32_t)gameplay_count) {
                lib_fwrite((uint32_t)(uintptr_t)&rec->key_codes[0], 1, 1, file_cfg);
                if (has_txt != 0) {
                    uint32_t key_name = ((struct ObjUntyped *)((uint32_t)rec->key_codes[0]))->Input_KeyName();
                    crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e90, idx,
                                rec->label,
                                (uint32_t)rec->key_codes[0],
                                (const char *)(uintptr_t)key_name);
                    lib_fflush((int32_t)file_txt);
                }

                lib_fwrite((uint32_t)(uintptr_t)&rec->key_codes[1], 1, 1, file_cfg);
                if (has_txt != 0) {
                    uint32_t fixed_name = ((struct ObjUntyped *)((uint32_t)rec->key_codes[0]))->Input_KeyName();
                    crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e80,
                                (uint32_t)rec->key_codes[1],
                                (const char *)(uintptr_t)fixed_name);
                    lib_fflush((int32_t)file_txt);
                }

                rec++;
                idx++;
                if (rec->code == 0) {
                    break;
                }
            }
        }

        if (has_txt != 0) {
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e34, (int32_t)(int8_t)g_4b8a94);
            crt_fprintf((void *)(uintptr_t)file_txt, s_4d0e1c, (int32_t)(int8_t)g_696eb8);
            lib_fflush((int32_t)file_txt);
        }

        lib_fwrite((uint32_t)(uintptr_t)&g_4b8a94, 1, 1, file_cfg);
        lib_fwrite((uint32_t)(uintptr_t)&g_696eb8, 1, 1, file_cfg);
    }

    ret = lib_fclose((int32_t)file_cfg);
    if (has_txt != 0) {
        ret = lib_fclose((int32_t)file_txt);
    }
    return ret;
}

/* 0x461970 */
void ObjUntyped::Input_SelectBindingByteAndRefreshRows(void)
{
    int32_t arg_1 = (int32_t)this;
    struct ControlBindingRow *entry;

    AM_TRACE(0x461970);
    if (arg_1 != 3) {
        entry = (struct ControlBindingRow *)a_4d0710;
        while (entry->field_0x000 != 0U) {
            if (arg_1 == 0) {
                entry->active = entry->preset_mode_byte;
            } else if (arg_1 == 1) {
                entry->active = entry->preset;
            } else {
                return;
            }
            entry++;
        }
        entry = (struct ControlBindingRow *)a_4d0380;
        while (entry->field_0x000 != 0U) {
            if (arg_1 == 0) {
                entry->active = entry->preset_mode_byte;
            } else if (arg_1 == 1) {
                entry->active = entry->preset;
            } else {
                return;
            }
            entry++;
        }
        Input_SetAllBindingRowTexts(g_lobby, 2U, 0);
        return;
    }

    entry = (struct ControlBindingRow *)a_4d0a40;
    while (entry->field_0x000 != 0U) {
        entry->active = entry->preset_mode_byte;
        entry++;
    }
    Input_SetAllBindingRowTexts_465be0(g_lobby, 3U, 0);
}

/* 0x461a20 */
uint32_t ObjUntyped::Input_SetControlConfig(void)
{
    int32_t config = (int32_t)this;
    AM_TRACE(0x461a20);
    const struct InputBindingRecord *lists[2];
    struct KeyBinding *targets[2];
    const char *name;
    const uint8_t *key;
    int32_t n;
    int32_t i;

    g_controlConfigIndex = (uint32_t)config;
    switch (config) {
    case 0: name = s_4c60d8; break;
    case 1: name = s_4c60cc; break;
    case 2: name = s_4c60c4; break;
    default: return (uint32_t)config - 2;
    }
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((uint32_t)(uintptr_t)s_4c60e4, (uint32_t)(uintptr_t)name, (uint32_t)strlen(name) + 1);

    lists[0] = g_4d0710_bindings;
    lists[1] = g_4d0380_bindings;
    targets[0] = (struct KeyBinding *)a_4d0500;
    targets[1] = (struct KeyBinding *)a_4d0110;
    for (n = 0; n < 2; n++) {
        const struct InputBindingRecord *rec;
        for (rec = lists[n]; rec->code != 0; rec++) {
            struct KeyBinding *binding;
            switch (config) {
            case 0: key = &rec->key_codes[2]; break;
            case 1: key = &rec->key_codes[3]; break;
            default: key = &rec->key_codes[0]; break;
            }
            for (binding = targets[n]; binding->handler != 0; binding++) {
                if ((uintptr_t)binding->handler == rec->code) {
                    binding->key = (*key == rec->key_codes[1]) ? 0 : *key;
                    break;
                }
            }
        }
    }
    return 0;
}

/* 0x461b60 */
void Rows4d0be4_CopyByteFromMatchingRows(void)
{
    AM_TRACE(0x461b60);

    uint32_t *baseA;
    uint32_t *baseB;
    uint32_t *baseC;
    uint32_t nodePtrB;
    uint32_t nodePtrC;

    uint32_t firstA = g_4d0be4;
    if (firstA == 0) {
        return;
    }

    uint32_t firstB = g_4d0504;
    uint32_t firstC = g_4d0114;

    baseA = (uint32_t *)a_4d0be4;

    do {
        if (firstB != 0) {
            baseB = (uint32_t *)a_4d0504;
            nodePtrB = firstB;
            do {
                if (*baseA == nodePtrB) {
                    ((uint8_t *)baseA)[-4] = ((uint8_t *)baseB)[-4];
                }
                baseB += 6;
                nodePtrB = *baseB;
            } while (nodePtrB != 0);
        }

        if (firstC != 0) {
            baseC = (uint32_t *)a_4d0114;
            nodePtrC = firstC;
            do {
                if (*baseA == nodePtrC) {
                    ((uint8_t *)baseA)[-4] = ((uint8_t *)baseC)[-4];
                }
                baseC += 6;
                nodePtrC = *baseC;
            } while (nodePtrC != 0);
        }

        baseA += 6;
    } while (*baseA != 0);
}
