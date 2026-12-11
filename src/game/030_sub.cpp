#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/030_sub.h"

/* 0x418cb0 */
uint32_t List4fe4c0_MarkCurrentEntryAndTestIsLast(void)
{
    AM_TRACE(0x418cb0);

    uint32_t edx = g_subRecordIndex * 63;
    edx = edx * 16;

    struct AiDefaultRecord *rec = g_4fe4c0_table[g_currentEntryIndex];

    struct AiDefaultSubRecord *sub = &rec->sub_entries[g_subRecordIndex];

    sub->leaf_entries[g_leafEntryIndex].entry_status_code = 3;

    int32_t esi = sub->leaf_index_upper_bound;

    int32_t edx2 = (int32_t)(g_leafEntryIndex + 1);

    if (edx2 < esi) {
        return 0;
    }
    return 1;
}

/* 0x418d10 */
uint32_t Table4fe4c0_GetAt4fe71c_418d10(void)
{
    AM_TRACE(0x418d10);
    return ((uint32_t *)a_4fe4c0)[g_currentEntryIndex];
}

/* 0x418d20 */
int32_t List4fe4c0_GetCurrentSubRecord(void)
{
    AM_TRACE(0x418d20);
    int32_t v0 = g_subRecordIndex;
    int32_t v1 = g_currentEntryIndex;
    int32_t v2 = v0;
    v2 = v2 << 6;
    v2 = v2 - v0;
    int32_t v3 = ((int32_t *)a_4fe4c0)[v1];
    v2 = v2 << 4;
    int32_t result = v3 + v2 + 0xd4;
    return result;
}

/* 0x418d50 */
int32_t List4fe4c0_GetCurrentEntryPtr(void)
{
    AM_TRACE(0x418d50);
    int32_t v0 = g_subRecordIndex;
    int32_t v1 = g_currentEntryIndex;
    int32_t v2 = v0;
    v2 = v2 << 6;
    v2 = v2 - v0;
    struct AiDefaultRecord *v3 = g_4fe4c0_table[v1];
    v2 = v2 << 4;
    int32_t v4 = g_leafEntryIndex;
    int32_t v5 = v4 + (v4 << 2);
    int32_t v6 = v5 + (v5 << 2);
    int32_t result = (int32_t)v3 + v2 + (v6 << 3) + 0x1a4;
    return result;
}

/* 0x418d90 */
uint32_t ObjUntyped::Game_SetStateThreeAndSaveAsf_418d90(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x418d90);
    uint32_t *ecx = (uint32_t *)arg_1;
    if (g_game->running_from_cdrom == 0) {
        *ecx = 3;
        g_6a6488_Get();
        uint16_t cx = ecx[2];
        uint32_t edx = g_game->record_id;
        SaveAsf(cx, 0, edx, 0);
    }
    return 0;
}

/* 0x418dd0 */
uint32_t AiDefaultLeafRecord::SetField0To5SaveAsfUnlessGameField94_418dd0(void)
{
    struct AiDefaultLeafRecord * leaf = this;
    AM_TRACE(0x418dd0);

    struct Game *game = g_game;
    if (game->running_from_cdrom == 0) {
        leaf->entry_status_code = 5;
        int32_t row = (int32_t)g_6a6488_Get();
        uint16_t key = leaf->key;
        uint16_t val = (uint16_t)g_game->record_id;
        return SaveAsf(row, val, key, 0);
    }
    return (uint32_t)(uintptr_t)game;
}

