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
uint32_t AM_FASTCALL Game_GetFrameHandlerRange(struct Game *receiver)
{
    uint32_t dispatch_result = 0;
    void (*frame_handler)(void) = receiver->frame_handler;
    if (frame_handler != 0) {
        dispatch_result = ((struct ObjUntyped *)((int32_t)(uintptr_t)frame_handler))->Object_GetRangeByField0x04();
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

    int32_t attacker_army = OBJID_ARMY_PLUS1((int32_t)attacker->object_id) - 1;
    int32_t defender_army = OBJID_ARMY_PLUS1((int32_t)defender->object_id) - 1;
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
uint32_t NodeReference::MoveNode(void)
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
    struct Trooper *potential_target = (struct Trooper *)(uintptr_t)((struct ObjUntyped *)(army_item))->Obj_GetField0cOfPtr10_OrZero();

    if (potential_target == NULL)
        return 0;

    int32_t potential_target_type = (int32_t)(((uint32_t)((int32_t)potential_target->object_id >> OBJID_TYPE_SHIFT)) & OBJID_TYPE_MASK) - 1;

    if (target_mode == 1) {
        struct ArmyItem *group = (struct ArmyItem *)(uintptr_t)item->cell;
        int32_t last_slot_index = group->last_trooper_index;

        if (last_slot_index >= 0) {
            struct Trooper *first = potential_target;
            for (int32_t i = 0; i <= group->last_trooper_index; i++) {
                struct Trooper *entry = group->troopers[i];
                if (potential_target_type == OBJ_TYPE_UNIT - 1)
                    potential_target = ArmyItem_FindNearestLivingTrooper((struct ArmyItem *)first,
                                          &entry->position);
                entry->target = potential_target;
            }
            return (uint32_t)(uintptr_t)group;
        }
        return item->cell;
    }

    if (potential_target_type == OBJ_TYPE_UNIT - 1) {
        uint32_t item_position = ((struct Trooper *)(army_item))->TargetNode_GetPackedOwnerPosition();
        potential_target = ArmyItem_FindNearestLivingTrooper((struct ArmyItem *)potential_target, &item_position);
    }
    ((struct Trooper *)(uintptr_t)item->cell)->target = potential_target;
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
                ((struct TargetNode *)(node_address))->ValidatePotentialTarget();
            }
            node_address = *(int32_t *)node_address;
        }
    }
    return 0;
}

/* 0x423500 */
uint32_t AM_FASTCALL NodeList_LinkOwner(uint32_t army_idx, uint32_t type, struct TargetOwner *node_owner, uint32_t flags)
{

    if (TargetGrid_RegisterObject(army_idx, type, node_owner, flags) != 0) {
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
uint32_t ArmyItem_Nop(void)
{
    return 0;
}
