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

#include "hybrid/112_image_4.h"

/* 0x45cfd0 */
uint32_t Obj45cc50::fn_45cfd0(void)
{
    struct Obj45cc50 * arg_1 = this;
    AM_TRACE(0x45cfd0);
    return arg_1->background_colour_index;
}

/* 0x45cfe0 */
uint32_t AM_FASTCALL Obj45cc50_SetField0xb8_AndReturn0_45cfe0(struct Obj45cc50 *self, uint32_t value)
{
    AM_TRACE(0x45cfe0);
    self->text_colour_index = value;
    return 0;
}

/* 0x45cff0 */
uint32_t Obj45cc50::fn_45cff0(void)
{
    struct Obj45cc50 * self_ = this;
    AM_TRACE(0x45cff0);
    return self_->text_colour_index;
}

/* 0x45d000 */
uint32_t AM_FASTCALL Obj45cc50_LoadImageOrCopyRecByFlags_45d000(struct Obj45cc50 *arg_1, uint32_t arg_2)
{
    struct Rec45d000 *source = (struct Rec45d000 *)(uintptr_t)arg_2;

    AM_TRACE(0x45d000);
    if ((arg_1->field_0x000 & 1U) != 0U) {
        Obj_LoadImageIfNameSet_45d030((uint32_t)(uintptr_t)arg_1, source->image_name);
        return 0U;
    }
    if ((arg_1->field_0x000 & 2U) != 0U) {
        Obj45cc50_CopyFromRec45d060_45d060(arg_1, (const struct Rec45d060 *)((void *)(uintptr_t)source->box_record));
    }
    return 0U;
}

/* 0x45d030 */
uint32_t AM_FASTCALL Obj_LoadImageIfNameSet_45d030(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45d030);
    struct Obj45cc50 *ag = (struct Obj45cc50 *)(uintptr_t)arg_2;
    uint8_t al = (uint8_t)ag->box_width;
    arg_2 += 8;
    if (al != 0) {
        return Obj_LoadImageByNameOrResourceId((struct Obj45cc50 *)(arg_1), (char *)(arg_2));
    }
    return 0;
}

/* 0x45d050 */
int32_t ObjUntyped::fn_45d050(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45d050);
    return arg_1 + 0xc;
}

/* 0x45d060 */
uint32_t AM_FASTCALL Obj45cc50_CopyFromRec45d060_45d060(struct Obj45cc50 *arg_1, const struct Rec45d060 *arg_2)
{
    AM_TRACE(0x45d060);

    arg_1->box_x_offset = arg_2->box_x_offset;
    arg_1->box_y_offset = arg_2->box_y_offset;
    arg_1->box_width = arg_2->field_0x004;
    arg_1->box_height = arg_2->box_height;

    if ((arg_1->field_0x000 & 8U) != 8U) {
        arg_1->field_0x00c_u32 = arg_2->field_0x008;
        arg_1->field_0x010 = arg_2->field_0x00c;
    }

    return 0U;
}

/* 0x45d0a0 */
struct Box16 * Obj45cc50::Obj45cc50_GetBox_45d0a0(void)
{
    struct Obj45cc50 * arg_1 = this;
    uint32_t flags;

    AM_TRACE(0x45d0a0);
    flags = arg_1->field_0x000;
    if ((flags & 3U) != 0U) {
        return (struct Box16 *)&arg_1->box_x_offset;
    }
    return NULL;
}

/* 0x45d0c0 */
uint32_t AM_FASTCALL fn_45d0c0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45d0c0);
    struct Obj45cc50 *obj = (struct Obj45cc50 *)(uintptr_t)(uint32_t)arg_1;
    obj->field_0x00c_u32 = arg_2;
    return 0;
}

/* 0x45d0d0 */
uint32_t ObjUntyped::fn_45d0d0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45d0d0);
    struct NetConnection *obj = (struct NetConnection *)arg_1;
    return obj->field_0x00c;
}

/* 0x45d0e0 */
uint32_t AM_FASTCALL fn_45d0e0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45d0e0);
    struct Obj45cc50 *obj = (struct Obj45cc50 *)(intptr_t)arg_1;
    obj->field_0x010 = arg_2;
    return 0;
}

/* 0x45d0f0 */
uint32_t Obj45cc50::fn_45d0f0(void)
{
    struct Obj45cc50 * obj = this;
    AM_TRACE(0x45d0f0);
    return obj->field_0x010;
}
