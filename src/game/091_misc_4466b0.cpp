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

#include "hybrid/091_misc_4466b0.h"

/* 0x4466b0 */
uint32_t AM_FASTCALL Obj_SetWord0COfPtr20_4466b0(int32_t ecx, uint32_t edx)
{
    AM_TRACE(0x4466b0);
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)ecx;
    struct Weapon *sub = obj->weapon;
    if (sub != NULL)
        sub->count = (int16_t)edx;
    return (uint32_t)(uintptr_t)sub;
}

/* 0x4466c0 */
int32_t ObjUntyped::Obj_GetWordField0xcOfField0x20_IfBothNonNull_4466c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4466c0);
    if (arg_1 != 0) {
        int32_t *ptr = *(int32_t **)(arg_1 + 0x20);
        if (ptr != 0) {
            return (int16_t)ptr[3];
        }
    }
    return 0;
}

/* 0x4466e0 */
int32_t Obj4490d0::fn_4466e0(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x4466e0);
    if (self != NULL) {
        struct Weapon *weapon = (struct Weapon *)self->current_weapon;
        if (weapon != NULL) {
            return (int32_t)weapon->field_0x00e;
        }
    }
    return 0;
}

/* 0x446700 */
uint32_t AM_FASTCALL ObjE4_SetCurrentImage_446700(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x446700);
    struct ObjE4 *obj = (struct ObjE4 *)arg_1;
    obj->current_image = (struct ObjE4Image *)arg_2;
    return 0;
}
