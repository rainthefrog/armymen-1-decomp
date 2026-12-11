#include <windows.h>
#include <math.h>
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

#include "hybrid/107_handler.h"

/* 0x45bc00 */
uint32_t Input_LoadControlConfig_45bc00(void)
{
    AM_TRACE(0x45bc00);
    uint32_t size = 12;
    char value[12];
    int32_t config;

    Input_LoadCursorColor();
    Input_LoadMouseRight();
    Input_LoadJoystickOn();

    if (!((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)(uintptr_t)s_4c60e4, (uint32_t)(uintptr_t)value, (uint32_t)(uintptr_t)&size))
        config = 0;
    else if (strcmp(value, s_4c60d8) == 0)
        config = 0;
    else if (strcmp(value, s_4c60cc) == 0)
        config = 1;
    else if (strcmp(value, s_4c60c4) == 0)
        config = 2;
    else
        config = 0;

    Input_ReadJoystickState_4fe178();
    ((struct ObjUntyped *)(3))->Input_LoadKeyConfig();
    ((struct ObjUntyped *)(0))->Input_LoadKeyConfig();
    ((struct ObjUntyped *)(1))->Input_LoadKeyConfig();
    ((struct ObjUntyped *)(2))->Input_LoadKeyConfig();
    ((struct ObjUntyped *)((char *)(uintptr_t)config))->Input_SetControlConfig();
    Rows4d0be4_CopyByteFromMatchingRows();

    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0((uint32_t)(uintptr_t)HandlerTable4c5ee8_KeyCallback_45be40);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4088a0();
    DDraw_ColorFillPrimary();

    g_6a4de8 = 0;
    ((struct ObjUntyped *)(0))->Obj6a5944_CallStateHandler();
    Globals4fe3f8_ReleaseImageAndReleaseObj4fe49c();
    return Cursor_Init();
}

/* 0x45bda0 */
uint32_t Screen_ShutdownClearHandlersAndRelease(void)
{
    AM_TRACE(0x45bda0);
    ((struct ObjUntyped *)(0))->Obj6a5944_TailCallTableHandlerIfSet();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(0);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0(0);
    if (g_6a4de8 != 0) {
        ((struct Image *)(a_6a4df0))->Image_Release();
    }
    if (g_lobby != 0) {
        ((struct ObjUntyped *)(g_lobby))->Obj462740_ReleaseEntriesAndFree();
        g_lobby = 0;
    }
    ((struct ObjUntyped *)(0xffffffff))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4088c0();
    return 0;
}

/* 0x45be00 */
int TitleScreenState_Handler0c(void)
{
	AM_TRACE(0x45be00);
	return 1;
}

/* 0x45be10 */
uint32_t TitleScreenState_Frame(void)
{
    AM_TRACE(0x45be10);
    Obj6a5944_CallCallbackThenFn4206a0();
    return 0;
}

/* 0x45be20 */
uint32_t Input_PollDevicesThenCallObj6a5944Callback(void)
{
    AM_TRACE(0x45be20);
    ((struct ObjUntyped *)(1))->Input_ReadMouse();
    Set_g_4fe46c_ToAddr_4d0c98_4203f0();
    Input_PollKeyboardAnyKey();
    Input_PollJoystickAxesAndFireBoundKeys();
    Obj6a5944_CallCallback_463870();
    return 0;
}

