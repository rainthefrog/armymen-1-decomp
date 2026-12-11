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

#include "hybrid/125_screen.h"

/* 0x463c10 */
uint32_t ObjUntyped::Title2Screen_Create_463c10(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x463c10);
    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    g_game->map_loaded = 0;
    if (g_campaignCount != 0 && (int32_t)(g_currentEntryIndex + 4) < (int32_t)g_campaignCount) {
        uint32_t esi = (unsigned int)(Obj6a5944_Create((uint32_t)a_4d15dc, (uint32_t)g_4d15d8));
        Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)((void *)esi), (const struct Rec462e70 *)((int32_t)a_4d15d8));
        ((struct Obj6a5944 *)(esi))->Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0();
        ((struct Obj4490d0 *)esi)->field_0x010 = 1;
        *(uint32_t *)arg_1 = esi;
        ((struct ObjUntyped *)(0))->SetSubState_420610();
        return 0;
    }
    uint32_t esi = (unsigned int)(Obj6a5944_Create((uint32_t)a_4d145c, (uint32_t)g_4d1458));
    Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)((void *)esi), (const struct Rec462e70 *)((int32_t)a_4d1458));
    ((struct Obj6a5944 *)(esi))->Obj6a5944_LoadCampaignFiles_463d40();
    ((struct Obj4490d0 *)esi)->field_0x010 = 1;
    *(uint32_t *)arg_1 = esi;
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    return 0;
}

/* 0x463cc0 */
uint32_t ObjUntyped::Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x463cc0);
    uint32_t esi;
    esi = arg_1;
    Arr6a4f60_FreeAll_45da90();
    Audio_ReleaseAllEntries();
    ((struct ObjUntyped *)((void *)esi))->Obj462740_ReleaseHeldAndSetSubState0();
    return 0;
}

/* 0x463ce0 */
uint32_t Title2Screen_AdvanceEntryIndex_463ce0(void)
{
    AM_TRACE(0x463ce0);

    uint32_t eax = g_currentEntryIndex;
    uint32_t esi = eax + 4;
    g_leafEntryIndex = 0;
    uint32_t ecx = esi + 4;

    if ((int32_t)ecx < (int32_t)g_campaignCount) {
        g_currentEntryIndex = esi;
        ((struct Obj6a5944 *)(g_lobby))->Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0();
        return 0;
    }

    ((struct ObjUntyped *)(&g_lobby))->Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0();
    g_currentEntryIndex = esi;
    ((struct ObjUntyped *)(&g_lobby))->Title2Screen_Create_463c10();
    return 0;
}

/* 0x463d40 */
uint32_t Obj6a5944::Obj6a5944_LoadCampaignFiles_463d40(void)
{
    struct Obj6a5944 * self_ = this;
    struct Obj45cc50 *base;
    struct Obj6a5050 *obj;
    int32_t i;

    AM_TRACE(0x463d40);
    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    base = self_->children[0];
    i = (int32_t)((struct Obj45cc50 *)(base))->Campaign_ClearCountersAndLoadFiles();
    while (i < (int32_t)g_campaignCount) {
        obj = (struct Obj6a5050 *)base->children[i];
        Flags_OrMaskOrClearIfZero(obj, 1);
        obj->needs_redraw = 1;
        i++;
    }
    return g_campaignCount;
}

/* 0x463da0 */
uint32_t Obj6a5944::Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0(void)
{
    struct Obj6a5944 * arg_1 = this;
    AM_TRACE(0x463da0);
    struct Obj45cc50 *base;
    void **slots;
    struct AiDefaultRecord *rec;
    struct Obj4490d0 *obj;
    uint32_t i;
    uint32_t idx;

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();

    base = arg_1->children[0];
    slots = base->children;
    idx = 0;
    i = g_currentEntryIndex;

    if ((int32_t)i < (int32_t)g_campaignCount) {
        do {
            rec = g_4fe4c0_table[i];
            if (rec != NULL) {
                obj = (struct Obj4490d0 *)slots[idx];
                SetText_45e6f0(obj, (char *)rec->unknown_0x00c);
                Obj6a5050_SetField038_45eac0((struct Obj6a5050 *)((int32_t)(uintptr_t)obj), rec->record_id);
                Obj_SetField28To34ByIndex_45eae0((void *)(uintptr_t)obj, 2, (uint32_t)(uintptr_t)am_fnaddr_of(&Game::List4fe4c0_SelectRecordFromField38AndEnterState4));
                obj->field_0x03c = 1;
                idx++;
            }
            i++;
        } while ((int32_t)i < (int32_t)g_campaignCount);
    }

    if ((int32_t)idx < (int32_t)g_campaignCount) {
        i = idx;
        do {
            obj = (struct Obj4490d0 *)slots[i];
            Flags_OrMaskOrClearIfZero(obj, 1);
            obj->field_0x03c = 1;
            i++;
        } while ((int32_t)i < (int32_t)g_campaignCount);
    }

    return 0;
}

