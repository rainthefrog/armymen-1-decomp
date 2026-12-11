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

#include "hybrid/088_movie.h"

/* 0x443950 */
uint32_t Set_g_696ee4_Zero_443950(void)
{
    AM_TRACE(0x443950);
    g_696ee4 = 0;
    return 0;
}

/* 0x443960 */
uint32_t thunk_Obj696ef4_DeleteAndClear_443960(void)
{
    AM_TRACE(0x443960);
    return Obj696ef4_DeleteAndClear();
}

/* 0x443970 */
uint32_t ObjUntyped::Globals696ee4_SetFromArgAndTable4fe71c(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x443970);
    g_movieRecordIndex = g_currentEntryIndex;
    g_movieSubRecordIndex = g_subRecordIndex;
    g_696ef0 = g_leafEntryIndex;
    g_696ee4 = arg_1;
    return 0;
}

/* 0x4439a0 */
uint32_t Get_g_696ee4_4439a0(void)
{
    AM_TRACE(0x4439a0);
    return g_696ee4;
}

/* 0x4439b0 */
uint32_t AM_FASTCALL Smack_OpenIfFileExists(uint32_t unused, uint32_t path_arg, uint32_t flag)
{
    AM_TRACE(0x4439b0);
    volatile struct {
        struct SmackMovie *allocation;
        uint32_t previous;
        uint32_t handler;
        int32_t state;
    } frame;
    char *path = (char *)(uintptr_t)path_arg;
    uint32_t result;
    (void)unused;

    frame.state = -1;
    frame.handler = Smack_OpenIfFileExists_UnwindHandler;
    frame.previous = __readfsdword(0);
    __writefsdword(0, (uint32_t)(uintptr_t)&frame.previous);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)a_4abbbc))->DriveManager_ChdirDotThenPath();
    if (((struct ObjUntyped *)(path))->File_Exists() == 0 || g_696ef8 != 0) {
        result = (uint32_t)imp_PostMessageA(g_main_wnd->hwnd, WM_USER, 0, 0);
    } else {
        Obj696ef4_DeleteAndClear();
        struct SmackMovie *movie = (struct SmackMovie *)(uintptr_t)lib_operator_new(sizeof(*movie));
        frame.allocation = movie;
        frame.state = 0;
        if (movie != NULL) {
            movie = (struct SmackMovie *)(uintptr_t)((struct SmackMovie *)(movie))->SmackVideo_ConstructAndOpen(path, UINT32_MAX, UINT32_MAX, flag);
        }
        frame.state = -1;
        g_obj_696ef4 = movie;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)movie))->SetG6a69a0FromEcx_46c240();
        ((struct SmackMovie *)(g_obj_696ef4))->SmackVideo_SetVolume(0x8000);
        result = ((struct SmackMovie *)(g_obj_696ef4))->Timer_StartEvent(0);
    }

    __writefsdword(0, frame.previous);
    return result;
}

