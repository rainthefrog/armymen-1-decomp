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
AM_THISCALL uint32_t Title2Screen_Create_463c10(void * arg_1)
{
    AM_TRACE(0x463c10);
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    g_game->map_loaded = 0;
    if (g_campaignCount != 0 && (int32_t)(g_currentEntryIndex + 4) < (int32_t)g_campaignCount) {
        uint32_t esi = (unsigned int)(Obj6a5944_Create((uint32_t)a_4d15dc, (uint32_t)g_4d15d8));
        Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)((void *)esi), (const struct Rec462e70 *)((int32_t)a_4d15d8));
        Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0(esi);
        ((struct Obj4490d0 *)esi)->field_0x010 = 1;
        *(uint32_t *)arg_1 = esi;
        SetSubState_420610(0);
        return 0;
    }
    uint32_t esi = (unsigned int)(Obj6a5944_Create((uint32_t)a_4d145c, (uint32_t)g_4d1458));
    Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)((void *)esi), (const struct Rec462e70 *)((int32_t)a_4d1458));
    Obj6a5944_LoadCampaignFiles_463d40(esi);
    ((struct Obj4490d0 *)esi)->field_0x010 = 1;
    *(uint32_t *)arg_1 = esi;
    SetSubState_420610(0);
    return 0;
}

/* 0x463cc0 */
AM_THISCALL uint32_t Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0(uint32_t arg_1)
{
    AM_TRACE(0x463cc0);
    uint32_t esi;
    esi = arg_1;
    Arr6a4f60_FreeAll_45da90();
    Audio_ReleaseAllEntries();
    Obj462740_ReleaseHeldAndSetSubState0((void *)esi);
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
        Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0(g_lobby);
        return 0;
    }

    Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0(&g_lobby);
    g_currentEntryIndex = esi;
    Title2Screen_Create_463c10(&g_lobby);
    return 0;
}

/* 0x463d40 */
AM_THISCALL uint32_t Obj6a5944_LoadCampaignFiles_463d40(struct Obj6a5944 *this)
{
    struct Obj45cc50 *base;
    struct Obj6a5050 *obj;
    int32_t i;

    AM_TRACE(0x463d40);
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    base = this->children[0];
    i = (int32_t)Campaign_ClearCountersAndLoadFiles(base);
    while (i < (int32_t)g_campaignCount) {
        obj = (struct Obj6a5050 *)base->children[i];
        Flags_OrMaskOrClearIfZero(obj, 1);
        obj->needs_redraw = 1;
        i++;
    }
    return g_campaignCount;
}

/* 0x463da0 */
AM_THISCALL uint32_t Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0(struct Obj6a5944 *arg_1)
{
    AM_TRACE(0x463da0);
    struct Obj45cc50 *base;
    void **slots;
    struct AiDefaultRecord *rec;
    struct Obj4490d0 *obj;
    uint32_t i;
    uint32_t idx;

    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);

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
                Obj_SetField28To34ByIndex_45eae0((void *)(uintptr_t)obj, 2, (uint32_t)(uintptr_t)List4fe4c0_SelectRecordFromField38AndEnterState4);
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
AM_THISCALL uint32_t List4fe4c0_SelectRecordFromField38AndEnterState4(struct Game *arg_1)
{
    struct AiDefaultRecord *record;
    struct AiDefaultSubRecord *sub;

    AM_TRACE(0x463e80);

    g_leafEntryIndex = 0;
    g_subRecordIndex = 0;
    g_currentEntryIndex = Table4fe4c0_FindIndexById((uint32_t)arg_1->sub_state);
    record = g_4fe4c0_table[g_currentEntryIndex];
    g_6a5a90 = (uint32_t)record;

    g_game->record_id = record->record_id;
    sub = &record->sub_entries[g_subRecordIndex];
    g_game->sub_record_id = sub->key;
    g_game->key = sub->leaf_entries[g_leafEntryIndex].key;

    Globals4fdfb8_SetValuesKeepingPrevious((int32_t)g_currentEntryIndex, (int32_t)g_subRecordIndex, (int32_t)g_leafEntryIndex);
    Obj6a5944_CallStateHandler(4);
    return 1;
}