/* 0x463e80 */
uint32_t Game::List4fe4c0_SelectRecordFromField38AndEnterState4(void)
{
    struct Game * arg_1 = this;
    struct AiDefaultRecord *record;
    struct AiDefaultSubRecord *sub;

    AM_TRACE(0x463e80);

    g_leafEntryIndex = 0;
    g_subRecordIndex = 0;
    g_currentEntryIndex = ((struct ObjUntyped *)((uint32_t)arg_1->sub_state))->Table4fe4c0_FindIndexById();
    record = g_4fe4c0_table[g_currentEntryIndex];
    g_6a5a90 = (uint32_t)record;

    g_game->record_id = record->record_id;
    sub = &record->sub_entries[g_subRecordIndex];
    g_game->sub_record_id = sub->key;
    g_game->key = sub->leaf_entries[g_leafEntryIndex].key;

    Globals4fdfb8_SetValuesKeepingPrevious((int32_t)g_currentEntryIndex, (int32_t)g_subRecordIndex, (int32_t)g_leafEntryIndex);
    ((struct ObjUntyped *)(4))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x463f30 */
uint32_t ObjUntyped::ScreenSelectMission_Construct(void)
{
    void * self = (void *)this;
    AM_TRACE(0x463f30);
    int32_t count = (int32_t)(g_4fe718 - (g_subRecordIndex & ~3u));
    const struct Rec462e70 *desc;
    struct Obj6a5944 *screen;
    struct AiDefaultRecord *record;
    int32_t index;

    Table4d8108_MuteActiveCategories();
    Audio_ReleaseAllEntries();
    List4fe4c0_SelectLastFlaggedSubRecordAndEntry();

    if (count > 4)
        count = 4;
    if (count > 0 && count <= 4)
        desc = (const struct Rec462e70 *)a_4d1758;
    else
        desc = (const struct Rec462e70 *)self;

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    screen = Obj6a5944_Create((uint32_t)(uintptr_t)&desc->field_0x004,
                       desc->field_0x000);
    Obj6a5944_CreateChildrenFromDescriptor(screen, desc);

    index = ((struct ObjUntyped *)(((struct Game *)(uintptr_t)g_4b3f70)->record_id))->Table4fe4c0_FindIndexById();
    record = g_4fe4c0_table[index];
    if (Obj_SetImageNameAndLoad_4628c0(screen, record->image_name) != 0)
        return 0xffffffffu;

    ((struct Obj6a5944 *)(screen))->Obj6a5944_SetTextAndFlagsOfFourGroups_464060();
    screen->needs_redraw = 1;
    *(struct Obj6a5944 **)self = screen;
    Audio_OpenAndDispatchPendingFlags();
    Audio_StartSoundByIdAndFlags(record->sound_id, 0x808, 0);
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    return 0;
}

/* 0x464000 */
uint32_t ObjUntyped::G4b3f70_StopAudioOfTable4fe4c0EntryById_464000(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x464000);
    struct Game *game = g_game;
    int32_t index = ((struct ObjUntyped *)(game->record_id))->Table4fe4c0_FindIndexById();
    struct AiDefaultRecord *entry = g_4fe4c0_table[index];
    ((struct ObjUntyped *)(entry->sound_id))->Audio_StopEntryAndKillLinkedById_403440();
    ((struct ObjUntyped *)((void *)(uintptr_t)arg_1))->Obj462740_ReleaseHeldAndSetSubState0();
    return 0;
}

