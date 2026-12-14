#include <windows.h>
#include <math.h>
#include <stdarg.h>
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

/* 0x4236d0 */
int Dialog_ShowError(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    crt_vsprintf(g_errorMessage, format, arguments);
    va_end(arguments);
    IDirectDraw_FlipToGDISurface(g_directDraw);
    return imp_MessageBoxA(g_mainFrame->hwnd, g_errorMessage, g_errorDialogTitle, MB_OK);
}

/* 0x423710 */
uint32_t Indicator_Nop(void)
{
    return 0;
}

/* 0x423720 */
uint32_t Net_DrawSlotSampleIndicators(void)
{
    struct NetConnection * obj;
    obj = g_netConnection;
    int32_t count;
    count = obj->slot_count;
    int32_t slot_index;
    slot_index = 1;
    int32_t slot_offset;
    slot_offset = 0x244;
    void * position_x_base;
    position_x_base = g_slotIndicatorX;
    void * position_y_base;
    position_y_base = g_slotIndicatorY;
    void * position_y_origin;
    position_y_origin = (char *)position_y_base - slot_offset;

    if (obj->direct_play == 0) {
        goto	cleanup;
    }
    if (count <= 1) {
        goto	cleanup;
    }

    do {
        int32_t player_id;
        player_id = *(int32_t *)((char *)obj + slot_offset);
        if (player_id != -1) {
            int32_t sample_entry;
            sample_entry = ((struct ObjUntyped *)(player_id))->Net_FindPlayerRecord();
            if (sample_entry == 0) {
                goto	cleanup;
            }
            int32_t sample_average;
            sample_average = ((struct NetPlayerRecord *)(sample_entry))->Net_AverageRoundTrip();
            int32_t sample_band;
            sample_band = 0;
            if (sample_average > 0x2ee) {
                sample_band = 1;
            }
            if (sample_average > 0x4e2) {
                sample_band = 2;
            }
            if (sample_average > 0x6d6) {
                sample_band = 3;
            }
            uint8_t fill_color;
            fill_color = *(uint8_t *)((char *)g_slotSampleColors + sample_band);
            int16_t origin_x;
            origin_x = *(int16_t *)((char *)position_x_base + slot_offset);
            int16_t origin_y;
            origin_y = *(int16_t *)((char *)position_y_origin + slot_offset);
            Display_FillIndicatorRectangles(sample_entry + 0x420, fill_color, origin_x, (unsigned int *)(origin_y));
        }
        slot_index++;
        slot_offset += 4;
    } while (slot_index < count);

cleanup:
    return 0;
}

/* 0x4237f0 */
uint32_t AM_FASTCALL Display_FillIndicatorRectangles(int32_t origin_x, int32_t origin_y, uint32_t fill_color, uint32_t *rectangle_flags)
{
    uint32_t blit_result;
    int32_t rectangle_index;

    if (g_indicatorRectanglesReady == 0)
        Display_InitIndicatorRectangles();

    blit_result = 0;
    for (rectangle_index = 0; rectangle_index < G_INDICATOR_RECTANGLE_COUNT; rectangle_index++) {
        uint32_t fill_flag = rectangle_flags[rectangle_index];

        blit_result = fill_flag;
        if (fill_flag != 0) {
            RECT destination;
            DDBLTFX blit_effects;

            destination.left = origin_x + g_indicatorRectangles[rectangle_index].left;
            destination.top = origin_y + g_indicatorRectangles[rectangle_index].top;
            destination.right = origin_x + g_indicatorRectangles[rectangle_index].right;
            destination.bottom = origin_y + g_indicatorRectangles[rectangle_index].bottom;

            blit_effects.dwSize = sizeof blit_effects;
            if (fill_flag <= 1)
                blit_effects.dwFillColor = fill_color & 0xff;
            else
                blit_effects.dwFillColor = 0xf9;

            blit_result = (uint32_t)IDirectDrawSurface_Blt(g_backSurface, &destination, NULL, NULL,
                                                      DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
        }
    }
    return blit_result;
}

/* 0x4238c0 */
void Display_InitIndicatorRectangles(void)
{

    RECT *rectangles = g_indicatorRectangles;
    int rectangle_index;

    rectangles[0].left = -4;
    rectangles[0].top = -4;
    rectangles[0].right = -2;
    rectangles[0].bottom = 0;
    for (rectangle_index = 1; rectangle_index < 32; rectangle_index++) {
        rectangles[rectangle_index].left = rectangles[rectangle_index - 1].left + 2;
        rectangles[rectangle_index].right = rectangles[rectangle_index].left + 2;
        rectangles[rectangle_index].top = rectangles[rectangle_index - 1].top;
        rectangles[rectangle_index].bottom = rectangles[rectangle_index].top + 4;
    }

    rectangles[32].left = rectangles[31].left + 2;
    rectangles[32].right = rectangles[32].left + 4;
    rectangles[32].top = rectangles[31].top;
    rectangles[32].bottom = rectangles[32].top + 2;
    for (rectangle_index = 33; rectangle_index < 60; rectangle_index++) {
        rectangles[rectangle_index].left = rectangles[rectangle_index - 1].left;
        rectangles[rectangle_index].right = rectangles[rectangle_index].left + 4;
        rectangles[rectangle_index].top = rectangles[rectangle_index - 1].top + 2;
        rectangles[rectangle_index].bottom = rectangles[rectangle_index].top + 2;
    }

    rectangles[60].left = rectangles[59].right - 2;
    rectangles[60].right = rectangles[60].left + 2;
    rectangles[60].top = rectangles[59].top + 2;
    rectangles[60].bottom = rectangles[60].top + 4;
    for (rectangle_index = 61; rectangle_index < 92; rectangle_index++) {
        rectangles[rectangle_index].left = rectangles[rectangle_index - 1].left - 2;
        rectangles[rectangle_index].right = rectangles[rectangle_index].left + 2;
        rectangles[rectangle_index].top = rectangles[rectangle_index - 1].top;
        rectangles[rectangle_index].bottom = rectangles[rectangle_index].top + 4;
    }

    rectangles[92].left = rectangles[91].left - 4;
    rectangles[92].right = rectangles[92].left + 4;
    rectangles[92].top = rectangles[91].top + 2;
    rectangles[92].bottom = rectangles[92].top + 2;
    for (rectangle_index = 93; rectangle_index < G_INDICATOR_RECTANGLE_COUNT; rectangle_index++) {
        rectangles[rectangle_index].left = rectangles[rectangle_index - 1].left;
        rectangles[rectangle_index].right = rectangles[rectangle_index].left + 4;
        rectangles[rectangle_index].top = rectangles[rectangle_index - 1].top - 2;
        rectangles[rectangle_index].bottom = rectangles[rectangle_index].top + 2;
    }

    g_indicatorRectanglesReady = 1;
}
