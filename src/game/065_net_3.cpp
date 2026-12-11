#include <windows.h>
#include <math.h>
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

#include "hybrid/065_net_3.h"

/* 0x432740 */
uint32_t fn_432740(void)
{
    AM_TRACE(0x432740);
    return 0;
}

/* 0x432750 */
uint32_t ObjUntyped::Net_CreateMutex(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x432750);
    uint32_t *esi = (uint32_t *)arg_1;
    esi[1] = 0;
    esi[2] = 0;
    esi[3] = 0;
    void *eax = imp_CreateMutexA(NULL, 0, NULL);
    esi[0] = (uint32_t)eax;
    uint32_t ecx = (eax != NULL);
    return ecx;
}

/* 0x432790 */
int32_t NetQueue::NetQueue_GetCount_432790(void)
{
    struct NetQueue * self = this;
    AM_TRACE(0x432790);
    return self->count;
}

/* 0x4327a0 */
uint32_t AM_FASTCALL Net_QueueAppend_4327a0(struct NetQueue *queue, struct NetQueueNode *node)
{
    AM_TRACE(0x4327a0);

    imp_WaitForSingleObject(queue->mutex, INFINITE);
    node->next = 0;
    node->prev = queue->tail;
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
uint32_t NetQueue::Obj_GetField4Field14OrZero_4327e0(void)
{
    struct NetQueue * queue = this;
    AM_TRACE(0x4327e0);
    struct NetQueueNode *head = queue->head;
    return head == NULL ? 0 : (uint32_t)head->priority;
}

/* 0x4327f0 */
struct NetQueueNode * NetQueue::Net_Queue_PopHead(void)
{
    struct NetQueue * queue = this;
    struct NetQueueNode *head;

    AM_TRACE(0x4327f0);

    imp_WaitForSingleObject(queue->mutex, INFINITE);

    head = queue->head;
    if (head != NULL) {
        struct NetQueueNode *next = head->next;
        queue->head = next;
        if (next == NULL) {
            queue->tail = NULL;
        } else {
            next->prev = NULL;
        }
        queue->count--;
    }

    imp_ReleaseMutex(queue->mutex);
    return head;
}

/* 0x432830 */
struct NetQueueNode * AM_FASTCALL Net_LockedList_InsertSorted(struct NetQueue *queue, struct NetQueueNode *node)
{
    struct NetQueueNode *prev;
    struct NetQueueNode *cur;
    uint32_t prio;

    AM_TRACE(0x432830);
    imp_WaitForSingleObject(queue->mutex, INFINITE);

    prio = (uint32_t)node->priority;
    if (queue->head == NULL) {
        queue->head = node;
        queue->tail = node;
        node->prev = NULL;
        node->next = NULL;
    } else if ((uint32_t)queue->head->priority > prio) {
        struct NetQueueNode *old = queue->head;
        node->prev = NULL;
        node->next = old;
        queue->head = node;
        old->prev = node;
    } else {
        prev = queue->head;
        for (;;) {
            cur = prev->next;
            if (cur == NULL) {
                prev->next = node;
                node->prev = prev;
                node->next = NULL;
                queue->tail = node;
                break;
            }
            if ((uint32_t)cur->priority > prio) {
                if (cur->prev != NULL) {
                    cur->prev->next = node;
                    node->prev = cur->prev;
                } else {
                    queue->head = node;
                    node->prev = NULL;
                }
                node->next = cur;
                cur->prev = node;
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
uint32_t ObjUntyped::Net_MoveAllToQueue6101d0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4328e0);
    uint32_t esi;
    int32_t eax;
    uint32_t edx;
    void *ecx;

    esi = arg_1;
    eax = (int32_t)((struct NetQueue *)((struct NetQueue *)(void *)esi))->Net_Queue_PopHead();
    while (eax != 0) {
        edx = (uint32_t)eax;
        ecx = a_6101d0;
        Net_QueueAppend_4327a0((struct NetQueue *)(ecx), (struct NetQueueNode *)((void *)edx));
        eax = (int32_t)((struct NetQueue *)((struct NetQueue *)(void *)esi))->Net_Queue_PopHead();
    }
    return 0;
}

/* 0x432910 */
int32_t AM_FASTCALL Net_SetOrClearNodeFlagsById(void *arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x432910);
    struct NetConnection * mutex_obj;
    mutex_obj = (struct NetConnection *)arg_1;
    int32_t ebx;
    ebx = arg_2;
    int32_t ebp;
    ebp = 0;
    struct NetConnection *cur_node;

    imp_WaitForSingleObject((void *)(mutex_obj->field_0x000), 0xffffffff);

    cur_node = (struct NetConnection *)(mutex_obj->field_0x004);
    if (cur_node == 0) {
        goto	label_43297b;
    }

    while (1) {
        if (cur_node->field_0x014 == ebx) {
            break;
        }
        cur_node = (struct NetConnection *)(cur_node->field_0x004);
        if (cur_node == 0) {
            goto	label_432978;
        }
    }

    if (arg_1 == 0) {
        goto	label_432978;
    }

    cur_node->field_0x018 |= (uint32_t)arg_3;
    goto	label_432978;

label_43297b:
    ebp = (int32_t)cur_node;

label_432978:
    imp_ReleaseMutex((void *)(mutex_obj->field_0x000));
    return ebp;
}

/* 0x432990 */
uint32_t AM_FASTCALL Net_Queue_CopyNodeDataById(void *arg_1, int32_t arg_2, void *arg_3)
{
    AM_TRACE(0x432990);
    struct NetConnection **mutex_handle = (struct NetConnection **)arg_1;
    int32_t search_key = arg_2;
    void *dest = arg_3;

    imp_WaitForSingleObject(*mutex_handle, 0xffffffff);

    struct NetConnection *found = NULL;
    struct NetConnection *node = (struct NetConnection *)(*mutex_handle)->field_0x018;
    while (node != NULL) {
        if (node->field_0x014 == search_key) {
            found = node;
            break;
        }
        node = (struct NetConnection *)(node->field_0x018);
    }

    if (found != NULL) {
        uint32_t size = found->field_0x024;
        void *src = (void *)(found->field_0x020);

        uint32_t dwords = size >> 2;
        uint32_t remainder = size & 3;

        char *d = (char *)dest;
        char *s = (char *)src;

        while (dwords--) {
            *(int32_t *)d = *(int32_t *)s;
            d += 4;
            s += 4;
        }

        while (remainder--) {
            *d++ = *s++;
        }
    }

    imp_ReleaseMutex(*mutex_handle);

    uint32_t result = (uint32_t)(found != NULL ? dest : 0);
    return result;
}

/* 0x432a00 */
uint32_t AM_FASTCALL NodeList_TakeNodeMatchingMask67b480(void *arg_1, void *arg_2)
{
    AM_TRACE(0x432a00);
    struct NetQueue *queue = (struct NetQueue *)(arg_1);
    uint32_t matched = 0;

    imp_WaitForSingleObject(queue->mutex, INFINITE);
    struct NetQueueNode *node = queue->head;
    if (node != NULL) {
        uint32_t mask = g_67b480;
        for (; node != NULL; node = node->next) {
            uint32_t flags = node->mask;
            matched = flags & mask;
            if (matched != 0) {
                node->mask = flags & ~mask;

                uint32_t size = node->packet_size;
                const uint8_t *src = (const unsigned char *)(node->copy_destination);
                uint8_t *dst = (unsigned char *)(arg_2);
                for (uint32_t words = size >> 2; words != 0; --words) {
                    uint32_t word;
                    memcpy(&word, src, sizeof(word));
                    memcpy(dst, &word, sizeof(word));
                    src += sizeof(word);
                    dst += sizeof(word);
                }
                for (uint32_t bytes = size & 3; bytes != 0; --bytes) {
                    *dst++ = *src++;
                }
                break;
            }
        }
    }
    imp_ReleaseMutex(queue->mutex);
    return matched;
}

/* 0x432a80 */
uint32_t NetQueue::MutexList_Walk_432a80(void)
{
    struct NetQueue * queue = this;
    struct NetQueueNode *node;

    AM_TRACE(0x432a80);
    imp_WaitForSingleObject(queue->mutex, 0xffffffff);

    node = queue->head;
    while (node != NULL)
        node = node->next;

    return imp_ReleaseMutex(queue->mutex);
}

/* 0x432ab0 */
void AM_FASTCALL MutexList_RemoveNode(struct NetQueue *arg_1, struct NetQueueNode *arg_2)
{
    AM_TRACE(0x432ab0);

    imp_WaitForSingleObject(arg_1->mutex, 0xffffffff);

    struct NetQueueNode *eax = arg_2->prev;
    struct NetQueueNode *edi = arg_2->next;

    if (eax == NULL) {
        if (edi == NULL) {
            arg_1->head = edi;
            arg_1->tail = NULL;
            arg_1->count--;
            imp_ReleaseMutex(arg_1->mutex);
        } else {
            edi->prev = NULL;
            arg_1->count--;
            imp_ReleaseMutex(arg_1->mutex);
        }
    } else {
        if (edi == NULL) {
            eax->next = NULL;
            arg_1->count--;
            arg_1->tail = eax;
            imp_ReleaseMutex(arg_1->mutex);
        } else {
            eax->next = edi;
            edi->prev = eax;
            arg_1->count--;
            imp_ReleaseMutex(arg_1->mutex);
        }
    }
}

/* 0x432b40 */
uint32_t thunk_GetTickCount_432b40(void)
{
    AM_TRACE(0x432b40);
    return imp_GetTickCount();
}

/* 0x432b50 */
int32_t GetTickCount_Add_432b50(void)
{
    AM_TRACE(0x432b50);
    uint32_t tick = thunk_GetTickCount_432b40();
    return (int32_t)(tick + g_67b47c);
}

/* 0x432b60 */
static void ack_node(struct NetPlayerRecord *p, struct NetQueueNode *n, uint32_t now)
{
    uint32_t d = now - n->tick;
    p->acked_packet_count++;
    if (p->round_trip_min_ms == 0 || d < p->round_trip_min_ms) {
        p->round_trip_min_ms = d;
    }
    if (d > 0x2710) {
        d = 0x2710;
    }
    if (d > p->round_trip_max_ms) {
        p->round_trip_max_ms = d;
    }
    p->round_trip_sum_ms += d;
    Samples32_Push((struct NetPlayerRecord *)((int32_t)(uintptr_t)p), d);
    if ((g_6771c4 & n->mask) == 0) {
        MutexList_RemoveNode(&g_6101c0_queue, n);
        Net_QueueAppend_4327a0(&g_6101d0_queue, n);
    }
}

/* 0x432b60 */
int32_t ObjUntyped::Net_ReceiveMsg_432b60(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x432b60);
    struct NetReceivedPacket * self;
    self = (struct NetReceivedPacket *)(uintptr_t)arg_1;
    struct NetMessage *msg;
    struct NetPlayerRecord *peer, *local;
    uint32_t user, now, i, seq;

    if (self->player_id == 0) {
        return (int32_t)((struct ObjUntyped *)(arg_1))->Obj_SetGlobalFlagIfMatch_4337d0();
    }
    msg = self->msg;
    if (msg->type == 16) {
        peer = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(self->player_id))->Net_FindEntryInTable674268ByFirstDword();
        local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_obj_4b4188->created_player_id))->Net_FindEntryInTable674268ByFirstDword();
        if (peer == 0 || local == 0) {
            return (int32_t)(uintptr_t)local;
        }
        user = ((struct ObjUntyped *)(self->player_id))->Net_LookupEntryValueByFirstDword();
        now = imp_GetTickCount();
        if (msg->ack_sequence > peer->last_acked_send_seq && msg->ack_sequence < (uint32_t)local->next_send_seq) {
            for (i = peer->last_acked_send_seq + 1; i <= msg->ack_sequence; i++) {
                struct NetQueueNode * n;
                n = (struct NetQueueNode *)(uintptr_t)Net_SetOrClearNodeFlagsById(&g_6101c0_queue, i, 0, user);
                if (n != 0) {
                    ClearDwordAt0x420IndexedMod0x78_4342b0((int32_t)(uintptr_t)peer, i);
                    ack_node(peer, n, now);
                }
            }
            peer->last_acked_send_seq = msg->ack_sequence;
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
        uint32_t mask;
        peer = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(self->player_id))->Net_FindEntryInTable674268ByFirstDword();
        local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_obj_4b4188->created_player_id))->Net_FindEntryInTable674268ByFirstDword();
        if (peer == 0 || local == 0) {
            return (int32_t)(uintptr_t)local;
        }
        mask = peer->queue_node_mask;
        i = msg->sequence;
        if (i > msg->checksum) {
            goto	finish;
        }
        do {
            struct NetMessage * s;
            s = (struct NetMessage *)(uintptr_t)Net_Queue_CopyNodeDataById(&g_6101c0_queue, i, (void *)&g_506b80);
            if (s != 0) {
                if ((int32_t)cnt >= 2) {
                    Net_SetOrClearNodeFlagsById(&g_6101c0_queue, i, 1, mask);
                } else {
                    s->checksum = 0;
                    s->ack_sequence = peer->last_in_order_seq;
                    s->checksum = ((struct ObjUntyped *)(s))->Buf_XorChecksumDwords();
                    ((struct NetConnection *)(g_obj_4b4188))->Net_SendTracked(self->player_id, 0, (uint32_t)(uintptr_t)s, s->size);
                    Obj_SetField420IndexedMod78To2_4342d0((struct NetPlayerRecord *)((int32_t)(uintptr_t)peer), i);
                    peer->resend_count++;
                    cnt++;
                    Net_SetOrClearNodeFlagsById(&g_6101c0_queue, i, 0, mask);
                }
            }
            i++;
        } while (i <= self->msg->checksum);
        goto	finish;
    }
    }
    if (msg->type == 11) {
        uint32_t b;
        user = ((struct ObjUntyped *)(self->player_id))->Net_LookupEntryValueByFirstDword();
        peer = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(self->player_id))->Net_FindEntryInTable674268ByFirstDword();
        if (peer == 0) {
            return 1;
        }
        local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_obj_4b4188->created_player_id))->Net_FindEntryInTable674268ByFirstDword();
        if (local == 0) {
            return 1;
        }
        if (((struct ObjUntyped *)(msg))->Buf_XorChecksumDwords() != 0) {
            peer->bad_checksum_count++;
            return 1;
        }
        b = peer->last_in_order_seq + 1;
        if (local->next_send_seq == 1 && b == 1) {
            if (g_obj_4b4188->is_host == 0) {
                peer->last_in_order_seq = msg->sequence;
                local->session_started = b;
                local->tick = imp_GetTickCount();
                local->session_start_ms = imp_GetTickCount() - (local->field_0x068 >> 1);
            }
        } else if (peer->last_in_order_seq == 0) {
            peer->last_in_order_seq = msg->sequence;
        }
        peer->received_packet_count++;
        peer->size += msg->size;
        now = imp_GetTickCount();
        peer->last_receive_ms = now;
        if (b < 10 && msg->sequence > b && msg->sequence - b > 0x32) {
            goto	finish;
        }
        if (msg->ack_sequence > peer->last_acked_send_seq && msg->ack_sequence < (uint32_t)local->next_send_seq) {
            if (msg->sequence == 1) {
                ((struct NetQueue *)(&g_6101c0_queue))->MutexList_Walk_432a80();
            }
            for (i = peer->last_acked_send_seq + 1; i <= msg->ack_sequence; i++) {
                struct NetQueueNode * n;
                n = (struct NetQueueNode *)(uintptr_t)Net_SetOrClearNodeFlagsById(&g_6101c0_queue, i, 0, user);
                if (n != 0) {
                    ClearDwordAt0x420IndexedMod0x78_4342b0((int32_t)(uintptr_t)peer, i);
                    ack_node(peer, n, now);
                }
            }
        }
        peer->last_acked_send_seq = msg->ack_sequence;
        if (msg->sequence > peer->highest_seq_seen) {
            peer->highest_seq_seen = msg->sequence;
        }
        seq = peer->last_in_order_seq + 1;
        if (msg->sequence < seq) {
            peer->duplicate_packet_count++;
            goto	finish;
        }
        if (msg->sequence > seq) {
            uint32_t hi;
            uint32_t j;
            uint32_t any;
            any = 0;
            self->queued_sequence = msg->sequence;
            Net_LockedList_InsertSorted(&peer->out_of_order_queue, (struct NetQueueNode *)(self));
            hi = msg->sequence - 1;
            if (peer->out_of_order_queue.head != 0) {
                hi = ((struct NetQueue *)((int32_t)(uintptr_t)&peer->out_of_order_queue))->Obj_GetField4Field14OrZero_4327e0() - 1;
            }
            g_507798 = seq;
            g_50779c = hi;
            if (hi < seq) {
                hi = seq;
            }
            if (hi - seq > 0x32) {
                g_50779c = seq + 10;
            }
            for (j = seq; j <= hi; j++) {
                if (Net_AllowIdAfterInterval((int32_t)(uintptr_t)peer, j) != 0) {
                    any = 1;
                }
            }
            if (any == 0) {
                return 1;
            }
            peer->missing_seq_total += hi - seq + 1;
            Net_SendPacket_4334a0(&g_replyPacketId, self->player_id, 0);
            for (j = seq; j <= hi; j++) {
                SetDwordAt0x600IndexedMod0x78To2_434330((struct NetPlayerRecord *)((int32_t)(uintptr_t)peer), j);
            }
            return 1;
        }
        Net_QueueAppend_4327a0((struct NetQueue *)a_6771b0, (struct NetQueueNode *)self);
        if (seq == 1) {
            peer->arrival_gap_min_ms = 0x2710;
            peer->arrival_gap_sum_ms = 0;
            peer->arrival_gap_max_ms = 0;
            peer->last_in_order_arrival_ms = now;
        } else {
            uint32_t prev, d;
            if (peer->last_in_order_arrival_ms == 0) {
                peer->last_in_order_arrival_ms = now;
            }
            prev = peer->last_in_order_arrival_ms;
            d = (now < prev) ? prev : now - prev;
            peer->last_in_order_arrival_ms = now;
            if (d < peer->arrival_gap_min_ms) {
                peer->arrival_gap_min_ms = d;
            }
            if (d > peer->arrival_gap_max_ms) {
                peer->arrival_gap_max_ms = d;
            }
            peer->arrival_gap_sum_ms += d;
        }
        Net_SetOneAndReturnQuotient_4342f0((unsigned int *)((int32_t)(uintptr_t)peer), msg->sequence);
        Net_RemoveRecordByKey((int32_t)(uintptr_t)peer, seq);
        peer->last_in_order_seq = seq;
        seq++;
        if (((struct NetQueue *)((int32_t)(uintptr_t)&peer->out_of_order_queue))->Obj_GetField4Field14OrZero_4327e0() != seq) {
            return 1;
        }
        do {
            struct NetQueueNode * x;
            x = ((struct NetQueue *)(&peer->out_of_order_queue))->Net_Queue_PopHead();
            if (x != 0) {
                Net_QueueAppend_4327a0((struct NetQueue *)a_6771b0, (struct NetQueueNode *)(uintptr_t)x);
            }
            Net_RemoveRecordByKey((int32_t)(uintptr_t)peer, seq);
            peer->last_in_order_seq = seq;
            seq++;
        } while (((struct NetQueue *)((int32_t)(uintptr_t)&peer->out_of_order_queue))->Obj_GetField4Field14OrZero_4327e0() == seq);
        return 1;
    }
    return 0;