/* 0x418e10 */
uint32_t List4fe4c0_AdvanceToNextEntry(void)
{
    AM_TRACE(0x418e10);
    struct AiDefaultSubRecord *sub = (struct AiDefaultSubRecord *)(uintptr_t)List4fe4c0_GetCurrentSubRecord();
    ((struct ObjUntyped *)((void *)(uintptr_t)List4fe4c0_GetCurrentEntryPtr()))->Game_SetStateThreeAndSaveAsf_418d90();

    uint32_t advanced = 0;
    uint32_t next = g_leafEntryIndex + 1u;
    if ((int32_t)next < sub->leaf_index_upper_bound) {
        g_leafEntryIndex = next;
        struct AiDefaultLeafRecord *leaf = (struct AiDefaultLeafRecord *)(
            (uintptr_t)sub + offsetof(struct AiDefaultSubRecord, leaf_entries) +
            next * sizeof(struct AiDefaultLeafRecord));
        if (leaf != NULL && leaf->key != 0) {
            g_game->key = leaf->key;
            if (leaf->entry_status_code == 0)
                leaf->entry_status_code = 5;
            Globals4fdfb8_SetValuesKeepingPrevious(-1, -1, (int32_t)g_leafEntryIndex);
            advanced = 1;
        }
    }

    int32_t row = (int32_t)g_6a6488_Get();
    uint16_t key = (uint16_t)g_game->key;
    uint16_t value = (uint16_t)g_game->record_id;
    SaveAsf(row, value, key, 0);
    return advanced;
}

/* 0x418eb0 */
uint32_t List4fe4c0_AdvanceToNextEntryAndSaveAsf(void)
{
    AM_TRACE(0x418eb0);

    uint32_t advanced = 0;
    struct AiDefaultRecord *rec = (struct AiDefaultRecord *)Table4fe4c0_GetAt4fe71c_418d10();
    struct AiDefaultSubRecord *cur_sub = (struct AiDefaultSubRecord *)List4fe4c0_GetCurrentSubRecord();
    struct AiDefaultLeafRecord *cur_leaf = (struct AiDefaultLeafRecord *)List4fe4c0_GetCurrentEntryPtr();

    cur_sub->entry_status_code = 3;
    ((struct ObjUntyped *)(cur_leaf))->Game_SetStateThreeAndSaveAsf_418d90();

    int32_t next_idx = (int32_t)(g_subRecordIndex + 1u);
    if (next_idx < rec->field_0x0d0) {
        g_subRecordIndex = (uint32_t)next_idx;
        g_leafEntryIndex = 0;

        struct AiDefaultSubRecord *next_sub = &rec->sub_entries[next_idx];
        if (next_sub != NULL && next_sub->key != 0) {
            g_game->sub_record_id = next_sub->key;
            next_sub->entry_status_code = 5;

            struct AiDefaultLeafRecord *next_leaf = &next_sub->leaf_entries[g_leafEntryIndex];
            g_game->key = next_leaf->key;
            if (next_leaf->entry_status_code == 0) {
                next_leaf->entry_status_code = 5;
            }

            Globals4fdfb8_SetValuesKeepingPrevious(-1, (int32_t)g_subRecordIndex, (int32_t)g_leafEntryIndex);
            advanced = 1;
        }
    }

    int32_t row = (int32_t)g_6a6488_Get();
    SaveAsf(row, (uint16_t)g_game->record_id, (uint16_t)g_game->key, 0);
    return advanced;
}

