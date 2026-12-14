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

/* 0x43a360 */
uint32_t TargetGrid_Init(void)
{
    g_firstArmyTargetList = 0;
    g_secondArmyTargetList = 0;
    g_targetGridReady = 0;
    g_thirdArmyTargetList = 0;
    g_targetGridCells = 0;
    g_fourthArmyTargetList = 0;
    g_allocatedTargetCellCount = 0;
    g_targetGridDivisor = 0x10;
    g_targetGridRounding = 8;
    TargetGrid_AllocateCells(g_footprintGridStride, g_cellListStride);
    g_targetGridReady = 1;
    return 0;
}

/* 0x43a3c0 */
uint32_t ObjectCellGrid_Nop1(void)
{
    return 0;
}

/* 0x43a3d0 */
uint32_t TargetGrid_FreeArmyNodes(void)
{

    uint32_t ret = g_targetGridReady;
    if (ret != 0) {
        struct TargetNode **head = g_armyTargetLists;
        while ((uintptr_t)head < (uintptr_t)&g_targetGridReady) {
            struct TargetNode *node = *head;
            while (node != NULL) {
                struct TargetNode *next = node->next_in_army;
                ((struct TargetNode *)(node))->TargetGrid_UnregisterObject();
                node = next;
            }
            *head = NULL;
            head++;
        }
        ret = TargetGrid_Shutdown();
        g_targetGridReady = 0;
    }
    return ret;
}

/* 0x43a420 */
uint32_t AM_FASTCALL TargetGrid_RegisterObject(int32_t army_idx, uint32_t type, struct TargetOwner *owner, uint32_t flags)
{

    if (g_targetGridReady == 0) {
        return 1;
    }

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)lib_malloc(0x140);
    if (node == NULL) {
        return 1;
    }

    memset(node, 0, 0x140);
    node->flags = flags;
    node->type = type;
    node->owner = owner;
    owner->node = node;

    ((struct TargetNode *)((int32_t)(uintptr_t)node))->LoadTypeParameters();
    if (((struct ObjUntyped *)((int32_t)(uintptr_t)node))->TargetGrid_LinkCellNode(owner->point) != 0) {
        ((struct TargetNode *)(node))->TargetGrid_UnregisterObject();
        return 1;
    }

    ((struct Sprite *)((int32_t)(uintptr_t)node))->TargetGrid_FindObjectCellNode();
    node->next_in_army = g_armyTargetLists[army_idx];
    g_armyTargetLists[army_idx] = node;
    return 0;
}

/* 0x43a4c0 */
uint32_t AM_FASTCALL TargetGrid_AllocateCells(int32_t map_width, int32_t map_height)
{

    uint32_t eax;
    eax = g_targetGridReady;
    int32_t ebx;
    ebx = map_height;
    int32_t esi;
    esi = map_width;
    int32_t ebp;
    ebp = 1;

    if (eax == 0) {
        goto	skip_call;
    }
    TargetGrid_FreeArmyNodes();
    g_targetGridReady = 0;

skip_call:
    {
        int32_t ecx;
        ecx = g_targetGridRounding;
        int32_t div;
        div = g_targetGridDivisor;
        int32_t res1, res2;
        int32_t product;
        int32_t alloc_size;
        void *mem;

        res1 = (esi + ecx) / div;
        res2 = (ebx + ecx) / div;
        g_targetGridWidth = res1;
        g_targetGridHeight = res2;
        product = res1 * res2;
        g_allocatedTargetCellCount = product;
        g_targetGridCellLimit = product;
        alloc_size = (product * 3) << 2;
        mem = (void *)lib_malloc(alloc_size);
        g_targetGridCells = (uint32_t)mem;
        if (mem != NULL) {
            uint32_t * p;
            p = (uint32_t *)mem;
            uint32_t dword_count;
            dword_count = alloc_size >> 2;
            uint32_t byte_count;
            byte_count = alloc_size & 3;
            uint32_t i;
            eax = 0;
            for (i = 0; i < dword_count; i++) {
                *p++ = eax;
            }
            uint8_t * bp;
            bp = (uint8_t *)p;
            for (i = 0; i < byte_count; i++) {
                *bp++ = 0;
            }
            ebp = 0;
        }
    }
    return (uint32_t)ebp;
}

