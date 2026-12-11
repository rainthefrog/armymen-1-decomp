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

#include "hybrid/044_state.h"

/* 0x423a20 */
void Game_StaticInit(void)
{
    AM_TRACE(0x423a20);
    Game_ConstructStatic();
    Game_RegisterStaticDestructor();
}

/* 0x423a30 */
void Game_ConstructStatic(void)
{
    AM_TRACE(0x423a30);
    ((struct Game *)(g_game_instance))->Game_Construct();
}

/* 0x423a40 */
void Game_RegisterStaticDestructor(void)
{
    AM_TRACE(0x423a40);
    crt_atexit(Game_DestroyStatic);
}

/* 0x423a50 */
void Game_DestroyStatic(void)
{
    AM_TRACE(0x423a50);
    ((struct Game *)(g_game_instance))->Game_Destruct();
}

/* 0x423a60 */
struct Game * Game::Game_Construct(void)
{
    struct Game * game = this;
    AM_TRACE(0x423a60);
    ((struct ObjUntyped *)(&game->map_name))->CString_Construct();
    ((struct ObjUntyped *)(&game->string_5c))->CString_Construct();
    game->prev_state = 0;
    ((struct Game *)(game))->Game_SetState(GAME_INIT_STATE);
    game->music_enabled = 1;
    game->voice_enabled = 1;
    game->sfx_enabled = 1;
    game->map_loaded = 0;
    game->flags = 0;
    game->input_delay = 0;
    game->on_input_delay_done = NULL;
    game->field_0x018 = 0;
    game->boot_camp_active = 0;
    game->has_capture_game_entry = 0;
    ((struct ObjUntyped *)(&game->map_name))->CString_AssignSz(s_4b414c);
    game->net_role = 0;
    game->record_id = 0;
    game->sub_record_id = 0;
    game->key = 0;
    game->sub_state = 0;
    g_505c6c = 0;
    return game;
}

/* 0x423b60 */
void Game::Game_ToggleField24(void)
{
    struct Game * game = this;
    AM_TRACE(0x423b60);
    game->music_enabled ^= 1;
    if (game->music_enabled == 0)
        Table4d8108_MuteFlag8Entries();
    else
        Table4d8108_RestoreFlag8EntriesVolume();
}

/* 0x423b80 */
void Game::Game_ToggleField28(void)
{
    struct Game * game = this;
    AM_TRACE(0x423b80);
    game->voice_enabled ^= 1;
    if (game->voice_enabled == 0)
        Table4d8108_MuteFlag4Entries();
    else
        Audio_ReapplyVolumeToFlaggedEntries();
}

/* 0x423ba0 */
uint32_t Game::Game_ToggleMute_423ba0(void)
{
    struct Game * game = this;
    AM_TRACE(0x423ba0);
    game->sfx_enabled ^= 1;
    if (game->sfx_enabled == 0) {
        uint32_t enabled = g_audioOpen;
        Table4d8108_MuteFlag1Entries();
        return enabled != 0 ? g_4e2140 : 0;
    }
    return Table4d8108_RestoreFlag1EntriesVolume();
}

/* 0x423bc0 */
uint32_t Game::Game_SetFlags(uint32_t bits)
{
    struct Game * game = this;
    AM_TRACE(0x423bc0);
    game->flags |= bits;
    return game->flags;
}

/* 0x423be0 */
uint32_t Game::Game_ClearFlags(uint32_t bits)
{
    struct Game * game = this;
    AM_TRACE(0x423be0);
    game->flags &= ~bits;
    return game->flags;
}

/* 0x423c00 */
uint32_t Game::Game_GetFlags(void)
{
    struct Game * game = this;
    AM_TRACE(0x423c00);
    return game->flags;
}

/* 0x423c10 */
void Game::GameState_RunHandler(void)
{
    struct Game * game = this;
    AM_TRACE(0x423c10);
    if (game->frame_handler == NULL)
        return;
    void * wnd = (void *)((struct ObjUntyped *)(g_main_wnd))->CMainFrame_GetWindowHandle();
    if ((void *)imp_GetFocus() == wnd)
        game->frame_handler();
}

/* 0x423c40 */
void Game::Game_CallHandler14(void)
{
    struct Game * game = this;
    AM_TRACE(0x423c40);
    if (game->handler_14 != NULL)
        (((struct Game *)(game))->*(game->handler_14))();
}

