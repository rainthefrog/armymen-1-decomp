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

/* 0x423a20 */
void Game_InitStatic(void)
{
    Game_ConstructStatic();
    Game_RegisterStaticDestructor();
}

/* 0x423a30 */
void Game_ConstructStatic(void)
{
    ((struct Game *)(g_staticGame))->Game_Construct();
}

/* 0x423a40 */
void Game_RegisterStaticDestructor(void)
{
    crt_atexit(Game_DestroyStatic);
}

/* 0x423a50 */
void Game_DestroyStatic(void)
{
    ((struct Game *)(g_staticGame))->Game_Destroy();
}

/* 0x423a60 */
struct Game * Game::Game_Construct(void)
{
    struct Game * game_state = this;
    ((struct ObjUntyped *)(&game_state->map_filename))->CString_Construct();
    ((struct ObjUntyped *)(&game_state->rule_filename))->CString_Construct();
    game_state->previous_state = 0;
    ((struct Game *)(game_state))->Game_SetState(GAME_INIT_STATE);
    game_state->music_enabled = 1;
    game_state->voice_enabled = 1;
    game_state->sfx_enabled = 1;
    game_state->map_loaded = 0;
    game_state->flags = 0;
    game_state->input_delay = 0;
    game_state->on_input_delay_done = NULL;
    game_state->restore_on_activate = 0;
    game_state->boot_camp_active = 0;
    game_state->has_capture_game_entry = 0;
    ((struct ObjUntyped *)(&game_state->map_filename))->CString_AssignSz(s_4b414c);
    game_state->network_role = 0;
    game_state->campaign_id = 0;
    game_state->scenario_id = 0;
    game_state->mission_id = 0;
    game_state->substate = 0;
    g_unused_505c6c = 0;
    return game_state;
}

/* 0x423b60 */
void Game::Game_ToggleMusic(void)
{
    struct Game * game_state = this;
    game_state->music_enabled ^= 1;
    if (game_state->music_enabled == 0)
        Audio_MuteMusic();
    else
        Audio_UnmuteMusic();
}

/* 0x423b80 */
void Game::Game_ToggleVoice(void)
{
    struct Game * game_state = this;
    game_state->voice_enabled ^= 1;
    if (game_state->voice_enabled == 0)
        Audio_MuteVoice();
    else
        Audio_UnmuteVoice();
}

/* 0x423ba0 */
uint32_t Game::Game_ToggleSfx(void)
{
    struct Game * game_state = this;
    game_state->sfx_enabled ^= 1;
    if (game_state->sfx_enabled == 0) {
        uint32_t audio_open = g_audioOpen;
        Audio_MuteSfx();
        return audio_open != 0 ? g_activeSoundCount : 0;
    }
    return Audio_UnmuteSfx();
}

/* 0x423bc0 */
uint32_t Game::Game_SetFlags(uint32_t flag_mask)
{
    struct Game * game_state = this;
    game_state->flags |= flag_mask;
    return game_state->flags;
}

/* 0x423be0 */
uint32_t Game::Game_ClearFlags(uint32_t flag_mask)
{
    struct Game * game_state = this;
    game_state->flags &= ~flag_mask;
    return game_state->flags;
}

/* 0x423c00 */
uint32_t Game::Game_GetFlags(void)
{
    struct Game * game_state = this;
    return game_state->flags;
}

/* 0x423c10 */
void Game::Game_RunFocusedFrame(void)
{
    struct Game * game_state = this;
    if (game_state->frame_handler == NULL)
        return;
    void * window_handle = (void *)((struct ObjUntyped *)(g_mainFrame))->CMainFrame_GetWindowHandle();
    if ((void *)imp_GetFocus() == window_handle)
        game_state->frame_handler();
}

/* 0x423c40 */
void Game::Game_RunInputHandler(void)
{
    struct Game * game_state = this;
    if (game_state->handler_14 != NULL)
        (((struct Game *)(game_state))->*(game_state->handler_14))();
}