/* 0x43a550 */
uint32_t TargetGrid_Shutdown(void)
{

    if (g_targetGridReady == 0) {
        return 0;
    }

    uint32_t table_address = g_targetGridCells;
    if (table_address == 0) {
        return 0;
    }

    if ((int32_t)g_allocatedTargetCellCount > 0) {
        int32_t index = 0;
        int32_t count;
        do {
            struct GridCell *table =
                (struct GridCell *)(uintptr_t)table_address;
            struct TargetNode *node = table[index].first_target_node;
            if (node != NULL) {
                do {
                    struct TargetNode *next = node->list_link;
                    ((struct ObjUntyped *)((int32_t)(uintptr_t)node))->TargetNode_UnlinkAndFree();
                    node = next;
                } while (node != NULL);
                table_address = g_targetGridCells;
            }

            count = (int32_t)g_allocatedTargetCellCount;
            ++index;
        } while (index < count);
    }

    uint32_t result = lib_free((void *)(uintptr_t)table_address);
    g_targetGridCells = 0;
    return result;
}

/* 0x43a5c0 */
uint32_t ObjUntyped::TargetGrid_LinkCellNode(uint32_t packed_point)
{
    int32_t target_node = (int32_t)this;

    uint32_t result = 1;

    if (g_targetGridReady == 0 || target_node == 0) {
        return result;
    }

    int32_t idx = TargetGrid_GetPointCell(packed_point);
    if (idx == -1) {
        return result;
    }

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)lib_malloc(0xc);
    if (node == NULL) {
        return result;
    }

    node->next_in_army = (struct TargetNode *)(uintptr_t)target_node;
    node->list_link = NULL;
    node->type = 0;

    TargetGrid_CellContainsObjectId(idx, target_node);

    struct GridCell *table = (struct GridCell *)(uintptr_t)g_targetGridCells;
    struct GridCell *entry = &table[idx];

    struct TargetNode *head = entry->first_target_node;
    if (head != NULL) {
        node->list_link = head;
        head->type = (uint32_t)(uintptr_t)node;
    }

    entry->first_target_node = node;
    node->type = (uint32_t)(uintptr_t)entry;

    result = 0;
    return result;
}

/* 0x43a640 */
uint32_t AM_FASTCALL TargetGrid_MoveCellNode(uint32_t unknown_unused_argument, int32_t old_cell, struct Sarge *object, uint32_t destination_point)
{
    uint32_t result = g_targetGridReady;
    uint32_t index = (uint32_t)(uintptr_t)object;
    struct GridCell *table;
    struct Sarge *node;
    struct Sarge *owner;
    uint32_t other;

    (void)unknown_unused_argument;
    if (g_targetGridReady == 0) {
        return result;
    }

    if ((uint16_t)index != 0) {
        int32_t source = TargetGrid_GetPointCell(index);
        if (source == -1) {
            return (uint32_t)source;
        }

        int32_t destination = TargetGrid_GetPointCell(destination_point);
        if (destination == -1 || source == destination) {
            return (uint32_t)destination;
        }

        table = (struct GridCell *)(uintptr_t)g_targetGridCells;
        table += source;
        if (table == NULL) {
            return (uint32_t)destination;
        }
        node = table->first_object;
        if (node == NULL) {
            return (uint32_t)destination;
        }

        for (;;) {
            owner = (struct Sarge *)(uintptr_t)node->object_id;
            if ((uintptr_t)owner->cell == (uintptr_t)(uint32_t)old_cell) {
                break;
            }
            node = (struct Sarge *)(uintptr_t)node->next_node;
            if (node == NULL) {
                return (uint32_t)destination;
            }
        }

        owner->target_cell_changed = 1;
        if (node->position != 0) {
            struct Sarge *previous =
                (struct Sarge *)(uintptr_t)node->position;
            previous->next_node = node->next_node;
        }
        if (node->next_node != 0) {
            struct Sarge *next =
                (struct Sarge *)(uintptr_t)node->next_node;
            next->position = node->position;
        }
        index = (uint32_t)destination;
        other = (uint32_t)(uintptr_t)node;
    } else {
        node = object;
        index = (uint32_t)(uintptr_t)object;
        other = (uint32_t)(uintptr_t)node;
    }

    table = (struct GridCell *)(uintptr_t)g_targetGridCells;
    table += index;
    if (table->first_object != NULL) {
        struct Sarge *tail = table->first_object;
        tail->position = other;
    }
    node->position = (uint32_t)(uintptr_t)table;
    node->next_node = (uint32_t)(uintptr_t)table->first_object;
    table->first_object = node;
    return (uint32_t)(uintptr_t)table;
}