/* 0x423c50 */
void Game::Game_TickCountdown(void)
{
    struct Game * game = this;
    AM_TRACE(0x423c50);
    if (game->countdown_ms != 0)
        game->countdown_ms -= (int)game->frame_delta_ms;
}

/* 0x423c60 */
void Game::Game_SetState(int state)
{
    struct Game * game = this;
    AM_TRACE(0x423c60);
    ((struct Game *)(game))->Game_SetFlags(GAME_FLAG_SETSTATE_RUNNING);
    game->prev_state = game->state;
    game->state = state;
    if (state >= GAME_STATE_COUNT)
        game->state = 0;

    if (game->prev_state >= GAME_STATE_COUNT) {
        game->prev_state = 0;
    } else {
        const struct GameStateHandlers *old = &g_game_state_handlers[game->prev_state];
        if (old->leave != NULL)
            old->leave(game->state);
    }

    const struct GameStateHandlers *cur = &g_game_state_handlers[game->state];
    game->handler_0c = cur->handler_0c;
    game->frame_handler = cur->frame_handler;
    game->handler_14 = cur->handler_14;
    if (game->state >= GAME_STATE_COUNT) {
        game->state = 0;
        return;
    }
    if (cur->enter != NULL)
        cur->enter(game->prev_state);
    ((struct Game *)(g_game))->Game_ClearFlags(GAME_FLAG_SETSTATE_RUNNING);
}

/* 0x423d00 */
int Game::Game_GetState(void)
{
    struct Game * game = this;
    AM_TRACE(0x423d00);
    return game->state;
}

/* 0x423d10 */
int Game::Game_GetPrevState(void)
{
    struct Game * game = this;
    AM_TRACE(0x423d10);
    return game->prev_state;
}

/* 0x423d20 */
const char * AM_FASTCALL GameState_Name(int state)
{
    AM_TRACE(0x423d20);
    return g_game_state_names[state];
}

static void leave_sub_state(int sub_state)
{
    switch ((unsigned)sub_state) {
    case PLAY_SUB_STATE:
        fn_427260_GetTickCount();
        State69dbcc_FreeAll_424960();
        ((am_fn_ecx)PlayState_DrawFrame_424ab0)(0);
        DDraw_BltBackToPrimary();
        break;
    case PLAY_SETUP_SUB_STATE:
        Obj696eac_SubmitTextEntryIfPresent_443780();
        break;
    case PLAY_OPTIONS_SUB_STATE:
        G6a5944_ReleaseAndClear();
        break;
    case STAT_SUB_STATE:
        GameState_ResetScreenAndInstallHandlerTableBySubState();
        break;
    }
}

static void enter_sub_state(int sub_state)
{
    switch ((unsigned)sub_state) {
    case PLAY_SUB_STATE:
        ((struct ObjUntyped *)(0))->SetSubState_420610();
        Input_ReadJoystickState_4fe178();
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(g_data_4d0090);
        g_key_bindings = g_key_bindings_4d0c98;
        g_key_bindings_saved = NULL;
        g_4b8a88 = 0;
        g_696eb4 = 1;
        if (g_game->sub_state != PLAY_OPTIONS_SUB_STATE) {
            if (g_game->net_role == 0)
                Game_InitStatsAndEvents_424910();
            Set_g_6a547c_Zero_4611e0();
            PlaySubState_DispatchStartupEvent_424930();
            if (g_game->net_role == 0) {
                uint16_t value = Rec4fe4c0_GetEntryWord6ByGameStateKeys();
                ((struct ObjUntyped *)(0))->Army_GetObj4490d0()->field_0x298 = value;
            }
        }
        ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_ResetTimers_4271e0();
        break;
    case PLAY_SETUP_SUB_STATE:
        ((struct ObjUntyped *)(0))->SetSubState_420610();
        g_4e2e10 = 4;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(g_data_4d00b8);
        g_key_bindings = g_key_bindings_4d0c88;
        g_key_bindings_saved = NULL;
        Set_g_6a547c_Zero_4611e0();
        Game_InitStatsAndEvents_424910();
        g_4b8a88 = 1;
        break;
    case PLAY_OPTIONS_SUB_STATE:
        ScreenPlayOptions_Enter();
        break;
    case STAT_SUB_STATE:
        GameState_EnterStatSubState();
        break;
    }
}

/* 0x423d30 */
void Game::GameState_SetSubState(int sub_state)
{
    struct Game * game = this;
    AM_TRACE(0x423d30);
    leave_sub_state(game->sub_state);
    enter_sub_state(sub_state);
    game->prev_sub_state = game->sub_state;
    game->sub_state = sub_state;
}

