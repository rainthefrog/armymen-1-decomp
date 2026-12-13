#include <windows.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x43e2f0 */
void Grid_BuildLineStepTables(void)
{
    uint32_t origin_cell;
    int16_t *build_buffer;
    int16_t *step_cursor;
    int32_t line_step_radius;
    int32_t column_delta;
    uint32_t total_step_count = 0;
    uint32_t buffer_size;
    int16_t *line_step_buffer;

    origin_cell = ((uint32_t)g_mapCellWidth + 1U) * 100U;

    {
        uint32_t radius_plus_one = g_lineStepRadius + 1U;
        uint32_t scaled_radius_squared = (radius_plus_one * radius_plus_one) << 2;
        g_lineStepTableCapacity = (uint32_t)((int32_t)scaled_radius_squared / 2);
    }

    build_buffer = (int16_t *)(uintptr_t)lib_malloc(0x53020U);
    step_cursor = build_buffer;
    line_step_radius = (int32_t)g_lineStepRadius;
    column_delta = (int32_t)(-(uint32_t)line_step_radius);

    if (column_delta <= line_step_radius) {
        do {
            int32_t row_delta = 0;
            if (line_step_radius >= 0) {
                do {
                    uint32_t map_cell_width = (uint32_t)g_mapCellWidth;
                    uint32_t target_cell = (uint32_t)row_delta * map_cell_width + (uint32_t)column_delta + origin_cell;
                    if (target_cell > origin_cell) {
                        uint32_t origin_row = origin_cell / map_cell_width;
                        uint32_t target_row = target_cell / map_cell_width;
                        uint32_t target_column = target_cell % map_cell_width;
                        uint32_t origin_column = origin_cell % map_cell_width;
                        uint32_t index = target_column
                            + ((target_row - origin_row) * ((uint32_t)line_step_radius + 1U)) * 2U
                            - origin_column
                            + (uint32_t)line_step_radius;
                        int32_t line_step_count;

                        ((uint32_t *)g_lineStepListOffsets)[index] = total_step_count;
                        line_step_count = Grid_BuildLineStepDeltas(origin_cell, target_cell, step_cursor);
                        line_step_radius = (int32_t)g_lineStepRadius;
                        total_step_count += (uint32_t)line_step_count;
                        step_cursor += line_step_count;
                    }
                    row_delta = (int32_t)((uint32_t)row_delta + 1U);
                } while (row_delta <= line_step_radius);
            }
            column_delta = (int32_t)((uint32_t)column_delta + 1U);
        } while (column_delta <= line_step_radius);
    }

    buffer_size = total_step_count * 2U + 4U;
    line_step_buffer = (int16_t *)(uintptr_t)lib_malloc(buffer_size);
    g_lineStepDeltas = (uint32_t)(uintptr_t)line_step_buffer;
    memcpy(line_step_buffer, build_buffer, buffer_size);
    lib_free(build_buffer);
}

/* 0x43e440 */
int32_t AM_FASTCALL Grid_BuildLineStepDeltas(uint32_t origin_cell, uint32_t target_cell, int16_t *step_deltas)
{

    uint32_t map_cell_width = g_mapCellWidth;
    uint32_t origin_column = origin_cell % map_cell_width;
    uint32_t origin_row = origin_cell / map_cell_width;
    uint32_t target_column = target_cell % map_cell_width;
    uint32_t target_row = target_cell / map_cell_width;

    if (origin_cell == target_cell) {
        step_deltas[0] = 0;
        return 1;
    }

    int32_t column_delta = (int32_t)(target_column - origin_column);
    int32_t row_delta = (int32_t)(target_row - origin_row);
    int32_t absolute_column_delta = (column_delta < 0) ? (int32_t)(-(uint32_t)column_delta) : column_delta;
    int32_t absolute_row_delta = (row_delta < 0) ? (int32_t)(-(uint32_t)row_delta) : row_delta;

    uint32_t previous_cell = origin_cell;
    int32_t step_count = 0;

    if (absolute_column_delta >= absolute_row_delta) {
        int32_t column_step = (column_delta > 0) ? 1 : -1;
        if (absolute_column_delta >= 1) {
            uint32_t current_column = origin_column;
            uint32_t minor_axis_accumulator = 0;
            step_count = absolute_column_delta;
            for (int32_t i = 0; i < absolute_column_delta; i++) {
                current_column += (uint32_t)column_step;
                minor_axis_accumulator += (uint32_t)row_delta;
                uint32_t current_cell = ((uint32_t)((int32_t)minor_axis_accumulator / absolute_column_delta) + origin_row) * (uint32_t)g_mapCellWidth + current_column;
                step_deltas[i] = (int16_t)(current_cell - previous_cell);
                previous_cell = current_cell;
            }
        }
    } else {
        int32_t row_step = (row_delta > 0) ? 1 : -1;
        if (absolute_row_delta >= 1) {
            uint32_t current_row = origin_row;
            uint32_t minor_axis_accumulator = 0;
            step_count = absolute_row_delta;
            for (int32_t i = 0; i < absolute_row_delta; i++) {
                minor_axis_accumulator += (uint32_t)column_delta;
                current_row += (uint32_t)row_step;
                uint32_t current_cell = (uint32_t)((int32_t)minor_axis_accumulator / absolute_row_delta) + origin_column + (uint32_t)g_mapCellWidth * current_row;
                step_deltas[i] = (int16_t)(current_cell - previous_cell);
                previous_cell = current_cell;
            }
        }
    }

    step_deltas[step_count - 1] = 0;
    return step_count + 1;
}

/* 0x43e5d0 */
uint32_t Grid_FreeLineStepBuffer(void)
{
    uint32_t *line_buffer_slot = &g_lineStepDeltas;
    if (*line_buffer_slot) {
        lib_free((void *)*line_buffer_slot);
        *line_buffer_slot = 0;
    }
    return 0;
}
