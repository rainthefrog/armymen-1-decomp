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

#include "hybrid/052_lookup.h"

/* 0x427ab0 */
AM_FASTCALL uint32_t ObjId_Pack(int32_t a0, int32_t a1, int32_t a2, int32_t a3)
{
    AM_TRACE(0x427ab0);

    uint32_t result;

    result = ((uint32_t)a3 + 1) & 0xffff;
    result |= (((uint32_t)a0 + 1) << 0x1a) & 0x1c000000;
    result |= (((uint32_t)a1 + 1) << 0x16) & 0x3c00000;
    result |= (((uint32_t)a2 + 1) << 0x10) & 0x3f0000;

    return result;
}

/* 0x427af0 */
AM_FASTCALL uint32_t PackedId_Unpack4Fields_427af0(uint32_t id, uint32_t *out_26, uint32_t *out_22,
                               uint32_t *out_16, uint32_t *out_0)
{
    AM_TRACE(0x427af0);
    *out_26 = (((int32_t)id >> 26) & 7) - 1;
    *out_22 = (((int32_t)id >> 22) & 0xf) - 1;
    *out_16 = (((int32_t)id >> 16) & 0x3f) - 1;
    *out_0 = (id & 0xffff) - 1;
    return (uint32_t)out_16;
}

/* 0x427b30 */
AM_THISCALL int32_t fn_427b30(int32_t arg_1)
{
    AM_TRACE(0x427b30);
    return (arg_1 >> 0x16 & 0xfU) - 1;
}

/* 0x427b40 */
AM_THISCALL uint32_t Obj_GetField0cOfPtr10_OrZero_427b40(int32_t arg_1)
{
    AM_TRACE(0x427b40);
    return Obj_GetField0cOfPtr10_OrZero(*(int32_t **)(arg_1 + 0x2c));
}

/* 0x427b50 */
AM_THISCALL uint32_t Obj_Kind2SlotsMaxOrTable50504eShort_427b50(void * arg_1)
{
    AM_TRACE(0x427b50);
    int32_t v0 = *(int32_t *)arg_1;
    int32_t v1 = v0 >> 0x16;
    int32_t v2 = v1 & 0xf;
    if (v2 == 2) {
        return Obj_MaxOf427b50OverSlotsB4((struct ArmyItem *)arg_1);
    }
    struct Game *g = (struct Game *)arg_1;
    int32_t v3 = g->field_0x020;
    if (v3 == 0) {
        return 0;
    }
    int32_t v4 = *(int32_t *)v3;
    return Table50504e_GetShortByIndex_445c60(v4);
}

/* 0x427b80 */
AM_THISCALL void *ObjId_Lookup(int32_t id)
{
    AM_TRACE(0x427b80);
    int army = (int)OBJID_ARMY_PLUS1(id) - 1;
    if (army != -1 && g_armies[army].active == 0)
        return 0;
    switch (OBJID_KIND(id)) {
    case 2: return (void *)Army_GetRecordById(id);
    case 3: return Army_GetItemById(id);
    case 5: return (void *)ObjId_FindInArmyItemSlots(id);
    case 6: return ObjId_GetArmyObj4490d0(id);
    case 7: case 8: case 9: return (void *)ObjId_FindRecord(id);
    case 10: return (void *)Table6a99c0_FindByLeadingDword(id);
    default: return NULL;
    }
}

/* 0x427c20 */
AM_FASTCALL int32_t ObjId_LookupMemberAddr(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x427c20);
    int32_t esi;
    int32_t edi;
    edi = arg_2;
    void *eax;

    esi = 0;
    eax = ObjId_Lookup(arg_1);
    if (eax == 0) {
        goto	loc_427c39;
    }
    if (edi == 0) {
        goto	loc_427c39;
    }
    esi = (int32_t)eax + 0x10;
    goto	loc_427c3b;
loc_427c39:
    esi = (int32_t)eax + 4;
loc_427c3b:
    return esi;
}

/* 0x427c40 */
AM_FASTCALL int32_t fn_427c40(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x427c40);

    struct Obj4490d0 *obj = (struct Obj4490d0 *)ObjId_Lookup((int32_t)arg_1);
    if (obj == NULL) {
        return 0;
    }

    uint32_t result = Obj_GetField0cOfPtr10_OrZero((int32_t)(uintptr_t)obj->released_object);
    if (result == 0) {
        return 0;
    }

    return (int32_t)(result + (arg_2 != 0 ? 0x10u : 0x4u));
}

/* 0x427c70 */
AM_FASTCALL int32_t ObjId_ApproxDistanceDifference(uint32_t arg_1, uint32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x427c70);

    int32_t first_a = ObjId_LookupMemberAddr(arg_1, 0);
    int32_t first_b = ObjId_LookupMemberAddr(arg_2, 0);
    int32_t other_a = first_a;
    int32_t other_b;
    int32_t dist_first;

    if (arg_3 == 0)
        other_a = ObjId_LookupMemberAddr(arg_1, 1);
    other_b = ObjId_LookupMemberAddr(arg_2, 1);

    dist_first = Math_ApproxDistanceShortPoints((void *)first_a, (void *)first_b);
    return dist_first - Math_ApproxDistanceShortPoints((void *)other_a, (void *)other_b);
}

/* 0x427ce0 */
uint32_t fn_427ce0(void)
{
    AM_TRACE(0x427ce0);
    return 0;
}

/* 0x427cf0 */
AM_THISCALL int32_t fn_427cf0(uint32_t arg_1)
{
    AM_TRACE(0x427cf0);
    int32_t index = (int32_t)arg_1;
    index >>= 0x1a;
    index &= 0x7;
    index--;
    struct Army *army = Army_Get(index);
    int32_t result = (int32_t)(uint8_t)army->deploy_count + army->item_count;
    return result;
}

/* 0x427d10 */
AM_THISCALL int32_t ArmyOfId_GetField0Plus1_427d10(uint32_t arg_1)
{
    AM_TRACE(0x427d10);
    int32_t index = (int32_t)arg_1;
    index >>= 0x1a;
    index &= 0x7;
    index--;
    struct Army *army = Army_Get(index);
    return army->item_count + 1;
}

/* 0x427d20 */
AM_THISCALL int32_t fn_427d20(struct ObjE4 *this)
{
    AM_TRACE(0x427d20);
    return this->field_0x0ba;
}

/* 0x427d30 */
AM_THISCALL int32_t Obj416430_GetRequestedSpeed_427d30(int32_t arg_1)
{
    AM_TRACE(0x427d30);
    return (int16_t)(*(struct GameWnd *)arg_1).field_0x0b8;
}
