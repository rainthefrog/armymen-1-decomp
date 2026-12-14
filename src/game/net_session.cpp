#include <windows.h>
#include <math.h>
#include <dplay.h>
#include <string.h>
#include <dplobby.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x424ce0 */
uint32_t Net_InitPacketHeaders(void)
{
    g_rosterPacketType = 8;
    g_startPlayPacketLength = 8;
    g_unknownPacketType1 = 1;
    g_unknownPacketLength1 = 0x404;
    g_unknownPacketType2 = 2;
    g_unknownPacketLength2 = 0x10;
    g_textPacketType = 3;
    g_textPacketLength = 0x108;
    g_unknownPacketType4 = 4;
    g_unknownPacketLength4 = 0x10;
    g_sessionStartPacketType = 5;
    g_sessionStartPacketLength = 0xd4;
    g_rosterPacketLength = 0x128;
    g_gameFlagsPacketType = 6;
    g_gameFlagsPacketLength = 0x10;
    g_readyPacketType = 7;
    g_readyPacketLength = 0xc;
    g_ruleResponsePacketType = 0xf;
    g_ruleResponsePacketLength = 0x18;
    g_slotRequestPacketType = 9;
    g_slotRequestPacketLength = 0xc;
    g_startPlayPacketType = 10;
    g_unknownPacketType13 = 0xd;
    g_unknownPacketLength13 = 0x10c;
    g_pendingBatchType = 0xb;
    g_pendingBatchLength = 0x400;
    g_batchPacketType = 0xb;
    g_batchPacketLength = 0x14;
    g_unknownPacketType11 = 0xb;
    g_unknownPacketLength11 = 0x14;
    g_immediateResendPacket = 0xb;
    g_immediateResendPacketLength = 0x400;
    g_resendRequestPacket = 0xc;
    g_replyPacketLength = 0x10;
    g_unknownReplyPacketWord1 = 0x10;
    g_unknownReplyPacketWord2 = 0x14;
    return 0;
}

/* 0x424e20 */
uint32_t NetSession_ReturnZero(void)
{
    return 0;
}

/* 0x424e30 */
uint32_t ObjUntyped::Net_DispatchPacket(uint32_t lookup_player_id, uint32_t sender_player_id)
{
    void * packet = (void *)this;
    struct Action {
        uint32_t message_type;
        uint32_t padding_0x004;
        uint32_t payload;
    } *action = (struct Action *)packet;
    uint32_t type_index = action->message_type - 1U;

    if (type_index > 0xeU) {
        return type_index;
    }

    switch (type_index) {
    case 0:
        g_unknownPacketPayloadWord = action->payload;
        g_receivedPacketChecksum = ((struct ObjUntyped *)(packet))->Net_ComputePacketChecksum();
        return g_receivedPacketChecksum;
    case 1:
    case 3:
    case 11:
    case 12:
        return type_index;
    case 2:
        if (((struct Game *)(g_game))->GetState() != 3) {
            return Dashboard_AppendText((char *)((uint32_t)(uintptr_t)&action->payload));
        }
        return ((struct ObjUntyped *)((char *)&action->payload))->Lobby_AppendChatLine();
    case 4:
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)packet))->Lobby_HandleSessionStart();
    case 5:
        return Net_ApplyPeerGameFlags((int32_t)(uintptr_t)packet, sender_player_id);
    case 6:
        return Net_ApplyPeerReadyState((struct PlayerControlMessage *)((int32_t)(uintptr_t)packet), sender_player_id);
    case 7:
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)packet))->Net_ApplyPlayerRoster();
    case 8:
        if (g_netConnection->is_host == 0) {
            return 0;
        }
        return Net_ApplySlotRequest((struct PlayerControlMessage *)((int32_t)(uintptr_t)packet), sender_player_id);
    case 9:
        return Game_EnterPlaySubstate();
    case 10: {
        int32_t player_record;

        Net_DispatchBatchMessages((struct NetConnection *)((int32_t)(uintptr_t)packet), sender_player_id);
        player_record = ((struct ObjUntyped *)((int32_t)lookup_player_id))->Net_FindPlayerRecord();
        return Net_ClearReceiveSequenceMark((struct NetPlayerRecord *)(player_record), action->payload);
    }
    case 13:
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)packet))->Net_ApplySendSettings();
    case 14:
        return Net_ApplyRuleResponse((int32_t)(uintptr_t)packet, sender_player_id);
    default:
        return type_index;
    }
}

/* 0x424f80 */
uint32_t Net_ShutdownSession(void)
{
    struct NetConnection *obj = g_netConnection;
    if (obj->direct_play != 0 && obj->local_player_id != 0 && obj->local_player_id != 0xffffffff) {
        ((struct NetConnection *)(obj))->Net_DestroyLocalPlayer();
    }
    Net_CloseDirectPlay();
    return (uint32_t)((struct ObjUntyped *)(obj))->Net_ResetSession();
}

/* 0x424fc0 */
uint32_t ObjUntyped::Net_HandleSystemMessage(uint32_t a2, uint32_t a3)
{
    void * system_message = (void *)this;

    struct SystemMessage *msg = (struct SystemMessage *)(system_message);
    struct DirectPlaySessionDescriptor *desc;
    DWORD (WINAPI *get_tick_count)(void);
    DWORD receive_tick;
    DWORD delay_start;
    uint32_t type = msg->message_type;
    uint32_t host_flag;
    size_t army_name_length;
    int32_t slot_index;

    (void)a2;
    (void)a3;

    switch (type) {
    case 3:
        if (g_netConnection->is_host == 0) {
            ((struct ObjUntyped *)(msg->id))->Net_RegisterPlayer();
            return Lobby_RefreshFocusedClientScreen();
        }
        for (slot_index = 1; slot_index < 4; slot_index++) {
            if (g_netConnection->player_ids[slot_index] == -1)
                Net_RemoveAndCompactSlot(g_netConnection->player_ids[slot_index]);
        }
        g_netConnection->local_slot_player_id = g_netConnection->local_player_id;
        g_netConnection->player_ids[g_netConnection->slot_count] = msg->id;
        ((struct NetConnection *)(g_netConnection))->Net_MarkSlotOccupied(g_netConnection->slot_count);
        army_name_length = strlen(msg->army_name);
        if ((int32_t)army_name_length < 32) {
            memcpy(g_netConnection->player_names[g_netConnection->slot_count],
                   msg->army_name, army_name_length + 1);
        }
        get_tick_count = imp_GetTickCount;
        receive_tick = get_tick_count();
        g_netConnection->last_receive_ticks[g_netConnection->slot_count] = receive_tick;
        g_netConnection->rule_ack_flags[g_netConnection->slot_count] = 0;
        g_netConnection->slot_count++;
        if ((uint32_t)g_netConnection->slot_count >= 4) {
            ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
            desc = g_netConnection->session_descriptor;
            desc->session_flags |= 0x21;
            ((struct NetConnection *)(g_netConnection))->Net_SetSessionDescriptor((uint32_t)desc, 0);
        }
        ((struct ObjUntyped *)(msg->id))->Net_RegisterPlayer();
        if (Screen_GetStateIndex() == 5)
            Lobby_RefreshFocusedHostScreen();
        delay_start = get_tick_count();
        while (get_tick_count() - delay_start < 1000)
            ;
        ((struct ObjUntyped *)(1))->Net_BroadcastPlayerRoster();
        return imp_PostMessageA((HWND)g_mainFrameWindow, 0x468, msg->id, (LPARAM)msg);
    case 5:
        return imp_PostMessageA((HWND)g_mainFrameWindow, 0x46c, msg->id, (LPARAM)msg);
    case 0x31:
        return ((struct ObjUntyped *)(0x2e))->Net_ShowResourceError();
    case 0x101:
        return imp_PostMessageA((HWND)g_mainFrameWindow, 0x46d, 0, 0);
    case 0x104:
        host_flag = g_netConnection->is_host;
        if (host_flag == 0)
            return ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
        return host_flag;
    default:
        return type - (type > 0x31 ? 0x104 : 5);
    }
}

