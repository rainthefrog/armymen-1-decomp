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

/* 0x45cfd0 */
uint32_t Widget::Widget_GetBackgroundColorIndex(void)
{
    struct Widget * widget = this;
    return widget->background_color_index;
}

/* 0x45cfe0 */
uint32_t AM_FASTCALL Widget_SetTextColorIndex(struct Widget *widget, uint32_t value)
{
    widget->text_color_index = value;
    return 0;
}

/* 0x45cff0 */
uint32_t Widget::Widget_GetTextColorIndex(void)
{
    struct Widget * widget = this;
    return widget->text_color_index;
}

/* 0x45d000 */
uint32_t AM_FASTCALL Widget_ApplyContent(struct Widget *widget, uint32_t content_record)
{
    struct WidgetContentRecord *source = (struct WidgetContentRecord *)(uintptr_t)content_record;

    if ((widget->flags & 1U) != 0U) {
        Widget_LoadNamedImage((uint32_t)(uintptr_t)widget, source->image_name);
        return 0U;
    }
    if ((widget->flags & 2U) != 0U) {
        Widget_CopyBoxRecord(widget, (const struct WidgetBoxRecord *)((void *)(uintptr_t)source->box_record));
    }
    return 0U;
}

/* 0x45d030 */
uint32_t AM_FASTCALL Widget_LoadNamedImage(uint32_t widget, int32_t image_name_record)
{
    struct Widget *ag = (struct Widget *)(uintptr_t)image_name_record;
    uint8_t first_name_byte = (uint8_t)ag->box_width;
    image_name_record += 8;
    if (first_name_byte != 0) {
        return Widget_LoadImage((struct Widget *)(widget), (char *)(image_name_record));
    }
    return 0;
}

/* 0x45d050 */
int32_t ObjUntyped::Widget_GetBoxPayloadAddress(void)
{
    int32_t widget = (int32_t)this;
    return widget + 0xc;
}

/* 0x45d060 */
uint32_t AM_FASTCALL Widget_CopyBoxRecord(struct Widget *widget, const struct WidgetBoxRecord *box_record)
{

    widget->box_x = box_record->box_x_offset;
    widget->box_y = box_record->box_y_offset;
    widget->box_width = box_record->box_width;
    widget->box_height = box_record->box_height;

    if ((widget->flags & 8U) != 8U) {
        widget->box_payload = box_record->box_payload;
        widget->extra_box_payload = box_record->extra_box_payload;
    }

    return 0U;
}

/* 0x45d0a0 */
struct Bounds * Widget::Widget_GetBox(void)
{
    struct Widget * widget = this;
    uint32_t widget_flags;

    widget_flags = widget->flags;
    if ((widget_flags & 3U) != 0U) {
        return (struct Bounds *)&widget->box_x;
    }
    return NULL;
}

/* 0x45d0c0 */
uint32_t AM_FASTCALL Widget_SetBoxPayload(int32_t widget, uint32_t arg_2)
{
    struct Widget *obj = (struct Widget *)(uintptr_t)(uint32_t)widget;
    obj->box_payload = arg_2;
    return 0;
}

/* 0x45d0d0 */
uint32_t ObjUntyped::Widget_GetBoxPayload(void)
{
    int32_t widget = (int32_t)this;
    struct NetConnection *obj = (struct NetConnection *)widget;
    return obj->map_object_cell_alias;
}

/* 0x45d0e0 */
uint32_t AM_FASTCALL Widget_SetExtraBoxPayload(int32_t widget, uint32_t arg_2)
{
    struct Widget *obj = (struct Widget *)(intptr_t)widget;
    obj->extra_box_payload = arg_2;
    return 0;
}

/* 0x45d0f0 */
uint32_t Widget::Widget_GetExtraBoxPayload(void)
{
    struct Widget * widget = this;
    return widget->extra_box_payload;
}
