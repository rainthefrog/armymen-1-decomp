#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x432740 */
uint32_t NetPacketQueue_Nop1(void)
{
    return 0;
}

/* 0x432750 */
uint32_t ObjUntyped::NetQueue_Init(void)
{
    void * queue = (void *)this;
    uint32_t *queue_words = (uint32_t *)queue;
    queue_words[1] = 0;
    queue_words[2] = 0;
    queue_words[3] = 0;
    void *mutex_handle = imp_CreateMutexA(NULL, 0, NULL);
    queue_words[0] = (uint32_t)mutex_handle;
    uint32_t mutex_created = (mutex_handle != NULL);
    return mutex_created;
}

/* 0x432790 */
int32_t NetQueue::GetCount(void)
{
    struct NetQueue * queue = this;
    return queue->count;
}

/* 0x4327a0 */
uint32_t AM_FASTCALL NetQueue_Append(struct NetQueue *queue, struct NetQueueNode *node)
{

    imp_WaitForSingleObject(queue->mutex, INFINITE);
    node->next = 0;
    node->previous = queue->tail;
    if (queue->tail != 0) {
        queue->tail->next = node;
    } else {
        queue->head = node;
    }
    queue->tail = node;
    queue->count++;
    return imp_ReleaseMutex(queue->mutex);
}

/* 0x4327e0 */
uint32_t NetQueue::GetHeadPriority(void)
{
    struct NetQueue * queue = this;
    struct NetQueueNode *head = queue->head;
    return head == NULL ? 0 : (uint32_t)head->priority;
}

/* 0x4327f0 */
struct NetQueueNode * NetQueue::PopHead(void)
{
    struct NetQueue * queue = this;
    struct NetQueueNode *head;

    imp_WaitForSingleObject(queue->mutex, INFINITE);

    head = queue->head;
    if (head != NULL) {
        struct NetQueueNode *next = head->next;
        queue->head = next;
        if (next == NULL) {
            queue->tail = NULL;
        } else {
            next->previous = NULL;
        }
        queue->count--;
    }

    imp_ReleaseMutex(queue->mutex);
    return head;
}

/* 0x432830 */
struct NetQueueNode * AM_FASTCALL NetQueue_InsertByPriority(struct NetQueue *queue, struct NetQueueNode *node)
{
    struct NetQueueNode *prev;
    struct NetQueueNode *cur;
    uint32_t prio;

    imp_WaitForSingleObject(queue->mutex, INFINITE);

    prio = (uint32_t)node->priority;
    if (queue->head == NULL) {
        queue->head = node;
        queue->tail = node;
        node->previous = NULL;
        node->next = NULL;
    } else if ((uint32_t)queue->head->priority > prio) {
        struct NetQueueNode *old = queue->head;
        node->previous = NULL;
        node->next = old;
        queue->head = node;
        old->previous = node;
    } else {
        prev = queue->head;
        for (;;) {
            cur = prev->next;
            if (cur == NULL) {
                prev->next = node;
                node->previous = prev;
                node->next = NULL;
                queue->tail = node;
                break;
            }
            if ((uint32_t)cur->priority > prio) {
                if (cur->previous != NULL) {
                    cur->previous->next = node;
                    node->previous = cur->previous;
                } else {
                    queue->head = node;
                    node->previous = NULL;
                }
                node->next = cur;
                cur->previous = node;
                break;
            }
            prev = cur;
        }
    }

    queue->count++;
    imp_ReleaseMutex(queue->mutex);
    return node;
}

/* 0x4328e0 */
uint32_t ObjUntyped::NetQueue_RecycleNodes(void)
{
    uint32_t source_queue = (uint32_t)this;
    uint32_t queue_cursor;
    int32_t popped_node;
    uint32_t queued_node;
    void *free_queue;

    queue_cursor = source_queue;
    popped_node = (int32_t)((struct NetQueue *)((struct NetQueue *)(void *)queue_cursor))->PopHead();
    while (popped_node != 0) {
        queued_node = (uint32_t)popped_node;
        free_queue = g_freePacketQueueAddress;
        NetQueue_Append((struct NetQueue *)(free_queue), (struct NetQueueNode *)((void *)queued_node));
        popped_node = (int32_t)((struct NetQueue *)((struct NetQueue *)(void *)queue_cursor))->PopHead();
    }
    return 0;
}

/* 0x432910 */
int32_t AM_FASTCALL NetQueue_SetMaskByPriority(void *queue, int32_t priority, int32_t mask, uint32_t unused_arg_4)
{
    struct NetConnection * mutex_obj;
    mutex_obj = (struct NetConnection *)queue;
    int32_t search_priority;
    search_priority = priority;
    int32_t return_code;
    return_code = 0;
    struct NetConnection *cur_node;

    imp_WaitForSingleObject((void *)(mutex_obj->leading_word), 0xffffffff);

    cur_node = (struct NetConnection *)(mutex_obj->following_word);
    if (cur_node == 0) {
        goto	return_node;
    }

    while (1) {
        if (cur_node->send_ring_index == search_priority) {
            break;
        }
        cur_node = (struct NetConnection *)(cur_node->following_word);
        if (cur_node == 0) {
            goto	release_mutex;
        }
    }

    if (queue == 0) {
        goto	release_mutex;
    }

    cur_node->receive_ring_index |= (uint32_t)mask;
    goto	release_mutex;

return_node:
    return_code = (int32_t)cur_node;

release_mutex:
    imp_ReleaseMutex((void *)(mutex_obj->leading_word));
    return return_code;
}

/* 0x432990 */
uint32_t AM_FASTCALL NetQueue_CopyPacketByPriority(void *queue, int32_t priority, void *destination)
{
    struct NetConnection **mutex_handle = (struct NetConnection **)queue;
    int32_t search_priority = priority;
    void *packet_destination = destination;

    imp_WaitForSingleObject(*mutex_handle, 0xffffffff);

    struct NetConnection *found = NULL;
    struct NetConnection *node = (struct NetConnection *)(*mutex_handle)->receive_ring_index;
    while (node != NULL) {
        if (node->send_ring_index == search_priority) {
            found = node;
            break;
        }
        node = (struct NetConnection *)(node->receive_ring_index);
    }

    if (found != NULL) {
        uint32_t size = found->packet_size;
        void *packet_source = (void *)(found->packet_buffer);

        uint32_t word_count = size >> 2;
        uint32_t byte_count = size & 3;

        char *destination_cursor = (char *)packet_destination;
        char *source_cursor = (char *)packet_source;

        while (word_count--) {
            *(int32_t *)destination_cursor = *(int32_t *)source_cursor;
            destination_cursor += 4;
            source_cursor += 4;
        }

        while (byte_count--) {
            *destination_cursor++ = *source_cursor++;
        }
    }

    imp_ReleaseMutex(*mutex_handle);

    uint32_t copied_buffer = (uint32_t)(found != NULL ? packet_destination : 0);
    return copied_buffer;
}

/* 0x432a00 */
uint32_t AM_FASTCALL NetQueue_TakeResendPacket(void *resend_queue, void *destination)
{
    struct NetQueue *queue = (struct NetQueue *)(resend_queue);
    uint32_t matched_mask = 0;

    imp_WaitForSingleObject(queue->mutex, INFINITE);
    struct NetQueueNode *node = queue->head;
    if (node != NULL) {
        uint32_t resend_mask = g_resendPlayerMask;
        for (; node != NULL; node = node->next) {
            uint32_t node_mask = node->mask;
            matched_mask = node_mask & resend_mask;
            if (matched_mask != 0) {
                node->mask = node_mask & ~resend_mask;

                uint32_t size = node->packet_size;
                const uint8_t *source_cursor = (const unsigned char *)(node->packet_buffer);
                uint8_t *destination_cursor = (unsigned char *)(destination);
                for (uint32_t words = size >> 2; words != 0; --words) {
                    uint32_t packet_word;
                    memcpy(&packet_word, source_cursor, sizeof(packet_word));
                    memcpy(destination_cursor, &packet_word, sizeof(packet_word));
                    source_cursor += sizeof(packet_word);
                    destination_cursor += sizeof(packet_word);
                }
                for (uint32_t bytes = size & 3; bytes != 0; --bytes) {
                    *destination_cursor++ = *source_cursor++;
                }
                break;
            }
        }
    }
    imp_ReleaseMutex(queue->mutex);
    return matched_mask;
}