/* 0x423c50 */
void Game::Game_AdvanceCountdown(void)
{
    struct Game * game_state = this;
    if (game_state->countdown_ms != 0)
        game_state->countdown_ms -= (int)game_state->frame_delta_ms;
}

/* 0x423c60 */
void Game::Game_SetState(int next_state)
{
    struct Game * game_state = this;
    ((struct Game *)(game_state))->Game_SetFlags(GAME_FLAG_SETSTATE_RUNNING);
    game_state->previous_state = game_state->state;
    game_state->state = next_state;
    if (next_state >= GAME_STATE_COUNT)
        game_state->state = 0;

    if (game_state->previous_state >= GAME_STATE_COUNT) {
        game_state->previous_state = 0;
    } else {
        const struct GameStateHandlers *previous_handlers = &g_game_state_handlers[game_state->previous_state];
        if (previous_handlers->leave != NULL)
            previous_handlers->leave(game_state->state);
    }

    const struct GameStateHandlers *next_handlers = &g_game_state_handlers[game_state->state];
    game_state->handler_0c = next_handlers->handler_0c;
    game_state->frame_handler = next_handlers->frame_handler;
    game_state->handler_14 = next_handlers->handler_14;
    if (game_state->state >= GAME_STATE_COUNT) {
        game_state->state = 0;
        return;
    }
    if (next_handlers->enter != NULL)
        next_handlers->enter(game_state->previous_state);
    ((struct Game *)(g_game))->Game_ClearFlags(GAME_FLAG_SETSTATE_RUNNING);
}

/* 0x423d00 */
int Game::Game_GetState(void)
{
    struct Game * game_state = this;
    return game_state->state;
}

/* 0x423d10 */
int Game::Game_GetPreviousState(void)
{
    struct Game * game_state = this;
    return game_state->previous_state;
}

/* 0x423d20 */
const char * AM_FASTCALL Game_GetStateName(int state_index)
{
    return g_stateNames[state_index];
}

static void leave_sub_state(int sub_state)
{
    switch ((unsigned)sub_state) {
    case PLAY_SUB_STATE:
        fn_427260_GetTickCount();
        State69dbcc_FreeAll_424960();
        ((am_fn_ecx)PlayState_DrawFrame)(0);
        Surface_BlitBackToPrimary();
        break;
    case PLAY_SETUP_SUB_STATE:
        Dashboard_SubmitTextEntry();
        break;
    case PLAY_OPTIONS_SUB_STATE:
        Screen_FreeActive();
        break;
    case STAT_SUB_STATE:
        Screen_ReleaseAndRestorePlayInput();
        break;
    }
}

static void enter_sub_state(int sub_state)
{
    switch ((unsigned)sub_state) {
    case PLAY_SUB_STATE:
        ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
        Input_ReadJoystickState_4fe178();
        ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0(g_playInputHandlers);
        g_activeBindingLists = g_assignmentBindingLists;
        g_savedKeyBindings = NULL;
        g_sargeControlMode = 0;
        g_recenterViewport = 1;
        if (g_game->substate != PLAY_OPTIONS_SUB_STATE) {
            if (g_game->network_role == 0)
                Game_InitStatsAndEvents();
            PlayerControl_ClearInputBits();
            PlayState_DispatchStartupEvent();
            if (g_game->network_role == 0) {
                uint16_t value = Mission_ReadLookupWord();
                ((struct ObjUntyped *)(0))->Army_GetSarge()->special_item_index = value;
            }
        }
        ((struct NetConnection *)(g_netConnection))->Net_ResetPacketStats();
        break;
    case PLAY_SETUP_SUB_STATE:
        ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
        g_sharedTerrainSide = 4;
        ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0(g_alternatePlayInputHandlers);
        g_activeBindingLists = g_setupKeyBindings;
        g_savedKeyBindings = NULL;
        PlayerControl_ClearInputBits();
        Game_InitStatsAndEvents();
        g_sargeControlMode = 1;
        break;
    case PLAY_OPTIONS_SUB_STATE:
        Screen_OpenPauseMenu();
        break;
    case STAT_SUB_STATE:
        Screen_OpenOutcome();
        break;
    }
}

