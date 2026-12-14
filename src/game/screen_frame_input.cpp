#include <windows.h>
#include <math.h>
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

/* 0x45bc00 */
uint32_t Input_LoadControlConfig(void)
{
    uint32_t config_buffer_size = 12;
    char config_text[12];
    int32_t config_index;

    Cursor_LoadColor();
    Mouse_LoadRightAction();
    Joystick_LoadEnabled();

    if (!((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)(uintptr_t)g_configRegistryKey, (uint32_t)(uintptr_t)config_text, (uint32_t)(uintptr_t)&config_buffer_size))
        config_index = 0;
    else if (strcmp(config_text, g_defaultOneConfigLabel) == 0)
        config_index = 0;
    else if (strcmp(config_text, g_defaultTwoConfigLabel) == 0)
        config_index = 1;
    else if (strcmp(config_text, g_customConfigLabel) == 0)
        config_index = 2;
    else
        config_index = 0;

    Joystick_SampleBaseline();
    ((struct ObjUntyped *)(3))->Input_LoadBindingConfig();
    ((struct ObjUntyped *)(0))->Input_LoadBindingConfig();
    ((struct ObjUntyped *)(1))->Input_LoadBindingConfig();
    ((struct ObjUntyped *)(2))->Input_LoadBindingConfig();
    ((struct ObjUntyped *)((char *)(uintptr_t)config_index))->Input_InstallKeyboardConfig();
    Keyboard_SyncBindingKeys();

    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)(uintptr_t)Screen_HandleKeyPress);
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ShowGdiSurface();
    Surface_ClearPrimary();

    g_screenImageLoaded = 0;
    ((struct ObjUntyped *)(0))->Screen_ChangeState();
    Cursor_ReleaseResources();
    return Cursor_LoadResources();
}

/* 0x45bda0 */
uint32_t Screen_Shutdown(void)
{
    ((struct ObjUntyped *)(0))->Screen_CallExitHandler();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(0);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0);
    if (g_screenImageLoaded != 0) {
        ((struct Image *)(g_screenImage))->Release();
    }
    if (g_screen != 0) {
        ((struct ObjUntyped *)(g_screen))->Screen_DestroyChildrenAndFree();
        g_screen = 0;
    }
    ((struct ObjUntyped *)(0xffffffff))->Screen_ChangeState();
    return (uint32_t)((struct ObjUntyped *)(g_mainFrame))->CMainFrame_ResumePresentation();
}

/* 0x45be00 */
int TitleScreenState_Handler0c(void)
{
	return 1;
}

/* 0x45be10 */
uint32_t Screen_UpdateFrame(void)
{
    Screen_RedrawAndRefresh();
    return 0;
}

/* 0x45be20 */
uint32_t Input_PollDevicesAndDispatch(void)
{
    ((struct ObjUntyped *)(1))->Mouse_DrainEvents();
    Keyboard_InstallAssignmentBindings();
    Keyboard_PollAssignmentPresses();
    Joystick_PollAxisAssignments();
    Screen_CallUpdateHandler();
    return 0;
}

/* 0x45be40 */
uint32_t AM_FASTCALL Screen_HandleKeyPress(int32_t virtual_key, int32_t key_pressed)
{
    uint32_t eax;
    int32_t pressed = key_pressed;
    int32_t key_code = virtual_key;
    uint32_t handled = 0;
    uint32_t screen_state;

    eax = Screen_GetStateIndex();
    screen_state = eax;

    if (pressed != 0) {
        eax = Screen_FindChildInputMode();
        if (eax == 0) {
            if (screen_state == 0xa || screen_state == 0xe) {
                Movie_StopActivePlayback();
                handled = 1;
            } else {
                if (key_code == 0x41) {
                    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ToggleRecordsMarked();
                    return 0;
                }
                if (key_code == 0x53) {
                    Game_ToggleTargetTrace();
                    return 0;
                }
                eax = ((struct Game *)(g_game))->GetState();
                if (eax == 2) {
                    Movie_StopActivePlayback();
                    return 0;
                }
                if (screen_state == 0) {
                    if (g_netConnection->lobby_connected == 0) {
                        ((struct ObjUntyped *)(1))->Screen_ChangeState();
                        return 1;
                    }
                    ((struct Game *)(g_game))->SetSubstate(NULL_SUB_STATE);
                    if (g_netConnection->is_host != 0) {
                        g_game->network_role = 1;
                        ((struct ObjUntyped *)(1))->Screen_ChangeState();
                        return 1;
                    }
                    g_game->network_role = 2;
                    ((struct ObjUntyped *)(1))->Screen_ChangeState();
                    return 1;
                }
                if (key_code == 0x1b) {
                    eax = Screen_UsesScreenInput();
                    if (eax == 0) {
                        eax = ((struct Game *)(g_game))->GetState();
                        if (eax != 5) {
                            ((struct ObjUntyped *)(1))->Screen_ChangeState();
                            ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
                            ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)Screen_HandleKeyPress);
                            ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ShowGdiSurface();
                            ((struct Game *)(g_game))->SetFlags(8);
                            if (g_game->network_role != 0) {
                                Net_BroadcastGameFlags(8, 1);
                            }
                            ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
                            return 0;
                        }
                    }
                }
            }
        }
    }

    return handled;
}

