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

#include "hybrid/099_event.h"

/* 0x44ea80 */
int32_t Counter4be610_Next(void)
{
    AM_TRACE(0x44ea80);
    int32_t result = g_4be610;
    g_4be610 = result + 1;
    return result;
}

/* 0x44ea90 */
uint32_t ObjUntyped::TimedEventList699268_InsertSorted(void)
{
    int32_t slot_idx = (int32_t)this;
    AM_TRACE(0x44ea90);
    uint32_t cur = g_699a38;
    uint32_t *prev_link = &g_699a38;

    if (cur != 0xffffffffu) {
        int32_t key = g_699268_slots[slot_idx].start_tick;
        do {
            if (g_699268_slots[cur].start_tick > key) {
                break;
            }
            prev_link = &g_699268_slots[cur].next_slot;
            cur = *prev_link;
        } while (cur != 0xffffffffu);
    }

    g_699268_slots[slot_idx].next_slot = *prev_link;
    *prev_link = (uint32_t)slot_idx;

    return (uint32_t)slot_idx * 5u;
}

/* 0x44eae0 */
int32_t AM_FASTCALL TimedEventList699268_Schedule(int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5)
{
    AM_TRACE(0x44eae0);
    uint32_t slot = g_699a88;
    if (slot == 0xffffffffu)
        return -100;

    int32_t limit = (int32_t)g_timedEventTick;
    uint32_t start = (uint32_t)arg1;
    if (arg2 == 0)
        start += (uint32_t)limit;
    uint32_t stride = (uint32_t)arg3;
    uint32_t count = (uint32_t)arg4;

    if ((int32_t)start <= limit) {
        if ((int32_t)((count - 1u) * stride + start) <= limit)
            return -2;

        int32_t gap = (int32_t)((uint32_t)limit - start);
        uint32_t steps = (uint32_t)(gap / (int32_t)stride) + 1u;
        count -= steps;
        start += steps * stride;
        if ((int32_t)count < 1)
            return -100;
        if ((int32_t)start <= limit)
            return -100;
    }

    int32_t handle = arg5;
    if (handle == -2)
        handle = Counter4be610_Next();
    slot = g_699a88;

    g_699268_slots[slot].start_tick = (int32_t)start;
    g_699268_slots[slot].stride_ticks = (int32_t)stride;
    g_699268_slots[slot].remaining_count = (int32_t)count;
    g_699268_slots[slot].dispatch_arg = handle;
    g_699a88 = g_699268_slots[slot].next_slot;
    ((struct ObjUntyped *)(slot))->TimedEventList699268_InsertSorted();
    return handle;
}

/* 0x44ebb0 */
uint32_t g_699a3c_Get(void)
{
    AM_TRACE(0x44ebb0);
    return g_timedEventTick;
}

/* 0x44ebc0 */
void TimedEventList699268_Update(void)
{
    AM_TRACE(0x44ebc0);
    if (((struct Game *)(g_game))->Game_GetFlags() != 0)
        return;
    if (((struct Game *)(g_game))->GameState_GetSubState() != 1)
        return;
    g_699a8c += g_game->frame_delta_ms;
    if ((int32_t)g_699a8c <= 100)
        return;
    g_699a8c = 0;
    g_timedEventTick++;
    uint32_t idx = g_699a38;
    while (idx != 0xffffffffu && g_699268_slots[idx].start_tick == (int32_t)g_timedEventTick) {
        struct TimedEventSlot *slot = &g_699268_slots[idx];
        Event_DispatchOrQueue(7, (uint32_t)slot->dispatch_arg, 0, 0, slot->remaining_count == 1);
        idx = g_699a38;
        slot = &g_699268_slots[idx];
        g_699a38 = slot->next_slot;
        if (slot->remaining_count == 1) {
            slot->next_slot = g_699a88;
            g_699a88 = idx;
        } else {
            if (slot->remaining_count > 1)
                slot->remaining_count--;
            slot->start_tick += slot->stride_ticks;
            ((struct ObjUntyped *)((int32_t)idx))->TimedEventList699268_InsertSorted();
        }
        idx = g_699a38;
    }
}

/* 0x44ecf0 */
uint32_t Clear_g_699a3c_g_699a8c_44ecf0(void)
{
    AM_TRACE(0x44ecf0);
    g_timedEventTick = 0;
    g_699a8c = 0;
    return 0;
}

/* 0x44ed00 */
uint32_t Nop_44ed00(void)
{
    AM_TRACE(0x44ed00);
    return 0;
}

/* 0x44ed10 */
uint32_t Table699278_InitSequentialIds(void)
{
    AM_TRACE(0x44ed10);
    int *p = (int *)a_699278;
    int i = 0;
    while (1) {
        i++;
        *p = i;
        p += 5;
        if (p >= (int *)a_699a48) break;
    }
    g_699a88 = 0;
    g_699a34 = 0xffffffff;
    g_699a38 = 0xffffffff;
    g_timedEventTick = 0;
    return 0xffffffff;
}