/* 0x432a80 */
uint32_t NetQueue::WalkNodes(void)
{
    struct NetQueue * queue = this;
    struct NetQueueNode *node;

    imp_WaitForSingleObject(queue->mutex, 0xffffffff);

    node = queue->head;
    while (node != NULL)
        node = node->next;

    return imp_ReleaseMutex(queue->mutex);
}

/* 0x432ab0 */
void AM_FASTCALL NetQueue_RemoveNode(struct NetQueue *queue, struct NetQueueNode *node)
{

    imp_WaitForSingleObject(queue->mutex, 0xffffffff);

    struct NetQueueNode *eax = node->previous;
    struct NetQueueNode *edi = node->next;

    if (eax == NULL) {
        if (edi == NULL) {
            queue->head = edi;
            queue->tail = NULL;
            queue->count--;
            imp_ReleaseMutex(queue->mutex);
        } else {
            edi->previous = NULL;
            queue->count--;
            imp_ReleaseMutex(queue->mutex);
        }
    } else {
        if (edi == NULL) {
            eax->next = NULL;
            queue->count--;
            queue->tail = eax;
            imp_ReleaseMutex(queue->mutex);
        } else {
            eax->next = edi;
            edi->previous = eax;
            queue->count--;
            imp_ReleaseMutex(queue->mutex);
        }
    }
}

/* 0x432b40 */
uint32_t Clock_GetTick(void)
{
    return imp_GetTickCount();
}

/* 0x432b50 */
int32_t Clock_GetAdjustedTick(void)
{
    uint32_t tick = Clock_GetTick();
    return (int32_t)(tick + g_tickOffset);
}

/* 0x432b60 */
static void ack_node(struct NetPlayerRecord *p, struct NetQueueNode *n, uint32_t now)
{
    uint32_t d = now - n->enqueue_tick;
    p->acked_packet_count++;
    if (p->round_trip_min == 0 || d < p->round_trip_min) {
        p->round_trip_min = d;
    }
    if (d > 0x2710) {
        d = 0x2710;
    }
    if (d > p->round_trip_max) {
        p->round_trip_max = d;
    }
    p->round_trip_sum += d;
    Net_RecordRoundTrip((struct NetPlayerRecord *)((int32_t)(uintptr_t)p), d);
    if ((g_playerSlotMask & n->mask) == 0) {
        NetQueue_RemoveNode(&g_sentPacketQueue, n);
        NetQueue_Append(&g_packetQueue, n);
    }
}

/* 0x432b60 */
int32_t ObjUntyped::Net_ReceivePacket(void)
{
    int32_t received_packet = (int32_t)this;
    struct NetReceivedPacket * self;
    self = (struct NetReceivedPacket *)(uintptr_t)received_packet;
    struct NetReceiveHeader *msg;
    struct NetPlayerRecord *peer, *local;
    uint32_t user, now, i, seq;

    if (self->source_player_id == 0) {
        return (int32_t)((struct ObjUntyped *)(received_packet))->Net_HandleSendBlockPacket();
    }
    msg = self->packet;
    if (msg->type == 16) {
        peer = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(self->source_player_id))->Net_FindPlayerRecord();
        local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_netConnection->local_player_id))->Net_FindPlayerRecord();
        if (peer == 0 || local == 0) {
            return (int32_t)(uintptr_t)local;
        }
        user = ((struct ObjUntyped *)(self->source_player_id))->Net_GetPlayerSlotBit();
        now = imp_GetTickCount();
        if (msg->ack_sequence > peer->acked_send_sequence && msg->ack_sequence < (uint32_t)local->next_send_sequence) {
            for (i = peer->acked_send_sequence + 1; i <= msg->ack_sequence; i++) {
                struct NetQueueNode * n;
                n = (struct NetQueueNode *)(uintptr_t)NetQueue_SetMaskByPriority(&g_sentPacketQueue, i, 0, user);
                if (n != 0) {
                    Net_ClearSendSequenceMark((int32_t)(uintptr_t)peer, i);
                    ack_node(peer, n, now);
                }
            }
            peer->acked_send_sequence = msg->ack_sequence;
        }
        if (msg->sequence == 0) {
            goto	finish;
        }
        goto	type12;
    }
    if (msg->type == 12) {
type12: {
        uint32_t cnt;
        cnt = 0;
        uint32_t resend_mask;
        peer = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(self->source_player_id))->Net_FindPlayerRecord();
        local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_netConnection->local_player_id))->Net_FindPlayerRecord();
        if (peer == 0 || local == 0) {
            return (int32_t)(uintptr_t)local;
        }
        resend_mask = peer->queue_node_mask;
        i = msg->sequence;
        if (i > msg->checksum) {
            goto	finish;
        }
        do {
            struct NetReceiveHeader * s;
            s = (struct NetReceiveHeader *)(uintptr_t)NetQueue_CopyPacketByPriority(&g_sentPacketQueue, i, (void *)&g_immediateResendPacket);
            if (s != 0) {
                if ((int32_t)cnt >= 2) {
                    NetQueue_SetMaskByPriority(&g_sentPacketQueue, i, 1, resend_mask);
                } else {
                    s->checksum = 0;
                    s->ack_sequence = peer->in_order_sequence;
                    s->checksum = ((struct ObjUntyped *)(s))->Net_ComputePacketChecksum();
                    ((struct NetConnection *)(g_netConnection))->Net_SendTrackedPacket(self->source_player_id, 0, (uint32_t)(uintptr_t)s, s->packet_size);
                    Net_MarkSequenceResent((struct NetPlayerRecord *)((int32_t)(uintptr_t)peer), i);
                    peer->resend_count++;
                    cnt++;
                    NetQueue_SetMaskByPriority(&g_sentPacketQueue, i, 0, resend_mask);
                }
            }
            i++;
        } while (i <= self->packet->checksum);
        goto	finish;
    }
    }
    if (msg->type == 11) {
        uint32_t initial_sequence;
        user = ((struct ObjUntyped *)(self->source_player_id))->Net_GetPlayerSlotBit();
        peer = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(self->source_player_id))->Net_FindPlayerRecord();
        if (peer == 0) {
            return 1;
        }
        local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_netConnection->local_player_id))->Net_FindPlayerRecord();
        if (local == 0) {
            return 1;
        }
        if (((struct ObjUntyped *)(msg))->Net_ComputePacketChecksum() != 0) {
            peer->bad_checksum_count++;
            return 1;
        }
        initial_sequence = peer->in_order_sequence + 1;
        if (local->next_send_sequence == 1 && initial_sequence == 1) {
            if (g_netConnection->is_host == 0) {
                peer->in_order_sequence = msg->sequence;
                local->session_started = initial_sequence;
                local->record_start_tick = imp_GetTickCount();
                local->session_start_tick = imp_GetTickCount() - (local->start_tick_adjustment >> 1);
            }
        } else if (peer->in_order_sequence == 0) {
            peer->in_order_sequence = msg->sequence;
        }
        peer->received_packet_count++;
        peer->total_received_bytes += msg->packet_size;
        now = imp_GetTickCount();
        peer->last_receive_tick = now;
        if (initial_sequence < 10 && msg->sequence > initial_sequence && msg->sequence - initial_sequence > 0x32) {
            goto	finish;
        }
        if (msg->ack_sequence > peer->acked_send_sequence && msg->ack_sequence < (uint32_t)local->next_send_sequence) {
            if (msg->sequence == 1) {
                ((struct NetQueue *)(&g_sentPacketQueue))->WalkNodes();
            }
            for (i = peer->acked_send_sequence + 1; i <= msg->ack_sequence; i++) {
                struct NetQueueNode * n;
                n = (struct NetQueueNode *)(uintptr_t)NetQueue_SetMaskByPriority(&g_sentPacketQueue, i, 0, user);
                if (n != 0) {
                    Net_ClearSendSequenceMark((int32_t)(uintptr_t)peer, i);
                    ack_node(peer, n, now);
                }
            }
        }
        peer->acked_send_sequence = msg->ack_sequence;
        if (msg->sequence > peer->highest_sequence) {
            peer->highest_sequence = msg->sequence;
        }
        seq = peer->in_order_sequence + 1;
        if (msg->sequence < seq) {
            peer->duplicate_packet_count++;
            goto	finish;
        }
        if (msg->sequence > seq) {
            uint32_t last_missing_sequence;
            uint32_t missing_sequence;
            uint32_t request_due;
            request_due = 0;
            self->queued_sequence = msg->sequence;
            NetQueue_InsertByPriority(&peer->reorder_queue, (struct NetQueueNode *)(self));
            last_missing_sequence = msg->sequence - 1;
            if (peer->reorder_queue.head != 0) {
                last_missing_sequence = ((struct NetQueue *)((int32_t)(uintptr_t)&peer->reorder_queue))->GetHeadPriority() - 1;
            }
            g_resendRequestStart = seq;
            g_resendRequestEnd = last_missing_sequence;
            if (last_missing_sequence < seq) {
                last_missing_sequence = seq;
            }
            if (last_missing_sequence - seq > 0x32) {
                g_resendRequestEnd = seq + 10;
            }
            for (missing_sequence = seq; missing_sequence <= last_missing_sequence; missing_sequence++) {
                if (Net_CheckResendInterval((int32_t)(uintptr_t)peer, missing_sequence) != 0) {
                    request_due = 1;
                }
            }
            if (request_due == 0) {
                return 1;
            }
            peer->missing_packet_count += last_missing_sequence - seq + 1;
            Net_SendPacket(&g_resendRequestPacket, self->source_player_id, 0);
            for (missing_sequence = seq; missing_sequence <= last_missing_sequence; missing_sequence++) {
                Net_MarkSequenceRequested((struct NetPlayerRecord *)((int32_t)(uintptr_t)peer), missing_sequence);
            }
            return 1;
        }
        NetQueue_Append((struct NetQueue *)g_receivedPacketQueue, (struct NetQueueNode *)self);
        if (seq == 1) {
            peer->arrival_gap_min = 0x2710;
            peer->arrival_gap_sum = 0;
            peer->arrival_gap_max = 0;
            peer->in_order_tick = now;
        } else {
            uint32_t prev, d;
            if (peer->in_order_tick == 0) {
                peer->in_order_tick = now;
            }
            prev = peer->in_order_tick;
            d = (now < prev) ? prev : now - prev;
            peer->in_order_tick = now;
            if (d < peer->arrival_gap_min) {
                peer->arrival_gap_min = d;
            }
            if (d > peer->arrival_gap_max) {
                peer->arrival_gap_max = d;
            }
            peer->arrival_gap_sum += d;
        }
        Net_MarkSequenceReceived((unsigned int *)((int32_t)(uintptr_t)peer), msg->sequence);
        Net_RemoveResendInterval((int32_t)(uintptr_t)peer, seq);
        peer->in_order_sequence = seq;
        seq++;
        if (((struct NetQueue *)((int32_t)(uintptr_t)&peer->reorder_queue))->GetHeadPriority() != seq) {
            return 1;
        }
        do {
            struct NetQueueNode * x;
            x = ((struct NetQueue *)(&peer->reorder_queue))->PopHead();
            if (x != 0) {
                NetQueue_Append((struct NetQueue *)g_receivedPacketQueue, (struct NetQueueNode *)(uintptr_t)x);
            }
            Net_RemoveResendInterval((int32_t)(uintptr_t)peer, seq);
            peer->in_order_sequence = seq;
            seq++;
        } while (((struct NetQueue *)((int32_t)(uintptr_t)&peer->reorder_queue))->GetHeadPriority() == seq);
        return 1;
    }
    return 0;
