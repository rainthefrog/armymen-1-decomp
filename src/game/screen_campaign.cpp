#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x463c10 */
uint32_t ObjUntyped::Screen_CreateCampaignSelect(void)
{
    void * screen_slot = (void *)this;
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    g_game->map_loaded = 0;
    if (g_campaignCount != 0 && (int32_t)(g_campaignIndex + 4) < (int32_t)g_campaignCount) {
        uint32_t screen = (unsigned int)(Screen_Create((uint32_t)g_campaignPagePosition, (uint32_t)g_campaignPageFlags));
        Screen_ApplyDescriptor((struct Screen *)((void *)screen), (const struct ScreenDescriptor *)((int32_t)g_campaignPageDescriptor));
        ((struct Screen *)(screen))->PopulateCampaignPage();
        ((struct Sarge *)screen)->update_position = 1;
        *(uint32_t *)screen_slot = screen;
        ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
        return 0;
    }
    uint32_t screen = (unsigned int)(Screen_Create((uint32_t)g_campaignSelectPosition, (uint32_t)g_campaignSelectScreenFlags));
    Screen_ApplyDescriptor((struct Screen *)((void *)screen), (const struct ScreenDescriptor *)((int32_t)g_campaignSelectDescriptor));
    ((struct Screen *)(screen))->LoadCampaignFiles();
    ((struct Sarge *)screen)->update_position = 1;
    *(uint32_t *)screen_slot = screen;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x463cc0 */
uint32_t ObjUntyped::Screen_ReleaseCampaignResources(void)
{
    uint32_t screen_slot = (uint32_t)this;
    uint32_t release_slot;
    release_slot = screen_slot;
    Campaign_FreeFileNames();
    Audio_FreeTestAndStreamSounds();
    ((struct ObjUntyped *)((void *)release_slot))->Screen_ReleaseAndClear();
    return 0;
}

/* 0x463ce0 */
uint32_t Screen_AdvanceCampaignPage(void)
{

    uint32_t campaign_index = g_campaignIndex;
    uint32_t next_page_index = campaign_index + 4;
    g_entryIndex = 0;
    uint32_t following_page_index = next_page_index + 4;

    if ((int32_t)following_page_index < (int32_t)g_campaignCount) {
        g_campaignIndex = next_page_index;
        ((struct Screen *)(g_screen))->PopulateCampaignPage();
        return 0;
    }

    ((struct ObjUntyped *)(&g_screen))->Screen_ReleaseCampaignResources();
    g_campaignIndex = next_page_index;
    ((struct ObjUntyped *)(&g_screen))->Screen_CreateCampaignSelect();
    return 0;
}

/* 0x463d40 */
uint32_t Screen::LoadCampaignFiles(void)
{
    struct Screen * screen = this;
    struct Widget *base;
    struct Control *obj;
    int32_t child_index;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    base = screen->groups[0];
    child_index = (int32_t)((struct Widget *)(base))->Campaign_InitFiles();
    while (child_index < (int32_t)g_campaignCount) {
        obj = (struct Control *)base->children[child_index];
        Control_SetFlagsOrReset(obj, 1);
        obj->needs_redraw = 1;
        child_index++;
    }
    return g_campaignCount;
}

/* 0x463da0 */
uint32_t Screen::PopulateCampaignPage(void)
{
    struct Screen * screen = this;
    struct Widget *base;
    void **child_slots;
    struct AiDefaultRecord *rec;
    struct Sarge *obj;
    uint32_t entry_index;
    uint32_t populated_count;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();

    base = screen->groups[0];
    child_slots = base->children;
    populated_count = 0;
    entry_index = g_campaignIndex;

    if ((int32_t)entry_index < (int32_t)g_campaignCount) {
        do {
            rec = g_campaignRecords[entry_index];
            if (rec != NULL) {
                obj = (struct Sarge *)child_slots[populated_count];
                Control_SetText(obj, (char *)rec->campaign_name);
                Control_SetSelectionKey((struct Control *)((int32_t)(uintptr_t)obj), rec->campaign_id);
                Control_SetEventHandler((void *)(uintptr_t)obj, 2, (uint32_t)(uintptr_t)am_fnaddr_of(&Game::Campaign_SelectAndOpenMissions));
                obj->third_sighting_slot = 1;
                populated_count++;
            }
            entry_index++;
        } while ((int32_t)entry_index < (int32_t)g_campaignCount);
    }

    if ((int32_t)populated_count < (int32_t)g_campaignCount) {
        entry_index = populated_count;
        do {
            obj = (struct Sarge *)child_slots[entry_index];
            Control_SetFlagsOrReset(obj, 1);
            obj->third_sighting_slot = 1;
            entry_index++;
        } while ((int32_t)entry_index < (int32_t)g_campaignCount);
    }

    return 0;
}

/* 0x463e80 */
uint32_t Game::Campaign_SelectAndOpenMissions(void)
{
    struct Game * campaign_control = this;
    struct AiDefaultRecord *record;
    struct AiDefaultSubRecord *sub;

    g_entryIndex = 0;
    g_subrecordIndex = 0;
    g_campaignIndex = ((struct ObjUntyped *)((uint32_t)campaign_control->substate))->Progress_FindCampaignIndex();
    record = g_campaignRecords[g_campaignIndex];
    g_selectedCampaign = (uint32_t)record;

    g_game->campaign_id = record->campaign_id;
    sub = &record->scenarios[g_subrecordIndex];
    g_game->scenario_id = sub->scenario_id;
    g_game->mission_id = sub->missions[g_entryIndex].mission_id;

    Globals4fdfb8_SetValuesKeepingPrevious((int32_t)g_campaignIndex, (int32_t)g_subrecordIndex, (int32_t)g_entryIndex);
    ((struct ObjUntyped *)(4))->Screen_ChangeState();
    return 1;
}

/* 0x463f30 */
uint32_t ObjUntyped::Screen_CreateMissionSelect(void)
{
    void * screen_slot = (void *)this;
    int32_t page_scenario_count = (int32_t)(g_activeScenarioCount - (g_subrecordIndex & ~3u));
    const struct ScreenDescriptor *descriptor;
    struct Screen *screen;
    struct AiDefaultRecord *record;
    int32_t campaign_index;

    Audio_MuteActiveCategories();
    Audio_FreeTestAndStreamSounds();
    Progress_SelectLastMarkedEntries();

    if (page_scenario_count > 4)
        page_scenario_count = 4;
    if (page_scenario_count > 0 && page_scenario_count <= 4)
        descriptor = (const struct ScreenDescriptor *)g_missionSelectDescriptor;
    else
        descriptor = (const struct ScreenDescriptor *)screen_slot;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    screen = Screen_Create((uint32_t)(uintptr_t)&descriptor->position,
                       descriptor->flags);
    Screen_ApplyDescriptor(screen, descriptor);

    campaign_index = ((struct ObjUntyped *)(((struct Game *)(uintptr_t)g_gameAddress)->campaign_id))->Progress_FindCampaignIndex();
    record = g_campaignRecords[campaign_index];
    if (Screen_LoadImage(screen, record->image_name) != 0)
        return 0xffffffffu;

    ((struct Screen *)(screen))->PopulateScenarioPage();
    screen->needs_redraw = 1;
    *(struct Screen **)screen_slot = screen;
    Audio_OpenAndRestoreCategories();
    Audio_PlayNewSound(record->music_id, 0x808, 0);
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x464000 */
uint32_t ObjUntyped::Screen_ReleaseMissionSelect(void)
{
    uint32_t screen_slot = (uint32_t)this;
    struct Game *game = g_game;
    int32_t campaign_index = ((struct ObjUntyped *)(game->campaign_id))->Progress_FindCampaignIndex();
    struct AiDefaultRecord *entry = g_campaignRecords[campaign_index];
    ((struct ObjUntyped *)(entry->music_id))->Audio_StopAndFreeSound();
    ((struct ObjUntyped *)((void *)(uintptr_t)screen_slot))->Screen_ReleaseAndClear();
    return 0;
}

/* 0x464030 */
uint32_t Screen_AdvanceScenarioPage(void)
{
    g_subrecordIndex = g_subrecordIndex + 4;
    ((struct ObjUntyped *)((uint32_t)g_screenAddress))->Screen_ReleaseMissionSelect();
    ((struct ObjUntyped *)(g_screenAddress))->Screen_CreateCampaignSelect();
    return 0;
}

/* 0x464060 */
void Screen::PopulateScenarioPage(void)
{
    struct Screen * screen = this;

    uint32_t page_start_index = g_subrecordIndex & ~3u;
    for (uint32_t i = 0; i < 4; i++) {
        struct AiDefaultRecord *rec = (struct AiDefaultRecord *)(uintptr_t)g_selectedCampaign;
        Campaign_InitMissionControls(screen->groups[page_start_index + i], &rec->scenarios[page_start_index + i]);
    }
}

/* 0x4640a0 */
uint32_t Control::Mission_StartSelectedMap(void)
{
    struct Control * mission_control = this;

    g_game->mission_id = mission_control->selection_key & 0xffff;
    g_game->scenario_id = (uint32_t)mission_control->selection_key >> 16;
    g_game->mission_selected = 1;

    struct AiDefaultRecord *rec = g_campaignRecords[g_campaignIndex];
    int32_t scenario_index = Progress_FindScenarioIndex(rec, g_game->scenario_id);
    g_subrecordIndex = scenario_index;
    struct AiDefaultSubRecord *sub = &rec->scenarios[scenario_index];
    int32_t mission_index = Progress_FindMissionIndex(sub, g_game->mission_id);
    g_entryIndex = mission_index;
    struct AiDefaultLeafRecord *leaf = &sub->missions[mission_index];

    if (mission_index > 0) {
        uint16_t previous_mission_id = (uint16_t)(g_game->mission_id - 1);
        if (Stats_HasMissionSave(Player_GetSelectedIndex(), previous_mission_id) == 0) {
            CString missing_filename;
            ((struct ObjUntyped *)(&missing_filename))->lib_CString_CString_LPCSTR((char *)g_saveFileLabel);
            ((struct ObjUntyped *)((uint32_t)mission_control))->Screen_ReportMissingFile((uint32_t)missing_filename.data);
            return 1;
        }
    }

    char path[0x40];
    strcpy(path, leaf->map_basename);
    memcpy(path + strlen(path), g_mapExtension, strlen(g_mapExtension) + 1);
    ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(path);
    ((struct ObjUntyped *)((int32_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();

    if (((struct ObjUntyped *)(g_game->map_filename.data))->File_Exists() == 0) {
        CString missing_filename;
        ((struct ObjUntyped *)(&missing_filename))->lib_CString_CString_const_CString(&g_game->map_filename);
        ((struct ObjUntyped *)((uint32_t)mission_control))->Screen_ReportMissingFile((uint32_t)missing_filename.data);
        return 1;
    }

    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    Surface_ClearPrimary();
    ((struct CMainFrame *)(g_mainFrame))->Game_PreparePlay();
    return 1;
}

/* 0x464240 */
uint32_t ObjUntyped::Screen_CreateFromDescriptor4d12d8(void)
{
    void * screen_slot = (void *)this;
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    uint32_t screen_flags = g_startupMenuFlags;
    struct Screen *esi = Screen_Create((uint32_t)g_startupMenuPosition, screen_flags);
    Screen_ApplyDescriptor(esi, (const struct ScreenDescriptor *)((int32_t)g_startupMenuDescriptor));
    ((struct Sarge *)esi)->update_position = 1;
    *(uint32_t *)screen_slot = (unsigned int)(esi);
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x464280 */
uint32_t Screen_IgnoreControlAction(void)
{
    return 0;
}

/* 0x464290 */
uint32_t ObjUntyped::Screen_CreateOptions(void)
{
    void * screen_slot = (void *)this;
    Display_ClearSurfaces();
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    struct Screen *ecx = Screen_Create((uint32_t)g_optionsPosition, (uint32_t)g_optionsScreenFlags);
    Screen_ApplyDescriptor((struct Screen *)((void *)ecx), (const struct ScreenDescriptor *)((int32_t)g_optionsDescriptor));
    ecx->needs_redraw = 1;
    *(struct Screen **)screen_slot = ecx;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x4642e0 */
uint32_t ObjUntyped::Screen_CreateAudioOptions(void)
{
    struct Screen ** screen_slot = (struct Screen **)this;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    Audio_Close();

    struct Screen *screen = Screen_Create((uint32_t)g_audioOptionsPosition, g_audioOptionsDescriptor);
    Screen_ApplyDescriptor(screen, (const struct ScreenDescriptor *)&g_audioOptionsDescriptor);
    ((struct ObjUntyped *)((uint32_t)g_mainFrame->hwnd))->Audio_Open();

    if (g_sfxReady != 0) {
        int32_t test_handle = Audio_CreateChannel(g_sfxArchiveId, 0x401, 0, 0x801);
        g_sfxTestHandle = (uint32_t)test_handle;
        if (test_handle == -1) {
            return 0;
        }
        Audio_AddActiveSound(0x401, test_handle, 0x801);
        g_sfxTestPlaying = 0;
    }

    {
        struct Widget *ctrl = screen->groups[1];
        struct Control *btn = (struct Control *)(g_game->sfx_enabled != 0 ? ctrl->children[0] : ctrl->children[1]);
        Control_SetState(btn, 2);
    }

    {
        void *volume_slider = screen->groups[2]->children[1];
        uint32_t volume = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
        uint16_t *slider_position = (uint16_t *)((struct ObjUntyped *)((int32_t)volume_slider))->Control_GetOffset();
        *slider_position = (uint16_t)(*slider_position + (volume - 100));
        Control_SetOffset((int32_t)volume_slider, slider_position);
    }

    if (g_musicReady != 0) {
        uint32_t test_handle = Music_CreateChannel_Thunk(g_musicArchiveId, 0x7d0, 0, 0x808);
        g_musicTestHandle = test_handle;
        if (test_handle == 0xffffffffu) {
            return 0;
        }
        Audio_AddActiveSound(0x7d0, (int32_t)test_handle, 0x808);
        g_musicTestPlaying = 0;
    }

    {
        struct Widget *ctrl = screen->groups[4];
        struct Control *btn = (struct Control *)(g_game->music_enabled != 0 ? ctrl->children[0] : ctrl->children[1]);
        Control_SetState(btn, 2);
    }

    {
        void *volume_slider = screen->groups[5]->children[1];
        uint32_t volume = ((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume();
        uint16_t *slider_position = (uint16_t *)((struct ObjUntyped *)((int32_t)volume_slider))->Control_GetOffset();
        *slider_position = (uint16_t)(*slider_position + (volume - 100));
        Control_SetOffset((int32_t)volume_slider, slider_position);
    }

    if (g_voiceReady != 0) {
        uint32_t test_handle = Voice_CreateChannel_Thunk(g_voiceArchiveId, 0xffa, 0, 0x804);
        g_voiceTestHandle = test_handle;
        if (test_handle == 0xffffffffu) {
            return 0;
        }
        Audio_AddActiveSound(0xffa, (int32_t)test_handle, 0x804);
        g_voiceTestPlaying = 0;
    }

    {
        struct Widget *ctrl = screen->groups[7];
        struct Control *btn = (struct Control *)(g_game->voice_enabled != 0 ? ctrl->children[0] : ctrl->children[1]);
        Control_SetState(btn, 2);
    }

    {
        void *volume_slider = screen->groups[8]->children[1];
        uint32_t volume = ((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume();
        uint16_t *slider_position = (uint16_t *)((struct ObjUntyped *)((int32_t)volume_slider))->Control_GetOffset();
        *slider_position = (uint16_t)(*slider_position + (volume - 100));
        Control_SetOffset((int32_t)volume_slider, slider_position);
    }

    screen->needs_redraw = 1;
    *screen_slot = screen;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();

    return 0;
}

/* 0x464530 */
uint32_t ObjUntyped::Screen_ReleaseAudioOptions(void)
{
    uint32_t screen_slot = (uint32_t)this;
    Audio_StopAndFreeAll();
    Audio_SaveSettings();
    ((struct ObjUntyped *)((void *)screen_slot))->Screen_ReleaseAndClear();
    return 0;
}

/* 0x464550 */
uint32_t ObjUntyped::Screen_PlayCredits(void)
{
    void * screen_slot = (void *)this;
    struct Screen *object;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    object = Screen_Create((uint32_t)(uintptr_t)g_creditsPosition, g_creditsDescriptor);
    Screen_ApplyDescriptor(object, (const struct ScreenDescriptor *)&g_creditsDescriptor);
    object->needs_redraw = 1;
    *(struct Screen **)screen_slot = object;
    Audio_MuteActiveCategories();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(4))->Movie_SnapshotSelection();
    Movie_OpenCredits();
    return 0;
}

/* 0x4645b0 */
uint32_t ObjUntyped::Screen_ReleaseCredits(void)
{
    uint32_t screen_slot = (uint32_t)this;
    ((struct ObjUntyped *)((void *)screen_slot))->Screen_ReleaseAndClear();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    Audio_OpenAndRestoreCategories();
    return 0;
}

/* 0x4645d0 */
uint32_t Screen_OpenControls(void)
{
    ((struct ObjUntyped *)(8))->Screen_ChangeState();
    return 1;
}

/* 0x4645e0 */
uint32_t Screen_OpenCredits(void)
{
    ((struct ObjUntyped *)(0xa))->Screen_ChangeState();
    return 1;
}

/* 0x4645f0 */
uint32_t Screen_OpenFirstKeyboardConfig(void)
{
    ((struct ObjUntyped *)(0x11))->Screen_ChangeState();
    return 0x1;
}

/* 0x464600 */
uint32_t Screen_OpenSecondKeyboardConfig(void)
{
    ((struct ObjUntyped *)(0x12))->Screen_ChangeState();
    return 0x1;
}

/* 0x464610 */
uint32_t Screen_OpenCustomKeyboardConfig(void)
{
    ((struct ObjUntyped *)(0x13))->Screen_ChangeState();
    return 1;
}

/* 0x464620 */
uint32_t Screen_OpenJoystickConfig(void)
{
    ((struct ObjUntyped *)(0x14))->Screen_ChangeState();
    return 1;
}

/* 0x464630 */
uint32_t Screen_OpenAudioOptions(void)
{
    ((struct ObjUntyped *)(0x9))->Screen_ChangeState();
    return 0x1;
}

/* 0x464640 */
uint32_t ObjUntyped::Screen_CreatePauseMenu(void)
{
    void * screen_slot = (void *)this;
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    struct Screen *context = Screen_Create((uint32_t)g_pausePosition, g_pauseDescriptor);
    Screen_ApplyDescriptor(context, (const struct ScreenDescriptor *)&g_pauseDescriptor);

    if (g_game->boot_camp_active != 0 && context->groups[0] != 0 &&
        context->groups[0]->children[2] != 0) {
        Control_SetText(context->groups[0]->children[2],
                       (char *)(uintptr_t)g_bootCampPauseLabel);
    }

    context->needs_redraw = 1;
    *(struct Screen **)screen_slot = context;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

struct Fn4646b0This {
    struct Screen *screen;
};

/* 0x4646b0 */
uint32_t ObjUntyped::Screen_CreateControls(void)
{
    void * screen_slot = (void *)this;

    struct ScreenDescriptor *desc;
    struct Screen *context;
    struct Widget *group;
    struct Fn4646b0This *self = (struct Fn4646b0This *)screen_slot;
    uint32_t game_state;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    game_state = (uint32_t)((struct Game *)(g_game))->GetState();
    if (game_state == 5U) {
        desc = (struct ScreenDescriptor *)(uintptr_t)g_playControlsDescriptor;
    } else {
        desc = (struct ScreenDescriptor *)(uintptr_t)g_controlsDescriptor;
    }

    context = Screen_Create((uint32_t)(uintptr_t)desc->position,
                        (uint32_t)desc->flags);
    Screen_ApplyDescriptor(context, desc);
    context->needs_redraw = 1U;
    self->screen = context;

    group = context->groups[0];
    if (Joystick_IsPresent() == 0U) {
        Control_SetFlagsOrReset(group->children[3], 2U);
        group->needs_redraw = 1U;
    }
    Control_SetState((struct Control *)group->children[g_controlConfigIndex], 1U);
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0U;
}

/* 0x464740 */
uint32_t ObjUntyped::Screen_ReleaseAndClear(void)
{
    void * screen_slot = (void *)this;
    if (screen_slot != NULL) {
        ((struct ObjUntyped *)(*(int32_t *)screen_slot))->Screen_DestroyChildrenAndFree();
        *(int32_t *)screen_slot = 0;
    }
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x464760 */
uint32_t ObjUntyped::Screen_CreatePlayAudioOptions(void)
{
    struct Screen ** screen_slot = (struct Screen **)this;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    Audio_MuteActiveCategories();
    Audio_StopAndFreeAll();
    Audio_OpenAndRestoreCategories();

    struct Screen *context = Screen_Create((uint32_t)(uintptr_t)g_playAudioOptionsPosition, g_playAudioOptionsDescriptor);
    Screen_ApplyDescriptor(context, (const struct ScreenDescriptor *)&g_playAudioOptionsDescriptor);
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame->hwnd))->Audio_Open();

    if (g_sfxReady != 0) {
        int32_t test_handle = Audio_CreateChannel(g_sfxArchiveId, 0x401, 0, 0x801);
        g_sfxTestHandle = test_handle;
        if (test_handle == -1)
            return 0;
        Audio_AddActiveSound(0x401, test_handle, 0x801);
        g_sfxTestPlaying = 0;
    }

    struct Widget *group = context->groups[1];
    struct Control * toggle = (struct Control *)Audio_IsSfxStartAudible() != 0
        ? (struct Control *)(group->children[0])
        : (struct Control *)(group->children[1]);
    Control_SetState(toggle, 2);

    struct Control *obj = (struct Control *)(context->groups[2]->children[1]);
    uint32_t volume_offset = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume() - 100u;
    uint16_t *slider_position = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Control_GetOffset();
    *slider_position = (uint16_t)(*slider_position + volume_offset);
    Control_SetOffset((int32_t)(uintptr_t)obj, slider_position);

    if (g_musicReady != 0) {
        uint32_t test_handle = Music_CreateChannel_Thunk(g_musicArchiveId, 0x7d0, 0, 0x808);
        g_musicTestHandle = test_handle;
        if (test_handle == UINT32_MAX)
            return 0;
        Audio_AddActiveSound(0x7d0, (int32_t)test_handle, 0x808);
        g_musicTestPlaying = 0;
    }

    group = context->groups[4];
    toggle = Audio_IsMusicStartAudible() != 0
        ? (struct Control *)(group->children[0])
        : (struct Control *)(group->children[1]);
    Control_SetState(toggle, 2);

    obj = (struct Control *)(context->groups[5]->children[1]);
    volume_offset = ((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume() - 100u;
    slider_position = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Control_GetOffset();
    *slider_position = (uint16_t)(*slider_position + volume_offset);
    Control_SetOffset((int32_t)(uintptr_t)obj, slider_position);

    if (g_voiceReady != 0) {
        uint32_t test_handle = Voice_CreateChannel_Thunk(g_voiceArchiveId, 0xffa, 0, 0x804);
        g_voiceTestHandle = test_handle;
        if (test_handle == UINT32_MAX)
            return 0;
        Audio_AddActiveSound(0xffa, (int32_t)test_handle, 0x804);
        g_voiceTestPlaying = 0;
    }

    group = context->groups[7];
    toggle = Audio_IsVoiceUnmuted() != 0
        ? (struct Control *)(group->children[0])
        : (struct Control *)(group->children[1]);
    Control_SetState(toggle, 2);

    obj = (struct Control *)(context->groups[8]->children[1]);
    volume_offset = ((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume() - 100u;
    slider_position = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Control_GetOffset();
    *slider_position = (uint16_t)(*slider_position + volume_offset);
    Control_SetOffset((int32_t)(uintptr_t)obj, slider_position);

    context->needs_redraw = 1;
    *screen_slot = context;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

struct ScreenSlot {
    struct Screen *screen;
};

/* 0x4649b0 */
uint32_t ObjUntyped::Screen_PlayCreditsWithInputHandlers(void)
{
    void * screen_slot = (void *)this;
    struct ScreenSlot *self = (struct ScreenSlot *)screen_slot;
    struct Screen *context;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    context = Screen_Create((uint32_t)(uintptr_t)g_creditsPosition, g_creditsDescriptor);
    Screen_ApplyDescriptor(context, (const struct ScreenDescriptor *)(uintptr_t)&g_creditsDescriptor);
    context->needs_redraw = 1;
    self->screen = context;
    Audio_MuteActiveCategories();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)(uintptr_t)Screen_AcceptStatsOnReturn);
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ShowGdiSurface();
    ((struct ObjUntyped *)(4))->Movie_SnapshotSelection();
    Movie_OpenCredits();
    return 0;
}

/* 0x464a30 */
uint32_t ObjUntyped::Screen_RestorePlayDisplayAndInput(void)
{
    uint32_t screen_slot = (uint32_t)this;
    ((struct ObjUntyped *)((void *)screen_slot))->Screen_ReleaseAndClear();
    Display_ClearSurfaces();
    ((struct ObjUntyped *)((uint32_t)g_objectArchiveDirectory))->Palette_LoadFinal();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    Audio_OpenAndRestoreCategories();
    if (((struct Game *)(g_game))->GetSubstate() == 2) {
        ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_alternatePlayInputHandlers);
    } else {
        ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_playInputHandlers);
    }
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_ResumePresentation();
    return 0;
}

/* 0x464aa0 */
uint32_t Screen_OpenPlayControls(void)
{
    ((struct ObjUntyped *)(0xc))->Screen_ChangeState();
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback(0);
    return 1;
}

/* 0x464ac0 */
uint32_t Screen_OpenPlayAudioOptions(void)
{
    ((struct ObjUntyped *)(0xd))->Screen_ChangeState();
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback(0);
    return 1;
}

/* 0x464ae0 */
uint32_t ObjUntyped::Game_ExitPlay(void)
{
    uint32_t unused_ecx = (uint32_t)this;
    (void)unused_ecx;

    Audio_StopAndFreeAll();
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    Display_ClearSurfaces();
    ((struct Game *)(g_game))->ClearFlags(8);
    if (g_game->network_role != 0) {
        Net_BroadcastGameFlags(0, 8);
        ((struct NetConnection *)(g_netConnection))->Net_ResetConnection();
    }
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback(0);
    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    ((struct Game *)(g_game))->SetSubstate(NULL_SUB_STATE);
    ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
    ((struct ObjUntyped *)(1))->Screen_ChangeState();
    if (g_netConnection->lobby_connected != 0) {
        return CMainFrame_PostClose();
    }
    return 1;
}

/* 0x464b80 */
uint32_t Screen_OpenPlayAbout(void)
{
    ((struct ObjUntyped *)(0xe))->Screen_ChangeState();
    return 1;
}

/* 0x464b90 */
uint32_t Screen_OpenFirstKeyboardConfigAlt(void)
{
    ((struct ObjUntyped *)(0x11))->Screen_ChangeState();
    return 1;
}

/* 0x464ba0 */
uint32_t Screen_OpenSecondKeyboardConfigAlt(void)
{
    ((struct ObjUntyped *)(0x12))->Screen_ChangeState();
    return 1;
}

/* 0x464bb0 */
uint32_t Screen_OpenCustomKeyboardConfigAlt(void)
{
    ((struct ObjUntyped *)(0x13))->Screen_ChangeState();
    return 1;
}

/* 0x464bc0 */
uint32_t Screen_OpenJoystickConfigAlt(void)
{
    ((struct ObjUntyped *)(0x14))->Screen_ChangeState();
    return 1;
}