/* 0x43a720 */
void AM_FASTCALL TargetNode_RemoveTargeter(struct TargetNode *node, struct TargetNode *target)
{

    if (target != NULL) {
        int32_t count = (int32_t)target->targeter_count;
        if (count > 0) {
            for (int32_t i = 0; i < count; i++) {
                if (target->targeters[i] == node) {
                    target->targeters[i] = NULL;
                    target->targeters[i] = target->targeters[count - 1];
                    count--;
                    i--;
                    target->targeter_count--;
                }
            }
        }
    }

    if (node->target == target) {
        node->target = NULL;
    }
}

/* 0x43a770 */
uint32_t ObjUntyped::TargetGrid_FindNearbyPotentialTarget(void)
{
    uint32_t target_node = (uint32_t)this;
    int32_t value;
    uint32_t node_value;
    uint32_t offset_cells[25];

    node_value = (uint32_t)((struct TargetNode *)((struct TargetNode *)target_node))->TargetGrid_GetObjectCell();
    value = ((struct ObjUntyped *)((int32_t)target_node))->TargetNode_GetOwnerHeading();
    if (value < 0)
        return 0;

    for (uint32_t i = 0; i < 25; i++)
        offset_cells[i] = 0xffffffffu;

    TargetGrid_ListOffsetCells((int32_t)node_value, value, offset_cells);
    return (uint32_t)TargetGrid_SelectPotentialTarget((struct TargetNode *)((int32_t)target_node), (int *)(offset_cells), 25);
}

/* 0x43a7d0 */
struct TargetNode * AM_FASTCALL TargetGrid_SelectPotentialTarget(struct TargetNode *node, int32_t *indices, int32_t n)
{
    struct TargetNode **potential_targets = (struct TargetNode **)g_targetPotentialTargets;
    uint32_t own_id = (uint32_t)node->owner->object_id;
    uint32_t own_pos = node->owner->point;
    int32_t army;
    int32_t found = 0;
    int32_t done = 0;
    int32_t i;

    memset(g_targetPotentialTargets, 0, 0x44);
    memset(g_firstPotentialTargetScoreAddress, 0, 0x22);
    army = (int32_t)OBJID_ARMY_PLUS1(own_id) - 1;

    for (i = 0; i < n; i++, indices++) {
        if (*indices >= 0) {
            struct TargetNode *link = ((struct GridCell *)(uintptr_t)g_targetGridCells)[*indices].first_target_node;
            for (; link != NULL; link = link->list_link) {
                struct TargetNode *target = link->next_in_army;
                struct TargetOwner *owner = target->owner;
                int32_t other = (int32_t)OBJID_ARMY_PLUS1((uint32_t)owner->object_id) - 1;
                if (other == -1 || other == army)
                    continue;
                if (Army_GetAffiliation(army, other) != 0)
                    continue;
                if (owner->hit_points == 0)
                    continue;
                if (node->type == 6 && target->type == 4
                    && (((struct Trooper *)owner)->action_state->sprite->flags & 0x40000000) != 0)
                    continue;
                if (Object_HasArmySighting(army, (struct Sarge *)owner) == 0)
                    continue;
                TargetGrid_SetFirstPotentialTarget((uint32_t)(uintptr_t)target, TargetNode_ScoreDistance(army, target, own_pos), (unsigned int *)(&found));
            }
            if (i >= 3 && found >= 16)
                done = 1;
        }
        if (done)
            break;
    }

