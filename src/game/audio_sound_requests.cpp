#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x420e70 */
uint32_t Record4fe4c0_AddTextAndStartOrStopSound_420e70(void)
{
    struct AiDefaultRecord *rec = g_campaignRecords[g_campaignIndex];
    int32_t sub_record_index = Progress_FindScenarioIndex(rec, (uint32_t)g_game->scenario_id);
    struct AiDefaultSubRecord *sub = &rec->scenarios[sub_record_index];
    int32_t leaf_index = Progress_FindMissionIndex(sub, (uint32_t)g_game->mission_id);
    int32_t sound_id = sub->missions[leaf_index].sound_ids[0];
    if (sound_id != -1) {
        Obj696eac_AddWrappedTextForKey((uint32_t)sound_id, 100);
    }
    if (g_playSetupFlag != 0) {
        ((struct ObjUntyped *)(0))->Audio_SetProgressSoundStopped();
    }
    return 0;
}

/* 0x420ef0 */
int32_t AM_FASTCALL Voice_PresentSelectedLine(int32_t first_voice_column, int32_t use_record_table)
{
    const struct AiDefaultRecord *voice_record;
    const struct AiDefaultSubRecord *sub_record;
    const struct AiDefaultLeafRecord *leaf_record;
    int32_t index, sound, result, random, row;

    if (use_record_table != 0) {
        voice_record = g_campaignRecords[g_campaignIndex];
        sub_record = &voice_record->scenarios[Progress_FindScenarioIndex(voice_record, g_game->scenario_id)];
        leaf_record = &sub_record->missions[Progress_FindMissionIndex(sub_record, g_game->mission_id)];
        result = first_voice_column != 0 ? 1 : 3 - (Sarge_GetHealthPercent() != 0);
        sound = leaf_record->sound_ids[result];
    } else {
        index = first_voice_column != 0 ? 0 : 1 + (Sarge_GetHealthPercent() != 0);
        random = (int32_t)lib_rand();
        result = random / 3;
        row = random % 3;
        if (row != 0 && row != 1)
            row = 2;
        sound = g_4b31d0_table[row][index];
    }
    if (sound == -1)
        return result;

    return Obj696eac_AddWrappedTextForKey(sound, 100);
}

/* 0x420fc0 */
uint32_t AM_FASTCALL Obj696eac_AddWrappedTextForKey(uint32_t sound_key, uint32_t volume_percent)
{
    uint32_t text_key = sound_key;
    uint32_t channel_handle = Audio_StartSoundAtPercent(sound_key, volume_percent);
    uint32_t line_text = ((struct ObjUntyped *)(text_key))->Voice_FindText();
    if (line_text != 0) {
        Dashboard_AppendWrappedText((char *)line_text, 0);
    }
    return channel_handle;
}

/* 0x420ff0 */
int32_t AM_FASTCALL Audio_StartSoundAtPercent(int32_t sound_id, int32_t volume_percent)
{
    if (g_voiceReady == 0 || sound_id == -1)
        return -1;
    int32_t scaled_volume = (int32_t)(((struct ObjUntyped *)(4))->Audio_GetCategoryVolume() * (uint32_t)volume_percent) / 100;
    if (scaled_volume == 0)
        return -1;
    int32_t channel_handle = Audio_CreateChannel(g_voiceArchiveId, sound_id, 0, 0x4006);
    if (channel_handle != -1) {
        Audio_AddActiveSound(sound_id, channel_handle, 0x4006);
        ((struct ObjUntyped *)(channel_handle))->Audio_StartChannel();
        Audio_SetChannelVolumePercent(channel_handle, scaled_volume, 0);
    }
    return channel_handle;
}

/* 0x421080 */
void ObjUntyped::Audio_StartSoundForCode(void)
{
    int32_t sound_code = (int32_t)this;
    int32_t sound_id = -1;
    switch (sound_code) {
    case 7:
        sound_id = 0xff3;
        break;
    case 9:
    case 10:
        switch ((int32_t)lib_rand() % 3) {
        case 0: sound_id = 0x1003; break;
        case 1: sound_id = 0x1001; break;
        default: sound_id = 0x1002; break;
        }
        break;
    }
    if (sound_id != -1) {
        ((struct ObjUntyped *)(sound_id))->Voice_FindText();
        Audio_StartSoundAtPercent(sound_id, 100);
    }
}