/* 0x423ed0 */
int Game::GameState_GetSubState(void)
{
    struct Game * game = this;
    AM_TRACE(0x423ed0);
    return game->sub_state;
}

/* 0x423ee0 */
int Game::GameState_GetPrevSubState(void)
{
    struct Game * game = this;
    AM_TRACE(0x423ee0);
    return game->prev_sub_state;
}

/* 0x423ef0 */
const char * AM_FASTCALL GameState_SubStateName(int sub_state)
{
    AM_TRACE(0x423ef0);
    return g_sub_state_names[sub_state];
}

/* 0x423f00 */
intptr_t Game::Game_CallHandler0c(void)
{
    struct Game * game = this;
    AM_TRACE(0x423f00);
    if (game->handler_0c != NULL)
        return (((struct Game *)(game))->*(game->handler_0c))();
    return (intptr_t)game;
}

/* 0x423f20 */
void Game::Game_Nop_423f20(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x423f20);
}

/* 0x423f30 */
void fn_423f30(void)
{
    AM_TRACE(0x423f30);
    Net_InitPacketDescriptors();
    ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_QueryIntoGrowableBuffer();
}

/* 0x423f40 */
void AM_FASTCALL NullState_Enter(int prev_state)
{
    (void)prev_state;
    AM_TRACE(0x423f40);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(NULL);
}

/* 0x423f50 */
void AM_FASTCALL NullState_Leave(int next_state)
{
    (void)next_state;
    AM_TRACE(0x423f50);
}

/* 0x423f60 */
int Game::NullState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x423f60);
    return 1;
}

/* 0x423f70 */
void NullState_Frame(void)
{
    AM_TRACE(0x423f70);
}

/* 0x423f80 */
void Game::NullState_Handler14(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x423f80);
}

/* 0x423f90 */
void AM_FASTCALL InitState_Enter(int prev_state)
{
    (void)prev_state;
    AM_TRACE(0x423f90);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(NULL);
}

/* 0x423fa0 */
void AM_FASTCALL InitState_Leave(int next_state)
{
    (void)next_state;
    AM_TRACE(0x423fa0);
}

/* 0x423fb0 */
int Game::InitState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x423fb0);
    return 1;
}

/* 0x423fc0 */
void InitState_Frame(void)
{
    AM_TRACE(0x423fc0);
}

/* 0x423fd0 */
void Game::InitState_Handler14(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x423fd0);
}

/* 0x423fe0 */
void AM_FASTCALL PlayState_Enter(int prev_state)
{
    (void)prev_state;
    AM_TRACE(0x423fe0);
    g_game->in_play_enter = 1;
    ((struct GdiObjectPair *)(g_main_wnd->sub_0x0f0))->Palette_SetCurrent();
    Copy_40c5d0();
    Set_g_696eb4_43ea90();
    ((struct MapView *)(g_obj_691960))->Obj691960_UpdateEntryFlags_439080();
    DDraw_ClearBuffers();
    Audio_OpenAndDispatchPendingFlags();
    if (g_game->net_role != 0) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x4000);
        Net_SendPacket1_4254c0(0, 0x4000);
        Net_SendPacket1_4254c0(0, 0x4000);
        ((struct Game *)(g_game))->Game_ClearFlags(8);
        Net_SendPacket1_4254c0(0, 8);
    }
    g_game->in_play_enter = 0;
}

/* 0x424080 */
void AM_FASTCALL PlayState_Leave(int next_state)
{
    (void)next_state;
    AM_TRACE(0x424080);
    State69dbcc_FreeAll_424960();
    FreeBuf6a5944AndReleaseGlobals();
    Globals6a5638_ReleaseImagesAndReset();
    PlayState_FreeResources_424500();
    Table67b498_FreeAllEntryBuffers();
    Global6969e0_Zero_43e650();
    Obj696eac_Free();
    ((struct ObjUntyped *)(g_obj_691960))->Obj691960_ReleaseImageAndFree();
    g_obj_691960 = NULL;
    RecArrays_FreeAllLists();
    Nop_415dc0();
    Armies_FreeAllWithBufs_418b00();
    Lists691968_FreeAllNodesThenTable691a00();
    Map_ClearFlagsAndFreeBuffers();
    PlayState_FreeAllBuffersAndTables();
    StrSlots_FreeAll_40e7b0();
    if (g_4bcd04 != 0)
        ObjectsDat_Release();
    Globals4e2e18_CopyTo4e2e00_40c600();
}