/* 0x443a90 */
uint32_t Movie_SelectNextStateAfterPlayback(void)
{
    AM_TRACE(0x443a90);
    if (g_game->net_role != 0) {
        ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
        g_game->mission_selected = 1;
        ((struct ObjUntyped *)(s_4abbd0))->DriveManager_ChdirDotThenPath();
        Image6a4df0_LoadAndBlt_45c3f0((char *)(s_4abbc0), 0);
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4094b0();
        return 1;
    }
    if (List4fe4c0_AdvanceToNextEntryAndSaveAsf() != 0) {
        ((struct Game *)(g_game))->Game_SetState(3);
        ((struct ObjUntyped *)(4))->Obj6a5944_CallStateHandler();
        return 1;
    }
    if (List4fe4c0_AdvanceToNextRecord() != 0) {
        ((struct Game *)(g_game))->Game_SetState(3);
        ((struct ObjUntyped *)(2))->Obj6a5944_CallStateHandler();
        return 1;
    }
    ((struct Game *)(g_game))->Game_SetState(3);
    ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x443b40 */
uint32_t Obj696ef4_DeleteAndClear(void)
{
    AM_TRACE(0x443b40);
    if (g_timerEventId != 0) {
        ClearG6a69a0_46c290();
        if (g_timerEventId != 0) {
            ((struct SmackMovie *)(g_timerEventId))->Timer_StopEvent();
            lib_operator_delete(g_timerEventId);
        }
        g_timerEventId = 0;
    }
    return 0;
}

/* 0x443b80 */
uint32_t AM_FASTCALL Movie_BuildSmackFileName(char *arg_1, char *arg_2)
{
    AM_TRACE(0x443b80);
    strcpy(arg_1, arg_2);
    if (g_game->slow_cpu_mode != 0) {
        strcat(arg_1, (const char *)a_4bccdc);
    }
    strcat(arg_1, s_4bccd4);
    return 0;
}

/* 0x443c10 */
uint32_t Movie_OpenSmackLogo20(void)
{
    AM_TRACE(0x443c10);
    char buf[0x20];
    Movie_BuildSmackFileName(buf, (char *)(s_4bcce0));
    {
        struct GameWnd *wnd = g_main_wnd;
        uint32_t result = Smack_OpenIfFileExists((uint32_t)(uintptr_t)wnd->hwnd, (uint32_t)(uintptr_t)buf, 0);
        (void)result;
    }
    return 0;
}

/* 0x443c40 */
uint32_t Game_SetState2_AfterDeletingMovieObject(void)
{
    AM_TRACE(0x443c40);
    Obj696ef4_DeleteAndClear();
    ((struct ObjUntyped *)(1))->Globals696ee4_SetFromArgAndTable4fe71c();
    ((struct Game *)(g_game))->Game_SetState(2);
    return 0;
}

/* 0x443c60 */
uint32_t Movie_OpenSmackIntro(void)
{
    AM_TRACE(0x443c60);
    char path[0x20];

    Movie_BuildSmackFileName(path, (char *)s_4bcce8);
    Smack_OpenIfFileExists((uint32_t)(uintptr_t)g_main_wnd->hwnd,
                           (uint32_t)(uintptr_t)path, 0);
    return 0;
}

/* 0x443c90 */
uint32_t Game_SetState3_StartDelay500(void)
{
    AM_TRACE(0x443c90);
    Obj696ef4_DeleteAndClear();
    ((struct ObjUntyped *)(0xffffffff))->Globals696ee4_SetFromArgAndTable4fe71c();
    ((struct Game *)(g_game))->Game_SetState(3);
    g_game->input_delay = imp_GetTickCount() + 0x1f4;
    return 0;
}

/* 0x443cd0 */
uint32_t Movie_EnterPlaybackState(void)
{
    AM_TRACE(0x443cd0);
    char local[0x20];

    ((struct Game *)(g_game))->Game_SetFlags(0x200);
    DDraw_ClearBuffers();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4bcc70);
    struct AiDefaultRecord *record = g_4fe4c0_table[g_movieRecordIndex];
    struct AiDefaultSubRecord *sub = &record->sub_entries[g_movieSubRecordIndex];
    Table4d8108_StopAndReleaseEntriesByCategory();
    Movie_BuildSmackFileName(local, &sub->smack_file_name[0x41]);
    Smack_OpenIfFileExists((uint32_t)(uintptr_t)g_main_wnd->hwnd,
              (uint32_t)(uintptr_t)local, 0);
    return 0;
}

/* 0x443d50 */
uint32_t Movie_ExitPlaybackState_443d50(void)
{
    AM_TRACE(0x443d50);
    Obj696ef4_DeleteAndClear();
    ((struct ObjUntyped *)(0xffffffff))->Globals696ee4_SetFromArgAndTable4fe71c();
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((unsigned int)(HandlerTable4c5ee8_KeyCallback_45be40));
    ((struct Game *)(g_game))->Game_ClearFlags(0x200);
    Movie_SelectNextStateAfterPlayback();
    return 0;
}

/* 0x443da0 */
uint32_t Movie_OpenRandomOfThreeRecordSmacks(void)
{
    AM_TRACE(0x443da0);
    struct Game *game = g_game;
    ((struct Game *)(game))->Game_SetFlags(0x200);
    DDraw_ClearBuffers();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct CMainFrame *)((int32_t)(uintptr_t)g_main_wnd))->CMainFrame_fn_4088e0(a_4bcc70);
    int32_t idx = (int32_t)lib_rand() % 3;
    uint32_t edi = (uint32_t)(uintptr_t)g_4fe4c0_table[g_movieRecordIndex] + (uint32_t)(g_movieSubRecordIndex * 63 * 16) + 0xd4;
    Table4d8108_StopAndReleaseEntriesByCategory();
    char *name = (char *)(uintptr_t)((uint32_t)idx + (edi + ((uint32_t)idx << 5)) + 0x68);
    char buf[0x20];
    Movie_BuildSmackFileName(buf, name);
    Smack_OpenIfFileExists((uint32_t)(uintptr_t)g_main_wnd->hwnd, (uint32_t)(uintptr_t)buf, 0);
    return 0;
}