finish:
    NetQueue_Append(&g_packetQueue, (struct NetQueueNode *)self);
    return 1;
}

/* 0x433140 */
uint32_t Net_PeekPacketSize(void)
{
    uint32_t packet_size;
    void *destination_id;
    void *source_id;

    destination_id = &packet_size;
    source_id = &packet_size;
    packet_size = 0;
    ((struct NetConnection *)(g_netConnection))->Net_ReceiveTrackedPacket(source_id, (unsigned int)(destination_id), 1, 0, &packet_size);
    return packet_size;
}

/* 0x433180 */
uint32_t Net_RunReceiveThread(void)
{

    BOOL (WINAPI *post_message)(HWND, UINT, WPARAM, LPARAM) = imp_PostMessageA;
    DWORD (WINAPI *wait_for_events)(DWORD, const HANDLE *, BOOL, DWORD) = imp_WaitForMultipleObjects;
    struct NetQueueNode *node = NULL;
    uint32_t discard_size = 0x400;
    uint32_t discard_destination;
    uint32_t discard_source;

    while (wait_for_events(g_receiveEventCount, (const HANDLE *)g_receiveEventArray, FALSE, INFINITE) != WAIT_OBJECT_0) {
        BOOL received_packet = FALSE;

        for (;;) {
            if (node == NULL) {
                node = ((struct NetQueue *)(&g_packetQueue))->PopHead();
                if (node == NULL) {
                    node = ((struct NetQueue *)(&g_packetQueue))->PopHead();
                }
                if (node == NULL) {
                    ((struct NetConnection *)(g_netConnection))->Net_ReceiveTrackedPacket(&discard_source, (uint32_t)(uintptr_t)&discard_destination, 1, g_discardPacketBuffer, &discard_size);
                    post_message((HWND)(uintptr_t)g_mainFrameWindow, 0x46b, 1, 0);
                    break;
                }
            }

            void *data = node->packet_buffer;
            node->packet_size = 0x400;
            int32_t result = ((struct NetConnection *)(g_netConnection))->Net_ReceiveTrackedPacket(&node->source_player_id, (uint32_t)(uintptr_t)&node->destination_player_id, 1, data, &node->packet_size);
            if ((uint32_t)result == 0x8877001eU) {
                ((struct ObjUntyped *)(0x47))->Net_ShowResourceError();
                continue;
            }
            if (result != 0) {
                break;
            }

            if (((struct ObjUntyped *)((int32_t)(intptr_t)node))->Net_ReceivePacket() == 0) {
                NetQueue_Append((struct NetQueue *)g_receivedPacketQueue, node);
            }
            received_packet = TRUE;
            node = NULL;
        }

        if (received_packet) {
            post_message((HWND)(uintptr_t)g_mainFrameWindow, 0x464, 0, 0);
        }
    }

    imp_WaitForSingleObject((HANDLE)(uintptr_t)g_receiveStopEvent, INFINITE);
    return 0;
}

/* 0x4332b0 */
uint32_t Net_StopReceiveThread(void)
{
    DWORD exit_code;
    uint32_t ready_event;

    ((struct ObjUntyped *)(&g_packetQueue))->NetQueue_CloseMutex();
    ((struct ObjUntyped *)(g_receivedPacketQueue))->NetQueue_CloseMutex();
    ((struct ObjUntyped *)(&g_sentPacketQueue))->NetQueue_CloseMutex();
    ((struct ObjUntyped *)(g_delayedPacketQueue))->NetQueue_CloseMutex();
    imp_SetEvent((HANDLE)g_receiveStopEvent);
    if (g_receiveThread != 0) {
        while (imp_GetExitCodeThread((HANDLE)g_receiveThread, &exit_code) == 0) {
        }
        imp_CloseHandle((HANDLE)g_receiveThread);
    }
    if (g_receiveStopEvent != 0) {
        imp_CloseHandle((HANDLE)g_receiveStopEvent);
    }
    ready_event = g_receiveReadyEvent;
    g_receiveStopEvent = 0;
    if (ready_event != 0) {
        imp_CloseHandle((HANDLE)ready_event);
    }
    g_receiveReadyEvent = 0;
    return ready_event;
}

/* 0x433360 */
uint32_t ObjUntyped::NetQueue_CloseMutex(void)
{
    void * queue = (void *)this;
    uint32_t * queue_words = (unsigned int *)(queue);
    uint32_t mutex_handle = queue_words[0];
    queue_words[1] = 0;
    queue_words[2] = 0;
    if (mutex_handle != 0) {
        imp_CloseHandle((void *)(mutex_handle));
    }
    queue_words[0] = 0;
    return 0;
}

