#include <windows.h>
#include <math.h>
#include <dplay.h>
#include <string.h>
#include <dplobby.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/045_net.h"

/* 0x424ce0 */
uint32_t Net_InitPacketDescriptors(void)
{
    AM_TRACE(0x424ce0);
    g_5077a8 = 8;
    g_5077a4 = 8;
    g_507388 = 1;
    g_50738c = 0x404;
    g_6771d0 = 2;
    g_6771d4 = 0x10;
    g_textPacketDescriptor = 3;
    g_505d24 = 0x108;
    g_506f80 = 4;
    g_506f84 = 0x10;
    g_5078d0 = 5;
    g_5078d4 = 0xd4;
    g_5077ac = 0x128;
    g_505e50 = 6;
    g_505e54 = 0x10;
    g_505e28 = 7;
    g_505e2c = 0xc;
    g_506b68 = 0xf;
    g_506b6c = 0x18;
    g_setAndSendPacketId = 9;
    g_507abc = 0xc;
    g_5077a0 = 10;
    g_5079a8 = 0xd;
    g_5079ac = 0x10c;
    g_506268 = 0xb;
    g_50626c = 0x400;
    g_sendBuffer = 0xb;
    g_505e6c = 0x14;
    g_506668 = 0xb;
    g_50666c = 0x14;
    g_506b80 = 0xb;
    g_506b84 = 0x400;
    g_replyPacketId = 0xc;
    g_507794 = 0x10;
    g_505e38 = 0x10;
    g_505e3c = 0x14;
    return 0;
}

/* 0x424e20 */
uint32_t fn_424e20(void)
{
    AM_TRACE(0x424e20);
    return 0;
}

/* 0x424e30 */
uint32_t ObjUntyped::Net_DispatchQueuedMessage(uint32_t arg_2, uint32_t arg_3)
{
    void * arg_1 = (void *)this;
    struct Action {
        uint32_t field_0x000;
        uint32_t field_0x004;
        uint32_t field_0x008;
    } *action = (struct Action *)arg_1;
    uint32_t state = action->field_0x000 - 1U;

    AM_TRACE(0x424e30);
    if (state > 0xeU) {
        return state;
    }

    switch (state) {
    case 0:
        g_6771d8 = action->field_0x008;
        g_6771dc = ((struct ObjUntyped *)(arg_1))->Buf_XorChecksumDwords();
        return g_6771dc;
    case 1:
    case 3:
    case 11:
    case 12:
        return state;
    case 2:
        if (((struct Game *)(g_game))->Game_GetState() != 3) {
            return Obj696eac_AddWrappedText0_441a50((char *)((uint32_t)(uintptr_t)&action->field_0x008));
        }
        return ((struct ObjUntyped *)((char *)&action->field_0x008))->StrQueue6a570c_AppendLine();
    case 4:
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)arg_1))->Lobby_CheckAndPostMessage();
    case 5:
        return Net_ApplyPlayerSlotFlagsMessage((int32_t)(uintptr_t)arg_1, arg_3);
    case 6:
        return Net_StorePlayerFlagAndSendWhenAllSet((struct Msg424e30 *)((int32_t)(uintptr_t)arg_1), arg_3);
    case 7:
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)arg_1))->NetMsg_StorePlayerSlotsFromMessage();
    case 8:
        if (g_obj_4b4188->is_host == 0) {
            return 0;
        }
        return Net_HandleSlotMsgAsHost_425ef0((struct Msg424e30 *)((int32_t)(uintptr_t)arg_1), arg_3);
    case 9:
        return Game_EnterPlaySubState_4256c0();
    case 10: {
        int32_t result;

        Net_DispatchPacketSubMessages((struct NetConnection *)((int32_t)(uintptr_t)arg_1), arg_3);
        result = ((struct ObjUntyped *)((int32_t)arg_2))->Net_FindEntryInTable674268ByFirstDword();
        return ClearDwordAt0x600IndexedMod0x78_434310((struct NetPlayerRecord *)(result), action->field_0x008);
    }
    case 13:
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)arg_1))->Net_StoreMsgValuesInTable674268Entry();
    case 14:
        return SetNonLocalPlayerSlotFlagByMsgValue_425e50((int32_t)(uintptr_t)arg_1, arg_3);
    default:
        return state;
    }
}

/* 0x424f80 */
uint32_t Net_ShutdownSession(void)
{
    AM_TRACE(0x424f80);
    struct NetConnection *obj = g_obj_4b4188;
    if (obj->direct_play_interface != 0 && obj->created_player_id != 0 && obj->created_player_id != 0xffffffff) {
        ((struct NetConnection *)(obj))->Net_DestroyPlayerAndClearId();
    }
    Net_CloseDirectPlay();
    ((struct ObjUntyped *)(obj))->Net_Reset();
    return 0;
}

/* 0x424fc0 */
uint32_t ObjUntyped::Net_HandleSystemMessageByType(uint32_t a2, uint32_t a3)
{
    void * self_ = (void *)this;
    AM_TRACE(0x424fc0);

    struct NetSystemMsg *msg = (struct NetSystemMsg *)(self_);
    struct DirectPlaySessionDesc *desc;
    DWORD (WINAPI *get_tick_count)(void);
    DWORD tick;
    DWORD start;
    uint32_t type = msg->message_type;
    uint32_t session_state;
    size_t name_length;
    int32_t i;

    (void)a2;
    (void)a3;

    switch (type) {
    case 3:
        if (g_obj_4b4188->is_host == 0) {
            ((struct ObjUntyped *)(msg->id))->Table674268_AddEntry();
            return Lobby_CheckFocusUpdate();
        }
        for (i = 1; i < 4; i++) {
            if (g_obj_4b4188->player_id_by_army[i] == -1)
                Table4b4188_RemoveEntryAndShiftDown(g_obj_4b4188->player_id_by_army[i]);
        }
        g_obj_4b4188->field_0x240 = g_obj_4b4188->created_player_id;
        g_obj_4b4188->player_id_by_army[g_obj_4b4188->slot_count] = msg->id;
        ((struct NetConnection *)(g_obj_4b4188))->StoreOneInDwordArrayAt4ByIndex_427470(g_obj_4b4188->slot_count);
        name_length = strlen(msg->army_name);
        if ((int32_t)name_length < 32) {
            memcpy(g_obj_4b4188->army_name_buffers[g_obj_4b4188->slot_count],
                   msg->army_name, name_length + 1);
        }
        get_tick_count = imp_GetTickCount;
        tick = get_tick_count();
        g_obj_4b4188->last_receive_tick_by_army[g_obj_4b4188->slot_count] = tick;
        g_obj_4b4188->field_0x2bc_by_army[g_obj_4b4188->slot_count] = 0;
        g_obj_4b4188->slot_count++;
        if ((uint32_t)g_obj_4b4188->slot_count >= 4) {
            ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_QueryIntoGrowableBuffer();
            desc = g_obj_4b4188->field_0x290_desc;
            desc->field_0x004 |= 0x21;
            ((struct NetConnection *)(g_obj_4b4188))->Net_SetSessionDesc((uint32_t)desc, 0);
        }
        ((struct ObjUntyped *)(msg->id))->Table674268_AddEntry();
        if (Obj6a5944_GetStateIndex() == 5)
            Lobby_RefreshOnFocus();
        start = get_tick_count();
        while (get_tick_count() - start < 1000)
            ;
        ((struct ObjUntyped *)(1))->Net_SnapshotPlayerInfoAndSend();
        return imp_PostMessageA((HWND)g_mainFrameWnd, 0x468, msg->id, (LPARAM)msg);
    case 5:
        return imp_PostMessageA((HWND)g_mainFrameWnd, 0x46c, msg->id, (LPARAM)msg);
    case 0x31:
        return ((struct ObjUntyped *)(0x2e))->LoadAndFormatString();
    case 0x101:
        return imp_PostMessageA((HWND)g_mainFrameWnd, 0x46d, 0, 0);
    case 0x104:
        session_state = g_obj_4b4188->is_host;
        if (session_state == 0)
            return ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_QueryIntoGrowableBuffer();
        return session_state;
    default:
        return type - (type > 0x31 ? 0x104 : 5);
    }
}

