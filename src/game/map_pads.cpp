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

/* 0x40db10 */
void Map_BuildPadPositions(void)
{
    int32_t pad_index;
    uint32_t cell_index;

    for (pad_index = 0; pad_index < 256; pad_index++) {
        g_padPositions[pad_index].x = 0;
        g_padPositions[pad_index].y = 0;
    }

    if (g_cellPadMasks != 0) {
        for (cell_index = 0; cell_index < g_mapCellCount; cell_index++) {
            uint8_t pad_mask = ((const uint8_t *)g_cellPadMasks)[cell_index];
            if (pad_mask == 0)
                continue;
            for (pad_index = 0; pad_index < 8; pad_index++) {
                if (pad_mask & (1 << pad_index)) {
                    struct PadPosition *e = &g_padPositions[pad_index];
                    if (((struct ObjUntyped *)((int16_t)(e->y >> 4) * (int32_t)g_mapCellWidth
                                  + (int16_t)(e->x >> 4)))->Map_IsCellBlocked() != 0) {
                        e->x = (int16_t)((cell_index % g_mapCellWidth) << 4);
                        e->y = (int16_t)((cell_index / g_mapCellWidth) << 4);
                    }
                }
            }
        }
    }

    if (g_cellPadNumbers != 0) {
        for (cell_index = 0; cell_index < g_mapCellCount; cell_index++) {
            int32_t numbered_pad = ((const uint8_t *)g_cellPadNumbers)[cell_index];
            if (numbered_pad >= 8) {
                struct PadPosition *e = &g_padPositions[numbered_pad];
                if (((struct ObjUntyped *)((int16_t)(e->y >> 4) * (int32_t)g_mapCellWidth
                              + (int16_t)(e->x >> 4)))->Map_IsCellBlocked() != 0) {
                    e->x = (int16_t)((cell_index % g_mapCellWidth) << 4);
                    e->y = (int16_t)((cell_index / g_mapCellWidth) << 4);
                }
            }
        }
    }
}

/* 0x40dc90 */
int32_t AM_FASTCALL Map_ReadPadPosition(int32_t pad_index, void *position_output)
{

    int16_t position_x = ((int16_t *)((uint8_t *)g_padPositionsAddress + pad_index * 4))[0];
    ((int16_t *)position_output)[0] = position_x;
    int16_t position_y = ((int16_t *)((uint8_t *)g_padPositionYTable + pad_index * 4))[0];
    ((int16_t *)position_output)[1] = position_y;

    int32_t status = (position_x == 0) ? -1 : 0;
    return status;
}
