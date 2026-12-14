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

/* 0x44ea80 */
int32_t Event_AllocateId(void)
{
    int32_t event_id = g_nextEventId;
    g_nextEventId = event_id + 1;
    return event_id;
}

/* 0x44ea90 */
uint32_t ObjUntyped::Timer_InsertSlotByTick(void)
{
    int32_t slot_index = (int32_t)this;
    uint32_t current_slot = g_next_slot;
    uint32_t *insertion_link = &g_next_slot;

    if (current_slot != 0xffffffffu) {
        int32_t key = g_timedEventSlots[slot_index].due_tick;
        do {
            if (g_timedEventSlots[current_slot].due_tick > key) {
                break;
            }
            insertion_link = &g_timedEventSlots[current_slot].next_slot;
            current_slot = *insertion_link;
        } while (current_slot != 0xffffffffu);
    }

    g_timedEventSlots[slot_index].next_slot = *insertion_link;
    *insertion_link = (uint32_t)slot_index;

    return (uint32_t)slot_index * 5u;
}

/* 0x44eae0 */
int32_t AM_FASTCALL Timer_ScheduleEvent(int32_t requested_tick, int32_t is_absolute, int32_t repeat_interval, int32_t repeat_count, int32_t requested_event_id)
{
    uint32_t free_slot = g_freeSlotHead;
    if (free_slot == 0xffffffffu)
        return -100;

    int32_t current_tick = (int32_t)g_timedEventTick;
    uint32_t first_tick = (uint32_t)requested_tick;
    if (is_absolute == 0)
        first_tick += (uint32_t)current_tick;
    uint32_t stride = (uint32_t)repeat_interval;
    uint32_t count = (uint32_t)repeat_count;

    if ((int32_t)first_tick <= current_tick) {
        if ((int32_t)((count - 1u) * stride + first_tick) <= current_tick)
            return -2;

        int32_t elapsed_ticks = (int32_t)((uint32_t)current_tick - first_tick);
        uint32_t skipped_count = (uint32_t)(elapsed_ticks / (int32_t)stride) + 1u;
        count -= skipped_count;
        first_tick += skipped_count * stride;
        if ((int32_t)count < 1)
            return -100;
        if ((int32_t)first_tick <= current_tick)
            return -100;
    }

    int32_t handle = requested_event_id;
    if (handle == -2)
        handle = Event_AllocateId();
    free_slot = g_freeSlotHead;

    g_timedEventSlots[free_slot].due_tick = (int32_t)first_tick;
    g_timedEventSlots[free_slot].interval_ticks = (int32_t)stride;
    g_timedEventSlots[free_slot].remaining_count = (int32_t)count;
    g_timedEventSlots[free_slot].event_id = handle;
    g_freeSlotHead = g_timedEventSlots[free_slot].next_slot;
    ((struct ObjUntyped *)(free_slot))->Timer_InsertSlotByTick();
    return handle;
}

/* 0x44ebb0 */
uint32_t Timer_GetTick(void)
{
    return g_timedEventTick;
}

/* 0x44ebc0 */
void TimedEventList699268_Update(void)
{
    if (((struct Game *)(g_game))->GetFlags() != 0)
        return;
    if (((struct Game *)(g_game))->GetSubstate() != 1)
        return;
    g_timerElapsedMs += g_game->frame_delta_ms;
    if ((int32_t)g_timerElapsedMs <= 100)
        return;
    g_timerElapsedMs = 0;
    g_timedEventTick++;
    uint32_t slot_index = g_next_slot;
    while (slot_index != 0xffffffffu && g_timedEventSlots[slot_index].due_tick == (int32_t)g_timedEventTick) {
        struct TimedEventSlot *slot = &g_timedEventSlots[slot_index];
        Event_Post(7, (uint32_t)slot->event_id, 0, 0, slot->remaining_count == 1);
        slot_index = g_next_slot;
        slot = &g_timedEventSlots[slot_index];
        g_next_slot = slot->next_slot;
        if (slot->remaining_count == 1) {
            slot->next_slot = g_freeSlotHead;
            g_freeSlotHead = slot_index;
        } else {
            if (slot->remaining_count > 1)
                slot->remaining_count--;
            slot->due_tick += slot->interval_ticks;
            ((struct ObjUntyped *)((int32_t)slot_index))->Timer_InsertSlotByTick();
        }
        slot_index = g_next_slot;
    }
}

/* 0x44ecf0 */
uint32_t Timer_ResetClock(void)
{
    g_timedEventTick = 0;
    g_timerElapsedMs = 0;
    return 0;
}

/* 0x44ed00 */
uint32_t EventTimers_Nop(void)
{
    return 0;
}

/* 0x44ed10 */
uint32_t Timer_InitSlotPool(void)
{
    int *slot_link = (int *)g_firstFreeSlotLink;
    int slot_index = 0;
    while (1) {
        slot_index++;
        *slot_link = slot_index;
        slot_link += 5;
        if (slot_link >= (int *)g_freeSlotLinkLimit) break;
    }
    g_freeSlotHead = 0;
    g_timerResetSentinel = 0xffffffff;
    g_next_slot = 0xffffffff;
    g_timedEventTick = 0;
    return 0xffffffff;
}