/* 0x433390 */
uint32_t Net_StartReceiveThread(void)
{
    uint32_t queue_initialized;

    queue_initialized = ((struct ObjUntyped *)(g_freePacketQueueAddress))->NetQueue_Init();
    if (queue_initialized == 0) {
        return 0;
    }

    queue_initialized = ((struct ObjUntyped *)(g_receivedPacketQueue))->NetQueue_Init();
    if (queue_initialized == 0) {
        return 0;
    }

    queue_initialized = ((struct ObjUntyped *)(g_sentPacketQueueAddress))->NetQueue_Init();
    if (queue_initialized == 0) {
        return 0;
    }

    queue_initialized = ((struct ObjUntyped *)(g_delayedPacketQueue))->NetQueue_Init();
    if (queue_initialized == 0) {
        return 0;
    }

    lib_srand(0);

    uint8_t *node_buffer_field = (uint8_t *)g_packetNodeBufferField;
    uint32_t *buffer_cursor = (uint32_t *)g_packetBufferPool;
    do {
        *(uint32_t *)(node_buffer_field - 0x10) = 0x400;
        *(uint32_t **)node_buffer_field = buffer_cursor;
        for (int i = 0; i < 0x100; i++)
            *buffer_cursor++ = (uint32_t)lib_rand();
        NetQueue_Append((struct NetQueue *)(g_freePacketQueueAddress), (struct NetQueueNode *)(node_buffer_field - 0x20));
        node_buffer_field += 0x28;
    } while ((uintptr_t)buffer_cursor < (uintptr_t)g_packetBufferPoolEnd);

    void *stop_event = imp_CreateEventA(NULL, 0, 0, NULL);
    g_receiveStopEvent = (uint32_t)stop_event;
    void *ready_event = imp_CreateEventA(NULL, 0, 0, NULL);
    g_receiveReadyEvent = (uint32_t)ready_event;
    g_playerReceiveEvent = (uint32_t)ready_event;
    g_receiveEventCount = 2;

    for (uint32_t i = 0; i < 6; i++)
        ((struct ObjUntyped *)(i))->Net_InitPlayerSlot();

    void *hThread = imp_CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Net_RunReceiveThread, NULL, 0,
                                     (unsigned long *)g_receiveThreadId);
    g_receiveThread = (uint32_t)hThread;
    return imp_SetThreadPriority(hThread, 1) ? 1 : 0;
}

/* 0x4334a0 */
int32_t AM_FASTCALL Net_SendPacket(void *packet_data, int32_t destination, uint32_t send_flags)
{
    struct NetPacketHeader *packet = (struct NetPacketHeader *)(packet_data);
    struct NetPlayerRecord *recipient = NULL;

    if (!g_netConnection->session_active || destination == -1)
        return E_FAIL;
    if (g_netConnection->send_blocked)
        return (int32_t)0x887700aaU;

    if (packet->packet_type == 11) {
        uint32_t player_mask = ((struct ObjUntyped *)((uint32_t)destination))->Net_GetPlayerSlotBit();
        if (!NetQueue_SetMaskByPriority(&g_sentPacketQueue, (int32_t)packet->sequence, 1, player_mask)) {
            struct NetQueueNode *node = (struct NetQueueNode *)(uintptr_t)((struct NetQueue *)(&g_packetQueue))->PopHead();
            if (node == NULL) {
                Net_ReportQueueError();
                return E_OUTOFMEMORY;
            }
            node->mask = player_mask;
            node->priority = (int32_t)packet->sequence;
            node->enqueue_tick = imp_GetTickCount();
            if (packet->packet_size > node->capacity)
                return (int32_t)0x887700e6U;
            memcpy(node->packet_buffer, packet, packet->packet_size);
            node->packet_size = packet->packet_size;
            NetQueue_Append(&g_sentPacketQueue, node);
        }

        recipient = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(destination))->Net_FindPlayerRecord();
        if (recipient != NULL) {
            uint32_t sequence = recipient->in_order_sequence;
            packet->checksum = 0;
            packet->ack_sequence = sequence;
            uint32_t packet_checksum = ((struct ObjUntyped *)(packet))->Net_ComputePacketChecksum();
            sequence = packet->ack_sequence;
            packet->checksum = packet_checksum;
            recipient->sent_ack_sequence = sequence;
            uint32_t send_tick = imp_GetTickCount();
            recipient->last_send_tick = send_tick;
            ++recipient->sent_packet_count;
            recipient->total_sent_bytes += packet->packet_size;
            if (!recipient->acked_send_sequence && packet->sequence > 1)
                recipient->acked_send_sequence = (int32_t)(packet->sequence - 1);
            if (destination != 0)
                Net_MarkSequenceSent((int *)((int32_t)(uintptr_t)recipient), packet->sequence);
        }
    }

    struct NetPlayerRecord *local =
        (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_netConnection->local_player_id))->Net_FindPlayerRecord();
    int32_t drop_roll = Random_SampleIntegerRange(0, 100);
    g_packetDropRoll = (uint32_t)drop_roll;
    if (local != NULL) {
        int32_t threshold = local->drop_threshold;
        if (threshold != 0 && !(send_flags & 1)) {
            if (local->drop_rule == 0) {
                if (drop_roll <= threshold)
                    return 0;
            } else if (recipient != NULL &&
                       (int32_t)(recipient->sent_packet_count % 100) >
                           (int32_t)(100U - (uint32_t)threshold)) {
                return 0;
            }
        }
        if (local->send_delay != 0) {
            uint32_t due_tick = Net_SampleSendDelay(local->send_delay, local->delay_smoothing);
            due_tick += imp_GetTickCount();
            struct NetQueueNode *node = (struct NetQueueNode *)(uintptr_t)((struct NetQueue *)(&g_packetQueue))->PopHead();
            if (node != NULL) {
                node->priority = (int32_t)due_tick;
                node->mask = send_flags;
                node->enqueue_tick = imp_GetTickCount();
                node->destination_player_id = (uint32_t)destination;
                uint32_t buffer_capacity = node->capacity;
                node->source_player_id = (uint32_t)g_netConnection->local_player_id;
                if (packet->packet_size > buffer_capacity)
                    return (int32_t)0x887700e6U;
                memcpy(node->packet_buffer, packet, packet->packet_size);
                node->packet_size = packet->packet_size;
                NetQueue_InsertByPriority((struct NetQueue *)(g_delayedPacketQueue), node);
                return 0;
            }
        }
    }

    int32_t status = (int32_t)((struct NetConnection *)(g_netConnection))->Net_SendTrackedPacket((uint32_t)destination, send_flags, (uint32_t)(uintptr_t)packet, packet->packet_size);
    if (status >= 0 || status == E_FAIL || status == E_INVALIDARG ||
        status == (int32_t)0x88770096U)
        return status;
    switch ((uint32_t)status) {
    case 0x8877010eU:
        ((struct ObjUntyped *)(0x41))->Net_ShowResourceError();
        break;
    case 0x88770082U:
        ((struct ObjUntyped *)(0x42))->Net_ShowResourceError();
        break;
    case 0x887700e6U:
        ((struct ObjUntyped *)(0x45))->Net_ShowResourceError();
        break;
    }
    g_closeRequested = 1;
    Net_PostWindowClose();
    return status;
}

/* 0x4337d0 */
uint32_t ObjUntyped::Net_HandleSendBlockPacket(void)
{
    int32_t received_packet = (int32_t)this;
    struct NetReceivedPacket *self = (struct NetReceivedPacket *)(uintptr_t)received_packet;

    if (self->packet->type == 0x31) {
        g_netConnection->send_blocked = 1;
    }
    return 0;
}

/* 0x4337f0 */
uint32_t Net_DispatchReceivedPackets(void)
{
    struct NetQueueNode *node;
    uint32_t queue_stop_result = (uint32_t)(uintptr_t)g_netConnection;

    if (g_netConnection->session_active == 0)
        return queue_stop_result;

    node = ((struct NetQueue *)(g_receivedPacketQueue))->PopHead();
    queue_stop_result = (uint32_t)(uintptr_t)node;
    while (node != NULL) {
        if (node->source_player_id != 0) {
            ((struct ObjUntyped *)(node->packet_buffer))->Net_DispatchPacket(node->source_player_id, node->destination_player_id);
        } else {
            ((struct ObjUntyped *)(node->packet_buffer))->Net_HandleSystemMessage(0, node->destination_player_id);
        }
        NetQueue_Append(&g_packetQueue, node);
        node = ((struct NetQueue *)(g_receivedPacketQueue))->PopHead();
        queue_stop_result = (uint32_t)(uintptr_t)node;
    }
    return queue_stop_result;
}

/* 0x433860 */
uint32_t ObjUntyped::Net_ComputePacketChecksum(void)
{
    void * packet = (void *)this;
    uint32_t checksum = 0;
    uint32_t *word_cursor = (uint32_t *)packet;
    uint32_t word_count = word_cursor[1] >> 2;

    if (word_count > 0) {
        uint32_t packet_word = word_cursor[0];
        word_cursor++;
        while (1) {
            checksum ^= packet_word;
            packet_word = word_cursor[0];
            word_cursor++;
            word_count--;
            if (word_count == 0) break;
        }
    }

    return checksum;
}

