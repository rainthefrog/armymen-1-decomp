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

#include "hybrid/075_grid_2.h"

/* 0x43a360 */
uint32_t Grid691a00_Init(void)
{
    AM_TRACE(0x43a360);
    g_nodeLists = 0;
    g_69196c = 0;
    g_691978 = 0;
    g_691970 = 0;
    g_gridCells = 0;
    g_691974 = 0;
    g_6919f0 = 0;
    g_6919ec = 0x10;
    g_6919c4 = 8;
    Grid691a00_AllocCells(g_4e2f9c, g_4e2fa0);
    g_691978 = 1;
    return 0;
}

/* 0x43a3c0 */
uint32_t Nop_43a3c0(void)
{
    AM_TRACE(0x43a3c0);
    return 0;
}

/* 0x43a3d0 */
uint32_t Lists691968_FreeAllNodesThenTable691a00(void)
{
    AM_TRACE(0x43a3d0);

    uint32_t ret = g_691978;
    if (ret != 0) {
        struct TargetNode **head = g_691968_lists;
        while ((uintptr_t)head < (uintptr_t)&g_691978) {
            struct TargetNode *node = *head;
            while (node != NULL) {
                struct TargetNode *next = node->army_next;
                ((struct TargetNode *)(node))->List691968_UnlinkObjAndFree();
                node = next;
            }
            *head = NULL;
            head++;
        }
        ret = Table691a00_FreeAllNodeListsAndTable();
        g_691978 = 0;
    }
    return ret;
}

/* 0x43a420 */
uint32_t AM_FASTCALL List691968_AllocAndLinkNodeForObj(int32_t army_idx, uint32_t kind, struct Node691968Owner *owner, uint32_t flags)
{
    AM_TRACE(0x43a420);

    if (g_691978 == 0) {
        return 1;
    }

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)lib_malloc(0x140);
    if (node == NULL) {
        return 1;
    }

    memset(node, 0, 0x140);
    node->flags_bitmask = flags;
    node->field_0x004 = kind;
    node->field_0x00c = owner;
    owner->node = node;

    ((struct TargetNode *)((int32_t)(uintptr_t)node))->Obj_LoadRecordPairByKind_43ae40();
    if (((struct ObjUntyped *)((int32_t)(uintptr_t)node))->Grid691a00_AppendNodeToCellList(owner->point) != 0) {
        ((struct TargetNode *)(node))->List691968_UnlinkObjAndFree();
        return 1;
    }

    ((struct ObjE4 *)((int32_t)(uintptr_t)node))->Grid6919f8_FindCellListNodeForObj();
    node->army_next = g_691968_lists[army_idx];
    g_691968_lists[army_idx] = node;
    return 0;
}

/* 0x43a4c0 */
uint32_t AM_FASTCALL Grid691a00_AllocCells(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x43a4c0);

    uint32_t eax;
    eax = g_691978;
    int32_t ebx;
    ebx = arg_2;
    int32_t esi;
    esi = arg_1;
    int32_t ebp;
    ebp = 1;

    if (eax == 0) {
        goto	skip_call;
    }
    Lists691968_FreeAllNodesThenTable691a00();
    g_691978 = 0;