/* 0x464030 */
uint32_t Title2Screen_AdvanceG4fe720StopAudioCreate_464030(void)
{
    AM_TRACE(0x464030);
    g_subRecordIndex = g_subRecordIndex + 4;
    ((struct ObjUntyped *)((uint32_t)a_6a5944))->G4b3f70_StopAudioOfTable4fe4c0EntryById_464000();
    ((struct ObjUntyped *)(a_6a5944))->Title2Screen_Create_463c10();
    return 0;
}

/* 0x464060 */
void Obj6a5944::Obj6a5944_SetTextAndFlagsOfFourGroups_464060(void)
{
    struct Obj6a5944 * screen = this;
    AM_TRACE(0x464060);

    uint32_t base = g_subRecordIndex & ~3u;
    for (uint32_t i = 0; i < 4; i++) {
        struct AiDefaultRecord *rec = (struct AiDefaultRecord *)(uintptr_t)g_6a5a90;
        Obj45cc50_SetTextAndFlags_45dac0(screen->children[base + i], &rec->sub_entries[base + i]);
    }
}

/* 0x4640a0 */
uint32_t Obj6a5050::MapEntry_CheckFileAndEnterScreen(void)
{
    struct Obj6a5050 * obj = this;
    AM_TRACE(0x4640a0);

    g_game->key = obj->field_0x038 & 0xffff;
    g_game->sub_record_id = (uint32_t)obj->field_0x038 >> 16;
    g_game->mission_selected = 1;

    struct AiDefaultRecord *rec = g_4fe4c0_table[g_currentEntryIndex];
    int32_t sub_index = Rec4fe4c0_FindSubIndexByWord(rec, g_game->sub_record_id);
    g_subRecordIndex = sub_index;
    struct AiDefaultSubRecord *sub = &rec->sub_entries[sub_index];
    int32_t leaf_index = Rec4fe4c0Sub_FindIndexByKey(sub, g_game->key);
    g_leafEntryIndex = leaf_index;
    struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[leaf_index];

    if (leaf_index > 0) {
        uint16_t previous_key = (uint16_t)(g_game->key - 1);
        if (CheckNewPlayer(g_6a6488_Get(), previous_key) == 0) {
            CString message;
            ((struct ObjUntyped *)(&message))->lib_CString_CString_LPCSTR((char *)s_4d3a50);
            ((struct ObjUntyped *)((uint32_t)obj))->UI_ReportMissingFile((uint32_t)message.data);
            return 1;
        }
    }

    char path[0x40];
    strcpy(path, leaf->mission_string);
    memcpy(path + strlen(path), s_4d3a38, strlen(s_4d3a38) + 1);
    ((struct ObjUntyped *)(&g_game->map_name))->CString_AssignSz(path);
    ((struct ObjUntyped *)((int32_t)s_4b03f0))->DriveManager_ChdirDotThenPath();

    if (((struct ObjUntyped *)(g_game->map_name.data))->File_Exists() == 0) {
        CString message;
        ((struct ObjUntyped *)(&message))->lib_CString_CString_const_CString(&g_game->map_name);
        ((struct ObjUntyped *)((uint32_t)obj))->UI_ReportMissingFile((uint32_t)message.data);
        return 1;
    }

    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    DDraw_ColorFillPrimary();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4094b0();
    return 1;
}

/* 0x464240 */
uint32_t ObjUntyped::Screen_CreateFromDesc4d12d8(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x464240);
    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    uint32_t edx = g_4d12d8;
    struct Obj6a5944 *esi = Obj6a5944_Create((uint32_t)a_4d12dc, edx);
    Obj6a5944_CreateChildrenFromDescriptor(esi, (const struct Rec462e70 *)((int32_t)a_4d12d8));
    ((struct Obj4490d0 *)esi)->field_0x010 = 1;
    *(uint32_t *)arg_1 = (unsigned int)(esi);
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    return 0;
}

/* 0x464280 */
uint32_t ReturnConst_0_464280(void)
{
    AM_TRACE(0x464280);
    return 0;
}

/* 0x464290 */
uint32_t ObjUntyped::ScreenOptions_Construct(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x464290);
    DDraw_ClearBuffers();
    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    struct Obj6a5944 *ecx = Obj6a5944_Create((uint32_t)a_4d1a5c, (uint32_t)g_4d1a58);
    Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)((void *)ecx), (const struct Rec462e70 *)((int32_t)a_4d1a58));
    ecx->needs_redraw = 1;
    *(struct Obj6a5944 **)arg_1 = ecx;
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    return 0;
}

