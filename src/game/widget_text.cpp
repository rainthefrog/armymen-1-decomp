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

/* 0x45ce30 */
int32_t ObjUntyped::Widget_GetOrigin(void)
{
    int32_t group = (int32_t)this;
    return group + 0xa8;
}

/* 0x45ce40 */
uint32_t AM_FASTCALL Widget_SetText(struct Widget *group, char *text_source)
{
    uint32_t error_status = 1U;
    uint32_t text_length;
    int16_t text_extent[2];

    if (text_source == NULL) {
        return 0U;
    }

    text_length = (uint32_t)strlen(text_source);
    if (text_length > 0x40U) {
        text_length = 0x40U;
    }

    if (((struct ObjUntyped *)((uint32_t)(uintptr_t)text_source))->Resource_IsIntegerId() != 0U) {
        group->text_resource_id = (uint32_t)(uintptr_t)text_source;
        if (imp_LoadStringA((HINSTANCE)(uintptr_t)g_moduleHandle, (UINT)(uintptr_t)text_source,
                            &group->text[0], 0x40) == 0) {
            return error_status;
        }
    } else {
        if (text_length != 0U) {
            memcpy(&group->text[0], text_source,
                   (size_t)strlen(text_source) + 1U);
        }
        group->text[text_length] = 0;
    }

    if ((group->flags & 0x40000000U) != 0U) {
        text_extent[0] = 0;
        text_extent[1] = 0;
        if (Text_MeasureOnPrimary(&group->text[0], &text_extent[0],
                      (int32_t)group->font_index) != 0) {
            return error_status;
        }
        group->text_x = (int16_t)(((int32_t)group->box_width -
                                          (int32_t)text_extent[0]) / 2 +
                                         (int32_t)group->origin_x);
    }

    group->needs_redraw = 1U;
    return 0U;
}

/* 0x45cf50 */
int32_t ObjUntyped::Widget_GetText(void)
{
    int32_t group = (int32_t)this;
    return group + 0xc0;
}

/* 0x45cf60 */
uint32_t AM_FASTCALL Widget_SetTextOffset(struct Widget *group, void *text_offset)
{
    int16_t val0 = group->origin_x;
    int16_t val1 = group->origin_y;
    int16_t *offset_pair = (int16_t *)text_offset;
    group->text_x = val0 + offset_pair[0];
    group->text_y = val1 + offset_pair[1];
    return 0;
}

/* 0x45cf90 */
int32_t ObjUntyped::Widget_GetTextPosition(void)
{
    int32_t group = (int32_t)this;
    return group + 0xac;
}

/* 0x45cfa0 */
uint32_t AM_FASTCALL Widget_SetFontIndex(struct Widget *group, uint32_t font_index)
{
    group->font_index = font_index;
    return 0;
}

/* 0x45cfb0 */
uint32_t Widget::GetFontIndex(void)
{
    struct Widget * group = this;
    return group->font_index;
}

/* 0x45cfc0 */
uint32_t AM_FASTCALL Widget_SetBackgroundColorIndex(struct Widget *group, uint32_t background_colour_index)
{
    group->background_color_index = background_colour_index;
    return 0;
}
