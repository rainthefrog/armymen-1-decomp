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

/* 0x418cb0 */
uint32_t List4fe4c0_MarkCurrentEntryAndTestIsLast(void)
{

    uint32_t scenario_offset = g_subrecordIndex * 63;
    scenario_offset = scenario_offset * 16;

    struct AiDefaultRecord *rec = g_campaignRecords[g_campaignIndex];

    struct AiDefaultSubRecord *sub = &rec->scenarios[g_subrecordIndex];

    sub->missions[g_entryIndex].mission_status = 3;

    int32_t esi = sub->mission_count;

    int32_t next_mission_index = (int32_t)(g_entryIndex + 1);

    if (next_mission_index < esi) {
        return 0;
    }
    return 1;
}

/* 0x418d10 */
uint32_t Progress_GetCampaign(void)
{
    return ((uint32_t *)g_campaignRecordsAddress)[g_campaignIndex];
}

/* 0x418d20 */
int32_t Progress_GetScenario(void)
{
    int32_t scenario_index = g_subrecordIndex;
    int32_t campaign_index = g_campaignIndex;
    int32_t scenario_offset = scenario_index;
    scenario_offset = scenario_offset << 6;
    scenario_offset = scenario_offset - scenario_index;
    int32_t campaign = ((int32_t *)g_campaignRecordsAddress)[campaign_index];
    scenario_offset = scenario_offset << 4;
    int32_t scenario = campaign + scenario_offset + 0xd4;
    return scenario;
}

/* 0x418d50 */
int32_t Progress_GetMission(void)
{
    int32_t scenario_index = g_subrecordIndex;
    int32_t campaign_index = g_campaignIndex;
    int32_t scenario_offset = scenario_index;
    scenario_offset = scenario_offset << 6;
    scenario_offset = scenario_offset - scenario_index;
    struct AiDefaultRecord *v3 = g_campaignRecords[campaign_index];
    scenario_offset = scenario_offset << 4;
    int32_t mission_index = g_entryIndex;
    int32_t mission_stride_factor = mission_index + (mission_index << 2);
    int32_t mission_offset_units = mission_stride_factor + (mission_stride_factor << 2);
    int32_t mission = (int32_t)v3 + scenario_offset + (mission_offset_units << 3) + 0x1a4;
    return mission;
}

/* 0x418d90 */
uint32_t ObjUntyped::Progress_SetMissionStateThreeAndSave(void)
{
    void * mission = (void *)this;
    uint32_t *mission_words = (uint32_t *)mission;
    if (g_game->running_from_cdrom == 0) {
        *mission_words = 3;
        uint16_t mission_id = (uint16_t)mission_words[2];
        int32_t player_index = (int32_t)Player_GetSelectedIndex();
        Progress_SavePlayer(player_index, (uint16_t)g_game->campaign_id, mission_id, 0);
    }
    return 0;
}

/* 0x418dd0 */
uint32_t AiDefaultLeafRecord::SetField0To5SaveAsfUnlessGameField94(void)
{
    struct AiDefaultLeafRecord * mission = this;

    struct Game *game = g_game;
    if (game->running_from_cdrom == 0) {
        mission->mission_status = 5;
        int32_t player_index = (int32_t)Player_GetSelectedIndex();
        uint16_t key = mission->mission_id;
        uint16_t val = (uint16_t)g_game->campaign_id;
        return Progress_SavePlayer(player_index, val, key, 0);
    }
    return (uint32_t)(uintptr_t)game;
}