skip_call:
    {
        int32_t ecx;
        ecx = g_6919c4;
        int32_t div;
        div = g_6919ec;
        int32_t res1, res2;
        int32_t product;
        int32_t alloc_size;
        void *mem;

        res1 = (esi + ecx) / div;
        res2 = (ebx + ecx) / div;
        g_6919f8 = res1;
        g_6919fc = res2;
        product = res1 * res2;
        g_6919f0 = product;
        g_6919f4 = product;
        alloc_size = (product * 3) << 2;
        mem = (void *)lib_malloc(alloc_size);
        g_gridCells = (uint32_t)mem;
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
uint32_t Table691a00_FreeAllNodeListsAndTable(void)
{
    AM_TRACE(0x43a550);

    if (g_691978 == 0) {
        return 0;
    }

    uint32_t table_address = g_gridCells;
    if (table_address == 0) {
        return 0;
    }

    if ((int32_t)g_6919f0 > 0) {
        int32_t index = 0;
        int32_t count;
        do {
            struct GridCell *table =
                (struct GridCell *)(uintptr_t)table_address;
            struct TargetNode *node = table[index].field_0x008;
            if (node != NULL) {
                do {
                    struct TargetNode *next = node->list_link;
                    ((struct ObjUntyped *)((int32_t)(uintptr_t)node))->DList_UnlinkAndFreeNode();
                    node = next;
                } while (node != NULL);
                table_address = g_gridCells;
            }

            count = (int32_t)g_6919f0;
            ++index;
        } while (index < count);
    }

    uint32_t result = lib_free((void *)(uintptr_t)table_address);
    g_gridCells = 0;
    return result;
}

/* 0x43a5c0 */
uint32_t ObjUntyped::Grid691a00_AppendNodeToCellList(uint32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43a5c0);

    uint32_t result = 1;

    if (g_691978 == 0 || arg_1 == 0) {
        return result;
    }

    int32_t idx = Grid6919f8_PointToCellIndex(arg_2);
    if (idx == -1) {
        return result;
    }

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)lib_malloc(0xc);
    if (node == NULL) {
        return result;
    }

    node->army_next = (struct TargetNode *)(uintptr_t)arg_1;
    node->list_link = NULL;
    node->field_0x004 = 0;

    Grid691a00_CellHasNodeWithSameKey(idx, arg_1);

    struct GridCell *table = (struct GridCell *)(uintptr_t)g_gridCells;
    struct GridCell *entry = &table[idx];

    struct TargetNode *head = entry->field_0x008;
    if (head != NULL) {
        node->list_link = head;
        head->field_0x004 = (uint32_t)(uintptr_t)node;
    }

    entry->field_0x008 = node;
    node->field_0x004 = (uint32_t)(uintptr_t)entry;

    result = 0;
    return result;
}

/* 0x43a640 */
uint32_t AM_FASTCALL ListTable691a00_MoveNode(uint32_t arg_1, int32_t arg_2, struct Obj4490d0 *arg_3, uint32_t arg_4)
{
    uint32_t result = g_691978;
    uint32_t index = (uint32_t)(uintptr_t)arg_3;
    struct GridCell *table;
    struct Obj4490d0 *node;
    struct Obj4490d0 *owner;
    uint32_t other;

    (void)arg_1;
    AM_TRACE(0x43a640);
    if (g_691978 == 0) {
        return result;
    }

    if ((uint16_t)index != 0) {
        int32_t source = Grid6919f8_PointToCellIndex(index);
        if (source == -1) {
            return (uint32_t)source;
        }

        int32_t destination = Grid6919f8_PointToCellIndex(arg_4);
        if (destination == -1 || source == destination) {
            return (uint32_t)destination;
        }

        table = (struct GridCell *)(uintptr_t)g_gridCells;
        table += source;
        if (table == NULL) {
            return (uint32_t)destination;
        }
        node = table->first_object;
        if (node == NULL) {
            return (uint32_t)destination;
        }

        for (;;) {
            owner = (struct Obj4490d0 *)(uintptr_t)node->field_0x000;
            if ((uintptr_t)owner->field_0x00c == (uintptr_t)(uint32_t)arg_2) {
                break;
            }
            node = (struct Obj4490d0 *)(uintptr_t)node->next_node;
            if (node == NULL) {
                return (uint32_t)destination;
            }
        }

        owner->field_0x13c = 1;
        if (node->field_0x004 != 0) {
            struct Obj4490d0 *previous =
                (struct Obj4490d0 *)(uintptr_t)node->field_0x004;
            previous->next_node = node->next_node;
        }
        if (node->next_node != 0) {
            struct Obj4490d0 *next =
                (struct Obj4490d0 *)(uintptr_t)node->next_node;
            next->field_0x004 = node->field_0x004;
        }
        index = (uint32_t)destination;
        other = (uint32_t)(uintptr_t)node;
    } else {
        node = arg_3;
        index = (uint32_t)(uintptr_t)arg_3;
        other = (uint32_t)(uintptr_t)node;
    }

    table = (struct GridCell *)(uintptr_t)g_gridCells;
    table += index;
    if (table->first_object != NULL) {
        struct Obj4490d0 *tail = table->first_object;
        tail->field_0x004 = other;
    }
    node->field_0x004 = (uint32_t)(uintptr_t)table;
    node->next_node = (uint32_t)(uintptr_t)table->first_object;
    table->first_object = node;
    return (uint32_t)(uintptr_t)table;
}