/* 0x433880 */
uint32_t ObjUntyped::Net_ShowResourceError(void)
{
    uint32_t resource_id = (uint32_t)this;
    char error_prefix[32];
    char error_message[256];

    imp_LoadStringA((HINSTANCE)g_moduleHandle, resource_id, error_message, 0x100);
    imp_LoadStringA((HINSTANCE)g_moduleHandle, 0x1c, error_prefix, 0x20);
    Dialog_ShowError((const char *)g_errorFormat, error_prefix, error_message);
    return 0;
}

/* 0x4338e0 */
uint32_t Net_PostWindowClose(void)
{
    g_closeRequested = 1;
    return (uint32_t)imp_PostMessageA((void *)(g_mainFrameWindow), 0x10, 0, 0);
}

/* 0x433900 */
uint32_t ObjUntyped::Net_InitPlayerSlot(void)
{
    int32_t slot_index = (int32_t)this;
    int32_t record_offset = (slot_index * 64 - slot_index) * 32;
    uint32_t slot_bit = 1;
    slot_bit <<= (slot_index & 0x1f);

    *(uint32_t *)(g_playerRecordTable + record_offset) = 0;
    *(uint32_t *)(g_playerRecordInOrderSequence + record_offset) = 0;
    *(uint32_t *)(g_playerRecordHighestSequence + record_offset) = 0;
    *(uint32_t *)(g_playerRecordAckedSendSequence + record_offset) = 0;
    *(uint32_t *)(g_playerRecordSentAckSequence + record_offset) = 0;
    *(uint32_t *)(g_playerRecordSlotBit + record_offset) = slot_bit;
    *(uint32_t *)(g_playerRecordLastSendTick + record_offset) = 0;
    *(uint32_t *)(g_playerRecordReceivedPacketCount + record_offset) = 0;
    *(uint32_t *)(g_playerRecordSentPacketCount + record_offset) = 0;
    *(uint32_t *)(g_playerRecordAckedPacketCount + record_offset) = 0;
    *(uint32_t *)(g_playerRecordResetCounter + record_offset) = 0;
    *(uint32_t *)(g_playerRecordBadChecksumCount + record_offset) = 0;
    *(uint32_t *)(g_playerRecordMissingPacketCount + record_offset) = 0;
    *(uint32_t *)(g_playerRecordDuplicatePacketCount + record_offset) = 0;
    *(uint32_t *)(g_playerRecordRoundTripMin + record_offset) = 0;
    *(uint32_t *)(g_playerRecordRoundTripMax + record_offset) = 0;
    *(uint32_t *)(g_playerRecordRoundTripSum + record_offset) = 0;
    *(uint32_t *)(g_playerRecordStartTick + record_offset) = 0;

    return (uint32_t)((struct ObjUntyped *)((void *)(g_playerRecordReorderQueue + record_offset)))->NetQueue_Init();

}

/* 0x433990 */
uint32_t ObjUntyped::Net_RegisterPlayer(void)
{
    int32_t id = (int32_t)this;
    uint32_t already_registered = 0;

    for (size_t i = 0; i < sizeof(g_playerRecordTable_typed) / sizeof(g_playerRecordTable_typed[0]); ++i) {
        struct NetPlayerRecord *player = &g_playerRecordTable_typed[i];
        if (player->player_id != 0) {
            if (player->player_id == id)
                already_registered = 1;
            continue;
        }

        player->player_id = id;
        player->in_order_sequence = 0;
        player->highest_sequence = 0;
        player->acked_send_sequence = 0;
        player->next_send_sequence = 1;
        player->slot_bit = 1u << i;
        g_playerSlotMask |= player->slot_bit;
        player->queue_node_mask = 1u << (i + 4);
        player->sent_ack_sequence = 0;
        player->last_send_tick = 0;
        player->received_packet_count = 0;
        player->sent_packet_count = 0;
        player->acked_packet_count = 0;
        player->reset_counter = 0;
        player->missing_packet_count = 0;
        player->duplicate_packet_count = 0;
        player->round_trip_min = 0;
        player->round_trip_max = 0;
        g_resendPlayerMask |= player->queue_node_mask;
        player->round_trip_sum = 0;
        player->record_start_tick = imp_GetTickCount();

        player->acked_send_sequence = 0;
        player->bad_checksum_count = 0;
        player->slot_init_word = 0;
        player->slot_init_next_word = 0;
        player->drop_rule = 0;
        player->drop_threshold = 0;
        player->drop_adjacent_word = 0;
        player->send_delay = 0;
        player->delay_smoothing = 0;
        player->session_started = (uint32_t)g_netConnection->is_host;

        for (size_t word = 0; word < sizeof(player->send_sequence_marks) / sizeof(player->send_sequence_marks[0]); ++word) {
            player->send_sequence_marks[word] = 0;
            player->receive_sequence_marks[word] = 0;
        }
        return 1;
    }
    return already_registered;
}

/* 0x433af0 */
int32_t ObjUntyped::Net_FindPlayerRecord(void)
{
    int32_t id = (int32_t)this;
    int32_t player_record = 0;

    for (size_t i = 0; i < 6; ++i) {
        if (g_playerRecordTable_typed[i].player_id == id)
            player_record = (int32_t)(uintptr_t)&g_playerRecordTable_typed[i];
    }

    return player_record;
}

/* 0x433b10 */
int32_t Net_FindLocalPlayerRecord(void)
{
    int *player_record = 0;
    struct LookupEntry20 *cursor = (struct LookupEntry20 *)g_playerRecordTable;
    struct LookupEntry20 *end = (struct LookupEntry20 *)g_playerRecordTableEnd;
    int val = g_netConnection->local_player_id;

    do {
        if (cursor->player_id == val) {
            player_record = (int *)cursor;
        }
        cursor = (struct LookupEntry20 *)((char *)cursor + sizeof(struct LookupEntry20));
    } while ((int32_t)cursor < (int32_t)end);

    return (int32_t)player_record;
}

/* 0x433b40 */
uint32_t ObjUntyped::Net_RemovePlayer(void)
{
    int32_t id = (int32_t)this;
    if (id == 0 || id == -1)
        return 0;

    struct NetPlayerRecord *player = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(id))->Net_FindPlayerRecord();
    if (player == NULL)
        return 0;
    struct NetPlayerRecord *local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_netConnection->local_player_id))->Net_FindPlayerRecord();
    if (local == NULL)
        return 0;

    ((struct ObjUntyped *)((uintptr_t)&player->reorder_queue))->NetQueue_RecycleNodes();
    if (id != g_netConnection->local_player_id) {
        uint32_t slot_bit = ((struct ObjUntyped *)(id))->Net_GetPlayerSlotBit();
        for (int32_t i = player->acked_send_sequence + 1; i <= local->next_send_sequence - 1; ++i) {
            struct NetQueueNode *node = (struct NetQueueNode *)(uintptr_t)NetQueue_SetMaskByPriority(&g_sentPacketQueue, i, 0, slot_bit);
            if (node != NULL && (g_playerSlotMask & node->mask) == 0) {
                NetQueue_RemoveNode(&g_sentPacketQueue, node);
                NetQueue_Append(&g_packetQueue, node);
            }
        }
    }

    if ((int32_t)((struct NetQueue *)((intptr_t)&g_packetQueue))->GetCount() > 300 && (((struct Game *)(g_game))->GetFlags() & 0x2000) != 0)
        ((struct Game *)(g_game))->ClearFlags(0x2000);

    for (size_t i = 0; i < sizeof(g_playerRecordTable_typed) / sizeof(g_playerRecordTable_typed[0]); ++i) {
        if (g_playerRecordTable_typed[i].player_id == id) {
            g_playerRecordTable_typed[i].player_id = 0;
            return 1;
        }
    }
    return 0;
}

/* 0x433c80 */
uint32_t ObjUntyped::Net_GetPlayerSlotBit(void)
{
    uint32_t player_id = (uint32_t)this;
    int32_t player_record = ((struct ObjUntyped *)(player_id))->Net_FindPlayerRecord();
    if (player_record != 0) {
        return ((struct NetPlayerRecord *)(uintptr_t)player_record)->slot_bit;
    }
    return 0;
}

/* 0x433c90 */
uint32_t ObjUntyped::Net_GetPlayerResendMask(void)
{
    uint32_t player_id = (uint32_t)this;
    int32_t player_record = ((struct ObjUntyped *)(player_id))->Net_FindPlayerRecord();
    if (player_record != 0) {
        return ((struct NetPlayerRecord *)(uintptr_t)player_record)->queue_node_mask;
    }
    return 0;
}