/* 0x418e10 */
uint32_t List4fe4c0_AdvanceToNextEntry(void)
{
    struct AiDefaultSubRecord *sub = (struct AiDefaultSubRecord *)(uintptr_t)Progress_GetScenario();
    ((struct ObjUntyped *)((void *)(uintptr_t)Progress_GetMission()))->Progress_SetMissionStateThreeAndSave();

    uint32_t advanced = 0;
    uint32_t next_mission_index = g_entryIndex + 1u;
    if ((int32_t)next_mission_index < sub->mission_count) {
        g_entryIndex = next_mission_index;
        struct AiDefaultLeafRecord *leaf = (struct AiDefaultLeafRecord *)(
            (uintptr_t)sub + offsetof(struct AiDefaultSubRecord, missions) +
            next_mission_index * sizeof(struct AiDefaultLeafRecord));
        if (leaf != NULL && leaf->mission_id != 0) {
            g_game->mission_id = leaf->mission_id;
            if (leaf->mission_status == 0)
                leaf->mission_status = 5;
            Globals4fdfb8_SetValuesKeepingPrevious(-1, -1, (int32_t)g_entryIndex);
            advanced = 1;
        }
    }

    int32_t player_index = (int32_t)Player_GetSelectedIndex();
    uint16_t key = (uint16_t)g_game->mission_id;
    uint16_t value = (uint16_t)g_game->campaign_id;
    Progress_SavePlayer(player_index, value, key, 0);
    return advanced;
}

/* 0x418eb0 */
uint32_t List4fe4c0_AdvanceToNextEntryAndSaveAsf(void)
{

    uint32_t advanced = 0;
    struct AiDefaultRecord *rec = (struct AiDefaultRecord *)Progress_GetCampaign();
    struct AiDefaultSubRecord *cur_sub = (struct AiDefaultSubRecord *)Progress_GetScenario();
    struct AiDefaultLeafRecord *cur_leaf = (struct AiDefaultLeafRecord *)Progress_GetMission();

    cur_sub->progress_flags = 3;
    ((struct ObjUntyped *)(cur_leaf))->Progress_SetMissionStateThreeAndSave();

    int32_t next_scenario_index = (int32_t)(g_subrecordIndex + 1u);
    if (next_scenario_index < rec->scenario_count) {
        g_subrecordIndex = (uint32_t)next_scenario_index;
        g_entryIndex = 0;

        struct AiDefaultSubRecord *next_sub = &rec->scenarios[next_scenario_index];
        if (next_sub != NULL && next_sub->scenario_id != 0) {
            g_game->scenario_id = next_sub->scenario_id;
            next_sub->progress_flags = 5;

            struct AiDefaultLeafRecord *next_leaf = &next_sub->missions[g_entryIndex];
            g_game->mission_id = next_leaf->mission_id;
            if (next_leaf->mission_status == 0) {
                next_leaf->mission_status = 5;
            }

            Globals4fdfb8_SetValuesKeepingPrevious(-1, (int32_t)g_subrecordIndex, (int32_t)g_entryIndex);
            advanced = 1;
        }
    }

    int32_t player_index = (int32_t)Player_GetSelectedIndex();
    Progress_SavePlayer(player_index, (uint16_t)g_game->campaign_id, (uint16_t)g_game->mission_id, 0);
    return advanced;
}

/* 0x418f90 */
uint32_t List4fe4c0_AdvanceToNextRecord(void)
{

    struct AiDefaultRecord *current = (struct AiDefaultRecord *)Progress_GetCampaign();
    struct AiDefaultSubRecord *current_sub =
        (struct AiDefaultSubRecord *)Progress_GetScenario();
    struct AiDefaultLeafRecord *current_leaf =
        (struct AiDefaultLeafRecord *)Progress_GetMission();
    uint32_t advanced = 0;

    current->byte_after_key = 3;
    current_sub->progress_flags = 3;
    ((struct ObjUntyped *)(current_leaf))->Progress_SetMissionStateThreeAndSave();

    uint32_t next_campaign_index = g_campaignIndex + 1u;
    if ((int32_t)next_campaign_index < (int32_t)g_campaignCount) {
        struct AiDefaultRecord *next = g_campaignRecords[(int32_t)next_campaign_index];
        g_campaignIndex = next_campaign_index;
        g_subrecordIndex = 0;
        g_entryIndex = 0;

        if (next != NULL) {
            uint16_t key = next->campaign_id;
            if (key != 0) {
                g_game->campaign_id = key;
                next->byte_after_key = 5;

                struct AiDefaultSubRecord *sub = &next->scenarios[g_subrecordIndex];
                g_game->scenario_id = sub->scenario_id;
                sub->progress_flags = 5;

                struct AiDefaultLeafRecord *leaf = &sub->missions[g_entryIndex];
                g_game->mission_id = leaf->mission_id;
                if (leaf->mission_status == 0)
                    leaf->mission_status = 5;

                Globals4fdfb8_SetValuesKeepingPrevious((int32_t)g_campaignIndex,
                                                      (int32_t)g_subrecordIndex,
                                                      (int32_t)g_entryIndex);
                advanced = 1;
            }
        }
    }

    int32_t player_index = (int32_t)Player_GetSelectedIndex();
    struct Game *game = g_game;
    Progress_SavePlayer(player_index, (uint16_t)game->campaign_id, (uint16_t)game->mission_id, 0);
    return advanced;
}

