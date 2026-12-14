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
#include "platform_audio.h"

/* 0x443950 */
uint32_t Movie_ResetSelectionArgument(void)
{
    g_movieSelectionArgument = 0;
    return 0;
}

/* 0x443960 */
uint32_t Movie_DeletePlayer_Thunk(void)
{
    return Movie_DeletePlayer();
}

/* 0x443970 */
uint32_t ObjUntyped::Movie_SnapshotSelection(void)
{
    uint32_t selection_arg = (uint32_t)this;
    g_movieRecordIndex = g_campaignIndex;
    g_movieSubrecordIndex = g_subrecordIndex;
    g_movieEntryIndex = g_entryIndex;
    g_movieSelectionArgument = selection_arg;
    return 0;
}

/* 0x4439a0 */
uint32_t Movie_GetSelectionArgument(void)
{
    return g_movieSelectionArgument;
}

/* 0x4439b0 */
uint32_t AM_FASTCALL Movie_OpenIfAvailable(uint32_t unused, uint32_t video_path, uint32_t open_option)
{
    volatile struct {
        struct MoviePlayer *allocation;
        uint32_t previous_frame;
        uint32_t unwind_handler;
        int32_t unwind_state;
    } frame;
    char *file_path = (char *)(uintptr_t)video_path;
    uint32_t open_result;
    (void)unused;

    frame.unwind_state = -1;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_aviDirectory))->DriveManager_ChdirDotThenPath();
    if (((struct ObjUntyped *)(file_path))->File_Exists() == 0 || g_skipMovie != 0) {
        open_result = (uint32_t)imp_PostMessageA(g_mainFrame->hwnd, WM_USER, 0, 0);
    } else {
        Movie_DeletePlayer();
        struct MoviePlayer *movie = (struct MoviePlayer *)(uintptr_t)lib_operator_new(sizeof(*movie));
        frame.allocation = movie;
        frame.unwind_state = 0;
        if (movie != NULL) {
            movie = (struct MoviePlayer *)(uintptr_t)((struct MoviePlayer *)(movie))->Movie_CreatePlayer(file_path, UINT32_MAX, UINT32_MAX, open_option);
        }
        frame.unwind_state = -1;
        g_moviePlayer = movie;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)movie))->Movie_SetActivePlayer();
        ((struct MoviePlayer *)(g_moviePlayer))->Movie_SetVolume((uint32_t)PLATFORM_AUDIO_SCALE_FULL(0x8000, 1));
        open_result = ((struct MoviePlayer *)(g_moviePlayer))->Movie_StartPlayback(0);
    }

    return open_result;
}

/* 0x443a90 */
uint32_t Movie_SelectNextStateAfterPlayback(void)
{
    if (g_game->network_role != 0) {
        ((struct ObjUntyped *)(-1))->Screen_ChangeState();
        g_game->mission_selected = 1;
        ((struct ObjUntyped *)(g_screensDirectory))->DriveManager_ChdirDotThenPath();
        Screen_LoadAndBlitImage((char *)(g_legalTitlePath), 0);
        ((struct CMainFrame *)(g_mainFrame))->Game_PreparePlay();
        return 1;
    }
    if (List4fe4c0_AdvanceToNextEntryAndSaveAsf() != 0) {
        ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
        ((struct ObjUntyped *)(4))->Screen_ChangeState();
        return 1;
    }
    if (List4fe4c0_AdvanceToNextRecord() != 0) {
        ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
        ((struct ObjUntyped *)(2))->Screen_ChangeState();
        return 1;
    }
    ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
    ((struct ObjUntyped *)(1))->Screen_ChangeState();
    return 1;
}

/* 0x443b40 */
uint32_t Movie_DeletePlayer(void)
{
    if (g_moviePlayerAlias != 0) {
        Movie_ClearActivePlayer();
        if (g_moviePlayerAlias != 0) {
            ((struct MoviePlayer *)(g_moviePlayerAlias))->Movie_ReleasePlayback();
            lib_operator_delete(g_moviePlayerAlias);
        }
        g_moviePlayerAlias = 0;
    }
    return 0;
}

/* 0x443b80 */
uint32_t AM_FASTCALL Movie_BuildPath(char *video_path, char *video_stem)
{
    strcpy(video_path, video_stem);
    if (g_game->use_small_movie != 0) {
        strcat(video_path, (const char *)g_smallMovieSuffix);
    }
    strcat(video_path, g_movieExtension);
    return 0;
}

/* 0x443c10 */
uint32_t Movie_OpenLogo(void)
{
    char video_path[0x20];
    Movie_BuildPath(video_path, (char *)(g_logoMovieStem));
    {
        struct GameWnd *wnd = g_mainFrame;
        uint32_t open_result = Movie_OpenIfAvailable((uint32_t)(uintptr_t)wnd->hwnd, (uint32_t)(uintptr_t)video_path, 0);
        (void)open_result;
    }
    return 0;
}

/* 0x443c40 */
uint32_t Game_SetState2_AfterDeletingMovieObject(void)
{
    Movie_DeletePlayer();
    ((struct ObjUntyped *)(1))->Movie_SnapshotSelection();
    ((struct Game *)(g_game))->SetState(GAME_MOVIE_STATE);
    return 0;
}

/* 0x443c60 */
uint32_t Movie_OpenIntro(void)
{
    char video_path[0x20];

    Movie_BuildPath(video_path, (char *)g_introMovieStem);
    Movie_OpenIfAvailable((uint32_t)(uintptr_t)g_mainFrame->hwnd,
                           (uint32_t)(uintptr_t)video_path, 0);
    return 0;
}