/* 0x43a720 */
void AM_FASTCALL RemoveNodeFromTargetList_43a720(struct TargetNode *node, struct TargetNode *target)
{
    AM_TRACE(0x43a720);

    if (target != NULL) {
        int32_t count = (int32_t)target->targeting_count;
        if (count > 0) {
            for (int32_t i = 0; i < count; i++) {
                if (target->targeting_nodes[i] == node) {
                    target->targeting_nodes[i] = NULL;
                    target->targeting_nodes[i] = target->targeting_nodes[count - 1];
                    count--;
                    i--;
                    target->targeting_count--;
                }
            }
        }
    }

    if (node->next_node == target) {
        node->next_node = NULL;
    }
}

/* 0x43a770 */
uint32_t ObjUntyped::Obj_FindCandidateInOffsetCells_43a770(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x43a770);
    int32_t value;
    uint32_t node_value;
    uint32_t loc_60[25];

    node_value = (uint32_t)((struct TargetNode *)((struct TargetNode *)arg_1))->Grid6919f8_ObjPointToCellIndex();
    value = ((struct ObjUntyped *)((int32_t)arg_1))->Obj43b480_GetWordField0x8OfField0xc_IfField0x4In1To6_43afb0();
    if (value < 0)
        return 0;

    for (uint32_t i = 0; i < 25; i++)
        loc_60[i] = 0xffffffffu;

    Grid6919f8_CollectInBoundsOffsetCells((int32_t)node_value, value, loc_60);
    return (uint32_t)Obj_FindCandidateInTable691a00_43a7d0((struct TargetNode *)((int32_t)arg_1), (int *)(loc_60), 25);
}

/* 0x43a7d0 */
struct TargetNode * AM_FASTCALL Obj_FindCandidateInTable691a00_43a7d0(struct TargetNode *node, int32_t *indices, int32_t n)
{
    AM_TRACE(0x43a7d0);
    struct TargetNode **candidates = (struct TargetNode **)a_691980;
    uint32_t own_id = (uint32_t)node->field_0x00c->field_0x000;
    uint32_t own_pos = node->field_0x00c->point;
    int32_t army;
    int32_t found = 0;
    int32_t done = 0;
    int32_t i;

    memset(a_691980, 0, 0x44);
    memset(a_6919c8, 0, 0x22);
    army = (int32_t)((own_id >> 26) & 7) - 1;