/* 0x4190b0 */
void AM_FASTCALL Globals4fdfb8_SetValuesKeepingPrevious(int32_t campaign_index, int32_t scenario_index, int32_t mission_index)
{
    if (campaign_index != -1) {
        uint32_t previous_index = g_current_entry_index;
        g_current_entry_index = (uint32_t)campaign_index;
        g_previousCampaignIndex = previous_index;
    }
    if (scenario_index != -1) {
        uint32_t previous_index = g_sub_record_index;
        g_sub_record_index = (uint32_t)scenario_index;
        g_previousScenarioIndex = previous_index;
    }
    if (mission_index != -1) {
        uint32_t previous_index = g_leaf_entry_index;
        g_leaf_entry_index = (uint32_t)mission_index;
        g_previousMissionIndex = previous_index;
    }
}

/* 0x419100 */
uint32_t AM_FASTCALL Progress_SetSelectedIndices(uint32_t campaign_index, uint32_t scenario_index, uint32_t mission_index)
{
    g_current_entry_index = campaign_index;
    g_sub_record_index = scenario_index;
    g_leaf_entry_index = mission_index;
    return 0;
}

/* 0x419120 */
uint32_t Progress_GetCurrentCampaignId(void)
{

    uint32_t game_address = (uint32_t)(uintptr_t)g_game;
    if (g_game->network_role != 0) {
        return game_address & 0xffffff00u;
    }

    uint32_t mission_address = (uint32_t)Progress_GetMission();
    struct AiDefaultRecord *entry = (struct AiDefaultRecord *)(uintptr_t)mission_address;
    return (mission_address & 0xffffff00u) |
           ((uint32_t)entry->campaign_id & 0xffu);
}

/* 0x419140 */
void Progress_SelectLastMarkedEntries(void)
{
    struct AiDefaultRecord *rec = g_campaignRecords[g_campaignIndex];
    int32_t scenario_index;
    int32_t selected_mission_index;

    if (rec == NULL || rec->scenario_count <= 0)
        return;

    selected_mission_index = (int32_t)g_leaf_entry_index;
    for (scenario_index = 0; scenario_index < rec->scenario_count; scenario_index++) {
        struct AiDefaultSubRecord *sub = &rec->scenarios[scenario_index];

        if ((sub->progress_flags & 5U) == 5U) {
            struct Game *game;

            if (scenario_index != (int32_t)g_sub_record_index)
                g_previousScenarioIndex = g_sub_record_index;
            game = g_game;
            g_sub_record_index = (uint32_t)scenario_index;
            game->scenario_id = sub->scenario_id;
            selected_mission_index = (int32_t)g_leaf_entry_index;
            g_subrecordIndex = g_sub_record_index;
        }

        if (sub->mission_count > 0) {
            int32_t mission_index;
            for (mission_index = 0; mission_index < sub->mission_count; mission_index++) {
                struct AiDefaultLeafRecord *leaf = &sub->missions[mission_index];

                if ((leaf->mission_status & 5U) == 5U) {
                    struct Game *game;

                    if (mission_index != selected_mission_index)
                        g_previousMissionIndex = (uint32_t)selected_mission_index;
                    game = g_game;
                    g_leaf_entry_index = (uint32_t)mission_index;
                    game->mission_id = leaf->mission_id;
                    selected_mission_index = (int32_t)g_leaf_entry_index;
                    g_entryIndex = g_leaf_entry_index;
                }
            }
        }
    }
}