finish:
    Net_QueueAppend_4327a0(&g_6101d0_queue, (struct NetQueueNode *)self);
    return 1;
}

/* 0x433140 */
uint32_t fn_433140(void)
{
    AM_TRACE(0x433140);
    uint32_t ustk_c;
    void *austk_8;
    void *austk_4;

    austk_8 = &ustk_c;
    austk_4 = &ustk_c;
    ustk_c = 0;
    ((struct NetConnection *)(g_obj_4b4188))->Net_ReceiveTracked(austk_4, (unsigned int)(austk_8), 1, 0, &ustk_c);
    return ustk_c;
}

/* 0x433180 */
uint32_t Net_ReceiveThread(void)
{
    AM_TRACE(0x433180);

    BOOL (WINAPI *post_message)(HWND, UINT, WPARAM, LPARAM) = imp_PostMessageA;
    DWORD (WINAPI *wait_for_events)(DWORD, const HANDLE *, BOOL, DWORD) = imp_WaitForMultipleObjects;
    struct NetQueueNode *node = NULL;
    uint32_t discard_size = 0x400;
    uint32_t discard_to;
    uint32_t discard_from;

    while (wait_for_events(g_netReceiveEventCount, (const HANDLE *)a_6101e0, FALSE, INFINITE) != WAIT_OBJECT_0) {
        BOOL received = FALSE;

        for (;;) {
            if (node == NULL) {
                node = ((struct NetQueue *)(&g_6101d0_queue))->Net_Queue_PopHead();
                if (node == NULL) {
                    node = ((struct NetQueue *)(&g_6101d0_queue))->Net_Queue_PopHead();
                }
                if (node == NULL) {
                    ((struct NetConnection *)(g_obj_4b4188))->Net_ReceiveTracked(&discard_from, (uint32_t)(uintptr_t)&discard_to, 1, a_67b078, &discard_size);
                    post_message((HWND)(uintptr_t)g_mainFrameWnd, 0x46b, 1, 0);
                    break;
                }
            }

            void *data = node->copy_destination;
            node->packet_size = 0x400;
            int32_t result = ((struct NetConnection *)(g_obj_4b4188))->Net_ReceiveTracked(&node->local_player_id, (uint32_t)(uintptr_t)&node->dest_id, 1, data, &node->packet_size);
            if ((uint32_t)result == 0x8877001eU) {
                ((struct ObjUntyped *)(0x47))->LoadAndFormatString();
                continue;
            }
            if (result != 0) {
                break;
            }

            if (((struct ObjUntyped *)((int32_t)(intptr_t)node))->Net_ReceiveMsg_432b60() == 0) {
                Net_QueueAppend_4327a0((struct NetQueue *)a_6771b0, node);
            }
            received = TRUE;
            node = NULL;
        }

        if (received) {
            post_message((HWND)(uintptr_t)g_mainFrameWnd, 0x464, 0, 0);
        }
    }

    imp_WaitForSingleObject((HANDLE)(uintptr_t)g_netReceiveEvent, INFINITE);
    return 0;
}

