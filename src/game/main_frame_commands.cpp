#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x409890 */
uint32_t ObjUntyped::CMainFrame_OnTimer(int32_t timer_id)
{
    int32_t frame = (int32_t)this;
    if ((uint32_t)timer_id == (uint32_t)((struct CMainFrame *)(uintptr_t)frame)->timer_id)
        Lobby_RefreshFocusedPlayerLabels();
    return 0;
}

/* 0x4098b0 */
uint32_t Map_ClearDebugMode(void)
{
    g_mapDebugMode = 0;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x4098c0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateClearMapOfMarks(void *cmdui)
{
    struct CCmdUI * ui = (struct CCmdUI *)cmdui;

    (ui->*ui->vtbl->Enable)(1);
    return 0;
}

/* 0x4098d0 */
uint32_t Map_SelectDebugModeTwo(void)
{
    g_mapDebugMode = 2;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x4098e0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateShowElevationContours(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)(cmdui);
    (ui->*ui->vtbl->Enable)(1);
    return 0;
}

/* 0x4098f0 */
uint32_t CMainFrame_OnCommand800e(void)
{
    return 0;
}

/* 0x409900 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand800e(uint32_t unused_cmdui)
{
    return 0x4;
}

/* 0x409910 */
uint32_t CMainFrame_Command_32784(void)
{
    g_commandLatched = 1;
    return 0;
}

/* 0x409920 */
uint32_t AM_STDCALL CMainFrame_UpdateLatchedCommandCheck(void *obj)
{
    struct Fn409920Vtable {
        void *slot_0;
        uint32_t (*slot_1)(void *, int32_t);
    } *vtable;
    int32_t value;

    value = (int32_t)(int8_t)g_commandLatched;
    vtable = *(struct Fn409920Vtable **)obj;
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409940 */
void Audio_DispatchMusicToggle(void)
{
    ((struct Game *)(g_game))->ToggleMusic();
}

/* 0x409950 */
uint32_t Audio_DispatchSfxToggle(void)
{

    return ((struct Game *)(g_game))->ToggleSfx();
}

/* 0x409960 */
uint32_t CMainFrame_EmptyCommand(void)
{
    return 0;
}

/* 0x409970 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand801d(uint32_t unused_cmdui)
{
    return 0x4;
}

/* 0x409980 */
uint32_t Game_CycleWaypointMode(void)
{
    g_waypointMode = g_waypointMode + 1;
    if (g_waypointMode != 3) {
        return 0;
    }
    g_waypointMode = 0;
    return 0;
}

/* 0x4099a0 */
uint32_t AM_STDCALL CMainFrame_UpdateWaypointModeCheck(void *cmdui)
{
    struct Fn4099a0Vtable {
        void *slot_0;
        uint32_t (*slot_1)(void *, int32_t);
    } *vtable = *(struct Fn4099a0Vtable **)cmdui;
    return (((struct ObjUntyped *)(cmdui))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))((int32_t)(int8_t)g_waypointMode);
}

/* 0x4099c0 */
uint32_t Game_RequestTargetTrace(void)
{
    g_targetDebugLabels = 1;
    return 0;
}

/* 0x4099d0 */
uint32_t AM_STDCALL CMainFrame_EnableTargetTraceCommand(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)cmdui;
    (ui->*ui->vtbl->Enable)(1);
    return 0;
}

/* 0x4099e0 */
uint32_t Game_ToggleVariableTimestepOption(void)
{
    uint8_t cl = g_reseedObjectRandom;
    uint8_t al = (cl == 0);
    g_reseedObjectRandom = al;
    uint8_t cl2 = (al == 0);
    g_fixedTimestep = cl2;
    return 0;
}

struct CMainFrame_UpdateVariableTimestepCommand_obj;

struct CMainFrame_UpdateVariableTimestepCommand_vtable {
    uint32_t (*slot_0x00)(struct CMainFrame_UpdateVariableTimestepCommand_obj *self, uint32_t enabled);
    uint32_t (*slot_0x04)(struct CMainFrame_UpdateVariableTimestepCommand_obj *self, int32_t value);
};

struct CMainFrame_UpdateVariableTimestepCommand_obj {
    const struct CMainFrame_UpdateVariableTimestepCommand_vtable *vtable;
};