/* 0x45be40 */
uint32_t AM_FASTCALL HandlerTable4c5ee8_KeyCallback_45be40(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45be40);
    uint32_t eax;
    int32_t esi = arg_2;
    int32_t ebx = arg_1;
    uint32_t ebp = 0;
    uint32_t edi;

    eax = Obj6a5944_GetStateIndex();
    edi = eax;

    if (esi != 0) {
        eax = Obj6a5944_ForEachChildUntilNonzero();
        if (eax == 0) {
            if (edi == 0xa || edi == 0xe) {
                Obj6a69a0_ClearFieldAndPostMessage();
                ebp = 1;
            } else {
                if (ebx == 0x41) {
                    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_409b10();
                    return 0;
                }
                if (ebx == 0x53) {
                    Flag4fe148_Toggle();
                    return 0;
                }
                eax = ((struct Game *)(g_game))->Game_GetState();
                if (eax == 2) {
                    Obj6a69a0_ClearFieldAndPostMessage();
                    return 0;
                }
                if (edi == 0) {
                    if (g_obj_4b4188->connected == 0) {
                        ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
                        return 1;
                    }
                    ((struct Game *)(g_game))->GameState_SetSubState(0);
                    if (g_obj_4b4188->is_host != 0) {
                        g_game->net_role = 1;
                        ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
                        return 1;
                    }
                    g_game->net_role = 2;
                    ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
                    return 1;
                }
                if (ebx == 0x1b) {
                    eax = Obj6a5944_IsStateInSet();
                    if (eax == 0) {
                        eax = ((struct Game *)(g_game))->Game_GetState();
                        if (eax != 5) {
                            ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
                            ((struct CMainFrame *)((int32_t)g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
                            ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((uint32_t)HandlerTable4c5ee8_KeyCallback_45be40);
                            ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4088a0();
                            ((struct Game *)(g_game))->Game_SetFlags(8);
                            if (g_game->net_role != 0) {
                                Net_SendPacket1_4254c0(8, 1);
                            }
                            ((struct ObjUntyped *)(1))->SetSubState_420610();
                            return 0;
                        }
                    }
                }
            }
        }
    }

    return ebp;
}

/* 0x45bff0 */
uint32_t Cheat_ClearBuffer(void)
{
    AM_TRACE(0x45bff0);
    g_cheatBuffer = 0;
    g_6a4ddc = 0;
    g_6a4de0 = 0;
    g_6a4de4 = 0;
    g_6a4de6 = 0;
    g_cheatBufferLength = 0;
    return 0;
}

struct CheatEntry4c5f10 {
    void (AM_FASTCALL *fn)(uint8_t, uint32_t);
    char *name;
};

/* 0x45c020 */
uint32_t AM_FASTCALL Cheat_ProcessKey(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45c020);
    if (arg_2 != 0 && fn_472b20((int)arg_1) != 0) {
        if (g_cheatEnabled == 0U || g_game->net_role == 0 || g_game->draw_unoccupied_slot_icons != 0) {
            char *cheat_buf = (char *)a_6a4dd8;
            char buf[200];
            int8_t pos = (int8_t)g_cheatBufferLength;
            int8_t next = (int8_t)(pos + 1);
            int32_t i;
            const struct CheatEntry4c5f10 *entries = (const struct CheatEntry4c5f10 *)a_4c5f10;

            cheat_buf[pos] = (char)arg_1;
            g_cheatBufferLength = (uint8_t)next;
            if (next >= 15) {
                Cheat_ClearBuffer();
            }

            {
                const char *src = cheat_buf;
                char *dst = buf;
                while ((*dst++ = *src++) != '\0') {
                }
            }
            for (i = 0; i < 15; i++) {
                if (buf[i] != '\0') {
                    buf[i] = (char)(buf[i] + 1);
                }
            }
            for (i = 0; i < 11; i++) {
                if (lib_stricmp(entries[i].name, buf) == 0) {
                    lib_sprintf(buf, s_4c60ec, cheat_buf);
                    Obj696eac_AddWrappedText(buf, 0U);
                    entries[i].fn(0U, 0U);
                    Cheat_ClearBuffer();
                }
            }
        }
    }
    return 0U;
}

/* 0x45c120 */
uint32_t AM_STDCALL HandlerTable4c5f98_LButtonDown_45c120(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45c120);
    Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0(arg_1, arg_2);
    return 0;
}

/* 0x45c130 */
uint32_t AM_STDCALL HandlerTable4c5f98_LButtonUp_Empty_45c130(uint32_t arg_1, uint32_t arg_2)
{
	AM_TRACE(0x45c130);
	return 0;
}

/* 0x45c140 */
uint32_t AM_FASTCALL HandlerTable4c5f98_KeyCallback_45c140(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45c140);
    if (arg_2 != 0) {
        Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0(0, 0);
    }
    return arg_2 != 0;
}

/* 0x45c160 */
uint32_t AM_FASTCALL HandlerTable4c5f98_KeyCallbackToggle_45c160(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45c160);
    uint32_t eax = 0;
    if (arg_2 != 0) {
        if (arg_1 == 0x47) {
            uint8_t cl = g_691958;
            uint8_t al = (cl == 0) ? 1 : 0;
            g_691958 = al;
            eax = 1;
        } else {
            Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0(0, 0);
            eax = 1;
        }
    }
    return eax;
}