/* 0x4332b0 */
uint32_t Net_StopReceiveThread(void)
{
    AM_TRACE(0x4332b0);
    DWORD code;
    uint32_t h;

    ((struct ObjUntyped *)(&g_6101d0_queue))->Handle_Close();
    ((struct ObjUntyped *)(a_6771b0))->Handle_Close();
    ((struct ObjUntyped *)(&g_6101c0_queue))->Handle_Close();
    ((struct ObjUntyped *)(a_67b068))->Handle_Close();
    imp_SetEvent((HANDLE)g_netReceiveEvent);
    if (g_netReceiveThread != 0) {
        while (imp_GetExitCodeThread((HANDLE)g_netReceiveThread, &code) == 0) {
        }
        imp_CloseHandle((HANDLE)g_netReceiveThread);
    }
    if (g_netReceiveEvent != 0) {
        imp_CloseHandle((HANDLE)g_netReceiveEvent);
    }
    h = g_6101e4;
    g_netReceiveEvent = 0;
    if (h != 0) {
        imp_CloseHandle((HANDLE)h);
    }
    g_6101e4 = 0;
    return h;
}

/* 0x433360 */
uint32_t ObjUntyped::Handle_Close(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x433360);
    uint32_t * esi = (unsigned int *)(arg_1);
    uint32_t eax = esi[0];
    esi[1] = 0;
    esi[2] = 0;
    if (eax != 0) {
        imp_CloseHandle((void *)(eax));
    }
    esi[0] = 0;
    return 0;
}