/* 0x409a00 */
uint32_t AM_STDCALL CMainFrame_UpdateVariableTimestepCommand(void *cmdui)
{
    struct CMainFrame_UpdateVariableTimestepCommand_obj *obj = (struct CMainFrame_UpdateVariableTimestepCommand_obj *)cmdui;
    const struct CMainFrame_UpdateVariableTimestepCommand_vtable *vtable;
    int32_t value;

    value = (int32_t)(int8_t)g_reseedObjectRandom;
    vtable = obj->vtable;
    (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(vtable->slot_0x04), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(vtable->slot_0x00), (uint32_t (ObjUntyped::**)(uint32_t))0))((uint32_t)(g_playSetupStarted == 0));
}

/* 0x409a30 */
uint32_t Game_HasNetRole(void)
{
    return g_game->network_role != 0;
}

/* 0x409a50 */
uint32_t Map_SelectDebugModeFour(void)
{
    g_mapDebugMode = 4;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x409a60 */
uint32_t AM_STDCALL ShowPads_UpdateUI(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)(cmdui);
    (ui->*ui->vtbl->Enable)(1);
    return 0;
}

/* 0x409a70 */
uint32_t Map_SelectDebugModeThree(void)
{
    g_mapDebugMode = 3;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x409a80 */
uint32_t AM_STDCALL CMainFrame_OnUpdateShowBITPADS(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)(cmdui);
    (ui->*ui->vtbl->Enable)(1);
    return 0;
}

/* 0x409a90 */
uint32_t CMainFrame_Command_40014(void)
{
    return 0;
}

/* 0x409aa0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateFogOfWar(uint32_t cmdui)
{
    return cmdui;
}

/* 0x409ab0 */
uint32_t Map_SelectDebugModeFive(void)
{
    g_mapDebugMode = 5;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x409ac0 */
uint32_t Map_SelectDebugModeSix(void)
{
    g_mapDebugMode = 6;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x409ad0 */
uint32_t Game_ToggleTargetTrace(void)
{
    uint8_t cl = g_targetTraceToggle;
    uint8_t al = (cl == 0);
    g_targetTraceToggle = al;
    return 0;
}

/* 0x409af0 */
uint32_t AM_STDCALL CMainFrame_UpdateTargetTraceCheck(void *cmdui)
{

    struct Fn409af0Vtable {
        void *slot_0;
        uint32_t (*slot_1)(void *, int32_t);
    } *vtable = *(struct Fn409af0Vtable **)cmdui;
    return (((struct ObjUntyped *)(cmdui))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))((int32_t)(int8_t)g_targetTraceToggle);
}

/* 0x409b10 */
uint32_t CMainFrame::CMainFrame_ToggleRecordsMarked(void)
{
    struct CMainFrame * frame = this;
    if (frame->mark_progress != 0) {
        frame->mark_progress = 0;
        Progress_LoadPlayer();
        return 0;
    }
    Progress_MarkCampaignsAndScenarios();
    frame->mark_progress = 1;
    return 0;
}

/* 0x409b40 */
uint32_t Game_CycleCheatMode(void)
{
    g_cheatPairMode = g_cheatPairMode + 1;
    if (g_cheatPairMode != 3) {
        goto	done;
    }
    g_cheatPairMode = 0;
done:
    return 0;
}

/* 0x409b60 */
uint32_t AM_STDCALL CMainFrame_UpdateCheatModeCheck(void *cmdui)
{
    uint32_t vtable = *(uint32_t *)cmdui;
    int8_t arg = (int8_t)g_cheatPairMode;
    uint32_t (*handler)(void *, int) = (uint32_t (*)(void *, int))*(void **)(vtable + 4);
    return (((struct ObjUntyped *)(cmdui))->*am_pmf_at((const void *)(handler), (uint32_t (ObjUntyped::**)(int))0))(arg);
}

/* 0x409b80 */
uint32_t AM_FASTCALL Game_ToggleCombinedCheat(uint32_t ecx, uint32_t edx)
{
    uint8_t new_flag;
    uint8_t old_pair;

    (void)ecx;
    old_pair = g_invulnerability;
    new_flag = (uint8_t)(g_cheatPairFlag == 0);
    g_cheatPairFlag = new_flag;
    g_invulnerability = (uint8_t)(old_pair == 0);
    g_cheatPairMode = (uint8_t)(new_flag != 0);
    g_allahMode = (uint8_t)(new_flag != 0);
    g_waypointMode = (uint8_t)(new_flag != 0 ? 2 : 0);
    ((struct ObjUntyped *)(1))->Map_SetDebugModeAndEnableCellSearch();
    return ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ToggleRecordsMarked();
}

/* 0x409be0 */
uint32_t AM_STDCALL CMainFrame_UpdateCombinedCheatCheck(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)cmdui;
    (ui->*(ui->vtbl->SetCheck))((int32_t)(int8_t)g_cheatPairFlag);
    return 0;
}

