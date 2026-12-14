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

/* 0x45d100 */
uint32_t Widget::DispatchChildren(void)
{
    struct Widget * group = this;
    int32_t child_index = 0;
    void **child_slot = group->children;
    uint32_t event_result = 0;

    while (child_index < group->child_count) {
        if (*child_slot != NULL) {
            event_result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)*child_slot))->Control_DispatchStateEvent();
        }
        ++child_index;
        ++child_slot;
        if (event_result != 0) {
            break;
        }
    }
    return event_result;
}

/* 0x45d130 */
uint32_t AM_FASTCALL Widget_ResetRegisteredChildren(uint32_t unused_ecx, uint32_t unused_edx)
{
    uint32_t group_count = g_controlGroupCount;
    uint32_t group_index = 0;
    void **group_table = (void **)g_controlGroupsAddress;

    if ((int32_t)group_count <= 0) {
        return 0;
    }

    do {
        struct Control *obj = (struct Control *)group_table[group_index];
        int32_t child_count = obj->state;
        if (child_count > 0) {
            void **child_table = &obj->activate_handler;
            int32_t child_index = 0;
            do {
                ((struct ObjUntyped *)(child_table[child_index]))->Control_ResetState();
                child_index++;
            } while (child_index < child_count);
        }
        group_index++;
    } while (group_index < group_count);

    return 0;
}

/* 0x45d1a0 */
uint32_t AM_FASTCALL Widget_ResetChildren(int32_t group, uint32_t unused_edx)
{
    struct Widget *self_ = (struct Widget *)(uintptr_t)group;
    int32_t count = self_->child_count;
    int32_t child_index = 0;
    (void)unused_edx;
    if (count > 0) {
        do {
            ((struct ObjUntyped *)(self_->children[child_index]))->Control_ResetState();
            child_index++;
        } while (child_index < count);
    }
    return (uint32_t)count;
}

/* 0x45d1d0 */
uint32_t Widget::MarkGroupAtPoint(void)
{
    struct Widget * point = this;
    struct Widget *group;
    int32_t count;
    int32_t child_index;

    group = (struct Widget *)(uintptr_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)point))->Widget_FindAtPoint();
    if (group == NULL)
        return 0;

    count = group->child_count;
    group->needs_redraw = 1U;
    child_index = 0;
    while (child_index < count) {
        struct Sprite *entry = (struct Sprite *)group->children[child_index];
        if (entry != NULL)
            entry->draw_order = 1U;
        child_index++;
    }
    return (uint32_t)(uintptr_t)group;
}

/* 0x45d220 */
uint32_t ObjUntyped::Widget_FindAtPoint(void)
{
    uint32_t point = (uint32_t)this;
    int32_t group_index = 0;
    int group_found = 0;
    uint32_t *group_table = (uint32_t *)g_controlGroupsAddress;
    uint32_t matching_group = 0;

    while ((int32_t)group_index < (int32_t)g_controlGroupCount) {
        if (Widget_ContainsPoint((const struct Widget *)group_table[group_index],
                      (const struct tagPOINTS *)point) == 0) {
            group_index++;
        } else {
            group_found = 1;
            break;
        }
    }

    if (group_found != 0) {
        matching_group = group_table[group_index];
    }
    return matching_group;
}

/* 0x45d280 */
int32_t ObjUntyped::Widget_FindChildInputMode(void)
{
    int32_t group = (int32_t)this;
    struct Control *obj;
    int32_t child_index;
    int32_t input_mode;

    obj = (struct Control *)group;
    input_mode = 0;
    if (obj == NULL) {
        return input_mode;
    }
    child_index = 0;
    while (child_index < (int32_t)obj->child_count) {
        input_mode = (int32_t)((struct ObjUntyped *)(obj->children[child_index]))->Control_GetInputMode();
        child_index++;
        if (input_mode != 0) {
            break;
        }
    }
    return input_mode;
}

/* 0x45d2b0 */
uint32_t AM_FASTCALL Widget_AppendChild(struct Widget *group, struct Control *child)
{
    group->children[group->child_count] = child;
    group->child_count = (int32_t)((uint32_t)group->child_count + 1U);
    group->needs_redraw = 1U;
    child->needs_redraw = 1;
    return 0U;
}

/* 0x45d2e0 */
uint32_t ObjUntyped::Widget_Register(void)
{
    uint32_t group = (uint32_t)this;
    ((uint32_t *)g_controlGroupsAddress)[g_controlGroupCount] = group;
    g_controlGroupCount = g_controlGroupCount + 1;
    return 0;
}