/* 0x423d30 */
void Game::Game_SetSubstate(int next_substate)
{
    struct Game * game_state = this;
    leave_sub_state(game_state->substate);
    enter_sub_state(next_substate);
    game_state->previous_substate = game_state->substate;
    game_state->substate = next_substate;
}

/* 0x423ed0 */
int Game::Game_GetSubstate(void)
{
    struct Game * game_state = this;
    return game_state->substate;
}

/* 0x423ee0 */
int Game::Game_GetPreviousSubstate(void)
{
    struct Game * game_state = this;
    return game_state->previous_substate;
}

/* 0x423ef0 */
const char * AM_FASTCALL Game_GetSubstateName(int substate_index)
{
    return g_substateNames[substate_index];
}

/* 0x423f00 */
intptr_t Game::Game_CallHandler0c(void)
{
    struct Game * game_state = this;
    if (game_state->handler_0c != NULL)
        return (((struct Game *)(game_state))->*(game_state->handler_0c))();
    return (intptr_t)game_state;
}

/* 0x423f20 */
void Game::Game_Nop_423f20(void)
{
    struct Game * game = this;
    (void)game;
}

/* 0x423f30 */
void Net_InitPacketBuffers(void)
{
    Net_InitPacketHeaders();
    ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
}

/* 0x423f40 */
void AM_FASTCALL NullState_Enter(int prev_state)
{
    (void)prev_state;
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0(NULL);
}

/* 0x423f50 */
void AM_FASTCALL NullState_Leave(int next_state)
{
    (void)next_state;
}

/* 0x423f60 */
int Game::NullState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    return 1;
}

/* 0x423f70 */
void NullState_Frame(void)
{
}

/* 0x423f80 */
void Game::NullState_Handler14(void)
{
    struct Game * game = this;
    (void)game;
}

/* 0x423f90 */
void AM_FASTCALL InitState_Enter(int prev_state)
{
    (void)prev_state;
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0(NULL);
}

/* 0x423fa0 */
void AM_FASTCALL InitState_Leave(int next_state)
{
    (void)next_state;
}

/* 0x423fb0 */
int Game::InitState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    return 1;
}

/* 0x423fc0 */
void InitState_Frame(void)
{
}

/* 0x423fd0 */
void Game::InitState_Handler14(void)
{
    struct Game * game = this;
    (void)game;
}

/* 0x423fe0 */
void AM_FASTCALL PlayState_Enter(int prev_state)
{
    (void)prev_state;
    g_game->entering_play = 1;
    ((struct PalettePair *)(g_mainFrame->palette_objects))->Palette_SetCurrent();
    DisplayClip_UseMapViewport();
    Viewport_RequestRecenter();
    ((struct MapView *)(g_mapView))->MapView_UpdateMarkers();
    Display_ClearSurfaces();
    Audio_OpenAndRestoreCategories();
    if (g_game->network_role != 0) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x4000);
        Net_BroadcastGameFlags(0, 0x4000);
        Net_BroadcastGameFlags(0, 0x4000);
        ((struct Game *)(g_game))->Game_ClearFlags(8);
        Net_BroadcastGameFlags(0, 8);
    }
    g_game->entering_play = 0;
}

/* 0x424080 */
void AM_FASTCALL PlayState_Leave(int next_state)
{
    (void)next_state;
    State69dbcc_FreeAll_424960();
    Screen_FreeResources();
    AirSupport_ReleaseAircraftImages();
    PlayState_FreeAssets();
    Explosion_FreeSpritePoolBuffers();
    Range_ClearSweepStart();
    Dashboard_Destroy();
    ((struct ObjUntyped *)(g_mapView))->MapView_Destroy();
    g_mapView = NULL;
    EffectPools_Free();
    Nop_415dc0();
    Army_FreeAll();
    TargetGrid_FreeArmyNodes();
    Map_FreeCellBuffers();
    Map_FreeBuffers();
    StringSlots_FreeAll();
    if (g_useImageCache != 0)
        ObjectArchive_Close();
    DisplayClip_UseBackSurface();
}

