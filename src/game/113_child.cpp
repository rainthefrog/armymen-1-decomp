#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/113_child.h"

/* 0x45d100 */
uint32_t Obj45cc50::Obj45d100_CallEachChildUntilNonzero(void)
{
    struct Obj45cc50 * self_ = this;
    AM_TRACE(0x45d100);
    int32_t i = 0;
    void **p = self_->children;
    uint32_t ret = 0;

    while (i < self_->count) {
        if (*p != NULL) {
            ret = ((struct ObjUntyped *)((uint32_t)(uintptr_t)*p))->Obj_DispatchEventReturnsOne_45f5b0();
        }
        ++i;
        ++p;
        if (ret != 0) {
            break;
        }
    }
    return ret;
}

/* 0x45d130 */
uint32_t AM_FASTCALL Array6a4e40_ForEachChildCall45f680(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45d130);
    uint32_t count = g_6a4fe0;
    uint32_t i = 0;
    void **ptr = (void **)a_6a4e40;

    if ((int32_t)count <= 0) {
        return 0;
    }

    do {
        struct Obj6a5050 *obj = (struct Obj6a5050 *)ptr[i];
        int32_t sub_count = obj->field_0x004;
        if (sub_count > 0) {
            void **sub_ptr = &obj->handler_event2;
            int32_t j = 0;
            do {
                ((struct ObjUntyped *)(sub_ptr[j]))->Obj6a5050_SetState0_45f680();
                j++;
            } while (j < sub_count);
        }
        i++;
    } while (i < count);

    return 0;
}

/* 0x45d1a0 */
uint32_t AM_FASTCALL Obj_ForEachChildCall45f680_45d1a0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45d1a0);
    struct Obj45cc50 *self_ = (struct Obj45cc50 *)(uintptr_t)arg_1;
    int32_t count = self_->count;
    int32_t i = 0;
    (void)arg_2;
    if (count > 0) {
        do {
            ((struct ObjUntyped *)(self_->children[i]))->Obj6a5050_SetState0_45f680();
            i++;
        } while (i < count);
    }
    return (uint32_t)count;
}

/* 0x45d1d0 */
uint32_t Obj45cc50::Array6a4e40_SetFlagsOnFirstMatchAndChildren(void)
{
    struct Obj45cc50 * self_ = this;
    struct Obj45cc50 *group;
    int32_t count;
    int32_t i;

    AM_TRACE(0x45d1d0);
    group = (struct Obj45cc50 *)(uintptr_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self_))->Array6a4e40_FindFirstMatching();
    if (group == NULL)
        return 0;

    count = group->count;
    group->needs_redraw = 1U;
    i = 0;
    while (i < count) {
        struct ObjE4 *entry = (struct ObjE4 *)group->children[i];
        if (entry != NULL)
            entry->field_0x03c = 1U;
        i++;
    }
    return (uint32_t)(uintptr_t)group;
}

/* 0x45d220 */
uint32_t ObjUntyped::Array6a4e40_FindFirstMatching(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45d220);
    int32_t index = 0;
    int found = 0;
    uint32_t *table = (uint32_t *)a_6a4e40;
    uint32_t result = 0;

    while ((int32_t)index < (int32_t)g_6a4fe0) {
        if (Obj_IsPointInsideBounds_45d780((const struct Obj45cc50 *)table[index],
                      (const struct tagPOINTS *)arg_1) == 0) {
            index++;
        } else {
            found = 1;
            break;
        }
    }

    if (found != 0) {
        result = table[index];
    }
    return result;
}

/* 0x45d280 */
int32_t ObjUntyped::Obj_ForEachChildUntilNonzero_45d280(void)
{
    int32_t arg_1 = (int32_t)this;
    struct Obj6a5050 *obj;
    int32_t index;
    int32_t result;

    AM_TRACE(0x45d280);
    obj = (struct Obj6a5050 *)arg_1;
    result = 0;
    if (obj == NULL) {
        return result;
    }
    index = 0;
    while (index < (int32_t)obj->count) {
        result = (int32_t)((struct ObjUntyped *)(obj->entry_values[index]))->Obj6a5050_GetField328_45fc90();
        index++;
        if (result != 0) {
            break;
        }
    }
    return result;
}