/* 0x433ca0 */
uint32_t AM_FASTCALL Net_ResetPlayerRecord(struct NetPlayerRecord *player, int32_t mode)
{
    struct NetQueueNode *node;

    if (player->player_id != 0) {
        player->next_send_sequence = 1;
        player->in_order_sequence = 0;
        player->highest_sequence = 0;
        player->acked_send_sequence = 0;
        player->last_send_tick = 0;
        player->received_packet_count = 0;
        player->sent_packet_count = 0;
        player->total_received_bytes = 0;
        player->total_sent_bytes = 0;
        player->acked_packet_count = 0;
        player->reset_counter = 0;
        player->missing_packet_count = 0;
        player->resend_count = 0;
        player->duplicate_packet_count = 0;
        player->round_trip_min = 0x186a0;
        player->round_trip_max = 0;
        player->arrival_gap_sum = 0;
        player->arrival_gap_min = 0x2710;
        player->arrival_gap_max = 0;
        player->round_trip_sum = 0;
        player->record_start_tick = 0;
        player->bad_checksum_count = 0;
        player->session_started = (uint32_t)mode;
        player->in_order_tick = imp_GetTickCount();
        player->last_receive_tick = imp_GetTickCount();
        player->reset_word = 0;
        player->resend_interval_count = 0;
        player->zero_retry_count = 0;
        player->one_retry_count = 0;
        player->two_retry_count = 0;
        player->higher_retry_count = 0;
        player->sample_index = 0;
        memset(player->round_trip_samples, 0, 0x80);
        memset(player->send_sequence_marks, 0, 0x1e0);
        memset(player->receive_sequence_marks, 0, 0x1e0);

        node = ((struct NetQueue *)(&player->reorder_queue))->PopHead();
        while (node != NULL) {
            NetQueue_Append(&g_packetQueue, node);
            node = ((struct NetQueue *)(&player->reorder_queue))->PopHead();
        }
    }

    return 0;
}

/* 0x433da0 */
uint32_t Net_ResetActivePlayers(void)
{
    uint32_t player_cursor = (uint32_t)g_playerRecordTable;
    do {
        uint32_t player_id = *(uint32_t *)player_cursor;
        if (player_id != 0) {
            struct NetConnection *ecx = g_netConnection;
            if (player_id == ecx->local_player_id && ecx->is_host != 0) {
                Net_ResetPlayerRecord((struct NetPlayerRecord *)((void *)player_cursor), 1);
            } else {
                Net_ResetPlayerRecord((struct NetPlayerRecord *)((void *)player_cursor), 0);
            }
        }
        player_cursor += 0x7e0;
    } while ((int32_t)player_cursor < (int32_t)g_playerRecordTableEnd);
    return 0;
}

/* 0x433df0 */
uint32_t AM_FASTCALL Net_CheckResendInterval(int32_t player, int32_t sequence)
{
    struct NetPlayerRecord *self = (struct NetPlayerRecord *)(uintptr_t)player;
    uint32_t now = imp_GetTickCount();
    uint32_t ack_count = self->acked_packet_count;
    if (ack_count < 1)
        ack_count = 1;

    uint32_t retry_delay = self->round_trip_sum / ack_count;
    if (retry_delay > 0xbb8)
        retry_delay = 0xbb8;

    uint32_t interval_count = self->resend_interval_count;
    if (interval_count != 0 && (int32_t)interval_count > 0) {
        for (int32_t i = 0; i < (int32_t)interval_count; ++i) {
            struct ResendInterval *entry = &self->resend_intervals[i];
            if (entry->id == (uint32_t)sequence) {
                if (now <= retry_delay + entry->request_tick)
                    return 0;
                entry->retries += 1;
                entry->request_tick = now;
                return 1;
            }
        }
    }

    uint32_t interval_index = self->resend_interval_count;
    struct ResendInterval *entry = &self->resend_intervals[interval_index];
    entry->id = (uint32_t)sequence;
    entry->request_tick = now;
    entry->retries = self->duplicate_packet_count < (self->missing_packet_count >> 1);

    uint32_t next_count = interval_index + 1;
    self->resend_interval_count = next_count;
    if ((int32_t)next_count >= 0x3c)
        self->resend_interval_count = next_count - 1;
    return entry->retries;
}

/* 0x433ee0 */
uint32_t AM_FASTCALL Net_RemoveResendInterval(int32_t player, int32_t sequence)
{
    struct NetPlayerRecord *rec = (struct NetPlayerRecord *)(uintptr_t)player;
    int32_t interval_count = (int32_t)rec->resend_interval_count;
    int32_t interval_index;

    if (interval_count <= 0) {
        return 0;
    }
    for (interval_index = 0; interval_index < interval_count; interval_index++) {
        if (rec->resend_intervals[interval_index].id == (uint32_t)sequence)
            break;
    }
    if (interval_index >= interval_count) {
        return 0;
    }

    uint32_t retry_bucket = rec->resend_intervals[interval_index].retries;
    if (retry_bucket > 3) {
        retry_bucket = 3;
    }
    rec->id_retry_counters[retry_bucket] += 1;

    for (int32_t j = interval_index + 1; j < (int32_t)rec->resend_interval_count; j++) {
        rec->resend_intervals[j - 1] = rec->resend_intervals[j];
    }
    rec->resend_interval_count -= 1;
    return 0;
}

/* 0x433f70 */
uint32_t AM_FASTCALL Net_RecordRoundTrip(struct NetPlayerRecord *player, uint32_t round_trip)
{

    uint32_t index = player->sample_index;
    player->round_trip_samples[index] = (int32_t)round_trip;

    uint32_t next_index = index + 1;
    player->sample_index = next_index;
    if ((int32_t)next_index >= 0x20) {
        player->sample_index = 0;
        next_index = 0;
    }
    return next_index;
}

/* 0x433fa0 */
int32_t NetPlayerRecord::Net_AverageRoundTrip(void)
{
    struct NetPlayerRecord * player = this;
    uint32_t sample_sum = 0;

    for (int i = 0; i < 0x20; ++i)
        sample_sum += (uint32_t)player->round_trip_samples[i];

    int32_t adjusted_sum = (int32_t)sample_sum;
    if (adjusted_sum < 0)
        adjusted_sum += 0x1f;
    return adjusted_sum >> 5;
}

/* 0x433fd0 */
int32_t ObjUntyped::Net_GetPlayerRoundTrip(void)
{
    uint32_t player_id = (uint32_t)this;
    int sample_sum = 0;
    int sample_address = ((struct ObjUntyped *)(player_id))->Net_FindPlayerRecord();
    if (sample_address == 0) {
        return 0;
    }
    sample_address += 0x3a0;
    int samples_left = 0x20;
    do {
        int sample_or_rounding = *(int *)(sample_address);
        sample_address += 4;
        sample_sum += sample_or_rounding;
        samples_left--;
    } while (samples_left != 0);
    sample_address = sample_sum;
    int sample_or_rounding = sample_address >> 31;
    sample_or_rounding &= 0x1f;
    sample_address += sample_or_rounding;
    sample_address >>= 5;
    return sample_address;
}

/* 0x434000 */
uint32_t AM_FASTCALL Net_SampleSendDelay(uint32_t delay, int32_t smoothing)
{

    if (smoothing == 0) {
        return delay;
    }

    int32_t draw_count = (int32_t)(100u - (uint32_t)smoothing);
    if (draw_count < 1) {
        draw_count = 1;
    }

    int32_t delay_sum = 0;
    int32_t maximum_delay = (int32_t)(delay * 2u);

    for (int32_t i = draw_count; i > 0; i--) {
        delay_sum = (int32_t)((uint32_t)delay_sum + (uint32_t)Random_SampleIntegerRange(0, maximum_delay));
    }

    return (uint32_t)(delay_sum / draw_count);
}