/* 0x463f30 */
AM_THISCALL uint32_t ScreenSelectMission_Construct(void *self)
{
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

    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    screen = Obj6a5944_Create((uint32_t)(uintptr_t)&desc->field_0x004,
                       desc->field_0x000);
    Obj6a5944_CreateChildrenFromDescriptor(screen, desc);

    index = Table4fe4c0_FindIndexById(((struct Game *)(uintptr_t)g_4b3f70)->record_id);
    record = g_4fe4c0_table[index];
    if (Obj_SetImageNameAndLoad_4628c0(screen, record->image_name) != 0)
        return 0xffffffffu;

    Obj6a5944_SetTextAndFlagsOfFourGroups_464060(screen);
    screen->needs_redraw = 1;
    *(struct Obj6a5944 **)self = screen;
    Audio_OpenAndDispatchPendingFlags();
    Audio_StartSoundByIdAndFlags(record->sound_id, 0x808, 0);
    SetSubState_420610(1);
    return 0;
}

/* 0x464000 */
AM_THISCALL uint32_t G4b3f70_StopAudioOfTable4fe4c0EntryById_464000(uint32_t arg_1)
{
    AM_TRACE(0x464000);
    struct Game *game = g_game;
    int32_t index = Table4fe4c0_FindIndexById(game->record_id);
    struct AiDefaultRecord *entry = g_4fe4c0_table[index];
    Audio_StopEntryAndKillLinkedById_403440(entry->sound_id);
    Obj462740_ReleaseHeldAndSetSubState0((void *)(uintptr_t)arg_1);
    return 0;
}

/* 0x464030 */
uint32_t Title2Screen_AdvanceG4fe720StopAudioCreate_464030(void)
{
    AM_TRACE(0x464030);
    g_subRecordIndex = g_subRecordIndex + 4;
    G4b3f70_StopAudioOfTable4fe4c0EntryById_464000((uint32_t)a_6a5944);
    Title2Screen_Create_463c10(a_6a5944);
    return 0;
}

/* 0x464060 */
AM_THISCALL void Obj6a5944_SetTextAndFlagsOfFourGroups_464060(struct Obj6a5944 *screen)
{
    AM_TRACE(0x464060);

    uint32_t base = g_subRecordIndex & ~3u;
    for (uint32_t i = 0; i < 4; i++) {
        struct AiDefaultRecord *rec = (struct AiDefaultRecord *)(uintptr_t)g_6a5a90;
        Obj45cc50_SetTextAndFlags_45dac0(screen->children[base + i], &rec->sub_entries[base + i]);
    }
}

/* 0x4640a0 */
AM_THISCALL uint32_t MapEntry_CheckFileAndEnterScreen(struct Obj6a5050 *obj)
{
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
            lib_CString_CString_LPCSTR(&message, (char *)s_4d3a50);
            UI_ReportMissingFile((uint32_t)obj, (uint32_t)message.data);
            return 1;
        }
    }

    char path[0x40];
    strcpy(path, leaf->mission_string);
    memcpy(path + strlen(path), s_4d3a38, strlen(s_4d3a38) + 1);
    CString_AssignSz(&g_game->map_name, path);
    DriveManager_ChdirDotThenPath((int32_t)s_4b03f0);

    if (File_Exists(g_game->map_name.data) == 0) {
        CString message;
        lib_CString_CString_const_CString(&message, &g_game->map_name);
        UI_ReportMissingFile((uint32_t)obj, (uint32_t)message.data);
        return 1;
    }

    Obj6a5944_CallStateHandler(-1);
    DDraw_ColorFillPrimary();
    CMainFrame_4094b0(g_main_wnd);
    return 1;
}

/* 0x464240 */
AM_THISCALL uint32_t Screen_CreateFromDesc4d12d8(void * arg_1)
{
    AM_TRACE(0x464240);
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    uint32_t edx = g_4d12d8;
    struct Obj6a5944 *esi = Obj6a5944_Create((uint32_t)a_4d12dc, edx);
    Obj6a5944_CreateChildrenFromDescriptor(esi, (const struct Rec462e70 *)((int32_t)a_4d12d8));
    ((struct Obj4490d0 *)esi)->field_0x010 = 1;
    *(uint32_t *)arg_1 = (unsigned int)(esi);
    SetSubState_420610(0);
    return 0;
}

/* 0x464280 */
uint32_t ReturnConst_0_464280(void)
{
    AM_TRACE(0x464280);
    return 0;
}