/* 0x425200 */
uint32_t wrap_CreateDialogParamA(void)
{
    AM_TRACE(0x425200);
    return (unsigned int)(imp_CreateDialogParamA((void *)(g_moduleInstance), (LPCSTR)0x72, (void *)(g_mainFrameWnd), (DLGPROC)0, 0));
}

/* 0x425220 */
uint32_t ObjUntyped::Net_SendPacketToPeers(void)
{
    int32_t arg_1 = (int32_t)this;
    struct NetConnection *obj;
    struct NetPlayerRecord *entry;
    int32_t buffer_limit;
    uint32_t elapsed;
    uint32_t tick;
    int32_t i;
    DWORD (WINAPI *get_tick_count)(void);

    AM_TRACE(0x425220);
    obj = g_obj_4b4188;
    if (obj->net_session_active == 0 || (uint32_t)obj->slot_count < 2U)
        return 1U;

    buffer_limit = (int32_t)(g_505e6c - 0x14U);
    get_tick_count = imp_GetTickCount;
    tick = get_tick_count();
    obj = g_obj_4b4188;
    elapsed = tick - (uint32_t)obj->field_0x2cc;
    if ((buffer_limit < arg_1 || elapsed <= (uint32_t)obj->min_send_interval_ms) &&
        elapsed <= (uint32_t)obj->max_send_interval_ms &&
        buffer_limit <= obj->send_payload_limit)
        return 0U;

    entry = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(obj->created_player_id))->Net_FindEntryInTable674268ByFirstDword();
    if (entry == NULL || entry->session_started == 0)
        return 0U;

    obj = g_obj_4b4188;
    g_505e70 = (uint32_t)entry->next_send_seq;
    for (i = 1; i < obj->slot_count; ++i) {
        Net_SendPacket_4334a0(a_505e68, obj->player_id_by_army[i],
                  (uint32_t)obj->send_packet_flags);
        obj = g_obj_4b4188;
    }

    entry->next_send_seq = (int32_t)((uint32_t)entry->next_send_seq + 1U);
    tick = get_tick_count();
    obj = g_obj_4b4188;
    obj->field_0x2cc = (int32_t)tick;
    g_505e6c = 0x14U;
    ((struct NetQueue *)(&g_6101d0_queue))->NetQueue_GetCount_432790();
    return 1U;
}

/* 0x425330 */
void Msg425330::Net_AppendMsgToSendBuffer(void)
{
    struct Msg425330 * msg = this;
    AM_TRACE(0x425330);
    if (g_obj_4b4188->direct_play_interface == NULL)
        return;
    while (1) {
        struct NetConnection *o = g_obj_4b4188;
        if (o->net_session_active == 0 || (uint32_t)o->slot_count < 2)
            return;
        Nop_434890();
        int32_t r = (int32_t)((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry((int32_t)OBJID_ARMY_PLUS1(msg->object_id) - 1);
        if (msg->object_id != 0 && r >= 0 && r <= 3)
            msg->object_id = (msg->object_id & ~0x1c000000u) | ((uint32_t)(r + 1) << 26);
        uint32_t len = msg->msg_len;
        if (len + g_505e6c < (uint32_t)g_obj_4b4188->packet_size_limit) {
            memcpy(g_505e68_buf + g_505e6c, msg, len);
            g_505e6c += len;
            if (g_505e6c + len >= (uint32_t)g_obj_4b4188->send_payload_limit)
                ((struct ObjUntyped *)(0))->Net_SendPacketToPeers();
            return;
        }
        while (((struct ObjUntyped *)(0))->Net_SendPacketToPeers() == 0)
            ;
        if (g_obj_4b4188->direct_play_interface == NULL)
            return;
    }
}

/* 0x425440 */
uint32_t AM_FASTCALL Net_DispatchPacketSubMessages(struct NetConnection *conn, uint32_t arg_2)
{
    AM_TRACE(0x425440);

    struct NetConnection *esi = conn;
    int32_t ebp = esi->field_0x004;
    int32_t ebx = Obj4b4188_FindNonLocalPlayerSlot((int32_t)arg_2);
    struct ObjectMsg *edi = (struct ObjectMsg *)&esi->field_0x014;
    uint32_t eax = ((struct ObjUntyped *)((void *)esi))->Buf_XorChecksumDwords();

    if (eax != 0) {
        eax = (uint32_t)(uintptr_t)g_obj_4b4188;
        g_obj_4b4188->bad_checksum_count_by_army[ebx]++;
    }

    if ((uint32_t)ebp <= 0x14u) {
        return eax;
    }

    eax = (eax & 0xffff0000u) | edi->length;
    if ((uint16_t)eax == 0) {
        return eax;
    }

    for (;;) {
        eax &= 0xffffu;
        if ((int32_t)eax >= ebp) {
            return eax;
        }

        NetMsg_DispatchOnKindBits(edi, (uint32_t)ebx, esi->field_0x008);

        uint32_t len = edi->length;
        ebp = (int32_t)((uint32_t)ebp - len);
        edi = (struct ObjectMsg *)((char *)edi + len);
        esi->field_0x004 = ebp;

        eax = (uint32_t)ebp;
        if (eax <= 0x14u) {
            return eax;
        }

        eax = (eax & 0xffff0000u) | edi->length;
        if ((uint16_t)eax == 0) {
            return eax;
        }
    }
}

/* 0x4254c0 */
uint32_t AM_FASTCALL Net_SendPacket1_4254c0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4254c0);
    struct Game * game;
    game = g_game;
    int32_t field_0x068;
    field_0x068 = game->net_role;
    if (field_0x068 == 0) {
        goto	end;
    }
    struct NetConnection * obj;
    obj = g_obj_4b4188;
    int32_t field_0x284;
    field_0x284 = obj->net_session_active;
    if (field_0x284 == 0) {
        goto	end;
    }
    g_505e58 = arg_1;
    g_505e5c = arg_2;
    Net_SendPacket_4334a0(a_505e50, 0, 1);
end:
    return 0;
}

/* 0x425500 */
uint32_t AM_FASTCALL Net_ApplyPlayerSlotFlagsMessage(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x425500);
    struct NetConnection * edi;
    edi = (struct NetConnection *)arg_1;
    uint32_t esi;
    esi = Obj4b4188_FindNonLocalPlayerSlot(arg_2);
    uint8_t al;
    al = (uint8_t)edi->field_0x00c;

    if ((al & 0x8) == 0) {
        goto	loc_42558e;
    }

    uint32_t eax;
    eax = edi->field_0x008;
    if (eax != 0) {
        if (esi == 1) {
            ((struct Game *)(g_game))->Game_SetFlags(0x10);
        }
        if (esi == 2) {
            ((struct Game *)(g_game))->Game_SetFlags(0x20);
        }
        if (esi == 3) {
            ((struct Game *)(g_game))->Game_SetFlags(0x40);
        }
        goto	loc_42558e;
    }

    if (esi == 1) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x10);
    }
    if (esi == 2) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x20);
    }
    if (esi == 3) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x40);
    }

loc_42558e:
    uint32_t ah_val;
    ah_val = (uint32_t)(edi->field_0x00c >> 8);
    if ((ah_val & 0x40) == 0) {
        goto	loc_425622;
    }

    eax = edi->field_0x008;
    if (eax == 0) {
        if (esi == 1) {
            ((struct Game *)(g_game))->Game_ClearFlags(0x8000);
        }
        if (esi == 2) {
            ((struct Game *)(g_game))->Game_ClearFlags(0x10000);
        }
        if (esi == 3) {
            ((struct Game *)(g_game))->Game_ClearFlags(0x20000);
        }
        goto	loc_425622;
    }

    if (esi == 1) {
        ((struct Game *)(g_game))->Game_SetFlags(0x8000);
    }
    if (esi == 2) {
        ((struct Game *)(g_game))->Game_SetFlags(0x10000);
    }
    if (esi == 3) {
        ((struct Game *)(g_game))->Game_SetFlags(0x20000);
    }

