#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/039_sub_2.h"

/* 0x423040 */
int32_t ObjUntyped::Table4fe4c0_FindRecordByWordId(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x423040);

    int32_t count = g_campaignCount;
    struct AiDefaultRecord **arr = g_4fe4c0_table;
    int32_t idx = 0;
    int32_t found = 0;

    while (idx < count) {
        struct AiDefaultRecord *entry = arr[idx];
        if (entry != NULL) {
            int16_t field_val = (int16_t)entry->record_id;
            if (field_val == (int32_t)arg_1) {
                found = 1;
            }
        }
        idx++;
        if (found) {
            break;
        }
    }

    return found;
}

/* 0x423090 */
int32_t AM_FASTCALL fn_423090(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x423090);
    struct AiDefaultRecord *record = (struct AiDefaultRecord *)arg_1;
    int32_t count = record->field_0x0d0;
    int32_t index = 0;

    while (index < count) {
        struct AiDefaultSubRecord *sub = &record->sub_entries[index];
        if ((uint32_t)(uint16_t)sub->key == arg_2)
            return (int32_t)sub;
        index++;
    }
    return 0;
}

/* 0x423130 */
int32_t Terrain_FindIndex(void)
{
    AM_TRACE(0x423130);

    int32_t ebp;
    ebp = 0;
    int32_t eax;
    eax = 0;
    uint32_t * edi;
    edi = (uint32_t *)a_4b3860;

    while (1) {
        uint8_t * esi;
        esi = (uint8_t *)*edi;
        if (*esi == 0) {
            break;
        }

        uint8_t * ecx;
        ecx = (uint8_t *)g_obj_4e2f59;

        while (1) {
            uint8_t bl;
            bl = ecx[0];
            uint8_t dl;
            dl = bl;
            if (bl != esi[0]) {
                goto	mismatch;
            }
            if (dl == 0) {
                goto	match;
            }
            bl = ecx[1];
            dl = bl;
            if (bl != esi[1]) {
                goto	mismatch;
            }
            ecx += 2;
            esi += 2;
            if (dl == 0) {
                goto	match;
            }
        }

    match:
        ebp = 1;
        break;

    mismatch:
        eax++;
        edi += 1;
    }

    return eax;
}

/* 0x423250 */
uint32_t Rec4fe4c0_GetEntryWord6ByGameStateKeys(void)
{
    AM_TRACE(0x423250);

    uint16_t result;
    result = 0;
    uint32_t eax;
    eax = 0;
    int32_t idx1;
    int32_t idx2;
    int32_t idx3;
    struct AiDefaultRecord *rec;
    struct AiDefaultSubRecord *sub;
    struct AiDefaultLeafRecord *leaf;

    idx1 = ((struct ObjUntyped *)(g_game->record_id))->Table4fe4c0_FindIndexById();
    eax = (uint32_t)idx1;
    if (idx1 == -1)
        goto	done;

    rec = g_4fe4c0_table[idx1];
    if (rec == NULL)
        goto	done;

    idx2 = Rec4fe4c0_FindSubIndexByWord(rec, g_game->sub_record_id);
    eax = (uint32_t)idx2;
    if (idx2 == -1)
        goto	done;

    sub = &rec->sub_entries[idx2];
    if (sub == NULL)
        goto	done;

    idx3 = Rec4fe4c0Sub_FindIndexByKey(sub, g_game->key);
    eax = (uint32_t)idx3;
    if (idx3 == -1)
        goto	done;

    leaf = &sub->leaf_entries[idx3];
    eax = (uint32_t)(size_t)leaf;
    if (leaf == NULL)
        goto	done;

    result = leaf->lookup_result;

done:
    return (eax & 0xffff0000u) | result;
}

/* 0x4232d0 */
uint32_t g_4fe708_Get(void)
{
    AM_TRACE(0x4232d0);
    return g_4fe708;
}