/* 0x4240f0 */
int Game::PlayState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x4240f0);
    return Load_RunInitStagesWithProgress();
}

/* 0x424100 */
void PlayState_Frame(void)
{
    AM_TRACE(0x424100);
    switch ((unsigned)g_game->sub_state) {
    case PLAY_SUB_STATE:
    case PLAY_SETUP_SUB_STATE:
        ((am_fn_ecx)PlayState_DrawFrame_424ab0)(1);
        if (Obj6a5944_IsStateInSet() != 0)
            Obj6a5944_CallCallbackThenFn4206a0();
        break;
    case PLAY_OPTIONS_SUB_STATE:
    case STAT_SUB_STATE:
        Obj6a5944_CallCallbackThenFn4206a0();
        break;
    }
}

static void use_temporary_bindings(void)
{
    if (g_key_bindings != g_key_bindings_4d0ca8)
        g_key_bindings_saved = g_key_bindings;
    g_key_bindings = g_key_bindings_4d0ca8;
}

static void restore_bindings(void)
{
    if (g_key_bindings_saved != NULL) {
        g_key_bindings = g_key_bindings_saved;
        g_key_bindings_saved = NULL;
    }
}

static void select_bindings_by_flags(void)
{
    if (((struct Game *)(g_game))->Game_GetFlags() != 0)
        use_temporary_bindings();
    else
        restore_bindings();
}

static void input_any_key(int use_temporary_list)
{
    ((struct ObjUntyped *)(1))->Input_ReadMouse();
    if (use_temporary_list)
        use_temporary_bindings();
    Input_PollKeyboardAnyKey();
    Input_PollJoystickAxesAndFireBoundKeys();
    Obj6a5944_CallCallback_463870();
}

/* 0x424150 */
void Game::PlayState_Input(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x424150);
    g_mouse_dx = 0;
    g_mouse_dy = 0;
    switch ((unsigned)g_game->sub_state) {
    case PLAY_SUB_STATE:
        if (Obj6a5944_IsStateInSet() != 0) {
            input_any_key(1);
            return;
        }
        select_bindings_by_flags();
        ((struct ObjUntyped *)(0))->Input_ReadMouse();
        Input_PollKeyboardBindings();
        Input_DispatchJoystickBindings();
        PlayState_UpdateFrame();
        return;
    case PLAY_SETUP_SUB_STATE:
        if (Obj6a5944_IsStateInSet() != 0) {
            input_any_key(0);
            return;
        }
        ((struct ObjUntyped *)(0))->Input_ReadMouse();
        select_bindings_by_flags();
        Input_PollKeyboardBindings();
        Input_DispatchJoystickBindings();
        if (((struct Game *)(g_game))->Game_GetFlags() == 0)
            PlayState_ScrollViewportAndRefreshWidgets_424b80();
        return;
    case PLAY_OPTIONS_SUB_STATE:
    case STAT_SUB_STATE:
        ((struct ObjUntyped *)(0))->Input_ReadMouse();
        Obj6a5944_CallCallback_463870();
        return;
    }
}