    if (found != 0) {
        int32_t j;
        for (j = 0; j < found; j++) {
            struct TargetNode *c = potential_targets[j];
            if (TargetGrid_ContainsPotentialTarget((int32_t)(uintptr_t)c, (int32_t)(uintptr_t)node) != 0 || c->targeter_count < 0x40)
                return c;
        }
    }
    return NULL;
}

struct PotentialTargetScoreObject {
    uint8_t unknown_0x000[0x1a];
    uint16_t potential_target_score;
    uint8_t unknown_0x01c[0x11c];
    int8_t score_bias;
};

/* 0x43a950 */
uint32_t ObjUntyped::Object_StorePotentialTargetScore(void)
{
    struct PotentialTargetScoreObject * self_ = (struct PotentialTargetScoreObject *)this;
    uint32_t result = ((uint32_t)(int32_t)self_->score_bias +
                       (uint32_t)g_firstPotentialTargetScore - (uint32_t)g_secondPotentialTargetScore) & 0xffffu;
    self_->potential_target_score = (uint16_t)result;
    return result;
}

/* 0x43a970 */
uint32_t AM_FASTCALL TargetNode_IsOwnerEligible(uint32_t index, struct Sarge *obj)
{
    struct Sarge *inner;
    int32_t slot;

    inner = (struct Sarge *)obj->cell;
    if (inner->hit_points == 0) {
        return 0;
    }
    if (Object_HasArmySighting(index, inner) == 0) {
        return 0;
    }
    slot = OBJID_ARMY_PLUS1((int32_t)inner->object_id) - 1;
    return Army_GetAffiliation(index, slot) != 1;
}

/* 0x43a9b0 */
void TargetNode::ValidatePotentialTarget(void)
{
    struct TargetNode * node = this;
    struct TargetNode *target = node->candidate;
    uint32_t army = (uint32_t)(OBJID_ARMY_PLUS1(node->owner->object_id) - 1);

    if (target != NULL) {
        if (TargetNode_IsOwnerEligible(army, (struct Sarge *)((int32_t)target)) == 0) {
            target = NULL;
            node->candidate = NULL;
        }
    }

    if (target == NULL) {
        target = (struct TargetNode *)((struct ObjUntyped *)((uint32_t)node))->TargetGrid_FindNearbyPotentialTarget();
        if (target != NULL && TargetNode_IsOwnerEligible(army, (struct Sarge *)((int32_t)target)) == 0) {
            target = NULL;
        }
    }

    if (target != node->target) {
        TargetNode_LinkTarget((struct TargetNode *)((int32_t)target), (struct TargetNode *)((int32_t)node));
    }
}

/* 0x43aa10 */
uint32_t AM_FASTCALL TargetNode_LinkTarget(struct TargetNode *node, struct TargetNode *owner)
{

    if (owner->target != NULL && node != owner->target)
        TargetNode_RemoveTargeter(owner, owner->target);

    owner->target = node;

    if (node != NULL && node->targeter_count < 0x40) {
        uint32_t result = TargetGrid_ContainsPotentialTarget((int32_t)(uintptr_t)node,
                                    (int32_t)(uintptr_t)owner);
        if (result == 0) {
            node->targeters[node->targeter_count] = owner;
            node->targeter_count++;
        }
        return result;
    }

    return 0;
}

/* 0x43aa60 */
void TargetNode::TargetGrid_UnregisterObject(void)
{
    struct TargetNode * node = this;
    if (node == NULL)
        return;
    node->owner->node = NULL;
    int32_t army = (int32_t)OBJID_ARMY_PLUS1(node->owner->object_id) - 1;
    if (army != -1) {
        struct TargetNode **link = &g_armyTargetLists[army];
        while (*link != node) {
            if (*link == NULL)
                return;
            link = &(*link)->next_in_army;
        }
        *link = node->next_in_army;
        node->next_in_army = NULL;
    }
    int32_t r = ((struct Sprite *)((int32_t)node))->TargetGrid_FindObjectCellNode();
    if (r != 0)
        ((struct ObjUntyped *)(r))->TargetNode_UnlinkAndFree();
    for (int32_t i = 0; i < ARMY_COUNT; i++) {
        if (i == army)
            continue;
        for (struct TargetNode *n = g_armyTargetLists[i]; n != NULL; n = n->next_in_army) {
            if (n->target == node)
                n->target = NULL;
            if (n->candidate == node)
                n->candidate = NULL;
            int32_t cnt = n->targeter_count;
            for (int32_t k = 0; k < cnt; k++) {
                if (n->targeters[k] == node) {
                    n->targeters[k] = NULL;
                    n->targeters[k] = n->targeters[cnt - 1];
                    cnt--;
                    n->targeter_count = (uint16_t)cnt;
                    k--;
                }
            }
        }
    }
    lib_free(node);
}