/* 0x443e40 */
uint32_t Movie_EndRestoreHandlersAndSelectState(void)
{
    AM_TRACE(0x443e40);
    Obj696ef4_DeleteAndClear();
    ((struct ObjUntyped *)((uint32_t)-1))->Globals696ee4_SetFromArgAndTable4fe71c();
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((unsigned int)(HandlerTable4c5ee8_KeyCallback_45be40));
    ((struct Game *)(g_game))->Game_ClearFlags(0x200);
    {
        int32_t var_68 = g_game->net_role;
        if (var_68 == 0) {
            ((struct Game *)(g_game))->Game_SetState(3);
            ((struct ObjUntyped *)(4))->Obj6a5944_CallStateHandler();
        } else if (var_68 == 1) {
            ((struct ObjUntyped *)(5))->Obj6a5944_CallStateHandler();
        } else if (var_68 == 2) {
            ((struct ObjUntyped *)(6))->Obj6a5944_CallStateHandler();
        }
    }
    return 0;
}

/* 0x443ed0 */
uint32_t Credits_OpenSmackMovie(void)
{
    AM_TRACE(0x443ed0);
    uint32_t buf[0x20];
    ((struct Game *)(g_game))->Game_SetFlags(0x200);
    DDraw_ClearBuffers();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4bcc70);
    Movie_BuildSmackFileName((char *)buf, (char *)s_4bccf0);
    Smack_OpenIfFileExists((uint32_t)(uintptr_t)g_main_wnd->hwnd, (uint32_t)(uintptr_t)buf, 0);
    return 0;
}

/* 0x443f30 */
uint32_t Movie_EndRestoreHandlersFromAboutState_443f30(void)
{
    AM_TRACE(0x443f30);
    uint32_t state_index;

    Obj696ef4_DeleteAndClear();
    ((struct ObjUntyped *)((uint32_t)-1))->Globals696ee4_SetFromArgAndTable4fe71c();
    state_index = Obj6a5944_GetStateIndex();
    ((struct ObjUntyped *)(state_index == 0xa ? 0 : -1))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((uint32_t)(uintptr_t)HandlerTable4c5ee8_KeyCallback_45be40);
    ((struct Game *)(g_game))->Game_ClearFlags(0x200);
    return 0;
}

/* 0x443f90 */
uint32_t AM_FASTCALL Obj696ef4_DeleteOnReturnOrEscapeKey(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x443f90);
    if (arg_2 != 0 && (arg_1 == 0xd || arg_1 == 0x1b)) {
        Obj6a69a0_ClearFieldAndPostMessage();
        uint32_t esi = g_timerEventId;
        if (esi != 0) {
            ((struct SmackMovie *)((void *)esi))->Timer_StopEvent();
            lib_operator_delete(esi);
        }
        g_timerEventId = 0;
    }
    return 1;
}

/* 0x443fd0 */
uint32_t ObjUntyped::List4fe4c0_IsCurrentSubRecordNameDifferent(void)
{
    int32_t arg_1 = (int32_t)this;
    struct AiDefaultSubRecord *sub;
    const unsigned char *left;
    const unsigned char *right;

    AM_TRACE(0x443fd0);
    sub = (struct AiDefaultSubRecord *)(uintptr_t)(uint32_t)List4fe4c0_GetCurrentSubRecord();
    if (arg_1 == 0)
        return 1;

    left = (const unsigned char *)(&sub->smack_file_name[0x41]);
    right = (const unsigned char *)(uintptr_t)s_4bccf8;
    for (;;) {
        if (*left != *right)
            return 1;
        if (*left == 0)
            return 0;
        if (left[1] != right[1])
            return 1;
        if (left[1] == 0)
            return 0;
        left += 2;
        right += 2;
    }
}
