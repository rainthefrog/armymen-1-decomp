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

#include "hybrid/029_misc_418b10.h"

/* 0x418b10 */
uint32_t Pal_BuildNearestColourRemapTables(void)
{
    AM_TRACE(0x418b10);
    struct PaletteRemapRecord *rec = &g_4b2d18_records;
    struct ColourRefEntry *entries = &g_4ab6bc_entries;
    uint32_t eax = 0;

    do {
        uint8_t *table = rec->output_table;

        for (uint32_t i = 0; i < 0x100; i++) {
            table[i] = 0;
        }

        if (rec->entry_count != 0) {
            uint32_t esi = 0;
            do {
                uint32_t idx = (uint32_t)rec->base_index + esi;
                uint32_t colour = ((uint32_t)entries[idx].blue << 16)
                                | ((uint32_t)entries[idx].green << 8)
                                | (uint32_t)entries[idx].red;
                eax = Pal_NearestIndex_405610(g_backSurface, colour);
                table[esi + 1] = (uint8_t)eax;
                esi++;
            } while (esi < rec->entry_count);
        }

        eax = rec->entry_count;
        if (eax < 0xff) {
            do {
                table[eax + 1] = (uint8_t)eax;
                eax++;
            } while (eax < 0xff);
        }

        rec++;
    } while ((uint8_t *)&rec->entry_count < (uint8_t *)a_4b2d3a);

    return eax;
}

/* 0x418ba0 */
uint32_t ObjUntyped::Table4f75e8_GetEntry_418ba0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x418ba0);
    return (unsigned int)(((uint32_t **)a_4f75e8)[arg_1]);
}

/* 0x418bb0 */
uint32_t ObjUntyped::Obj4b4188_GetArray218Entry_418bb0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x418bb0);
    return ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(arg_1);
}

/* 0x418bc0 */
uint32_t Obj4b4188_FillTable4f75e8FromArray218Slots_418bc0(void)
{
    AM_TRACE(0x418bc0);

    uint32_t *dst = (uint32_t *)a_4f75e8;
    const uint32_t *table = (const uint32_t *)a_4b2d1c;
    int32_t next_idx = 0;
    int32_t slot = 0;
    uint32_t val = 0;

    for (slot = 0; slot < 4; slot++) {
        int32_t idx = (int32_t)((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(slot);
        if (idx == -1) {
            idx = next_idx;
            next_idx++;
            uint32_t key = ((struct NetConnection *)(g_obj_4b4188))->Obj_GetField240ByIndex_427060(slot);
            ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_SetSlots_426fe0(key, idx);
        } else if (idx == next_idx) {
            next_idx++;
        }
        val = table[idx * 2];
        dst[slot] = val;
    }

    return val;
}

/* 0x418c20 */
int32_t Load_RunUnitInitStagesOnce(void)
{
    AM_TRACE(0x418c20);
    if (g_unitInitStagesDone == 0) {
        Pal_BuildNearestColourRemapTables();
        if (Units_InitSprites() == 0) {
            Progress_DrawBar_441990(0x2ee0, 0x4e20);
            if (Vehicles_Init() != 0) {
                Progress_DrawBar_441990(0x332c, 0x4e20);
                if (Buf6968ac_AllocZeroed() != 0) {
                    Progress_DrawBar_441990(0x3908, 0x4e20);
                    g_unitInitStagesDone = 1;
                }
            }
        }
    }
    return g_unitInitStagesDone;
}

/* 0x418c90 */
uint32_t PlayState_ReleaseTable4fdfd8AndPtrs4f72b0(void)
{
    AM_TRACE(0x418c90);
    Table4fdfd8_ReleaseAllAndAnimSeqs();
    Ptrs4f72b0_ReleaseAll();
    g_unitInitStagesDone = 0;
    return 0;
}