struct Node691968Countdown {
    struct Node691968Countdown *army_next;
    uint8_t unknown_0x004[0x134];
    uint8_t countdown;
};

/* 0x43ab60 */
uint32_t TargetGrid_UpdateNodeTimers(void)
{
    void **cur = (void **)g_armyTargetListAddress;
    void **end = (void **)g_armyTargetListEnd;
    while ((int)cur < (int)end) {
        void *obj = *cur;
        while (obj != NULL) {
            struct Node691968Countdown *entry = (struct Node691968Countdown *)obj;
            if (entry->countdown != 0) {
                entry->countdown--;
            }
            obj = *(void **)obj;
        }
        cur++;
    }
    return 0;
}

/* 0x43ab90 */
uint32_t ObjUntyped::TargetNode_UnlinkAndFree(void)
{
    int32_t object = (int32_t)this;
    if (object == 0) {
        return 0;
    }
    struct Sarge * obj;
    obj = (struct Sarge *)object;
    int32_t next_node_value;
    next_node_value = obj->next_node;
    int32_t position_value;
    position_value = obj->position;
    if (next_node_value != 0) {
        struct Sarge * ptr_a;
        ptr_a = (struct Sarge *)next_node_value;
        ptr_a->position = 0;
        if (position_value == 0) {
            goto	free_node;
        }
        ptr_a->position = position_value;
    }
    if (position_value != 0) {
        struct Sarge * ptr_d;
        ptr_d = (struct Sarge *)position_value;
        ptr_d->next_node = 0;
        if (next_node_value != 0) {
            ptr_d->next_node = next_node_value;
        }
    }
free_node:
    lib_free((void *)(object));
    return 0;
}

/* 0x43abd0 */
void * AM_FASTCALL TargetGrid_FindNodeByObjectId(void *army_node, void *node_count_ptr, int32_t object_id)
{
    struct TargetNode *node = (struct TargetNode *)(army_node);

    if (node == NULL || object_id == 0 || *(const int32_t *)node_count_ptr <= 0) {
        return NULL;
    }

    while (node != NULL) {
        if (node->next_in_army->owner->object_id == object_id) {
            return node;
        }
        node = node->list_link;
    }

    return NULL;
}

/* 0x43ac10 */
uint32_t Sprite::TargetGrid_FindObjectCellNode(void)
{
    struct Sprite * self_ = this;

    if (self_ == NULL) {
        return 0;
    }

    struct Trooper *unit = self_->unit;
    uint32_t id = unit->object_id;

    int32_t idx = TargetGrid_GetPointCell((uint32_t)((struct Trooper *)((int32_t)(uintptr_t)self_))->TargetNode_GetPackedOwnerPosition());

    struct TargetNode *node = ((struct GridCell *)g_targetGridCells)[idx].first_target_node;

    uint32_t found = 0;
    while (node != NULL) {
        if (found != 0) {
            return (uint32_t)(uintptr_t)node;
        }

        struct TargetNode *p = node->next_in_army;
        struct TargetOwner *owner = p->owner;
        uint32_t uid = (uint32_t)owner->object_id;

        if (id != 0 && uid != 0 && id == uid) {
            found = 1;
        } else {
            node = node->list_link;
        }
    }

    return 0;
}