/* 0x4242c0 */
void AM_FASTCALL InitPlayState_Enter(int prev_state)
{
    (void)prev_state;
    AM_TRACE(0x4242c0);
    if (g_obj_4b4188->net_session_active != 0) {
        ((struct Game *)(g_game))->Game_SetFlags(0x4000);
        Net_SendPacket1_4254c0(1, 0x4000);
        g_obj_4b4188->field_0x2ac = 0;
        ((struct ObjUntyped *)(0))->Obj4b4188_StoreSlotAndSendPacket_425630();
    }
    Table4d8108_MuteActiveCategories();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    Screens_LoadImageOrTitleLegal();
    Block4f7808_ZeroFill();
    ((am_fn_ecx_edx)(void *)am_fnaddr_of(&ObjUntyped::Map_Load))((intptr_t)g_game->map_name.data, (intptr_t)g_game);
    Progress_DrawBar_441990(0x258, LOAD_PROGRESS_TOTAL);
    ((struct ObjUntyped *)(g_obj_4e2f59))->Ai_ResetAndLoadDefaults();
    Progress_DrawBar_441990(0x3e8, LOAD_PROGRESS_TOTAL);
    Table4f7330_LoadFromTable4fe9f4();
    Obj4b4188_FillTable4f75e8FromArray218Slots_418bc0();
    Grid691a00_Init();
    Rec4e30ec_Reallocate_40a140();
    Objects_InitSlotTablesAndTwoLists();
    Army_InitAllSlots_4199e0();
    Objs4e30ec_BuildPerArmyPointerArrays();
    ClearForKeyWhereArmyFieldZero_40e700();
    Script_RegisterGameObjects();
    g_obj_691960 = Obj4385d0_AllocBuildEntryList();
    Obj696eac_CreateForSelectedRecordTable();
    Globals6969e0_Init();
    ObjE4Table67b498_ClearAndCreateAll_434930();
    Progress_DrawBar_441990(0x514, LOAD_PROGRESS_TOTAL);
    Load_RunInitStagesWithProgress();
    LoadObjects_Misc_airs();
    Map_InitCellGridState();
    Progress_DrawBar_441990(0x4268, LOAD_PROGRESS_TOTAL);
    Map_BuildCellPositionTable_40db10();
    g_game->map_loaded = 1;
    Progress_DrawBar_441990(0x4a38, LOAD_PROGRESS_TOTAL);
    ((struct Game *)(g_game))->GameState_SetSubState(g_game->net_role != 0 ? PLAY_SETUP_SUB_STATE : PLAY_SUB_STATE);
    ((struct Game *)(g_game))->Game_SetState(GAME_PLAY_STATE);
    if (g_game->net_role == 0) {
        g_game->input_delay = 2;
        g_game->on_input_delay_done = Game_SetFlagsAndSendPacket_441ef0;
    }
}

/* 0x424430 */
void AM_FASTCALL InitPlayState_Leave(int next_state)
{
    (void)next_state;
    AM_TRACE(0x424430);
}

/* 0x424440 */
int Game::InitPlayState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x424440);
    return 1;
}

/* 0x424450 */
void fn_424450(void)
{
    AM_TRACE(0x424450);
}

/* 0x424460 */
void InitPlayState_Frame(void)
{
    AM_TRACE(0x424460);
}

/* 0x424470 */
void Game::InitPlayState_Handler14(void)
{
    struct Game * game = this;
    (void)game;
    AM_TRACE(0x424470);
}

/* 0x424480 */
uint32_t Load_RunInitStagesWithProgress(void)
{
    AM_TRACE(0x424480);
    Map_LoadTileFileAndInitOnce();
    Progress_DrawBar_441990((int)((void *)0xce4), (int)((void *)0x4e20));
    LoadObjects_CallLoaderSequence();
    Progress_DrawBar_441990((int)((void *)0xe10), (int)((void *)0x4e20));
    Load_RunUnitInitStagesOnce();
    LoadObjects_DashboardSelectTablePair();
    Progress_DrawBar_441990((int)((void *)0x3a34), (int)((void *)0x4e20));
    Explosions_Init();
    Progress_DrawBar_441990((int)((void *)0x3c8c), (int)((void *)0x4e20));
    ((struct MapView *)(g_obj_691960))->Image_LoadCentered();
    SpriteCatalog_LoadInvisibleAxcOnce();
    LoadObjects_Cursors();
    Progress_DrawBar_441990((int)((void *)0x3e80), (int)((void *)0x4e20));
    return 1;
}

/* 0x424500 */
uint32_t PlayState_FreeResources_424500(void)
{
    AM_TRACE(0x424500);
    ObjSlots_FreeAll_43ec40();
    ((struct Image *)(a_505c70))->Image_Release();
    ReleaseSpriteCatalog_434900();
    Global4eb2a0_ReleaseAndClear();
    ((struct MapView *)(g_obj_691960))->Obj691960_ReleaseImage_438a90();
    Dashboard_FreeImages();
    PlayState_ReleaseTable4fdfd8AndPtrs4f72b0();
    ImageStores_ReleaseAndFreeAll();
    ImageTables4e3124_ReleaseAndFreeAll();
    return 0;
}

/* 0x424540 */
uint32_t ExitPlayState_Enter(void)
{
    AM_TRACE(0x424540);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0((void *)0);
    return 0;
}

/* 0x424550 */
uint32_t ExitPlayState_Leave(void)
{
    AM_TRACE(0x424550);
    return 0;
}

/* 0x424560 */
uint32_t ExitPlayState_Handler0c(void)
{
    AM_TRACE(0x424560);
    return 1;
}

/* 0x424570 */
uint32_t ExitPlayState_Frame(void)
{
    AM_TRACE(0x424570);
    return 0;
}

