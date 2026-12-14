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

/* 0x43b2c0 */
uint32_t ObjUntyped::Grid_IsCellAtTraceThreshold(void)
{
    int32_t cell_index = (int32_t)this;
    uint8_t cell_trace_value = *(uint8_t *)(cell_index + g_cellMaxObjectWeights);
    int32_t trace_threshold = (int32_t)g_cellTraceThreshold;
    uint32_t cell_blocks_trace = ((int32_t)cell_trace_value >= trace_threshold);
    return cell_blocks_trace;
}

/* 0x43b2e0 */
int32_t AM_FASTCALL Weapon_CheckRangeAndLine(struct Weapon *active_weapon, struct ObjectHeader *firing_object, uint32_t aim_cell)
{
    int32_t weapon_type;
    int32_t maximum_range;
    int32_t minimum_range;
    int32_t target_distance;
    uint32_t line_cells[1000];
    int32_t line_blocked;
    uint32_t line_cell_count;
    int32_t line_cell_index;

    weapon_type = active_weapon->type;
    maximum_range = (int32_t)((struct ObjUntyped *)(firing_object))->Object_GetWeaponRange();
    minimum_range = ((struct ObjUntyped *)(weapon_type))->Weapon_GetMinRange();
    target_distance = (int32_t)((uint32_t)Map_ApproximateCellDistance((uint32_t)firing_object->cell_index, aim_cell) << 4);

    if (target_distance > maximum_range) {
        return -1;
    }
    if (target_distance < minimum_range) {
        return -2;
    }
    if (weapon_type == WEAPON_GRENADE || weapon_type == WEAPON_MORTAR) {
        return 1;
    }

    g_cellTraceThreshold = (uint32_t)((struct ObjectHeader *)(firing_object))->Object_ClassifyActionState();

    line_blocked = 0;
    line_cell_count = Grid_TraceLineCells((uint32_t)firing_object->cell_index, aim_cell, line_cells);
    line_cell_index = (int32_t)(line_cell_count - 1U);
    if (line_cell_index > 1) {
        do {
            if (((struct ObjUntyped *)((int32_t)line_cells[line_cell_index]))->Grid_IsCellAtTraceThreshold() != 0) {
                line_blocked = 1;
                break;
            }
            line_cell_index--;
        } while (line_cell_index > 1);
    }

    if (line_blocked == 1) {
        line_blocked = 0;
        line_cell_count = Grid_TraceLineCells(aim_cell, (uint32_t)firing_object->cell_index, line_cells);
        line_cell_index = (int32_t)(line_cell_count - 1U);
        if (line_cell_index > 1) {
            do {
                if (((struct ObjUntyped *)((int32_t)line_cells[line_cell_index]))->Grid_IsCellAtTraceThreshold() != 0) {
                    line_blocked = 1;
                    break;
                }
                line_cell_index--;
            } while (line_cell_index > 1);
        }
    }

    return (line_blocked != 1) ? 1 : 0;
}

/* 0x43b430 */
uint32_t Grid_AllocateCellBuffer(void)
{

    uint32_t cell_count = g_cellListStride * (uint32_t)g_footprintGridStride;
    g_cellBufferCount = cell_count;
    uint32_t buffer_size = cell_count + cell_count;

    uint32_t cell_buffer = lib_malloc(buffer_size);
    g_cellListBuffer = cell_buffer;

    if (cell_buffer != 0) {
        uint32_t whole_word_count = buffer_size >> 2;
        if (whole_word_count != 0) {
            memset((void *)cell_buffer, 0, whole_word_count * 4);
        }
        uint32_t trailing_byte_count = buffer_size & 3;
        if (trailing_byte_count != 0) {
            memset((void *)(cell_buffer + (whole_word_count * 4)), 0, trailing_byte_count);
        }
    }

    Grid_BuildLineStepTables();
    return 1;
}