/* 0x434040 */
uint32_t Net_SendDuePackets(void)
{
    uint32_t current_tick = imp_GetTickCount();
    while (g_delayedPacketHead != 0) {
        struct NetQueueNode *head = (struct NetQueueNode *)g_delayedPacketHead;
        if (current_tick < (uint32_t)head->priority) {
            break;
        }
        struct NetQueueNode *node = ((struct NetQueue *)((struct NetQueue *)g_delayedPacketQueue))->PopHead();
        int32_t result = (int32_t)((struct NetConnection *)(g_netConnection))->Net_SendTrackedPacket(node->destination_player_id, node->mask, (uint32_t)(uintptr_t)node->packet_buffer, node->packet_size);
        if (result < 0) {
            if (result == (int32_t)0x80004005) {
                break;
            }
            if (result == (int32_t)0x8877010e) {
                ((struct ObjUntyped *)(0x41))->Net_ShowResourceError();
            }
            if (result == (int32_t)0x88770082) {
                ((struct ObjUntyped *)(0x42))->Net_ShowResourceError();
            }
            if (result == (int32_t)0x80070057) {
                break;
            }
            if (result == (int32_t)0x88770096) {
                break;
            }
            if (result == (int32_t)0x887700e6) {
                ((struct ObjUntyped *)(0x45))->Net_ShowResourceError();
            }
        }
        NetQueue_Append((struct NetQueue *)(g_freePacketQueueAddress), node);
    }
    return 0;
}

/* 0x434100 */
uint32_t Net_ResendPendingPackets(void)
{
    uint32_t resend_mask;
    int32_t batch_count = 0;
    int32_t player_slot;

    resend_mask = NetQueue_TakeResendPacket(&g_sentPacketQueue, g_pendingResendPacket);
    while (resend_mask != 0) {
        for (player_slot = 1; player_slot < 4; player_slot++) {
            uint32_t player_id = g_netConnection->player_ids[player_slot];
            struct NetPlayerRecord *player;
            int32_t send_status;

            if (player_id == 0 || player_id == 0xffffffff)
                continue;
            player = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)((int32_t)player_id))->Net_FindPlayerRecord();
            if (player == NULL)
                continue;
            if ((resend_mask & ((struct ObjUntyped *)(player_id))->Net_GetPlayerResendMask()) == 0)
                continue;
            if (g_pendingResendSequence < player->acked_send_sequence)
                continue;

            g_pendingResendAck = player->in_order_sequence;
            g_pendingResendChecksum = 0;
            g_pendingResendChecksum = ((struct ObjUntyped *)(g_pendingResendPacket))->Net_ComputePacketChecksum();
            Net_MarkSequenceResent((struct NetPlayerRecord *)((int32_t)(uintptr_t)player), g_pendingResendSequence);
            send_status = (int32_t)((struct NetConnection *)(g_netConnection))->Net_SendTrackedPacket(player_id, 0, (uint32_t)(uintptr_t)g_pendingResendPacket, g_pendingBatchLength);
            if (send_status < 0) {
                if (send_status == (int32_t)E_FAIL)
                    return (uint32_t)send_status;
                if (send_status == (int32_t)0x8877010e)
                    ((struct ObjUntyped *)(0x41))->Net_ShowResourceError();
                if (send_status == (int32_t)0x88770082)
                    ((struct ObjUntyped *)(0x42))->Net_ShowResourceError();
                if (send_status == (int32_t)E_INVALIDARG || send_status == (int32_t)0x88770096)
                    return (uint32_t)send_status;
                if (send_status == (int32_t)0x887700e6)
                    ((struct ObjUntyped *)(0x45))->Net_ShowResourceError();
            }
        }
        if (++batch_count > 2)
            return (uint32_t)batch_count;
        resend_mask = NetQueue_TakeResendPacket(&g_sentPacketQueue, g_pendingResendPacket);
    }
    return 0;
}

/* 0x434250 */
uint32_t NetPacketQueue_Nop2(void)
{
    return 0;
}

/* 0x434260 */
uint32_t Net_ReportQueueError(void)
{
    if (g_queueErrorReported == 0) {
        g_queueErrorReported = 1;
        ((struct ObjUntyped *)(0x46))->Net_ShowResourceError();
        ((struct ObjUntyped *)(0))->Game_ExitPlay();
    }
    return 0;
}

/* 0x434290 */
uint32_t AM_FASTCALL Net_MarkSequenceSent(int32_t *player, uint32_t sequence)
{
    if (player != NULL) {
        uint32_t quotient = sequence / 0x78;
        uint32_t mark_index = sequence % 0x78;
        uint32_t *player_words = (uint32_t *)player;
        player_words[0x108 + mark_index] = 1;
        return quotient;
    }
    return sequence;
}

/* 0x4342b0 */
uint32_t AM_FASTCALL Net_ClearSendSequenceMark(int32_t player, uint32_t sequence)
{
    if (player != 0) {
        int mark_index = sequence % 0x78;
        int mark_offset = 0x420 + mark_index * 4;
        *(uint32_t *)((char *)player + mark_offset) = 0;
    }
    return 0;
}

/* 0x4342d0 */
uint32_t AM_FASTCALL Net_MarkSequenceResent(struct NetPlayerRecord *player, uint32_t sequence)
{
    if (player != NULL) {
        player->send_sequence_marks[sequence % 0x78] = 2;
        return sequence / 0x78;
    }
    return sequence;
}

/* 0x4342f0 */
uint32_t AM_FASTCALL Net_MarkSequenceReceived(uint32_t *player, uint32_t sequence)
{

    if (player == NULL) {
        return sequence;
    }

    uint32_t quotient = sequence / 120;
    uint32_t mark_index = sequence % 120;

    player[0x600 / 4 + mark_index] = 1;

    return quotient;
}

/* 0x434310 */
uint32_t AM_FASTCALL Net_ClearReceiveSequenceMark(struct NetPlayerRecord *player, uint32_t sequence)
{
    if (player != NULL) {
        player->receive_sequence_marks[sequence % 0x78] = 0;
        return sequence / 0x78;
    }
    return sequence;
}

/* 0x434330 */
uint32_t AM_FASTCALL Net_MarkSequenceRequested(struct NetPlayerRecord *player, uint32_t sequence)
{
    if (player != NULL) {
        player->receive_sequence_marks[sequence % 0x78] = 2;
        return sequence / 0x78;
    }
    return sequence;
}

/* 0x434350 */
uint32_t ObjUntyped::Net_QueueVehicleUpdate(void)
{
    void * vehicle = (void *)this;
    struct Vehicle *obj = (struct Vehicle *)vehicle;
    struct {
        uint16_t length;
        uint16_t message_code;
        uint32_t object_id;
        uint32_t position;
        uint16_t health;
        uint16_t requested_speed;
        uint16_t current_speed;
        uint8_t direction;
        uint8_t turret_angle;
    } msg;

    if (g_netConnection->direct_play != 0 &&
        (obj->previous_cell != obj->cell_index ||
         obj->previous_angle != (uint16_t)obj->direction ||
         obj->current_speed != obj->previous_speed ||
         obj->turret_angle != obj->previous_turret_angle)) {
        msg.length = 0x14;
        msg.message_code = 0;
        msg.object_id = obj->object_id;
        msg.position = obj->packed_point;
        msg.health = obj->hit_points;
        msg.requested_speed = obj->requested_speed;
        msg.current_speed = obj->current_speed;
        msg.direction = (uint8_t)obj->direction;
        msg.turret_angle = (uint8_t)obj->turret_angle;
        ((struct Message425330 *)((struct Message425330 *)&msg))->Net_AppendBatchMessage();
    }

    return 0;
}

/* 0x434400 */
uint32_t ObjUntyped::Net_QueueVehicleDeploy(void)
{
    void * object_id_ptr = (void *)this;
    struct NetConnection * obj = g_netConnection;
    if (obj->direct_play != 0) {
        struct Message425330 msg;
        msg.length = 0x10;
        msg.length = 0x11;
        msg.object_id = *(uint32_t *)object_id_ptr;
        ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    }
    return 0;
}

/* 0x434450 */
uint32_t AM_FASTCALL Net_QueueVehicleDamage(const uint32_t *object_id_ptr, uint32_t damage, uint32_t damage_type, const struct PositionPair *position)
{
    if (g_netConnection->direct_play != NULL) {
        struct ObjectMessagePointPayload msg;

        msg.header.length = 0x14;
        msg.header.message_code = 1;
        msg.header.object_id = *object_id_ptr;
        msg.override_point = 0;
        msg.position_x_word = position->position_x;
        msg.position_y = position->position_y;
        msg.speed_word = (uint16_t)damage;
        msg.sprite_angle = (uint8_t)damage_type;
        ((struct Message425330 *)(&msg.header))->Net_AppendBatchMessage();
    }
    return 0;
}