/* 0x4642e0 */
uint32_t ObjUntyped::Screen_CreateAudioChannelToggleSliderRowsFromGameFields(void)
{
    struct Obj6a5944 ** out_screen = (struct Obj6a5944 **)this;
    AM_TRACE(0x4642e0);

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    Audio_Close();

    struct Obj6a5944 *screen = Obj6a5944_Create((uint32_t)a_4d1d5c, g_4d1d58);
    Obj6a5944_CreateChildrenFromDescriptor(screen, (const struct Rec462e70 *)&g_4d1d58);
    ((struct ObjUntyped *)((uint32_t)g_main_wnd->hwnd))->Audio_Open();

    if (g_4e3ac8 != 0) {
        int32_t handle = Audio_CreateBufferDispatchByFlags(g_4e2130, 0x401, 0, 0x801);
        g_audioEntryId = (uint32_t)handle;
        if (handle == -1) {
            return 0;
        }
        Audio_AddEntry(0x401, handle, 0x801);
        g_audioEntryPlaying = 0;
    }

    {
        struct Obj45cc50 *ctrl = screen->children[1];
        struct Obj6a5050 *btn = (struct Obj6a5050 *)(g_game->sfx_enabled != 0 ? ctrl->children[0] : ctrl->children[1]);
        Obj6a5050_SetState(btn, 2);
    }

    {
        void *slider = screen->children[2]->children[1];
        uint32_t vol = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
        uint16_t *pos = (uint16_t *)((struct ObjUntyped *)((int32_t)slider))->Obj6a5050_GetAddrOfField0x40_45e9f0();
        *pos = (uint16_t)(*pos + (vol - 100));
        Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)slider, pos);
    }

    if (g_4e3b08 != 0) {
        uint32_t handle = Audio_CreateStreamingBufferFromWave_Forward_412420(g_4e211c, 0x7d0, 0, 0x808);
        g_audioStreamId = handle;
        if (handle == 0xffffffffu) {
            return 0;
        }
        Audio_AddEntry(0x7d0, (int32_t)handle, 0x808);
        g_audioStreamPlaying = 0;
    }

    {
        struct Obj45cc50 *ctrl = screen->children[4];
        struct Obj6a5050 *btn = (struct Obj6a5050 *)(g_game->music_enabled != 0 ? ctrl->children[0] : ctrl->children[1]);
        Obj6a5050_SetState(btn, 2);
    }

    {
        void *slider = screen->children[5]->children[1];
        uint32_t vol = ((struct ObjUntyped *)(8))->Audio_GetCategoryVolume();
        uint16_t *pos = (uint16_t *)((struct ObjUntyped *)((int32_t)slider))->Obj6a5050_GetAddrOfField0x40_45e9f0();
        *pos = (uint16_t)(*pos + (vol - 100));
        Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)slider, pos);
    }

    if (g_6a5bac != 0) {
        uint32_t handle = Voice_CreateBufferFromWave_Forward_46a440(g_4e2114, 0xffa, 0, 0x804);
        g_voiceBufferId = handle;
        if (handle == 0xffffffffu) {
            return 0;
        }
        Audio_AddEntry(0xffa, (int32_t)handle, 0x804);
        g_voicePlaying = 0;
    }

    {
        struct Obj45cc50 *ctrl = screen->children[7];
        struct Obj6a5050 *btn = (struct Obj6a5050 *)(g_game->voice_enabled != 0 ? ctrl->children[0] : ctrl->children[1]);
        Obj6a5050_SetState(btn, 2);
    }

    {
        void *slider = screen->children[8]->children[1];
        uint32_t vol = ((struct ObjUntyped *)(4))->Audio_GetCategoryVolume();
        uint16_t *pos = (uint16_t *)((struct ObjUntyped *)((int32_t)slider))->Obj6a5050_GetAddrOfField0x40_45e9f0();
        *pos = (uint16_t)(*pos + (vol - 100));
        Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)slider, pos);
    }

    screen->needs_redraw = 1;
    *out_screen = screen;
    ((struct ObjUntyped *)(1))->SetSubState_420610();

    return 0;
}

/* 0x464530 */
uint32_t ObjUntyped::StopAudioAndReleaseObj_464530(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x464530);
    Table4d8108_StopAndReleaseEntriesByCategory();
    Audio_SaveSettings();
    ((struct ObjUntyped *)((void *)arg_1))->Obj462740_ReleaseHeldAndSetSubState0();
    return 0;
}