/* 0x45bff0 */
uint32_t Cheat_ClearBuffer(void)
{
    g_cheatBufferHead = 0;
    g_cheatBufferSecondWord = 0;
    g_cheatBufferThirdWord = 0;
    g_cheatBufferTailShort = 0;
    g_cheatBufferTailByte = 0;
    g_cheatBufferLength = 0;
    return 0;
}

struct CheatEntry4c5f10 {
    void (AM_FASTCALL *fn)(uint8_t, uint32_t);
    char *name;
};

/* 0x45c020 */
uint32_t AM_FASTCALL Cheat_ProcessKey(uint32_t key_code, int32_t key_pressed)
{
    if (key_pressed != 0 && lib_crt_isalnum((int)key_code) != 0) {
        if (g_cheatGate == 0U || g_game->network_role == 0 || g_game->draw_unoccupied_slot_icons != 0) {
            char *cheat_buf = (char *)g_cheatBuffer;
            char encoded_text[200];
            int8_t buffer_index = (int8_t)g_cheatBufferLength;
            int8_t next_length = (int8_t)(buffer_index + 1);
            int32_t cheat_index;
            const struct CheatEntry4c5f10 *cheat_entries = (const struct CheatEntry4c5f10 *)g_cheatEntries;

            cheat_buf[buffer_index] = (char)key_code;
            g_cheatBufferLength = (uint8_t)next_length;
            if (next_length >= 15) {
                Cheat_ClearBuffer();
            }

            {
                const char *copy_source = cheat_buf;
                char *copy_destination = encoded_text;
                while ((*copy_destination++ = *copy_source++) != '\0') {
                }
            }
            for (cheat_index = 0; cheat_index < 15; cheat_index++) {
                if (encoded_text[cheat_index] != '\0') {
                    encoded_text[cheat_index] = (char)(encoded_text[cheat_index] + 1);
                }
            }
            for (cheat_index = 0; cheat_index < 11; cheat_index++) {
                if (lib_stricmp(cheat_entries[cheat_index].name, encoded_text) == 0) {
                    lib_sprintf(encoded_text, g_cheatMessageFormat, cheat_buf);
                    Dashboard_AppendWrappedText(encoded_text, 0U);
                    cheat_entries[cheat_index].fn(0U, 0U);
                    Cheat_ClearBuffer();
                }
            }
        }
    }
    return 0U;
}

/* 0x45c120 */
uint32_t AM_STDCALL Game_RestoreInputOnClick(uint32_t click_x, uint32_t click_y)
{
    Overlay_Close(click_x, click_y);
    return 0;
}

/* 0x45c130 */
uint32_t AM_STDCALL InputHandlers_NopLButtonUp2(uint32_t unused_arg_1, uint32_t unused_arg_2)
{
	return 0;
}

/* 0x45c140 */
uint32_t AM_FASTCALL Game_RestoreInputOnKeyPress(uint32_t virtual_key, int32_t key_pressed)
{
    if (key_pressed != 0) {
        Overlay_Close(0, 0);
    }
    return key_pressed != 0;
}

