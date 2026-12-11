#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/010_main_frame_3.h"

/* 0x409890 */
uint32_t ObjUntyped::GameWnd_OnTimer(int32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x409890);
    if ((uint32_t)arg_2 == (uint32_t)((struct CMainFrame *)(uintptr_t)arg_1)->timer_id)
        Lobby_UpdateItemTexts_4671c0();
    return 0;
}

/* 0x4098b0 */
uint32_t WM_COMMAND_32778_Set_g_60c2e0_0_4098b0(void)
{
    AM_TRACE(0x4098b0);
    g_60c2e0 = 0;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x4098c0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32778_CallVtableSlot0With1_4098c0(void *arg_1)
{
    AM_TRACE(0x4098c0);
    struct CCmdUI * ui = (struct CCmdUI *)arg_1;

#ifdef _MSC_VER
    (ui->*ui->vtbl->Enable)(1);
    return 0;
#else
    AM_THISCALL uint32_t (*enable)(struct CCmdUI *, int32_t) =
        (AM_THISCALL uint32_t (*)(struct CCmdUI *, int32_t))ui->vtbl->Enable;
    return (((struct ObjUntyped *)(ui))->*am_pmf_at((const void *)(enable), (uint32_t (ObjUntyped::**)(int32_t))0))(1);
#endif
}

/* 0x4098d0 */
uint32_t CMainFrame_OnCommand32779_Set60c2e0To2_4098d0(void)
{
    AM_TRACE(0x4098d0);
    g_60c2e0 = 2;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x4098e0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32779_CallVtableSlot0With1_4098e0(void *arg_1)
{
    AM_TRACE(0x4098e0);
    struct CCmdUI *ui = (struct CCmdUI *)(arg_1);
#ifdef _MSC_VER
    (ui->*ui->vtbl->Enable)(1);
#else
    (((struct CCmdUI *)(ui))->*(ui->vtbl->Enable))(1);
#endif
    return 0;
}

/* 0x4098f0 */
uint32_t CMainFrame_OnCommand32782_Empty_4098f0(void)
{
    AM_TRACE(0x4098f0);
    return 0;
}

/* 0x409900 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32782_Empty_409900(uint32_t arg_1)
{
    AM_TRACE(0x409900);
    return 0x4;
}

/* 0x409910 */
uint32_t CMainFrame_Command_32784_409910(void)
{
    AM_TRACE(0x409910);
    g_4fe140 = 1;
    return 0;
}

/* 0x409920 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32784_SetCheckFromByte4fe140(void *obj)
{
    struct Fn409920Vtable {
        void *slot_0;
        AM_THISCALL uint32_t (*slot_1)(void *, int32_t);
    } *vtable;
    int32_t value;

    AM_TRACE(0x409920);
    value = (int32_t)(int8_t)g_4fe140;
    vtable = *(struct Fn409920Vtable **)obj;
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409940 */
void Game_ToggleField24_Thunk_409940(void)
{
    AM_TRACE(0x409940);
    ((struct Game *)(g_game))->Game_ToggleField24();
}

/* 0x409950 */
uint32_t Game_ToggleMute_Thunk_409950(void)
{
    AM_TRACE(0x409950);

    return ((struct Game *)(g_game))->Game_ToggleMute_423ba0();
}

/* 0x409960 */
uint32_t CMainFrame_EmptyCommand_409960(void)
{
    AM_TRACE(0x409960);
    return 0;
}

/* 0x409970 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32797_Empty_409970(uint32_t arg_1)
{
    AM_TRACE(0x409970);
    return 0x4;
}

/* 0x409980 */
uint32_t Counter4e2e74_IncrementMod3(void)
{
    AM_TRACE(0x409980);
    g_4e2e74 = g_4e2e74 + 1;
    if (g_4e2e74 != 3) {
        return 0;
    }
    g_4e2e74 = 0;
    return 0;
}

/* 0x4099a0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32798_SetCheckFrom4e2e74(void *arg_1)
{
    AM_TRACE(0x4099a0);
    struct Fn4099a0Vtable {
        void *slot_0;
        AM_THISCALL uint32_t (*slot_1)(void *, int32_t);
    } *vtable = *(struct Fn4099a0Vtable **)arg_1;
    return (((struct ObjUntyped *)(arg_1))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))((int32_t)(int8_t)g_4e2e74);
}

/* 0x4099c0 */
uint32_t CMainFrame_OnCommand32799_Set4fe150To1_4099c0(void)
{
    AM_TRACE(0x4099c0);
    g_4fe150 = 1;
    return 0;
}

/* 0x4099d0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32799_Enable_4099d0(void *arg_1)
{
    AM_TRACE(0x4099d0);
    struct CCmdUI *ui = (struct CCmdUI *)arg_1;
#ifdef _MSC_VER
    (ui->*ui->vtbl->Enable)(1);
#else
    (((struct CCmdUI *)(ui))->*(ui->vtbl->Enable))(1);
#endif
    return 0;
}

/* 0x4099e0 */
uint32_t Flag4abb38_ToggleAndSetFlag4e2e70(void)
{
    AM_TRACE(0x4099e0);
    uint8_t cl = g_4abb38;
    uint8_t al = (cl == 0);
    g_4abb38 = al;
    uint8_t cl2 = (al == 0);
    g_4e2e70 = cl2;
    return 0;
}

struct fn_409a00_obj;

struct fn_409a00_vtable {
    AM_THISCALL uint32_t (*slot_0x00)(struct fn_409a00_obj *self, uint32_t enabled);
    AM_THISCALL uint32_t (*slot_0x04)(struct fn_409a00_obj *self, int32_t value);
};

struct fn_409a00_obj {
    const struct fn_409a00_vtable *vtable;
};

/* 0x409a00 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x8020(void *arg_1)
{
    struct fn_409a00_obj *obj = (struct fn_409a00_obj *)arg_1;
    const struct fn_409a00_vtable *vtable;
    int32_t value;

    AM_TRACE(0x409a00);

    value = (int32_t)(int8_t)g_4abb38;
    vtable = obj->vtable;
    (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(vtable->slot_0x04), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(vtable->slot_0x00), (uint32_t (ObjUntyped::**)(uint32_t))0))((uint32_t)(g_4e2e68 == 0));
}

/* 0x409a30 */
uint32_t Game_IsField68NonZero(void)
{
    AM_TRACE(0x409a30);
    return g_game->net_role != 0;
}

/* 0x409a50 */
uint32_t CMainFrame_OnCommand40012_Set60c2e0To4_409a50(void)
{
    AM_TRACE(0x409a50);
    g_60c2e0 = 4;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x409a60 */
uint32_t AM_STDCALL ShowPads_UpdateUI_409a60(void *arg_1)
{
    AM_TRACE(0x409a60);
    struct CCmdUI *ui = (struct CCmdUI *)(arg_1);
#ifdef _MSC_VER
    (ui->*ui->vtbl->Enable)(1);
#else
    (((struct CCmdUI *)(ui))->*(ui->vtbl->Enable))(1);
#endif
    return 0;
}

/* 0x409a70 */
uint32_t CMainFrame_OnCommand40017_Set60c2e0To3_409a70(void)
{
    AM_TRACE(0x409a70);
    g_60c2e0 = 3;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x409a80 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand40017_409a80(void *arg_1)
{
    AM_TRACE(0x409a80);
    struct CCmdUI *ui = (struct CCmdUI *)(arg_1);
#ifdef _MSC_VER
    (ui->*ui->vtbl->Enable)(1);
#else
    (((struct CCmdUI *)(ui))->*(ui->vtbl->Enable))(1);
#endif
    return 0;
}

/* 0x409a90 */
uint32_t CMainFrame_Command_40014_409a90(void)
{
    AM_TRACE(0x409a90);
    return 0;
}

/* 0x409aa0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand40014_Empty_409aa0(uint32_t arg_1)
{
    AM_TRACE(0x409aa0);
    return arg_1;
}

/* 0x409ab0 */
uint32_t CMainFrame_OnCommand40029_Set60c2e0To5_409ab0(void)
{
    AM_TRACE(0x409ab0);
    g_60c2e0 = 5;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x409ac0 */
uint32_t CMainFrame_OnCommand40030_Set60c2e0To6_409ac0(void)
{
    AM_TRACE(0x409ac0);
    g_60c2e0 = 6;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x409ad0 */
uint32_t Flag4fe148_Toggle(void)
{
    AM_TRACE(0x409ad0);
    uint8_t cl = g_4fe148;
    uint8_t al = (cl == 0);
    g_4fe148 = al;
    return 0;
}

/* 0x409af0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x9c5f_Flag4fe148(void *arg_1)
{
    AM_TRACE(0x409af0);

    struct Fn409af0Vtable {
        void *slot_0;
        AM_THISCALL uint32_t (*slot_1)(void *, int32_t);
    } *vtable = *(struct Fn409af0Vtable **)arg_1;
    return (((struct ObjUntyped *)(arg_1))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))((int32_t)(int8_t)g_4fe148);
}

/* 0x409b10 */
uint32_t CMainFrame::CMainFrame_409b10(void)
{
    struct CMainFrame * arg_1 = this;
    AM_TRACE(0x409b10);
    if (arg_1->records_marked != 0) {
        arg_1->records_marked = 0;
        Stats_Load();
        return 0;
    }
    Rec4fe4c0_SetBit0OnAllRecordsAndSubentries();
    arg_1->records_marked = 1;
    return 0;
}

/* 0x409b40 */
uint32_t CMainFrame_OnCmd0x9c60_CycleByte4e2e80(void)
{
    AM_TRACE(0x409b40);
    g_4e2e80 = g_4e2e80 + 1;
    if (g_4e2e80 != 3) {
        goto	loc_409b57;
    }
    g_4e2e80 = 0;
loc_409b57:
    return 0;
}

/* 0x409b60 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x9c60_Mode4e2e80(void *arg_1)
{
    AM_TRACE(0x409b60);
    uint32_t vtable = *(uint32_t *)arg_1;
    int8_t arg = (int8_t)g_4e2e80;
    AM_THISCALL uint32_t (*handler)(void *, int) = (AM_THISCALL uint32_t (*)(void *, int))*(void **)(vtable + 4);
    return (((struct ObjUntyped *)(arg_1))->*am_pmf_at((const void *)(handler), (uint32_t (ObjUntyped::**)(int))0))(arg);
}

/* 0x409b80 */
uint32_t AM_FASTCALL Globals4e2e30_ToggleFlagPair(uint32_t ecx, uint32_t edx)
{
    uint8_t new_flag;
    uint8_t old_pair;

    (void)ecx;
    AM_TRACE(0x409b80);
    old_pair = g_invulnerable;
    new_flag = (uint8_t)(g_4e2e30 == 0);
    g_4e2e30 = new_flag;
    g_invulnerable = (uint8_t)(old_pair == 0);
    g_4e2e80 = (uint8_t)(new_flag != 0);
    g_flipAllahMode = (uint8_t)(new_flag != 0);
    g_4e2e74 = (uint8_t)(new_flag != 0 ? 2 : 0);
    ((struct ObjUntyped *)(1))->Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0();
    return ((struct CMainFrame *)(g_main_wnd))->CMainFrame_409b10();
}

/* 0x409be0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x9c61_Flag4e2e30(void *arg_1)
{
    AM_TRACE(0x409be0);
    struct CCmdUI *ui = (struct CCmdUI *)arg_1;
#ifdef _MSC_VER
    (ui->*(ui->vtbl->SetCheck))((int32_t)(int8_t)g_4e2e30);
    return 0;
#else
    AM_THISCALL uint32_t (*set_check)(struct CCmdUI *, int32_t) =
        (AM_THISCALL uint32_t (*)(struct CCmdUI *, int32_t))ui->vtbl->SetCheck;
    return (((struct ObjUntyped *)(ui))->*am_pmf_at((const void *)(set_check), (uint32_t (ObjUntyped::**)(int32_t))0))((int32_t)(int8_t)g_4e2e30);
#endif
}

/* 0x409c00 */
uint32_t Flag4e2e3c_Toggle(void)
{
    AM_TRACE(0x409c00);
    uint8_t cl = g_4e2e3c;
    uint8_t al = (cl == 0);
    g_4e2e3c = al;
    return al;
}

struct fn_409c20_obj;

struct fn_409c20_vtable {
    void *slot_0x00;
    AM_THISCALL uint32_t (*slot_0x04)(struct fn_409c20_obj *self, int32_t value);
};

struct fn_409c20_obj {
    const struct fn_409c20_vtable *vtable;
};

/* 0x409c20 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x9c62_Flag4e2e3c(void *arg_1)
{
    struct fn_409c20_obj *obj = (struct fn_409c20_obj *)arg_1;
    int32_t value;

    AM_TRACE(0x409c20);

    value = (int32_t)(int8_t)g_4e2e3c;
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(obj->vtable->slot_0x04), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409c40 */
uint32_t Flag4e2e34_Toggle(void)
{
    AM_TRACE(0x409c40);
    uint8_t val = g_cheatParalysis;
    uint8_t result = (val == 0);
    g_cheatParalysis = result;
    return result;
}

struct fn_409c60_obj;

struct fn_409c60_vtable {
    void *slot_0x00;
    AM_THISCALL uint32_t (*slot_0x04)(struct fn_409c60_obj *self, int32_t value);
};

struct fn_409c60_obj {
    const struct fn_409c60_vtable *vtable;
};

/* 0x409c60 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x9c63_Flag4e2e34(void *arg_1)
{
    struct fn_409c60_obj *obj = (struct fn_409c60_obj *)arg_1;
    int32_t value;

    AM_TRACE(0x409c60);

    value = (int32_t)(int8_t)g_cheatParalysis;
    return (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)(obj->vtable->slot_0x04), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409c80 */
uint32_t Flag4e2e38_Toggle(void)
{
    AM_TRACE(0x409c80);
    uint8_t cl = g_4e2e38;
    uint8_t al = (cl == 0);
    g_4e2e38 = al;
    return al;
}

/* 0x409ca0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCmd0x9c64_Flag4e2e38(void *arg_1)
{
    AM_TRACE(0x409ca0);
    struct CCmdUI *ui = (struct CCmdUI *)arg_1;
    (((struct CCmdUI *)(ui))->*(ui->vtbl->SetCheck))((int32_t)(int8_t)g_4e2e38);
    return 0;
}

/* 0x409cc0 */
uint32_t CMainFrame_OnCommand40037_Empty_409cc0(void)
{
    AM_TRACE(0x409cc0);
    return 0;
}

/* 0x409cd0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand40037_Empty_409cd0(uint32_t arg_1)
{
    AM_TRACE(0x409cd0);
    return 0x4;
}

/* 0x409ce0 */
uint32_t Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0(void)
{
    AM_TRACE(0x409ce0);
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    Obj6a5944_CallCallbackThenFn4206a0();
    return 0;
}

/* 0x409cf0 */
uint32_t ObjUntyped::Obj4a2ba4_ScalarDeletingDestructor(uint8_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x409cf0);
    ((struct ObjUntyped *)((void *)arg_1))->Obj4a2ba4_DestructAndDestroyMenu();
    if (arg_2 & 1) {
        lib_operator_delete(arg_1);
    }
    return arg_1;
}

/* 0x409d10 */
uint32_t ObjUntyped::Obj4a2ba4_DestructAndDestroyMenu(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x409d10);
    struct CObject *object = (struct CObject *)(arg_1);

    object->vtable = (const struct CObjectVtable *)(a_4a2ba4);
    uint32_t result = ((struct ObjUntyped *)((int32_t)arg_1))->lib_CMenu_DestroyMenu();
    object->vtable = (const struct CObjectVtable *)(g_vtbl_4a1cc4);
    return result;
}