/* 0x464550 */
uint32_t ObjUntyped::Credits_Initialize_464550(void)
{
    void * arg_1 = (void *)this;
    struct Obj6a5944 *object;

    AM_TRACE(0x464550);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    object = Obj6a5944_Create((uint32_t)(uintptr_t)a_4d0fdc, g_4d0fd8);
    Obj6a5944_CreateChildrenFromDescriptor(object, (const struct Rec462e70 *)&g_4d0fd8);
    object->needs_redraw = 1;
    *(struct Obj6a5944 **)arg_1 = object;
    Table4d8108_MuteActiveCategories();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct ObjUntyped *)(4))->Globals696ee4_SetFromArgAndTable4fe71c();
    Credits_OpenSmackMovie();
    return 0;
}

/* 0x4645b0 */
uint32_t ObjUntyped::ScreenAbout_Teardown_4645b0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4645b0);
    ((struct ObjUntyped *)((void *)arg_1))->Obj462740_ReleaseHeldAndSetSubState0();
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    Audio_OpenAndDispatchPendingFlags();
    return 0;
}

/* 0x4645d0 */
uint32_t Btn_Controls_4645d0(void)
{
    AM_TRACE(0x4645d0);
    ((struct ObjUntyped *)(8))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x4645e0 */
uint32_t Obj6a5944_CallStateHandler0xa_4645e0(void)
{
    AM_TRACE(0x4645e0);
    ((struct ObjUntyped *)(0xa))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x4645f0 */
uint32_t Btn_TypicalConfiguration_4645f0(void)
{
    AM_TRACE(0x4645f0);
    ((struct ObjUntyped *)(0x11))->Obj6a5944_CallStateHandler();
    return 0x1;
}

/* 0x464600 */
uint32_t Btn_AlternativeConfiguration_464600(void)
{
    AM_TRACE(0x464600);
    ((struct ObjUntyped *)(0x12))->Obj6a5944_CallStateHandler();
    return 0x1;
}

/* 0x464610 */
uint32_t Obj6a5944_CallStateHandler0x13_464610(void)
{
    AM_TRACE(0x464610);
    ((struct ObjUntyped *)(0x13))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x464620 */
uint32_t Btn_JoystickConfiguration_464620(void)
{
    AM_TRACE(0x464620);
    ((struct ObjUntyped *)(0x14))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x464630 */
uint32_t Obj6a5944_CallStateHandler0x9_464630(void)
{
    AM_TRACE(0x464630);
    ((struct ObjUntyped *)(0x9))->Obj6a5944_CallStateHandler();
    return 0x1;
}

/* 0x464640 */
uint32_t ObjUntyped::Obj6a5944_CreateFromDescriptor_464640(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x464640);
    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    struct Obj6a5944 *context = Obj6a5944_Create((uint32_t)a_4d24dc, g_4d24d8);
    Obj6a5944_CreateChildrenFromDescriptor(context, (const struct Rec462e70 *)&g_4d24d8);

    if (g_game->boot_camp_active != 0 && context->children[0] != 0 &&
        context->children[0]->children[2] != 0) {
        SetText_45e6f0(context->children[0]->children[2],
                       (char *)(uintptr_t)g_4bd55c);
    }

    context->needs_redraw = 1;
    *(struct Obj6a5944 **)arg_1 = context;
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    return 0;
}

struct Fn4646b0This {
    struct Obj6a5944 *field_0x000;
};

/* 0x4646b0 */
uint32_t ObjUntyped::ScreenControls_Construct(void)
{
    void * self_ = (void *)this;
    AM_TRACE(0x4646b0);

    struct Rec462e70 *desc;
    struct Obj6a5944 *context;
    struct Obj45cc50 *group;
    struct Fn4646b0This *self = (struct Fn4646b0This *)self_;
    uint32_t state;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    state = (uint32_t)((struct Game *)(g_game))->Game_GetState();
    if (state == 5U) {
        desc = (struct Rec462e70 *)(uintptr_t)a_4d2658;
    } else {
        desc = (struct Rec462e70 *)(uintptr_t)a_4d1bd8;
    }

    context = Obj6a5944_Create((uint32_t)(uintptr_t)desc->field_0x004,
                        (uint32_t)desc->field_0x000);
    Obj6a5944_CreateChildrenFromDescriptor(context, desc);
    context->needs_redraw = 1U;
    self->field_0x000 = context;

    group = context->children[0];
    if (HasJoystick_41f9c0() == 0U) {
        Flags_OrMaskOrClearIfZero(group->children[3], 2U);
        group->needs_redraw = 1U;
    }
    Obj6a5050_SetState((struct Obj6a5050 *)group->children[g_controlConfigIndex], 1U);
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    return 0U;
}

/* 0x464740 */
uint32_t ObjUntyped::Obj462740_ReleaseHeldAndSetSubState0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x464740);
    if (arg_1 != NULL) {
        ((struct ObjUntyped *)(*(int32_t *)arg_1))->Obj462740_ReleaseEntriesAndFree();
        *(int32_t *)arg_1 = 0;
    }
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    return 0;
}

/* 0x464760 */
uint32_t ObjUntyped::Screen_CreateAudioChannelToggleSliderRows(void)
{
    struct Obj6a5944 ** out = (struct Obj6a5944 **)this;
    AM_TRACE(0x464760);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    Table4d8108_MuteActiveCategories();
    Table4d8108_StopAndReleaseEntriesByCategory();
    Audio_OpenAndDispatchPendingFlags();

    struct Obj6a5944 *context = Obj6a5944_Create((uint32_t)(uintptr_t)a_4d27dc, g_4d27d8);
    Obj6a5944_CreateChildrenFromDescriptor(context, (const struct Rec462e70 *)&g_4d27d8);
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_main_wnd->hwnd))->Audio_Open();

    if (g_4e3ac8 != 0) {
        int32_t handle = Audio_CreateBufferDispatchByFlags(g_4e2130, 0x401, 0, 0x801);
        g_audioEntryId = handle;
        if (handle == -1)
            return 0;
        Audio_AddEntry(0x401, handle, 0x801);
        g_audioEntryPlaying = 0;
    }

    struct Obj45cc50 *group = context->children[1];
    struct Obj6a5050 * toggle = (struct Obj6a5050 *)g_4b280c_Get_402890() != 0
        ? (struct Obj6a5050 *)(group->children[0])
        : (struct Obj6a5050 *)(group->children[1]);
    Obj6a5050_SetState(toggle, 2);

    struct Obj6a5050 *obj = (struct Obj6a5050 *)(context->children[2]->children[1]);
    uint32_t offset = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume() - 100u;
    uint16_t *coords = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    *coords = (uint16_t)(*coords + offset);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)obj, coords);

    if (g_4e3b08 != 0) {
        uint32_t handle = Audio_CreateStreamingBufferFromWave_Forward_412420(g_4e211c, 0x7d0, 0, 0x808);
        g_audioStreamId = handle;
        if (handle == UINT32_MAX)
            return 0;
        Audio_AddEntry(0x7d0, (int32_t)handle, 0x808);
        g_audioStreamPlaying = 0;
    }

    group = context->children[4];
    toggle = Global4e3b10_Get_4027b0() != 0
        ? (struct Obj6a5050 *)(group->children[0])
        : (struct Obj6a5050 *)(group->children[1]);
    Obj6a5050_SetState(toggle, 2);

    obj = (struct Obj6a5050 *)(context->children[5]->children[1]);
    offset = ((struct ObjUntyped *)(8))->Audio_GetCategoryVolume() - 100u;
    coords = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    *coords = (uint16_t)(*coords + offset);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)obj, coords);

    if (g_6a5bac != 0) {
        uint32_t handle = Voice_CreateBufferFromWave_Forward_46a440(g_4e2114, 0xffa, 0, 0x804);
        g_voiceBufferId = handle;
        if (handle == UINT32_MAX)
            return 0;
        Audio_AddEntry(0xffa, (int32_t)handle, 0x804);
        g_voicePlaying = 0;
    }

    group = context->children[7];
    toggle = g_4ab258_Get_4026e0() != 0
        ? (struct Obj6a5050 *)(group->children[0])
        : (struct Obj6a5050 *)(group->children[1]);
    Obj6a5050_SetState(toggle, 2);

    obj = (struct Obj6a5050 *)(context->children[8]->children[1]);
    offset = ((struct ObjUntyped *)(4))->Audio_GetCategoryVolume() - 100u;
    coords = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    *coords = (uint16_t)(*coords + offset);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)obj, coords);

    context->needs_redraw = 1;
    *out = context;
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    return 0;
}