/* 0x464290 */
AM_THISCALL uint32_t ScreenOptions_Construct(void * arg_1)
{
    AM_TRACE(0x464290);
    DDraw_ClearBuffers();
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    struct Obj6a5944 *ecx = Obj6a5944_Create((uint32_t)a_4d1a5c, (uint32_t)g_4d1a58);
    Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)((void *)ecx), (const struct Rec462e70 *)((int32_t)a_4d1a58));
    ecx->needs_redraw = 1;
    *(struct Obj6a5944 **)arg_1 = ecx;
    SetSubState_420610(0);
    return 0;
}

/* 0x4642e0 */
AM_THISCALL uint32_t Screen_CreateAudioChannelToggleSliderRowsFromGameFields(struct Obj6a5944 **out_screen)
{
    AM_TRACE(0x4642e0);

    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    Audio_Close();

    struct Obj6a5944 *screen = Obj6a5944_Create((uint32_t)a_4d1d5c, g_4d1d58);
    Obj6a5944_CreateChildrenFromDescriptor(screen, (const struct Rec462e70 *)&g_4d1d58);
    Audio_Open((uint32_t)g_main_wnd->hwnd);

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
        uint32_t vol = Audio_GetCategoryVolume(1);
        uint16_t *pos = (uint16_t *)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)slider);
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
        uint32_t vol = Audio_GetCategoryVolume(8);
        uint16_t *pos = (uint16_t *)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)slider);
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
        uint32_t vol = Audio_GetCategoryVolume(4);
        uint16_t *pos = (uint16_t *)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)slider);
        *pos = (uint16_t)(*pos + (vol - 100));
        Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)slider, pos);
    }

    screen->needs_redraw = 1;
    *out_screen = screen;
    SetSubState_420610(1);

    return 0;
}

/* 0x464530 */
AM_THISCALL uint32_t StopAudioAndReleaseObj_464530(uint32_t arg_1)
{
    AM_TRACE(0x464530);
    Table4d8108_StopAndReleaseEntriesByCategory();
    Audio_SaveSettings();
    Obj462740_ReleaseHeldAndSetSubState0((void *)arg_1);
    return 0;
}

/* 0x464550 */
AM_THISCALL uint32_t Credits_Initialize_464550(void *arg_1)
{
    struct Obj6a5944 *object;

    AM_TRACE(0x464550);
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4abbd0);
    object = Obj6a5944_Create((uint32_t)(uintptr_t)a_4d0fdc, g_4d0fd8);
    Obj6a5944_CreateChildrenFromDescriptor(object, (const struct Rec462e70 *)&g_4d0fd8);
    object->needs_redraw = 1;
    *(struct Obj6a5944 **)arg_1 = object;
    Table4d8108_MuteActiveCategories();
    SetSubState_420610(0);
    Globals696ee4_SetFromArgAndTable4fe71c(4);
    Credits_OpenSmackMovie();
    return 0;
}

/* 0x4645b0 */
AM_THISCALL uint32_t ScreenAbout_Teardown_4645b0(uint32_t arg_1)
{
    AM_TRACE(0x4645b0);
    Obj462740_ReleaseHeldAndSetSubState0((void *)arg_1);
    SetSubState_420610(1);
    Audio_OpenAndDispatchPendingFlags();
    return 0;
}

/* 0x4645d0 */
uint32_t Btn_Controls_4645d0(void)
{
    AM_TRACE(0x4645d0);
    Obj6a5944_CallStateHandler(8);
    return 1;
}

/* 0x4645e0 */
uint32_t Obj6a5944_CallStateHandler0xa_4645e0(void)
{
    AM_TRACE(0x4645e0);
    Obj6a5944_CallStateHandler(0xa);
    return 1;
}

/* 0x4645f0 */
uint32_t Btn_TypicalConfiguration_4645f0(void)
{
    AM_TRACE(0x4645f0);
    Obj6a5944_CallStateHandler(0x11);
    return 0x1;
}

/* 0x464600 */
uint32_t Btn_AlternativeConfiguration_464600(void)
{
    AM_TRACE(0x464600);
    Obj6a5944_CallStateHandler(0x12);
    return 0x1;
}

/* 0x464610 */
uint32_t Obj6a5944_CallStateHandler0x13_464610(void)
{
    AM_TRACE(0x464610);
    Obj6a5944_CallStateHandler(0x13);
    return 1;
}

/* 0x464620 */
uint32_t Btn_JoystickConfiguration_464620(void)
{
    AM_TRACE(0x464620);
    Obj6a5944_CallStateHandler(0x14);
    return 1;
}

/* 0x464630 */
uint32_t Obj6a5944_CallStateHandler0x9_464630(void)
{
    AM_TRACE(0x464630);
    Obj6a5944_CallStateHandler(0x9);
    return 0x1;
}