/* 0x4344c0 */
uint32_t ObjUntyped::Net_QueueVehicleFire(void)
{
    void * object_id_ptr = (void *)this;
    struct NetConnection * obj = g_netConnection;
    if (obj->direct_play != 0) {
        struct Message425330 msg;
        msg.length = 0x14;
        msg.object_id = *(uint32_t *)object_id_ptr;
        ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    }
    return 0;
}

/* 0x434500 */
void Vehicle::Net_QueueVehicleUnlink(void)
{
    struct Vehicle * vehicle = this;
    if (g_netConnection->direct_play != NULL) {
        struct {
            struct Message425330 header;
            unsigned char trailing_bytes[12];
        } message;

        message.header.length = 0x14;
        message.header.object_id = vehicle->object_id;
        message.header.message_code = 0x13;
        ((struct Message425330 *)(&message.header))->Net_AppendBatchMessage();
    }
}

/* 0x434540 */
uint32_t ObjUntyped::Net_DispatchVehicleMessage(void)
{
    int32_t message = (int32_t)this;
    const struct Message425330 *header = (const struct Message425330 *)(uintptr_t)message;
    uint32_t code = header->message_code;
    switch (code) {
        case 0:
            return ((struct ObjUntyped *)(message))->Net_ApplyVehicleUpdate();
        case 1:
            return ((struct ArmyItem *)((struct ArmyItem *)(uintptr_t)message))->Net_ApplyVehicleDamage();
        case 2:
            return ((struct ObjUntyped *)(message))->Net_ApplyVehicleFire();
        case 0x11:
            return ((struct ObjUntyped *)(message))->Net_ApplyVehicleDeploy();
        case 0x13:
            return ((struct ObjUntyped *)(message))->Net_ApplyVehicleUnlink();
        default:
            return code;
    }
}

/* 0x4345a0 */
uint32_t ObjUntyped::Net_ApplyVehicleDeploy(void)
{
    int32_t message = (int32_t)this;
    struct ObjectMessagePointPayload *payload = (struct ObjectMessagePointPayload *)(uintptr_t)message;
    struct ArmyItem *item = ((struct ObjUntyped *)(payload->header.object_id))->Army_GetItemById();

    if (item == NULL)
        return 0;
    return Vehicle_Deploy((struct Vehicle *)item, (int16_t *)&payload->override_point, (int16_t)payload->position_x_word);
}

/* 0x4345c0 */
uint32_t ObjUntyped::Net_ApplyVehicleUpdate(void)
{
    int32_t message_address = (int32_t)this;
    const struct ObjectMessagePointPayload *message = (const struct ObjectMessagePointPayload *)(uintptr_t)message_address;
    struct ArmyItem *item = ((struct ObjUntyped *)(message->header.object_id))->Army_GetItemById();
    struct Vehicle *unit;
    uint32_t move_tick;

    if (item == NULL)
        return 0;
    if (item->trooper_count == 2)
        return 2;

    if (item->trooper_count == 0) {
        Vehicle_DeployAndNotify((uint32_t)(uintptr_t)item,
                                (uint32_t)(uintptr_t)&message->override_point,
                                message->sprite_angle);
    }

    unit = (struct Vehicle *)item;
    unit->override_point = (uint32_t)message->override_point;
    unit->message_word = message->position_y;
    unit->override_speed = (int16_t)message->speed_word;
    unit->sprite_angle = message->sprite_angle;
    unit->secondary_sprite_angle = message->secondary_sprite_angle;
    move_tick = imp_GetTickCount();
    unit->sprites->move_stamp_ms = (int32_t)move_tick;
    return move_tick;
}

/* 0x434640 */
uint32_t ObjUntyped::Net_ApplyVehicleFire(void)
{
    int32_t message = (int32_t)this;
    struct ArmyItem *ecx = ((struct ObjUntyped *)(((const struct Message425330 *)(uintptr_t)message)->object_id))->Army_GetItemById();
    if (ecx != NULL) {
        return (uint32_t)((struct Vehicle *)(ecx))->FireWeapon();
    }
    return 0;
}

/* 0x434660 */
uint32_t ObjUntyped::Net_ApplyVehicleUnlink(void)
{
    int32_t message = (int32_t)this;
    struct ArmyItem *ecx = ((struct ObjUntyped *)(((const struct Message425330 *)(uintptr_t)message)->object_id))->Army_GetItemById();
    if (ecx != NULL) {
        return (uint32_t)((struct Vehicle *)(ecx))->Destroy();
    }
    return 0;
}

/* 0x434680 */
uint32_t ArmyItem::Net_ApplyVehicleDamage(void)
{
    struct ArmyItem * message = this;
    uint32_t object_id = (uint32_t)message->position;
    uint16_t impact_position[2];
    uint32_t army_occupied;
    struct ArmyItem *item;

    army_occupied = ((struct ObjUntyped *)((int32_t)(((object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1U)))->Army_IsLocallyControlled();
    if (army_occupied == 0)
        return army_occupied;

    item = ((struct ObjUntyped *)(object_id))->Army_GetItemById();
    if (item == NULL)
        return 0;

    impact_position[0] = message->damage_position_x;
    impact_position[1] = message->damage_position_y;
    return (uint32_t)Vehicle_ApplyDamage(item, (int32_t)message->damage,
                               (int32_t)message->damage_type,
                               (uint32_t)(uintptr_t)impact_position,
                               message->direction_storage);
}

/* 0x4346e0 */
uint32_t AM_FASTCALL NetMessage_DispatchOnTypeBits(struct ObjectMessage *message, int32_t sender_slot, uint32_t army_dispatch_argument)
{
    int32_t session_army;
    uint32_t slot;
    uint32_t object_type;
    uint32_t dispatch_result;
    uint16_t code;

    NetPacketQueue_Nop5();
    if (((struct ObjUntyped *)(message->object_id))->Army_IsObjectOwnerActive() == 0)
        return 0;

    if (message->object_id != 0) {
        session_army = (int32_t)OBJID_ARMY_PLUS1(message->object_id) - 1;
        slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(session_army);
        if (session_army >= 0 && session_army <= 3)
            message->object_id ^= (((slot + 1) << OBJID_ARMY_SHIFT) ^ message->object_id) & OBJID_ARMY_BITS;
    }

    object_type = (message->object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    switch (object_type) {
    case OBJ_TYPE_UNIT:
        return ((struct ObjectMessage *)(message))->Net_DispatchArmyItemMessage(army_dispatch_argument);
    case OBJ_TYPE_VEHICLE:
        return ((struct ObjUntyped *)((int32_t)(intptr_t)message))->Net_DispatchVehicleMessage();
    case OBJ_TYPE_4:
        return ((struct ObjectMessage *)(message))->Net_DispatchSoundMessage();
    case OBJ_TYPE_TROOPER:
        return ((struct ObjectMessage *)(message))->Net_DispatchTrooperMessage();
    case OBJ_TYPE_SARGE:
        return ((struct ObjectMessage *)(message))->Net_DispatchArmyObjectMessage();
    case OBJ_TYPE_7:
        return ((struct ObjUntyped *)((int32_t)(intptr_t)message))->NetMessage_FindRecordAndDispatch();
    case OBJ_TYPE_8:
    case OBJ_TYPE_9:
        return ((struct ObjectMessage *)(message))->Net_DispatchMapObjectMessage();
    case OBJ_TYPE_10:
        return ((struct ObjectMessage *)(message))->Net_ApplyDamageMessage();
    }

    code = (uint16_t)message->message_code;
    dispatch_result = ((object_type - 2) & 0xffff0000) | code;
    switch (code) {
    case 4:
        g_game->army_slot_index = sender_slot;
        g_winnerOutcomeCode = 2;
        return dispatch_result;
    case 5:
        if (g_game->boot_camp_active != 0) {
            g_game->army_slot_index = sender_slot != 0 ? sender_slot : 1;
            g_winnerOutcomeCode = 2;
        } else {
            g_game->army_slot_index = sender_slot;
            g_winnerOutcomeCode = 1;
        }
        return (uint32_t)(uintptr_t)g_game;
    case 0x1b:
        return ((struct NetConnection *)((int32_t)(intptr_t)message))->Net_DispatchReceivedEvent();
    }
    return dispatch_result;
}

/* 0x434870 */
uint32_t NetPacketQueue_Nop3(void)
{
    return 0;
}

/* 0x434880 */
uint32_t NetPacketQueue_Nop4(void)
{
    return 0;
}

/* 0x434890 */
uint32_t NetPacketQueue_Nop5(void)
{
    return 0;
}