loc_425622:
    return 0;
}

/* 0x425630 */
void ObjUntyped::Obj4b4188_StoreSlotAndSendPacket_425630(void)
{
    uint32_t arg_1 = (uint32_t)this;
    int32_t slot;
    int32_t i;

    AM_TRACE(0x425630);
    slot = Obj4b4188_FindNonLocalPlayerSlot(g_obj_4b4188->created_player_id);
    g_obj_4b4188->army_ready_state[slot] = arg_1;
    g_505e30 = arg_1;
    Net_SendPacket_4334a0(a_505e28, 0, 1U);
    if (g_obj_4b4188->is_host != 0) {
        for (i = 0; i < g_obj_4b4188->slot_count; i++) {
            if (g_obj_4b4188->player_id_by_army[i] != -1 &&
                g_obj_4b4188->army_ready_state[i] == 0U) {
                return;
            }
        }
        Net_SendPacket_4334a0(a_5077a0, 0, 1U);
        ((struct Game *)(g_game))->GameState_SetSubState(1);
    }
}

/* 0x4256c0 */
uint32_t Game_EnterPlaySubState_4256c0(void)
{
    AM_TRACE(0x4256c0);
    ((struct Game *)(g_game))->GameState_SetSubState(1);
    return 0;
}

/* 0x4256d0 */
uint32_t AM_FASTCALL Net_StorePlayerFlagAndSendWhenAllSet(struct Msg424e30 *msg, uint32_t army_id)
{
    struct NetConnection *obj;
    int32_t slot;
    int32_t count;
    int32_t i;
    uint32_t *ptr;

    AM_TRACE(0x4256d0);
    slot = Obj4b4188_FindNonLocalPlayerSlot((int32_t)army_id);
    g_obj_4b4188->army_ready_state[slot] = msg->player_flag;
    obj = g_obj_4b4188;
    if (obj->is_host == 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    if (msg->player_flag == 0) {
        if (((struct Game *)(g_game))->Game_GetState() == 3) {
            ((struct ObjUntyped *)(1))->Net_SnapshotPlayerInfoAndSend();
        }
        obj = g_obj_4b4188;
    }
    if (obj->is_host == 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    count = obj->slot_count;
    if (count > 0) {
        ptr = &obj->army_ready_state[0];
        i = 0;
        do {
            if (ptr[-0x6c / 4] != 0xffffffffU && *ptr == 0U) {
                return (uint32_t)(uintptr_t)ptr;
            }
            i++;
            ptr++;
        } while (i < count);
    }
    Net_SendPacket_4334a0(a_5077a0, 0, 1U);
    ((struct Game *)(g_game))->GameState_SetSubState(1);
    return 0;
}

/* 0x425780 */
uint32_t Net_SendPacket_SetSubState_425780(void)
{
    AM_TRACE(0x425780);
    struct NetConnection *connection = g_obj_4b4188;
    if (connection->is_host == 0) {
        return (uint32_t)(uintptr_t)connection;
    }

    int32_t count = connection->slot_count;
    for (int32_t i = 0; i < count; ++i) {
        if (connection->player_id_by_army[i] != -1 &&
            connection->army_ready_state[i] == 0U) {
            return (uint32_t)(uintptr_t)&connection->army_ready_state[i];
        }
    }

    Net_SendPacket_4334a0(a_5077a0, 0, 1U);
    ((struct Game *)(g_game))->GameState_SetSubState(1);
    return 0;
}

/* 0x4257e0 */
uint32_t AM_STDCALL Net_CountPlayersCallback_4257e0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x4257e0);
    g_507380 = g_507380 + 1;
    return 1;
}

/* 0x425800 */
uint32_t Net_EnumPlayersWithCallback(void)
{
    AM_TRACE(0x425800);
    struct NetConnection *connection = g_obj_4b4188;

    g_507380 = 0;
    struct DirectPlaySessionDesc *desc = connection->field_0x290_desc;
    return Net_EnumPlayers((uint32_t)(uintptr_t)&desc->field_0x008,
                           (uint32_t)(uintptr_t)Net_CountPlayersCallback_4257e0,
                           (uint32_t)(uintptr_t)desc, 0);
}

/* 0x425830 */
uint32_t ObjUntyped::Net_AddSlotEntry_425830(int32_t army_id, uint32_t arg2, int32_t msg_arg, uint32_t arg4, uint32_t arg5)
{
    uint32_t ecx_arg = (uint32_t)this;
    AM_TRACE(0x425830);
    struct NetPlayerEnumEntry *msg = (struct NetPlayerEnumEntry *)(uintptr_t)msg_arg;
    const char *src = msg->text;
    size_t length = strlen(src) + 1;
    size_t words = length >> 2;
    size_t bytes = length & 3;
    char *dst;
    uint32_t index;

    (void)ecx_arg;
    (void)arg2;
    (void)arg4;
    (void)arg5;

    if (army_id == g_obj_4b4188->created_player_id) {
        g_obj_4b4188->field_0x240 = army_id;
        dst = (char *)(g_obj_4b4188->field_0x250);
        memcpy(dst, src, words * 4);
        memcpy(dst + words * 4, src + words * 4, bytes);
        return 1;
    }

    index = g_507380;
    g_obj_4b4188->player_id_by_army[index] = army_id;
    g_obj_4b4188->army_slots[index] = index;
    if ((int32_t)index < g_obj_4b4188->slot_count)
        ((struct NetConnection *)(g_obj_4b4188))->StoreOneInDwordArrayAt4ByIndex_427470(index);
    ((struct ObjUntyped *)(army_id))->Table674268_AddEntry();

    dst = g_obj_4b4188->army_name_buffers[index];
    memcpy(dst, src, words * 4);
    memcpy(dst + words * 4, src + words * 4, bytes);
    g_507380 = index + 1;
    return 1;
}

/* 0x425910 */
uint32_t Net_QuerySessionAndEnumPlayers(void)
{
    AM_TRACE(0x425910);
    ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_QueryIntoGrowableBuffer();
    g_507380 = 1;
    g_obj_4b4188->field_0x240 = g_obj_4b4188->created_player_id;
    g_obj_4b4188->field_0x218 = ((struct NetConnection *)g_obj_4b4188->session_desc_buffer)->field_0x02c - 1;
    g_obj_4b4188->slot_count = ((struct NetConnection *)g_obj_4b4188->session_desc_buffer)->field_0x02c;
#if defined(_MSC_VER)
    union { uint32_t (ObjUntyped::*method)(int32_t, uint32_t, int32_t, uint32_t, uint32_t); uint32_t address; } callback;
    callback.method = &ObjUntyped::Net_AddSlotEntry_425830;
    Net_EnumPlayers((uint32_t)g_obj_4b4188->session_desc_buffer + 8, callback.address, (uint32_t)g_obj_4b4188->session_desc_buffer, 0);
#else
    Net_EnumPlayers((uint32_t)g_obj_4b4188->session_desc_buffer + 8, (uint32_t)am_fnaddr_of(&ObjUntyped::Net_AddSlotEntry_425830), (uint32_t)g_obj_4b4188->session_desc_buffer, 0);
#endif
    return 0;
}

/* 0x425980 */
uint32_t Net_UpdateSessionDescAndSendTrackedPacket(void)
{
    struct NetConnection *obj = g_obj_4b4188;
    struct DirectPlaySessionDesc *desc;

    AM_TRACE(0x425980);
    if (obj->is_host == 0)
        return (uint32_t)(uintptr_t)obj;

    g_5078d8 = (uint32_t)obj->slot_count;
    g_5078dc = (uint32_t)obj->created_player_id;
    g_storedTimeSeconds = lib_time(NULL);
    g_5079a0 = g_storedTimeSeconds;
    ((struct ObjUntyped *)(1))->Lobby_UpdateRule();
    ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_QueryIntoGrowableBuffer();
    desc = g_obj_4b4188->field_0x290_desc;
    desc->field_0x004 |= 0x21U;
    ((struct NetConnection *)(g_obj_4b4188))->Net_SetSessionDesc((uint32_t)(uintptr_t)desc, 0);
    return ((struct NetConnection *)(g_obj_4b4188))->Net_SendTracked(0, 1, (uint32_t)(uintptr_t)&g_5078d0, g_5078d4);
}