/* 0x425200 */
uint32_t Dialog_CreateNetworkDialog(void)
{
    return (unsigned int)(imp_CreateDialogParamA((void *)(g_moduleHandle), (LPCSTR)0x72, (void *)(g_mainFrameWindow), (DLGPROC)0, 0));
}

/* 0x425220 */
uint32_t ObjUntyped::Net_BroadcastBatch(void)
{
    int32_t minimum_payload = (int32_t)this;
    struct NetConnection *obj;
    struct NetPlayerRecord *entry;
    int32_t payload_length;
    uint32_t elapsed_ticks;
    uint32_t current_tick;
    int32_t slot_index;
    DWORD (WINAPI *get_tick_count)(void);

    obj = g_netConnection;
    if (obj->session_active == 0 || (uint32_t)obj->slot_count < 2U)
        return 1U;

    payload_length = (int32_t)(g_batchPacketLength - 0x14U);
    get_tick_count = imp_GetTickCount;
    current_tick = get_tick_count();
    obj = g_netConnection;
    elapsed_ticks = current_tick - (uint32_t)obj->last_broadcast_tick;
    if ((payload_length < minimum_payload || elapsed_ticks <= (uint32_t)obj->min_send_interval) &&
        elapsed_ticks <= (uint32_t)obj->max_send_interval_ms &&
        payload_length <= obj->send_payload_limit)
        return 0U;

    entry = (struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(obj->local_player_id))->Net_FindPlayerRecord();
    if (entry == NULL || entry->session_started == 0)
        return 0U;

    obj = g_netConnection;
    g_batchPacketSequence = (uint32_t)entry->next_send_sequence;
    for (slot_index = 1; slot_index < obj->slot_count; ++slot_index) {
        Net_SendPacket(g_batchPacket, obj->player_ids[slot_index],
                  (uint32_t)obj->send_packet_flags);
        obj = g_netConnection;
    }

    entry->next_send_sequence = (int32_t)((uint32_t)entry->next_send_sequence + 1U);
    current_tick = get_tick_count();
    obj = g_netConnection;
    obj->last_broadcast_tick = (int32_t)current_tick;
    g_batchPacketLength = 0x14U;
    ((struct NetQueue *)(&g_packetQueue))->GetCount();
    return 1U;
}