/* 0x45c160 */
uint32_t AM_FASTCALL Game_RestoreInputOrToggleFlag(int32_t virtual_key, int32_t key_pressed)
{
    uint32_t handled = 0;
    if (key_pressed != 0) {
        if (virtual_key == 0x47) {
            uint8_t old_flag = g_overlayMarkersToggle;
            uint8_t new_flag = (old_flag == 0) ? 1 : 0;
            g_overlayMarkersToggle = new_flag;
            handled = 1;
        } else {
            Overlay_Close(0, 0);
            handled = 1;
        }
    }
    return handled;
}

/* 0x45c190 */
uint32_t CMainFrame_ClearHandlers(void)
{
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(0x0);
    return 0;
}

/* 0x45c1a0 */
uint32_t ScreenFrameInput_Nop1(void)
{
    return 0;
}

/* 0x45c1b0 */
uint32_t ScreenFrameInput_ReturnOne(void)
{
    return 1;
}

/* 0x45c1c0 */
uint32_t ScreenFrameInput_Nop2(void)
{
    return 0;
}

/* 0x45c1d0 */
uint32_t ScreenFrameInput_Nop3(void)
{
    return 0;
}

static const uint8_t k_ignored_virtual_keys[0x5c] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1
};

/* 0x45c1e0 */
uint32_t AM_FASTCALL Screen_FilterVirtualKey(uint32_t virtual_key, int32_t key_pressed)
{

    if (key_pressed == 0) {
        return 0;
    }
    if (Screen_FindChildInputMode() != 0) {
        return 0;
    }

    uint32_t filter_index = virtual_key - VK_RETURN;
    if (filter_index <= 0x5b && k_ignored_virtual_keys[filter_index] != 0) {
        return 0;
    }

    Screen_BeginNameEntry();
    return 1;
}

/* 0x45c2a0 */
uint32_t Screen_EnterWithGdiSurface(void)
{

    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0);
    IDirectDraw_FlipToGDISurface(g_directDraw);
    Surface_ClearPrimary();
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ShowGdiSurface();
    return ((struct ObjUntyped *)(0))->Screen_ChangeState();
}

/* 0x45c2e0 */
uint32_t Screen_LeaveAndDetach(void)
{
    uint32_t handler_result;
    handler_result = ((struct ObjUntyped *)(1))->Screen_CallExitHandler();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_ResumePresentation();
    return handler_result;
}

/* 0x45c300 */
uint32_t TestState_Handler0c(void)
{
    return 1;
}

typedef uint32_t (*am_u32_void_fn)(void);

/* 0x45c310 */
uint32_t Screen_DispatchFrame(void)
{
    return ((am_u32_void_fn)Screen_RedrawAndRefresh)();
}

/* 0x45c320 */
uint32_t Screen_DispatchInput(void)
{
    Screen_CallUpdateHandler();
    return 0;
}

/* 0x45c330 */
uint32_t ObjUntyped::Game_EnterStateWithPaletteAndAudio(uint32_t unused_arg_2, uint32_t unused_arg_3)
{
    uint32_t unused_ecx = (uint32_t)this;
    ((struct ObjUntyped *)(0xffffffff))->Screen_ChangeState();
    if (g_game->network_role == 0) {
        ((struct Game *)(g_game))->SetSubstate(PLAY_SUB_STATE);
    } else {
        ((struct Game *)(g_game))->SetSubstate(PLAY_SETUP_SUB_STATE);
    }
    if (((struct Game *)(g_game))->GetState() != 5) {
        ((struct Game *)(g_game))->SetState(GAME_PLAY_STATE);
    }
    ((struct ObjUntyped *)((uint32_t)g_explosionCatalogDirectory))->Palette_LoadFinal();
    return (uint32_t)Audio_OpenAndRestoreCategories();
}

/* 0x45c380 */
uint32_t ScreenFrameInput_ReturnZero(void)
{
    return 0;
}

/* 0x45c390 */
uint32_t AM_FASTCALL Screen_AcceptStatsOnReturn(int32_t virtual_key, int32_t key_pressed)
{
    uint32_t eax;
    eax = (uint32_t)g_screen;
    uint32_t handled;
    handled = 0;
    uint32_t key_code;
    key_code = (uint32_t)virtual_key;

    if (key_pressed == 0) {
        goto	end;
    }

    if (eax == 0) {
        goto	end;
    }

    eax = Screen_GetStateIndex();
    if (eax != 0x10) {
        goto	end;
    }

    if (key_code != 0xd) {
        goto	end;
    }

    eax = (uint32_t)g_game;
    uint32_t ecx;
    ecx = g_game->network_role;
    if (ecx != 0) {
        goto	continue_from_outcome;
    }

    ecx = g_game->state_context;
    if (ecx != 0) {
        goto	continue_from_outcome;
    }

    Mission_Retry();
    handled = 1;
    eax = handled;
    goto	end;

continue_from_outcome:
    Mission_ContinueFromOutcome();
    handled = 1;

end:
    eax = handled;
    return eax;
}

