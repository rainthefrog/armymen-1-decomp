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

#include "hybrid/040_misc_4232e0.h"

/* 0x4232e0 */
uint32_t fn_4232e0(void)
{
    AM_TRACE(0x4232e0);
    return g_rockToSitemCount;
}

/* 0x4232f0 */
uint32_t AM_FASTCALL Obj_CallFn43b020OnField0x10IfNonNull_4232f0(struct Game *self_)
{
    AM_TRACE(0x4232f0);
    uint32_t result = 0;
    void (*frame_handler)(void) = self_->frame_handler;
    if (frame_handler != 0) {
        result = ((struct ObjUntyped *)((int32_t)(uintptr_t)frame_handler))->Obj43b480_JumpTableOnField0x4_43b020();
    }
    return result;
}

/* 0x423300 */
void AM_FASTCALL ArmyItem_SetDefenderTarget_423300(struct ArmyItem *attacker, struct ArmyItem *defender)
{
    AM_TRACE(0x423300);

    if (attacker == NULL || defender == NULL) {
        return;
    }

    struct ObjE4 *attacker_obj = (struct ObjE4 *)(uintptr_t)attacker->link_object;
    struct ObjE4 *defender_obj = (struct ObjE4 *)(uintptr_t)defender->link_object;
    if (attacker_obj == NULL || defender_obj == NULL) {
        return;
    }

    int32_t attacker_army = (((int32_t)attacker->unit_type >> 26) & 7) - 1;
    int32_t defender_army = (((int32_t)defender->unit_type >> 26) & 7) - 1;
    if (attacker_army == defender_army) {
        return;
    }

    struct ObjE4 *cur_target = (struct ObjE4 *)(uintptr_t)defender_obj->previous_point;
    struct ObjE4 *chosen = attacker_obj;

    if (cur_target != attacker_obj && cur_target != NULL) {
        int32_t prio_new = (int32_t)ReturnConst_5_449a80();
        int32_t prio_cur = (int32_t)ReturnConst_5_449a80();
        uint32_t pos_cur = ((struct Trooper *)((int32_t)(uintptr_t)cur_target))->Obj_GetDwordAtField0xcPtrPlus4_43afa0();
        uint32_t pos_new = ((struct Trooper *)((int32_t)(uintptr_t)attacker_obj))->Obj_GetDwordAtField0xcPtrPlus4_43afa0();
        uint32_t pos_self = ((struct Trooper *)((int32_t)(uintptr_t)defender_obj))->Obj_GetDwordAtField0xcPtrPlus4_43afa0();

        if (prio_new < prio_cur) {
            chosen = cur_target;
        } else if (prio_new == prio_cur) {
            int32_t dist_cur = Math_ApproxDistanceShortPoints(&pos_cur, &pos_self);
            int32_t dist_new = Math_ApproxDistanceShortPoints(&pos_new, &pos_self);
            if (dist_cur <= dist_new) {
                chosen = cur_target;
            }
        }
    }

    defender_obj->previous_point = (int32_t)(uintptr_t)chosen;
}

/* 0x4233e0 */
uint32_t Rec4273e0::fn_4233e0(void)
{
    struct Rec4273e0 * self_ = this;
    struct Obj4490d0 *node;

    AM_TRACE(0x4233e0);
    node = (struct Obj4490d0 *)(uintptr_t)self_->field_0x00c;
    return ListTable691a00_MoveNode(self_->field_0x004, (int32_t)self_->field_0x00c,
                     (struct Obj4490d0 *)(uintptr_t)node->field_0x010,
                     node->field_0x004);
}

/* 0x423400 */
uint32_t ObjUntyped::Obj_SetField0x30FromPtr10Field0c_423400(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x423400);
    struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)arg_1;
    int32_t mode = item->position;
    struct Trooper *candidate = (struct Trooper *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Obj_GetField0cOfPtr10_OrZero();

    if (candidate == NULL)
        return 0;

    int32_t kind = (int32_t)(((uint32_t)((int32_t)candidate->object_id >> 22)) & 0xf) - 1;

    if (mode == 1) {
        struct ArmyItem *group = (struct ArmyItem *)(uintptr_t)item->field_0x00c;
        int32_t count = group->last_used_index;

        if (count >= 0) {
            struct Trooper *first = candidate;
            for (int32_t i = 0; i <= group->last_used_index; i++) {
                struct Trooper *entry = group->unit_slots[i];
                if (kind == 1)
                    candidate = ArmyItem_FindNearestSlotToPoint((struct ArmyItem *)first,
                                          &entry->position);
                entry->target = candidate;
            }
            return (uint32_t)(uintptr_t)group;
        }
        return item->field_0x00c;
    }

    if (kind == 1) {
        uint32_t loc_0 = ((struct Trooper *)(arg_1))->Obj_GetDwordAtField0xcPtrPlus4_43afa0();
        candidate = ArmyItem_FindNearestSlotToPoint((struct ArmyItem *)candidate, &loc_0);
    }
    ((struct Trooper *)(uintptr_t)item->field_0x00c)->target = candidate;
    return item->field_0x00c;
}

/* 0x4234c0 */
uint32_t ObjUntyped::Table691968_RevalidateNodesHavingAllFlagBits_4234c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4234c0);
    if (g_691978 != 0) {
        int32_t esi = *(int32_t *)((char *)a_691968 + arg_1 * 4);
        while (esi != 0) {
            uint32_t result = Obj_HasAllFlagBits((struct CObArray *)(esi), 0x8000000);
            if (result != 0) {
                ((struct TargetNode *)(esi))->Obj_RevalidateField14AndSetField10_43a9b0();
            }
            esi = *(int32_t *)esi;
        }
    }
    return 0;
}

/* 0x423500 */
uint32_t AM_FASTCALL Node691968_CreateForOwner(uint32_t arg_1, uint32_t arg_2, struct Node691968Owner *owner, uint32_t arg_4)
{
    AM_TRACE(0x423500);

    if (List691968_AllocAndLinkNodeForObj(arg_1, arg_2, owner, arg_4) != 0) {
        owner->node = NULL;
        return 1;
    }
    if (owner->node != NULL) {
        return 0;
    }
    return 1;
}

/* 0x423540 */
uint32_t ObjUntyped::Obj_Unlink_423540(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x423540);
    ((struct TargetNode *)(arg_1))->List691968_UnlinkObjAndFree();
    return 0;
}

/* 0x423550 */
uint32_t Nop_423550(void)
{
    AM_TRACE(0x423550);
    return 0;
}