/* 0x45d300 */
uint32_t ObjUntyped::Widget_Unregister(void)
{
    uint32_t group = (uint32_t)this;
    uint32_t *group_table = (uint32_t *)g_controlGroupsAddress;
    int32_t group_count = (int32_t)g_controlGroupCount;
    uint32_t *group_slot = group_table;
    int32_t group_index = 0;
    int32_t group_found = 0;

    while (group_index < group_count) {
        if (*group_slot == group) {
            group_found = 1;
        } else {
            group_index++;
            group_slot++;
        }
        if (group_found)
            break;
    }

    if (group_found) {
        int32_t last_index = group_count - 1;
        group_slot = &group_table[group_index];
        *group_slot = 0;
        if (group_index < last_index) {
            int32_t shift_count = last_index - group_index;
            do {
                *group_slot = group_slot[1];
                group_slot++;
                shift_count--;
            } while (shift_count != 0);
        }
        group_table[group_count - 1] = 0;
        g_controlGroupCount = (uint32_t)last_index;
    }
    return (uint32_t)(uintptr_t)group_slot;
}

/* 0x45d370 */
uint32_t AM_FASTCALL Widget_LoadImage(struct Widget *group, char *image_source)
{
    uint32_t load_flags = 0x40 + ((group->flags & 8) != 8);

    if (group->image_name[0] != 0) {
        ((struct Image *)(&group->image))->Release();
        group->image_name[0] = 0;
    }

    if (image_source != NULL) {
        int32_t name_length = (int32_t)strlen(image_source);
        if (name_length > 0x40)
            name_length = 0x40;
        if (name_length != 0)
            strcpy(group->image_name, image_source);
        group->image_name[name_length] = 0;

        if (((struct ObjUntyped *)((uint32_t)image_source))->Resource_IsIntegerId() != 0) {
            group->image_name[name_length] = 0;
            group->image_resource_id = image_source;
            if (Image_LoadBitmap(&group->image, (const char *)((uint32_t)image_source), load_flags) == 0)
                return 1;
        } else {
            group->image_resource_id = NULL;
            if (Image_LoadBitmap(&group->image, (const char *)((uint32_t)group->image_name), load_flags) == 0 &&
                Image_LoadBitmap(&group->image, (const char *)((uint32_t)g_fallbackImageName), load_flags) == 0)
                return 1;
        }
        if (Image_GetBounds((const struct Image *)((int32_t)&group->image), (struct Bounds *)(&group->box_x)) != 0)
            return 1;
    }

    group->needs_redraw = 1;
    return 0;
}

/* 0x45d4a0 */
uint32_t ObjUntyped::Widget_NeedsRedraw(void)
{
    int32_t group = (int32_t)this;
    struct Widget *self = (struct Widget *)(uintptr_t)group;
    return self->needs_redraw;
}

/* 0x45d4b0 */
uint32_t Widget::RedrawWithChildren(void)
{
    struct Widget * group = this;

    if ((group->flags & 0x8000000U) != 0x8000000U) {
        const int16_t *group_bounds = (const int16_t *)(uintptr_t)((struct Widget *)(group))->DrawBackground();
        RECT redraw_rect;

        redraw_rect.left = (int32_t)group->origin_x + (int32_t)group->placement_x + (int32_t)group_bounds[0];
        redraw_rect.top = (int32_t)group_bounds[1] + (int32_t)group->origin_y + (int32_t)group->placement_y;
        redraw_rect.right = (int32_t)group_bounds[2] + redraw_rect.left;
        redraw_rect.bottom = (int32_t)group_bounds[3] + redraw_rect.top;

        if (group->needs_redraw != 0) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)&redraw_rect))->Cursor_RestoreOverlappingBackground();
            if ((group->flags & 0x8000000U) != 0x8000000U) {
                ((struct Widget *)(group))->DrawLabel();
            }
        }

        for (int32_t i = 0; i < group->child_count; i++) {
            struct Control *child = (struct Control *)group->children[i];
            if (child != NULL && child->needs_redraw != 0) {
                ((struct Control *)(child))->Redraw();
            }
        }
    }

    group->needs_redraw = 0;
    return 0;
}

/* 0x45d590 */
uint32_t WidgetChildren_Nop(void)
{
    return 0;
}