/* 0x425a10 */
uint32_t ObjUntyped::Net_SnapshotPlayerInfoAndSend(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x425a10);
    struct NetPlayerSlotsMsg *msg = (struct NetPlayerSlotsMsg *)a_5077a8;
    uint32_t count;
    int i;

    if (g_obj_4b4188->is_host == 0) {
        return 0;
    }
    msg->clear_army_values_arg = arg_1;
    if (arg_1 != 0) {
        for (i = 1; i < g_obj_4b4188->slot_count; i++) {
            g_obj_4b4188->field_0x2bc_by_army[i] = 0;
        }
    }
    strcpy(msg->field_0x018, g_game->string_5c.data);
    strcpy(msg->map_name, g_game->map_name.data);
    msg->map_header_checksum = g_game->map_header_checksum;
    msg->expected_rule_file_checksum = g_game->expected_rule_file_checksum;
    msg->slot_count = g_obj_4b4188->slot_count;
    msg->sender_player_id = g_obj_4b4188->created_player_id;
    count = (uint32_t)g_obj_4b4188->slot_count;
    if (count < 2) {
        return count;
    }
    for (i = 0; i < 4; i++) {
        struct Msg425c30Entry *entry = &msg->entries[i];
        entry->player_id = g_obj_4b4188->player_id_by_army[i];
        entry->army_slot = g_obj_4b4188->army_slots[i];
        entry->field_0x008 = 0;
        strcpy(entry->army_name, g_obj_4b4188->army_name_buffers[i]);
    }
    return (uint32_t)Net_SendPacket_4334a0(msg, 0, 1);
}

/* 0x425b50 */
uint32_t ObjUntyped::Lobby_CheckAndPostMessage(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x425b50);
    struct NetConnection *obj = g_obj_4b4188;
    uint32_t ecx = obj->is_host;
    uint32_t ebx = 1;
    uint32_t edi = 1;

    if (ecx == 0) {
        ((struct ObjUntyped *)(edi))->Lobby_UpdateRule();
        g_storedTimeSeconds = arg_1 + 0xd0;
        if (edi < obj->slot_count) {
            uint32_t esi = 0x244;
            do {
                uint32_t eax = ((struct ObjUntyped *)(*(uint32_t *)(obj + esi)))->Packet506b68_SendWithCode();
                if (eax != 0) {
                    ebx = 0;
                }
                int32_t eax2 = ((struct ObjUntyped *)(*(int32_t *)(obj + esi)))->Net_FindEntryInTable674268ByFirstDword();
                if (eax2 == 0) {
                    int32_t eax3 = ((struct ObjUntyped *)(*(int32_t *)(obj + esi)))->Table674268_AddEntry();
                    if (eax3 == 0) {
                        ebx = 0;
                    }
                }
                edi++;
                esi += 4;
            } while (edi < obj->slot_count);
        }
        if (ebx != 0) {
            imp_PostMessageA((void *)(g_main_wnd->hwnd), 0x469, 0, 0);
            return 0;
        }
        ((struct NetConnection *)(obj))->Obj4b4188_QueryIntoGrowableBuffer();
        Net_EnumPlayersWithCallback();
        ((struct ObjUntyped *)(0x17))->LoadAndFormatString();
        ((struct ObjUntyped *)(0))->Game_ClearFlag8AndSetState3_464ae0();
    }
    return 0;
}

/* 0x425c30 */
uint32_t ObjUntyped::NetMsg_StorePlayerSlotsFromMessage(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x425c30);
    const struct NetPlayerSlotsMsg *msg = (const struct NetPlayerSlotsMsg *)(uintptr_t)arg_1;
    int slot;
    int i;
    int state;

    if (g_obj_4b4188->is_host != 0) {
        return (uint32_t)(uintptr_t)g_obj_4b4188;
    }

    g_obj_4b4188->host_player_created = msg->sender_player_id;
    ((struct ObjUntyped *)(&g_game->string_5c))->CString_AssignSz(msg->field_0x018);
    ((struct ObjUntyped *)(&g_game->map_name))->CString_AssignSz(msg->map_name);
    g_game->map_header_checksum = msg->map_header_checksum;
    g_game->expected_rule_file_checksum = msg->expected_rule_file_checksum;
    g_obj_4b4188->slot_count = msg->slot_count;

    slot = 1;
    for (i = 0; i < 4; i++) {
        const struct Msg425c30Entry *entry = &msg->entries[i];

        if (entry->player_id == g_obj_4b4188->created_player_id) {
            g_obj_4b4188->player_id_by_army[0] = entry->player_id;
            g_obj_4b4188->army_slots[0] = entry->army_slot;
            strcpy(g_obj_4b4188->army_name_buffers[0], entry->army_name);
        } else {
            if (slot >= 4) {
                break;
            }
            g_obj_4b4188->player_id_by_army[slot] = entry->player_id;
            g_obj_4b4188->army_slots[slot] = entry->army_slot;
            if (slot < g_obj_4b4188->slot_count) {
                ((struct NetConnection *)(g_obj_4b4188))->StoreOneInDwordArrayAt4ByIndex_427470(slot);
            }
            strcpy(g_obj_4b4188->army_name_buffers[slot], entry->army_name);
            if (((struct ObjUntyped *)(g_obj_4b4188->player_id_by_army[slot]))->Net_FindEntryInTable674268ByFirstDword() == 0) {
                ((struct ObjUntyped *)(g_obj_4b4188->player_id_by_army[slot]))->Table674268_AddEntry();
            }
            slot++;
        }
    }

    if (g_obj_4b4188->field_0x240 == 0 || g_obj_4b4188->field_0x240 == -1) {
        g_obj_4b4188->field_0x240 = g_obj_4b4188->created_player_id;
    }

    state = ((struct Game *)(g_game))->Game_GetState();
    if (state != 3) {
        return (uint32_t)state;
    }
    return Lobby_CheckFocusUpdate();
}

/* 0x425df0 */
uint32_t ObjUntyped::Packet506b68_SendWithCode(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x425df0);
    struct NetConnection *edx = g_obj_4b4188;
    g_506b70 = arg_1;
    if (edx->is_host != 0) {
        return 0;
    }
    g_506b78 = g_4d80e8;
    g_506b7c = g_4d80ec;
    if (edx->host_player_created != 0) {
        return Net_SendPacket_4334a0(a_506b68, 1, 0);
    }
    return arg_1;
}

/* 0x425e50 */
uint32_t AM_FASTCALL SetNonLocalPlayerSlotFlagByMsgValue_425e50(int32_t arg_1, uint32_t arg_2)
{
    uint32_t result;
    struct Message {
        int32_t field_0x000;
        int32_t field_0x004;
        uint32_t field_0x008;
    } *param;

    AM_TRACE(0x425e50);
    if (g_obj_4b4188->is_host == 0) {
        return 0;
    }

    result = Obj4b4188_FindNonLocalPlayerSlot((int32_t)arg_2);
    param = (struct Message *)(uintptr_t)(uint32_t)arg_1;
    if (param->field_0x008 <= 5U) {
        switch (param->field_0x008) {
        case 0:
            g_obj_4b4188->field_0x2bc_by_army[result] = 1U;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            g_obj_4b4188->field_0x2bc_by_army[result] = 0U;
            break;
        }
    }
    return result;
}

/* 0x425ec0 */
uint32_t ObjUntyped::g_507ac0_SetAndSendPacketIfNet_425ec0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x425ec0);
    g_507ac0 = arg_1;
    if (g_obj_4b4188->host_player_created != 0) {
        Net_SendPacket_4334a0(a_507ab8, 0, 1);
    }
    return 0;
}