/* 0x464640 */
AM_THISCALL uint32_t Obj6a5944_CreateFromDescriptor_464640(void *arg_1)
{
    AM_TRACE(0x464640);
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    struct Obj6a5944 *context = Obj6a5944_Create((uint32_t)a_4d24dc, g_4d24d8);
    Obj6a5944_CreateChildrenFromDescriptor(context, (const struct Rec462e70 *)&g_4d24d8);

    if (g_game->boot_camp_active != 0 && context->children[0] != 0 &&
        context->children[0]->children[2] != 0) {
        SetText_45e6f0(context->children[0]->children[2],
                       (char *)(uintptr_t)g_4bd55c);
    }

    context->needs_redraw = 1;
    *(struct Obj6a5944 **)arg_1 = context;
    SetSubState_420610(1);
    return 0;
}

struct Fn4646b0This {
    struct Obj6a5944 *field_0x000;
};

/* 0x4646b0 */
AM_THISCALL uint32_t ScreenControls_Construct(void *this)
{
    AM_TRACE(0x4646b0);

    struct Rec462e70 *desc;
    struct Obj6a5944 *context;
    struct Obj45cc50 *group;
    struct Fn4646b0This *self = (struct Fn4646b0This *)this;
    uint32_t state;

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4abbd0);
    state = (uint32_t)Game_GetState(g_game);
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
    SetSubState_420610(1);
    return 0U;
}

/* 0x464740 */
AM_THISCALL uint32_t Obj462740_ReleaseHeldAndSetSubState0(void * arg_1)
{
    AM_TRACE(0x464740);
    if (arg_1 != NULL) {
        Obj462740_ReleaseEntriesAndFree(*(int32_t *)arg_1);
        *(int32_t *)arg_1 = 0;
    }
    SetSubState_420610(0);
    return 0;
}

/* 0x464760 */
AM_THISCALL uint32_t Screen_CreateAudioChannelToggleSliderRows(struct Obj6a5944 **out)
{
    AM_TRACE(0x464760);

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4abbd0);
    Table4d8108_MuteActiveCategories();
    Table4d8108_StopAndReleaseEntriesByCategory();
    Audio_OpenAndDispatchPendingFlags();

    struct Obj6a5944 *context = Obj6a5944_Create((uint32_t)(uintptr_t)a_4d27dc, g_4d27d8);
    Obj6a5944_CreateChildrenFromDescriptor(context, (const struct Rec462e70 *)&g_4d27d8);
    Audio_Open((uint32_t)(uintptr_t)g_main_wnd->hwnd);

    if (g_4e3ac8 != 0) {
        int32_t handle = Audio_CreateBufferDispatchByFlags(g_4e2130, 0x401, 0, 0x801);
        g_audioEntryId = handle;
        if (handle == -1)
            return 0;
        Audio_AddEntry(0x401, handle, 0x801);
        g_audioEntryPlaying = 0;
    }

    struct Obj45cc50 *group = context->children[1];
    struct Obj6a5050 *toggle = g_4b280c_Get_402890() != 0
        ? (struct Obj6a5050 *)(group->children[0])
        : (struct Obj6a5050 *)(group->children[1]);
    Obj6a5050_SetState(toggle, 2);

    struct Obj6a5050 *obj = (struct Obj6a5050 *)(context->children[2]->children[1]);
    uint32_t offset = Audio_GetCategoryVolume(1) - 100u;
    uint16_t *coords = (uint16_t *)(uintptr_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)obj);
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
    offset = Audio_GetCategoryVolume(8) - 100u;
    coords = (uint16_t *)(uintptr_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)obj);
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
    offset = Audio_GetCategoryVolume(4) - 100u;
    coords = (uint16_t *)(uintptr_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)obj);
    *coords = (uint16_t)(*coords + offset);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)obj, coords);

    context->needs_redraw = 1;
    *out = context;
    SetSubState_420610(1);
    return 0;
}

struct Fn4649b0This {
    struct Obj6a5944 *field_0x000;
};