/* 0x45d2b0 */
uint32_t AM_FASTCALL Obj45cc50_AppendChild_45d2b0(struct Obj45cc50 *arg_1, struct Obj6a5050 *arg_2)
{
    AM_TRACE(0x45d2b0);
    arg_1->children[arg_1->count] = arg_2;
    arg_1->count = (int32_t)((uint32_t)arg_1->count + 1U);
    arg_1->needs_redraw = 1U;
    arg_2->needs_redraw = 1;
    return 0U;
}

/* 0x45d2e0 */
uint32_t ObjUntyped::Arr6a4e40_AppendEntry(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45d2e0);
    ((uint32_t *)a_6a4e40)[g_6a4fe0] = arg_1;
    g_6a4fe0 = g_6a4fe0 + 1;
    return 0;
}

/* 0x45d300 */
uint32_t ObjUntyped::Arr6a4e40_RemoveEntry(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45d300);
    uint32_t *list = (uint32_t *)a_6a4e40;
    int32_t count = (int32_t)g_6a4fe0;
    uint32_t *p = list;
    int32_t i = 0;
    int32_t found = 0;

    while (i < count) {
        if (*p == arg_1) {
            found = 1;
        } else {
            i++;
            p++;
        }
        if (found)
            break;
    }

    if (found) {
        int32_t last = count - 1;
        p = &list[i];
        *p = 0;
        if (i < last) {
            int32_t n = last - i;
            do {
                *p = p[1];
                p++;
                n--;
            } while (n != 0);
        }
        list[count - 1] = 0;
        g_6a4fe0 = (uint32_t)last;
    }
    return (uint32_t)(uintptr_t)p;
}

/* 0x45d370 */
uint32_t AM_FASTCALL Obj_LoadImageByNameOrResourceId(struct Obj45cc50 *obj, char *name)
{
    AM_TRACE(0x45d370);
    uint32_t mode = 0x40 + ((obj->field_0x000 & 8) != 8);

    if (obj->name[0] != 0) {
        ((struct Image *)(&obj->image))->Image_Release();
        obj->name[0] = 0;
    }

    if (name != NULL) {
        int32_t len = (int32_t)strlen(name);
        if (len > 0x40)
            len = 0x40;
        if (len != 0)
            strcpy(obj->name, name);
        obj->name[len] = 0;

        if (((struct ObjUntyped *)((uint32_t)name))->IsResourceId() != 0) {
            obj->name[len] = 0;
            obj->resource_id = name;
            if (Image_Load(&obj->image, (const char *)((uint32_t)name), mode) == 0)
                return 1;
        } else {
            obj->resource_id = NULL;
            if (Image_Load(&obj->image, (const char *)((uint32_t)obj->name), mode) == 0 &&
                Image_Load(&obj->image, (const char *)((uint32_t)s_4c826c), mode) == 0)
                return 1;
        }
        if (Image_GetBounds((const struct Image *)((int32_t)&obj->image), (struct Box16 *)(&obj->box_x_offset)) != 0)
            return 1;
    }

    obj->needs_redraw = 1;
    return 0;
}

/* 0x45d4a0 */
uint32_t ObjUntyped::fn_45d4a0(void)
{
    int32_t this_ = (int32_t)this;
    AM_TRACE(0x45d4a0);
    struct Obj45cc50 *self = (struct Obj45cc50 *)(uintptr_t)this_;
    return self->needs_redraw;
}