/* 0x425ef0 */
uint32_t AM_FASTCALL Net_HandleSlotMsgAsHost_425ef0(struct Msg424e30 *msg, uint32_t arg_2)
{
    uint32_t result;

    AM_TRACE(0x425ef0);
    result = (uint32_t)(uintptr_t)msg;
    if (g_obj_4b4188->is_host != 0) {
        if (((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_SetSlots_426fe0(arg_2, (int32_t)msg->player_flag) != 0xffffffffU) {
            ((struct ObjUntyped *)(0))->Net_SnapshotPlayerInfoAndSend();
        }
        result = Obj6a5944_GetStateIndex();
        if (result == 5U) {
            result = Lobby_RefreshOnFocus();
        }
    }
    return result;
}

/* 0x425f30 */
uint32_t ObjUntyped::Net_StoreMsgValuesInTable674268Entry(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x425f30);
    struct NetConnection *self_ = (struct NetConnection *)arg_1;
    int32_t *ptr = (int32_t *)a_4b4188;
    int32_t val_280 = ptr[0x280 / 4];

    if (val_280 == 0) {
        ptr[0x2f0 / 4] = self_->field_0x008;
        int32_t ret = ((struct ObjUntyped *)((int32_t)a_4b4188))->Net_FindEntryInTable674268ByFirstDword();
        if (ret != 0) {
            ((int32_t *)ret)[0xb0 / 4] = self_->field_0x00c;
            ((int32_t *)ret)[0xb4 / 4] = self_->field_0x010;
        }
    }
    return 0;
}

/* 0x425f80 */
void Net_PostMessage46cToWindow_425f80(void)
{
    uint32_t flags;
    struct NetConnection *obj;
    uint32_t tick;
    int32_t i;
    uint32_t mask;
    BOOL (WINAPI *post_message)(HWND, UINT, WPARAM, LPARAM);

    AM_TRACE(0x425f80);
    flags = ((struct Game *)(g_game))->Game_GetFlags();
    if (flags == 0 || (flags & 0x38000U) != 0 ||
        (flags & 0x70U) != 0 || (flags & 0x1c00U) == 0) {
        return;
    }

    obj = g_obj_4b4188;
    if (obj->is_host == 0) {
        return;
    }

    tick = imp_GetTickCount();
    obj = g_obj_4b4188;
    if (obj->slot_count <= 1) {
        return;
    }

    post_message = imp_PostMessageA;
    mask = 0x400U;
    for (i = 1; i < obj->slot_count; ++i) {
        int32_t id = obj->player_id_by_army[i];
        if (id == -1) {
            continue;
        }

        if (tick - obj->last_receive_tick_by_army[i] > 0x7530U &&
            (mask & flags) != 0) {
            if (obj->field_0x2f4 != 0 &&
                tick - g_505d18 > 0x7530U) {
                g_505d18 = tick;
            }
            if (obj->timeout_message_enabled != 0) {
                post_message((HWND)(uintptr_t)g_mainFrameWnd, 0x46c,
                             (WPARAM)(uint32_t)id, 0);
                obj = g_obj_4b4188;
            }
        }
        mask <<= 1;
    }
}

/* 0x426090 */
uint32_t Net_InitGlobalAndRegisterAtexit_426090(void)
{
    AM_TRACE(0x426090);
    Net_InitGlobal_4260a0();
    return Net_Atexit_4260b0();
}

/* 0x4260a0 */
uint32_t Net_InitGlobal_4260a0(void)
{
    AM_TRACE(0x4260a0);
    return ((struct ObjUntyped *)(a_507ac8))->Net_Init();
}

/* 0x4260b0 */
uint32_t Net_Atexit_4260b0(void)
{
    AM_TRACE(0x4260b0);

    return (uint32_t)crt_atexit((void (__cdecl *)(void))Net_ResetAndCloseKey);
}

/* 0x4260c0 */
uint32_t Net_ResetAndCloseKey(void)
{
    AM_TRACE(0x4260c0);
    struct NetConnection *obj = (struct NetConnection *)a_507ac8;
    int i;

    for (i = 0; i < 4; i++) {
        lib_free(obj->army_name_buffers[i]);
    }
    ((struct ObjUntyped *)(obj))->Net_Reset();
    Net_StopReceiveThread();
    obj->net_session_active = 0;
    obj->local_player_created = 0;
    return (uint32_t)RegCloseKey((HKEY)(uintptr_t)obj->registry_key_handle);
}

/* 0x4260d0 */
int32_t ObjUntyped::Net_Init(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4260d0);

    struct NetConnection *obj = (struct NetConnection *)arg_1;
    uint32_t now;
    int32_t i;

    Net_StartReceiveThread();
    Net_InitPacketDescriptors();
    now = imp_GetTickCount();

    obj->direct_play_interface = 0;
    obj->direct_play_lobby_interface = 0;

    for (i = 0; i < 4; i++) {
        obj->army_slot_used_by_army[i] = 0;
        obj->army_ready_state[i] = 0;
        obj->army_slots[i] = i;
        obj->bad_checksum_count_by_army[i] = 0;
        obj->player_id_by_army[i] = 0;
        obj->unanswered_send_count_by_army[i] = 0;
        obj->field_0x270_by_army[i] = 0;
        obj->last_receive_tick_by_army[i] = now;
        obj->army_name_buffers[i] = (char *)lib_malloc(0x20);
        memset(obj->army_name_buffers[i], 0, 0x20);
        strcpy(obj->army_name_buffers[i], s_4b41dc);
    }

    obj->field_0x2cc = now;
    obj->field_0x018 = 0;
    obj->field_0x014 = 0;
    obj->packet_size_limit = 0x400;

    ((struct NetConnection *)(obj))->Obj4b4188_ResetTimers_4271e0();

    imp_RegCreateKeyExA(HKEY_LOCAL_MACHINE, s_4b41b8, 0, NULL, 0, KEY_ALL_ACCESS, NULL,
                        (PHKEY)&obj->registry_key_handle, (LPDWORD)&obj->registry_key_disposition);

    obj->application_guid = a_4a0be0;
    obj->slot_count = 1;
    obj->host_player_created = 0;
    obj->is_host = 0;
    obj->net_session_active = 0;
    obj->local_player_created = 0;
    obj->send_packet_flags = 0;
    obj->lobby_connect_started = 0;
    obj->connected = 0;
    obj->field_0x2f4 = 0;
    obj->field_0x2f8 = 1;
    obj->timeout_message_enabled = 1;
    obj->min_send_interval_ms = 100;
    obj->max_send_interval_ms = 0x3e8;
    obj->send_payload_limit = 0x3e4;

    Nop_434870();

    return (int32_t)obj;
}

typedef uint32_t (AM_STDCALL *fn_426290_method_t)(void *object);

struct fn_426290_vtable {
    void *slot_0[4];
    fn_426290_method_t method_4;
};

/* 0x426290 */
uint32_t Net_CloseDirectPlay(void)
{
    void *object;

    AM_TRACE(0x426290);
    object = g_obj_4b4188->direct_play_interface;
    if (object == NULL)
        return 0x80004005u;

    return (*(struct fn_426290_vtable **)object)->method_4(object);
}

typedef uint32_t (AM_STDCALL *fn_4262b0_query_t)(void *, void *, void *);
struct fn_4262b0_vtable {
    void *slot_0[38];
    fn_4262b0_query_t query;
};

/* 0x4262b0 */
void * NetConnection::Net_CreateDirectPlay(int32_t arg_2)
{
    struct NetConnection * self_ = this;
    uint32_t result;

    AM_TRACE(0x4262b0);
    if (self_->direct_play_interface != NULL)
        ((struct ObjUntyped *)(self_))->Net_Reset();

    result = (uint32_t)imp_CoCreateInstance(
#ifdef __cplusplus
        *(const CLSID *)a_4a1ae0, NULL, 1, *(const IID *)a_4a1af0,
        &self_->direct_play_interface);
#else
        a_4a1ae0, NULL, 1, a_4a1af0, &self_->direct_play_interface);