/* 0x45c190 */
uint32_t CMainFrame_ClearHandlerTable_45c190(void)
{
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(0x0);
    return 0;
}

/* 0x45c1a0 */
uint32_t fn_45c1a0(void)
{
    AM_TRACE(0x45c1a0);
    return 0;
}

/* 0x45c1b0 */
uint32_t fn_45c1b0(void)
{
    AM_TRACE(0x45c1b0);
    return 1;
}

/* 0x45c1c0 */
uint32_t fn_45c1c0(void)
{
    AM_TRACE(0x45c1c0);
    return 0;
}

/* 0x45c1d0 */
uint32_t fn_45c1d0(void)
{
    AM_TRACE(0x45c1d0);
    return 0;
}

static const uint8_t k_vk_ignore_45c238[0x5c] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1
};

/* 0x45c1e0 */
uint32_t AM_FASTCALL Screen_OnVk_45c1e0(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45c1e0);

    if (arg_2 == 0) {
        return 0;
    }
    if (Obj6a5944_ForEachChildUntilNonzero() != 0) {
        return 0;
    }

    uint32_t offset = arg_1 - VK_RETURN;
    if (offset <= 0x5b && k_vk_ignore_45c238[offset] != 0) {
        return 0;
    }

    Obj6a5050_Init_468440();
    return 1;
}

/* 0x45c2a0 */
uint32_t DDraw_FlipToGDISurfaceAndColorFillPrimary_45c2a0(void)
{
    AM_TRACE(0x45c2a0);

    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0(0);
    IDirectDraw_FlipToGDISurface(g_4e2e40_ddraw);
    DDraw_ColorFillPrimary();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4088a0();
    return ((struct ObjUntyped *)(0))->Obj6a5944_CallStateHandler();
}

/* 0x45c2e0 */
uint32_t TestState_Leave(void)
{
    AM_TRACE(0x45c2e0);
    uint32_t result;
    result = ((struct ObjUntyped *)(1))->Obj6a5944_TailCallTableHandlerIfSet();
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4088c0();
    return result;
}

/* 0x45c300 */
uint32_t TestState_Handler0c(void)
{
    AM_TRACE(0x45c300);
    return 1;
}

typedef uint32_t (*am_u32_void_fn)(void);

/* 0x45c310 */
uint32_t GameStateTable4b3f78_Entry38_45c310(void)
{
    AM_TRACE(0x45c310);
    return ((am_u32_void_fn)Obj6a5944_CallCallbackThenFn4206a0)();
}

/* 0x45c320 */
uint32_t TestState_Handler14(void)
{
    AM_TRACE(0x45c320);
    Obj6a5944_CallCallback_463870();
    return 0;
}

/* 0x45c330 */
uint32_t ObjUntyped::GameState_EnterState5(uint32_t arg_2, uint32_t arg_3)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45c330);
    ((struct ObjUntyped *)(0xffffffff))->Obj6a5944_CallStateHandler();
    if (g_game->net_role == 0) {
        ((struct Game *)(g_game))->GameState_SetSubState(1);
    } else {
        ((struct Game *)(g_game))->GameState_SetSubState(2);
    }
    if (((struct Game *)(g_game))->Game_GetState() != 5) {
        ((struct Game *)(g_game))->Game_SetState(5);
    }
    ((struct ObjUntyped *)((uint32_t)a_4e2f59))->Palette_LoadFinal();
    Audio_OpenAndDispatchPendingFlags();
    return 0;
}

/* 0x45c380 */
uint32_t fn_45c380(void)
{
    AM_TRACE(0x45c380);
    return 0;
}

/* 0x45c390 */
uint32_t AM_FASTCALL ScreenStats_KeyCallback_45c390(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45c390);
    uint32_t eax;
    eax = (uint32_t)g_lobby;
    uint32_t esi;
    esi = 0;
    uint32_t edi;
    edi = (uint32_t)arg_1;

    if (arg_2 == 0) {
        goto	end;
    }

    if (eax == 0) {
        goto	end;
    }

    eax = Obj6a5944_GetStateIndex();
    if (eax != 0x10) {
        goto	end;
    }

    if (edi != 0xd) {
        goto	end;
    }

    eax = (uint32_t)g_game;
    uint32_t ecx;
    ecx = g_game->net_role;
    if (ecx != 0) {
        goto	call_465750;
    }

    ecx = g_game->field_0x020;
    if (ecx != 0) {
        goto	call_465750;
    }

    Game_SaveAsfAndCallMainFrame_465300();
    esi = 1;
    eax = esi;
    goto	end;