struct Fn4649b0This {
    struct Obj6a5944 *field_0x000;
};

/* 0x4649b0 */
uint32_t ObjUntyped::Screen_CreateAndOpenCreditsMovie(void)
{
    void * self_ = (void *)this;
    AM_TRACE(0x4649b0);
    struct Fn4649b0This *self = (struct Fn4649b0This *)self_;
    struct Obj6a5944 *context;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    context = Obj6a5944_Create((uint32_t)(uintptr_t)a_4d0fdc, g_4d0fd8);
    Obj6a5944_CreateChildrenFromDescriptor(context, (const struct Rec462e70 *)(uintptr_t)&g_4d0fd8);
    context->needs_redraw = 1;
    self->field_0x000 = context;
    Table4d8108_MuteActiveCategories();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0((uint32_t)(uintptr_t)ScreenStats_KeyCallback_45c390);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4088a0();
    ((struct ObjUntyped *)(4))->Globals696ee4_SetFromArgAndTable4fe71c();
    Credits_OpenSmackMovie();
    return 0;
}

/* 0x464a30 */
uint32_t ObjUntyped::ScreenPlayAbout_ResetDisplayHandler(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x464a30);
    ((struct ObjUntyped *)((void *)arg_1))->Obj462740_ReleaseHeldAndSetSubState0();
    DDraw_ClearBuffers();
    ((struct ObjUntyped *)((uint32_t)g_obj_4e2f59))->Palette_LoadFinal();
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    Audio_OpenAndDispatchPendingFlags();
    if (((struct Game *)(g_game))->GameState_GetSubState() == 2) {
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(g_data_4d00b8);
    } else {
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(g_data_4d0090);
    }
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0(0);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4088c0();
    return 0;
}

