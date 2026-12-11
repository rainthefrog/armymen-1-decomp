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

#include "hybrid/046_local.h"

/* 0x426f20 */
int32_t AM_STDCALL Obj4b4188_FindNonLocalPlayerSlot(int32_t arg_1)
{
    AM_TRACE(0x426f20);
    struct NetConnection *obj = g_obj_4b4188;
    int32_t limit = obj->slot_count;
    int32_t *ptr;
    int32_t i;

    if (arg_1 == obj->created_player_id) {
        return 0;
    }

    if (limit <= 1) {
        return 0;
    }

    ptr = &obj->field_0x244;
    i = 1;

    do {
        if (*ptr == arg_1) {
            return i;
        }
        i++;
        ptr++;
    } while (i < limit);

    return 0;
}

/* 0x426f60 */
uint32_t NetConnection::Obj4b4188_GetArray218Entry_426f60(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x426f60);
    if (arg_2 == -1)
        return (uint32_t)arg_2;
    return (uint32_t)(&arg_1->field_0x218)[arg_2];
}

/* 0x426f80 */
uint32_t ObjUntyped::fn_426f80(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x426f80);
    return ((struct NetConnection *)arg_1)->slot_count;
}

/* 0x426f90 */
uint32_t NetConnection::Obj4b4188_GetArray218Entry(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x426f90);
    if (arg_2 == -1) {
        return 0xffffffff;
    }
    return ((uint32_t *)arg_1)[0x218/4 + arg_2];
}

/* 0x426fb0 */
uint32_t NetConnection::Obj4b4188_FindIndexInArray218(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x426fb0);
    int32_t edx;
    edx = arg_2;
    uint32_t eax;

    if (edx != -1) {
        eax = 0;
        int32_t * ecx;
        ecx = &arg_1->field_0x218;
        while (1) {
            if (*ecx == edx) {
                goto	end;
            }
            eax++;
            ecx++;
            if (eax >= 4) {
                eax = 0;
                goto	end;
            }
        }
    } else {
        eax = (uint32_t)edx;
    }
end:
    return eax;
}

/* 0x426fe0 */
uint32_t NetConnection::Obj4b4188_SetSlots_426fe0(uint32_t arg_2, int32_t arg_3)
{
    struct NetConnection * arg_1 = this;
    uint32_t index;
    uint32_t other;
    int32_t *slots;
    int32_t saved;

    AM_TRACE(0x426fe0);
    if (arg_3 == -1)
        return (uint32_t)arg_3;

    index = (uint32_t)Obj4b4188_FindNonLocalPlayerSlot((int32_t)arg_2);
    other = ((struct NetConnection *)(arg_1))->Obj4b4188_FindIndexInArray218(arg_3);
    slots = &arg_1->field_0x218;
    if (g_obj_4b4188->is_host != 0 && index < other) {
        saved = slots[index];
        if (index != 0xffffffffu)
            slots[index] = arg_3;
        if (other != 0xffffffffu)
            slots[other] = saved;
    }
    return index;
}

/* 0x427050 */
uint32_t AM_STDCALL Obj_FindNonLocalPlayerSlot_427050(uint32_t arg_1)
{
    AM_TRACE(0x427050);
    Obj4b4188_FindNonLocalPlayerSlot(arg_1);
    return 0;
}

/* 0x427060 */
uint32_t NetConnection::Obj_GetField240ByIndex_427060(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x427060);
    if (arg_2 == -1) {
        return 0;
    }
    return *(uint32_t *)((char *)&arg_1->field_0x240 + arg_2 * 4);
}

/* 0x427080 */
uint32_t ObjUntyped::Obj4b4188_LookupValueById(int32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x427080);
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;
    uint32_t edx;

    edi = arg_2;
    if (edi == 0xffffffff) {
        goto	end;
    }

    edx = g_4b4188;
    eax = 0;
    esi = ((struct NetConnection *)edx)->slot_count;
    if (esi == 0) {
        goto	end;
    }

    while (1) {
        if (((struct NetConnection *)arg_1)->field_0x218 == edi) {
            eax = ((struct NetConnection *)arg_1)->field_0x240;
            goto	pop_and_ret;
        }
        arg_1 += 4;
        eax++;
        if (eax >= esi) {
            break;
        }
    }

    eax = 0xffffffff;
    goto	pop_and_ret;

