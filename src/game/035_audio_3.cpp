#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/035_audio_3.h"

/* 0x420e70 */
uint32_t Rec4fe4c0_AddTextAndStartOrStopSound_420e70(void)
{
    AM_TRACE(0x420e70);
    struct AiDefaultRecord *rec = g_4fe4c0_table[g_currentEntryIndex];
    int32_t r1 = Rec4fe4c0_FindSubIndexByWord(rec, (uint32_t)g_game->sub_record_id);
    struct AiDefaultSubRecord *sub = &rec->sub_entries[r1];
    int32_t r2 = Rec4fe4c0Sub_FindIndexByKey(sub, (uint32_t)g_game->key);
    int32_t value = sub->leaf_entries[r2].sound_ids[0];
    if (value != -1) {
        Obj696eac_AddWrappedTextForKey((uint32_t)value, 100);
    }
    if (g_505d08 != 0) {
        ((struct ObjUntyped *)(0))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
    }
    return 0;
}

/* 0x420ef0 */
int32_t AM_FASTCALL SelectTextKey_420ef0(int32_t arg1, int32_t use_config)
{
    const struct AiDefaultRecord *record;
    const struct AiDefaultSubRecord *sub;
    const struct AiDefaultLeafRecord *leaf;
    int32_t index, sound, result, random, row;

    AM_TRACE(0x420ef0);
    if (use_config != 0) {
        record = g_4fe4c0_table[g_currentEntryIndex];
        sub = &record->sub_entries[Rec4fe4c0_FindSubIndexByWord(record, g_game->sub_record_id)];
        leaf = &sub->leaf_entries[Rec4fe4c0Sub_FindIndexByKey(sub, g_game->key)];
        result = arg1 != 0 ? 1 : 3 - (Army0_GetCurPercentOfMax_448ee0() != 0);
        sound = leaf->sound_ids[result];
    } else {
        index = arg1 != 0 ? 0 : 1 + (Army0_GetCurPercentOfMax_448ee0() != 0);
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
uint32_t AM_FASTCALL Obj696eac_AddWrappedTextForKey(uint32_t key, uint32_t volume)
{
    AM_TRACE(0x420fc0);
    uint32_t key_id = key;
    uint32_t result = Audio_StartSoundByIdWithPercentVolume(key, volume);
    uint32_t text = ((struct ObjUntyped *)(key_id))->Table6a5bb8_LookupValueByKey();
    if (text != 0) {
        Obj696eac_AddWrappedText((char *)text, 0);
    }
    return result;
}

/* 0x420ff0 */
int32_t AM_FASTCALL Audio_StartSoundByIdWithPercentVolume(int32_t id, int32_t b)
{
    AM_TRACE(0x420ff0);
    if (g_6a5bac == 0 || id == -1)
        return -1;
    int32_t level = (int32_t)(((struct ObjUntyped *)(4))->Audio_GetCategoryVolume() * (uint32_t)b) / 100;
    if (level == 0)
        return -1;
    int32_t h = Audio_CreateBufferDispatchByFlags(g_4e2114, id, 0, 0x4006);
    if (h != -1) {
        Audio_AddEntry(id, h, 0x4006);
        ((struct ObjUntyped *)(h))->Audio_StartEntryById();
        Audio_SetVolumeFromPercent(h, level, 0);
    }
    return h;
}

/* 0x421080 */
void ObjUntyped::Audio_StartMappedSoundForCode(void)
{
    int32_t n = (int32_t)this;
    AM_TRACE(0x421080);
    int32_t id = -1;
    switch (n) {
    case 7:
        id = 0xff3;
        break;
    case 9:
    case 10:
        switch ((int32_t)lib_rand() % 3) {
        case 0: id = 0x1003; break;
        case 1: id = 0x1001; break;
        default: id = 0x1002; break;
        }
        break;
    }
    if (id != -1) {
        ((struct ObjUntyped *)(id))->Table6a5bb8_LookupValueByKey();
        Audio_StartSoundByIdWithPercentVolume(id, 100);
    }
}