/* 0x45d4b0 */
uint32_t Obj45cc50::Obj6a5944Entry_RedrawDirtyWithChildren(void)
{
    struct Obj45cc50 * obj = this;
    AM_TRACE(0x45d4b0);

    if ((obj->field_0x000 & 0x8000000U) != 0x8000000U) {
        const int16_t *box = (const int16_t *)(uintptr_t)((struct Obj45cc50 *)(obj))->Obj45d5a0_BlitOrColorFillRect();
        RECT rect;

        rect.left = (int32_t)obj->origin_x + (int32_t)obj->placement_x + (int32_t)box[0];
        rect.top = (int32_t)box[1] + (int32_t)obj->origin_y + (int32_t)obj->placement_y;
        rect.right = (int32_t)box[2] + rect.left;
        rect.bottom = (int32_t)box[3] + rect.top;

        if (obj->needs_redraw != 0) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)&rect))->Gfx_BltSavedRectIfOverlapping();
            if ((obj->field_0x000 & 0x8000000U) != 0x8000000U) {
                ((struct Obj45cc50 *)(obj))->Obj6a5944Entry_DrawLabelText();
            }
        }

        for (int32_t i = 0; i < obj->count; i++) {
            struct Obj6a5050 *child = (struct Obj6a5050 *)obj->children[i];
            if (child != NULL && child->needs_redraw != 0) {
                ((struct Obj6a5050 *)(child))->Obj6a5944Entry_DrawIfDirty_45f020();
            }
        }
    }

    obj->needs_redraw = 0;
    return 0;
}

/* 0x45d590 */
uint32_t fn_45d590(void)
{
    AM_TRACE(0x45d590);
    return 0;
}

/* 0x45d5a0 */
uint32_t Obj45cc50::Obj45d5a0_BlitOrColorFillRect(void)
{
    struct Obj45cc50 * obj = this;
    int32_t rc[4];
    int32_t x, y;
    uint32_t *table = (uint32_t *)a_4cf8e0;
    AM_TRACE(0x45d5a0);
    if ((obj->field_0x000 & 1) == 1) {
        if (obj->needs_redraw == 0)
            return (uint32_t)(uintptr_t)&obj->box_x_offset;
        x = (int32_t)obj->origin_x + (int32_t)obj->placement_x + (int32_t)obj->box_x_offset;
        y = (int32_t)obj->box_y_offset + (int32_t)obj->origin_y + (int32_t)obj->placement_y;
        rc[0] = x;
        rc[1] = y;
        rc[2] = (int32_t)obj->box_width + x;
        rc[3] = (int32_t)obj->box_height + y;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)rc))->Gfx_BltSavedRectIfOverlapping();
        Obj413050_BltToPrimary(&obj->image, rc[0], rc[1]);
        return (uint32_t)(uintptr_t)&obj->box_x_offset;
    }
    if (obj->needs_redraw == 0 || (obj->field_0x000 & 8) == 8)
        return (uint32_t)(uintptr_t)&obj->box_x_offset;
    x = (int32_t)obj->origin_x + (int32_t)obj->placement_x + (int32_t)obj->box_x_offset;
    y = (int32_t)obj->box_y_offset + (int32_t)obj->origin_y + (int32_t)obj->placement_y;
    rc[0] = x;
    rc[1] = y;
    rc[2] = (int32_t)obj->box_width + x;
    rc[3] = (int32_t)obj->box_height + y;
    if ((obj->field_0x000 & 4) == 4)
        DDraw_BltColorFill((const struct tagRECT *)rc, table[obj->field_0x00c_u32]);
    else
        ((struct ObjUntyped *)((const struct tagRECT *)rc))->DDraw_ColorFillRect_406410();
    return (uint32_t)(uintptr_t)&obj->box_x_offset;
}

/* 0x45d6c0 */
uint32_t Obj45cc50::Obj6a5944Entry_DrawLabelText(void)
{
    struct Obj45cc50 * obj = this;
    uint32_t *table = (uint32_t *)a_4cf8e0;
    int32_t x;
    int32_t y;
    uint32_t value_b8;
    uint32_t value_b4;

    AM_TRACE(0x45d6c0);

    if (obj->text[0] == 0)
        return (uint32_t)(uintptr_t)&obj->text[0];

    x = (int32_t)obj->box_x_offset + (int32_t)obj->first_sum +
        (int32_t)obj->placement_x;
    y = (int32_t)obj->box_y_offset + (int32_t)obj->second_sum +
        (int32_t)obj->placement_y;
    value_b8 = table[obj->text_colour_index];
    value_b4 = table[obj->background_colour_index];

    ((struct ObjUntyped *)(obj->background_colour_index == 0 ? 1 : 0))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();
    SetTextColours_413e00(value_b8, value_b4);

    return Gfx_DrawText(g_primarySurface,
                        g_4e2dd8 + (uint32_t)x,
                        (int32_t)(g_4e2ddc + (uint32_t)y),
                        &obj->text[0],
                        (int32_t)obj->font_index,
                        NULL);
}