/* 0x45d5a0 */
uint32_t Widget::DrawBackground(void)
{
    struct Widget * group = this;
    int32_t background_rect[4];
    int32_t x, y;
    uint32_t *colour_table = (uint32_t *)g_fillColors;
    if ((group->flags & 1) == 1) {
        if (group->needs_redraw == 0)
            return (uint32_t)(uintptr_t)&group->box_x;
        x = (int32_t)group->origin_x + (int32_t)group->placement_x + (int32_t)group->box_x;
        y = (int32_t)group->box_y + (int32_t)group->origin_y + (int32_t)group->placement_y;
        background_rect[0] = x;
        background_rect[1] = y;
        background_rect[2] = (int32_t)group->box_width + x;
        background_rect[3] = (int32_t)group->box_height + y;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)background_rect))->Cursor_RestoreOverlappingBackground();
        Image_BlitToPrimary(&group->image, background_rect[0], background_rect[1]);
        return (uint32_t)(uintptr_t)&group->box_x;
    }
    if (group->needs_redraw == 0 || (group->flags & 8) == 8)
        return (uint32_t)(uintptr_t)&group->box_x;
    x = (int32_t)group->origin_x + (int32_t)group->placement_x + (int32_t)group->box_x;
    y = (int32_t)group->box_y + (int32_t)group->origin_y + (int32_t)group->placement_y;
    background_rect[0] = x;
    background_rect[1] = y;
    background_rect[2] = (int32_t)group->box_width + x;
    background_rect[3] = (int32_t)group->box_height + y;
    if ((group->flags & 4) == 4)
        Surface_FillPrimaryRect((const struct tagRECT *)background_rect, colour_table[group->box_payload]);
    else
        ((struct ObjUntyped *)((const struct tagRECT *)background_rect))->Surface_ClearPrimaryRect();
    return (uint32_t)(uintptr_t)&group->box_x;
}

/* 0x45d6c0 */
uint32_t Widget::DrawLabel(void)
{
    struct Widget * group = this;
    uint32_t *colour_table = (uint32_t *)g_fillColors;
    int32_t label_x;
    int32_t label_y;
    uint32_t text_colour;
    uint32_t background_colour;

    if (group->text[0] == 0)
        return (uint32_t)(uintptr_t)&group->text[0];

    label_x = (int32_t)group->box_x + (int32_t)group->text_x +
        (int32_t)group->placement_x;
    label_y = (int32_t)group->box_y + (int32_t)group->text_y +
        (int32_t)group->placement_y;
    text_colour = colour_table[group->text_color_index];
    background_colour = colour_table[group->background_color_index];

    ((struct ObjUntyped *)(group->background_color_index == 0 ? 1 : 0))->Text_SetTransparentBackground();
    Text_SetColors(text_colour, background_colour);

    return Text_DrawOnSurface(g_primarySurface,
                        g_primaryOriginX + (uint32_t)label_x,
                        (int32_t)(g_primaryOriginY + (uint32_t)label_y),
                        &group->text[0],
                        (int32_t)group->font_index,
                        NULL);
}

/* 0x45d780 */
uint32_t AM_FASTCALL Widget_ContainsPoint(const struct Widget *group, const struct tagPOINTS *point)
{
    uint32_t group_flags;
    uint16_t box_x;
    uint16_t box_y;
    uint16_t box_w;
    uint16_t box_h;
    uint16_t left;
    uint16_t top;
    uint16_t right;
    uint16_t bottom;
    int16_t point_x;

    group_flags = group->flags;
    if ((group_flags & 3U) != 0U) {
        box_x = (uint16_t)group->box_x;
        box_y = (uint16_t)group->box_y;
        box_w = (uint16_t)group->box_width;
        box_h = (uint16_t)group->box_height;
    } else {
        box_x = (uint16_t)(group_flags & 0xffffU);
        box_y = (uint16_t)(group_flags >> 16);
        box_w = (uint16_t)group->box_x;
        box_h = (uint16_t)group->box_y;
    }

    top = (uint16_t)(box_y + (uint16_t)group->placement_y + (uint16_t)group->origin_y);
    left = (uint16_t)((uint16_t)group->placement_x + (uint16_t)group->origin_x + box_x);
    right = (uint16_t)(box_w + left);
    bottom = (uint16_t)(box_h + top);

    point_x = point->x;
    if (point_x >= (int16_t)left && point_x < (int16_t)right) {
        int16_t point_y = point->y;
        if (point_y >= (int16_t)top && point_y < (int16_t)bottom) {
            return 1U;
        }
    }

    return 0U;
}

/* 0x45d800 */
uint32_t AM_FASTCALL SharedControl_GetMaskedIndex(void *flags_address, uint32_t mask)
{
    uint32_t shared_index = 0xffffffff;
    uint32_t masked_flags = *(uint32_t *)flags_address;
    uint32_t flag_mask = mask;
    masked_flags = masked_flags & flag_mask;
    if (masked_flags == 0x10) {
        shared_index = 0;
    } else if (masked_flags == 0x20) {
        shared_index = 1;
    } else if (masked_flags == 0x40) {
        shared_index = 2;
    } else if (masked_flags == 0x80) {
        shared_index = 3;
    } else if (masked_flags == 0x100) {
        shared_index = 4;
    }
    return shared_index;
}

