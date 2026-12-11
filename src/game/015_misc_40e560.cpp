#include <windows.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/015_misc_40e560.h"

/* 0x40e560 */
void MapObject::Rec4e30ec_ClearPosAndGridMask_40e560(void)
{
    struct MapObject * rec = this;
    AM_TRACE(0x40e560);
    if (g_4e3ab4 == 0)
        return;
    ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)rec, NULL);
    rec->field_0x070 |= 0x60;
    rec->point_x = 0;
    rec->point_y = 0;
    rec->cell = 0;
    rec->embedded_sprite &= ~1u;
    if (rec->object != 0)
        ((struct MapObject *)(rec->object))->Obj_ClearByte4_458b30();
    ObjE4_ForceRelinkGridCells_42d4e0(&rec->embedded_sprite, 1);
}

/* 0x40e5c0 */
uint32_t AM_FASTCALL Rec4e30ec_SetPosition(struct MapObject *rec, int16_t *pos)
{
    AM_TRACE(0x40e5c0);
    ObjHead_449bf0((struct ObjHead *)rec, pos);
    rec->field_0x070 = (uint8_t)((rec->field_0x070 & 0xdf) | 0x40);
    rec->embedded_sprite |= 1;
    rec->field_0x08c = pos[0];
    rec->position_y = pos[1];
    ObjE4_ForceRelinkGridCells_42d4e0(&rec->embedded_sprite, 1);
    return Rec4e30ec_UpdateCells_40ce70(rec, 0, 0);
}

/* 0x40e600 */
uint32_t AM_FASTCALL Obj_CheckKindValueAtLeast_40e600(struct Obj42ff20 *obj, int16_t height)
{
    AM_TRACE(0x40e600);
    uint32_t type = (obj->head.field_0x000 >> 16) & 0x3f;
    if (type == 2 || type == 26 || (type == 10 && obj->field_0x06a == 11))
        return 0;

    if (height > ((struct ObjHead *)(&obj->head))->Obj_GetKindValuePlusCellNibble_449f20())
        return 0;

    uint8_t threshold = obj->field_0x078;
    if (threshold == 0)
        return 1;

    if (g_game->net_role != 0)
        return threshold <= 250;

    uint32_t roll = lib_rand();
    return (roll & 0xff) > obj->field_0x078;
}

/* 0x40e680 */
uint32_t Nop_40e680(void)
{
    AM_TRACE(0x40e680);
    return 0;
}

/* 0x40e690 */
uint32_t ObjUntyped::Forward_Rect_ContainsPoint16_WithG_4e2ff4_40e690(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40e690);
    return Rect_ContainsPoint16(a_4e2ff4, (void *)arg_1);
}

/* 0x40e6a0 */
void ObjUntyped::Rec4e30ec_ClearForKey_40e6a0(void)
{
    int32_t key = (int32_t)this;
    AM_TRACE(0x40e6a0);
    for (int32_t i = 0; i < g_4e30e8_count; i++) {
        struct MapObject *r = &g_4e30ec_recs[i];
        if (r->army_list_class == 6 || r->field_0x074 != key)
            continue;
        ((struct MapObject *)((int32_t)r))->Rec4e30ec_ClearPosAndGridMask_40e560();
        r->field_0x070 |= 0x24;
    }
}

/* 0x40e700 */
uint32_t ClearForKeyWhereArmyFieldZero_40e700(void)
{
    AM_TRACE(0x40e700);
    int *esi = (int *)(&g_armies[0].active);
    int edi = 0;
    while (1) {
        if (esi == 0) {
            ((struct ObjUntyped *)(0))->Rec4e30ec_ClearForKey_40e6a0();
        }
        esi += 0x19e8;
        edi++;
        if (esi >= (int *)a_4ff950) {
            break;
        }
    }
    return 0;
}