/* 0x443c90 */
uint32_t Movie_ExitWithInputDelay(void)
{
    Movie_DeletePlayer();
    ((struct ObjUntyped *)(0xffffffff))->Movie_SnapshotSelection();
    ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
    g_game->input_delay = imp_GetTickCount() + 0x1f4;
    return 0;
}

/* 0x443cd0 */
uint32_t Movie_OpenSubrecordMovie(void)
{
    char video_path[0x20];

    ((struct Game *)(g_game))->SetFlags(0x200);
    Display_ClearSurfaces();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_movieHandlers);
    struct AiDefaultRecord *record = g_campaignRecords[g_movieRecordIndex];
    struct AiDefaultSubRecord *sub = &record->scenarios[g_movieSubrecordIndex];
    Audio_StopAndFreeAll();
    Movie_BuildPath(video_path, &sub->smack_file_name[0x41]);
    Movie_OpenIfAvailable((uint32_t)(uintptr_t)g_mainFrame->hwnd,
              (uint32_t)(uintptr_t)video_path, 0);
    return 0;
}

/* 0x443d50 */
uint32_t Movie_ExitPlaybackState(void)
{
    Movie_DeletePlayer();
    ((struct ObjUntyped *)(0xffffffff))->Movie_SnapshotSelection();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((unsigned int)(Screen_HandleKeyPress));
    ((struct Game *)(g_game))->ClearFlags(0x200);
    Movie_SelectNextStateAfterPlayback();
    return 0;
}

/* 0x443da0 */
uint32_t Movie_OpenRandomSubrecordMovie(void)
{
    struct Game *game = g_game;
    ((struct Game *)(game))->SetFlags(0x200);
    Display_ClearSurfaces();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_movieHandlers);
    int32_t video_index = (int32_t)lib_rand() % 3;
    uint32_t stem_base = (uint32_t)(uintptr_t)g_campaignRecords[g_movieRecordIndex] + (uint32_t)(g_movieSubrecordIndex * 63 * 16) + 0xd4;
    Audio_StopAndFreeAll();
    char *video_stem = (char *)(uintptr_t)((uint32_t)video_index + (stem_base + ((uint32_t)video_index << 5)) + 0x68);
    char video_path[0x20];
    Movie_BuildPath(video_path, video_stem);
    Movie_OpenIfAvailable((uint32_t)(uintptr_t)g_mainFrame->hwnd, (uint32_t)(uintptr_t)video_path, 0);
    return 0;
}

/* 0x443e40 */
uint32_t Movie_ExitByRole(void)
{
    Movie_DeletePlayer();
    ((struct ObjUntyped *)((uint32_t)-1))->Movie_SnapshotSelection();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((unsigned int)(Screen_HandleKeyPress));
    ((struct Game *)(g_game))->ClearFlags(0x200);
    {
        int32_t network_role = g_game->network_role;
        if (network_role == 0) {
            ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
            ((struct ObjUntyped *)(4))->Screen_ChangeState();
        } else if (network_role == 1) {
            ((struct ObjUntyped *)(5))->Screen_ChangeState();
        } else if (network_role == 2) {
            ((struct ObjUntyped *)(6))->Screen_ChangeState();
        }
    }
    return 0;
}

/* 0x443ed0 */
uint32_t Movie_OpenCredits(void)
{
    uint32_t video_path[0x20];
    ((struct Game *)(g_game))->SetFlags(0x200);
    Display_ClearSurfaces();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_movieHandlers);
    Movie_BuildPath((char *)video_path, (char *)g_creditsMovieStem);
    Movie_OpenIfAvailable((uint32_t)(uintptr_t)g_mainFrame->hwnd, (uint32_t)(uintptr_t)video_path, 0);
    return 0;
}

/* 0x443f30 */
uint32_t Movie_ExitCredits(void)
{
    uint32_t state_index;

    Movie_DeletePlayer();
    ((struct ObjUntyped *)((uint32_t)-1))->Movie_SnapshotSelection();
    state_index = Screen_GetStateIndex();
    ((struct ObjUntyped *)(state_index == 0xa ? 0 : -1))->Screen_ChangeState();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)(uintptr_t)Screen_HandleKeyPress);
    ((struct Game *)(g_game))->ClearFlags(0x200);
    return 0;
}

/* 0x443f90 */
uint32_t AM_FASTCALL Movie_SkipOnKey(int32_t key_code, int32_t skip_enabled)
{
    if (skip_enabled != 0 && (key_code == 0xd || key_code == 0x1b)) {
        Movie_StopActivePlayback();
        uint32_t video_player = g_moviePlayerAlias;
        if (video_player != 0) {
            ((struct MoviePlayer *)((void *)video_player))->Movie_ReleasePlayback();
            lib_operator_delete(video_player);
        }
        g_moviePlayerAlias = 0;
    }
    return 1;
}

/* 0x443fd0 */
uint32_t ObjUntyped::Movie_TestSubrecordStem(void)
{
    int32_t check_stem = (int32_t)this;
    struct AiDefaultSubRecord *sub;
    const unsigned char *video_stem;
    const unsigned char *sentinel_stem;

    sub = (struct AiDefaultSubRecord *)(uintptr_t)(uint32_t)Progress_GetScenario();
    if (check_stem == 0)
        return 1;

    video_stem = (const unsigned char *)(&sub->smack_file_name[0x41]);
    sentinel_stem = (const unsigned char *)(uintptr_t)g_noMovieStem;
    for (;;) {
        if (*video_stem != *sentinel_stem)
            return 1;
        if (*video_stem == 0)
            return 0;
        if (video_stem[1] != sentinel_stem[1])
            return 1;
        if (video_stem[1] == 0)
            return 0;
        video_stem += 2;
        sentinel_stem += 2;
    }
}