/* 0x45c3f0 */
uint32_t AM_FASTCALL Screen_LoadAndBlitImage(char *image_name, int32_t rebuild_palette)
{

    if (*image_name != 0) {
        if (g_screenImageLoaded != 0) {
            Screen_ReleaseImage();
        }

        if (rebuild_palette != 0) {
            Palette_LoadSystemPalette(image_name, (struct PalettePair *)(void *)&g_mainFrame->palette_objects);
        }

        Image_LoadBitmap((struct Image *)g_screenImage, (const char *)((uint32_t)(uintptr_t)image_name), 0x41);
        Image_BlitToPrimary((struct Image *)g_screenImage, 0, 0);
        g_screenImageLoaded = 1;
    }

    return (uint32_t)(uintptr_t)g_screenImage;
}

/* 0x45c450 */
uint32_t ObjUntyped::Screen_GetImageBounds(void)
{
    uint32_t image_bounds = (uint32_t)this;
    uint32_t result = Image_GetBounds((const struct Image *)g_screenImage,
                                (struct Bounds *)(uintptr_t)image_bounds);
    uint32_t success_mask = (uint32_t)(result == 0);
    return (uint32_t)(-(int32_t)success_mask) & (uint32_t)(uintptr_t)g_screenImage;
}

/* 0x45c470 */
void Screen_ReleaseImage(void)
{
    ((struct Image *)((struct Image *)g_screenImage))->Release();
    g_screenImageLoaded = 0x0;
}

/* 0x45c490 */
uint32_t AM_STDCALL Screen_ActivateControlAtPoint(uint16_t click_x, uint16_t click_y)
{
    uint16_t point[2];
    point[0] = click_x;
    point[1] = click_y;

    struct Control *obj = ((struct ObjUntyped *)((uint32_t)(uintptr_t)point))->Control_FindAtPoint();
    if (obj != 0) {
        return Control_SetState((struct Control *)(uintptr_t)obj, 2);
    }

    int32_t child_result = Screen_FindChildInputMode();
    if (child_result != 0) {
        return (uint32_t)((struct Control *)(NULL))->Player_ValidateEnteredName();
    }
    return 0;
}

/* 0x45c4e0 */
uint32_t AM_STDCALL InputHandlers_NopLButtonUp1(uint32_t unused_arg_1, uint32_t unused_arg_2)
{
    return 0x8;
}

/* 0x45c4f0 */
uint32_t ObjUntyped::Screen_UpdateHover(uint32_t x, uint32_t y)
{
    uint32_t unused_ecx = (uint32_t)this;
    POINTS point;
    struct Control *obj;
    uint32_t dispatch_result;
    (void)unused_ecx;

    dispatch_result = (uint32_t)Screen_FindChildInputMode();
    if (dispatch_result != 0) {
        return dispatch_result;
    }
    point.x = (SHORT)x;
    point.y = (SHORT)y;
    obj = ((struct ObjUntyped *)(&point))->Control_FindAtPoint();
    if (obj == NULL) {
        return ((struct ObjUntyped *)((uint32_t)(uintptr_t)&point))->Screen_ClearHoverOutsideControl();
    }
    dispatch_result = ((struct Control *)(obj))->GetState();
    if (dispatch_result != 0) {
        return dispatch_result;
    }
    return Control_SetState(obj, 1);
}

/* 0x45c550 */
uint32_t ObjUntyped::Resource_IsIntegerId(void)
{
    uint32_t resource_reference = (uint32_t)this;
    uint32_t is_resource = 0;
    uint16_t high_word = (uint16_t)(resource_reference >> 16);
    uint16_t low_word = (uint16_t)resource_reference;

    if (high_word == 0 && low_word != 0) {
        is_resource = 1;
    }

    return is_resource;
}
