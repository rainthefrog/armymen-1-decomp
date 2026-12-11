#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"

/* 0x423190 */
int32_t ObjUntyped::Table4fe4c0_FindIndexById(void)
{
    uint32_t key = (uint32_t)this;
    AM_TRACE(0x423190);
    for (int32_t i = 0; i < (int32_t)g_campaignCount; i++)
        if (g_4fe4c0_table[i]->record_id == key)
            return i;
    return -1;
}

/* 0x4231d0 */
int32_t AM_FASTCALL Rec4fe4c0_FindSubIndexByWord(const struct AiDefaultRecord *rec, uint32_t key)
{
    AM_TRACE(0x4231d0);
    if (rec == NULL)
        return -1;
    for (int32_t i = 0; i < 4; i++)
        if (rec->sub_entries[i].key == key)
            return i;
    return -1;
}

/* 0x423210 */
int32_t AM_FASTCALL Rec4fe4c0Sub_FindIndexByKey(const struct AiDefaultSubRecord *sub, uint32_t key)
{
    AM_TRACE(0x423210);
    for (int32_t i = 0; i < 4; i++)
        if (sub->leaf_entries[i].key == key)
            return i;
    return -1;
}

/* 0x4230e0 */
struct AiDefaultLeafRecord * AM_FASTCALL fn_4230e0(struct AiDefaultSubRecord *sub, uint32_t key)
{
    AM_TRACE(0x4230e0);
    for (int32_t i = 0; i < sub->leaf_index_upper_bound; i++)
        if (sub->leaf_entries[i].key == key)
            return &sub->leaf_entries[i];
    return NULL;
}

/* 0x4249e0 */
void ObjUntyped::Audio_StartOrStopSoundOfTable4fe4c0Entry(void)
{
    int32_t flag = (int32_t)this;
    AM_TRACE(0x4249e0);
    int32_t v;
    if (g_game->net_role == 0) {
        int32_t i = ((struct ObjUntyped *)((uint32_t)g_game->record_id))->Table4fe4c0_FindIndexById();
        if (i == -1)
            return;
        struct AiDefaultRecord *rec = g_4fe4c0_table[i];
        struct AiDefaultSubRecord *sub = &rec->sub_entries[Rec4fe4c0_FindSubIndexByWord(rec, (uint32_t)g_game->sub_record_id)];
        struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[Rec4fe4c0Sub_FindIndexByKey(sub, (uint32_t)g_game->key)];
        v = leaf->sound_table[Global4e2118_Get_403700()];
    } else {
        int32_t i = Terrain_FindIndex();
        if (i == -1 || g_4fe4c0_table[i] == NULL)
            return;
        v = g_4fe4c0_table[i]->sound_id;
    }
    if (flag != 0)
        ((struct ObjUntyped *)(v))->Audio_StopEntryAndKillLinkedById_403440();
    else
        Audio_StartSoundByIdAndFlags(v, 0x808, 0);
}
