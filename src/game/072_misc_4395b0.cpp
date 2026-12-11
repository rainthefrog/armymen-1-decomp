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

#include "hybrid/072_misc_4395b0.h"

/* 0x4395b0 */
int32_t ObjUntyped::Obj4395b0_Create(void)
{
    int32_t self_ = (int32_t)this;
    AM_TRACE(0x4395b0);

    int32_t ebx = self_;

    struct ActionState *esi = (struct ActionState *)lib_malloc(0x24);

    int32_t ecx = 9;
    int32_t edi = (int32_t)esi;
    int32_t eax = 0;
    while (ecx > 0) {
        *(int32_t *)edi = eax;
        edi += 4;
        ecx--;
    }

    eax = ebx;
    eax >>= 0x10;
    eax &= 0x3f;
    eax--;
    esi->row = eax;

    esi->requested_action = 0x12;
    esi->action = 0x12;

    esi->direction = 0;
    esi->last_direction = 0;

    esi->entry_index = 0x16;

    int32_t eax2 = (int32_t)lib_malloc(0xe4);
    esi->sprite = (struct ObjE4 *)(eax2);

    ObjE4_ClearAndCreateObject_4146f0(0xff, 0xff, (struct ObjE4 *)eax2, 1);

    int32_t ecx2 = esi->direction;
    int32_t eax3 = esi->row;
    int16_t dx = esi->entry_index;
    int32_t ecx3 = (int32_t)g_4b5920_table[eax3];
    ObjE4_Init_414340((struct ObjE4 *)(int32_t)esi->sprite, 0, 0,
              (int16_t *)ecx3, dx, ecx2, 1);

    int32_t var3 = ((struct ObjUntyped *)(ebx))->ObjId_ResolveByTypeNibble();

    ObjE4_SetField0C_414810((void *)(int32_t)esi->sprite, var3);

    int32_t ecx5 = ebx;
    ecx5 >>= 0x1a;
    ecx5 &= 0x7;
    ecx5--;
    int32_t eax4 = ((struct ObjUntyped *)(ecx5))->Table4f75e8_GetEntry_418ba0();

    int32_t edx = (int)(esi->sprite);
    ((struct ObjE4 *)(int32_t)edx)->field_0x008 = eax4;

    return (int32_t)esi;
}

/* 0x439660 */
uint32_t AM_FASTCALL Obj4395b0_SetIndex_439660(struct ActionState *obj, int32_t row)
{
    AM_TRACE(0x439660);
    obj->row = row;
    return ObjE4_SetField80_4143b0((int32_t)obj->sprite, (uint32_t)g_4b5920_table[row]);
}

/* 0x439680 */
void ActionState::Obj4395b0_Free(void)
{
    struct ActionState * obj = this;
    AM_TRACE(0x439680);
    if (obj == NULL)
        return;
    if (obj->sprite != NULL) {
        ((struct ObjUntyped *)((uint32_t)obj->sprite))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
        lib_free(obj->sprite);
        obj->sprite = NULL;
    }
    lib_free(obj);
}

/* 0x4396c0 */
uint32_t ActionState::Obj4395b0_SetPointAndDir_4396c0(uint32_t xy)
{
    struct ActionState * obj = this;
    AM_TRACE(0x4396c0);
    return ObjE4_SetPointAndDir_414400((struct ObjE4 *)((int32_t)obj->sprite), xy, (uint16_t)(xy >> 16), 0xffffffffu);
}