/* 0x43ac70 */
int32_t TargetNode::TargetGrid_GetObjectCell(void)
{
    struct TargetNode * node = this;
    if (node != NULL) {
        struct TargetOwner *owner = node->owner;
        int32_t type = (int32_t)node->type;

        if (type == 0 || (type > 0 && type <= 8)) {
            return TargetGrid_GetPointCell(owner->point);
        }
    }
    return -1;
}

/* 0x43aca0 */
int32_t AM_STDCALL TargetGrid_GetPointCell(uint32_t packed_point)
{
    int32_t esi = -1;
    uint32_t eax = Rect_ContainsPointByExtent(g_targetGridBounds, &packed_point);
    if (eax != 0) {
        int16_t high_word = (int16_t)(packed_point >> 16);
        int32_t eax_sar = high_word >> 8;
        int32_t ecx = g_targetGridHeight;
        if (eax_sar <= ecx) {
            int16_t low_word = (int16_t)packed_point;
            int32_t edx = g_targetGridWidth;
            int32_t ecx_sar = low_word >> 8;
            if (ecx_sar <= edx) {
                esi = eax_sar * edx + ecx_sar;
            }
        }
    }
    return esi;
}

/* 0x43acf0 */
int32_t ObjUntyped::ObjectNode_GetArmyIndex(void)
{
    int32_t node = (int32_t)this;
    int32_t result = -1;
    if (node != 0) {
        int32_t *ptr = *(int32_t **)(node + 0xc);
        result = (*ptr >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
        result -= 1;
    }
    return result;
}

/* 0x43ad10 */
int32_t ObjUntyped::ObjectNode_GetArmyIndexUnchecked(void)
{
    int32_t node = (int32_t)this;
    int32_t *ptr = *(int32_t **)(node + 0xc);
    int32_t val = *ptr;
    val >>= OBJID_ARMY_SHIFT;
    val &= OBJID_ARMY_MASK;
    val -= 1;
    return val;
}

/* 0x43ad20 */
uint32_t AM_FASTCALL TargetNode_ScoreDistance(int32_t army_idx, struct TargetNode *target, uint32_t origin_pos)
{
    uint32_t result = 0;

    if (target != NULL) {
        struct TargetOwner *owner = target->owner;
        uint32_t type = target->type;
        uint32_t target_pos = owner->point;
        uint32_t val;
        uint32_t val_sq;
        uint32_t mode;
        uint32_t dist;

        switch (type) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
            val = (uint32_t)(int32_t)owner->hit_points;
            break;
        default:
            val = origin_pos;
            break;
        }

        val_sq = val * val;
        mode = *(uint32_t *)(g_armySlotStorage + (size_t)(uint32_t)army_idx * sizeof(struct Army));
        dist = (uint32_t)Math_ApproximatePointDistance(&origin_pos, &target_pos);
        if (dist == 0) {
            dist = 1;
        }

        switch (mode) {
        case 0:
            return 1;
        case 1:
            return ((val_sq * val_sq) << 8) / dist;
        case 2:
            return (val_sq << 8) / dist;
        case 3:
            result = (val_sq << 8) / (dist * dist);
            break;
        default:
            break;
        }
    }
    return result;
}

/* 0x43ae10 */
void AM_FASTCALL TargetGrid_SetFirstPotentialTarget(uint32_t a1, uint16_t a2, uint32_t *rec)
{

    if (*rec == 0) {
        g_firstTargetPotentialTarget = a1;
        g_firstPotentialTargetScore = a2;
        *rec = 1;
    }
}

/* 0x43ae40 */
void TargetNode::LoadTypeParameters(void)
{
    struct TargetNode * node = this;
    uint32_t subtype;
    uint32_t type;
    const uint16_t *pair = NULL;

    subtype = (((uint32_t)node->owner->object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK_U) - 1U;
    type = node->type;

    switch (type) {
    case 1:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(subtype))->Template_GetTrooperCompositionRecord();
        break;
    case 2:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(subtype))->Template_GetVehicleRecord();
        break;
    case 5:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(5U))->Template_GetVehicleRecord();
        break;
    case 6:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(subtype))->Template_GetWeaponRecord();
        break;
    default:
        break;
    }

    if (pair != NULL) {
        node->first_type_parameter = pair[0];
        node->second_type_parameter = pair[1];
    } else {
        node->first_type_parameter = 1;
        node->second_type_parameter = 4;
    }
}