/* 0x418f90 */
uint32_t List4fe4c0_AdvanceToNextRecord(void)
{
    AM_TRACE(0x418f90);

    struct AiDefaultRecord *current = (struct AiDefaultRecord *)Table4fe4c0_GetAt4fe71c_418d10();
    struct AiDefaultSubRecord *current_sub =
        (struct AiDefaultSubRecord *)List4fe4c0_GetCurrentSubRecord();
    struct AiDefaultLeafRecord *current_leaf =
        (struct AiDefaultLeafRecord *)List4fe4c0_GetCurrentEntryPtr();
    uint32_t advanced = 0;

    current->field_0x000 = 3;
    current_sub->entry_status_code = 3;
    ((struct ObjUntyped *)(current_leaf))->Game_SetStateThreeAndSaveAsf_418d90();

    uint32_t next_index = g_currentEntryIndex + 1u;
    if ((int32_t)next_index < (int32_t)g_campaignCount) {
        struct AiDefaultRecord *next = g_4fe4c0_table[(int32_t)next_index];
        g_currentEntryIndex = next_index;
        g_subRecordIndex = 0;
        g_leafEntryIndex = 0;

        if (next != NULL) {
            uint16_t key = next->record_id;
            if (key != 0) {
                g_game->record_id = key;
                next->field_0x000 = 5;

                struct AiDefaultSubRecord *sub = &next->sub_entries[g_subRecordIndex];
                g_game->sub_record_id = sub->key;
                sub->entry_status_code = 5;

                struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[g_leafEntryIndex];
                g_game->key = leaf->key;
                if (leaf->entry_status_code == 0)
                    leaf->entry_status_code = 5;

                Globals4fdfb8_SetValuesKeepingPrevious((int32_t)g_currentEntryIndex,
                                                      (int32_t)g_subRecordIndex,
                                                      (int32_t)g_leafEntryIndex);
                advanced = 1;
            }
        }
    }

    int32_t row = (int32_t)g_6a6488_Get();
    struct Game *game = g_game;
    SaveAsf(row, (uint16_t)game->record_id, (uint16_t)game->key, 0);
    return advanced;
}

/* 0x4190b0 */
void AM_FASTCALL Globals4fdfb8_SetValuesKeepingPrevious(int32_t a, int32_t b, int32_t c)
{
    AM_TRACE(0x4190b0);
    if (a != -1) {
        uint32_t old = g_4fdfb8;
        g_4fdfb8 = (uint32_t)a;
        g_4fdfc4 = old;
    }
    if (b != -1) {
        uint32_t old = g_4fdfbc;
        g_4fdfbc = (uint32_t)b;
        g_4fdfc8 = old;
    }
    if (c != -1) {
        uint32_t old = g_4fdfc0;
        g_4fdfc0 = (uint32_t)c;
        g_4fdfcc = old;
    }
}

/* 0x419100 */
uint32_t AM_FASTCALL fn_419100(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x419100);
    g_4fdfb8 = arg_1;
    g_4fdfbc = arg_2;
    g_4fdfc0 = arg_3;
    return 0;
}

/* 0x419120 */
uint32_t List4fe4c0_ReadCurrentEntry_419120(void)
{
    AM_TRACE(0x419120);

    uint32_t eax = (uint32_t)(uintptr_t)g_game;
    if (g_game->net_role != 0) {
        return eax & 0xffffff00u;
    }

    uint32_t entry_ptr = (uint32_t)List4fe4c0_GetCurrentEntryPtr();
    struct AiDefaultRecord *entry = (struct AiDefaultRecord *)(uintptr_t)entry_ptr;
    return (entry_ptr & 0xffffff00u) |
           ((uint32_t)entry->record_id & 0xffu);
}

/* 0x419140 */
void List4fe4c0_SelectLastFlaggedSubRecordAndEntry(void)
{
    AM_TRACE(0x419140);
    struct AiDefaultRecord *rec = g_4fe4c0_table[g_currentEntryIndex];
    int32_t sub_index;
    int32_t current_leaf;

    if (rec == NULL || rec->field_0x0d0 <= 0)
        return;

    current_leaf = (int32_t)g_4fdfc0;
    for (sub_index = 0; sub_index < rec->field_0x0d0; sub_index++) {
        struct AiDefaultSubRecord *sub = &rec->sub_entries[sub_index];

        if ((sub->entry_status_code & 5U) == 5U) {
            struct Game *game;

            if (sub_index != (int32_t)g_4fdfbc)
                g_4fdfc8 = g_4fdfbc;
            game = g_game;
            g_4fdfbc = (uint32_t)sub_index;
            game->sub_record_id = sub->key;
            current_leaf = (int32_t)g_4fdfc0;
            g_subRecordIndex = g_4fdfbc;
        }

        if (sub->leaf_index_upper_bound > 0) {
            int32_t leaf_index;
            for (leaf_index = 0; leaf_index < sub->leaf_index_upper_bound; leaf_index++) {
                struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[leaf_index];

                if ((leaf->entry_status_code & 5U) == 5U) {
                    struct Game *game;

                    if (leaf_index != current_leaf)
                        g_4fdfcc = (uint32_t)current_leaf;
                    game = g_game;
                    g_4fdfc0 = (uint32_t)leaf_index;
                    game->key = leaf->key;
                    current_leaf = (int32_t)g_4fdfc0;
                    g_leafEntryIndex = g_4fdfc0;
                }
            }
        }
    }
}

