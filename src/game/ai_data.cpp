#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"

/* 0x423190 */
int32_t ObjUntyped::Progress_FindCampaignIndex(void)
{
    uint32_t key = (uint32_t)this;
    for (int32_t i = 0; i < (int32_t)g_campaignCount; i++)
        if (g_campaignRecords[i]->campaign_id == key)
            return i;
    return -1;
}

/* 0x4231d0 */
int32_t AM_FASTCALL Progress_FindScenarioIndex(const struct AiDefaultRecord *campaign, uint32_t key)
{
    if (campaign == NULL)
        return -1;
    for (int32_t i = 0; i < 4; i++)
        if (campaign->scenarios[i].scenario_id == key)
            return i;
    return -1;
}

/* 0x423210 */
int32_t AM_FASTCALL Progress_FindMissionIndex(const struct AiDefaultSubRecord *scenario, uint32_t key)
{
    for (int32_t i = 0; i < 4; i++)
        if (scenario->missions[i].mission_id == key)
            return i;
    return -1;
}

/* 0x4230e0 */
struct AiDefaultLeafRecord * AM_FASTCALL Progress_FindMission(struct AiDefaultSubRecord *scenario, uint32_t key)
{
    for (int32_t i = 0; i < scenario->mission_count; i++)
        if (scenario->missions[i].mission_id == key)
            return &scenario->missions[i];
    return NULL;
}

/* 0x4249e0 */
void ObjUntyped::Audio_SetProgressSoundStopped(void)
{
    int32_t stop_sound = (int32_t)this;
    int32_t sound_id;
    if (g_game->network_role == 0) {
        int32_t table_index = ((struct ObjUntyped *)((uint32_t)g_game->campaign_id))->Progress_FindCampaignIndex();
        if (table_index == -1)
            return;
        struct AiDefaultRecord *rec = g_campaignRecords[table_index];
        struct AiDefaultSubRecord *sub = &rec->scenarios[Progress_FindScenarioIndex(rec, (uint32_t)g_game->scenario_id)];
        struct AiDefaultLeafRecord *leaf = &sub->missions[Progress_FindMissionIndex(sub, (uint32_t)g_game->mission_id)];
        sound_id = leaf->sound_table[Audio_GetSoundTableIndex()];
    } else {
        int32_t table_index = Terrain_FindNameIndex();
        if (table_index == -1 || g_campaignRecords[table_index] == NULL)
            return;
        sound_id = g_campaignRecords[table_index]->music_id;
    }
    if (stop_sound != 0)
        ((struct ObjUntyped *)(sound_id))->Audio_StopAndFreeSound();
    else
        Audio_PlayNewSound(sound_id, 0x808, 0);
}