/* 0x43aec0 */
uint32_t AM_FASTCALL TargetGrid_ContainsPotentialTarget(int32_t node_address, int32_t potential_target)
{
    if (node_address == potential_target) {
        return 0;
    }

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)node_address;
    struct TargetNode *target = (struct TargetNode *)(uintptr_t)potential_target;
    uint32_t count = node->targeter_count;

    for (uint32_t i = 0; i < count; i++) {
        struct TargetNode *entry = node->targeters[i];
        if (entry != NULL && entry == target) {
            return 1;
        }
    }

    return 0;
}

/* 0x43af00 */
uint32_t AM_FASTCALL TargetGrid_ContainsPotentialTargetId(int32_t node, int32_t object_id)
{
    uint32_t result = 0;
    int32_t *esi = *(int32_t **)(node + 0xc);

    if (object_id != 0 && esi != 0) {
        int32_t *edx = (int32_t *)g_targetPotentialTargets;
        int32_t *end = (int32_t *)g_targetPotentialTargetLastSlot;
        do {
            if (edx >= end) {
                break;
            }
            if (*edx != 0) {
                int32_t *ecx = *(int32_t **)(*edx + 0xc);
                if (ecx != 0 && *ecx == *esi) {
                    result = 1;
                }
            }
            edx++;
        } while (result == 0);
    }

    return result;
}

/* 0x43af40 */
uint32_t AM_FASTCALL TargetGrid_CellContainsObjectId(int32_t cell, int32_t target_node)
{
    uint32_t result = 0;
    int *target_ptr;
    int target_value;
    int *table_entry;
    int *item;
    int item_value;

    target_ptr = *(int **)(target_node + 0xc);
    target_value = *target_ptr;

    int index = cell + (cell * 2);

    table_entry = *(int **)(g_targetGridCells + index * 4 + 8);

    while (table_entry != 0) {
        item = (int *)(*table_entry);
        item_value = 0;

        if (item != 0) {
            int *item_ptr = *(int **)(item + 0xc);
            if (item_ptr != 0) {
                item_value = *item_ptr;
            }
        }

        if (item_value == 0 || target_value == 0 || item_value != target_value) {
            table_entry = *(int **)(table_entry + 2);
        } else {
            result = 1;
            break;
        }
    }

    return result;
}

/* 0x43af90 */
uint32_t ObjUntyped::TargetNode_GetOwnerPosition(void)
{
    int32_t self = (int32_t)this;
    uint32_t result = g_emptyPosition;
    if (self != 0) {
        result = ((struct Trooper *)(self))->TargetNode_GetPackedOwnerPosition();
    }
    return result;
}

/* 0x43afa0 */
uint32_t Trooper::TargetNode_GetPackedOwnerPosition(void)
{
    struct Trooper * self = this;
    struct Trooper *inner = (struct Trooper *)(uintptr_t)(uint32_t)self->cell;
    return inner->packed_position;
}

/* 0x43afb0 */
int32_t ObjUntyped::TargetNode_GetOwnerHeading(void)
{
    int32_t node = (int32_t)this;
    int32_t *v = (int32_t *)node;
    int32_t edx = v[1];
    if (edx != 0 && edx > 0 && edx < 7) {
        int32_t *ptr = (int *)(v[3]);
        return (int16_t)ptr[2];
    }
    return 0;
}

/* 0x43afd0 */
uint32_t ObjUntyped::Node_GetLinkedRecord(void)
{
    int32_t node = (int32_t)this;
    if (node != 0) {
        return ((struct NetConnection *)node)->linked_record;
    }
    return 0;
}

/* 0x43afe0 */
uint32_t ObjUntyped::Obj_GetField0cOfPtr10_OrZero(void)
{
    int32_t self_ = (int32_t)this;
    if (self_ != 0) {
        struct NetConnection *obj = (struct NetConnection *)self_;
        struct NetConnection *field10 = (struct NetConnection *)(obj->linked_record);
        if (field10 != 0) {
            return field10->map_object_cell_alias;
        }
    }
    return 0;
}