/* 0x419230 */
uint32_t UpdateStatesAndSaveAsf_419230(void)
{
    AM_TRACE(0x419230);
    struct AiDefaultRecord *rec = g_4fe4c0_table[g_4fdfc4];
    struct AiDefaultSubRecord *sub;
    struct AiDefaultLeafRecord *leaf;
    uint32_t row;

    if (g_4fdfc4 != g_4fdfb8)
        rec->field_0x000 = 3;
    sub = &rec->sub_entries[g_4fdfc8];
    if (g_4fdfc8 != g_4fdfbc)
        sub->entry_status_code = 3;
    leaf = &sub->leaf_entries[g_4fdfcc];
    if (g_4fdfcc != g_4fdfc0)
        ((struct ObjUntyped *)(leaf))->Game_SetStateThreeAndSaveAsf_418d90();

    rec = g_4fe4c0_table[g_4fdfb8];
    if (rec->field_0x000 == 0)
        rec->field_0x000 = 5;
    sub = &rec->sub_entries[g_4fdfbc];
    if (sub->entry_status_code == 0)
        sub->entry_status_code = 5;
    leaf = &sub->leaf_entries[g_4fdfc0];
    if (leaf->entry_status_code == 0)
        leaf->entry_status_code = 5;

    g_game->record_id = rec->record_id;
    g_game->sub_record_id = sub->key;
    g_game->key = leaf->key;
    g_currentEntryIndex = g_4fdfb8;
    g_subRecordIndex = g_4fdfbc;
    g_leafEntryIndex = g_4fdfc0;
    row = g_6a6488_Get();
    return SaveAsf(row, (uint16_t)g_game->record_id,
                   (uint16_t)g_game->key, 0);
}

/* 0x419370 */
uint32_t ObjUntyped::List4fe4c0_SelectRecordById(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x419370);
    uint32_t result = ((struct ObjUntyped *)(arg_1))->Table4fe4c0_FindIndexById();
    g_4fdfb8 = result;
    g_game->record_id = arg_1;
    g_currentEntryIndex = result;
    return result;
}

/* 0x4193a0 */
uint32_t ObjUntyped::List4fe4c0_SelectSubRecordById(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4193a0);
    uint32_t v0 = g_4fdfb8;
    struct AiDefaultRecord *v1 = g_4fe4c0_table[v0];
    uint32_t v2 = Rec4fe4c0_FindSubIndexByWord(v1, arg_1);
    g_4fdfbc = v2;
    g_game->sub_record_id = arg_1;
    g_subRecordIndex = v2;
    return v2;
}

/* 0x4193e0 */
uint32_t ObjUntyped::Rec4fe4c0Sub_SetIndexByKey_4193e0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4193e0);
    uint32_t v = g_subRecordIndex;
    uint32_t idx = (v << 6) - v;
    idx <<= 4;
    const struct AiDefaultSubRecord *sub = (const struct AiDefaultSubRecord *)(((const struct AiDefaultRecord **)a_4fe4c0)[g_currentEntryIndex]);
    uint32_t result = Rec4fe4c0Sub_FindIndexByKey(sub, arg_1);
    g_4fdfc0 = result;
    g_game->key = arg_1;
    g_leafEntryIndex = result;
    return result;
}