/* 0x44ed40 */
uint32_t AM_FASTCALL Net_SendEvent(uint32_t event_type, uint32_t event_id, uint32_t object_id, uint32_t event_flags)
{

    uint32_t remapped_object_id;
    struct Message425330 msg;

    remapped_object_id = Net_MapObjectIdToSession(object_id);

    msg.length = 0x18;
    msg.object_id = 0x0;
    msg.object_id = object_id;

    msg.length = 0x1b;
    msg.object_id = event_id;

    ((uint8_t *)&msg)[28] = (uint8_t)event_flags;
    ((uint8_t *)&msg)[29] = (uint8_t)event_type;
    ((int32_t *)&msg)[3] = remapped_object_id;

    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();

    return event_flags;
}

/* 0x44eda0 */
uint32_t Event_WalkCallbackBuckets(void)
{

    if (g_eventHostState != 0) {
        struct EventCallbackBucket **pi_v3 = g_eventCallbackBuckets;

        do {
            struct EventCallbackBucket *event = *pi_v3;

            while (event != NULL) {
                struct EventCallback *handler = event->callbacks;

                while (handler != NULL) {
                    handler = handler->next;
                }

                event = event->next;
            }

            pi_v3++;
        } while ((uint32_t)pi_v3 != g_freeSlotHead);
    }

    return 0;
}

/* 0x44ede0 */
void AM_FASTCALL Event_RegisterCallback(int32_t event_type, int32_t event_id, uint32_t callback, uint32_t callback_argument)
{
    struct EventRegistrationBucket **heads = (struct EventRegistrationBucket **)g_eventCallbackBucketsAddress;
    struct EventRegistrationBucket *bucket;
    struct EventRegistration *entry;

    if (event_id == -2) {
        return;
    }
    bucket = heads[event_type];
    while (bucket != NULL && bucket->event_id != event_id) {
        bucket = bucket->next;
    }
    if (bucket == NULL) {
        bucket = (struct EventRegistrationBucket *)lib_malloc(sizeof(struct EventRegistrationBucket));
        bucket->event_id = event_id;
        bucket->callbacks = NULL;
        bucket->next = heads[event_type];
        heads[event_type] = bucket;
    }
    entry = (struct EventRegistration *)lib_malloc(sizeof(struct EventRegistration));
    entry->callback = callback;
    entry->callback_argument = callback_argument;
    entry->next = bucket->callbacks;
    bucket->callbacks = entry;
}

/* 0x44ee70 */
void AM_FASTCALL Event_DispatchCallbacks(int32_t event_type, int32_t id, uint32_t object_id, uint32_t event_flags, int32_t skip_send)
{
    char event_description[256];

    if (g_eventHostState == 0) {
        Event_FormatDescription(event_type, id, event_description);
        return;
    }
    if (g_targetTraceToggle != 0)
        Event_FormatDescription(event_type, id, event_description);
    if (skip_send == 0)
        Net_SendEvent(event_type, id, object_id, event_flags);

    for (struct EventCallbackBucket *entry = g_eventCallbackBuckets[event_type]; entry; entry = entry->next) {
        if (entry->event_id != -1 && entry->event_id != id)
            continue;
        for (struct EventCallback *handler = entry->callbacks; handler; handler = handler->next)
            handler->callback(event_type, id, object_id, handler->callback_argument);
    }
}

/* 0x44ef30 */
uint32_t NetConnection::Net_DispatchReceivedEvent(void)
{
    struct NetConnection * event_message = this;
    char event_description[256];
    uint32_t object_id;

    if (g_targetTraceToggle != 0)
        Event_FormatDescription((int32_t)(int8_t)event_message->header_height_word,
                                event_message->map_object_cell_alias, event_description);

    object_id = Net_MapObjectIdToLocal((uint32_t)event_message->linked_record);
    Event_DispatchCallbacks((int32_t)(int8_t)event_message->header_height_word, event_message->map_object_cell_alias,
              object_id, (uint32_t)event_message->send_ring_index, 1);
    return 0;
}

/* 0x44ef80 */
uint32_t AM_STDCALL Event_DispatchAndFreeQueuedEvent(uint32_t unknown_unused_argument, struct DelayedEventNode *queued_event)
{
    struct DelayedEventNode *prev;

    Event_DispatchCallbacks(queued_event->event_type, queued_event->event_id, queued_event->object_id, queued_event->event_flags, 0);
    if (g_queuedEventHead == (uint32_t)(uintptr_t)queued_event) {
        g_queuedEventHead = (uint32_t)(uintptr_t)queued_event->next;
        lib_free((void *)queued_event);
        return 0;
    }
    prev = (struct DelayedEventNode *)(uintptr_t)g_queuedEventHead;
    if (prev != NULL) {
        while (prev->next != queued_event) {
            prev = prev->next;
            if (prev == NULL) {
                break;
            }
        }
        if (prev != NULL) {
            prev->next = queued_event->next;
            lib_free((void *)queued_event);
        }
    }
    return 0;
}