/* 0x433390 */
uint32_t Net_StartReceiveThread(void)
{
    AM_TRACE(0x433390);
    uint32_t eax;

    eax = ((struct ObjUntyped *)(a_6101d0))->Net_CreateMutex();
    if (eax == 0) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(a_6771b0))->Net_CreateMutex();
    if (eax == 0) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(a_6101c0))->Net_CreateMutex();
    if (eax == 0) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(a_67b068))->Net_CreateMutex();
    if (eax == 0) {
        return 0;
    }

    lib_srand(0);

    uint8_t *node = (uint8_t *)a_677200;
    uint32_t *buf = (uint32_t *)a_610260;
    do {
        *(uint32_t *)(node - 0x10) = 0x400;
        *(uint32_t **)node = buf;
        for (int i = 0; i < 0x100; i++)
            *buf++ = (uint32_t)lib_rand();
        Net_QueueAppend_4327a0((struct NetQueue *)(a_6101d0), (struct NetQueueNode *)(node - 0x20));
        node += 0x28;
    } while ((uintptr_t)buf < (uintptr_t)a_674260);

    void *hEvent1 = imp_CreateEventA(NULL, 0, 0, NULL);
    g_netReceiveEvent = (uint32_t)hEvent1;
    void *hEvent2 = imp_CreateEventA(NULL, 0, 0, NULL);
    g_6101e4 = (uint32_t)hEvent2;
    g_6771ac = (uint32_t)hEvent2;
    g_netReceiveEventCount = 2;

    for (uint32_t i = 0; i < 6; i++)
        ((struct ObjUntyped *)(i))->Net_ResetTable674268Entry();

    void *hThread = imp_CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Net_ReceiveThread, NULL, 0,
                                     (unsigned long *)a_67b478);
    g_netReceiveThread = (uint32_t)hThread;
    return imp_SetThreadPriority(hThread, 1) ? 1 : 0;
}

/* 0x4334a0 */
int32_t AM_FASTCALL Net_SendPacket_4334a0(void *packet_data, int32_t destination, uint32_t flags)
{
    AM_TRACE(0x4334a0);
    struct NetPacketHeader *packet = (struct NetPacketHeader *)(packet_data);
    struct NetPlayerRecord *recipient = NULL;

    if (!g_obj_4b4188->net_session_active || destination == -1)
        return E_FAIL;
    if (g_obj_4b4188->send_blocked)
        return (int32_t)0x887700aaU;

    if (packet->packet_type == 11) {
        uint32_t mask = ((struct ObjUntyped *)((uint32_t)destination))->Net_LookupEntryValueByFirstDword();
        if (!Net_SetOrClearNodeFlagsById(&g_6101c0_queue, (int32_t)packet->resend_lookup_key, 1, mask)) {
            struct NetQueueNode *node = (struct NetQueueNode *)(uintptr_t)((struct NetQueue *)(&g_6101d0_queue))->Net_Queue_PopHead();
            if (node == NULL) {
                FormatStringAndSetState3Once_434260();
                return E_OUTOFMEMORY;
            }
            node->mask = mask;
            node->priority = (int32_t)packet->resend_lookup_key;
            node->tick = imp_GetTickCount();
            if (packet->byte_length > node->capacity)
                return (int32_t)0x887700e6U;
            memcpy(node->copy_destination, packet, packet->byte_length);
            node->packet_size = packet->byte_length;
            Net_QueueAppend_4327a0(&g_6101c0_queue, node);
        }

        recipient = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(destination))->Net_FindEntryInTable674268ByFirstDword();
        if (recipient != NULL) {
            uint32_t sequence = recipient->last_in_order_seq;
            packet->checksum = 0;
            packet->sequence = sequence;
            uint32_t checksum = ((struct ObjUntyped *)(packet))->Buf_XorChecksumDwords();
            sequence = packet->sequence;
            packet->checksum = checksum;
            recipient->last_ack_sent = sequence;
            uint32_t tick = imp_GetTickCount();
            recipient->last_send_tick = tick;
            ++recipient->send_count;
            recipient->packet_size += packet->byte_length;
            if (!recipient->last_acked_send_seq && packet->resend_lookup_key > 1)
                recipient->last_acked_send_seq = (int32_t)(packet->resend_lookup_key - 1);
            if (destination != 0)
                SetDwordAt0x420IndexedMod0x78To1_434290((int *)((int32_t)(uintptr_t)recipient), packet->resend_lookup_key);
        }
    }

    struct NetPlayerRecord *local =
        (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_obj_4b4188->created_player_id))->Net_FindEntryInTable674268ByFirstDword();
    int32_t roll = GetRandomInRange_432450(0, 100);
    g_67b490 = (uint32_t)roll;
    if (local != NULL) {
        int32_t threshold = local->drop_threshold;
        if (threshold != 0 && !(flags & 1)) {
            if (local->drop_rule == 0) {
                if (roll <= threshold)
                    return 0;
            } else if (recipient != NULL &&
                       (int32_t)(recipient->send_count % 100) >
                           (int32_t)(100U - (uint32_t)threshold)) {
                return 0;
            }
        }
        if (local->delay_argument != 0) {
            uint32_t due = Random_DiscardDraws100MinusEdx_434000(local->delay_argument, local->field_0x0b4);
            due += imp_GetTickCount();
            struct NetQueueNode *node = (struct NetQueueNode *)(uintptr_t)((struct NetQueue *)(&g_6101d0_queue))->Net_Queue_PopHead();
            if (node != NULL) {
                node->priority = (int32_t)due;
                node->mask = flags;
                node->tick = imp_GetTickCount();
                node->dest_id = (uint32_t)destination;
                uint32_t capacity = node->capacity;
                node->local_player_id = (uint32_t)g_obj_4b4188->created_player_id;
                if (packet->byte_length > capacity)
                    return (int32_t)0x887700e6U;
                memcpy(node->copy_destination, packet, packet->byte_length);
                node->packet_size = packet->byte_length;
                Net_LockedList_InsertSorted((struct NetQueue *)(a_67b068), node);
                return 0;
            }
        }
    }

    int32_t status = (int32_t)((struct NetConnection *)(g_obj_4b4188))->Net_SendTracked((uint32_t)destination, flags, (uint32_t)(uintptr_t)packet, packet->byte_length);
    if (status >= 0 || status == E_FAIL || status == E_INVALIDARG ||
        status == (int32_t)0x88770096U)
        return status;
    switch ((uint32_t)status) {
    case 0x8877010eU:
        ((struct ObjUntyped *)(0x41))->LoadAndFormatString();
        break;
    case 0x88770082U:
        ((struct ObjUntyped *)(0x42))->LoadAndFormatString();
        break;
    case 0x887700e6U:
        ((struct ObjUntyped *)(0x45))->LoadAndFormatString();
        break;
    }
    g_67b060 = 1;
    wrap_PostMessageA_4338e0();
    return status;
}

/* 0x4337d0 */
uint32_t ObjUntyped::Obj_SetGlobalFlagIfMatch_4337d0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4337d0);
    struct NetReceivedPacket *self = (struct NetReceivedPacket *)(uintptr_t)arg_1;

    if (self->msg->type == 0x31) {
        g_obj_4b4188->send_blocked = 1;
    }
    return 0;
}

/* 0x4337f0 */
uint32_t Net_ProcessQueue(void)
{
    struct NetQueueNode *node;
    uint32_t result = (uint32_t)(uintptr_t)g_obj_4b4188;

    AM_TRACE(0x4337f0);
    if (g_obj_4b4188->net_session_active == 0)
        return result;

    node = ((struct NetQueue *)(a_6771b0))->Net_Queue_PopHead();
    result = (uint32_t)(uintptr_t)node;
    while (node != NULL) {
        if (node->local_player_id != 0) {
            ((struct ObjUntyped *)(node->copy_destination))->Net_DispatchQueuedMessage(node->local_player_id, node->dest_id);
        } else {
            ((struct ObjUntyped *)(node->copy_destination))->Net_HandleSystemMessageByType(0, node->dest_id);
        }
        Net_QueueAppend_4327a0(&g_6101d0_queue, node);
        node = ((struct NetQueue *)(a_6771b0))->Net_Queue_PopHead();
        result = (uint32_t)(uintptr_t)node;
    }
    return result;
}

/* 0x433860 */
uint32_t ObjUntyped::Buf_XorChecksumDwords(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x433860);
    uint32_t result = 0;
    uint32_t *p = (uint32_t *)arg_1;
    uint32_t count = p[1] >> 2;

    if (count > 0) {
        uint32_t esi = p[0];
        p++;
        while (1) {
            result ^= esi;
            esi = p[0];
            p++;
            count--;
            if (count == 0) break;
        }
    }

    return result;
}

