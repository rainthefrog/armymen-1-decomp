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

/* 0x43b190 */
int32_t AM_FASTCALL Map_GetCellIndexFromPixels(int32_t pixel_x, int32_t pixel_y)
{
    int32_t cell_index = pixel_y;
    int32_t edx = 0;
    uint16_t map_width = g_mapCellWidth;
    cell_index >>= 4;
    cell_index *= map_width;
    pixel_x >>= 4;
    cell_index += pixel_x;
    return cell_index;
}

/* 0x43b1b0 */
uint32_t ObjUntyped::Map_DrawCellMarker(void)
{
    uint32_t cell_index = (uint32_t)this;
    uint32_t right;
    uint32_t left;
    uint32_t top;
    uint32_t bottom;
    uint32_t packed_origin;
    uint16_t temp1;
    uint16_t temp2;
    uint32_t map_width;
    uint32_t cell_row;
    uint32_t cell_column;
    uint32_t layer_index;
    uint32_t layer_row;
    int32_t viewport_x;
    int32_t viewport_y;

    map_width = g_mapCellWidth;
    if (map_width == 0) {
        map_width = 1;
    }

    layer_index = cell_index / map_width;
    cell_row = cell_index % map_width;

    layer_row = layer_index / map_width;
    cell_column = layer_index % map_width;

    packed_origin = cell_row << 4;
    bottom = cell_column << 4;

    top = layer_row;

    ((struct ObjUntyped *)(&packed_origin))->Point_SubtractViewportOrigin();

    viewport_x = (int32_t)(packed_origin & 0xffff);
    viewport_y = (int32_t)(bottom & 0xffff);

    left = viewport_x - 5;
    right = viewport_x + 5;
    top = viewport_y - 5;
    bottom = viewport_y + 5;

    Surface_FillPrimaryRect((const struct tagRECT *)(&left), 0xffffff);

    return right;
}

/* 0x43b220 */
uint32_t AM_FASTCALL Map_DrawMarkerAtCoordinates(int16_t map_x, int16_t map_y)
{
    {
        int16_t marker_x = map_x;
        int16_t marker_y = map_y;
        ((struct ObjUntyped *)(&marker_x))->Point_SubtractViewportOrigin();
    }
    {
        struct tagRECT rect;
        int16_t marker_x = map_x;
        int16_t marker_y = map_y;
        rect.left = marker_x - 5;
        rect.top = marker_y - 5;
        rect.right = marker_x + 5;
        rect.bottom = marker_y + 5;
        Surface_FillPrimaryRect(&rect, 0xffffff);
    }
    return 0;
}

/* 0x43b270 */
uint32_t AM_STDCALL Map_DrawMarkerAtPackedPoint(uint32_t packed_point)
{
    struct tagRECT rect;
    ((struct ObjUntyped *)(&rect))->Point_SubtractViewportOrigin();
    int16_t x = (int16_t)(packed_point & 0xFFFF);
    int16_t y = (int16_t)((packed_point >> 16) & 0xFFFF);
    rect.left = x - 5;
    rect.top = y - 5;
    rect.right = x + 5;
    rect.bottom = y + 5;
    Surface_FillPrimaryRect(&rect, 0xffffff);
    return 0;
}