/* 0x45d780 */
uint32_t AM_FASTCALL Obj_IsPointInsideBounds_45d780(const struct Obj45cc50 *arg_1, const struct tagPOINTS *arg_2)
{
    uint32_t flags;
    uint16_t box_x;
    uint16_t box_y;
    uint16_t box_w;
    uint16_t box_h;
    uint16_t left;
    uint16_t top;
    uint16_t right;
    uint16_t bottom;
    int16_t px;

    AM_TRACE(0x45d780);

    flags = arg_1->field_0x000;
    if ((flags & 3U) != 0U) {
        box_x = (uint16_t)arg_1->box_x_offset;
        box_y = (uint16_t)arg_1->box_y_offset;
        box_w = (uint16_t)arg_1->box_width;
        box_h = (uint16_t)arg_1->box_height;
    } else {
        box_x = (uint16_t)(flags & 0xffffU);
        box_y = (uint16_t)(flags >> 16);
        box_w = (uint16_t)arg_1->box_x_offset;
        box_h = (uint16_t)arg_1->box_y_offset;
    }

    top = (uint16_t)(box_y + (uint16_t)arg_1->placement_y + (uint16_t)arg_1->origin_y);
    left = (uint16_t)((uint16_t)arg_1->placement_x + (uint16_t)arg_1->origin_x + box_x);
    right = (uint16_t)(box_w + left);
    bottom = (uint16_t)(box_h + top);

    px = arg_2->x;
    if (px >= (int16_t)left && px < (int16_t)right) {
        int16_t py = arg_2->y;
        if (py >= (int16_t)top && py < (int16_t)bottom) {
            return 1U;
        }
    }

    return 0U;
}

/* 0x45d800 */
uint32_t AM_FASTCALL FlagMaskToIndex_45d800(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45d800);
    uint32_t eax = 0xffffffff;
    uint32_t ecx = *(uint32_t *)arg_1;
    uint32_t edx = arg_2;
    ecx = ecx & edx;
    if (ecx == 0x10) {
        eax = 0;
    } else if (ecx == 0x20) {
        eax = 1;
    } else if (ecx == 0x40) {
        eax = 2;
    } else if (ecx == 0x80) {
        eax = 3;
    } else if (ecx == 0x100) {
        eax = 4;
    }
    return eax;
}

/* 0x45d850 */
uint32_t ObjUntyped::Obj_ApplyArray6a5458ByFlagBits_45d850(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45d850);
    uint32_t var_eax;
    uint32_t var_ecx;

    var_ecx = arg_1;

    var_eax = FlagMaskToIndex_45d800((void *)var_ecx, 0x10);
    if (var_eax != 0xffffffff) {
        uint32_t var_edx = ((uint32_t *)a_6a5458)[var_eax];
        Obj45cc50_AppendChild_45d2b0((struct Obj45cc50 *)(var_ecx), (struct Obj6a5050 *)(var_edx));
    }

    var_eax = FlagMaskToIndex_45d800((void *)var_ecx, 0x20);
    if (var_eax != 0xffffffff) {
        uint32_t var_edx = ((uint32_t *)a_6a5458)[var_eax];
        Obj45cc50_AppendChild_45d2b0((struct Obj45cc50 *)(var_ecx), (struct Obj6a5050 *)(var_edx));
    }

    var_eax = FlagMaskToIndex_45d800((void *)var_ecx, 0x40);
    if (var_eax != 0xffffffff) {
        uint32_t var_edx = ((uint32_t *)a_6a5458)[var_eax];
        Obj45cc50_AppendChild_45d2b0((struct Obj45cc50 *)(var_ecx), (struct Obj6a5050 *)(var_edx));
    }

    var_eax = FlagMaskToIndex_45d800((void *)var_ecx, 0x80);
    if (var_eax != 0xffffffff) {
        uint32_t var_edx = ((uint32_t *)a_6a5458)[var_eax];
        Obj45cc50_AppendChild_45d2b0((struct Obj45cc50 *)(var_ecx), (struct Obj6a5050 *)(var_edx));
    }

    var_eax = FlagMaskToIndex_45d800((void *)var_ecx, 0x100);
    if (var_eax != 0xffffffff) {
        uint32_t var_edx = ((uint32_t *)a_6a5458)[var_eax];
        Obj45cc50_AppendChild_45d2b0((struct Obj45cc50 *)(var_ecx), (struct Obj6a5050 *)(var_edx));
    }

    return 0;
}