/* 0x433880 */
uint32_t ObjUntyped::LoadAndFormatString(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x433880);
    char loc_120[32];
    char loc_100[256];

    imp_LoadStringA((HINSTANCE)g_moduleInstance, arg_1, loc_100, 0x100);
    imp_LoadStringA((HINSTANCE)g_moduleInstance, 0x1c, loc_120, 0x20);
    ShowError((const char *)s_4b4704, loc_120, loc_100);
    return 0;
}

/* 0x4338e0 */
uint32_t wrap_PostMessageA_4338e0(void)
{
    AM_TRACE(0x4338e0);
    g_67b060 = 1;
    imp_PostMessageA((void *)(g_mainFrameWnd), 0x10, 0, 0);
    return 0;
}

/* 0x433900 */
uint32_t ObjUntyped::Net_ResetTable674268Entry(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x433900);
    int32_t offset = (arg_1 * 64 - arg_1) * 32;
    uint32_t shift_val = 1;
    shift_val <<= (arg_1 & 0x1f);

    *(uint32_t *)(a_674268 + offset) = 0;
    *(uint32_t *)(a_67426c + offset) = 0;
    *(uint32_t *)(a_674270 + offset) = 0;
    *(uint32_t *)(a_674274 + offset) = 0;
    *(uint32_t *)(a_674278 + offset) = 0;
    *(uint32_t *)(a_67427c + offset) = shift_val;
    *(uint32_t *)(a_674284 + offset) = 0;
    *(uint32_t *)(a_674288 + offset) = 0;
    *(uint32_t *)(a_674290 + offset) = 0;
    *(uint32_t *)(a_674298 + offset) = 0;
    *(uint32_t *)(a_67429c + offset) = 0;
    *(uint32_t *)(a_6742f4 + offset) = 0;
    *(uint32_t *)(a_6742a0 + offset) = 0;
    *(uint32_t *)(a_6742a8 + offset) = 0;
    *(uint32_t *)(a_6742ac + offset) = 0;
    *(uint32_t *)(a_6742b0 + offset) = 0;
    *(uint32_t *)(a_6742b4 + offset) = 0;
    *(uint32_t *)(a_6742c4 + offset) = 0;

    ((struct ObjUntyped *)((void *)(a_6742e0 + offset)))->Net_CreateMutex();

    return 0;
}

/* 0x433990 */
uint32_t ObjUntyped::Table674268_AddEntry(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x433990);
    uint32_t found = 0;

    for (size_t i = 0; i < sizeof(g_674268_players) / sizeof(g_674268_players[0]); ++i) {
        struct NetPlayerRecord *player = &g_674268_players[i];
        if (player->id != 0) {
            if (player->id == id)
                found = 1;
            continue;
        }

        player->id = id;
        player->last_in_order_seq = 0;
        player->highest_seq_seen = 0;
        player->last_acked_send_seq = 0;
        player->next_send_seq = 1;
        player->slot_bit = 1u << i;
        g_6771c4 |= player->slot_bit;
        player->queue_node_mask = 1u << (i + 4);
        player->last_ack_sent = 0;
        player->last_send_tick = 0;
        player->received_packet_count = 0;
        player->send_count = 0;
        player->acked_packet_count = 0;
        player->field_0x034 = 0;
        player->missing_seq_total = 0;
        player->duplicate_packet_count = 0;
        player->round_trip_min_ms = 0;
        player->round_trip_max_ms = 0;
        g_67b480 |= player->queue_node_mask;
        player->round_trip_sum_ms = 0;
        player->tick = imp_GetTickCount();

        player->last_acked_send_seq = 0;
        player->bad_checksum_count = 0;
        player->field_0x09c = 0;
        player->field_0x0a0 = 0;
        player->drop_rule = 0;
        player->drop_threshold = 0;
        player->field_0x0ac = 0;
        player->delay_argument = 0;
        player->field_0x0b4 = 0;
        player->session_started = (uint32_t)g_obj_4b4188->is_host;

        for (size_t word = 0; word < sizeof(player->resent_seq_marks) / sizeof(player->resent_seq_marks[0]); ++word) {
            player->resent_seq_marks[word] = 0;
            player->requested_seq_marks[word] = 0;
        }
        return 1;
    }
    return found;
}

/* 0x433af0 */
int32_t ObjUntyped::Net_FindEntryInTable674268ByFirstDword(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x433af0);
    int32_t result = 0;

    for (size_t i = 0; i < 6; ++i) {
        if (g_674268_players[i].id == id)
            result = (int32_t)(uintptr_t)&g_674268_players[i];
    }

    return result;
}

/* 0x433b10 */
int32_t Table674268_FindEntryByLocalId(void)
{
    AM_TRACE(0x433b10);
    int *result = 0;
    struct LookupEntry20 *cursor = (struct LookupEntry20 *)a_674268;
    struct LookupEntry20 *end = (struct LookupEntry20 *)a_6771a8;
    int val = g_obj_4b4188->created_player_id;

    do {
        if (cursor->val0 == val) {
            result = (int *)cursor;
        }
        cursor = (struct LookupEntry20 *)((char *)cursor + sizeof(struct LookupEntry20));
    } while ((int32_t)cursor < (int32_t)end);

    return (int32_t)result;
}

/* 0x433b40 */
uint32_t ObjUntyped::Net_RemovePlayer(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x433b40);
    if (id == 0 || id == -1)
        return 0;

    struct NetPlayerRecord *player = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(id))->Net_FindEntryInTable674268ByFirstDword();
    if (player == NULL)
        return 0;
    struct NetPlayerRecord *local = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(g_obj_4b4188->created_player_id))->Net_FindEntryInTable674268ByFirstDword();
    if (local == NULL)
        return 0;

    ((struct ObjUntyped *)((uintptr_t)&player->out_of_order_queue))->Net_MoveAllToQueue6101d0();
    if (id != g_obj_4b4188->created_player_id) {
        uint32_t mask = ((struct ObjUntyped *)(id))->Net_LookupEntryValueByFirstDword();
        for (int32_t i = player->last_acked_send_seq + 1; i <= local->next_send_seq - 1; ++i) {
            struct NetQueueNode *node = (struct NetQueueNode *)(uintptr_t)Net_SetOrClearNodeFlagsById(&g_6101c0_queue, i, 0, mask);
            if (node != NULL && (g_6771c4 & node->mask) == 0) {
                MutexList_RemoveNode(&g_6101c0_queue, node);
                Net_QueueAppend_4327a0(&g_6101d0_queue, node);
            }
        }
    }

    if ((int32_t)((struct NetQueue *)((intptr_t)&g_6101d0_queue))->NetQueue_GetCount_432790() > 300 && (((struct Game *)(g_game))->Game_GetFlags() & 0x2000) != 0)
        ((struct Game *)(g_game))->Game_ClearFlags(0x2000);

    for (size_t i = 0; i < sizeof(g_674268_players) / sizeof(g_674268_players[0]); ++i) {
        if (g_674268_players[i].id == id) {
            g_674268_players[i].id = 0;
            return 1;
        }
    }
    return 0;
}

/* 0x433c80 */
uint32_t ObjUntyped::Net_LookupEntryValueByFirstDword(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x433c80);
    int32_t result = ((struct ObjUntyped *)(arg_1))->Net_FindEntryInTable674268ByFirstDword();
    if (result != 0) {
        return ((struct Game *)result)->field_0x018;
    }
    return 0;
}

/* 0x433c90 */
uint32_t ObjUntyped::Net_GetTable674268EntryDword18(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x433c90);
    int32_t result = ((struct ObjUntyped *)(arg_1))->Net_FindEntryInTable674268ByFirstDword();
    if (result != 0) {
        return ((struct Game *)result)->field_0x018;
    }
    return 0;
}