/* 0x44ed40 */
uint32_t AM_FASTCALL Net_SendMsgType0x1b(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x44ed40);

    uint32_t v_ret;
    struct Msg425330 msg;

    v_ret = Obj4b4188_RemapIdPlayerBitsViaArray218(arg_3);

    msg.msg_len = 0x18;
    msg.object_id = 0x0;
    msg.object_id = arg_3;

    msg.msg_len = 0x1b;
    msg.object_id = arg_2;

    ((uint8_t *)&msg)[28] = (uint8_t)arg_4;
    ((uint8_t *)&msg)[29] = (uint8_t)arg_1;
    ((int32_t *)&msg)[3] = v_ret;

    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();

    return arg_4;
}

/* 0x44eda0 */
uint32_t fn_44eda0(void)
{
    AM_TRACE(0x44eda0);

    if (g_699a94 != 0) {
        struct EventIdNode **pi_v3 = g_699a40_events;

        do {
            struct EventIdNode *event = *pi_v3;

            while (event != NULL) {
                struct EventHandlerNode *handler = event->handlers;

                while (handler != NULL) {
                    handler = handler->next;
                }

                event = event->next;
            }

            pi_v3++;
        } while ((uint32_t)pi_v3 != g_699a88);
    }

    return 0;
}

/* 0x44ede0 */
void AM_FASTCALL Event_Bucket_AddEntry_44ede0(int32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    struct Node44ede0Bucket **heads = (struct Node44ede0Bucket **)a_699a40;
    struct Node44ede0Bucket *bucket;
    struct EventBucketNode *entry;

    AM_TRACE(0x44ede0);
    if (arg_2 == -2) {
        return;
    }
    bucket = heads[arg_1];
    while (bucket != NULL && bucket->key != arg_2) {
        bucket = bucket->next;
    }
    if (bucket == NULL) {
        bucket = (struct Node44ede0Bucket *)lib_malloc(sizeof(struct Node44ede0Bucket));
        bucket->key = arg_2;
        bucket->entries = NULL;
        bucket->next = heads[arg_1];
        heads[arg_1] = bucket;
    }
    entry = (struct EventBucketNode *)lib_malloc(sizeof(struct EventBucketNode));
    entry->callback = arg_3;
    entry->callback_arg = arg_4;
    entry->next = bucket->entries;
    bucket->entries = entry;
}

/* 0x44ee70 */
void AM_FASTCALL Event_InvokeRegisteredCallbacks(int32_t category, int32_t id, uint32_t arg3, uint32_t arg4, int32_t skip)
{
    AM_TRACE(0x44ee70);
    char description[256];

    if (g_699a94 == 0) {
        Event_FormatDescription(category, id, description);
        return;
    }
    if (g_4fe148 != 0)
        Event_FormatDescription(category, id, description);
    if (skip == 0)
        Net_SendMsgType0x1b(category, id, arg3, arg4);

    for (struct EventIdNode *entry = g_699a40_events[category]; entry; entry = entry->next) {
        if (entry->id != -1 && entry->id != id)
            continue;
        for (struct EventHandlerNode *handler = entry->handlers; handler; handler = handler->next)
            handler->callback(category, id, arg3, handler->callback_arg);
    }
}

/* 0x44ef30 */
uint32_t NetConnection::Event_InvokeCallbacksForRecord(void)
{
    struct NetConnection * self_ = this;
    AM_TRACE(0x44ef30);
    char description[256];
    uint32_t remapped;

    if (g_4fe148 != 0)
        Event_FormatDescription((int32_t)(int8_t)self_->field_0x008,
                                self_->field_0x00c, description);

    remapped = Obj4b4188_RemapIdPlayerBitsViaGetValue((uint32_t)self_->field_0x010);
    Event_InvokeRegisteredCallbacks((int32_t)(int8_t)self_->field_0x008, self_->field_0x00c,
              remapped, (uint32_t)self_->field_0x014, 1);
    return 0;
}

/* 0x44ef80 */
uint32_t AM_STDCALL List699a90_RemoveNodeAndFree(uint32_t arg_1, struct EventListNode *node)
{
    AM_TRACE(0x44ef80);
    struct EventListNode *prev;

    Event_InvokeRegisteredCallbacks(node->field_0x000, node->event_id, node->object_id, node->field_0x00c, 0);
    if (g_eventListHead == (uint32_t)(uintptr_t)node) {
        g_eventListHead = (uint32_t)(uintptr_t)node->next;
        lib_free((void *)node);
        return 0;
    }
    prev = (struct EventListNode *)(uintptr_t)g_eventListHead;
    if (prev != NULL) {
        while (prev->next != node) {
            prev = prev->next;
            if (prev == NULL) {
                break;
            }
        }
        if (prev != NULL) {
            prev->next = node->next;
            lib_free((void *)node);
        }
    }
    return 0;
}