    for (i = 0; i < n; i++, indices++) {
        if (*indices >= 0) {
            struct TargetNode *link = ((struct GridCell *)(uintptr_t)g_gridCells)[*indices].field_0x008;
            for (; link != NULL; link = link->list_link) {
                struct TargetNode *target = link->army_next;
                struct Node691968Owner *owner = target->field_0x00c;
                int32_t other = (int32_t)(((uint32_t)owner->field_0x000 >> 26) & 7) - 1;
                if (other == -1 || other == army)
                    continue;
                if (Army_GetDwordAt4f9194(army, other) != 0)
                    continue;
                if (owner->health == 0)
                    continue;
                if (node->field_0x004 == 6 && target->field_0x004 == 4
                    && (((struct Trooper *)owner)->field_0x26c->sprite->flags_linked_0x2 & 0x40000000) != 0)
                    continue;
                if (Obj_HasIndexEntry_449ab0(army, (struct Obj4490d0 *)owner) == 0)
                    continue;
                Obj_SetCandidateIfNone_43ae10((uint32_t)(uintptr_t)target, ScaledSqOverApproxDist_43ad20(army, target, own_pos), (unsigned int *)(&found));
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
            struct TargetNode *c = candidates[j];
            if (Obj_ListContainsPtr((int32_t)(uintptr_t)c, (int32_t)(uintptr_t)node) != 0 || c->targeting_count < 0x40)
                return c;
        }
    }
    return NULL;
}

struct Fn43a950Object {
    uint8_t unknown_0x000[0x1a];
    uint16_t field_0x01a;
    uint8_t unknown_0x01c[0x11c];
    int8_t field_0x138;
};

/* 0x43a950 */
uint32_t ObjUntyped::fn_43a950(void)
{
    struct Fn43a950Object * self_ = (struct Fn43a950Object *)this;
    AM_TRACE(0x43a950);
    uint32_t result = ((uint32_t)(int32_t)self_->field_0x138 +
                       (uint32_t)g_6919c8 - (uint32_t)g_6919ca) & 0xffffu;
    self_->field_0x01a = (uint16_t)result;
    return result;
}

/* 0x43a970 */
uint32_t AM_FASTCALL Obj_HasNonzeroField1cAndIndexEntryAndArmyDwordNot1_43a970(uint32_t index, struct Obj4490d0 *obj)
{
    AM_TRACE(0x43a970);
    struct Obj4490d0 *inner;
    int32_t slot;

    inner = (struct Obj4490d0 *)obj->field_0x00c;
    if (inner->field_0x01c == 0) {
        return 0;
    }
    if (Obj_HasIndexEntry_449ab0(index, inner) == 0) {
        return 0;
    }
    slot = (((int32_t)inner->field_0x000 >> 0x1a) & 7) - 1;
    return Army_GetDwordAt4f9194(index, slot) != 1;
}

/* 0x43a9b0 */
void TargetNode::Obj_RevalidateField14AndSetField10_43a9b0(void)
{
    struct TargetNode * node = this;
    AM_TRACE(0x43a9b0);
    struct TargetNode *target = node->candidate_target;
    uint32_t army = (uint32_t)(((node->field_0x00c->field_0x000 >> 26) & 7) - 1);

    if (target != NULL) {
        if (Obj_HasNonzeroField1cAndIndexEntryAndArmyDwordNot1_43a970(army, (struct Obj4490d0 *)((int32_t)target)) == 0) {
            target = NULL;
            node->candidate_target = NULL;
        }
    }

    if (target == NULL) {
        target = (struct TargetNode *)((struct ObjUntyped *)((uint32_t)node))->Obj_FindCandidateInOffsetCells_43a770();
        if (target != NULL && Obj_HasNonzeroField1cAndIndexEntryAndArmyDwordNot1_43a970(army, (struct Obj4490d0 *)((int32_t)target)) == 0) {
            target = NULL;
        }
    }

    if (target != node->next_node) {
        Obj_SetField10AndAppendToList_43aa10((struct TargetNode *)((int32_t)target), (struct TargetNode *)((int32_t)node));
    }
}

/* 0x43aa10 */
uint32_t AM_FASTCALL Obj_SetField10AndAppendToList_43aa10(struct TargetNode *node, struct TargetNode *owner)
{
    AM_TRACE(0x43aa10);

    if (owner->next_node != NULL && node != owner->next_node)
        RemoveNodeFromTargetList_43a720(owner, owner->next_node);

    owner->next_node = node;

    if (node != NULL && node->targeting_count < 0x40) {
        uint32_t result = Obj_ListContainsPtr((int32_t)(uintptr_t)node,
                                    (int32_t)(uintptr_t)owner);
        if (result == 0) {
            node->targeting_nodes[node->targeting_count] = owner;
            node->targeting_count++;
        }
        return result;
    }

    return 0;
}

/* 0x43aa60 */
void TargetNode::List691968_UnlinkObjAndFree(void)
{
    struct TargetNode * node = this;
    AM_TRACE(0x43aa60);
    if (node == NULL)
        return;
    node->field_0x00c->node = NULL;
    int32_t army = (int32_t)OBJID_ARMY_PLUS1(node->field_0x00c->field_0x000) - 1;
    if (army != -1) {
        struct TargetNode **link = &g_691968_lists[army];
        while (*link != node) {
            if (*link == NULL)
                return;
            link = &(*link)->army_next;
        }
        *link = node->army_next;
        node->army_next = NULL;
    }
    int32_t r = ((struct ObjE4 *)((int32_t)node))->Grid6919f8_FindCellListNodeForObj();
    if (r != 0)
        ((struct ObjUntyped *)(r))->DList_UnlinkAndFreeNode();
    for (int32_t i = 0; i < ARMY_COUNT; i++) {
        if (i == army)
            continue;
        for (struct TargetNode *n = g_691968_lists[i]; n != NULL; n = n->army_next) {
            if (n->next_node == node)
                n->next_node = NULL;
            if (n->candidate_target == node)
                n->candidate_target = NULL;
            int32_t cnt = n->targeting_count;
            for (int32_t k = 0; k < cnt; k++) {
                if (n->targeting_nodes[k] == node) {
                    n->targeting_nodes[k] = NULL;
                    n->targeting_nodes[k] = n->targeting_nodes[cnt - 1];
                    cnt--;
                    n->targeting_count = (uint16_t)cnt;
                    k--;
                }
            }
        }
    }
    lib_free(node);
}

/* 0x43ab60 */
uint32_t Lists691968_TickDownByte138(void)
{
    AM_TRACE(0x43ab60);
    void **cur = (void **)a_691968;
    void **end = (void **)a_691978;
    while ((int)cur < (int)end) {
        void *obj = *cur;
        while (obj != NULL) {
            struct Dashboard *entry = (struct Dashboard *)obj;
            if (entry->region_count != 0) {
                entry->region_count--;
            }
            obj = *(void **)obj;
        }
        cur++;
    }
    return 0;
}

/* 0x43ab90 */
uint32_t ObjUntyped::DList_UnlinkAndFreeNode(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43ab90);
    if (arg_1 == 0) {
        return 0;
    }
    struct Obj4490d0 * obj;
    obj = (struct Obj4490d0 *)arg_1;
    int32_t var_a;
    var_a = obj->next_node;
    int32_t var_d;
    var_d = obj->field_0x004;
    if (var_a != 0) {
        struct Obj4490d0 * ptr_a;
        ptr_a = (struct Obj4490d0 *)var_a;
        ptr_a->field_0x004 = 0;
        if (var_d == 0) {
            goto	lbl_43abbe;
        }
        ptr_a->field_0x004 = var_d;
    }
    if (var_d != 0) {
        struct Obj4490d0 * ptr_d;
        ptr_d = (struct Obj4490d0 *)var_d;
        ptr_d->next_node = 0;
        if (var_a != 0) {
            ptr_d->next_node = var_a;
        }
    }
lbl_43abbe:
    lib_free((void *)(arg_1));
    return 0;
}

