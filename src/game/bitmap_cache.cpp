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

/* 0x4125b0 */
uint32_t BitmapCache_Nop1(void)
{
    return 0;
}

/* 0x4125c0 */
uint32_t Bitmap_ClearCache(void)
{
    memset(g_bitmapCache, 0, 0x6400);
    return 0;
}

/* 0x4125e0 */
uint32_t BitmapCache_Nop2(void)
{
    return 0;
}

/* 0x4125f0 */
void Sprite::Obj_SetHalfExtentsFromSize(void)
{
    struct Sprite * object = this;

    if (object != NULL) {
        int32_t top = object->rect_top;
        int32_t right = object->rect_right;

        int32_t half_top = (top - (top >> 31)) >> 1;
        int32_t half_right = (right - (right >> 31)) >> 1;

        uint32_t *bottom_address = (uint32_t *)&object->rect_bottom;
        uint32_t packed_coordinates = *bottom_address;
        packed_coordinates = (packed_coordinates & 0xFFFF0000) | ((uint16_t)half_top);
        packed_coordinates = (packed_coordinates & 0x0000FFFF) | (((uint16_t)half_right) << 16);
        *bottom_address = packed_coordinates;
    }
}