/* 0x464aa0 */
uint32_t Obj6a5944_CallStateHandler0xC_ThenMainFrame4089d0_464aa0(void)
{
    AM_TRACE(0x464aa0);
    ((struct ObjUntyped *)(0xc))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0(0);
    return 1;
}

/* 0x464ac0 */
uint32_t Btn_Audio_464ac0(void)
{
    AM_TRACE(0x464ac0);
    ((struct ObjUntyped *)(0xd))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0(0);
    return 1;
}

/* 0x464ae0 */
uint32_t ObjUntyped::Game_ClearFlag8AndSetState3_464ae0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x464ae0);
    (void)arg_1;

    Table4d8108_StopAndReleaseEntriesByCategory();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    DDraw_ClearBuffers();
    ((struct Game *)(g_game))->Game_ClearFlags(8);
    if (g_game->net_role != 0) {
        Net_SendPacket1_4254c0(0, 8);
        ((struct NetConnection *)(g_obj_4b4188))->Net_ResetConnection_426f00();
    }
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0(0);
    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    ((struct Game *)(g_game))->GameState_SetSubState(0);
    ((struct Game *)(g_game))->Game_SetState(3);
    ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
    if (g_obj_4b4188->connected != 0) {
        return MainWnd_PostClose_463450();
    }
    return 1;
}

/* 0x464b80 */
uint32_t Obj6a5944_CallStateHandler0xe_464b80(void)
{
    AM_TRACE(0x464b80);
    ((struct ObjUntyped *)(0xe))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x464b90 */
uint32_t Obj6a5944_CallStateHandler0x11_464b90(void)
{
    AM_TRACE(0x464b90);
    ((struct ObjUntyped *)(0x11))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x464ba0 */
uint32_t Obj6a5944_CallStateHandler0x12_464ba0(void)
{
    AM_TRACE(0x464ba0);
    ((struct ObjUntyped *)(0x12))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x464bb0 */
uint32_t Obj6a5944_CallStateHandler0x13_464bb0(void)
{
    AM_TRACE(0x464bb0);
    ((struct ObjUntyped *)(0x13))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x464bc0 */
uint32_t Obj6a5944_CallStateHandler0x14_464bc0(void)
{
    AM_TRACE(0x464bc0);
    ((struct ObjUntyped *)(0x14))->Obj6a5944_CallStateHandler();
    return 1;
}
