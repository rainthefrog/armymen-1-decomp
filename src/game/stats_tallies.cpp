#include <windows.h>
#include <string.h>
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

/* 0x46b2e0 */
uint32_t ObjUntyped::Stats_GetPlayerFirstTally(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[2];
}

/* 0x46b300 */
uint32_t ObjUntyped::Stats_GetPlayerSecondTally(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[3];
}

/* 0x46b320 */
uint32_t ObjUntyped::Stats_GetOtherPlayersFirstTally(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[5];
}

/* 0x46b340 */
uint32_t ObjUntyped::Stats_GetOtherPlayersSecondTally(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[6];
}

/* 0x46b360 */
uint32_t ObjUntyped::Stats_GetPlayerThirdTally(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[4];
}

/* 0x46b380 */
uint32_t ObjUntyped::Stats_GetArmySlotStat(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[7];
}

/* 0x46b3a0 */
uint32_t ObjUntyped::Stats_GetPlayerCombinedTotal(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[8];
}

/* 0x46b3c0 */
uint32_t ObjUntyped::Stats_GetOtherArmySlotTotal(void)
{
    int32_t stats_selector = (int32_t)this;
    void *stats_record;
    if (stats_selector == -1) {
        stats_record = g_playerStatsAddress;
    } else {
        stats_record = g_loadedStats;
    }
    return ((uint32_t *)stats_record)[9];
}

/* 0x46b3e0 */
uint32_t AM_FASTCALL Stats_HasMissionSave(int32_t player_index, uint32_t mission_id)
{
    const char *player_name = g_playerNames[player_index];
    char save_filename[0x20];
    if (strcmp(player_name, g_defaultPlayerName) == 0)
        return 0;
    lib_sprintf(save_filename, g_missionSaveFormat, player_name, (int32_t)(mission_id & 0xffff));
    return File_IsSaveMissing(save_filename) == 0;
}

/* 0x46b470 */
int32_t ObjUntyped::Player_HasName(void)
{
    uint32_t player_name = (uint32_t)this;
    int32_t name_found = 0;
    char *name_slot = (char *)g_playerNamesAddress;

    while (1) {
        if ((uint32_t)name_slot >= (uint32_t)g_loadedStats) {
            break;
        }
        if (lib_stricmp((void *)name_slot, (void *)player_name) == 0) {
            name_found = 1;
            break;
        }
        name_slot += 0x12;
    }

    return name_found;
}

/* 0x46b4b0 */
uint32_t ObjUntyped::Player_ClearName(void)
{
    void * player_name = (void *)this;

    uint32_t slot_index;
    slot_index = 0;
    uint8_t * slot_cursor;
    slot_cursor = (uint8_t *)g_playerNames;
    const uint8_t *slots_end = (const uint8_t *)g_loadedStats;
    uint32_t name_found;
    name_found = 0;

    while (slot_cursor < slots_end) {
        const uint8_t *input_cursor = (const uint8_t *)player_name;
        const uint8_t *slot_name_cursor = slot_cursor;

        while (1) {
            uint8_t input_byte;
            input_byte = input_cursor[0];
            uint8_t slot_byte;
            slot_byte = slot_name_cursor[0];

            if (input_byte != slot_byte) {
                goto	next_row;
            }

            if (input_byte == 0) {
                name_found = 1;
                goto	done;
            }

            uint8_t next_input_byte;
            next_input_byte = input_cursor[1];
            uint8_t next_slot_byte;
            next_slot_byte = slot_name_cursor[1];

            if (next_input_byte != next_slot_byte) {
                goto	next_row;
            }

            if (next_input_byte == 0) {
                goto	done;
            }

            input_cursor += 2;
            slot_name_cursor += 2;
        }

next_row:
        slot_index++;
        slot_cursor += 0x12;
    }

done:
    if (name_found) {
        uint32_t slot_half_offset;
        slot_half_offset = slot_index * 9;
        ((uint8_t *)g_playerNames)[slot_half_offset * 2] = 0;
    }

    return name_found;
}

/* 0x46b530 */
uint32_t Progress_MarkCampaignsAndScenarios(void)
{
    uint32_t campaign_count = g_campaignCount;
    uint32_t campaign_index = 0;
    uint32_t progress_flag = 1;
    uint32_t campaign_slot = (uint32_t)g_campaignRecordsAddress;
    uint32_t scenario_index;

    if ((int32_t)campaign_count <= 0) {
        g_campaignCount = 0xffffffff;
        return 0;
    }

    if ((int32_t)campaign_count <= 0) {
        return 0;
    }

    do {
        uint32_t *campaign_words = (uint32_t *)*(uint32_t *)campaign_slot;
        *campaign_words |= progress_flag;
        scenario_index = 0;
        if ((int32_t)campaign_words[0x34] > 0) {
            uint32_t *scenario_words = campaign_words + 0x35;
            do {
                *scenario_words |= progress_flag;
                scenario_index++;
                scenario_words[0x34] |= progress_flag;
                scenario_words += 0xfc;
            } while ((int32_t)scenario_index < (int32_t)campaign_words[0x34]);
        }
        campaign_index++;
        campaign_slot += 4;
    } while ((int32_t)campaign_index < (int32_t)g_campaignCount);

    return 0;
}

/* 0x46b5b0 */
uint32_t Stats_ReturnZero(void)
{
    return 0;
}