/* 0x43abd0 */
void * AM_FASTCALL List_FindNodeByDataDword(void *arg_1, void *arg_2, int32_t arg_3)
{
    AM_TRACE(0x43abd0);
    struct TargetNode *node = (struct TargetNode *)(arg_1);

    if (node == NULL || arg_3 == 0 || *(const int32_t *)arg_2 <= 0) {
        return NULL;
    }

    while (node != NULL) {
        if (node->army_next->field_0x00c->field_0x000 == arg_3) {
            return node;
        }
        node = node->list_link;
    }

    return NULL;
}

/* 0x43ac10 */
uint32_t ObjE4::Grid6919f8_FindCellListNodeForObj(void)
{
    struct ObjE4 * self_ = this;
    AM_TRACE(0x43ac10);

    if (self_ == NULL) {
        return 0;
    }

    struct Trooper *unit = self_->field_0x00c_unit;
    uint32_t id = unit->object_id;

    int32_t idx = Grid6919f8_PointToCellIndex((uint32_t)((struct Trooper *)((int32_t)(uintptr_t)self_))->Obj_GetDwordAtField0xcPtrPlus4_43afa0());

    struct TargetNode *node = ((struct GridCell *)g_gridCells)[idx].field_0x008;

    uint32_t found = 0;
    while (node != NULL) {
        if (found != 0) {
            return (uint32_t)(uintptr_t)node;
        }

        struct TargetNode *p = node->army_next;
        struct Node691968Owner *owner = p->field_0x00c;
        uint32_t uid = (uint32_t)owner->field_0x000;

        if (id != 0 && uid != 0 && id == uid) {
            found = 1;
        } else {
            node = node->list_link;
        }
    }

    return 0;
}