/* 0x425330 */
void Message425330::Net_AppendBatchMessage(void)
{
    struct Message425330 * object_message = this;
    if (g_netConnection->direct_play == NULL)
        return;
    while (1) {
        struct NetConnection *o = g_netConnection;
        if (o->session_active == 0 || (uint32_t)o->slot_count < 2)
            return;
        NetPacketQueue_Nop5();
        int32_t mapped_army = (int32_t)((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy((int32_t)OBJID_ARMY_PLUS1(object_message->object_id) - 1);
        if (object_message->object_id != 0 && mapped_army >= 0 && mapped_army <= 3)
            object_message->object_id = (object_message->object_id & ~OBJID_ARMY_BITS_U) | ((uint32_t)(mapped_army + 1) << OBJID_ARMY_SHIFT);
        uint32_t message_length = object_message->length;
        if (message_length + g_batchPacketLength < (uint32_t)g_netConnection->packet_size_limit) {
            memcpy(g_batchPacketBytes + g_batchPacketLength, object_message, message_length);
            g_batchPacketLength += message_length;
            if (g_batchPacketLength + message_length >= (uint32_t)g_netConnection->send_payload_limit)
                ((struct ObjUntyped *)(0))->Net_BroadcastBatch();
            return;
        }
        while (((struct ObjUntyped *)(0))->Net_BroadcastBatch() == 0)
            ;
        if (g_netConnection->direct_play == NULL)
            return;
    }
}

/* 0x425440 */
uint32_t AM_FASTCALL Net_DispatchBatchMessages(struct NetConnection *batch_packet, uint32_t sender_player_id)
{

    struct NetConnection *esi = batch_packet;
    int32_t remaining_length = esi->following_word;
    int32_t sender_slot = Net_FindRemotePlayerSlot((int32_t)sender_player_id);
    struct ObjectMessage *edi = (struct ObjectMessage *)&esi->send_ring_index;
    uint32_t dispatch_result = ((struct ObjUntyped *)((void *)esi))->Net_ComputePacketChecksum();

    if (dispatch_result != 0) {
        dispatch_result = (uint32_t)(uintptr_t)g_netConnection;
        g_netConnection->checksum_failure_counts[sender_slot]++;
    }

    if ((uint32_t)remaining_length <= 0x14u) {
        return dispatch_result;
    }

    dispatch_result = (dispatch_result & 0xffff0000u) | edi->length;
    if ((uint16_t)dispatch_result == 0) {
        return dispatch_result;
    }

    for (;;) {
        dispatch_result &= 0xffffu;
        if ((int32_t)dispatch_result >= remaining_length) {
            return dispatch_result;
        }

        NetMessage_DispatchOnTypeBits(edi, (uint32_t)sender_slot, esi->header_height_word);

        uint32_t message_length = edi->length;
        remaining_length = (int32_t)((uint32_t)remaining_length - message_length);
        edi = (struct ObjectMessage *)((char *)edi + message_length);
        esi->following_word = remaining_length;

        dispatch_result = (uint32_t)remaining_length;
        if (dispatch_result <= 0x14u) {
            return dispatch_result;
        }

        dispatch_result = (dispatch_result & 0xffff0000u) | edi->length;
        if ((uint16_t)dispatch_result == 0) {
            return dispatch_result;
        }
    }
}

/* 0x4254c0 */
uint32_t AM_FASTCALL Net_BroadcastGameFlags(uint32_t flag_state, uint32_t flag_mask)
{
    struct Game * game;
    game = g_game;
    int32_t network_role;
    network_role = game->network_role;
    if (network_role == 0) {
        goto	end;
    }
    struct NetConnection * obj;
    obj = g_netConnection;
    int32_t session_active;
    session_active = obj->session_active;
    if (session_active == 0) {
        goto	end;
    }
    g_gameFlagsPacketState = flag_state;
    g_gameFlagsPacketMask = flag_mask;
    Net_SendPacket(g_gameFlagsPacket, 0, 1);
end:
    return 0;
}

/* 0x425500 */
uint32_t AM_FASTCALL Net_ApplyPeerGameFlags(int32_t flag_message, uint32_t sender_player_id)
{
    struct NetConnection * edi;
    edi = (struct NetConnection *)flag_message;
    uint32_t sender_slot;
    sender_slot = Net_FindRemotePlayerSlot(sender_player_id);
    uint8_t low_mask;
    low_mask = (uint8_t)edi->map_object_cell_alias;

    if ((low_mask & 0x8) == 0) {
        goto	check_cell_alias_flags;
    }

    uint32_t flag_state;
    flag_state = edi->header_height_word;
    if (flag_state != 0) {
        if (sender_slot == 1) {
            ((struct Game *)(g_game))->SetFlags(0x10);
        }
        if (sender_slot == 2) {
            ((struct Game *)(g_game))->SetFlags(0x20);
        }
        if (sender_slot == 3) {
            ((struct Game *)(g_game))->SetFlags(0x40);
        }
        goto	check_cell_alias_flags;
    }

    if (sender_slot == 1) {
        ((struct Game *)(g_game))->ClearFlags(0x10);
    }
    if (sender_slot == 2) {
        ((struct Game *)(g_game))->ClearFlags(0x20);
    }
    if (sender_slot == 3) {
        ((struct Game *)(g_game))->ClearFlags(0x40);
    }

check_cell_alias_flags:
    uint32_t high_mask;
    high_mask = (uint32_t)(edi->map_object_cell_alias >> 8);
    if ((high_mask & 0x40) == 0) {
        goto	done;
    }

    flag_state = edi->header_height_word;
    if (flag_state == 0) {
        if (sender_slot == 1) {
            ((struct Game *)(g_game))->ClearFlags(0x8000);
        }
        if (sender_slot == 2) {
            ((struct Game *)(g_game))->ClearFlags(0x10000);
        }
        if (sender_slot == 3) {
            ((struct Game *)(g_game))->ClearFlags(0x20000);
        }
        goto	done;
    }

    if (sender_slot == 1) {
        ((struct Game *)(g_game))->SetFlags(0x8000);
    }
    if (sender_slot == 2) {
        ((struct Game *)(g_game))->SetFlags(0x10000);
    }
    if (sender_slot == 3) {
        ((struct Game *)(g_game))->SetFlags(0x20000);
    }

done:
    return 0;
}

/* 0x425630 */
void ObjUntyped::Net_BroadcastReadyState(void)
{
    uint32_t ready_state = (uint32_t)this;
    int32_t own_slot;
    int32_t slot_index;

    own_slot = Net_FindRemotePlayerSlot(g_netConnection->local_player_id);
    g_netConnection->player_ready[own_slot] = ready_state;
    g_readyPacketState = ready_state;
    Net_SendPacket(g_readyPacket, 0, 1U);
    if (g_netConnection->is_host != 0) {
        for (slot_index = 0; slot_index < g_netConnection->slot_count; slot_index++) {
            if (g_netConnection->player_ids[slot_index] != -1 &&
                g_netConnection->player_ready[slot_index] == 0U) {
                return;
            }
        }
        Net_SendPacket(g_startPlayPacket, 0, 1U);
        ((struct Game *)(g_game))->SetSubstate(PLAY_SUB_STATE);
    }
}

/* 0x4256c0 */
uint32_t Game_EnterPlaySubstate(void)
{
    ((struct Game *)(g_game))->SetSubstate(PLAY_SUB_STATE);
    return 0;
}

/* 0x4256d0 */
uint32_t AM_FASTCALL Net_ApplyPeerReadyState(struct PlayerControlMessage *ready_message, uint32_t sender_player_id)
{
    struct NetConnection *obj;
    int32_t sender_slot;
    int32_t count;
    int32_t slot_index;
    uint32_t *ready_state_ptr;

    sender_slot = Net_FindRemotePlayerSlot((int32_t)sender_player_id);
    g_netConnection->player_ready[sender_slot] = ready_message->player_flag;
    obj = g_netConnection;
    if (obj->is_host == 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    if (ready_message->player_flag == 0) {
        if (((struct Game *)(g_game))->GetState() == 3) {
            ((struct ObjUntyped *)(1))->Net_BroadcastPlayerRoster();
        }
        obj = g_netConnection;
    }
    if (obj->is_host == 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    count = obj->slot_count;
    if (count > 0) {
        ready_state_ptr = &obj->player_ready[0];
        slot_index = 0;
        do {
            if (ready_state_ptr[-0x6c / 4] != 0xffffffffU && *ready_state_ptr == 0U) {
                return (uint32_t)(uintptr_t)ready_state_ptr;
            }
            slot_index++;
            ready_state_ptr++;
        } while (slot_index < count);
    }
    Net_SendPacket(g_startPlayPacket, 0, 1U);
    ((struct Game *)(g_game))->SetSubstate(PLAY_SUB_STATE);
    return 0;
}

/* 0x425780 */
uint32_t Net_StartPlayWhenReady(void)
{
    struct NetConnection *connection = g_netConnection;
    if (connection->is_host == 0) {
        return (uint32_t)(uintptr_t)connection;
    }

    int32_t count = connection->slot_count;
    for (int32_t i = 0; i < count; ++i) {
        if (connection->player_ids[i] != -1 &&
            connection->player_ready[i] == 0U) {
            return (uint32_t)(uintptr_t)&connection->player_ready[i];
        }
    }

    Net_SendPacket(g_startPlayPacket, 0, 1U);
    ((struct Game *)(g_game))->SetSubstate(PLAY_SUB_STATE);
    return 0;
}

/* 0x4257e0 */
uint32_t AM_STDCALL Net_CountEnumeratedPlayer(uint32_t player_id, uint32_t player_type, uint32_t player_name, uint32_t enum_flags, uint32_t context)
{
    g_enumeratedPlayerCount = g_enumeratedPlayerCount + 1;
    return 1;
}

/* 0x425800 */
uint32_t Net_CountSessionPlayers(void)
{
    struct NetConnection *connection = g_netConnection;

    g_enumeratedPlayerCount = 0;
    struct DirectPlaySessionDescriptor *desc = connection->session_descriptor;
    return Net_EnumeratePlayers((uint32_t)(uintptr_t)&desc->instance_guid,
                           (uint32_t)(uintptr_t)Net_CountEnumeratedPlayer,
                           (uint32_t)(uintptr_t)desc, 0);
}

/* 0x425830 */
uint32_t ObjUntyped::Net_RegisterEnumeratedPlayer(int32_t player_id, uint32_t arg2, int32_t enumerated_name, uint32_t arg4, uint32_t arg5)
{
    uint32_t ecx_arg = (uint32_t)this;
    struct PlayerEnumerationName *msg = (struct PlayerEnumerationName *)(uintptr_t)enumerated_name;
    const char *source_name = msg->army_name;
    size_t copy_length = strlen(source_name) + 1;
    size_t word_count = copy_length >> 2;
    size_t trailing_bytes = copy_length & 3;
    char *name_buffer;
    uint32_t slot_index;

    (void)ecx_arg;
    (void)arg2;
    (void)arg4;
    (void)arg5;

    if (player_id == g_netConnection->local_player_id) {
        g_netConnection->local_slot_player_id = player_id;
        name_buffer = (char *)(g_netConnection->local_army_name);
        memcpy(name_buffer, source_name, word_count * 4);
        memcpy(name_buffer + word_count * 4, source_name + word_count * 4, trailing_bytes);
        return 1;
    }

    slot_index = g_enumeratedPlayerCount;
    g_netConnection->player_ids[slot_index] = player_id;
    g_netConnection->army_slots[slot_index] = slot_index;
    if ((int32_t)slot_index < g_netConnection->slot_count)
        ((struct NetConnection *)(g_netConnection))->Net_MarkSlotOccupied(slot_index);
    ((struct ObjUntyped *)(player_id))->Net_RegisterPlayer();

    name_buffer = g_netConnection->player_names[slot_index];
    memcpy(name_buffer, source_name, word_count * 4);
    memcpy(name_buffer + word_count * 4, source_name + word_count * 4, trailing_bytes);
    g_enumeratedPlayerCount = slot_index + 1;
    return 1;
}

/* 0x425910 */
uint32_t Net_RefreshPlayerRoster(void)
{
    ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
    g_enumeratedPlayerCount = 1;
    g_netConnection->local_slot_player_id = g_netConnection->local_player_id;
    g_netConnection->army_by_slot = ((struct NetConnection *)g_netConnection->session_descriptor_buffer)->session_slot_count - 1;
    g_netConnection->slot_count = ((struct NetConnection *)g_netConnection->session_descriptor_buffer)->session_slot_count;
    union { uint32_t (ObjUntyped::*method)(int32_t, uint32_t, int32_t, uint32_t, uint32_t); uint32_t address; } callback;
    callback.method = &ObjUntyped::Net_RegisterEnumeratedPlayer;
    Net_EnumeratePlayers((uint32_t)g_netConnection->session_descriptor_buffer + 8, callback.address, (uint32_t)g_netConnection->session_descriptor_buffer, 0);
    return 0;
}

/* 0x425980 */
uint32_t Net_BroadcastSessionStart(void)
{
    struct NetConnection *obj = g_netConnection;
    struct DirectPlaySessionDescriptor *desc;

    if (obj->is_host == 0)
        return (uint32_t)(uintptr_t)obj;

    g_sessionStartSlotCount = (uint32_t)obj->slot_count;
    g_sessionStartPlayerId = (uint32_t)obj->local_player_id;
    g_sessionStartTime = lib_time(NULL);
    g_sessionStartPacketTime = g_sessionStartTime;
    ((struct ObjUntyped *)(1))->Lobby_ReloadRuleIfChanged();
    ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
    desc = g_netConnection->session_descriptor;
    desc->session_flags |= 0x21U;
    ((struct NetConnection *)(g_netConnection))->Net_SetSessionDescriptor((uint32_t)(uintptr_t)desc, 0);
    return ((struct NetConnection *)(g_netConnection))->Net_SendTrackedPacket(0, 1, (uint32_t)(uintptr_t)&g_sessionStartPacketType, g_sessionStartPacketLength);
}

/* 0x425a10 */
uint32_t ObjUntyped::Net_BroadcastPlayerRoster(void)
{
    int32_t clear_rule_acks = (int32_t)this;
    struct PlayerRosterMessage *msg = (struct PlayerRosterMessage *)g_rosterPacket;
    uint32_t count;
    int slot_index;

    if (g_netConnection->is_host == 0) {
        return 0;
    }
    msg->clear_rule_acks = clear_rule_acks;
    if (clear_rule_acks != 0) {
        for (slot_index = 1; slot_index < g_netConnection->slot_count; slot_index++) {
            g_netConnection->rule_ack_flags[slot_index] = 0;
        }
    }
    strcpy(msg->rule_name, g_game->rule_filename.data);
    strcpy(msg->map_name, g_game->map_filename.data);
    msg->map_header_checksum = g_game->map_header_checksum;
    msg->rule_file_checksum = g_game->expected_rule_checksum;
    msg->slot_count = g_netConnection->slot_count;
    msg->sender_player_id = g_netConnection->local_player_id;
    count = (uint32_t)g_netConnection->slot_count;
    if (count < 2) {
        return count;
    }
    for (slot_index = 0; slot_index < 4; slot_index++) {
        struct PlayerRosterEntry *entry = &msg->roster_entries[slot_index];
        entry->player_id = g_netConnection->player_ids[slot_index];
        entry->army_slot = g_netConnection->army_slots[slot_index];
        entry->unused_008 = 0;
        strcpy(entry->army_name, g_netConnection->player_names[slot_index]);
    }
    return (uint32_t)Net_SendPacket(msg, 0, 1);
}

/* 0x425b50 */
uint32_t ObjUntyped::Lobby_HandleSessionStart(void)
{
    int32_t start_packet = (int32_t)this;
    struct NetConnection *obj = g_netConnection;
    uint32_t host_flag = obj->is_host;
    uint32_t peers_registered = 1;
    uint32_t slot_index = 1;

    if (host_flag == 0) {
        ((struct ObjUntyped *)(slot_index))->Lobby_ReloadRuleIfChanged();
        g_sessionStartTime = start_packet + 0xd0;
        if (slot_index < obj->slot_count) {
            uint32_t player_id_offset = 0x244;
            do {
                uint32_t response_status = ((struct ObjUntyped *)(4))->Net_SendRuleResponse();
                if (response_status != 0) {
                    peers_registered = 0;
                }
                int32_t player_record = ((struct ObjUntyped *)(*(int32_t *)((uint8_t *)obj + player_id_offset)))->Net_FindPlayerRecord();
                if (player_record == 0) {
                    int32_t registration_status = ((struct ObjUntyped *)(*(int32_t *)((uint8_t *)obj + player_id_offset)))->Net_RegisterPlayer();
                    if (registration_status == 0) {
                        peers_registered = 0;
                    }
                }
                slot_index++;
                player_id_offset += 4;
            } while (slot_index < obj->slot_count);
        }
        if (peers_registered != 0) {
            return (uint32_t)imp_PostMessageA((void *)(g_mainFrame->hwnd), 0x469, 0, 0);
        }
        ((struct NetConnection *)(obj))->Net_RefreshSessionDescriptor();
        Net_CountSessionPlayers();
        ((struct ObjUntyped *)(0x17))->Net_ShowResourceError();
        return (uint32_t)((struct ObjUntyped *)(0))->Game_ExitPlay();
    }
    return (uint32_t)obj;
}

/* 0x425c30 */
uint32_t ObjUntyped::Net_ApplyPlayerRoster(void)
{
    int32_t roster_packet = (int32_t)this;
    const struct PlayerRosterMessage *roster_message = (const struct PlayerRosterMessage *)(uintptr_t)roster_packet;
    int remote_slot;
    int roster_index;
    int game_state;

    if (g_netConnection->is_host != 0) {
        return (uint32_t)(uintptr_t)g_netConnection;
    }

    g_netConnection->host_player_token = roster_message->sender_player_id;
    ((struct ObjUntyped *)(&g_game->rule_filename))->CString_AssignSz(roster_message->rule_name);
    ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(roster_message->map_name);
    g_game->map_header_checksum = roster_message->map_header_checksum;
    g_game->expected_rule_checksum = roster_message->rule_file_checksum;
    g_netConnection->slot_count = roster_message->slot_count;

    remote_slot = 1;
    for (roster_index = 0; roster_index < 4; roster_index++) {
        const struct PlayerRosterEntry *roster_entry = &roster_message->roster_entries[roster_index];

        if (roster_entry->player_id == g_netConnection->local_player_id) {
            g_netConnection->player_ids[0] = roster_entry->player_id;
            g_netConnection->army_slots[0] = roster_entry->army_slot;
            strcpy(g_netConnection->player_names[0], roster_entry->army_name);
        } else {
            if (remote_slot >= 4) {
                break;
            }
            g_netConnection->player_ids[remote_slot] = roster_entry->player_id;
            g_netConnection->army_slots[remote_slot] = roster_entry->army_slot;
            if (remote_slot < g_netConnection->slot_count) {
                ((struct NetConnection *)(g_netConnection))->Net_MarkSlotOccupied(remote_slot);
            }
            strcpy(g_netConnection->player_names[remote_slot], roster_entry->army_name);
            if (((struct ObjUntyped *)(g_netConnection->player_ids[remote_slot]))->Net_FindPlayerRecord() == 0) {
                ((struct ObjUntyped *)(g_netConnection->player_ids[remote_slot]))->Net_RegisterPlayer();
            }
            remote_slot++;
        }
    }

    if (g_netConnection->local_slot_player_id == 0 || g_netConnection->local_slot_player_id == -1) {
        g_netConnection->local_slot_player_id = g_netConnection->local_player_id;
    }

    game_state = ((struct Game *)(g_game))->GetState();
    if (game_state != 3) {
        return (uint32_t)game_state;
    }
    return Lobby_RefreshFocusedClientScreen();
}

/* 0x425df0 */
uint32_t ObjUntyped::Net_SendRuleResponse(void)
{
    uint32_t response_code = (uint32_t)this;
    struct NetConnection *edx = g_netConnection;
    g_ruleResponseCode = response_code;
    if (edx->is_host != 0) {
        return 0;
    }
    g_ruleResponsePacketSource0 = g_ruleResponseSource0;
    g_ruleResponsePacketSource1 = g_ruleResponseSource1;
    if (edx->host_player_token != 0) {
        return Net_SendPacket(g_ruleResponsePacketTypeAddress, 1, 0);
    }
    return response_code;
}

/* 0x425e50 */
uint32_t AM_FASTCALL Net_ApplyRuleResponse(int32_t response_packet, uint32_t sender_player_id)
{
    uint32_t sender_slot;
    struct Message {
        int32_t padding_0x000;
        int32_t padding_0x004;
        uint32_t response_code;
    } *param;

    if (g_netConnection->is_host == 0) {
        return 0;
    }

    sender_slot = Net_FindRemotePlayerSlot((int32_t)sender_player_id);
    param = (struct Message *)(uintptr_t)(uint32_t)response_packet;
    if (param->response_code <= 5U) {
        switch (param->response_code) {
        case 0:
            g_netConnection->rule_ack_flags[sender_slot] = 1U;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            g_netConnection->rule_ack_flags[sender_slot] = 0U;
            break;
        }
    }
    return sender_slot;
}

/* 0x425ec0 */
uint32_t ObjUntyped::Net_RequestArmySlot(void)
{
    uint32_t slot_request = (uint32_t)this;
    g_requestedArmySlot = slot_request;
    if (g_netConnection->host_player_token != 0) {
        Net_SendPacket(g_slotRequestPacket, 0, 1);
    }
    return 0;
}

/* 0x425ef0 */
uint32_t AM_FASTCALL Net_ApplySlotRequest(struct PlayerControlMessage *slot_message, uint32_t sender_player_id)
{
    uint32_t lobby_result;

    lobby_result = (uint32_t)(uintptr_t)slot_message;
    if (g_netConnection->is_host != 0) {
        if (((struct NetConnection *)(g_netConnection))->Net_SwapSlotArmies(sender_player_id, (int32_t)slot_message->player_flag) != 0xffffffffU) {
            ((struct ObjUntyped *)(0))->Net_BroadcastPlayerRoster();
        }
        lobby_result = Screen_GetStateIndex();
        if (lobby_result == 5U) {
            lobby_result = Lobby_RefreshFocusedHostScreen();
        }
    }
    return lobby_result;
}

/* 0x425f30 */
uint32_t ObjUntyped::Net_ApplySendSettings(void)
{
    int32_t settings_message = (int32_t)this;
    struct NetConnection *self_ = (struct NetConnection *)settings_message;
    int32_t *connection_address = (int32_t *)g_netConnectionAddress;
    int32_t host_flag = connection_address[0x280 / 4];

    if (host_flag == 0) {
        connection_address[0x2f0 / 4] = self_->header_height_word;
        int32_t player_record = ((struct ObjUntyped *)((int32_t)g_netConnectionAddress))->Net_FindPlayerRecord();
        if (player_record != 0) {
            ((int32_t *)player_record)[0xb0 / 4] = self_->map_object_cell_alias;
            ((int32_t *)player_record)[0xb4 / 4] = self_->linked_record;
        }
    }
    return 0;
}

/* 0x425f80 */
void Net_PostPeerTimeouts(void)
{
    uint32_t game_flags;
    struct NetConnection *obj;
    uint32_t current_tick;
    int32_t slot_index;
    uint32_t timeout_mask;
    BOOL (WINAPI *post_message)(HWND, UINT, WPARAM, LPARAM);

    game_flags = ((struct Game *)(g_game))->GetFlags();
    if (game_flags == 0 || (game_flags & 0x38000U) != 0 ||
        (game_flags & 0x70U) != 0 || (game_flags & 0x1c00U) == 0) {
        return;
    }

    obj = g_netConnection;
    if (obj->is_host == 0) {
        return;
    }

    current_tick = imp_GetTickCount();
    obj = g_netConnection;
    if (obj->slot_count <= 1) {
        return;
    }

    post_message = imp_PostMessageA;
    timeout_mask = 0x400U;
    for (slot_index = 1; slot_index < obj->slot_count; ++slot_index) {
        int32_t player_id = obj->player_ids[slot_index];
        if (player_id == -1) {
            continue;
        }

        if (current_tick - obj->last_receive_ticks[slot_index] > 0x7530U &&
            (timeout_mask & game_flags) != 0) {
            if (obj->timeout_tick_enabled != 0 &&
                current_tick - g_lastTimeoutTick > 0x7530U) {
                g_lastTimeoutTick = current_tick;
            }
            if (obj->timeout_message_enabled != 0) {
                post_message((HWND)(uintptr_t)g_mainFrameWindow, 0x46c,
                             (WPARAM)(uint32_t)player_id, 0);
                obj = g_netConnection;
            }
        }
        timeout_mask <<= 1;
    }
}

/* 0x426090 */
uint32_t Net_InitWithCleanup(void)
{
    Net_InitGlobalConnection();
    return Net_RegisterExitCleanup();
}

/* 0x4260a0 */
uint32_t Net_InitGlobalConnection(void)
{
    return ((struct ObjUntyped *)(g_netConnectionStorage))->Net_InitConnection();
}

/* 0x4260b0 */
uint32_t Net_RegisterExitCleanup(void)
{

    return (uint32_t)crt_atexit((void (__cdecl *)(void))Net_CleanupGlobalConnection);
}

/* 0x4260c0 */
uint32_t Net_CleanupGlobalConnection(void)
{
    struct NetConnection *obj = (struct NetConnection *)g_netConnectionStorage;
    int slot_index;

    for (slot_index = 0; slot_index < 4; slot_index++) {
        lib_free(obj->player_names[slot_index]);
    }
    ((struct ObjUntyped *)(obj))->Net_ResetSession();
    Net_StopReceiveThread();
    obj->session_active = 0;
    obj->local_player_created = 0;
    return (uint32_t)RegCloseKey((HKEY)(uintptr_t)obj->registry_key);
}

/* 0x4260d0 */
int32_t ObjUntyped::Net_InitConnection(void)
{
    int32_t connection_storage = (int32_t)this;

    struct NetConnection *obj = (struct NetConnection *)connection_storage;
    uint32_t initial_tick;
    int32_t slot_index;

    Net_StartReceiveThread();
    Net_InitPacketHeaders();
    initial_tick = imp_GetTickCount();

    obj->direct_play = 0;
    obj->direct_play_lobby = 0;

    for (slot_index = 0; slot_index < 4; slot_index++) {
        obj->occupied_slots[slot_index] = 0;
        obj->player_ready[slot_index] = 0;
        obj->army_slots[slot_index] = slot_index;
        obj->checksum_failure_counts[slot_index] = 0;
        obj->player_ids[slot_index] = 0;
        obj->unanswered_send_count_by_army[slot_index] = 0;
        obj->army_value[slot_index] = 0;
        obj->last_receive_ticks[slot_index] = initial_tick;
        obj->player_names[slot_index] = (char *)lib_malloc(0x20);
        memset(obj->player_names[slot_index], 0, 0x20);
        strcpy(obj->player_names[slot_index], g_defaultArmyName);
    }

    obj->last_broadcast_tick = initial_tick;
    obj->receive_ring_index = 0;
    obj->send_ring_index = 0;
    obj->packet_size_limit = 0x400;

    ((struct NetConnection *)(obj))->Net_ResetPacketStats();

    imp_RegCreateKeyExA(HKEY_LOCAL_MACHINE, g_registrySubkey, 0, NULL, 0, KEY_ALL_ACCESS, NULL,
                        (PHKEY)&obj->registry_key, (LPDWORD)&obj->registry_disposition);

    obj->application_guid = g_applicationGuid;
    obj->slot_count = 1;
    obj->host_player_token = 0;
    obj->is_host = 0;
    obj->session_active = 0;
    obj->local_player_created = 0;
    obj->send_packet_flags = 0;
    obj->lobby_connect_started = 0;
    obj->lobby_connected = 0;
    obj->timeout_tick_enabled = 0;
    obj->unused_2f8 = 1;
    obj->timeout_message_enabled = 1;
    obj->min_send_interval = 100;
    obj->max_send_interval_ms = 0x3e8;
    obj->send_payload_limit = 0x3e4;

    NetPacketQueue_Nop3();

    return (int32_t)obj;
}

typedef uint32_t (AM_STDCALL *Net_CloseDirectPlay_method_t)(void *object);

struct Net_CloseDirectPlay_vtable {
    void *slot_0[4];
    Net_CloseDirectPlay_method_t method_4;
};

/* 0x426290 */
uint32_t Net_CloseDirectPlay(void)
{
    void *object;

    object = g_netConnection->direct_play;
    if (object == NULL)
        return E_FAIL;

    return (*(struct Net_CloseDirectPlay_vtable **)object)->method_4(object);
}

typedef uint32_t (AM_STDCALL *Net_CreateDirectPlay_query_t)(void *, void *, void *);
struct Net_CreateDirectPlay_vtable {
    void *slot_0[38];
    Net_CreateDirectPlay_query_t query;
};

/* 0x4262b0 */
void * NetConnection::Net_CreateDirectPlay(int32_t provider_address)
{
    struct NetConnection * connection = this;
    uint32_t create_status;

    if (connection->direct_play != NULL)
        ((struct ObjUntyped *)(connection))->Net_ResetSession();

    create_status = (uint32_t)imp_CoCreateInstance(
        *(const CLSID *)g_directPlayClassId, NULL, 1, *(const IID *)g_directPlayInterfaceId,
        &connection->direct_play);
    if (create_status == 0 && provider_address != 0) {
        struct Net_CreateDirectPlay_vtable *vtable;

        vtable = *(struct Net_CreateDirectPlay_vtable **)connection->direct_play;
        create_status = vtable->query(connection->direct_play,
                               (void *)(uintptr_t)(uint32_t)provider_address, NULL);
        if (create_status == 0)
            ((struct ObjUntyped *)((int32_t)(uintptr_t)connection))->Net_UpdatePacketLimits();
    }
    return (void *)(uintptr_t)create_status;
}

/* 0x426310 */
uint32_t ObjUntyped::Net_CreateDirectPlayLobby(void *lobby_interface_out)
{
    uint32_t unused_ecx = (uint32_t)this;
    (void)unused_ecx;
    void *lobby_interface = NULL;
    HRESULT create_status = imp_CoCreateInstance(*(const CLSID *)g_directPlayLobbyClassId, NULL, CLSCTX_INPROC_SERVER, *(const IID *)g_directPlayLobbyInterfaceId, &lobby_interface);
    *(void **)lobby_interface_out = lobby_interface;
    return (uint32_t)create_status;
}

/* 0x426340 */
int32_t NetConnection::Net_CreatePlayerAndRegister(uint32_t player_name, int32_t event_handle, uint32_t player_data, uint32_t player_data_size)
{
    struct NetConnection * connection = this;

    uint32_t var1;
    int32_t  result;
    uint32_t dpname[4];

    var1 = (event_handle == 0) ? g_playerReceiveEvent : (uint32_t)event_handle;

    result = E_FAIL;
    dpname[0] = 0x10;
    dpname[1] = 0;
    dpname[2] = player_name;
    dpname[3] = 0;

    if (g_netConnection->direct_play != NULL) {
        void **vtbl = *(void ***)g_netConnection->direct_play;
        typedef int32_t (WINAPI *CreatePlayerFn)(void *, int32_t *, void *, uint32_t, uint32_t, uint32_t, uint32_t);
        result = ((CreatePlayerFn)vtbl[6])(g_netConnection->direct_play, &connection->local_player_id,
                                           dpname, var1, player_data, player_data_size, 0);
    }

    if (result == 0) {
        if (connection->is_host != 0) {
            connection->host_player_token = 1;
        }
        if (connection->is_host == 0) {
            g_netConnection->slot_count += 1;
        }
    }

    g_netConnection->local_slot_player_id = connection->local_player_id;
    g_netConnection->local_player_created = 1;
    g_netConnection->session_active = 1;

    ((struct ObjUntyped *)(g_netConnection->local_player_id))->Net_RegisterPlayer();

    return result;
}

typedef uint32_t (WINAPI *DP_OpenFn)(void *, struct DirectPlaySessionDescriptor *, uint32_t);

/* 0x426430 */
uint32_t AM_STDCALL Net_CreateSession(char *session_name)
{
    struct DirectPlaySessionDescriptor desc;
    struct NetConnection *obj;
    uint32_t open_status = E_FAIL;

    memset(&desc, 0, sizeof(desc));

    desc.session_name_a = session_name;
    obj = g_netConnection;
    desc.descriptor_size = 0x50U;
    desc.session_flags = 4U;
    desc.max_players = 4U;
    desc.army_slots = obj->army_by_slot;

    if (obj->application_guid != NULL) {
        const uint32_t *guid = (const uint32_t *)obj->application_guid;
        desc.guid_application[0] = guid[0];
        desc.guid_application[1] = guid[1];
        desc.guid_application[2] = guid[2];
        desc.guid_application[3] = guid[3];
    }

    if (obj->direct_play != NULL) {
        void *dp = obj->direct_play;
        void **method_table = *(void ***)dp;
        open_status = ((DP_OpenFn)method_table[24])(dp, &desc, 2U);
    }

    return open_status;
}

/* 0x4264c0 */
uint32_t Net_HasGlobalDirectPlay(void)
{
    if (g_netConnection->direct_play != 0) {
        return 1;
    }
    return 0;
}

typedef uint32_t (AM_STDCALL *DP_DestroyPlayerFn)(void *, uint32_t);

/* 0x4264e0 */
uint32_t NetConnection::Net_DestroyLocalPlayer(void)
{
    struct NetConnection * connection = this;
    uint32_t destroy_status = E_FAIL;
    void *dp;

    dp = connection->direct_play;
    if (dp != NULL) {
        uint32_t player_id = (uint32_t)connection->local_player_id;
        void **method_table = *(void ***)dp;
        destroy_status = ((DP_DestroyPlayerFn)method_table[9])(dp, player_id);
    }

    connection->local_player_id = 0;
    g_netConnection->session_active = 0;
    return destroy_status;
}

typedef uint32_t (AM_STDCALL *DP_EnumPlayersFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t);

/* 0x426520 */
uint32_t AM_STDCALL Net_EnumeratePlayers(uint32_t instance_guid, uint32_t player_callback, uint32_t callback_context, uint32_t enum_flags)
{
    void *dp;

    dp = g_netConnection->direct_play;
    if (dp == NULL) {
        return E_FAIL;
    }

    return ((DP_EnumPlayersFn)(*(void ***)dp)[12])(dp, instance_guid, player_callback, callback_context, enum_flags);
}

/* 0x426560 */
uint32_t NetConnection::Net_EnumerateSessions(uint32_t enum_timeout, uint32_t session_callback, uint32_t callback_context, uint32_t enum_flags)
{
    struct NetConnection * connection = this;

    uint32_t session_filter[0x14];
    uint32_t word_index;
    for (word_index = 0; word_index < 0x14; word_index++) {
        session_filter[word_index] = 0;
    }

    uint32_t enum_status = E_FAIL;
    void **field_23c = (void **)connection->application_guid;
    if (field_23c != NULL) {
        session_filter[0] = 0x50;
        session_filter[6] = (uint32_t)field_23c[0];
        session_filter[7] = (uint32_t)field_23c[1];
        session_filter[8] = (uint32_t)field_23c[2];
        session_filter[9] = (uint32_t)field_23c[3];
    }

    void **field_294 = (void **)connection->direct_play;
    if (field_294 != NULL) {
        void **method_table = (void **)*field_294;
        enum_status = ((uint32_t (__stdcall *)(void *, void *, uint32_t, uint32_t, uint32_t, uint32_t))method_table[0x34 / 4])(field_294, session_filter, enum_timeout, session_callback, callback_context, enum_flags);
    }

    return enum_status;
}

/* 0x4265e0 */
uint32_t NetConnection::Net_EnumerateConnections(uint32_t unused_arg_2, uint32_t connection_callback, uint32_t callback_context, uint32_t enum_flags)
{
    struct NetConnection * connection = this;
    uint32_t enum_status;
    void *session;

    enum_status = (uint32_t)E_FAIL;
    session = connection->direct_play;
    if (session != NULL) {
        enum_status = (uint32_t)IDirectPlay3_EnumConnections(
            (IDirectPlay3 *)session,
            (LPCGUID)connection->application_guid,
            (LPDPENUMCONNECTIONSCALLBACK)(uintptr_t)connection_callback,
            (LPVOID)(uintptr_t)callback_context,
            (DWORD)enum_flags);
    }
    return enum_status;
}

typedef int32_t (AM_STDCALL *Net_RefreshSessionDescriptor_get_t)(void *, uint32_t, void **);
struct Net_RefreshSessionDescriptor_vtable {
    void *slot_0[22];
    Net_RefreshSessionDescriptor_get_t get;
};

/* 0x426630 */
int32_t NetConnection::Net_RefreshSessionDescriptor(void)
{
    struct NetConnection * connection = this;
    void *descriptor_size = connection;
    void *session;
    struct Net_RefreshSessionDescriptor_vtable *vtable;
    int32_t query_status = (int32_t)E_FAIL;

    if (connection->session_descriptor_buffer != NULL) {
        lib_free(connection->session_descriptor_buffer);
        connection->session_descriptor_buffer = NULL;
    }

    session = connection->direct_play;
    if (session != NULL) {
        vtable = *(struct Net_RefreshSessionDescriptor_vtable **)session;
        query_status = vtable->get(session, 0, &descriptor_size);
        if (query_status == (int32_t)DPERR_BUFFERTOOSMALL) {
            connection->session_descriptor_buffer = (void *)(uintptr_t)lib_malloc((uint32_t)(uintptr_t)descriptor_size);
            if (connection->session_descriptor_buffer == NULL)
                return (int32_t)0x8007000eU;

            vtable = *(struct Net_RefreshSessionDescriptor_vtable **)session;
            return vtable->get(
                session, (uint32_t)(uintptr_t)connection->session_descriptor_buffer, &descriptor_size);
        }
    }
    return query_status;
}

/* 0x4266c0 */
uint32_t NetConnection::Net_SetSessionDescriptor(uint32_t session_descriptor, uint32_t a3)
{
    struct NetConnection * connection = this;
    void *target;
    void **method_table;

    target = connection->direct_play;
    if (target == NULL)
        return E_FAIL;

    method_table = *(void ***)target;
    return ((uint32_t (AM_STDCALL *)(void *, uint32_t, uint32_t))method_table[31])(target, session_descriptor, a3);
}

/* 0x4266f0 */
uint32_t ObjUntyped::Net_UpdatePacketLimits(void)
{
    int32_t connection_arg = (int32_t)this;
    struct NetConnection *connection = (struct NetConnection *)(uintptr_t)connection_arg;
    uint32_t caps_status;
    uint32_t payload_limit;

    if (connection->direct_play == NULL)
        return E_FAIL;

    g_netConnection->direct_play_caps = sizeof(DPCAPS);
    caps_status = IDirectPlay3_GetCaps((IDirectPlay3 *)connection->direct_play,
                                 (DPCAPS *)&g_netConnection->direct_play_caps, 0);

    if ((uint32_t)g_netConnection->caps_max_buffer_size < 0x400u)
        g_netConnection->packet_size_limit = g_netConnection->caps_max_buffer_size;

    payload_limit = (uint32_t)g_netConnection->caps_max_buffer_size - 0x14u;
    if (payload_limit < (uint32_t)g_netConnection->send_payload_limit)
        g_netConnection->send_payload_limit = (int32_t)payload_limit;

    return caps_status;
}

/* 0x426770 */
int32_t NetConnection::Net_JoinSession(void *instance_guid)
{
    struct NetConnection * connection_arg = this;
    DPSESSIONDESC2 join_descriptor;
    memset(&join_descriptor, 0, sizeof(join_descriptor));
    join_descriptor.dwSize = sizeof(join_descriptor);
    if (instance_guid != NULL)
        memcpy(&join_descriptor.guidInstance, instance_guid, sizeof(join_descriptor.guidInstance));
    if (connection_arg->application_guid != NULL)
        memcpy(&join_descriptor.guidApplication, connection_arg->application_guid, sizeof(join_descriptor.guidApplication));

    IDirectPlay2 *play_interface = (IDirectPlay2 *)connection_arg->direct_play;
    if (play_interface == NULL)
        return E_FAIL;

    int32_t join_status = IDirectPlay2_Open(play_interface, &join_descriptor, DPOPEN_JOIN);
    if (join_status != 0)
        return join_status;

    join_status = ((struct NetConnection *)(connection_arg))->Net_RefreshSessionDescriptor();
    struct NetConnection *connection = g_netConnection;
    const struct DirectPlaySessionDescriptor *session = connection->session_descriptor;
    if (session->army_slots == 0)
        connection->army_by_slot = session->current_players;
    return join_status;
}

/* 0x426830 */
int32_t NetConnection::Net_ReceiveTrackedPacket(void *sender_id_out, uint32_t recipient_id_out, uint32_t receive_flags, void *receive_buffer, void *size_out)
{
    struct NetConnection * connection = this;
    LPDIRECTPLAY3 play_interface = (struct IDirectPlay3 *)(connection->direct_play);
    DWORD *packet_size_out = (unsigned long *)(size_out);

    if (play_interface == NULL) {
        return E_FAIL;
    }
    HRESULT result = IDirectPlay3_Receive(play_interface, (LPDPID)sender_id_out, (LPDPID)recipient_id_out, receive_flags,
                                         receive_buffer, packet_size_out);
    if (result != 0) {
        return result;
    }

    connection->receive_size_ring[connection->receive_ring_index] = *packet_size_out;
    connection->received_bytes = (int32_t)((uint32_t)connection->received_bytes + *packet_size_out);
    connection->receive_packet_count = (int32_t)((uint32_t)connection->receive_packet_count + 1U);
    if (*packet_size_out > (uint32_t)connection->max_receive_size) {
        connection->max_receive_size = (int32_t)*packet_size_out;
    }

    uint32_t receive_tick = imp_GetTickCount();
    connection->received_ticks[connection->receive_ring_index] = receive_tick;
    uint32_t next_ring_index = (uint32_t)connection->receive_ring_index + 1U;
    connection->receive_ring_index = next_ring_index < 30U ? (int32_t)next_ring_index : 0;

    int32_t sender_slot = Net_FindRemotePlayerSlot((int32_t)*(DPID *)sender_id_out);
    if (*(uint32_t *)receive_buffer == 0xb) {
        connection->unanswered_send_count_by_army[sender_slot] = 0;
    }
    connection->last_receive_ticks[sender_slot] = receive_tick;

    uint32_t peer_flag = 0x400;
    for (int32_t i = 1; i < g_netConnection->slot_count; i++) {
        if (g_netConnection->player_ids[i] != -1) {
            if (connection->unanswered_send_count_by_army[i] < 15U) {
                ((struct Game *)(g_game))->ClearFlags(peer_flag);
            }
            peer_flag <<= 1;
        }
    }

    if (((struct NetQueue *)(&g_packetQueue))->GetCount() > 300 && (((struct Game *)(g_game))->GetFlags() & 0x2000U)) {
        ((struct Game *)(g_game))->ClearFlags(0x2000);
    }
    return result;
}

/* 0x426990 */
uint32_t ObjUntyped::Net_ResetSession(void)
{
    struct Obj4b4188 * connection_arg = (struct Obj4b4188 *)this;
    struct NetConnection *this_ = (struct NetConnection *)connection_arg;
    uint32_t release_status = E_FAIL;

    if (this_->direct_play != NULL) {
        if (this_->session_descriptor_buffer != NULL) {
            lib_free(this_->session_descriptor_buffer);
            this_->session_descriptor_buffer = NULL;
        }
        if (this_->lobby_connection_settings != NULL) {
            lib_free(this_->lobby_connection_settings);
            this_->lobby_connection_settings = NULL;
        }
        release_status = IDirectPlay3_Release((LPDIRECTPLAY3)this_->direct_play);
        this_->direct_play = NULL;
        this_->session_active = 0;
        this_->slot_count = 1;
        this_->host_player_token = 0;

        for (int32_t i = 0; i < 4; ++i) {
            this_->occupied_slots[i] = 0;
            this_->player_ready[i] = 0;
            this_->army_slots[i] = i;
            this_->checksum_failure_counts[i] = 0;
            if (i > 0 && this_->player_ids[i] != 0)
                ((struct ObjUntyped *)(this_->player_ids[i]))->Net_RemovePlayer();
            this_->player_ids[i] = 0;
            this_->unanswered_send_count_by_army[i] = 0;
            this_->army_value[i] = 0;
            this_->last_receive_ticks[i] = imp_GetTickCount();

            const char *default_army_name = g_defaultArmyName;
            char *army_name_buffer = this_->player_names[i];
            for (;;) {
                char name_character = *default_army_name++;
                *army_name_buffer++ = name_character;
                if (name_character == '\0')
                    break;
            }
        }

        ((struct ObjUntyped *)(this_->local_player_id))->Net_RemovePlayer();
        this_->local_player_id = 0;
    }

    if (this_->direct_play_lobby != NULL) {
        release_status = IDirectPlayLobby_Release((LPDIRECTPLAYLOBBY)this_->direct_play_lobby);
        this_->direct_play_lobby = NULL;
    }

    ((struct Game *)(g_game))->ClearFlags(0x39c70);
    g_queueErrorReported = 0;

    return release_status;
}

typedef uint32_t (WINAPI *DP_SendFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

/* 0x426ae0 */
uint32_t NetConnection::Net_SendTrackedPacket(uint32_t recipient_id, uint32_t send_flags, uint32_t packet_address, uint32_t packet_size)
{
    struct NetConnection * connection = this;
    uint32_t send_status = E_FAIL;

    if (connection->direct_play != NULL) {
        uint32_t send_tick;
        uint32_t next_ring_index;
        void *dp;
        void **method_table;
        int32_t slot_index;
        uint32_t peer_flag;

        send_tick = imp_GetTickCount();
        connection->sent_ticks[connection->send_ring_index] = send_tick;
        connection->sent_size_ring_buffer[connection->send_ring_index] = packet_size;
        connection->sent_bytes = (int32_t)((uint32_t)connection->sent_bytes + packet_size);
        connection->sent_packet_count++;
        if (packet_size > (uint32_t)connection->max_send_size) {
            connection->max_send_size = (int32_t)packet_size;
        }
        next_ring_index = (uint32_t)connection->send_ring_index + 1U;
        connection->send_ring_index = (int32_t)next_ring_index;
        if (next_ring_index >= 30U) {
            connection->send_ring_index = 0;
        }

        dp = connection->direct_play;
        method_table = *(void ***)dp;
        send_status = ((DP_SendFn)method_table[26])(dp, (uint32_t)connection->local_player_id,
                                       recipient_id, send_flags, packet_address, packet_size);

        peer_flag = 0x400U;
        for (slot_index = 1; slot_index < g_netConnection->slot_count; slot_index++) {
            if (connection->player_ids[slot_index] != -1) {
                uint32_t unanswered_count = connection->unanswered_send_count_by_army[slot_index] + 1U;
                connection->unanswered_send_count_by_army[slot_index] = unanswered_count;
                if (unanswered_count > 30U) {
                    if ((((struct Game *)(g_game))->GetFlags() & peer_flag) == 0U) {
                        ((struct Game *)(g_game))->SetFlags(peer_flag);
                    }
                }
                peer_flag <<= 1;
            }
        }
    }
    return send_status;
}

/* 0x426be0 */
uint32_t NetConnection::Net_GetSlotPlayerName(uint32_t slot_index, uint32_t a3, uint32_t a4)
{
    struct NetConnection * connection = this;
    void *session;
    void *player_id;
    void **method_table;

    session = connection->direct_play;
    if (session == NULL)
        return E_FAIL;

    player_id = (void *)(uintptr_t)connection->player_ids[slot_index];
    method_table = *(void ***)session;
    return ((uint32_t (AM_STDCALL *)(void *, void *, uint32_t, uint32_t))method_table[21])(session, player_id, a3, a4);
}

/* 0x426c10 */
uint32_t NetConnection::Net_HasDirectPlay(void)
{
    struct NetConnection * connection = this;
    return connection->direct_play != 0;
}

typedef uint32_t (AM_STDCALL *ComReleaseFn)(void *);

/* 0x426c20 */
uint32_t NetConnection::Net_ReleaseLobbyConnection(void)
{
    struct NetConnection * connection = this;
    uint32_t release_status = E_FAIL;
    void *settings_buffer;
    void *lobby_interface;

    settings_buffer = connection->lobby_connection_settings;
    if (settings_buffer != NULL) {
        lib_free(settings_buffer);
        connection->lobby_connection_settings = NULL;
    }

    lobby_interface = connection->direct_play_lobby;
    if (lobby_interface != NULL) {
        void **method_table = *(void ***)lobby_interface;
        release_status = ((ComReleaseFn)method_table[2])(lobby_interface);
        connection->direct_play_lobby = NULL;
    }

    return release_status;
}

/* 0x426c70 */
uint32_t NetConnection::Net_ConnectFromLobby(void)
{
    struct NetConnection * connection = this;
    DWORD settings_size = 0x800;
    IDirectPlay2 *lobby_play_interface;
    DPCAPS capabilities;
    HRESULT lobby_status;

    connection->lobby_connect_started = 1;
    if ((int32_t)((struct ObjUntyped *)((uint32_t)connection))->Net_CreateDirectPlayLobby(&connection->direct_play_lobby) < 0)
        return 0;

    connection->lobby_connection_settings = (void *)lib_malloc(settings_size);
    if (connection->lobby_connection_settings == NULL)
        return 0;

    lobby_status = IDirectPlayLobby_GetConnectionSettings((IDirectPlayLobby *)g_netConnection->direct_play_lobby, 0,
                                                connection->lobby_connection_settings, &settings_size);
    if (lobby_status < 0) {
        if (lobby_status == DPERR_NOTLOBBIED && connection->direct_play_lobby != NULL) {
            IDirectPlayLobby_Release((IDirectPlayLobby *)connection->direct_play_lobby);
            connection->direct_play_lobby = NULL;
            if (connection->lobby_connection_settings != NULL) {
                lib_free(connection->lobby_connection_settings);
                connection->lobby_connection_settings = NULL;
            }
        }
        return 0;
    }

    ((DPLCONNECTION *)connection->lobby_connection_settings)->lpSessionDesc->dwUser1 = 1;
    ((DPLCONNECTION *)connection->lobby_connection_settings)->lpSessionDesc->dwUser2 = 2;
    ((DPLCONNECTION *)connection->lobby_connection_settings)->lpSessionDesc->dwUser3 = 3;
    ((DPLCONNECTION *)connection->lobby_connection_settings)->lpSessionDesc->dwUser4 = 4;
    ((DPLCONNECTION *)connection->lobby_connection_settings)->lpSessionDesc->dwMaxPlayers = 4;

    if (IDirectPlayLobby_SetConnectionSettings((IDirectPlayLobby *)g_netConnection->direct_play_lobby, 0, 0,
                                               (DPLCONNECTION *)connection->lobby_connection_settings) < 0)
        return 0;

    if (IDirectPlayLobby_Connect((IDirectPlayLobby *)g_netConnection->direct_play_lobby, 0, &lobby_play_interface,
                                 NULL) < 0)
        return 0;

    if (lobby_play_interface != NULL) {
        lobby_status = IDirectPlay2_QueryInterface(lobby_play_interface, *(const IID *)g_directPlayInterfaceId, (void **)&connection->direct_play);
        IDirectPlay2_Release(lobby_play_interface);
        if (lobby_status < 0)
            return 0;
    }

    g_netConnection->send_blocked = 0;
    capabilities.dwSize = sizeof(capabilities);
    IDirectPlay3_GetCaps((IDirectPlay3 *)g_netConnection->direct_play, &capabilities, 0);
    g_netConnection->is_host = (capabilities.dwFlags & DPCAPS_ISHOST) != 0;

    if (((struct NetConnection *)(g_netConnection))->Net_CreatePlayerAndRegister((uint32_t)((DPLCONNECTION *)connection->lobby_connection_settings)->lpPlayerName->lpszShortNameA, 0, 0, 0) < 0)
        return 0;

    g_netConnection->lobby_connected = 1;
    Net_MarkLocalPlayerCreated();
    if (g_netConnection->is_host == 0) {
        Net_RefreshPlayerRoster();
        return 1;
    }

    strcpy((char *)g_netConnection->local_army_name,
           ((DPLCONNECTION *)connection->lobby_connection_settings)->lpPlayerName->lpszShortNameA);
    return 1;
}

/* 0x426ee0 */
uint32_t Net_MarkLocalPlayerCreated(void)
{
    g_netConnection->local_player_created = 1;
    return 0;
}

/* 0x426ef0 */
uint32_t Net_IsLocalPlayerCreated(void)
{
    return g_netConnection->local_player_created;
}

/* 0x426f00 */
uint32_t NetConnection::Net_ResetConnection(void)
{
    struct NetConnection * connection = this;
    g_netConnection->local_player_created = 0;
    return ((struct ObjUntyped *)(connection))->Net_ResetSession();
}