/* 0x433ca0 */
uint32_t AM_FASTCALL Obj433ca0_ResetFields(struct NetPlayerRecord *self, int32_t mode)
{
    struct NetQueueNode *node;

    AM_TRACE(0x433ca0);

    if (self->id != 0) {
        self->next_send_seq = 1;
        self->last_in_order_seq = 0;
        self->highest_seq_seen = 0;
        self->last_acked_send_seq = 0;
        self->last_send_tick = 0;
        self->received_packet_count = 0;
        self->send_count = 0;
        self->size = 0;
        self->packet_size = 0;
        self->acked_packet_count = 0;
        self->field_0x034 = 0;
        self->missing_seq_total = 0;
        self->resend_count = 0;
        self->duplicate_packet_count = 0;
        self->round_trip_min_ms = 0x186a0;
        self->round_trip_max_ms = 0;
        self->arrival_gap_sum_ms = 0;
        self->arrival_gap_min_ms = 0x2710;
        self->arrival_gap_max_ms = 0;
        self->round_trip_sum_ms = 0;
        self->tick = 0;
        self->bad_checksum_count = 0;
        self->session_started = (uint32_t)mode;
        self->last_in_order_arrival_ms = imp_GetTickCount();
        self->last_receive_ms = imp_GetTickCount();
        self->field_0x098 = 0;
        self->active_id_intervals = 0;
        self->field_0x38c = 0;
        self->field_0x390 = 0;
        self->field_0x394 = 0;
        self->field_0x398 = 0;
        self->ring_index = 0;
        memset(self->samples, 0, 0x80);
        memset(self->resent_seq_marks, 0, 0x1e0);
        memset(self->requested_seq_marks, 0, 0x1e0);

        node = ((struct NetQueue *)(&self->out_of_order_queue))->Net_Queue_PopHead();
        while (node != NULL) {
            Net_QueueAppend_4327a0(&g_6101d0_queue, node);
            node = ((struct NetQueue *)(&self->out_of_order_queue))->Net_Queue_PopHead();
        }
    }

    return 0;
}

/* 0x433da0 */
uint32_t Table674268_ResetActiveEntries_433da0(void)
{
    AM_TRACE(0x433da0);
    uint32_t esi = (uint32_t)a_674268;
    do {
        uint32_t eax = *(uint32_t *)esi;
        if (eax != 0) {
            struct NetConnection *ecx = g_obj_4b4188;
            if (eax == ecx->created_player_id && ecx->is_host != 0) {
                Obj433ca0_ResetFields((struct NetPlayerRecord *)((void *)esi), 1);
            } else {
                Obj433ca0_ResetFields((struct NetPlayerRecord *)((void *)esi), 0);
            }
        }
        esi += 0x7e0;
    } while ((int32_t)esi < (int32_t)a_6771a8);
    return 0;
}

/* 0x433df0 */
uint32_t AM_FASTCALL Net_AllowIdAfterInterval(int32_t this_, int32_t id)
{
    AM_TRACE(0x433df0);
    struct NetPlayerRecord *self = (struct NetPlayerRecord *)(uintptr_t)this_;
    uint32_t now = imp_GetTickCount();
    uint32_t interval = self->acked_packet_count;
    if (interval < 1)
        interval = 1;

    uint32_t delay = self->round_trip_sum_ms / interval;
    if (delay > 0xbb8)
        delay = 0xbb8;

    uint32_t count = self->active_id_intervals;
    if (count != 0 && (int32_t)count > 0) {
        for (int32_t i = 0; i < (int32_t)count; ++i) {
            struct Rec674268_IdInterval *entry = &self->id_interval_table[i];
            if (entry->id == (uint32_t)id) {
                if (now <= delay + entry->tick)
                    return 0;
                entry->retries += 1;
                entry->tick = now;
                return 1;
            }
        }
    }

    uint32_t slot = self->active_id_intervals;
    struct Rec674268_IdInterval *entry = &self->id_interval_table[slot];
    entry->id = (uint32_t)id;
    entry->tick = now;
    entry->retries = self->duplicate_packet_count < (self->missing_seq_total >> 1);

    uint32_t next = slot + 1;
    self->active_id_intervals = next;
    if ((int32_t)next >= 0x3c)
        self->active_id_intervals = next - 1;
    return entry->retries;
}

/* 0x433ee0 */
uint32_t AM_FASTCALL Net_RemoveRecordByKey(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x433ee0);
    struct Game *game = (struct Game *)arg_1;
    int32_t count = game->sfx_enabled;
    int32_t i = 0;
    int32_t *entry_ptr = &game->map_loaded;

    if (count == 0 || count <= 0) {
        return 0;
    }

    while (*entry_ptr != arg_2) {
        i++;
        entry_ptr += 3;
        if (i >= count) {
            return 0;
        }
    }

    int32_t next_index = i + 1;
    int32_t type_val = *(int32_t *)(&game->voice_enabled + i * 12);
    if (type_val > 3) {
        type_val = 3;
    }
    *(int32_t *)(&game->slow_cpu_mode + type_val * 4) += 1;

    if (next_index < count) {
        int32_t *src = &game->map_loaded + next_index * 3;
        int32_t *dst = src - 3;
        int32_t j = next_index;
        do {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            src += 3;
            dst += 3;
            j++;
        } while (j < count);
    }

    game->sfx_enabled -= 1;
    return 0;
}

/* 0x433f70 */
uint32_t AM_FASTCALL Samples32_Push(struct NetPlayerRecord *rec, uint32_t value)
{
    AM_TRACE(0x433f70);

    uint32_t index = rec->ring_index;
    rec->samples[index] = (int32_t)value;

    uint32_t next = index + 1;
    rec->ring_index = next;
    if ((int32_t)next >= 0x20) {
        rec->ring_index = 0;
        next = 0;
    }
    return next;
}

/* 0x433fa0 */
int32_t NetPlayerRecord::Samples32_Average(void)
{
    struct NetPlayerRecord * player = this;
    AM_TRACE(0x433fa0);
    uint32_t sum = 0;

    for (int i = 0; i < 0x20; ++i)
        sum += (uint32_t)player->samples[i];

    int32_t adjusted = (int32_t)sum;
    if (adjusted < 0)
        adjusted += 0x1f;
    return adjusted >> 5;
}

/* 0x433fd0 */
int32_t ObjUntyped::Net_AverageEntry674268Samples(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x433fd0);
    int esi = 0;
    int eax = ((struct ObjUntyped *)(arg_1))->Net_FindEntryInTable674268ByFirstDword();
    if (eax == 0) {
        return 0;
    }
    eax += 0x3a0;
    int ecx = 0x20;
    do {
        int edx = *(int *)(eax);
        eax += 4;
        esi += edx;
        ecx--;
    } while (ecx != 0);
    eax = esi;
    int edx = eax >> 31;
    edx &= 0x1f;
    eax += edx;
    eax >>= 5;
    return eax;
}

/* 0x434000 */
uint32_t AM_FASTCALL Random_DiscardDraws100MinusEdx_434000(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x434000);

    if (arg_2 == 0) {
        return arg_1;
    }

    int32_t count = (int32_t)(100u - (uint32_t)arg_2);
    if (count < 1) {
        count = 1;
    }

    int32_t sum = 0;
    int32_t range_max = (int32_t)(arg_1 * 2u);

    for (int32_t i = count; i > 0; i--) {
        sum = (int32_t)((uint32_t)sum + (uint32_t)GetRandomInRange_432450(0, range_max));
    }

    return (uint32_t)(sum / count);
}

/* 0x434040 */
uint32_t Net_SendDueQueueEntries(void)
{
    AM_TRACE(0x434040);
    uint32_t ebx = imp_GetTickCount();
    while (1) {
        uint32_t eax_67b06c = g_67b06c;
        if (eax_67b06c == 0) {
            break;
        }
        struct NetConnection *obj = (struct NetConnection *)eax_67b06c;
        if (ebx < obj->field_0x014) {
            break;
        }
        void *edi = ((struct NetQueue *)(a_67b068))->Net_Queue_PopHead();
        uint32_t eax = ((struct NetConnection *)edi)->send_packet_flags;
        uint32_t ecx = ((struct NetConnection *)edi)->packet_size_limit;
        uint32_t edx = ((struct NetConnection *)edi)->field_0x2d0;
        uint32_t eax2 = ((struct NetConnection *)edi)->field_0x2cc;
        struct NetConnection *ecx2 = g_obj_4b4188;
        uint32_t esi = ((struct NetConnection *)(ecx2))->Net_SendTracked(eax2, edx, ecx, eax);
        if (esi < 0) {
            if (esi == 0x80004005) {
                break;
            }
            if (esi == 0x8877010e) {
                ((struct ObjUntyped *)(0x41))->LoadAndFormatString();
            }
            if (esi == 0x88770082) {
                ((struct ObjUntyped *)(0x42))->LoadAndFormatString();
            }
            if (esi == 0x80070057) {
                break;
            }
            if (esi == 0x88770096) {
                break;
            }
            if (esi == 0x887700e6) {
                ((struct ObjUntyped *)(0x45))->LoadAndFormatString();
            }
        }
        Net_QueueAppend_4327a0((struct NetQueue *)(a_6101d0), (struct NetQueueNode *)(a_67b068));
        eax_67b06c = g_67b06c;
        if (eax_67b06c == 0) {
            break;
        }
    }
    return 0;
}