/* 0x43ac70 */
int32_t TargetNode::Grid6919f8_ObjPointToCellIndex(void)
{
    struct TargetNode * node = this;
    AM_TRACE(0x43ac70);
    if (node != NULL) {
        struct Node691968Owner *owner = node->field_0x00c;
        int32_t kind = (int32_t)node->field_0x004;

        if (kind == 0 || (kind > 0 && kind <= 8)) {
            return Grid6919f8_PointToCellIndex(owner->point);
        }
    }
    return -1;
}

/* 0x43aca0 */
int32_t AM_STDCALL Grid6919f8_PointToCellIndex(uint32_t arg_1)
{
    AM_TRACE(0x43aca0);
    int32_t esi = -1;
    uint32_t eax = Rect16_ContainsPoint16(a_4e2fbc, &arg_1);
    if (eax != 0) {
        int16_t high_word = (int16_t)(arg_1 >> 16);
        int32_t eax_sar = high_word >> 8;
        int32_t ecx = g_6919fc;
        if (eax_sar <= ecx) {
            int16_t low_word = (int16_t)arg_1;
            int32_t edx = g_6919f8;
            int32_t ecx_sar = low_word >> 8;
            if (ecx_sar <= edx) {
                esi = eax_sar * edx + ecx_sar;
            }
        }
    }
    return esi;
}

/* 0x43acf0 */
int32_t ObjUntyped::fn_43acf0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43acf0);
    int32_t result = -1;
    if (arg_1 != 0) {
        int32_t *ptr = *(int32_t **)(arg_1 + 0xc);
        result = (*ptr >> 0x1a) & 7;
        result -= 1;
    }
    return result;
}

/* 0x43ad10 */
int32_t ObjUntyped::fn_43ad10(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43ad10);
    int32_t *ptr = *(int32_t **)(arg_1 + 0xc);
    int32_t val = *ptr;
    val >>= 0x1a;
    val &= 0x7;
    val -= 1;
    return val;
}

/* 0x43ad20 */
uint32_t AM_FASTCALL ScaledSqOverApproxDist_43ad20(int32_t army_idx, struct TargetNode *target, uint32_t origin_pos)
{
    uint32_t result = 0;

    AM_TRACE(0x43ad20);
    if (target != NULL) {
        struct Node691968Owner *owner = target->field_0x00c;
        uint32_t kind = target->field_0x004;
        uint32_t target_pos = owner->point;
        uint32_t val;
        uint32_t val_sq;
        uint32_t mode;
        uint32_t dist;

        switch (kind) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
            val = (uint32_t)(int32_t)owner->health;
            break;
        default:
            val = origin_pos;
            break;
        }

        val_sq = val * val;
        mode = *(uint32_t *)(g_4f7808_block + (size_t)(uint32_t)army_idx * sizeof(struct Army));
        dist = (uint32_t)Math_ApproxDistanceShortPoints(&origin_pos, &target_pos);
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
void AM_FASTCALL Obj_SetCandidateIfNone_43ae10(uint32_t a1, uint16_t a2, uint32_t *rec)
{
    AM_TRACE(0x43ae10);

    if (*rec == 0) {
        g_691980 = a1;
        g_6919c8 = a2;
        *rec = 1;
    }
}

/* 0x43ae40 */
void TargetNode::Obj_LoadRecordPairByKind_43ae40(void)
{
    struct TargetNode * node = this;
    uint32_t subtype;
    uint32_t kind;
    const uint16_t *pair = NULL;

    AM_TRACE(0x43ae40);
    subtype = (((uint32_t)node->field_0x00c->field_0x000 >> 16) & 0x3fU) - 1U;
    kind = node->field_0x004;

    switch (kind) {
    case 1:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(subtype))->Table_GetRecordPtrKind0_423660();
        break;
    case 2:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(subtype))->Table_GetRecordPtrKind1_423670();
        break;
    case 5:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(5U))->Table_GetRecordPtrKind1_423670();
        break;
    case 6:
        pair = (const uint16_t *)(uintptr_t)((struct ObjUntyped *)(subtype))->Table_GetRecordPtrKind2_423650();
        break;
    default:
        break;
    }

    if (pair != NULL) {
        node->field_0x01e = pair[0];
        node->field_0x020 = pair[1];
    } else {
        node->field_0x01e = 1;
        node->field_0x020 = 4;
    }
}