/* 0x43b000 */
uint32_t ObjUntyped::GetDword10IfNonNull(void)
{
    int32_t record = (int32_t)this;
    uint32_t result = 0;
    if (record != 0) {
        struct NetConnection *obj = (struct NetConnection *)record;
        result = obj->linked_record;
    }
    return result;
}

/* 0x43b010 */
uint32_t ObjUntyped::Object_GetChildPayload(void)
{
    int32_t holder = (int32_t)this;
    struct ObjectChildHolder *self_ = (struct ObjectChildHolder *)(uintptr_t)(uint32_t)holder;
    struct ObjectChildRecord *child;

    child = self_->child;
    if (child != NULL) {
        return child->child_payload;
    }
    return 0;
}

/* 0x43b020 */
uint32_t ObjUntyped::Object_GetRangeByField0x04(void)
{
    int32_t trooper = (int32_t)this;
    uint32_t eax = 0;
    int32_t edx = (int)(((struct Trooper *)trooper)->position);
    if (edx < 6) {
        switch (edx) {
            case 1:
                eax = ((struct ArmyItem *)(trooper))->GetMaxWeaponRange();
                break;
            case 2:
            case 4:
            case 5:
                eax = ((struct ObjUntyped *)(trooper))->Object_GetWeaponRange();
                break;
            default:
                break;
        }
    }
    return eax;
}

/* 0x43b060 */
uint32_t Trooper::Point_ApproximateDistance(void)
{
    struct Trooper * self = this;

    uint32_t result = 0;
    if (self->previous_position != 0) {
        uint32_t res_afa0;
        uint32_t res_af90;

        res_afa0 = (uint32_t)((struct Trooper *)((int32_t)(uintptr_t)self))->TargetNode_GetPackedOwnerPosition();
        res_af90 = (uint32_t)((struct ObjUntyped *)(self->previous_position))->TargetNode_GetOwnerPosition();
        result = (uint32_t)Math_ApproximatePointDistance((void *)&res_afa0, (void *)&res_af90);
    }
    return result;
}

/* 0x43b0a0 */
uint32_t AM_FASTCALL TargetNode_GetTargetPosition(int32_t trooper, uint32_t unknown_unused_argument)
{
    (void)unknown_unused_argument;
    uint32_t result = g_emptyPosition;
    if (trooper != 0) {
        struct Trooper *obj = (struct Trooper *)(uintptr_t)trooper;
        if (obj->previous_position != 0) {
            result = ((struct ObjUntyped *)(obj->previous_position))->TargetNode_GetOwnerPosition();
        }
    }
    return result;
}

/* 0x43b0c0 */
uint32_t AM_FASTCALL TargetGrid_ListOffsetCells(int32_t base, int32_t key, void *out)
{
    uint32_t *table = (uint32_t *)g_targetCellOffsetTable;
    struct CellOffset *p;
    uint32_t *dst;
    uint32_t val = 0;
    int i;

    p = (struct CellOffset *)(uintptr_t)table[key >> 4];
    p++;
    dst = (uint32_t *)out;
    *dst = (uint32_t)base;
    dst++;

    for (i = 24; i != 0; i--) {
        val = (uint32_t)(int32_t)p->offset_y * g_targetGridWidth
            + (uint32_t)base
            + (uint32_t)(int32_t)p->offset_x;
        if ((int32_t)val >= 0 && (int32_t)val < (int32_t)g_targetGridCellLimit) {
            *dst = val;
            dst++;
        }
        p++;
    }
    return val;
}

/* 0x43b110 */
uint32_t AM_FASTCALL TargetNode_UpdateFlags(struct TargetNode *node, uint32_t mask, int32_t clear)
{
    if (node == NULL) {
        return 0;
    }
    if (clear != 0) {
        return node->flags &= ~mask;
    }
    node->flags |= mask;
    return 0;
}

/* 0x43b130 */
uint32_t AM_FASTCALL TargetNode_HasFlags(struct CObArray *node, uint32_t flags)
{
    if (node != 0) {
        if ((node->size & flags) == flags) {
            return 1;
        }
    }
    return 0;
}
