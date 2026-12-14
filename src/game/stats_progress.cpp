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
#include "mfc.h"

/* 0x46a5e0 */
uint32_t Stats_InitPlayers(void)
{

    g_statsChunkTag = 0x54415453;

    g_statsHeaderSize = 0x30;

    {
        uint32_t *clear_cursor = (uint32_t *)g_statsClearedWords;
        uint32_t words_remaining;
        for (words_remaining = 0; words_remaining < 10; words_remaining++) {
            *clear_cursor = 0;
            clear_cursor++;
        }
    }

    {
        uint32_t *clear_cursor = (uint32_t *)g_playerStatsAddress;
        uint32_t words_remaining;
        for (words_remaining = 0; words_remaining < 10; words_remaining++) {
            *clear_cursor = 0;
            clear_cursor++;
        }
    }

    {
        uint32_t *clear_cursor = (uint32_t *)g_loadedStats;
        uint32_t words_remaining;
        for (words_remaining = 0; words_remaining < 10; words_remaining++) {
            *clear_cursor = 0;
            clear_cursor++;
        }
    }

    g_selectedPlayerIndex = 0xffffffff;

    {
        uint32_t *clear_cursor = (uint32_t *)g_playerNames;
        uint32_t words_remaining;
        for (words_remaining = 0; words_remaining < 0x12; words_remaining++) {
            *clear_cursor = 0;
            clear_cursor++;
        }
    }

    {
        const char *registry_key_cursor = (const char *)g_playerNameRegistryKeys;
        char *player_name_slot = (char *)g_playerNames;
        const char *registry_key_end = (const char *)g_playerNameRegistryKeyEnd;

        do {
            uint32_t registry_key;
            uint32_t buffer_size;

            registry_key = *(uint32_t *)registry_key_cursor;

            *player_name_slot = 0;

            buffer_size = 0x12;

            ((struct NetConnection *)(g_netConnection))->Registry_ReadValue(registry_key, (unsigned int)(player_name_slot), (unsigned int)(&buffer_size));

            if (*player_name_slot == 0) {
                const char *default_name_cursor = (const char *)g_defaultPlayerName;
                char *name_copy_cursor = player_name_slot;
                uint32_t default_name_length;

                default_name_length = 0;
                while (default_name_cursor[default_name_length]) {
                    default_name_length++;
                }

                {
                    uint32_t words_remaining = default_name_length >> 2;
                    while (words_remaining--) {
                        *(uint32_t *)name_copy_cursor = *(uint32_t *)default_name_cursor;
                        default_name_cursor += 4;
                        name_copy_cursor += 4;
                    }
                }
                {
                    uint32_t words_remaining = default_name_length & 3;
                    while (words_remaining--) {
                        *name_copy_cursor++ = *default_name_cursor++;
                    }
                }

                uint32_t player_name_length = 0;
                while (player_name_slot[player_name_length]) {
                    player_name_length++;
                }

                ((struct NetConnection *)(g_netConnection))->Registry_WriteRecord(registry_key, (unsigned int)(player_name_slot), player_name_length);
            }

            registry_key_cursor += 4;
            player_name_slot += 0x12;

        } while ((int32_t)registry_key_cursor < (int32_t)registry_key_end);
    }

    ((struct ObjUntyped *)(0))->Player_SetSelectedIndex();

    Stats_UpdatePlayer(-1, 1, 0);

    return 0;
}

/* 0x46a6e0 */
uint32_t Stats_ShutdownStub(void)
{
    return 0;
}

/* 0x46a6f0 */
uint32_t Progress_ResolveGameSelection(void)
{

    struct Game *g = g_game;
    int32_t campaign_index = ((struct ObjUntyped *)((uint32_t)g->campaign_id))->Progress_FindCampaignIndex();
    g_campaignIndex = (uint32_t)campaign_index;

    if (campaign_index != -1 && g->network_role == 0) {
        struct AiDefaultRecord *rec = g_campaignRecords[campaign_index];
        int32_t scenario_index = Progress_FindScenarioIndex(rec, (uint32_t)g->scenario_id);
        g_subrecordIndex = (uint32_t)scenario_index;
        struct AiDefaultSubRecord *sub = &rec->scenarios[scenario_index];
        int32_t mission_index = Progress_FindMissionIndex(sub, (uint32_t)g->mission_id);
        g_entryIndex = (uint32_t)mission_index;
        return (uint32_t)mission_index;
    }

    struct AiDefaultRecord *rec0 = g_campaignRecords[0];
    g_campaignIndex = 0;
    g_subrecordIndex = 0;
    g_entryIndex = 0;
    g->campaign_id = (int)rec0->campaign_id;
    struct AiDefaultSubRecord *sub0 = &rec0->scenarios[g_subrecordIndex];
    g->scenario_id = (int)sub0->scenario_id;
    g->mission_id = (int)sub0->missions[g_entryIndex].mission_id;
    return (uint32_t)(uintptr_t)g;
}