/* 0x4649b0 */
AM_THISCALL uint32_t Screen_CreateAndOpenCreditsMovie(void *this)
{
    AM_TRACE(0x4649b0);
    struct Fn4649b0This *self = (struct Fn4649b0This *)this;
    struct Obj6a5944 *context;

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4abbd0);
    context = Obj6a5944_Create((uint32_t)(uintptr_t)a_4d0fdc, g_4d0fd8);
    Obj6a5944_CreateChildrenFromDescriptor(context, (const struct Rec462e70 *)(uintptr_t)&g_4d0fd8);
    context->needs_redraw = 1;
    self->field_0x000 = context;
    Table4d8108_MuteActiveCategories();
    SetSubState_420610(0);
    CMainFrame_fn_4088e0(g_main_wnd, a_4c5ee8);
    CMainFrame_4089d0((struct GameWnd *)g_main_wnd, (uint32_t)(uintptr_t)ScreenStats_KeyCallback_45c390);
    CMainFrame_4088a0(g_main_wnd);
    Globals696ee4_SetFromArgAndTable4fe71c(4);
    Credits_OpenSmackMovie();
    return 0;
}

/* 0x464a30 */
AM_THISCALL uint32_t ScreenPlayAbout_ResetDisplayHandler(uint32_t arg_1)
{
    AM_TRACE(0x464a30);
    Obj462740_ReleaseHeldAndSetSubState0((void *)arg_1);
    DDraw_ClearBuffers();
    Palette_LoadFinal((uint32_t)g_obj_4e2f59);
    SetSubState_420610(1);
    Audio_OpenAndDispatchPendingFlags();
    if (GameState_GetSubState(g_game) == 2) {
        GameWnd_fn_4088e0(g_main_wnd, g_data_4d00b8);
    } else {
        GameWnd_fn_4088e0(g_main_wnd, g_data_4d0090);
    }
    CMainFrame_4089d0(g_main_wnd, 0);
    CMainFrame_4088c0(g_main_wnd);
    return 0;
}

/* 0x464aa0 */
uint32_t Obj6a5944_CallStateHandler0xC_ThenMainFrame4089d0_464aa0(void)
{
    AM_TRACE(0x464aa0);
    Obj6a5944_CallStateHandler(0xc);
    CMainFrame_4089d0((struct GameWnd *)g_main_wnd, 0);
    return 1;
}

/* 0x464ac0 */
uint32_t Btn_Audio_464ac0(void)
{
    AM_TRACE(0x464ac0);
    Obj6a5944_CallStateHandler(0xd);
    CMainFrame_4089d0((struct GameWnd *)g_main_wnd, 0);
    return 1;
}

/* 0x464ae0 */
AM_THISCALL uint32_t Game_ClearFlag8AndSetState3_464ae0(uint32_t arg_1)
{
    AM_TRACE(0x464ae0);
    (void)arg_1;

    Table4d8108_StopAndReleaseEntriesByCategory();
    SetSubState_420610(0);
    DDraw_ClearBuffers();
    Game_ClearFlags(g_game, 8);
    if (g_game->net_role != 0) {
        Net_SendPacket1_4254c0(0, 8);
        Net_ResetConnection_426f00(g_obj_4b4188);
    }
    CMainFrame_4089d0((struct GameWnd *)g_main_wnd, 0);
    Obj6a5944_CallStateHandler(-1);
    GameState_SetSubState(g_game, 0);
    Game_SetState(g_game, 3);
    Obj6a5944_CallStateHandler(1);
    if (g_obj_4b4188->connected != 0) {
        return MainWnd_PostClose_463450();
    }
    return 1;
}

/* 0x464b80 */
uint32_t Obj6a5944_CallStateHandler0xe_464b80(void)
{
    AM_TRACE(0x464b80);
    Obj6a5944_CallStateHandler(0xe);
    return 1;
}

/* 0x464b90 */
uint32_t Obj6a5944_CallStateHandler0x11_464b90(void)
{
    AM_TRACE(0x464b90);
    Obj6a5944_CallStateHandler(0x11);
    return 1;
}

/* 0x464ba0 */
uint32_t Obj6a5944_CallStateHandler0x12_464ba0(void)
{
    AM_TRACE(0x464ba0);
    Obj6a5944_CallStateHandler(0x12);
    return 1;
}

/* 0x464bb0 */
uint32_t Obj6a5944_CallStateHandler0x13_464bb0(void)
{
    AM_TRACE(0x464bb0);
    Obj6a5944_CallStateHandler(0x13);
    return 1;
}

/* 0x464bc0 */
uint32_t Obj6a5944_CallStateHandler0x14_464bc0(void)
{
    AM_TRACE(0x464bc0);
    Obj6a5944_CallStateHandler(0x14);
    return 1;
}