#endif
    if (result == 0 && arg_2 != 0) {
        struct fn_4262b0_vtable *vtable;

        vtable = *(struct fn_4262b0_vtable **)self_->direct_play_interface;
        result = vtable->query(self_->direct_play_interface,
                               (void *)(uintptr_t)(uint32_t)arg_2, NULL);
        if (result == 0)
            ((struct ObjUntyped *)((int32_t)(uintptr_t)self_))->Net_GetCapsAndSetPacketLimits_4266f0();
    }
    return (void *)(uintptr_t)result;
}

/* 0x426310 */
uint32_t ObjUntyped::Net_CreateDirectPlayLobby(void *out)
{
    uint32_t unused_ecx = (uint32_t)this;
    AM_TRACE(0x426310);
    (void)unused_ecx;
    void *obj = NULL;
#ifdef __cplusplus
    HRESULT hr = imp_CoCreateInstance(*(const CLSID *)a_4a1b00, NULL, CLSCTX_INPROC_SERVER, *(const IID *)a_4a1b10, &obj);
#else
    HRESULT hr = imp_CoCreateInstance((REFCLSID)a_4a1b00, NULL, CLSCTX_INPROC_SERVER, (REFIID)a_4a1b10, &obj);
#endif
    *(void **)out = obj;
    return (uint32_t)hr;
}

/* 0x426340 */
int32_t NetConnection::Net_CreatePlayerAndRegister(uint32_t arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x426340);

    uint32_t var1;
    int32_t  result;
    uint32_t dpname[4];

    var1 = (arg_3 == 0) ? g_6771ac : (uint32_t)arg_3;

    result = 0x80004005;
    dpname[0] = 0x10;
    dpname[1] = 0;
    dpname[2] = arg_2;
    dpname[3] = 0;

    if (g_obj_4b4188->direct_play_interface != NULL) {
        void **vtbl = *(void ***)g_obj_4b4188->direct_play_interface;
        typedef int32_t (WINAPI *CreatePlayerFn)(void *, int32_t *, void *, uint32_t, uint32_t, uint32_t, uint32_t);
        result = ((CreatePlayerFn)vtbl[6])(g_obj_4b4188->direct_play_interface, &arg_1->created_player_id,
                                           dpname, var1, arg_4, arg_5, 0);
    }

    if (result == 0) {
        if (arg_1->is_host != 0) {
            arg_1->host_player_created = 1;
        }
        if (arg_1->is_host == 0) {
            g_obj_4b4188->slot_count += 1;
        }
    }

    g_obj_4b4188->field_0x240 = arg_1->created_player_id;
    g_obj_4b4188->local_player_created = 1;
    g_obj_4b4188->net_session_active = 1;

    ((struct ObjUntyped *)(g_obj_4b4188->created_player_id))->Table674268_AddEntry();

    return result;
}

typedef uint32_t (WINAPI *DP_OpenFn)(void *, struct DirectPlaySessionDesc *, uint32_t);

/* 0x426430 */
uint32_t AM_STDCALL Net_CreateSession_426430(char *arg_1)
{
    struct DirectPlaySessionDesc desc;
    struct NetConnection *obj;
    uint32_t result = 0x80004005U;

    AM_TRACE(0x426430);
    memset(&desc, 0, sizeof(desc));

    desc.session_name_a = arg_1;
    obj = g_obj_4b4188;
    desc.size = 0x50U;
    desc.field_0x004 = 4U;
    desc.max_players = 4U;
    desc.army_slots = obj->field_0x218;

    if (obj->application_guid != NULL) {
        const uint32_t *guid = (const uint32_t *)obj->application_guid;
        desc.guid_application[0] = guid[0];
        desc.guid_application[1] = guid[1];
        desc.guid_application[2] = guid[2];
        desc.guid_application[3] = guid[3];
    }

    if (obj->direct_play_interface != NULL) {
        void *dp = obj->direct_play_interface;
        void **vtbl = *(void ***)dp;
        result = ((DP_OpenFn)vtbl[24])(dp, &desc, 2U);
    }

    return result;
}

/* 0x4264c0 */
uint32_t Net_HasDirectPlayInterface(void)
{
    AM_TRACE(0x4264c0);
    if (g_obj_4b4188->direct_play_interface != 0) {
        return 1;
    }
    return 0;
}

typedef uint32_t (AM_STDCALL *DP_DestroyPlayerFn)(void *, uint32_t);

/* 0x4264e0 */
uint32_t NetConnection::Net_DestroyPlayerAndClearId(void)
{
    struct NetConnection * arg_1 = this;
    uint32_t result = 0x80004005U;
    void *dp;

    AM_TRACE(0x4264e0);
    dp = arg_1->direct_play_interface;
    if (dp != NULL) {
        uint32_t player_id = (uint32_t)arg_1->created_player_id;
        void **vtbl = *(void ***)dp;
        result = ((DP_DestroyPlayerFn)vtbl[9])(dp, player_id);
    }

    arg_1->created_player_id = 0;
    g_obj_4b4188->net_session_active = 0;
    return result;
}

typedef uint32_t (AM_STDCALL *DP_EnumPlayersFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t);

/* 0x426520 */
uint32_t AM_STDCALL Net_EnumPlayers(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    void *dp;

    AM_TRACE(0x426520);
    dp = g_obj_4b4188->direct_play_interface;
    if (dp == NULL) {
        return 0x80004005U;
    }

    return ((DP_EnumPlayersFn)(*(void ***)dp)[12])(dp, arg_1, arg_2, arg_3, arg_4);
}

/* 0x426560 */
uint32_t NetConnection::Net_EnumSessions_426560(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x426560);

    uint32_t loc_50[0x14];
    uint32_t i;
    for (i = 0; i < 0x14; i++) {
        loc_50[i] = 0;
    }

    uint32_t result = 0x80004005;
    void **field_23c = (void **)arg_1->application_guid;
    if (field_23c != NULL) {
        loc_50[0] = 0x50;
        loc_50[6] = (uint32_t)field_23c[0];
        loc_50[7] = (uint32_t)field_23c[1];
        loc_50[8] = (uint32_t)field_23c[2];
        loc_50[9] = (uint32_t)field_23c[3];
    }

    void **field_294 = (void **)arg_1->direct_play_interface;
    if (field_294 != NULL) {
        void **vtable = (void **)*field_294;
        result = ((uint32_t (__stdcall *)(void *, void *, uint32_t, uint32_t, uint32_t, uint32_t))vtable[0x34 / 4])(field_294, loc_50, arg_2, arg_3, arg_4, arg_5);
    }

    return result;
}

/* 0x4265e0 */
uint32_t NetConnection::NetConnection_EnumConnections_4265e0(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    struct NetConnection * self_ = this;
    uint32_t result;
    void *session;

    AM_TRACE(0x4265e0);
    result = (uint32_t)E_FAIL;
    session = self_->direct_play_interface;
    if (session != NULL) {
        result = (uint32_t)IDirectPlay3_EnumConnections(
            (IDirectPlay3 *)session,
            (LPCGUID)self_->application_guid,
            (LPDPENUMCONNECTIONSCALLBACK)(uintptr_t)arg_3,
            (LPVOID)(uintptr_t)arg_4,
            (DWORD)arg_5);
    }
    return result;
}

typedef int32_t (AM_STDCALL *fn_426630_get_t)(void *, uint32_t, void **);
struct fn_426630_vtable {
    void *slot_0[22];
    fn_426630_get_t get;
};