/* 0x44efe0 */
uint32_t AM_FASTCALL Event_AddToList_44efe0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x44efe0);
    uint8_t desc[256];
    struct EventListNode *node;
    int32_t handle;

    if (g_4fe148) {
        Event_FormatDescription(arg_1, (int32_t)arg_2, desc);
    }

    node = (struct EventListNode *)lib_malloc(sizeof(struct EventListNode));
    node->field_0x000 = arg_1;
    node->event_id = arg_2;
    node->object_id = arg_3;
    node->field_0x00c = arg_5;
    node->next = (struct EventListNode *)g_eventListHead;
    g_eventListHead = (uint32_t)node;

    handle = TimedEventList699268_Schedule((int32_t)arg_4, 0, 0, 1, -2);

    if (handle == -100) {
        Event_FormatDescription(arg_1, (int32_t)arg_2, desc);
    }

    Event_Bucket_AddEntry_44ede0(7, handle, (uint32_t)List699a90_RemoveNodeAndFree, (uint32_t)node);

    return 0;
}

/* 0x44f080 */
uint32_t AM_FASTCALL Event_DispatchOrQueue(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x44f080);
    uint8_t al;
    int32_t esi;
    struct Game *eax;

    al = g_699a94;
    if (al != 2) {
        goto	L_ret;
    }

    eax = g_game;
    esi = eax->net_role;
    if (esi != 0) {
        if (arg_1 == 4 || arg_1 == 5 || arg_1 == 6) {
            goto	L_ret;
        }
    }

    if (arg_4 > 0) {
        Event_AddToList_44efe0(arg_1, arg_2, arg_3, arg_4, arg_5);
        goto	L_ret;
    }

    Event_InvokeRegisteredCallbacks(arg_1, arg_2, arg_3, arg_5, 0);

L_ret:
    return 0;
}

/* 0x44f0e0 */
uint32_t AM_STDCALL TimedEventList699268_ScheduleWithCounter4be614(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x44f0e0);
    uint32_t counter = g_4be614;
    int32_t result = TimedEventList699268_Schedule(3, 0, 3, (int32_t)counter, (int32_t)counter);
    g_4be614 = counter + 1;
    return (uint32_t)result;
}

/* 0x44f100 */
uint32_t Block699a40_Clear(void)
{
    AM_TRACE(0x44f100);
    {
        int i;
        for (i = 0x12; i != 0; --i) {
            ((uint32_t *)a_699a40)[0x12 - i] = 0;
        }
    }
    g_699a94 = 0;
    return 0;
}

/* 0x44f120 */
uint32_t RegisterParticipants_AddEntries_44f120(void)
{
    AM_TRACE(0x44f120);
    if (g_game->net_role < 0 || (g_699a94 = 2, 1 < g_game->net_role)) {
        g_699a94 = 1;
    }
    EventRecords69dbc8_RegisterParticipants();
    return List69a53c_AddEventBucketEntries();
}

/* 0x44f150 */
uint32_t Lists699a40_FreeAll(void)
{
    struct EventListNode *node;
    struct EventListNode *node_next;
    struct EventIdNode **head;
    struct EventIdNode *cat;
    struct EventIdNode *cat_next;
    struct EventHandlerNode *handler;
    struct EventHandlerNode *handler_next;

    AM_TRACE(0x44f150);
    g_699a94 = 0;
    node = (struct EventListNode *)(uintptr_t)g_eventListHead;
    while (node != NULL) {
        node_next = node->next;
        lib_free(node);
        node = node_next;
    }
    g_eventListHead = 0;

    head = g_699a40_events;
    do {
        cat = *head;
        while (cat != NULL) {
            handler = cat->handlers;
            cat_next = cat->next;
            while (handler != NULL) {
                handler_next = handler->next;
                lib_free(handler);
                handler = handler_next;
            }
            lib_free(cat);
            cat = cat_next;
        }
        head++;
    } while ((uintptr_t)head != (uintptr_t)&g_699a88);

    g_4be610 = 0x186a0;
    return (uint32_t)(uintptr_t)head;
}

/* 0x44f1e0 */
uint32_t Obj699ad0_ResetGlobalsInitFont(void)
{
    AM_TRACE(0x44f1e0);
    g_699ad0 = 0;
    g_treeViewWnd = 0;
    g_listBox = 0;
    g_699b08 = 0;
    g_699b24 = 0;
    g_699af0 = 0;
    g_699b18 = 0;
    g_treeViewInsertAfter = 0xffff0001;
    {
        void *hDC = imp_GetDC((void *)(g_mainFrameWnd));
        ((struct ObjUntyped *)(hDC))->InitFont();
        imp_ReleaseDC((void *)(g_mainFrameWnd), hDC);
    }
    return 0;
}

/* 0x44f240 */
uint32_t DeleteGdiObjectsIfNonNull_44f240(void)
{
    AM_TRACE(0x44f240);
    return GdiObjects_DeleteGlobals();
}