/* 0x419230 */
uint32_t Progress_CommitSelection(void)
{
    struct AiDefaultRecord *rec = g_campaignRecords[g_previousCampaignIndex];
    struct AiDefaultSubRecord *sub;
    struct AiDefaultLeafRecord *leaf;
    uint32_t player_index;

    if (g_previousCampaignIndex != g_current_entry_index)
        rec->byte_after_key = 3;
    sub = &rec->scenarios[g_previousScenarioIndex];
    if (g_previousScenarioIndex != g_sub_record_index)
        sub->progress_flags = 3;
    leaf = &sub->missions[g_previousMissionIndex];
    if (g_previousMissionIndex != g_leaf_entry_index)
        ((struct ObjUntyped *)(leaf))->Progress_SetMissionStateThreeAndSave();

    rec = g_campaignRecords[g_current_entry_index];
    if (rec->byte_after_key == 0)
        rec->byte_after_key = 5;
    sub = &rec->scenarios[g_sub_record_index];
    if (sub->progress_flags == 0)
        sub->progress_flags = 5;
    leaf = &sub->missions[g_leaf_entry_index];
    if (leaf->mission_status == 0)
        leaf->mission_status = 5;

    g_game->campaign_id = rec->campaign_id;
    g_game->scenario_id = sub->scenario_id;
    g_game->mission_id = leaf->mission_id;
    g_campaignIndex = g_current_entry_index;
    g_subrecordIndex = g_sub_record_index;
    g_entryIndex = g_leaf_entry_index;
    player_index = Player_GetSelectedIndex();
    return Progress_SavePlayer(player_index, (uint16_t)g_game->campaign_id,
                   (uint16_t)g_game->mission_id, 0);
}

/* 0x419370 */
uint32_t ObjUntyped::Progress_SelectCampaignById(void)
{
    uint32_t campaign_id = (uint32_t)this;
    uint32_t campaign_index = ((struct ObjUntyped *)(campaign_id))->Progress_FindCampaignIndex();
    g_current_entry_index = campaign_index;
    g_game->campaign_id = campaign_id;
    g_campaignIndex = campaign_index;
    return campaign_index;
}

/* 0x4193a0 */
uint32_t ObjUntyped::Progress_SelectScenarioById(void)
{
    uint32_t scenario_id = (uint32_t)this;
    uint32_t campaign_index = g_current_entry_index;
    struct AiDefaultRecord *v1 = g_campaignRecords[campaign_index];
    uint32_t scenario_index = Progress_FindScenarioIndex(v1, scenario_id);
    g_sub_record_index = scenario_index;
    g_game->scenario_id = scenario_id;
    g_subrecordIndex = scenario_index;
    return scenario_index;
}

/* 0x4193e0 */
uint32_t ObjUntyped::Progress_SelectMissionById(void)
{
    uint32_t mission_id = (uint32_t)this;
    uint32_t scenario_index = g_subrecordIndex;
    uint32_t scenario_offset = (scenario_index << 6) - scenario_index;
    scenario_offset <<= 4;
    const struct AiDefaultSubRecord *scenario = (const struct AiDefaultSubRecord *)(((const struct AiDefaultRecord **)g_campaignRecordsAddress)[g_campaignIndex]);
    uint32_t mission_index = Progress_FindMissionIndex(scenario, mission_id);
    g_leaf_entry_index = mission_index;
    g_game->mission_id = mission_id;
    g_entryIndex = mission_index;
    return mission_index;
}