/* 0x45d8f0 */
uint32_t AM_FASTCALL Obj45cc50_AddChildren_45d8f0(struct Obj45cc50 *arg_1, struct Rec45d000 *arg_2)
{
    int32_t i;
    int16_t box[4];

    AM_TRACE(0x45d8f0);

    Obj45cc50_LoadImageOrCopyRecByFlags_45d000(arg_1, (uint32_t)(uintptr_t)arg_2);

    if ((arg_1->field_0x000 & 0x80000000U) == 0x80000000U) {
        Obj45cc50_InitTextLabelFromRec_45d990(arg_1, (struct Rec45d990 *)(arg_2->label_record));
    }

    for (i = 0; i < arg_2->loop_count; i++) {
        uint32_t res;

        box[0] = (int16_t)(arg_1->placement_x + arg_1->origin_x);
        box[1] = (int16_t)(arg_1->placement_y + arg_1->origin_y);
        box[2] = arg_1->box_width;
        box[3] = arg_1->box_height;

        res = Obj6a5050_GetOrCreate_45f800((struct Dashboard *)(arg_2->children[i]), (void *)((uint32_t)(uintptr_t)box));
        Obj45cc50_AppendChild_45d2b0(arg_1, (struct Obj6a5050 *)(uintptr_t)res);
    }

    arg_1->needs_redraw = 1U;
    return (uint32_t)arg_2->loop_count;
}

/* 0x45d990 */
void AM_FASTCALL Obj45cc50_InitTextLabelFromRec_45d990(struct Obj45cc50 *arg_1, struct Rec45d990 *arg_2)
{
    AM_TRACE(0x45d990);
    uint32_t mode = Obj6a5944_GetStateIndex();
    int32_t idx;
    if (mode == 5 || mode == 6) {
        idx = 4;
    } else {
        idx = (int32_t)(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    }
    struct Rec4c8290 *rec = g_textLabelRecs[idx];
    Obj45cc50_SetSums_45cf60(arg_1, arg_2);
    SetThisB0ToEdxReturnZero_45cfa0(arg_1, arg_2->field_0x004);
    Obj45cc50_SetField0xb4_AndReturn0_45cfc0(arg_1, 0);
    Obj45cc50_SetField0xb8_AndReturn0_45cfe0(arg_1, (uint32_t)rec->label_text_colour_index);
    SetTextFromStringOrResource(arg_1, arg_2->text_string);
    arg_1->needs_redraw = 1;
}

/* 0x45da00 */
void AM_FASTCALL Obj6a5944_SetChildFromRec_45da00(struct Obj6a5050 *arg_1, int32_t arg_2)
{
    int16_t rec_idx;
    struct Rec4c8290 *rec;
    uint32_t slot;
    struct Obj45cc50 *group;

    AM_TRACE(0x45da00);
    rec_idx = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
    rec = g_textLabelRecs[rec_idx];
    slot = (uint32_t)arg_1->field_0x038;
    if ((slot >> 31) != 0U) {
        group = g_lobby->children[35U + (slot & 0xffU)];
    } else {
        group = g_lobby->children[3U + (slot & 0xffU)];
    }
    if (group == NULL) {
        return;
    }
    if (arg_2 != 0) {
        Obj45cc50_SetField0xb8_AndReturn0_45cfe0(group, (uint32_t)rec->label_text_colour_index);
    } else {
        Obj45cc50_SetField0xb8_AndReturn0_45cfe0(group, (uint32_t)rec->state23_colour_index);
    }
    group->needs_redraw = 1U;
}