/* 0x46a7c0 */
uint32_t Player_GetSelectedIndex(void)
{
    return g_selectedPlayerIndex;
}

/* 0x46a7d0 */
uint32_t ObjUntyped::Player_SetSelectedIndex(void)
{
    uint32_t player_index = (uint32_t)this;
    g_selectedPlayerIndex = player_index;
    return 0;
}

/* 0x46a7e0 */
uint32_t AM_FASTCALL Stats_UpdatePlayer(int32_t player_index, uint32_t update_flags, int32_t write_name)
{
    uint32_t result = update_flags & 1;

    if (write_name != 0) {
        if (update_flags & 1) {
            if (player_index == -1) {
                char *player_name_slot = g_playerNames[Player_GetSelectedIndex()];
                result = strlen(g_playerName) + 1;
                strcpy(player_name_slot, g_playerName);
            } else {
                result = ((struct NetConnection *)(g_netConnection))->Registry_WriteRecord(((uint32_t *)g_playerNameRegistryKeys)[player_index], (uint32_t)(uintptr_t)g_playerNames[player_index], strlen(g_playerNames[player_index]));
            }
        }
        return result;
    }

    if (update_flags & 1) {
        if (player_index == -1) {
            strcpy(g_playerName, g_playerNames[Player_GetSelectedIndex()]);
            result = 0;
        } else {
            uint32_t buffer_size = 0x11;
            result = ((struct NetConnection *)(g_netConnection))->Registry_ReadValue(((uint32_t *)g_playerNameRegistryKeys)[player_index], (uint32_t)(uintptr_t)g_playerNames[player_index], (uint32_t)(uintptr_t)&buffer_size);
        }
    }
    if ((update_flags & 2) && player_index == -1) {
        g_playerStats = g_game->mission_id;
        g_armyItemTotal = ((struct ObjUntyped *)(0))->Army_CountDeployedTroopers();
        g_playerFirstTally = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_GetField20();
        g_playerSecondTally = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_GetField24();
        g_otherPlayersFirstTally = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_SumField20ExceptIndex();
        g_otherPlayersSecondTally = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_SumField24ExceptIndex();
        g_playerThirdTally = ((struct ObjUntyped *)(0))->Army_GetTrooperKills();
        g_armySlotStat = ((struct ObjUntyped *)(0))->Army_GetField198c();
        g_playerCombinedTotal = ((struct ObjUntyped *)(0))->Army_SumKillsByAttacker();
        result = ((struct ObjUntyped *)(0))->Army_SumKillsOfOtherArmies();
        g_otherArmySlotTotal = result;
    }
    return result;
}

/* 0x46a970 */
uint32_t AM_FASTCALL Stats_SaveMission(int32_t player_index, uint32_t mission_id)
{
    struct Game *game;
    char save_filename[0x20];
    uint32_t tag_size_word;
    uint32_t stats_chunk_tag;
    uint32_t save_stream;

    game = g_game;
    tag_size_word = mission_id & 0xffffU;
    stats_chunk_tag = 0x54415453U;

    if (game->running_from_cdrom != 0)
        return (uint32_t)(uintptr_t)game;

    lib_sprintf(save_filename, g_missionSaveFormat,
                g_playerNames[player_index],
                tag_size_word);
    Stats_UpdatePlayer(player_index, 1U, 0);
    Stats_UpdatePlayer(-1, 2U, 0);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();

    save_stream = lib_fopen((uint32_t)(uintptr_t)save_filename, (uint32_t)(uintptr_t)g_binaryWriteMode);
    if (save_stream == 0)
        return 0;

    lib_fwrite((uint32_t)(uintptr_t)&stats_chunk_tag, 4U, 1U, save_stream);
    tag_size_word = 0x28U;
    lib_fwrite((uint32_t)(uintptr_t)&tag_size_word, 4U, 1U, save_stream);
    lib_fwrite((uint32_t)(uintptr_t)g_playerStatsAddress, 0x28U, 1U, save_stream);
    ((struct ObjUntyped *)(save_stream))->Mission_WriteDeployments();
    return lib_fclose((int32_t)save_stream);
}