/* 0x44efe0 */
uint32_t AM_FASTCALL Event_QueueDelayedEvent(uint32_t event_type, uint32_t event_id, uint32_t object_id, uint32_t delay_ticks, uint32_t event_flags)
{
    uint8_t event_description[256];
    struct DelayedEventNode *node;
    int32_t timer_event_id;

    if (g_targetTraceToggle) {
        Event_FormatDescription(event_type, (int32_t)event_id, event_description);
    }

    node = (struct DelayedEventNode *)lib_malloc(sizeof(struct DelayedEventNode));
    node->event_type = event_type;
    node->event_id = event_id;
    node->object_id = object_id;
    node->event_flags = event_flags;
    node->next = (struct DelayedEventNode *)g_queuedEventHead;
    g_queuedEventHead = (uint32_t)node;

    timer_event_id = Timer_ScheduleEvent((int32_t)delay_ticks, 0, 0, 1, -2);

    if (timer_event_id == -100) {
        Event_FormatDescription(event_type, (int32_t)event_id, event_description);
    }

    Event_RegisterCallback(7, timer_event_id, (uint32_t)Event_DispatchAndFreeQueuedEvent, (uint32_t)node);

    return 0;
}

/* 0x44f080 */
uint32_t AM_FASTCALL Event_Post(int32_t event_type, uint32_t event_id, uint32_t object_id, int32_t delay_ticks, uint32_t event_flags)
{
    uint8_t dispatch_mode;
    int32_t net_role;
    struct Game *eax;

    dispatch_mode = g_eventHostState;
    if (dispatch_mode != 2) {
        goto	L_ret;
    }

    eax = g_game;
    net_role = eax->network_role;
    if (net_role != 0) {
        if (event_type == 4 || event_type == 5 || event_type == 6) {
            goto	L_ret;
        }
    }

    if (delay_ticks > 0) {
        Event_QueueDelayedEvent(event_type, event_id, object_id, delay_ticks, event_flags);
        goto	L_ret;
    }

    Event_DispatchCallbacks(event_type, event_id, object_id, event_flags, 0);

L_ret:
    return 0;
}

/* 0x44f0e0 */
uint32_t AM_STDCALL Timer_ScheduleCounterEvent(uint32_t unknown_unused_argument_1, uint32_t unknown_unused_argument_2)
{
    uint32_t sequence = g_timerScheduleCounter;
    int32_t timer_event_id = Timer_ScheduleEvent(3, 0, 3, (int32_t)sequence, (int32_t)sequence);
    g_timerScheduleCounter = sequence + 1;
    return (uint32_t)timer_event_id;
}

/* 0x44f100 */
uint32_t Event_ResetCallbackBuckets(void)
{
    {
        int remaining_buckets;
        for (remaining_buckets = 0x12; remaining_buckets != 0; --remaining_buckets) {
            ((uint32_t *)g_eventCallbackBucketsAddress)[0x12 - remaining_buckets] = 0;
        }
    }
    g_eventHostState = 0;
    return 0;
}

/* 0x44f120 */
uint32_t Script_RegisterEventCallbacks(void)
{
    if (g_game->network_role < 0 || (g_eventHostState = 2, 1 < g_game->network_role)) {
        g_eventHostState = 1;
    }
    CompoundEvent_RegisterCallbacks();
    return Animator_RegisterCallbacks();
}

/* 0x44f150 */
uint32_t Event_FreeQueuesAndCallbacks(void)
{
    struct DelayedEventNode *node;
    struct DelayedEventNode *node_next;
    struct EventCallbackBucket **head;
    struct EventCallbackBucket *cat;
    struct EventCallbackBucket *cat_next;
    struct EventCallback *handler;
    struct EventCallback *handler_next;

    g_eventHostState = 0;
    node = (struct DelayedEventNode *)(uintptr_t)g_queuedEventHead;
    while (node != NULL) {
        node_next = node->next;
        lib_free(node);
        node = node_next;
    }
    g_queuedEventHead = 0;

    head = g_eventCallbackBuckets;
    do {
        cat = *head;
        while (cat != NULL) {
            handler = cat->callbacks;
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
    } while ((uintptr_t)head != (uintptr_t)&g_freeSlotHead);

    g_nextEventId = 0x186a0;
    return (uint32_t)(uintptr_t)head;
}

/* 0x44f1e0 */
uint32_t Dialog_InitControlsAndFont(void)
{
    g_providerListBox = 0;
    g_sessionTreeView = 0;
    g_soundListBox = 0;
    g_previousFocusWindow = 0;
    g_insertedSessionItem = 0;
    g_treeBranchItem = 0;
    g_dialogResetField = 0;
    g_treeInsertAfter = 0xffff0001;
    {
        void *device_context = imp_GetDC((void *)(g_mainFrameWindow));
        ((struct ObjUntyped *)(device_context))->Font_CreateGdiFonts();
        return (uint32_t)imp_ReleaseDC((void *)(g_mainFrameWindow), device_context);
    }
}

/* 0x44f240 */
uint32_t Display_DeleteGdiObjects(void)
{
    return Font_DeleteGdiFonts();
}