end:
    eax = 0xffffffff;

pop_and_ret:
    return eax;
}

/* 0x4270d0 */
uint32_t AM_STDCALL Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0(uint32_t arg_1)
{
    AM_TRACE(0x4270d0);
    return Obj4b4188_FindNonLocalPlayerSlot(arg_1);
}

/* 0x4270e0 */
uint32_t NetConnection::Obj4b4188_LookupByKey(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x4270e0);
    struct NetConnection *edx_val = g_obj_4b4188;
    int32_t *esi_ptr;
    int32_t eax = 1;
    int32_t esi;

    if (arg_2 == edx_val->created_player_id) {
        return arg_1->field_0x218;
    }

    esi = edx_val->slot_count;
    if (esi <= 1) {
        return 0xffffffff;
    }

    esi_ptr = (int *)(edx_val->field_0x244);
    do {
        if (*esi_ptr == arg_2) {
            return arg_1->field_0x218 + eax * 4;
        }
        eax++;
        esi_ptr++;
    } while (eax < esi);

    return 0xffffffff;
}

/* 0x427140 */
uint32_t AM_STDCALL Obj4b4188_RemapIdPlayerBitsViaArray218(uint32_t arg_1)
{
    AM_TRACE(0x427140);
    uint32_t esi;
    esi = arg_1;
    int32_t ecx;
    ecx = (int32_t)(esi >> 0x1a) & 7;
    ecx--;
    if (ecx == -1) {
        goto	loc_42716e;
    }
    uint32_t eax;
    eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(ecx);
    eax = (eax + 1) << 0x1a;
    eax ^= esi;
    eax &= 0x1c000000;
    eax ^= esi;
    esi = eax;
loc_42716e:
    return esi;
}

/* 0x427180 */
uint32_t AM_STDCALL Obj4b4188_RemapIdPlayerBitsViaGetValue(uint32_t arg_1)
{
    AM_TRACE(0x427180);
    uint32_t esi;
    esi = arg_1;
    int32_t ecx;
    ecx = (int32_t)(esi >> 0x1a) & 7;
    ecx -= 1;
    if (ecx == -1) {
        goto	loc_4271ae;
    }
    int32_t result;
    result = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(ecx);
    uint32_t eax;
    eax = (uint32_t)(result + 1);
    eax <<= 0x1a;
    eax ^= esi;
    eax &= 0x1c000000;
    eax ^= esi;
    esi = eax;
loc_4271ae:
    return esi;
}

/* 0x4271c0 */
uint32_t ObjUntyped::ArmyColor_Name(uint32_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4271c0);
    uint32_t eax = ((struct NetConnection *)((struct NetConnection *)arg_1))->Obj4b4188_LookupByKey((int32_t)arg_2);
    return ((uint32_t *)a_4b4190)[eax];
}

/* 0x4271e0 */
uint32_t NetConnection::Obj4b4188_ResetTimers_4271e0(void)
{
    struct NetConnection * conn = this;
    AM_TRACE(0x4271e0);
    uint32_t tick = imp_GetTickCount();

    conn->field_0x2d0 = tick;
    conn->sent_packet_count = 0;
    conn->received_packet_count = 0;
    conn->total_sent_bytes = 0;
    conn->total_received_bytes = 0;
    conn->max_sent_size = 0;
    conn->max_received_size = 0;

    for (int i = 0; i < 30; ++i) {
        conn->tick_ring[i] = tick;
        conn->sent_size_ring_buffer[i] = 0;
        conn->received_tick_ring_buffer[i] = tick;
        conn->received_size_ring_buffer[i] = 0;
    }

    conn->max_send_bytes_per_sec = 0;
    conn->max_receive_bytes_per_sec = 0;
    conn->receive_rate_sample_count = 0;
    conn->send_rate_sample_count = 0;
    conn->send_rate_over_2880_count = 0;
    conn->receive_rate_over_2880_count = 0;
#ifdef _MSC_VER
    return tick;
#endif
}