/* 0x426630 */
int32_t NetConnection::Obj4b4188_QueryIntoGrowableBuffer(void)
{
    struct NetConnection * self_ = this;
    void *loc_0 = self_;
    void *session;
    struct fn_426630_vtable *vtable;
    int32_t result = (int32_t)0x80004005U;

    AM_TRACE(0x426630);
    if (self_->session_desc_buffer != NULL) {
        lib_free(self_->session_desc_buffer);
        self_->session_desc_buffer = NULL;
    }

    session = self_->direct_play_interface;
    if (session != NULL) {
        vtable = *(struct fn_426630_vtable **)session;
        result = vtable->get(session, 0, &loc_0);
        if (result == (int32_t)0x8877001eU) {
            self_->session_desc_buffer = (void *)(uintptr_t)lib_malloc((uint32_t)(uintptr_t)loc_0);
            if (self_->session_desc_buffer == NULL)
                return (int32_t)0x8007000eU;

            vtable = *(struct fn_426630_vtable **)session;
            return vtable->get(
                session, (uint32_t)(uintptr_t)self_->session_desc_buffer, &loc_0);
        }
    }
    return result;
}

/* 0x4266c0 */
uint32_t NetConnection::Net_SetSessionDesc(uint32_t a2, uint32_t a3)
{
    struct NetConnection * self_ = this;
    void *target;
    void **methods;

    AM_TRACE(0x4266c0);
    target = self_->direct_play_interface;
    if (target == NULL)
        return 0x80004005u;

    methods = *(void ***)target;
    return ((uint32_t (AM_STDCALL *)(void *, uint32_t, uint32_t))methods[31])(target, a2, a3);
}

/* 0x4266f0 */
uint32_t ObjUntyped::Net_GetCapsAndSetPacketLimits_4266f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4266f0);
    struct NetConnection *connection = (struct NetConnection *)(uintptr_t)arg_1;
    uint32_t result;
    uint32_t payload_limit;

    if (connection->direct_play_interface == NULL)
        return E_FAIL;

    g_obj_4b4188->direct_play_caps = sizeof(DPCAPS);
    result = IDirectPlay3_GetCaps((IDirectPlay3 *)connection->direct_play_interface,
                                 (DPCAPS *)&g_obj_4b4188->direct_play_caps, 0);

    if ((uint32_t)g_obj_4b4188->caps_max_buffer_size < 0x400u)
        g_obj_4b4188->packet_size_limit = g_obj_4b4188->caps_max_buffer_size;

    payload_limit = (uint32_t)g_obj_4b4188->caps_max_buffer_size - 0x14u;
    if (payload_limit < (uint32_t)g_obj_4b4188->send_payload_limit)
        g_obj_4b4188->send_payload_limit = (int32_t)payload_limit;

    return result;
}

/* 0x426770 */
int32_t NetConnection::Net_OpenSessionJoin(void *arg_2)
{
    struct NetConnection * self_ = this;
    AM_TRACE(0x426770);
    DPSESSIONDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    if (arg_2 != NULL)
        memcpy(&desc.guidInstance, arg_2, sizeof(desc.guidInstance));
    if (self_->application_guid != NULL)
        memcpy(&desc.guidApplication, self_->application_guid, sizeof(desc.guidApplication));

    IDirectPlay2 *direct_play = (IDirectPlay2 *)self_->direct_play_interface;
    if (direct_play == NULL)
        return E_FAIL;

    int32_t result = IDirectPlay2_Open(direct_play, &desc, DPOPEN_JOIN);
    if (result != 0)
        return result;

    result = ((struct NetConnection *)(self_))->Obj4b4188_QueryIntoGrowableBuffer();
    struct NetConnection *connection = g_obj_4b4188;
    const struct DirectPlaySessionDesc *session = connection->field_0x290_desc;
    if (session->army_slots == 0)
        connection->field_0x218 = session->current_players;
    return result;
}

/* 0x426830 */
int32_t NetConnection::Net_ReceiveTracked(void *from, uint32_t to, uint32_t flags, void *data, void *size)
{
    struct NetConnection * self = this;
    AM_TRACE(0x426830);
    LPDIRECTPLAY3 direct_play = (struct IDirectPlay3 *)(self->direct_play_interface);
    DWORD *data_size = (unsigned long *)(size);

    if (direct_play == NULL) {
        return E_FAIL;
    }
    HRESULT result = IDirectPlay3_Receive(direct_play, (LPDPID)from, (LPDPID)to, flags,
                                         data, data_size);
    if (result != 0) {
        return result;
    }

    self->received_size_ring_buffer[self->field_0x018] = *data_size;
    self->total_received_bytes = (int32_t)((uint32_t)self->total_received_bytes + *data_size);
    self->received_packet_count = (int32_t)((uint32_t)self->received_packet_count + 1U);
    if (*data_size > (uint32_t)self->max_received_size) {
        self->max_received_size = (int32_t)*data_size;
    }

    uint32_t tick = imp_GetTickCount();
    self->received_tick_ring_buffer[self->field_0x018] = tick;
    uint32_t next = (uint32_t)self->field_0x018 + 1U;
    self->field_0x018 = next < 30U ? (int32_t)next : 0;

    int32_t slot = Obj4b4188_FindNonLocalPlayerSlot((int32_t)*(DPID *)from);
    if (*(uint32_t *)data == 0xb) {
        self->unanswered_send_count_by_army[slot] = 0;
    }
    self->last_receive_tick_by_army[slot] = tick;

    uint32_t bit = 0x400;
    for (int32_t i = 1; i < g_obj_4b4188->slot_count; i++) {
        if (g_obj_4b4188->player_id_by_army[i] != -1) {
            if (self->unanswered_send_count_by_army[i] < 15U) {
                ((struct Game *)(g_game))->Game_ClearFlags(bit);
            }
            bit <<= 1;
        }
    }

    if (((struct NetQueue *)(&g_6101d0_queue))->NetQueue_GetCount_432790() > 300 && (((struct Game *)(g_game))->Game_GetFlags() & 0x2000U)) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x2000);
    }
    return result;
}

/* 0x426990 */
uint32_t ObjUntyped::Net_Reset(void)
{
    struct Obj4b4188 * obj_arg = (struct Obj4b4188 *)this;
    AM_TRACE(0x426990);
    struct NetConnection *this_ = (struct NetConnection *)obj_arg;
    uint32_t result = 0x80004005;

    if (this_->direct_play_interface != NULL) {
        if (this_->session_desc_buffer != NULL) {
            lib_free(this_->session_desc_buffer);
            this_->session_desc_buffer = NULL;
        }
        if (this_->lobby_connection_settings != NULL) {
            lib_free(this_->lobby_connection_settings);
            this_->lobby_connection_settings = NULL;
        }
        result = IDirectPlay3_Release((LPDIRECTPLAY3)this_->direct_play_interface);
        this_->direct_play_interface = NULL;
        this_->net_session_active = 0;
        this_->slot_count = 1;
        this_->host_player_created = 0;

        for (int32_t i = 0; i < 4; ++i) {
            this_->army_slot_used_by_army[i] = 0;
            this_->army_ready_state[i] = 0;
            this_->army_slots[i] = i;
            this_->bad_checksum_count_by_army[i] = 0;
            if (i > 0 && this_->player_id_by_army[i] != 0)
                ((struct ObjUntyped *)(this_->player_id_by_army[i]))->Net_RemovePlayer();
            this_->player_id_by_army[i] = 0;
            this_->unanswered_send_count_by_army[i] = 0;
            this_->field_0x270_by_army[i] = 0;
            this_->last_receive_tick_by_army[i] = imp_GetTickCount();

            const char *src = s_4b41dc;
            char *dst = this_->army_name_buffers[i];
            for (;;) {
                char c = *src++;
                *dst++ = c;
                if (c == '\0')
                    break;
            }
        }

        ((struct ObjUntyped *)(this_->created_player_id))->Net_RemovePlayer();
        this_->created_player_id = 0;
    }

    if (this_->direct_play_lobby_interface != NULL) {
        result = IDirectPlayLobby_Release((LPDIRECTPLAYLOBBY)this_->direct_play_lobby_interface);
        this_->direct_play_lobby_interface = NULL;
    }

    ((struct Game *)(g_game))->Game_ClearFlags(0x39c70);
    g_6771c8 = 0;

    return result;
}