/* 0x43aec0 */
uint32_t AM_FASTCALL Obj_ListContainsPtr(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x43aec0);
    if (arg_1 == arg_2) {
        return 0;
    }

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)arg_1;
    struct TargetNode *target = (struct TargetNode *)(uintptr_t)arg_2;
    uint32_t count = node->targeting_count;

    for (uint32_t i = 0; i < count; i++) {
        struct TargetNode *entry = node->targeting_nodes[i];
        if (entry != NULL && entry == target) {
            return 1;
        }
    }

    return 0;
}

/* 0x43af00 */
uint32_t AM_FASTCALL Table691980_ContainsEntryWithSameDataDword(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x43af00);
    uint32_t result = 0;
    int32_t *esi = *(int32_t **)(arg_1 + 0xc);

    if (arg_2 != 0 && esi != 0) {
        int32_t *edx = (int32_t *)a_691980;
        int32_t *end = (int32_t *)a_6919c0;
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
uint32_t AM_FASTCALL Grid691a00_CellHasNodeWithSameKey(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x43af40);
    uint32_t result = 0;
    int *target_ptr;
    int target_value;
    int *table_entry;
    int *item;
    int item_value;

    target_ptr = *(int **)(arg_2 + 0xc);
    target_value = *target_ptr;

    int index = arg_1 + (arg_1 * 2);

    table_entry = *(int **)(g_gridCells + index * 4 + 8);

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
uint32_t ObjUntyped::Obj_GetField0xcPtr4OrG4e3aa4_43af90(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43af90);
    uint32_t result = g_4e3aa4;
    if (arg_1 != 0) {
        result = ((struct Trooper *)(arg_1))->Obj_GetDwordAtField0xcPtrPlus4_43afa0();
    }
    return result;
}

/* 0x43afa0 */
uint32_t Trooper::Obj_GetDwordAtField0xcPtrPlus4_43afa0(void)
{
    struct Trooper * self = this;
    AM_TRACE(0x43afa0);
    struct Trooper *inner = (struct Trooper *)(uintptr_t)(uint32_t)self->cell;
    return inner->field_0x004_packed;
}

/* 0x43afb0 */
int32_t ObjUntyped::Obj43b480_GetWordField0x8OfField0xc_IfField0x4In1To6_43afb0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43afb0);
    int32_t *v = (int32_t *)arg_1;
    int32_t edx = v[1];
    if (edx != 0 && edx > 0 && edx < 7) {
        int32_t *ptr = (int *)(v[3]);
        return (int16_t)ptr[2];
    }
    return 0;
}

/* 0x43afd0 */
uint32_t ObjUntyped::fn_43afd0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43afd0);
    if (arg_1 != 0) {
        return ((struct NetConnection *)arg_1)->field_0x010;
    }
    return 0;
}

/* 0x43afe0 */
uint32_t ObjUntyped::Obj_GetField0cOfPtr10_OrZero(void)
{
    int32_t self_ = (int32_t)this;
    AM_TRACE(0x43afe0);
    if (self_ != 0) {
        struct NetConnection *obj = (struct NetConnection *)self_;
        struct NetConnection *field10 = (struct NetConnection *)(obj->field_0x010);
        if (field10 != 0) {
            return field10->field_0x00c;
        }
    }
    return 0;
}

/* 0x43b000 */
uint32_t ObjUntyped::GetDword10IfNonNull_43b000(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43b000);
    uint32_t result = 0;
    if (arg_1 != 0) {
        struct NetConnection *obj = (struct NetConnection *)arg_1;
        result = obj->field_0x010;
    }
    return result;
}