/* 0x45d850 */
uint32_t ObjUntyped::Widget_AppendSharedControls(void)
{
    uint32_t group = (uint32_t)this;
    uint32_t shared_index;
    uint32_t group_address;

    group_address = group;

    shared_index = SharedControl_GetMaskedIndex((void *)group_address, 0x10);
    if (shared_index != 0xffffffff) {
        uint32_t shared_control = ((uint32_t *)g_sharedControls)[shared_index];
        Widget_AppendChild((struct Widget *)(group_address), (struct Control *)(shared_control));
    }

    shared_index = SharedControl_GetMaskedIndex((void *)group_address, 0x20);
    if (shared_index != 0xffffffff) {
        uint32_t shared_control = ((uint32_t *)g_sharedControls)[shared_index];
        Widget_AppendChild((struct Widget *)(group_address), (struct Control *)(shared_control));
    }

    shared_index = SharedControl_GetMaskedIndex((void *)group_address, 0x40);
    if (shared_index != 0xffffffff) {
        uint32_t shared_control = ((uint32_t *)g_sharedControls)[shared_index];
        Widget_AppendChild((struct Widget *)(group_address), (struct Control *)(shared_control));
    }

    shared_index = SharedControl_GetMaskedIndex((void *)group_address, 0x80);
    if (shared_index != 0xffffffff) {
        uint32_t shared_control = ((uint32_t *)g_sharedControls)[shared_index];
        Widget_AppendChild((struct Widget *)(group_address), (struct Control *)(shared_control));
    }

    shared_index = SharedControl_GetMaskedIndex((void *)group_address, 0x100);
    if (shared_index != 0xffffffff) {
        uint32_t shared_control = ((uint32_t *)g_sharedControls)[shared_index];
        return (uint32_t)Widget_AppendChild((struct Widget *)(group_address), (struct Control *)(shared_control));
    }

    return shared_index;
}

/* 0x45d8f0 */
uint32_t AM_FASTCALL Widget_InitChildren(struct Widget *group, struct WidgetContentRecord *group_descriptor)
{
    int32_t child_index;
    int16_t parent_bounds[4];

    Widget_ApplyContent(group, (uint32_t)(uintptr_t)group_descriptor);

    if ((group->flags & 0x80000000U) == 0x80000000U) {
        Widget_InitLabel(group, (struct LabelDescriptor *)(group_descriptor->label_descriptor));
    }

    for (child_index = 0; child_index < group_descriptor->child_count; child_index++) {
        uint32_t child;

        parent_bounds[0] = (int16_t)(group->placement_x + group->origin_x);
        parent_bounds[1] = (int16_t)(group->placement_y + group->origin_y);
        parent_bounds[2] = group->box_width;
        parent_bounds[3] = group->box_height;

        child = Control_GetOrCreate((struct Dashboard *)(group_descriptor->children[child_index]), (void *)((uint32_t)(uintptr_t)parent_bounds));
        Widget_AppendChild(group, (struct Control *)(uintptr_t)child);
    }

    group->needs_redraw = 1U;
    return (uint32_t)group_descriptor->child_count;
}

/* 0x45d990 */
void AM_FASTCALL Widget_InitLabel(struct Widget *group, struct LabelDescriptor *label_descriptor)
{
    uint32_t screen_state = Screen_GetStateIndex();
    int32_t scheme_index;
    if (screen_state == 5 || screen_state == 6) {
        scheme_index = 4;
    } else {
        scheme_index = (int32_t)(int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping();
    }
    struct ControlColorScheme *rec = g_colorSchemes[scheme_index];
    Widget_SetTextOffset(group, label_descriptor);
    Widget_SetFontIndex(group, label_descriptor->font_index);
    Widget_SetBackgroundColorIndex(group, 0);
    Widget_SetTextColorIndex(group, (uint32_t)rec->label_color_index);
    Widget_SetText(group, label_descriptor->text);
    group->needs_redraw = 1;
}

/* 0x45da00 */
void AM_FASTCALL Input_UpdateBindingLabelColor(struct Control *control, int32_t restore_colour)
{
    int16_t scheme_index;
    struct ControlColorScheme *rec;
    uint32_t slot;
    struct Widget *group;

    scheme_index = (int16_t)((struct ObjUntyped *)(0U))->Army_GetSlotMapping();
    rec = g_colorSchemes[scheme_index];
    slot = (uint32_t)control->selection_key;
    if ((slot >> 31) != 0U) {
        group = g_screen->groups[35U + (slot & 0xffU)];
    } else {
        group = g_screen->groups[3U + (slot & 0xffU)];
    }
    if (group == NULL) {
        return;
    }
    if (restore_colour != 0) {
        Widget_SetTextColorIndex(group, (uint32_t)rec->label_color_index);
    } else {
        Widget_SetTextColorIndex(group, (uint32_t)rec->active_text_color);
    }
    group->needs_redraw = 1U;
}