/* 0x434100 */
uint32_t Net_SendPendingQueueToPeers(void)
{
    uint32_t mask;
    int32_t round = 0;
    int32_t i;

    AM_TRACE(0x434100);

    mask = NodeList_TakeNodeMatchingMask67b480(&g_6101c0_queue, a_506268);
    while (mask != 0) {
        for (i = 1; i < 4; i++) {
            uint32_t id = g_obj_4b4188->player_id_by_army[i];
            struct NetPlayerRecord *player;
            int32_t result;

            if (id == 0 || id == 0xffffffff)
                continue;
            player = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)((int32_t)id))->Net_FindEntryInTable674268ByFirstDword();
            if (player == NULL)
                continue;
            if ((mask & ((struct ObjUntyped *)(id))->Net_GetTable674268EntryDword18()) == 0)
                continue;
            if (g_506270 < player->last_acked_send_seq)
                continue;

            g_506278 = player->last_in_order_seq;
            g_506274 = 0;
            g_506274 = ((struct ObjUntyped *)(a_506268))->Buf_XorChecksumDwords();
            Obj_SetField420IndexedMod78To2_4342d0((struct NetPlayerRecord *)((int32_t)(uintptr_t)player), g_506270);
            result = (int32_t)((struct NetConnection *)(g_obj_4b4188))->Net_SendTracked(id, 0, (uint32_t)(uintptr_t)a_506268, g_50626c);
            if (result < 0) {
                if (result == (int32_t)E_FAIL)
                    return (uint32_t)result;
                if (result == (int32_t)0x8877010e)
                    ((struct ObjUntyped *)(0x41))->LoadAndFormatString();
                if (result == (int32_t)0x88770082)
                    ((struct ObjUntyped *)(0x42))->LoadAndFormatString();
                if (result == (int32_t)E_INVALIDARG || result == (int32_t)0x88770096)
                    return (uint32_t)result;
                if (result == (int32_t)0x887700e6)
                    ((struct ObjUntyped *)(0x45))->LoadAndFormatString();
            }
        }
        if (++round > 2)
            return (uint32_t)round;
        mask = NodeList_TakeNodeMatchingMask67b480(&g_6101c0_queue, a_506268);
    }
    return 0;
}

/* 0x434250 */
uint32_t fn_434250(void)
{
    AM_TRACE(0x434250);
    return 0;
}

/* 0x434260 */
uint32_t FormatStringAndSetState3Once_434260(void)
{
    AM_TRACE(0x434260);
    if (g_6771c8 == 0) {
        g_6771c8 = 1;
        ((struct ObjUntyped *)(0x46))->LoadAndFormatString();
        ((struct ObjUntyped *)(0))->Game_ClearFlag8AndSetState3_464ae0();
    }
    return 0;
}

/* 0x434290 */
uint32_t AM_FASTCALL SetDwordAt0x420IndexedMod0x78To1_434290(int32_t *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x434290);
    if (arg_1 != NULL) {
        uint32_t quotient = arg_2 / 0x78;
        uint32_t remainder = arg_2 % 0x78;
        uint32_t *table = (uint32_t *)arg_1;
        table[0x108 + remainder] = 1;
        return quotient;
    }
    return arg_2;
}

/* 0x4342b0 */
uint32_t AM_FASTCALL ClearDwordAt0x420IndexedMod0x78_4342b0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4342b0);
    if (arg_1 != 0) {
        int index = arg_2 % 0x78;
        int offset = 0x420 + index * 4;
        *(uint32_t *)((char *)arg_1 + offset) = 0;
    }
    return 0;
}

/* 0x4342d0 */
uint32_t AM_FASTCALL Obj_SetField420IndexedMod78To2_4342d0(struct NetPlayerRecord *rec, uint32_t value)
{
    AM_TRACE(0x4342d0);
    if (rec != NULL) {
        rec->resent_seq_marks[value % 0x78] = 2;
        return value / 0x78;
    }
    return value;
}

/* 0x4342f0 */
uint32_t AM_FASTCALL Net_SetOneAndReturnQuotient_4342f0(uint32_t *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4342f0);

    if (arg_1 == NULL) {
        return arg_2;
    }

    uint32_t quotient = arg_2 / 120;
    uint32_t remainder = arg_2 % 120;

    arg_1[0x600 / 4 + remainder] = 1;

    return quotient;
}

/* 0x434310 */
uint32_t AM_FASTCALL ClearDwordAt0x600IndexedMod0x78_434310(struct NetPlayerRecord *rec, uint32_t value)
{
    AM_TRACE(0x434310);
    if (rec != NULL) {
        rec->requested_seq_marks[value % 0x78] = 0;
        return value / 0x78;
    }
    return value;
}

/* 0x434330 */
uint32_t AM_FASTCALL SetDwordAt0x600IndexedMod0x78To2_434330(struct NetPlayerRecord *rec, uint32_t value)
{
    AM_TRACE(0x434330);
    if (rec != NULL) {
        rec->requested_seq_marks[value % 0x78] = 2;
        return value / 0x78;
    }
    return value;
}

/* 0x434350 */
uint32_t ObjUntyped::NetMsg_SendSubtype0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x434350);
    struct Vehicle *obj = (struct Vehicle *)arg_1;
    struct {
        uint16_t field_0x000;
        uint16_t field_0x002;
        uint32_t field_0x004;
        uint32_t field_0x008;
        uint16_t field_0x00c;
        uint16_t field_0x00e;
        uint16_t field_0x010;
        uint8_t field_0x012;
        uint8_t field_0x013;
    } msg;

    if (g_obj_4b4188->direct_play_interface != 0 &&
        (obj->field_0x018 != obj->cell ||
         obj->field_0x014 != (uint16_t)obj->angle ||
         obj->current_speed != obj->speed_word ||
         obj->turret_facing_angle != obj->angle_word)) {
        msg.field_0x000 = 0x14;
        msg.field_0x002 = 0;
        msg.field_0x004 = obj->packed_type_flags;
        msg.field_0x008 = obj->packed_point;
        msg.field_0x00c = obj->field_0x01c;
        msg.field_0x00e = obj->requested_speed;
        msg.field_0x010 = obj->current_speed;
        msg.field_0x012 = (uint8_t)obj->angle;
        msg.field_0x013 = (uint8_t)obj->turret_facing_angle;
        ((struct Msg425330 *)((struct Msg425330 *)&msg))->Net_AppendMsgToSendBuffer();
    }

    return 0;
}

/* 0x434400 */
uint32_t ObjUntyped::NetMsg_SendType10Subtype11(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x434400);
    struct NetConnection * obj = g_obj_4b4188;
    if (obj->direct_play_interface != 0) {
        struct Msg425330 msg;
        msg.msg_len = 0x10;
        msg.msg_len = 0x11;
        msg.object_id = *(uint32_t *)arg_1;
        ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    }
    return 0;
}

/* 0x434450 */
uint32_t AM_FASTCALL NetMsg_SendSubtype1(const uint32_t *arg_1, uint32_t arg_2, uint32_t arg_3, const struct Pair434450 *arg_4)
{
    AM_TRACE(0x434450);
    if (g_obj_4b4188->direct_play_interface != NULL) {
        struct Msg425330Len14 msg;

        msg.hdr.msg_len = 0x14;
        msg.hdr.subtype = 1;
        msg.hdr.object_id = *arg_1;
        msg.override_point = 0;
        msg.input_word = arg_4->point_x;
        msg.message_word = arg_4->point_y;
        msg.field_0x010 = (uint16_t)arg_2;
        msg.sprite_angle = (uint8_t)arg_3;
        ((struct Msg425330 *)(&msg.hdr))->Net_AppendMsgToSendBuffer();
    }
    return 0;
}