/* 0x43b010 */
uint32_t ObjUntyped::fn_43b010(void)
{
    int32_t arg_1 = (int32_t)this;
    struct Obj43b010 *self_ = (struct Obj43b010 *)(uintptr_t)(uint32_t)arg_1;
    struct Obj43b010Child *child;

    AM_TRACE(0x43b010);
    child = self_->child;
    if (child != NULL) {
        return child->field_0x004;
    }
    return 0;
}

/* 0x43b020 */
uint32_t ObjUntyped::Obj43b480_JumpTableOnField0x4_43b020(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43b020);
    uint32_t eax = 0;
    int32_t edx = (int)(((struct Trooper *)arg_1)->position);
    if (edx < 6) {
        switch (edx) {
            case 1:
                eax = ((struct ArmyItem *)(arg_1))->Obj_MaxOf427b50OverSlotsB4();
                break;
            case 2:
            case 4:
            case 5:
                eax = ((struct ObjUntyped *)(arg_1))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
                break;
            default:
                break;
        }
    }
    return eax;
}

/* 0x43b060 */
uint32_t Trooper::Obj_ApproxDistanceShortPoints_43b060(void)
{
    struct Trooper * self = this;
    AM_TRACE(0x43b060);

    uint32_t result = 0;
    if (self->prev_position != 0) {
        uint32_t res_afa0;
        uint32_t res_af90;

        res_afa0 = (uint32_t)((struct Trooper *)((int32_t)(uintptr_t)self))->Obj_GetDwordAtField0xcPtrPlus4_43afa0();
        res_af90 = (uint32_t)((struct ObjUntyped *)(self->prev_position))->Obj_GetField0xcPtr4OrG4e3aa4_43af90();
        result = (uint32_t)Math_ApproxDistanceShortPoints((void *)&res_afa0, (void *)&res_af90);
    }
    return result;
}

/* 0x43b0a0 */
uint32_t AM_FASTCALL Obj_GetField0x010OrG4e3aa4_43b0a0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43b0a0);
    (void)arg_2;
    uint32_t result = g_4e3aa4;
    if (arg_1 != 0) {
        struct Trooper *obj = (struct Trooper *)(uintptr_t)arg_1;
        if (obj->prev_position != 0) {
            result = ((struct ObjUntyped *)(obj->prev_position))->Obj_GetField0xcPtr4OrG4e3aa4_43af90();
        }
    }
    return result;
}

/* 0x43b0c0 */
uint32_t AM_FASTCALL Grid6919f8_CollectInBoundsOffsetCells(int32_t base, int32_t key, void *out)
{
    AM_TRACE(0x43b0c0);
    uint32_t *table = (uint32_t *)a_4b88c8;
    struct Rec43b0c0 *p;
    uint32_t *dst;
    uint32_t val = 0;
    int i;

    p = (struct Rec43b0c0 *)(uintptr_t)table[key >> 4];
    p++;
    dst = (uint32_t *)out;
    *dst = (uint32_t)base;
    dst++;

    for (i = 24; i != 0; i--) {
        val = (uint32_t)(int32_t)p->offset_y * g_6919f8
            + (uint32_t)base
            + (uint32_t)(int32_t)p->offset_x;
        if ((int32_t)val >= 0 && (int32_t)val < (int32_t)g_6919f4) {
            *dst = val;
            dst++;
        }
        p++;
    }
    return val;
}

/* 0x43b110 */
uint32_t AM_FASTCALL Obj_SetOrClearFlagBitsField8(struct TargetNode *node, uint32_t mask, int32_t clear)
{
    AM_TRACE(0x43b110);
    if (node == NULL) {
        return 0;
    }
    if (clear != 0) {
        return node->flags_bitmask &= ~mask;
    }
    node->flags_bitmask |= mask;
    return 0;
}

/* 0x43b130 */
uint32_t AM_FASTCALL Obj_HasAllFlagBits(struct CObArray *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43b130);
    if (arg_1 != 0) {
        if ((arg_1->size & arg_2) == arg_2) {
            return 1;
        }
    }
    return 0;
}