/* 0x4240f0 */
int Game::PlayState_LoadAssets(void)
{
    struct Game * game = this;
    (void)game;
    return PlayState_LoadAssetsWithProgress();
}

/* 0x424100 */
void PlayState_RunSubstateFrame(void)
{
    switch ((unsigned)g_game->substate) {
    case PLAY_SUB_STATE:
    case PLAY_SETUP_SUB_STATE:
        ((am_fn_ecx)PlayState_DrawFrame)(1);
        if (Screen_UsesScreenInput() != 0)
            Screen_RedrawAndRefresh();
        break;
    case PLAY_OPTIONS_SUB_STATE:
    case STAT_SUB_STATE:
        Screen_RedrawAndRefresh();
        break;
    }
}

static void use_temporary_bindings(void)
{
    if (g_activeBindingLists != g_temporaryKeyBindings)
        g_savedKeyBindings = g_activeBindingLists;
    g_activeBindingLists = g_temporaryKeyBindings;
}

static void restore_bindings(void)
{
    if (g_savedKeyBindings != NULL) {
        g_activeBindingLists = g_savedKeyBindings;
        g_savedKeyBindings = NULL;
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
    ((struct ObjUntyped *)(1))->Mouse_DrainEvents();
    if (use_temporary_list)
        use_temporary_bindings();
    Keyboard_PollAssignmentPresses();
    Joystick_PollAxisAssignments();
    Screen_CallUpdateHandler();
}

/* 0x424150 */
void Game::PlayState_HandleInput(void)
{
    struct Game * game = this;
    (void)game;
    g_mouseDeltaX = 0;
    g_mouseDeltaY = 0;
    switch ((unsigned)g_game->substate) {
    case PLAY_SUB_STATE:
        if (Screen_UsesScreenInput() != 0) {
            input_any_key(1);
            return;
        }
        select_bindings_by_flags();
        ((struct ObjUntyped *)(0))->Mouse_DrainEvents();
        Keyboard_DispatchBindings();
        Joystick_DispatchBindings();
        PlayState_UpdateFrame();
        return;
    case PLAY_SETUP_SUB_STATE:
        if (Screen_UsesScreenInput() != 0) {
            input_any_key(0);
            return;
        }
        ((struct ObjUntyped *)(0))->Mouse_DrainEvents();
        select_bindings_by_flags();
        Keyboard_DispatchBindings();
        Joystick_DispatchBindings();
        if (((struct Game *)(g_game))->Game_GetFlags() == 0)
            PlayState_UpdateSetupFrame();
        return;
    case PLAY_OPTIONS_SUB_STATE:
    case STAT_SUB_STATE:
        ((struct ObjUntyped *)(0))->Mouse_DrainEvents();
        Screen_CallUpdateHandler();
        return;
    }
}

/* 0x4242c0 */
void AM_FASTCALL InitPlayState_LoadMission(int prev_state)
{
    (void)prev_state;
    if (g_netConnection->session_active != 0) {
        ((struct Game *)(g_game))->Game_SetFlags(0x4000);
        Net_BroadcastGameFlags(1, 0x4000);
        g_netConnection->play_ready = 0;
        ((struct ObjUntyped *)(0))->Net_BroadcastReadyState();
    }
    Audio_MuteActiveCategories();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    Screen_LoadLoadingImage();
    Army_ResetStorage();
    ((am_fn_ecx_edx)(void *)am_fnaddr_of(&ObjUntyped::Map_LoadChunks))((intptr_t)g_game->map_filename.data, (intptr_t)g_game);
    Progress_DrawBar(0x258, LOAD_PROGRESS_TOTAL);
    ((struct ObjUntyped *)(g_objectArchiveDirectory))->Keywords_ResetAndLoadDefaults();
    Progress_DrawBar(0x3e8, LOAD_PROGRESS_TOTAL);
    Table_CopyColumnsToRows();
    Army_BuildSlotRemaps();
    TargetGrid_Init();
    Map_RebuildObjectGroups();
    EffectPools_Init();
    Armies_InitScenarioRoster();
    Army_BuildObjectLists();
    MapObject_ClearInactiveArmyPositions();
    Script_RegisterItems();
    g_mapView = MapView_Create();
    Dashboard_CreateForArmyCount();
    Range_InitSweep();
    Explosion_CreateSpritePool();
    Progress_DrawBar(0x514, LOAD_PROGRESS_TOTAL);
    PlayState_LoadAssetsWithProgress();
    AirSupport_LoadAircraftImages();
    Map_InitCellGrid();
    Progress_DrawBar(0x4268, LOAD_PROGRESS_TOTAL);
    Map_BuildPadPositions();
    g_game->map_loaded = 1;
    Progress_DrawBar(0x4a38, LOAD_PROGRESS_TOTAL);
    ((struct Game *)(g_game))->Game_SetSubstate(g_game->network_role != 0 ? PLAY_SETUP_SUB_STATE : PLAY_SUB_STATE);
    ((struct Game *)(g_game))->Game_SetState(GAME_PLAY_STATE);
    if (g_game->network_role == 0) {
        g_game->input_delay = 2;
        g_game->on_input_delay_done = Overlay_ShowDefaultBriefing;
    }
}

/* 0x424430 */
void AM_FASTCALL InitPlayState_Leave(int next_state)
{
    (void)next_state;
}

/* 0x424440 */
int Game::InitPlayState_Handler0c(void)
{
    struct Game * game = this;
    (void)game;
    return 1;
}

/* 0x424450 */
void Nop_424450(void)
{
}

/* 0x424460 */
void InitPlayState_Frame(void)
{
}

/* 0x424470 */
void Game::InitPlayState_Handler14(void)
{
    struct Game * game = this;
    (void)game;
}

/* 0x424480 */
uint32_t PlayState_LoadAssetsWithProgress(void)
{
    Map_LoadGraphicsOnce();
    Progress_DrawBar((int)((void *)0xce4), (int)((void *)0x4e20));
    Image_LoadEffectAssets();
    Progress_DrawBar((int)((void *)0xe10), (int)((void *)0x4e20));
    Army_LoadUnitAssets();
    Dashboard_LoadImagesForArmyCount();
    Progress_DrawBar((int)((void *)0x3a34), (int)((void *)0x4e20));
    Explosion_LoadCatalog();
    Progress_DrawBar((int)((void *)0x3c8c), (int)((void *)0x4e20));
    ((struct MapView *)(g_mapView))->MapView_LoadImage();
    SpriteCatalog_LoadInvisibleCatalog();
    Cursor_LoadImages();
    Progress_DrawBar((int)((void *)0x3e80), (int)((void *)0x4e20));
    return 1;
}

/* 0x424500 */
uint32_t PlayState_FreeAssets(void)
{
    Cursor_ReleaseImages();
    ((struct Image *)(a_505c70))->Image_Release();
    Explosion_ReleaseCatalog();
    SpriteCatalog_ReleaseInvisibleCatalog();
    ((struct MapView *)(g_mapView))->MapView_ReleaseImage();
    Dashboard_FreeImages();
    Army_ReleaseUnitAssets();
    Image_FreeEffectAssets();
    Map_FreeGraphics();
    return 0;
}

/* 0x424540 */
uint32_t ExitPlayState_Enter(void)
{
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0((void *)0);
    return 0;
}

/* 0x424550 */
uint32_t ExitPlayState_Leave(void)
{
    return 0;
}

/* 0x424560 */
uint32_t ExitPlayState_Handler0c(void)
{
    return 1;
}

/* 0x424570 */
uint32_t ExitPlayState_Frame(void)
{
    return 0;
}

/* 0x424580 */
uint32_t ExitPlayState_Handler14(void)
{
    return 0;
}

/* 0x424590 */
uint32_t TransitionState_Enter(void)
{

    ((struct Game *)(g_game))->Game_SetFlags(0x200);
    Surface_ClearPrimary();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0(g_movieHandlers);

    uint32_t transition_index = Movie_GetSelectionArgument();
    uint32_t (*handler)(void) =
        ((uint32_t (**)(void))(uintptr_t)a_4bcc9c)[transition_index * 3u];
    return handler();
}

/* 0x4245d0 */
uint32_t TransitionState_Leave(void)
{
    ((struct Game *)(g_game))->Game_ClearFlags(0x200);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_fn_4088e0(0x0);
    return 0;
}

/* 0x4245f0 */
uint32_t MovieState_Handler0c(void)
{
    return 1;
}

/* 0x424600 */
uint32_t MovieState_Frame(void)
{
    return 0;
}

/* 0x424610 */
uint32_t MovieState_Handler14(void)
{
    return 0;
}

/* 0x424620 */
uint32_t ObjUntyped::Net_BroadcastChatText(void)
{
    char * chat_text = (char *)this;
    uint32_t text_length = 0;

    while (chat_text[text_length] != '\0')
        ++text_length;

    if (text_length > 0x100)
        chat_text[0xff] = '\0';

    text_length = 0;
    while (chat_text[text_length] != '\0')
        ++text_length;
    ++text_length;
    memcpy(a_505d28, chat_text, text_length);

    return (uint32_t)Net_SendPacket(a_505d20, 0, 0);
}

/* 0x424680 */
uint32_t ObjUntyped::Net_BroadcastText(void)
{
    char * packet_text = (char *)this;

    char *text_cursor = packet_text;
    uint32_t scan_count = 0xffffffffu;
    uint8_t character;

    do {
        character = (uint8_t)*text_cursor++;
        --scan_count;
    } while (character != 0 && scan_count != 0);

    uint32_t text_length = ~scan_count;
    --text_length;
    if (text_length > 0x100u)
        packet_text[0xff] = '\0';

    text_cursor = packet_text;
    scan_count = 0xffffffffu;
    do {
        character = (uint8_t)*text_cursor++;
        --scan_count;
    } while (character != 0 && scan_count != 0);

    scan_count = ~scan_count;
    text_cursor -= scan_count;
    memcpy(a_505d28, text_cursor, scan_count);

    return (uint32_t)Net_SendPacket(&g_textPacketType, 0, 0);
}

/* 0x4246e0 */
int32_t AM_FASTCALL Net_SendTextToPlayer(char *packet_text, int32_t player_index)
{
    if (strlen(packet_text) > 0x100) {
        packet_text[0xff] = '\0';
    }
    strcpy((char *)a_505d28, packet_text);
    uint32_t player_id = ((struct NetConnection *)(g_netConnection))->Net_GetSlotPlayerId(player_index);
    return Net_SendPacket(&g_textPacketType, (int32_t)player_id, 0);
}

/* 0x424740 */
uint32_t ObjUntyped::PlayState_SelectOutcomeState(void)
{
    int32_t mode_flag = (int32_t)this;
    Armies_ResetMovementOrders();
    ((struct ObjUntyped *)(1))->Audio_SetProgressSoundStopped();
    Sarge_ReleaseVehicleAudio();
    Audio_StopAndFreeAll();
    g_overlayMarkerGate = 0;
    g_overlayVisible = 0;
    g_game->state_context = mode_flag;
    if (g_game->network_role == 0) {
        if (List4fe4c0_MarkCurrentEntryAndTestIsLast() != 0) {
            if (((struct ObjUntyped *)(mode_flag))->Movie_TestSubrecordStem() != 0) {
                if (Sarge_GetHealthPercent() != 0) {
                    uint32_t campaign_index = g_campaignIndex;
                    uint32_t subrecord_index = g_subrecordIndex;
                    uint32_t entry_index = g_entryIndex;
                    uint32_t campaign_record = *(uint32_t *)(a_4fe4c0 + campaign_index * 4);
                    uint32_t entry_state_address = campaign_record + (subrecord_index * 0x3f0) + 0x1a4 + (entry_index * 200);
                    int entry_state = (-(mode_flag != 0) & 0xfffffffe) + 5;
                    *(uint32_t *)entry_state_address = entry_state;
                    ((struct Game *)(g_game))->Game_SetSubstate(0);
                    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
                    ((struct ObjUntyped *)((uint32_t)g_mainFrame->hwnd))->Audio_Open();
                    ((struct ObjUntyped *)(mode_flag != 0 ? 2 : 3))->Movie_SnapshotSelection();
                    ((struct Game *)(g_game))->Game_SetState(2);
                    g_mouseFireDown = 0;
                    uint32_t current_tick = imp_GetTickCount();
                    g_game->music_enabled = current_tick + 0x19;
                    return 0;
                }
            }
        }
    }
    ((struct Game *)(g_game))->Game_SetSubstate(4);
    return 0;
}

/* 0x424870 */
uint32_t ObjUntyped::Script_DispatchArmyVictory(void)
{
    uint32_t army_index = (uint32_t)this;
    uint32_t army_color;
    uint32_t victory_event_id;

    army_color = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy((int32_t)army_index);

    if (army_color > 3) {
        return 0;
    }

    switch (army_color) {
    case 0:
        victory_event_id = ((struct ObjUntyped *)(s_4b4178))->Event_RegisterControlName();
        Event_DispatchCallbacks(8, (int32_t)victory_event_id, 0, 0, 0);
        break;
    case 1:
        victory_event_id = ((struct ObjUntyped *)(s_4b4170))->Event_RegisterControlName();
        Event_DispatchCallbacks(8, (int32_t)victory_event_id, 0, 0, 0);
        break;
    case 2:
        victory_event_id = ((struct ObjUntyped *)(s_4b4164))->Event_RegisterControlName();
        Event_DispatchCallbacks(8, (int32_t)victory_event_id, 0, 0, 0);
        break;
    case 3:
        victory_event_id = ((struct ObjUntyped *)(s_4b4158))->Event_RegisterControlName();
        Event_DispatchCallbacks(8, (int32_t)victory_event_id, 0, 0, 0);
        break;
    }

    return 0;
}

/* 0x424910 */
uint32_t Game_InitStatsAndEvents(void)
{

    g_winnerOutcomeCode = 0;
    ((am_fn_void)am_fn_0x419430)();
    Dashboard_CollectArmyItems();
    return ((struct ObjUntyped *)(g_entryIndex))->Script_Init();
}

/* 0x424930 */
void PlayState_DispatchStartupEvent(void)
{
    Event_PostStartup();
    Armies_ClearObjHeadFields10To18_4195d0();
    Armies_UpdateScriptPads();
    Army_SelectNextEligibleUnit();
    g_game->play_time_ms = 0;
}

/* 0x424960 */
uint32_t State69dbcc_FreeAll_424960(void)
{
    return Script_Free();
}

/* 0x424970 */
uint32_t ObjUntyped::Audio_ToggleFixedSound(void)
{
    int32_t stop_sound = (int32_t)this;
    if (stop_sound == 0)
        return (uint32_t)Audio_PlayNewSound(0x7d0, 0x808, 0);
    return ((struct ObjUntyped *)(0x7d0))->Audio_StopAndFreeSound();
}

/* 0x424990 */
uint32_t ObjUntyped::Audio_ToggleCampaignSound(void)
{
    int32_t stop_sound = (int32_t)this;
    int32_t campaign_index = ((struct ObjUntyped *)((uint32_t)g_game->campaign_id))->Progress_FindCampaignIndex();
    if (campaign_index == -1)
        return (uint32_t)campaign_index;

    struct AiDefaultRecord *rec = g_campaignRecords[campaign_index];
    if (rec == NULL)
        return 0;

    if (stop_sound != 0)
        return ((struct ObjUntyped *)(rec->music_id))->Audio_StopAndFreeSound();
    return (uint32_t)Audio_PlayNewSound(rec->music_id, 0x808, 0);
}

/* 0x4249d0 */
uint32_t ReturnConst_0_4249d0(void)
{
    return 0;
}

/* 0x424ab0 */
uint32_t PlayState_DrawFrame(void)
{
    Viewport_Update_42d610();
    AirSupport_AdvanceAndDraw();
    Army_DrawSlotIcons();
    Net_DrawSlotSampleIndicators();
    ((struct Dashboard *)(g_dashboard))->Dashboard_DrawToBackSurface();
    Overlay_DrawAndProcessCue();
    ((struct MapView *)(g_mapView))->MapView_Draw();
    Range_GetActiveSweepPercent();
    Cursor_Draw();
    MapAI_UpdateScriptedEvents();
    return 0;
}

/* 0x424af0 */
void PlayState_UpdateFrame(void)
{
    if (((struct Game *)(g_game))->Game_GetFlags() == 0 && g_game->entering_play == 0) {
        g_frameNumber++;
        TimedEventList699268_Update();
        PlayState_UpdateArmyFrame();
        EffectPools_Update();
        Viewport_FollowOrScroll();
        Viewport_UpdateRectFromCenter();
        if ((int32_t)g_frameNumber % 12 == 0)
            ((struct MapView *)(g_mapView))->MapView_UpdateMarkers();
    }
    Dashboard_RefreshWidgets();
    if (g_winnerOutcomeCode == 1)
        ((struct ObjUntyped *)(g_game->boot_camp_active == 0 ? 1 : 0))->PlayState_SelectOutcomeState();
    else if (g_winnerOutcomeCode == 2)
        ((struct ObjUntyped *)(0))->PlayState_SelectOutcomeState();
}

/* 0x424b80 */
uint32_t PlayState_UpdateSetupFrame(void)
{
    uint32_t game_flags = ((struct Game *)(g_game))->Game_GetFlags();
    if (game_flags == 0) {
        uint32_t game_address = g_gameAddress;
        if (game_address != 0) {
            struct Game *game = (struct Game *)game_address;
            if (game->restore_on_activate == 0) {
                Armies_UpdateAndAnimate();
                Viewport_FollowOrScroll();
                Viewport_UpdateRectFromCenter();
            }
        }
    }
    return Dashboard_RefreshWidgets();
}

/* 0x424bb0 */
uint32_t Audio_MuteActiveCategories(void)
{
    if (Sfx_IsStartAudible()) {
        g_pendingAudioCategories |= 1;
        Audio_MuteSfx();
    }
    if (Audio_GetMusicStartAudible()) {
        g_pendingAudioCategories |= 8;
        Audio_MuteMusic();
    }
    if (Audio_GetVoiceStartAudible()) {
        g_pendingAudioCategories |= 4;
        Audio_MuteVoice();
        return 0;
    }
    return 0;
}

/* 0x424c00 */
uint32_t Audio_OpenAndRestoreCategories(void)
{
    ((struct ObjUntyped *)((uint32_t)g_mainFrame->hwnd))->Audio_Open();

    if (g_pendingAudioCategories & 1u) {
        g_pendingAudioCategories &= ~1u;
        Audio_UnmuteSfx();
    }

    if (g_pendingAudioCategories & 8u) {
        g_pendingAudioCategories &= ~8u;
        Audio_UnmuteMusic();
    }

    if (g_pendingAudioCategories & 4u) {
        g_pendingAudioCategories &= ~4u;
        return Audio_UnmuteVoice();
    }

    return 0;
}

/* 0x424c70 */
uint32_t Game_UpdateInputDelay(void)
{
    struct Game *game = g_game;
    int delay = game->input_delay;
    uint32_t input_blocked = 0;

    if (delay == 0) {
        if (((struct Game *)(game))->Game_GetFlags() & 0x307)
            input_blocked = 1;
    } else if (delay != -1) {
        if (delay < 500) {
            game->input_delay = delay - 1;
            if (g_game->input_delay == 0 && g_game->on_input_delay_done != NULL)
                ((void (AM_FASTCALL *)(int))g_game->on_input_delay_done)(0);
        } else if (imp_GetTickCount() >= (uint32_t)game->input_delay) {
            game->input_delay = 0;
        } else {
            input_blocked = 1;
        }
    }
    return input_blocked;
}