/* 0x424580 */
uint32_t ExitPlayState_Handler14(void)
{
    AM_TRACE(0x424580);
    return 0;
}

/* 0x424590 */
uint32_t GameState2_Enter_424590(void)
{
    AM_TRACE(0x424590);

    ((struct Game *)(g_game))->Game_SetFlags(0x200);
    DDraw_ColorFillPrimary();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4bcc70);

    uint32_t index = Get_g_696ee4_4439a0();
    uint32_t (*handler)(void) =
        ((uint32_t (**)(void))(uintptr_t)a_4bcc9c)[index * 3u];
    return handler();
}

/* 0x4245d0 */
uint32_t Game_ClearFlag200AndInstallHandlerTable_4245d0(void)
{
    AM_TRACE(0x4245d0);
    ((struct Game *)(g_game))->Game_ClearFlags(0x200);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(0x0);
    return 0;
}

/* 0x4245f0 */
uint32_t MovieState_Handler0c(void)
{
    AM_TRACE(0x4245f0);
    return 1;
}

/* 0x424600 */
uint32_t MovieState_Frame(void)
{
    AM_TRACE(0x424600);
    return 0;
}

/* 0x424610 */
uint32_t MovieState_Handler14(void)
{
    AM_TRACE(0x424610);
    return 0;
}

/* 0x424620 */
uint32_t ObjUntyped::Net_SendStringPacket(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x424620);
    uint32_t length = 0;

    while (arg_1[length] != '\0')
        ++length;

    if (length > 0x100)
        arg_1[0xff] = '\0';

    length = 0;
    while (arg_1[length] != '\0')
        ++length;
    ++length;
    memcpy(a_505d28, arg_1, length);

    return (uint32_t)Net_SendPacket_4334a0(a_505d20, 0, 0);
}

/* 0x424680 */
uint32_t ObjUntyped::Net_SendTextPacket(void)
{
    char * str = (char *)this;
    AM_TRACE(0x424680);

    char *edi = str;
    uint32_t ecx = 0xffffffffu;
    uint8_t value;

    do {
        value = (uint8_t)*edi++;
        --ecx;
    } while (value != 0 && ecx != 0);

    uint32_t length = ~ecx;
    --length;
    if (length > 0x100u)
        str[0xff] = '\0';

    edi = str;
    ecx = 0xffffffffu;
    do {
        value = (uint8_t)*edi++;
        --ecx;
    } while (value != 0 && ecx != 0);

    ecx = ~ecx;
    edi -= ecx;
    memcpy(a_505d28, edi, ecx);

    return (uint32_t)Net_SendPacket_4334a0(&g_textPacketDescriptor, 0, 0);
}

/* 0x4246e0 */
int32_t AM_FASTCALL Net_SendStringPacketToTarget(char *arg_1, int32_t arg_2)
{
    AM_TRACE(0x4246e0);
    if (strlen(arg_1) > 0x100) {
        arg_1[0xff] = '\0';
    }
    strcpy((char *)a_505d28, arg_1);
    uint32_t dest = ((struct NetConnection *)(g_obj_4b4188))->Obj_GetField240ByIndex_427060(arg_2);
    return Net_SendPacket_4334a0(&g_textPacketDescriptor, (int32_t)dest, 0);
}

/* 0x424740 */
uint32_t ObjUntyped::Game_TryEnterSubStateFromList4fe4c0_424740(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x424740);
    ArmyItem_SetField0x9cAndResetObjs_41f260();
    ((struct ObjUntyped *)(1))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
    ReleaseLoopedAudio_418aa0();
    Table4d8108_StopAndReleaseEntriesByCategory();
    g_696ea8 = 0;
    g_505d00 = 0;
    g_game->field_0x020 = arg_1;
    if (g_game->net_role == 0) {
        if (List4fe4c0_MarkCurrentEntryAndTestIsLast() != 0) {
            if (((struct ObjUntyped *)(arg_1))->List4fe4c0_IsCurrentSubRecordNameDifferent() != 0) {
                if (Army0_GetCurPercentOfMax_448ee0() != 0) {
                    uint32_t idx = g_currentEntryIndex;
                    uint32_t offset = g_subRecordIndex;
                    uint32_t offset2 = g_leafEntryIndex;
                    uint32_t base = *(uint32_t *)(a_4fe4c0 + idx * 4);
                    uint32_t addr = base + (offset * 0x3f0) + 0x1a4 + (offset2 * 200);
                    int val = (-(arg_1 != 0) & 0xfffffffe) + 5;
                    *(uint32_t *)addr = val;
                    ((struct Game *)(g_game))->GameState_SetSubState(0);
                    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
                    ((struct ObjUntyped *)((uint32_t)g_main_wnd->hwnd))->Audio_Open();
                    ((struct ObjUntyped *)(arg_1 != 0 ? 2 : 3))->Globals696ee4_SetFromArgAndTable4fe71c();
                    ((struct Game *)(g_game))->Game_SetState(2);
                    g_4fe464 = 0;
                    uint32_t tick = imp_GetTickCount();
                    g_game->music_enabled = tick + 0x19;
                    return 0;
                }
            }
        }
    }
    ((struct Game *)(g_game))->GameState_SetSubState(4);
    return 0;
}