typedef uint32_t (WINAPI *DP_SendFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

/* 0x426ae0 */
uint32_t NetConnection::Net_SendTracked(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    struct NetConnection * arg_1 = this;
    uint32_t result = 0x80004005U;

    AM_TRACE(0x426ae0);
    if (arg_1->direct_play_interface != NULL) {
        uint32_t tick;
        uint32_t next_idx;
        void *dp;
        void **vtbl;
        int32_t i;
        uint32_t flag;

        tick = imp_GetTickCount();
        arg_1->tick_ring[arg_1->field_0x014] = tick;
        arg_1->sent_size_ring_buffer[arg_1->field_0x014] = arg_5;
        arg_1->total_sent_bytes = (int32_t)((uint32_t)arg_1->total_sent_bytes + arg_5);
        arg_1->sent_packet_count++;
        if (arg_5 > (uint32_t)arg_1->max_sent_size) {
            arg_1->max_sent_size = (int32_t)arg_5;
        }
        next_idx = (uint32_t)arg_1->field_0x014 + 1U;
        arg_1->field_0x014 = (int32_t)next_idx;
        if (next_idx >= 30U) {
            arg_1->field_0x014 = 0;
        }

        dp = arg_1->direct_play_interface;
        vtbl = *(void ***)dp;
        result = ((DP_SendFn)vtbl[26])(dp, (uint32_t)arg_1->created_player_id,
                                       arg_2, arg_3, arg_4, arg_5);

        flag = 0x400U;
        for (i = 1; i < g_obj_4b4188->slot_count; i++) {
            if (arg_1->player_id_by_army[i] != -1) {
                uint32_t cnt = arg_1->unanswered_send_count_by_army[i] + 1U;
                arg_1->unanswered_send_count_by_army[i] = cnt;
                if (cnt > 30U) {
                    if ((((struct Game *)(g_game))->Game_GetFlags() & flag) == 0U) {
                        ((struct Game *)(g_game))->Game_SetFlags(flag);
                    }
                }
                flag <<= 1;
            }
        }
    }
    return result;
}

/* 0x426be0 */
uint32_t NetConnection::fn_426be0(uint32_t a2, uint32_t a3, uint32_t a4)
{
    struct NetConnection * self_ = this;
    void *session;
    void *entry;
    void **methods;

    AM_TRACE(0x426be0);
    session = self_->direct_play_interface;
    if (session == NULL)
        return 0x80004005u;

    entry = (void *)(uintptr_t)self_->player_id_by_army[a2];
    methods = *(void ***)session;
    return ((uint32_t (AM_STDCALL *)(void *, void *, uint32_t, uint32_t))methods[21])(session, entry, a3, a4);
}

/* 0x426c10 */
uint32_t NetConnection::fn_426c10(void)
{
    struct NetConnection * self_ = this;
    AM_TRACE(0x426c10);
    return self_->direct_play_interface != 0;
}

typedef uint32_t (AM_STDCALL *ComReleaseFn)(void *);

/* 0x426c20 */
uint32_t NetConnection::Obj_FreeBufferAndReleaseInterface(void)
{
    struct NetConnection * self = this;
    uint32_t result = 0x80004005U;
    void *buf;
    void *obj;

    AM_TRACE(0x426c20);

    buf = self->lobby_connection_settings;
    if (buf != NULL) {
        lib_free(buf);
        self->lobby_connection_settings = NULL;
    }

    obj = self->direct_play_lobby_interface;
    if (obj != NULL) {
        void **vtbl = *(void ***)obj;
        result = ((ComReleaseFn)vtbl[2])(obj);
        self->direct_play_lobby_interface = NULL;
    }

    return result;
}

/* 0x426c70 */
uint32_t NetConnection::Net_ConnectFromLobby(void)
{
    struct NetConnection * this_ = this;
    AM_TRACE(0x426c70);
    DWORD size = 0x800;
    IDirectPlay2 *connected;
    DPCAPS caps;
    HRESULT hr;

    this_->lobby_connect_started = 1;
    if ((int32_t)((struct ObjUntyped *)((uint32_t)this_))->Net_CreateDirectPlayLobby(&this_->direct_play_lobby_interface) < 0)
        return 0;

    this_->lobby_connection_settings = (void *)lib_malloc(size);
    if (this_->lobby_connection_settings == NULL)
        return 0;

    hr = IDirectPlayLobby_GetConnectionSettings((IDirectPlayLobby *)g_obj_4b4188->direct_play_lobby_interface, 0,
                                                this_->lobby_connection_settings, &size);
    if (hr < 0) {
        if (hr == DPERR_NOTLOBBIED && this_->direct_play_lobby_interface != NULL) {
            IDirectPlayLobby_Release((IDirectPlayLobby *)this_->direct_play_lobby_interface);
            this_->direct_play_lobby_interface = NULL;
            if (this_->lobby_connection_settings != NULL) {
                lib_free(this_->lobby_connection_settings);
                this_->lobby_connection_settings = NULL;
            }
        }
        return 0;
    }

    ((DPLCONNECTION *)this_->lobby_connection_settings)->lpSessionDesc->dwUser1 = 1;
    ((DPLCONNECTION *)this_->lobby_connection_settings)->lpSessionDesc->dwUser2 = 2;
    ((DPLCONNECTION *)this_->lobby_connection_settings)->lpSessionDesc->dwUser3 = 3;
    ((DPLCONNECTION *)this_->lobby_connection_settings)->lpSessionDesc->dwUser4 = 4;
    ((DPLCONNECTION *)this_->lobby_connection_settings)->lpSessionDesc->dwMaxPlayers = 4;

    if (IDirectPlayLobby_SetConnectionSettings((IDirectPlayLobby *)g_obj_4b4188->direct_play_lobby_interface, 0, 0,
                                               (DPLCONNECTION *)this_->lobby_connection_settings) < 0)
        return 0;

    if (IDirectPlayLobby_Connect((IDirectPlayLobby *)g_obj_4b4188->direct_play_lobby_interface, 0, &connected,
                                 NULL) < 0)
        return 0;

    if (connected != NULL) {
#ifdef __cplusplus
        hr = IDirectPlay2_QueryInterface(connected, *(const IID *)a_4a1af0, (void **)&this_->direct_play_interface);
#else
        hr = IDirectPlay2_QueryInterface(connected, (REFIID)a_4a1af0, (void **)&this_->direct_play_interface);
#endif
        IDirectPlay2_Release(connected);
        if (hr < 0)
            return 0;
    }

    g_obj_4b4188->send_blocked = 0;
    caps.dwSize = sizeof(caps);
    IDirectPlay3_GetCaps((IDirectPlay3 *)g_obj_4b4188->direct_play_interface, &caps, 0);
    g_obj_4b4188->is_host = (caps.dwFlags & DPCAPS_ISHOST) != 0;

    if (((struct NetConnection *)(g_obj_4b4188))->Net_CreatePlayerAndRegister((uint32_t)((DPLCONNECTION *)this_->lobby_connection_settings)->lpPlayerName->lpszShortNameA, 0, 0, 0) < 0)
        return 0;

    g_obj_4b4188->connected = 1;
    Obj4b4188_SetField2a8To1_426ee0();
    if (g_obj_4b4188->is_host == 0) {
        Net_QuerySessionAndEnumPlayers();
        return 1;
    }

    strcpy((char *)g_obj_4b4188->field_0x250,
           ((DPLCONNECTION *)this_->lobby_connection_settings)->lpPlayerName->lpszShortNameA);
    return 1;
}

/* 0x426ee0 */
uint32_t Obj4b4188_SetField2a8To1_426ee0(void)
{
    AM_TRACE(0x426ee0);
    g_obj_4b4188->local_player_created = 1;
    return 0;
}

/* 0x426ef0 */
uint32_t GetObj4b4188Field2a8_426ef0(void)
{
    AM_TRACE(0x426ef0);
    return g_obj_4b4188->local_player_created;
}

/* 0x426f00 */
uint32_t NetConnection::Net_ResetConnection_426f00(void)
{
    struct NetConnection * self_ = this;
    AM_TRACE(0x426f00);
    g_obj_4b4188->local_player_created = 0;
    return ((struct ObjUntyped *)(self_))->Net_Reset();
}
