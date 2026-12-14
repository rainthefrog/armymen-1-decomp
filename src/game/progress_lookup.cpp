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

/* 0x423040 */
int32_t ObjUntyped::Campaign_HasId(void)
{
    uint32_t campaign_id = (uint32_t)this;

    int32_t campaign_count = g_campaignCount;
    struct AiDefaultRecord **arr = g_campaignRecords;
    int32_t campaign_index = 0;
    int32_t found = 0;

    while (campaign_index < campaign_count) {
        struct AiDefaultRecord *entry = arr[campaign_index];
        if (entry != NULL) {
            int16_t entry_id = (int16_t)entry->campaign_id;
            if (entry_id == (int32_t)campaign_id) {
                found = 1;
            }
        }
        campaign_index++;
        if (found) {
            break;
        }
    }

    return found;
}

/* 0x423090 */
int32_t AM_FASTCALL Campaign_FindScenario(int32_t campaign, uint32_t scenario_id)
{
    struct AiDefaultRecord *record = (struct AiDefaultRecord *)campaign;
    int32_t count = record->scenario_count;
    int32_t scenario_index = 0;

    while (scenario_index < count) {
        struct AiDefaultSubRecord *sub = &record->scenarios[scenario_index];
        if ((uint32_t)(uint16_t)sub->scenario_id == scenario_id)
            return (int32_t)sub;
        scenario_index++;
    }
    return 0;
}

/* 0x423130 */
int32_t Terrain_FindNameIndex(void)
{

    int32_t ebp;
    ebp = 0;
    int32_t terrain_index;
    terrain_index = 0;
    uint32_t * name_entry;
    name_entry = (uint32_t *)g_terrainNames;

    while (1) {
        uint8_t * table_name;
        table_name = (uint8_t *)*name_entry;
        if (*table_name == 0) {
            break;
        }

        uint8_t * terrain_name;
        terrain_name = (uint8_t *)g_objectArchiveDirectory;

        while (1) {
            uint8_t terrain_byte;
            terrain_byte = terrain_name[0];
            uint8_t compared_byte;
            compared_byte = terrain_byte;
            if (terrain_byte != table_name[0]) {
                goto	mismatch;
            }
            if (compared_byte == 0) {
                goto	match;
            }
            terrain_byte = terrain_name[1];
            compared_byte = terrain_byte;
            if (terrain_byte != table_name[1]) {
                goto	mismatch;
            }
            terrain_name += 2;
            table_name += 2;
            if (compared_byte == 0) {
                goto	match;
            }
        }

    match:
        ebp = 1;
        break;

    mismatch:
        terrain_index++;
        name_entry += 1;
    }

    return terrain_index;
}

/* 0x423250 */
uint32_t Mission_ReadLookupWord(void)
{

    uint16_t lookup_word;
    lookup_word = 0;
    uint32_t last_result;
    last_result = 0;
    int32_t campaign_index;
    int32_t scenario_index;
    int32_t mission_index;
    struct AiDefaultRecord *rec;
    struct AiDefaultSubRecord *sub;
    struct AiDefaultLeafRecord *leaf;

    campaign_index = ((struct ObjUntyped *)(g_game->campaign_id))->Progress_FindCampaignIndex();
    last_result = (uint32_t)campaign_index;
    if (campaign_index == -1)
        goto	done;

    rec = g_campaignRecords[campaign_index];
    if (rec == NULL)
        goto	done;

    scenario_index = Progress_FindScenarioIndex(rec, g_game->scenario_id);
    last_result = (uint32_t)scenario_index;
    if (scenario_index == -1)
        goto	done;

    sub = &rec->scenarios[scenario_index];
    if (sub == NULL)
        goto	done;

    mission_index = Progress_FindMissionIndex(sub, g_game->mission_id);
    last_result = (uint32_t)mission_index;
    if (mission_index == -1)
        goto	done;

    leaf = &sub->missions[mission_index];
    last_result = (uint32_t)(size_t)leaf;
    if (leaf == NULL)
        goto	done;

    lookup_word = leaf->lookup_result;

done:
    return (last_result & 0xffff0000u) | lookup_word;
}

/* 0x4232d0 */
uint32_t Get_g_variantDefinitionCount(void)
{
    return g_variantDefinitionCount;
}