/* 0x424870 */
uint32_t ObjUntyped::Script_FireArmyWinsEvent_424870(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x424870);
    uint32_t event_type;
    uint32_t event_id;

    event_type = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry((int32_t)arg_1);

    if (event_type > 3) {
        return 0;
    }

    switch (event_type) {
    case 0:
        event_id = ((struct ObjUntyped *)(s_4b4178))->ValidateEventName();
        Event_InvokeRegisteredCallbacks(8, (int32_t)event_id, 0, 0, 0);
        break;
    case 1:
        event_id = ((struct ObjUntyped *)(s_4b4170))->ValidateEventName();
        Event_InvokeRegisteredCallbacks(8, (int32_t)event_id, 0, 0, 0);
        break;
    case 2:
        event_id = ((struct ObjUntyped *)(s_4b4164))->ValidateEventName();
        Event_InvokeRegisteredCallbacks(8, (int32_t)event_id, 0, 0, 0);
        break;
    case 3:
        event_id = ((struct ObjUntyped *)(s_4b4158))->ValidateEventName();
        Event_InvokeRegisteredCallbacks(8, (int32_t)event_id, 0, 0, 0);
        break;
    }

    return 0;
}

/* 0x424910 */
uint32_t Game_InitStatsAndEvents_424910(void)
{
    AM_TRACE(0x424910);

    g_505d10 = 0;
    ((am_fn_void)0x419430)();
    ArmyItems_CollectInto696aa8_443760();
    return ((struct ObjUntyped *)(g_leafEntryIndex))->Game_InitScriptEvents_45a790();
}

/* 0x424930 */
void PlaySubState_DispatchStartupEvent_424930(void)
{
    AM_TRACE(0x424930);
    Event_DispatchStartupEvent();
    Armies_ClearObjHeadFields10To18_4195d0();
    Army_Items_Vehicles_Obj_419660();
    ArmySelection_SelectNextEligible();
    g_game->time_ms_b = 0;
}

/* 0x424960 */
uint32_t State69dbcc_FreeAll_424960(void)
{
    AM_TRACE(0x424960);
    return State69dbcc_FreeAllListsAndBuffers();
}

/* 0x424970 */
uint32_t ObjUntyped::Audio_StartOrStopFixedSound(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x424970);
    if (arg_1 == 0)
        return (uint32_t)Audio_StartSoundByIdAndFlags(0x7d0, 0x808, 0);
    return ((struct ObjUntyped *)(0x7d0))->Audio_StopEntryAndKillLinkedById_403440();
}

/* 0x424990 */
uint32_t ObjUntyped::Audio_StartOrStopEntryOfTable4fe4c0(void)
{
    int32_t flag = (int32_t)this;
    AM_TRACE(0x424990);
    int32_t index = ((struct ObjUntyped *)((uint32_t)g_game->record_id))->Table4fe4c0_FindIndexById();
    if (index == -1)
        return (uint32_t)index;

    struct AiDefaultRecord *rec = g_4fe4c0_table[index];
    if (rec == NULL)
        return 0;

    if (flag != 0)
        return ((struct ObjUntyped *)(rec->sound_id))->Audio_StopEntryAndKillLinkedById_403440();
    return (uint32_t)Audio_StartSoundByIdAndFlags(rec->sound_id, 0x808, 0);
}

/* 0x4249d0 */
uint32_t fn_4249d0(void)
{
    AM_TRACE(0x4249d0);
    return 0;
}