call_465750:
    Game_SetStateOrAdvanceMapEntry_465750();
    esi = 1;

end:
    eax = esi;
    return eax;
}

/* 0x45c3f0 */
uint32_t AM_FASTCALL Image6a4df0_LoadAndBlt_45c3f0(char *name, int32_t rebuild_palette)
{
    AM_TRACE(0x45c3f0);

    if (*name != 0) {
        if (g_6a4de8 != 0) {
            Image6a4df0_ReleaseAndClearLoaded();
        }

        if (rebuild_palette != 0) {
            InitSystemPalette(name, (struct GdiObjectPair *)(void *)&g_main_wnd->sub_0x0f0);
        }

        Image_Load((struct Image *)a_6a4df0, (const char *)((uint32_t)(uintptr_t)name), 0x41);
        Obj413050_BltToPrimary((struct Image *)a_6a4df0, 0, 0);
        g_6a4de8 = 1;
    }

    return (uint32_t)(uintptr_t)a_6a4df0;
}

/* 0x45c450 */
uint32_t ObjUntyped::Image6a4df0_GetBoundsOrNull(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45c450);
    uint32_t result = Image_GetBounds((const struct Image *)a_6a4df0,
                                (struct Box16 *)(uintptr_t)arg_1);
    uint32_t mask = (uint32_t)(result == 0);
    return (uint32_t)(-(int32_t)mask) & (uint32_t)(uintptr_t)a_6a4df0;
}

/* 0x45c470 */
void Image6a4df0_ReleaseAndClearLoaded(void)
{
    AM_TRACE(0x45c470);
    ((struct Image *)((struct Image *)a_6a4df0))->Image_Release();
    g_6a4de8 = 0x0;
}

/* 0x45c490 */
uint32_t AM_STDCALL Arr6a5058_SetStateOfObjAtPoint(uint16_t a1, uint16_t a2)
{
    AM_TRACE(0x45c490);
    uint16_t coords[2];
    coords[0] = a1;
    coords[1] = a2;

    struct Obj6a5050 *obj = ((struct ObjUntyped *)((uint32_t)(uintptr_t)coords))->Arr6a5058_FindFirstAcceptedBy45ed90();
    if (obj != 0) {
        return Obj6a5050_SetState((struct Obj6a5050 *)(uintptr_t)obj, 2);
    }

    int32_t res = Obj6a5944_ForEachChildUntilNonzero();
    if (res != 0) {
        return (uint32_t)((struct Obj6a5050 *)(NULL))->Obj6a5050_ValidateEnteredName();
    }
    return 0;
}

/* 0x45c4e0 */
uint32_t AM_STDCALL HandlerTable4c5ee8_LButtonUp_Empty_45c4e0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45c4e0);
    return 0x8;
}

/* 0x45c4f0 */
uint32_t ObjUntyped::HandlerTable4c5ee8_MouseMove_45c4f0(uint32_t arg_2, uint32_t arg_3)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45c4f0);
    POINTS point;
    struct Obj6a5050 *obj;
    uint32_t result;
    (void)arg_1;

    result = (uint32_t)Obj6a5944_ForEachChildUntilNonzero();
    if (result != 0) {
        return result;
    }
    point.x = (SHORT)arg_2;
    point.y = (SHORT)arg_3;
    obj = ((struct ObjUntyped *)(&point))->Arr6a5058_FindFirstAcceptedBy45ed90();
    if (obj == NULL) {
        return ((struct ObjUntyped *)((uint32_t)(uintptr_t)&point))->Obj6a5470_ResetIfPointOutside_45f690();
    }
    result = ((struct Obj6a5050 *)(obj))->Obj_GetField4_45e640();
    if (result != 0) {
        return result;
    }
    return Obj6a5050_SetState(obj, 1);
}

/* 0x45c550 */
uint32_t ObjUntyped::IsResourceId(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45c550);
    uint32_t result = 0;
    uint16_t high_word = (uint16_t)(arg_1 >> 16);
    uint16_t low_word = (uint16_t)arg_1;

    if (high_word == 0 && low_word != 0) {
        result = 1;
    }

    return result;
}