/* 0x4344c0 */
uint32_t ObjUntyped::NetMsg_SendSubtype2(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4344c0);
    struct NetConnection * obj = g_obj_4b4188;
    if (obj->direct_play_interface != 0) {
        struct Msg425330 msg;
        msg.msg_len = 0x14;
        msg.object_id = *(uint32_t *)arg_1;
        ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    }
    return 0;
}

/* 0x434500 */
void Vehicle::NetMsg_SendSubtype13h(void)
{
    struct Vehicle * self = this;
    AM_TRACE(0x434500);
    if (g_obj_4b4188->direct_play_interface != NULL) {
        struct {
            struct Msg425330 header;
            unsigned char trailing[12];
        } message;

        message.header.msg_len = 0x14;
        message.header.object_id = self->packed_type_flags;
        message.header.subtype = 0x13;
        ((struct Msg425330 *)(&message.header))->Net_AppendMsgToSendBuffer();
    }
}

/* 0x434540 */
uint32_t ObjUntyped::NetMsg_DispatchOnSubtypeWord(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x434540);
    struct UnknownStruct {
        uint16_t field_0x002;
        uint16_t field_0x00c;
    } *obj = (struct UnknownStruct *)arg_1;
    uint16_t val = obj->field_0x002;
    if (val > 0x13) {
        return 0;
    }
    static const uint8_t jump_table[] = {
        0, 1, 2, 3, 4, 5
    };
    uint8_t idx = jump_table[val];
    switch (idx) {
        case 0:
            ((struct ObjUntyped *)(arg_1))->NetMsg_HandleItemDeploy_4345c0();
            return 0;
        case 1:
            ((struct ArmyItem *)(arg_1))->NetMsg_RecvSubtype11h();
            return 0;
        case 2:
            ((struct ObjUntyped *)(arg_1))->NetMsg_RecvSubtype2();
            return 0;
        case 3:
            ((struct ObjUntyped *)(arg_1))->NetMsg_HandleItemDeploy_4345c0();
            return 0;
        case 4:
            ((struct ObjUntyped *)(arg_1))->NetMsg_RecvSubtype13h();
            return 0;
        default:
            return 0;
    }
}

/* 0x4345c0 */
uint32_t ObjUntyped::NetMsg_HandleItemDeploy_4345c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4345c0);
    const struct Msg425330Len14 *msg = (const struct Msg425330Len14 *)(uintptr_t)arg_1;
    struct ArmyItem *item = ((struct ObjUntyped *)(msg->hdr.object_id))->Army_GetItemById();
    struct Vehicle *unit;
    uint32_t tick;

    if (item == NULL)
        return 0;
    if (item->unit_count == 2)
        return 2;

    if (item->unit_count == 0) {
        DeployUnit_AndSendNetMsg((uint32_t)(uintptr_t)item,
                                (uint32_t)(uintptr_t)&msg->override_point,
                                msg->sprite_angle);
    }

    unit = (struct Vehicle *)item;
    unit->override_point = (uint32_t)msg->override_point;
    unit->message_word = msg->message_word;
    unit->override_speed = (int16_t)msg->field_0x010;
    unit->sprite_angle = msg->sprite_angle;
    unit->secondary_sprite_angle = msg->secondary_sprite_angle;
    tick = imp_GetTickCount();
    unit->sprite->move_stamp_ms = (int32_t)tick;
    return tick;
}

/* 0x434640 */
uint32_t ObjUntyped::NetMsg_RecvSubtype2(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x434640);
    struct ArmyItem *ecx = ((struct ObjUntyped *)(arg_1))->Army_GetItemById();
    if (ecx != NULL) {
        ((struct Vehicle *)(ecx))->Obj_FireWeapon_416c60();
    }
    return 0;
}

/* 0x434660 */
uint32_t ObjUntyped::NetMsg_RecvSubtype13h(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x434660);
    struct ArmyItem *ecx = ((struct ObjUntyped *)(arg_1))->Army_GetItemById();
    if (ecx != NULL) {
        ((struct Vehicle *)(ecx))->Obj416430_EnterState2AndClearArmyLinks_4185f0();
    }
    return 0;
}

/* 0x434680 */
uint32_t ArmyItem::NetMsg_RecvSubtype11h(void)
{
    struct ArmyItem * self = this;
    AM_TRACE(0x434680);
    uint32_t id = (uint32_t)self->position;
    uint16_t position[2];
    uint32_t result;
    struct ArmyItem *item;

    result = ((struct ObjUntyped *)((int32_t)(((id >> 26) & 7U) - 1U)))->Army_IsOccupied_41ac10();
    if (result == 0)
        return result;

    item = ((struct ObjUntyped *)(id))->Army_GetItemById();
    if (item == NULL)
        return 0;

    position[0] = self->field_0x00c_low;
    position[1] = self->field_0x00e;
    return (uint32_t)Obj416430_Damage_418460(item, (int32_t)self->field_0x010_word,
                               (int32_t)self->field_0x012,
                               (uint32_t)(uintptr_t)position,
                               self->field_0x008);
}

/* 0x4346e0 */
uint32_t AM_FASTCALL NetMsg_DispatchOnKindBits(struct ObjectMsg *msg, int32_t a2, uint32_t a3)
{
    AM_TRACE(0x4346e0);
    int32_t army;
    uint32_t next;
    uint32_t kind;
    uint32_t eax;
    uint16_t code;

    Nop_434890();
    if (((struct ObjUntyped *)(msg->target_object_id))->Obj_GetArmyDwordByOwnerBits_427820() == 0)
        return 0;

    if (msg->target_object_id != 0) {
        army = (int32_t)((msg->target_object_id >> 26) & 7) - 1;
        next = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(army);
        if (army >= 0 && army <= 3)
            msg->target_object_id ^= (((next + 1) << 26) ^ msg->target_object_id) & 0x1c000000;
    }

    kind = (msg->target_object_id >> 22) & 0xf;
    switch (kind) {
    case 2:
        return ((struct ObjectMsg *)(msg))->Deploy_4372f0(a3);
    case 3:
        return ((struct ObjUntyped *)((int32_t)(intptr_t)msg))->NetMsg_DispatchOnSubtypeWord();
    case 4:
        return ((struct ObjectMsg *)(msg))->Msg_PlaySoundFromFieldsIfValue6_4381b0();
    case 5:
        return ((struct ObjectMsg *)(msg))->Msg_HandleTypes1_0xF_0x10_437210();
    case 6:
        return ((struct ObjectMsg *)(msg))->NetMsg_DispatchByType();
    case 7:
        return ((struct ObjUntyped *)((int32_t)(intptr_t)msg))->NetMsg_FindRecordAndDispatch_438580();
    case 8:
    case 9:
        return ((struct ObjectMsg *)(msg))->FindRecordThenDispatchOnShort2_4376d0();
    case 10:
        return ((struct ObjectMsg *)(msg))->Net_DispatchMessageType6ToObject();
    }

    code = (uint16_t)msg->msg_type;
    eax = ((kind - 2) & 0xffff0000) | code;
    switch (code) {
    case 4:
        g_game->army_slot_index = a2;
        g_505d10 = 2;
        return eax;
    case 5:
        if (g_game->boot_camp_active != 0) {
            g_game->army_slot_index = a2 != 0 ? a2 : 1;
            g_505d10 = 2;
        } else {
            g_game->army_slot_index = a2;
            g_505d10 = 1;
        }
        return (uint32_t)(uintptr_t)g_game;
    case 0x1b:
        return ((struct NetConnection *)((int32_t)(intptr_t)msg))->Event_InvokeCallbacksForRecord();
    }
    return eax;
}

/* 0x434870 */
uint32_t Nop_434870(void)
{
    AM_TRACE(0x434870);
    return 0;
}

/* 0x434880 */
uint32_t Nop_434880(void)
{
    AM_TRACE(0x434880);
    return 0;
}

/* 0x434890 */
uint32_t Nop_434890(void)
{
    AM_TRACE(0x434890);
    return 0;
}