/* 0x46aa50 */
uint32_t AM_FASTCALL Progress_SavePlayer(int32_t player_index, uint32_t campaign_id, uint32_t mission_id, uint32_t increment_save_count)
{
    char save_filename[32];
    lib_sprintf(save_filename, g_progressSaveFormat, g_playerNames[player_index]);
    return Progress_WriteSaveFile((uint32_t)save_filename, (uint16_t)campaign_id, (int16_t)mission_id, (int32_t)increment_save_count);
}

/* 0x46aaa0 */
uint32_t Progress_LoadPlayer(void)
{
    struct LoadedProgressEntry entries[256];
    char save_filename[32];
    uint32_t bytes_remaining;
    uint32_t entry_count = 0;
    struct FileStream *f;
    int32_t i, j, k;

    memset(entries, 0, sizeof(entries));
    lib_sprintf(save_filename, g_progressSaveFormat, g_playerNames[Player_GetSelectedIndex()]);
    ((struct ObjUntyped *)((int32_t)(intptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    f = (struct FileStream *)lib_fopen((uint32_t)save_filename, (uint32_t)s_rb);
    if (f != NULL) {
        if (File_FindChunkFromStart(f, 0x43525453)) {
            File_ReadExact((uint32_t)&bytes_remaining, 1, 4, (uint32_t)f, (uint32_t)g_progressSource, 0x27c);
            if (!(f->stream_flags & CRT_IOEOF)) {
                while (bytes_remaining != 0) {
                    File_ReadExact((uint32_t)&entries[entry_count].progress_id, 1, 2, (uint32_t)f,
                                     (uint32_t)g_progressSource, 0x282);
                    bytes_remaining -= 2;
                    File_ReadExact((uint32_t)&entries[entry_count].progress_flags, 1, 1, (uint32_t)f,
                                     (uint32_t)g_progressSource, 0x284);
                    bytes_remaining -= 1;
                    File_ReadExact((uint32_t)&entries[entry_count].save_count, 1, 1, (uint32_t)f,
                                     (uint32_t)g_progressSource, 0x286);
                    bytes_remaining -= 1;
                    entry_count++;
                    if (f->stream_flags & CRT_IOEOF)
                        break;
                }
            }
        }
        lib_fclose((int32_t)f);
    }

    for (i = 0; i < (int32_t)g_campaignCount; i++) {
        struct AiDefaultRecord *rec = g_campaignRecords[i];
        if (rec == NULL)
            continue;
        Progress_LoadCampaignFlags(rec, (const struct Entry46b0e0 *)entries, entry_count);
        for (j = 0; j < rec->scenario_count; j++) {
            struct AiDefaultSubRecord *sub = &rec->scenarios[j];
            if (sub == NULL)
                continue;
            Progress_LoadScenarioFlags((struct ScenarioProgressRecord *)sub, (void *)entries, entry_count);
            for (k = 0; k < sub->mission_count; k++) {
                struct AiDefaultLeafRecord *leaf = &sub->missions[k];
                if (leaf == NULL)
                    continue;
                Progress_LoadMissionFlags((struct MissionProgressRecord *)leaf, (void *)entries, entry_count);
                Progress_LoadMissionSaveCount(leaf, (uint16_t *)entries, entry_count);
            }
        }
    }

    if (g_mainFrame->mark_progress != 0)
        return Progress_MarkCampaignsAndScenarios();
    return (uint32_t)g_mainFrame;
}

/* 0x46acd0 */
uint32_t AM_FASTCALL Progress_WriteSaveFile(uint32_t save_filename, uint32_t key, int16_t leaf_key, int32_t increment_save_count)
{
    struct SavedProgressEntry entries[256];
    uint32_t progress_chunk_tag;
    uint32_t chunk_size;
    uint16_t campaign_id_word = (uint16_t)key;
    int32_t entry_count;
    int32_t entry_index;
    int32_t campaign_found;
    int32_t mission_found;
    struct FileStream *file;
    struct AiDefaultRecord *rec;
    struct AiDefaultSubRecord *sub;
    struct AiDefaultLeafRecord *leaf;

    {
        struct Game *game = g_game;
        if (game->running_from_cdrom != 0)
            return (uint32_t)(uintptr_t)game;
    }

    memset(entries, 0, sizeof(entries));
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    file = (struct FileStream *)(uintptr_t)lib_fopen(save_filename, (uint32_t)(uintptr_t)s_rb);
    entry_count = 0;
    if (file != NULL) {
        if (File_FindChunkFromStart(file, 0x43525453  ) != 0) {
            struct SavedProgressEntry *e = entries;
            File_ReadExact((uint32_t)(uintptr_t)&chunk_size, 1, 4, (uint32_t)(uintptr_t)file,
                             (uint32_t)(uintptr_t)g_progressSource, 0x2f8);
            while (!(file->stream_flags & CRT_IOEOF) && chunk_size != 0) {
                File_ReadExact((uint32_t)(uintptr_t)&e->progress_id, 1, 2,
                                 (uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)g_progressSource, 0x2fe);
                chunk_size -= 2;
                File_ReadExact((uint32_t)(uintptr_t)&e->progress_flags, 1, 1,
                                 (uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)g_progressSource, 0x300);
                chunk_size--;
                File_ReadExact((uint32_t)(uintptr_t)&e->save_count, 1, 1,
                                 (uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)g_progressSource, 0x302);
                chunk_size--;
                e++;
                entry_count++;
            }
        }
        lib_fclose((int32_t)(uintptr_t)file);
    }

    rec = g_campaignRecords[((struct ObjUntyped *)(campaign_id_word))->Progress_FindCampaignIndex()];
    sub = &rec->scenarios[Progress_FindScenarioIndex(rec, (uint32_t)g_game->scenario_id)];
    leaf = &sub->missions[Progress_FindMissionIndex(sub, (uint32_t)(uint16_t)leaf_key)];

    campaign_found = 0;
    mission_found = 0;
    for (entry_index = 0; entry_index < entry_count; entry_index++) {
        struct SavedProgressEntry *e = &entries[entry_index];
        if (e->progress_id == campaign_id_word) {
            e->progress_flags = (uint8_t)rec->byte_after_key;
            campaign_found = 1;
        } else if (e->progress_id == (uint16_t)leaf_key) {
            e->progress_flags = (uint8_t)leaf->mission_status;
            if (increment_save_count != 0)
                e->save_count = ++leaf->save_count;
            mission_found = 1;
        }
        if (campaign_found && mission_found)
            break;
    }
    if (!campaign_found && entry_index < 0xff) {
        entries[entry_index].progress_id = rec->campaign_id;
        entries[entry_index].progress_flags = (uint8_t)rec->byte_after_key;
        entry_index++;
        entry_count++;
    }
    if (!mission_found && entry_index < 0xff) {
        entries[entry_index].progress_id = leaf->mission_id;
        entries[entry_index].progress_flags = (uint8_t)leaf->mission_status;
        if (increment_save_count != 0)
            leaf->save_count++;
        entries[entry_index].save_count = leaf->save_count;
        entry_count++;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    file = (struct FileStream *)(uintptr_t)lib_fopen(save_filename, (uint32_t)(uintptr_t)g_binaryWriteMode);
    if (file == NULL)
        return 0;
    chunk_size = (uint32_t)entry_count * 4;
    progress_chunk_tag = 0x43525453;
    lib_fwrite((uint32_t)(uintptr_t)&progress_chunk_tag, 4, 1, (uint32_t)(uintptr_t)file);
    lib_fwrite((uint32_t)(uintptr_t)&chunk_size, 4, 1, (uint32_t)(uintptr_t)file);
    for (entry_index = 0; entry_index < entry_count; entry_index++) {
        lib_fwrite((uint32_t)(uintptr_t)&entries[entry_index].progress_id, 2, 1, (uint32_t)(uintptr_t)file);
        lib_fwrite((uint32_t)(uintptr_t)&entries[entry_index].progress_flags, 1, 1, (uint32_t)(uintptr_t)file);
        lib_fwrite((uint32_t)(uintptr_t)&entries[entry_index].save_count, 1, 1, (uint32_t)(uintptr_t)file);
    }
    return lib_fclose((int32_t)(uintptr_t)file);
}

/* 0x46afe0 */
uint32_t Stats_CopyStoredStats(void)
{
    uint32_t *stats_source = (uint32_t *)g_storedStats;
    uint32_t *stats_destination = (uint32_t *)g_playerStatsAddress;
    int words_remaining = 10;

    while (words_remaining != 0) {
        *stats_destination = *stats_source;
        stats_source++;
        stats_destination++;
        words_remaining--;
    }

    return 0;
}

/* 0x46b000 */
uint32_t AM_FASTCALL Progress_LoadCampaignFlags(struct AiDefaultRecord *campaign, const struct Entry46b0e0 *progress_entries, int32_t entry_count)
{
    int32_t progress_flags = 0;
    uint32_t result;

    result = Progress_FindFlagsById(((uint32_t)entry_count & 0xffff0000u) |
                       (uint32_t)campaign->campaign_id,
                       progress_entries, entry_count, &progress_flags);
    if (result != 0)
        campaign->byte_after_key = (uint32_t)progress_flags;

    result = (uint32_t)progress_flags & 5u;
    if (result == 5u)
        result = ((struct ObjUntyped *)((uint32_t)campaign->campaign_id))->Progress_SelectCampaignById();
    return result;
}

struct ScenarioProgressRecord {
  uint32_t flags;
  uint16_t scenario_id;
};

/* 0x46b040 */
void AM_FASTCALL Progress_LoadScenarioFlags(struct ScenarioProgressRecord *scenario, void *progress_entries, int32_t entry_count)
{
  uint32_t progress_flags = 0;

  if (Progress_FindFlagsById(((uint32_t)entry_count & 0xFFFF0000U) | (uint32_t)scenario->scenario_id,
                (const struct Entry46b0e0 *)progress_entries, entry_count, (int *)&progress_flags) != 0) {
    scenario->flags = progress_flags;
  }
  if ((progress_flags & 5U) == 5U) {
    ((struct ObjUntyped *)((uint32_t)scenario->scenario_id))->Progress_SelectScenarioById();
  }
}

struct MissionProgressRecord {
    int32_t flags;
    uint8_t pad_0x04[4];
    uint16_t mission_id;
    uint16_t pad_0x0a;
};

/* 0x46b080 */
uint32_t AM_FASTCALL Progress_LoadMissionFlags(struct MissionProgressRecord *mission, void *progress_entries, int32_t entry_count)
{
    int32_t progress_flags = 0;
    uint32_t progress_lookup_key = ((uint32_t)entry_count & 0xffff0000u) | (uint32_t)mission->mission_id;
    uint32_t entry_found = Progress_FindFlagsById(progress_lookup_key, (const struct Entry46b0e0 *)(progress_entries), entry_count, &progress_flags);
    if (entry_found != 0) {
        mission->flags = progress_flags;
    }
    return entry_found;
}

/* 0x46b0b0 */
uint32_t AM_FASTCALL Progress_LoadMissionSaveCount(struct AiDefaultLeafRecord *mission, uint16_t *progress_entries, uint32_t entry_count)
{
    uint8_t save_count;
    uint32_t entry_found;

    save_count = 0;
    entry_found = Progress_FindSaveCountById((entry_count & 0xffff0000U) |
                       (uint32_t)mission->mission_id,
                       progress_entries, (int32_t)entry_count, &save_count);
    if (entry_found != 0)
        mission->save_count = save_count;
    return entry_found;
}

struct Entry46b0e0 {
    uint16_t progress_id;
    int8_t   flags;
    uint8_t  pad_0x03;
};
AM_STATIC_ASSERT(sizeof(struct Entry46b0e0) == 4, "Entry46b0e0 size");

/* 0x46b0e0 */
uint32_t AM_FASTCALL Progress_FindFlagsById(uint16_t progress_id, const struct Entry46b0e0 *progress_entries, int32_t entry_count, int32_t *flags_output)
{
    int32_t entry_index = 0;
    uint32_t entry_found = 0;
    const struct Entry46b0e0 *entry_cursor = progress_entries;

    *flags_output = 0;
    while (entry_index < entry_count) {
        if (entry_cursor->progress_id == progress_id) {
            entry_found = 1;
            break;
        }
        entry_cursor++;
        entry_index++;
    }

    if (entry_found != 0) {
        *flags_output = (int32_t)entry_cursor->flags;
    }

    return entry_found;
}

/* 0x46b120 */
uint32_t AM_FASTCALL Progress_FindSaveCountById(uint16_t key, void *progress_entries, int32_t entry_count, uint8_t *save_count_output)
{
    struct SavedProgressEntry *entry = (struct SavedProgressEntry *)(progress_entries);
    int32_t entry_index;
    uint32_t entry_found = 0;

    for (entry_index = 0; entry_index < entry_count; entry_index++, entry++) {
        if (entry->progress_id == key) {
            entry_found = 1;
            break;
        }
    }

    if (entry_found != 0)
        *save_count_output = entry->save_count;

    return entry_found;
}

/* 0x46b160 */
uint32_t AM_FASTCALL Stats_LoadSaveChunk(uint32_t stats_buffer, uint32_t save_filename)
{
    struct FileStream *file;
    uint32_t read_status = 1;
    uint32_t read_limit;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    file = (struct FileStream *)(uintptr_t)lib_fopen(save_filename,
            (uint32_t)(uintptr_t)s_rb);
    if (file == NULL)
        return read_status;

    if (File_FindChunkFromStart(file, 0x54415453) != 0) {
        read_limit = 0x28;
        read_status = File_ReadClampedChunk((uint32_t)(uintptr_t)file, stats_buffer,
                &read_limit);
    }
    lib_fclose((int32_t)(uintptr_t)file);
    return read_status;
}

/* 0x46b1d0 */
void * AM_FASTCALL Stats_GetMissionRecord(int32_t player_index, uint16_t mission_id)
{

    char *player_name_cursor = g_playerNames[player_index];
    const char *default_name_cursor = g_defaultPlayerName;
    int32_t name_comparison = 0;
    char save_filename[32];
    uint16_t filename_mission_id = mission_id;
    void *stats_record = g_loadedStats;

    for (;;) {
        uint8_t player_name_byte = (uint8_t)player_name_cursor[0];
        uint8_t default_name_byte = (uint8_t)default_name_cursor[0];
        if (player_name_byte != default_name_byte) {
            name_comparison = player_name_byte < default_name_byte ? -1 : 1;
            break;
        }
        if (player_name_byte == 0) {
            break;
        }

        player_name_byte = (uint8_t)player_name_cursor[1];
        default_name_byte = (uint8_t)default_name_cursor[1];
        if (player_name_byte != default_name_byte) {
            name_comparison = player_name_byte < default_name_byte ? -1 : 1;
            break;
        }
        player_name_cursor += 2;
        default_name_cursor += 2;
        if (player_name_byte == 0) {
            break;
        }
    }

    if (name_comparison != 0) {
        lib_sprintf(save_filename, g_missionSaveFormat, g_playerNames[player_index],
                    (uint32_t)filename_mission_id & 0xffff);
        if (Stats_LoadSaveChunk((uint32_t)g_loadedStats,
                               (uint32_t)save_filename) != 0) {
            stats_record = NULL;
        }
    }

    if (stats_record != NULL &&
        ((struct LoadedStats *)stats_record)->mission_id !=
            ((uint32_t)filename_mission_id & 0xffff)) {
        stats_record = NULL;
    }
    return stats_record;
}

/* 0x46b280 */
uint32_t AM_FASTCALL File_IsSaveMissing(const char *save_filename)
{
    uint32_t save_missing = 1;
    ((struct ObjUntyped *)((int32_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    uint32_t save_stream = lib_fopen((uint32_t)save_filename, (uint32_t)s_rb);
    if (save_stream != 0) {
        lib_fclose(save_stream);
        save_missing = 0;
    }
    return save_missing;
}

/* 0x46b2c0 */
uint32_t ObjUntyped::Stats_GetArmyItemTotal(void)
{
    int32_t stats_selector = (int32_t)this;
    if (stats_selector != -1) {
        return ((struct LoadedStats *)g_loadedStats)->army_item_total;
    }
    return ((struct StatsBlock *)g_playerStatsAddress)->army_item_total;
}