/* 0x409c00 */
uint32_t Flag4e2e3c_Toggle(void)
{
    uint8_t cl = g_command9c62Checked;
    uint8_t al = (cl == 0);
    g_command9c62Checked = al;
    return al;
}

struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_obj;

struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_vtable {
    void *slot_0x00;
    uint32_t (*slot_0x04)(struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_obj *self, int32_t value);
};

struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_obj {
    const struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_vtable *vtable;
};

/* 0x409c20 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c(void *cmdui)
{
    struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_obj *obj = (struct CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c_obj *)cmdui;
    int32_t value;

    value = (int32_t)(int8_t)g_command9c62Checked;
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(obj->vtable->slot_0x04), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409c40 */
uint32_t Game_ToggleParalysis(void)
{
    uint8_t val = g_cheatParalysis;
    uint8_t result = (val == 0);
    g_cheatParalysis = result;
    return result;
}

struct CMainFrame_UpdateParalysisCheck_obj;

struct CMainFrame_UpdateParalysisCheck_vtable {
    void *slot_0x00;
    uint32_t (*slot_0x04)(struct CMainFrame_UpdateParalysisCheck_obj *self, int32_t value);
};

struct CMainFrame_UpdateParalysisCheck_obj {
    const struct CMainFrame_UpdateParalysisCheck_vtable *vtable;
};

/* 0x409c60 */
uint32_t AM_STDCALL CMainFrame_UpdateParalysisCheck(void *cmdui)
{
    struct CMainFrame_UpdateParalysisCheck_obj *obj = (struct CMainFrame_UpdateParalysisCheck_obj *)cmdui;
    int32_t value;

    value = (int32_t)(int8_t)g_cheatParalysis;
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(obj->vtable->slot_0x04), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409c80 */
uint32_t Flag4e2e38_Toggle(void)
{
    uint8_t cl = g_drawPointHitDebug;
    uint8_t al = (cl == 0);
    g_drawPointHitDebug = al;
    return al;
}

/* 0x409ca0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand0x9c64_Flag4e2e38(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)cmdui;
    (((struct CCmdUI *)(ui))->*(ui->vtbl->SetCheck))((int32_t)(int8_t)g_drawPointHitDebug);
    return 0;
}

/* 0x409cc0 */
uint32_t CMainFrame_OnNoCDOK(void)
{
    return 0;
}

/* 0x409cd0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateNoCDOK(uint32_t unused_cmdui)
{
    return 0x4;
}

/* 0x409ce0 */
uint32_t Screen_RequestRedraw(void)
{
    Screen_Invalidate();
    Screen_RedrawAndRefresh();
    return 0;
}

/* 0x409cf0 */
uint32_t ObjUntyped::Menu_DeleteScalar(uint8_t delete_flags)
{
    uint32_t menu = (uint32_t)this;
    ((struct ObjUntyped *)((void *)menu))->Menu_Destroy();
    if (delete_flags & 1) {
        lib_operator_delete(menu);
    }
    return menu;
}

/* 0x409d10 */
uint32_t ObjUntyped::Menu_Destroy(void)
{
    void * menu = (void *)this;
    struct CObject *object = (struct CObject *)(menu);

    object->vtable = (const struct CObjectVtable *)(g_menuVtable);
    uint32_t destroy_result = ((struct ObjUntyped *)((int32_t)menu))->lib_CMenu_DestroyMenu();
    object->vtable = (const struct CObjectVtable *)(g_objectVtable);
    return destroy_result;
}