/* 0x424ab0 */
uint32_t PlayState_DrawFrame_424ab0(void)
{
    AM_TRACE(0x424ab0);
    Viewport_Update_42d610();
    TimedOverlays6a5650_DrawAndAdvance();
    Army_DrawSlotIconsAndNumbers();
    Net_ClassifySlotSampleAverages_423720();
    ((struct Dashboard *)(g_dashboard))->Obj696eac_BlitImageAndEachFlaggedEntry_440210();
    BlitAndTextSound_439570();
    ((struct MapView *)(g_obj_691960))->Obj_PlotTimedRecordsOnLockedBackSurface();
    Anim_TriangleWavePercentGuarded_43e780();
    Cursor_SelectSlotAndDrawImage_43ed90();
    PlayState_RunNessieTempleScriptedEventsPerFrame_429880();
    return 0;
}

/* 0x424af0 */
void PlayState_UpdateFrame(void)
{
    AM_TRACE(0x424af0);
    if (((struct Game *)(g_game))->Game_GetFlags() == 0 && g_game->in_play_enter == 0) {
        g_505d0c++;
        TimedEventList699268_Update();
        PlayState_RunFrameUpdate_419ba0();
        RecArrays_UpdateBothAndFreeArray6a99c0Unflagged();
        PlayState_Scroll_43f430();
        Viewport_UpdateRectFromCenter();
        if ((int32_t)g_505d0c % 12 == 0)
            ((struct MapView *)(g_obj_691960))->Obj691960_UpdateEntryFlags_439080();
    }
    Obj696eac_RefreshWidgets();
    if (g_505d10 == 1)
        ((struct ObjUntyped *)(g_game->boot_camp_active == 0 ? 1 : 0))->Game_TryEnterSubStateFromList4fe4c0_424740();
    else if (g_505d10 == 2)
        ((struct ObjUntyped *)(0))->Game_TryEnterSubStateFromList4fe4c0_424740();
}

/* 0x424b80 */
uint32_t PlayState_ScrollViewportAndRefreshWidgets_424b80(void)
{
    AM_TRACE(0x424b80);
    uint32_t eax = ((struct Game *)(g_game))->Game_GetFlags();
    if (eax == 0) {
        uint32_t ecx = g_4b3f70;
        if (ecx != 0) {
            struct Game *game = (struct Game *)ecx;
            if (game->field_0x018 == 0) {
                Army_RunUpdatesAndAnimFrames_419c10();
                PlayState_Scroll_43f430();
                Viewport_UpdateRectFromCenter();
            }
        }
    }
    return Obj696eac_RefreshWidgets();
}

/* 0x424bb0 */
uint32_t Table4d8108_MuteActiveCategories(void)
{
    AM_TRACE(0x424bb0);
    if (Get_g_4b280c_40fed0()) {
        g_audioPendingBits |= 1;
        Table4d8108_MuteFlag1Entries();
    }
    if (Global4e3b10_Get_412590()) {
        g_audioPendingBits |= 8;
        Table4d8108_MuteFlag8Entries();
    }
    if (Global6a63b8_Get_46a5b0()) {
        g_audioPendingBits |= 4;
        Table4d8108_MuteFlag4Entries();
        return 0;
    }
    return 0;
}

/* 0x424c00 */
uint32_t Audio_OpenAndDispatchPendingFlags(void)
{
    AM_TRACE(0x424c00);
    ((struct ObjUntyped *)((uint32_t)g_main_wnd->hwnd))->Audio_Open();

    if (g_audioPendingBits & 1u) {
        g_audioPendingBits &= ~1u;
        Table4d8108_RestoreFlag1EntriesVolume();
    }

    if (g_audioPendingBits & 8u) {
        g_audioPendingBits &= ~8u;
        Table4d8108_RestoreFlag8EntriesVolume();
    }

    if (g_audioPendingBits & 4u) {
        g_audioPendingBits &= ~4u;
        return Audio_ReapplyVolumeToFlaggedEntries();
    }

    return 0;
}

/* 0x424c70 */
uint32_t Game_UpdateInputDelay(void)
{
    AM_TRACE(0x424c70);
    struct Game *game = g_game;
    int delay = game->input_delay;
    uint32_t result = 0;

    if (delay == 0) {
        if (((struct Game *)(game))->Game_GetFlags() & 0x307)
            result = 1;
    } else if (delay != -1) {
        if (delay < 500) {
            game->input_delay = delay - 1;
            if (g_game->input_delay == 0 && g_game->on_input_delay_done != NULL)
                ((void (AM_FASTCALL *)(int))g_game->on_input_delay_done)(0);
        } else if (imp_GetTickCount() >= (uint32_t)game->input_delay) {
            game->input_delay = 0;
        } else {
            result = 1;
        }
    }
    return result;
}
