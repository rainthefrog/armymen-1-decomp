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

/* 0x4232e0 */
uint32_t ObjectDefinition_GetDefaultCount(void)
{
    return g_defaultDefinitionCount;
}

/* 0x4232f0 */
uint32_t AM_FASTCALL Obj_CallFn43b020OnField0x10IfNonNull_4232f0(struct Game *receiver)
{
    uint32_t dispatch_result = 0;
    void (*frame_handler)(void) = receiver->frame_handler;
    if (frame_handler != 0) {
        dispatch_result = ((struct ObjUntyped *)((int32_t)(uintptr_t)frame_handler))->Obj43b480_JumpTableOnField0x4_43b020();
    }
    return dispatch_result;
}

/* 0x423300 */
void AM_FASTCALL ArmyItem_ChooseDefenderTarget(struct ArmyItem *attacker, struct ArmyItem *defender)
{

    if (attacker == NULL || defender == NULL) {
        return;
    }

    struct Sprite *attacker_obj = (struct Sprite *)(uintptr_t)attacker->link_object;
    struct Sprite *defender_obj = (struct Sprite *)(uintptr_t)defender->link_object;
    if (attacker_obj == NULL || defender_obj == NULL) {
        return;
    }

    int32_t attacker_army = (((int32_t)attacker->object_id >> 26) & 7) - 1;
    int32_t defender_army = (((int32_t)defender->object_id >> 26) & 7) - 1;
    if (attacker_army == defender_army) {
        return;
    }

    struct Sprite *cur_target = (struct Sprite *)(uintptr_t)defender_obj->previous_point;
    struct Sprite *chosen = attacker_obj;

    if (cur_target != attacker_obj && cur_target != NULL) {
        int32_t attacker_priority = (int32_t)ReturnConst_5();
        int32_t target_priority = (int32_t)ReturnConst_5();
        uint32_t target_position = ((struct Trooper *)((int32_t)(uintptr_t)cur_target))->TargetNode_GetPackedOwnerPosition();
        uint32_t attacker_position = ((struct Trooper *)((int32_t)(uintptr_t)attacker_obj))->TargetNode_GetPackedOwnerPosition();
        uint32_t defender_position = ((struct Trooper *)((int32_t)(uintptr_t)defender_obj))->TargetNode_GetPackedOwnerPosition();

        if (attacker_priority < target_priority) {
            chosen = cur_target;
        } else if (attacker_priority == target_priority) {
            int32_t target_distance = Math_ApproximatePointDistance(&target_position, &defender_position);
            int32_t attacker_distance = Math_ApproximatePointDistance(&attacker_position, &defender_position);
            if (target_distance <= attacker_distance) {
                chosen = cur_target;
            }
        }
    }

    defender_obj->previous_point = (int32_t)(uintptr_t)chosen;
}

/* 0x4233e0 */
uint32_t NodeReference::NodeReference_MoveNode(void)
{
    struct NodeReference * node_reference = this;
    struct Sarge *node;

    node = (struct Sarge *)(uintptr_t)node_reference->node;
    return TargetGrid_MoveCellNode(node_reference->node_move_argument, (int32_t)node_reference->node,
                     (struct Sarge *)(uintptr_t)node->update_position,
                     node->position);
}

/* 0x423400 */
uint32_t ObjUntyped::ArmyItem_RefreshTargets(void)
{
    int32_t army_item = (int32_t)this;
    struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)army_item;
    int32_t target_mode = item->position;
    struct Trooper *candidate = (struct Trooper *)(uintptr_t)((struct ObjUntyped *)(army_item))->Obj_GetField0cOfPtr10_OrZero();

    if (candidate == NULL)
        return 0;

    int32_t candidate_kind = (int32_t)(((uint32_t)((int32_t)candidate->object_id >> 22)) & 0xf) - 1;

    if (target_mode == 1) {
        struct ArmyItem *group = (struct ArmyItem *)(uintptr_t)item->cell;
        int32_t last_slot_index = group->last_trooper_index;

        if (last_slot_index >= 0) {
            struct Trooper *first = candidate;
            for (int32_t i = 0; i <= group->last_trooper_index; i++) {
                struct Trooper *entry = group->troopers[i];
                if (candidate_kind == 1)
                    candidate = ArmyItem_FindNearestLivingTrooper((struct ArmyItem *)first,
                                          &entry->position);
                entry->target = candidate;
            }
            return (uint32_t)(uintptr_t)group;
        }
        return item->cell;
    }

    if (candidate_kind == 1) {
        uint32_t item_position = ((struct Trooper *)(army_item))->TargetNode_GetPackedOwnerPosition();
        candidate = ArmyItem_FindNearestLivingTrooper((struct ArmyItem *)candidate, &item_position);
    }
    ((struct Trooper *)(uintptr_t)item->cell)->target = candidate;
    return item->cell;
}

/* 0x4234c0 */
uint32_t ObjUntyped::NodeList_RefreshFlaggedNodes(void)
{
    int32_t list_index = (int32_t)this;
    if (g_targetGridReady != 0) {
        int32_t node_address = *(int32_t *)((char *)g_armyTargetListAddress + list_index * 4);
        while (node_address != 0) {
            uint32_t flag_match = TargetNode_HasFlags((struct CObArray *)(node_address), 0x8000000);
            if (flag_match != 0) {
                ((struct TargetNode *)(node_address))->TargetNode_ValidateCandidate();
            }
            node_address = *(int32_t *)node_address;
        }
    }
    return 0;
}

/* 0x423500 */
uint32_t AM_FASTCALL NodeList_LinkOwner(uint32_t arg_1, uint32_t arg_2, struct TargetOwner *node_owner, uint32_t arg_4)
{

    if (TargetGrid_RegisterObject(arg_1, arg_2, node_owner, arg_4) != 0) {
        node_owner->node = NULL;
        return 1;
    }
    if (node_owner->node != NULL) {
        return 0;
    }
    return 1;
}

/* 0x423540 */
uint32_t ObjUntyped::NodeList_UnlinkOwner(void)
{
    void * node_owner = (void *)this;
    ((struct TargetNode *)(node_owner))->TargetGrid_UnregisterObject();
    return 0;
}

/* 0x423550 */
uint32_t Nop_423550(void)
{
    return 0;
}
