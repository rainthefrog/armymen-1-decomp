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

#include "hybrid/111_misc_45ce30.h"

/* 0x45ce30 */
int32_t ObjUntyped::AddrOfField0xA8_45ce30(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45ce30);
    return arg_1 + 0xa8;
}

/* 0x45ce40 */
uint32_t AM_FASTCALL SetTextFromStringOrResource(struct Obj45cc50 *arg_1, char *arg_2)
{
    uint32_t result = 1U;
    uint32_t length;
    int16_t size[2];

    AM_TRACE(0x45ce40);
    if (arg_2 == NULL) {
        return 0U;
    }

    length = (uint32_t)strlen(arg_2);
    if (length > 0x40U) {
        length = 0x40U;
    }

    if (((struct ObjUntyped *)((uint32_t)(uintptr_t)arg_2))->IsResourceId() != 0U) {
        arg_1->text_resource_id = (uint32_t)(uintptr_t)arg_2;
        if (imp_LoadStringA((HINSTANCE)(uintptr_t)g_moduleInstance, (UINT)(uintptr_t)arg_2,
                            &arg_1->text[0], 0x40) == 0) {
            return result;
        }
    } else {
        if (length != 0U) {
            memcpy(&arg_1->text[0], arg_2,
                   (size_t)strlen(arg_2) + 1U);
        }
        arg_1->text[length] = 0;
    }

    if ((arg_1->field_0x000 & 0x40000000U) != 0U) {
        size[0] = 0;
        size[1] = 0;
        if (Gfx_MeasureText(&arg_1->text[0], &size[0],
                      (int32_t)arg_1->font_index) != 0) {
            return result;
        }
        arg_1->first_sum = (int16_t)(((int32_t)arg_1->box_width -
                                          (int32_t)size[0]) / 2 +
                                         (int32_t)arg_1->origin_x);
    }

    arg_1->needs_redraw = 1U;
    return 0U;
}

/* 0x45cf50 */
int32_t ObjUntyped::AddrOfField0xC0_45cf50(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45cf50);
    return arg_1 + 0xc0;
}

/* 0x45cf60 */
uint32_t AM_FASTCALL Obj45cc50_SetSums_45cf60(struct Obj45cc50 *arg_1, void *arg_2)
{
    AM_TRACE(0x45cf60);
    int16_t val0 = arg_1->origin_x;
    int16_t val1 = arg_1->origin_y;
    int16_t *src = (int16_t *)arg_2;
    arg_1->first_sum = val0 + src[0];
    arg_1->second_sum = val1 + src[1];
    return 0;
}

/* 0x45cf90 */
int32_t ObjUntyped::AddrOfField0xAC_45cf90(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45cf90);
    return arg_1 + 0xac;
}

/* 0x45cfa0 */
uint32_t AM_FASTCALL SetThisB0ToEdxReturnZero_45cfa0(struct Obj45cc50 *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45cfa0);
    arg_1->font_index = arg_2;
    return 0;
}

/* 0x45cfb0 */
uint32_t Obj45cc50::fn_45cfb0(void)
{
    struct Obj45cc50 * self = this;
    AM_TRACE(0x45cfb0);
    return self->font_index;
}

/* 0x45cfc0 */
uint32_t AM_FASTCALL Obj45cc50_SetField0xb4_AndReturn0_45cfc0(struct Obj45cc50 *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45cfc0);
    arg_1->background_colour_index = arg_2;
    return 0;
}
