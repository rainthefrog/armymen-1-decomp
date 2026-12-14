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

/* 0x426f20 */
int32_t AM_STDCALL Net_FindRemotePlayerSlot(int32_t player_id)
{
    struct NetConnection *obj = g_netConnection;
    int32_t limit = obj->slot_count;
    int32_t *player_cursor;
    int32_t slot_index;

    if (player_id == obj->local_player_id) {
        return 0;
    }

    if (limit <= 1) {
        return 0;
    }

    player_cursor = &obj->remote_player_ids;
    slot_index = 1;

    do {
        if (*player_cursor == player_id) {
            return slot_index;
        }
        slot_index++;
        player_cursor++;
    } while (slot_index < limit);

    return 0;
}

/* 0x426f60 */
uint32_t NetConnection::Net_ReadSlotArmy(int32_t slot_index)
{
    struct NetConnection * connection = this;
    if (slot_index == -1)
        return (uint32_t)slot_index;
    return (uint32_t)(&connection->army_by_slot)[slot_index];
}

/* 0x426f80 */
uint32_t ObjUntyped::Net_GetSlotCount(void)
{
    int32_t connection = (int32_t)this;
    return ((struct NetConnection *)connection)->slot_count;
}

/* 0x426f90 */
uint32_t NetConnection::Net_GetSlotArmy(int32_t slot_index)
{
    struct NetConnection * connection = this;
    if (slot_index == -1) {
        return 0xffffffff;
    }
    return ((uint32_t *)connection)[0x218/4 + slot_index];
}

/* 0x426fb0 */
uint32_t NetConnection::Net_FindArmySlot(int32_t army)
{
    struct NetConnection * connection = this;
    int32_t search_army;
    search_army = army;
    uint32_t slot_index;

    if (search_army != -1) {
        slot_index = 0;
        int32_t * army_cursor;
        army_cursor = &connection->army_by_slot;
        while (1) {
            if (*army_cursor == search_army) {
                goto	end;
            }
            slot_index++;
            army_cursor++;
            if (slot_index >= 4) {
                slot_index = 0;
                goto	end;
            }
        }
    } else {
        slot_index = (uint32_t)search_army;
    }
end:
    return slot_index;
}

/* 0x426fe0 */
uint32_t NetConnection::Net_SwapSlotArmies(uint32_t player_id, int32_t army)
{
    struct NetConnection * connection = this;
    uint32_t player_slot;
    uint32_t army_slot;
    int32_t *slot_armies;
    int32_t saved_army;

    if (army == -1)
        return (uint32_t)army;

    player_slot = (uint32_t)Net_FindRemotePlayerSlot((int32_t)player_id);
    army_slot = ((struct NetConnection *)(connection))->Net_FindArmySlot(army);
    slot_armies = &connection->army_by_slot;
    if (g_netConnection->is_host != 0 && player_slot < army_slot) {
        saved_army = slot_armies[player_slot];
        if (player_slot != 0xffffffffu)
            slot_armies[player_slot] = army;
        if (army_slot != 0xffffffffu)
            slot_armies[army_slot] = saved_army;
    }
    return player_slot;
}

/* 0x427050 */
uint32_t AM_STDCALL Net_GetRemotePlayerSlot(uint32_t player_id)
{
    return (uint32_t)Net_FindRemotePlayerSlot(player_id);
}

/* 0x427060 */
uint32_t NetConnection::Net_GetSlotPlayerId(int32_t slot_index)
{
    struct NetConnection * connection = this;
    if (slot_index == -1) {
        return 0;
    }
    return *(uint32_t *)((char *)&connection->local_slot_player_id + slot_index * 4);
}

/* 0x427080 */
uint32_t ObjUntyped::Net_FindPlayerIdByArmy(int32_t army)
{
    int32_t slot_cursor = (int32_t)this;
    uint32_t lookup_result;
    uint32_t esi;
    uint32_t search_army;
    uint32_t active_connection;

    search_army = army;
    if (search_army == 0xffffffff) {
        goto	end;
    }

    active_connection = g_netConnectionPointer;
    lookup_result = 0;
    esi = ((struct NetConnection *)active_connection)->slot_count;
    if (esi == 0) {
        goto	end;
    }

    while (1) {
        if (((struct NetConnection *)slot_cursor)->army_by_slot == search_army) {
            lookup_result = ((struct NetConnection *)slot_cursor)->local_slot_player_id;
            goto	pop_and_ret;
        }
        slot_cursor += 4;
        lookup_result++;
        if (lookup_result >= esi) {
            break;
        }
    }

    lookup_result = 0xffffffff;
    goto	pop_and_ret;

end:
    lookup_result = 0xffffffff;

pop_and_ret:
    return lookup_result;
}

/* 0x4270d0 */
uint32_t AM_STDCALL Net_LookupRemotePlayerSlot(uint32_t player_id)
{
    return Net_FindRemotePlayerSlot(player_id);
}

/* 0x4270e0 */
uint32_t NetConnection::Net_FindArmyByPlayerId(int32_t player_id)
{
    struct NetConnection * connection = this;
    struct NetConnection *edx_val = g_netConnection;
    int32_t *player_cursor;
    int32_t slot_index = 1;
    int32_t esi;

    if (player_id == edx_val->local_player_id) {
        return connection->army_by_slot;
    }

    esi = edx_val->slot_count;
    if (esi <= 1) {
        return 0xffffffff;
    }

    player_cursor = (int *)(edx_val->remote_player_ids);
    do {
        if (*player_cursor == player_id) {
            return connection->army_by_slot + slot_index * 4;
        }
        slot_index++;
        player_cursor++;
    } while (slot_index < esi);

    return 0xffffffff;
}

/* 0x427140 */
uint32_t AM_STDCALL Net_MapObjectIdToSession(uint32_t object_id)
{
    uint32_t mapped_id;
    mapped_id = object_id;
    int32_t slot_index;
    slot_index = (int32_t)(mapped_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
    slot_index--;
    if (slot_index == -1) {
        goto	done;
    }
    uint32_t army_bits;
    army_bits = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(slot_index);
    army_bits = (army_bits + 1) << OBJID_ARMY_SHIFT;
    army_bits ^= mapped_id;
    army_bits &= OBJID_ARMY_BITS;
    army_bits ^= mapped_id;
    mapped_id = army_bits;
done:
    return mapped_id;
}

/* 0x427180 */
uint32_t AM_STDCALL Net_MapObjectIdToLocal(uint32_t object_id)
{
    uint32_t mapped_id;
    mapped_id = object_id;
    int32_t session_army;
    session_army = (int32_t)(mapped_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
    session_army -= 1;
    if (session_army == -1) {
        goto	done;
    }
    int32_t slot_index;
    slot_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(session_army);
    uint32_t slot_bits;
    slot_bits = (uint32_t)(slot_index + 1);
    slot_bits <<= 0x1a;
    slot_bits ^= mapped_id;
    slot_bits &= OBJID_ARMY_BITS;
    slot_bits ^= mapped_id;
    mapped_id = slot_bits;
done:
    return mapped_id;
}

/* 0x4271c0 */
uint32_t ObjUntyped::Net_GetPlayerLabel(uint32_t player_id)
{
    uint32_t connection = (uint32_t)this;
    uint32_t label_index = ((struct NetConnection *)((struct NetConnection *)connection))->Net_FindArmyByPlayerId((int32_t)player_id);
    return ((uint32_t *)g_armyColorNames)[label_index];
}

/* 0x4271e0 */
uint32_t NetConnection::Net_ResetPacketStats(void)
{
    struct NetConnection * connection = this;
    uint32_t reset_tick = imp_GetTickCount();

    connection->stats_reset_tick = reset_tick;
    connection->sent_packet_count = 0;
    connection->receive_packet_count = 0;
    connection->sent_bytes = 0;
    connection->received_bytes = 0;
    connection->max_send_size = 0;
    connection->max_receive_size = 0;

    for (int i = 0; i < 30; ++i) {
        connection->sent_ticks[i] = reset_tick;
        connection->sent_size_ring_buffer[i] = 0;
        connection->received_ticks[i] = reset_tick;
        connection->receive_size_ring[i] = 0;
    }

    connection->peak_send_rate = 0;
    connection->peak_receive_rate = 0;
    connection->receive_sample_count = 0;
    connection->send_sample_count = 0;
    connection->send_overlimit_count = 0;
    connection->receive_overlimit_count = 0;
    return reset_tick;
}

/* 0x427260 */
uint32_t fn_427260_GetTickCount(void)
{
    return imp_GetTickCount();
}

/* 0x427270 */
uint32_t NetConnection::Net_SampleSendRate(void)
{
    struct NetConnection * connection = this;

    uint32_t sent_bytes = 0;
    int samples_left = 0x1e;
    uint32_t *size_cursor = (unsigned int *)(&connection->sent_sizes);
    do {
        sent_bytes += *size_cursor;
        size_cursor++;
        samples_left--;
    } while (samples_left != 0);

    uint32_t oldest_tick = connection->sent_ticks[connection->send_ring_index];

    uint32_t current_tick = imp_GetTickCount();

    uint32_t elapsed_ms = current_tick - oldest_tick;

    if (elapsed_ms == 0) {
        return 0;
    }

    uint32_t send_rate = (sent_bytes * 125u) << 3;
    send_rate /= elapsed_ms;

    connection->send_sample_count++;

    if (send_rate > connection->peak_send_rate) {
        connection->peak_send_rate = send_rate;
    }

    if (send_rate > 0xb40) {
        connection->send_overlimit_count++;
    }

    return send_rate;
}

/* 0x4272f0 */
uint32_t NetConnection::Net_SampleReceiveRate(void)
{
    struct NetConnection * connection = this;

    uint32_t received_bytes = 0;
    uint32_t sample_index;
    uint32_t current_tick = imp_GetTickCount();
    uint32_t elapsed_ms;
    uint32_t receive_rate;

    for (sample_index = 0; sample_index < 30; ++sample_index) {
        received_bytes += connection->receive_size_ring[sample_index];
    }

    elapsed_ms = current_tick - connection->received_ticks[connection->receive_ring_index];
    if (elapsed_ms == 0) {
        return 0;
    }

    receive_rate = (received_bytes * 1000u) / elapsed_ms;
    connection->receive_sample_count += 1;
    if (receive_rate > (uint32_t)connection->peak_receive_rate) {
        connection->peak_receive_rate = (int32_t)receive_rate;
    }
    if (receive_rate > 0xb40u) {
        connection->receive_overlimit_count += 1;
    }

    return receive_rate;
}

/* 0x427370 */
uint32_t CMainFrame::Timing_CalculateSampleFrequency(void)
{
    struct CMainFrame * main_frame = this;

    uint32_t current_tick = imp_GetTickCount();
    uint32_t oldest_tick = current_tick;
    uint32_t *tick_cursor = (unsigned int *)(&main_frame->mark_progress);
    int32_t samples_left = 30;

    do {
        uint32_t sample_tick = *tick_cursor;
        if (sample_tick < oldest_tick) {
            oldest_tick = sample_tick;
        }
        tick_cursor++;
        samples_left--;
    } while (samples_left != 0);

    uint32_t elapsed_ms = current_tick - oldest_tick;
    if (elapsed_ms == 0) {
        return 0;
    }

    return 0x7530 / elapsed_ms;
}

/* 0x4273b0 */
uint32_t ObjUntyped::Net_CalculateSendFrequency(void)
{
    int32_t connection_address = (int32_t)this;
    struct NetConnection *connection = (struct NetConnection *)connection_address;
    uint32_t oldest_tick = connection->sent_ticks[connection->send_ring_index];
    uint32_t elapsed_ms = imp_GetTickCount() - oldest_tick;
    return elapsed_ms == 0 ? 0 : 30000u / elapsed_ms;
}

/* 0x4273e0 */
int32_t ObjUntyped::Net_CountUnusedArmySlots(void)
{
    void * connection_address = (void *)this;

    int32_t unused_slots = 4;
    if (g_game->network_role != 0) {
        const struct NetConnection *connection = (const struct NetConnection *)connection_address;
        if (connection->occupied_slots[0] != 0)
                unused_slots--;
        if (connection->occupied_slots[1] != 0)
            unused_slots--;
        if (connection->occupied_slots[2] != 0)
            unused_slots--;
        if (connection->occupied_slots[3] != 0)
            unused_slots--;
    }

    return unused_slots;
}

/* 0x427410 */
int32_t NetConnection::Net_GetSlotOccupancy(int32_t slot_index)
{
    struct NetConnection * connection = this;

    if (connection->occupied_slots[slot_index] == 0) {
        return 0;
    }

    return (connection->player_ids[slot_index] != -1) ? 1 : -1;
}

/* 0x427440 */
uint32_t NetConnection::Net_GetPlayerSlotOccupancy(int32_t slot_index)
{
    struct NetConnection * connection = this;

    if (connection->player_ids[slot_index] == -1) {
        return 0xffffffff;
    }

    return (uint32_t)(connection->occupied_slots[slot_index] != 0);
}

/* 0x427470 */
uint32_t NetConnection::Net_MarkSlotOccupied(int32_t slot_index)
{
    struct NetConnection * connection = this;
    connection->occupied_slots[slot_index] = 1;
    return slot_index;
}

/* 0x427480 */
uint32_t NetConnection::Net_ClearSlotOccupancy(int32_t slot_index)
{
    struct NetConnection * connection = this;
    connection->occupancy_flags[slot_index] = 0;
    return (uint32_t)slot_index;
}

/* 0x427490 */
uint32_t NetConnection::Net_GetRegistryKey(void)
{
    struct NetConnection * connection = this;
    return (uint32_t)connection->registry_key;
}

/* 0x4274a0 */
uint32_t ObjUntyped::Lobby_SetVariantSource(uint32_t variant_source)
{
    int32_t lobby_panel = (int32_t)this;
    ((struct Control *)lobby_panel)->idle_resource_id = variant_source;
    return 0;
}

/* 0x4274b0 */
uint32_t ObjUntyped::Lobby_GetVariantSource(void)
{
    int32_t lobby_panel = (int32_t)this;
    return ((struct Control *)lobby_panel)->idle_resource_id;
}

/* 0x4274c0 */
uint32_t AM_STDCALL Net_RemoveAndCompactSlot(int32_t player_id)
{
    int32_t removed_slot = (int32_t)Net_LookupRemotePlayerSlot((uint32_t)player_id);
    if (removed_slot == 0) {
        return 0;
    }
    g_netConnection->slot_count--;
    if (player_id != -1) {
        ((struct ObjUntyped *)(player_id))->Net_RemovePlayer();
    }
    int32_t removed_army_slot = g_netConnection->army_slots[removed_slot];
    for (int32_t i = removed_slot; i < g_netConnection->slot_count; i++) {
        g_netConnection->army_slots[i] = g_netConnection->army_slots[i + 1];
        g_netConnection->player_ids[i] = g_netConnection->player_ids[i + 1];
        g_netConnection->player_ready[i] = g_netConnection->player_ready[i + 1];
        strcpy(g_netConnection->player_names[i], g_netConnection->player_names[i + 1]);
        g_netConnection->occupied_slots[i] = g_netConnection->occupied_slots[i + 1];
        g_netConnection->checksum_failure_counts[i] = g_netConnection->checksum_failure_counts[i + 1];
        g_netConnection->unanswered_send_count_by_army[i] = g_netConnection->unanswered_send_count_by_army[i + 1];
        g_netConnection->army_value[i] = g_netConnection->army_value[i + 1];
        g_netConnection->last_receive_ticks[i] = g_netConnection->last_receive_ticks[i + 1];
    }
    g_netConnection->player_ids[g_netConnection->slot_count] = 0;
    g_netConnection->occupied_slots[g_netConnection->slot_count] = 0;
    g_netConnection->player_names[g_netConnection->slot_count][0] = 0;
    g_netConnection->army_slots[g_netConnection->slot_count] = removed_army_slot;
    return 1;
}

/* 0x427630 */
uint32_t NetConnection::Net_DisconnectPlayer(int32_t player_id)
{
    struct NetConnection * connection = this;
    int32_t eax = connection->session_active;
    if (eax == 0) {
        return 0;
    }
    if (player_id == 0) {
        return 0;
    }
    if (player_id == -1) {
        return 0;
    }
    ((struct ObjUntyped *)(player_id))->Net_RemovePlayer();
    uint32_t player_slot = Net_LookupRemotePlayerSlot((uint32_t)player_id);
    if (player_slot == 0) {
        return 0;
    }
    struct NetConnection *p_obj = g_netConnection;
    ((int32_t *)p_obj)[0x240 / 4 + player_slot] = -1;
    ((struct NetConnection *)(p_obj))->Net_ClearSlotOccupancy((int32_t)player_slot);
    if (player_slot == 1) {
        ((struct Game *)(g_game))->ClearFlags(0x400);
    }
    if (player_slot == 2) {
        ((struct Game *)(g_game))->ClearFlags(0x800);
    }
    if (player_slot == 3) {
        ((struct Game *)(g_game))->ClearFlags(0x1000);
    }
    if (player_slot == 1) {
        ((struct Game *)(g_game))->ClearFlags(0x10);
    }
    if (player_slot == 2) {
        ((struct Game *)(g_game))->ClearFlags(0x20);
    }
    if (player_slot == 3) {
        ((struct Game *)(g_game))->ClearFlags(0x40);
    }
    if (player_slot == 1) {
        ((struct Game *)(g_game))->ClearFlags(0x8000);
    }
    if (player_slot == 2) {
        ((struct Game *)(g_game))->ClearFlags(0x10000);
    }
    if (player_slot == 3) {
        ((struct Game *)(g_game))->ClearFlags(0x20000);
    }
    int32_t game_substate = ((struct Game *)(g_game))->GetSubstate();
    if (game_substate == 2) {
        ((int32_t *)p_obj)[0x2ac / 4 + player_slot] = 1;
    }
    return 1;
}

/* 0x427780 */
uint32_t NetConnection::Net_AreAllPlayersUnready(void)
{
    struct NetConnection * connection = this;
    int32_t count = g_netConnection->slot_count;

    if (count <= 0) {
        return 1;
    }

    for (int32_t i = 0; i < count; i++) {
        int32_t player_id = connection->player_ids[i];
        if (player_id != 0 && player_id != -1 &&
            connection->player_ready[i] != 0) {
            return 0;
        }
    }

    return 1;
}

/* 0x4277d0 */
uint32_t NetConnection::Net_HaveAllPlayersAcknowledgedRule(void)
{
    struct NetConnection * connection = this;
    int32_t count = g_netConnection->slot_count;
    int32_t slot_index;

    if (count <= 0) {
        return 1;
    }

    for (slot_index = 0; slot_index < count; slot_index++) {
        int32_t player_id = connection->player_ids[slot_index];
        if (player_id != 0 && player_id != -1 && connection->rule_ack_flags[slot_index] == 0) {
            return 0;
        }
    }

    return 1;
}

/* 0x427820 */
uint32_t ObjUntyped::Army_IsObjectOwnerActive(void)
{
    int32_t object_id = (int32_t)this;
    int32_t owner_army = object_id >> OBJID_ARMY_SHIFT;
    owner_army &= OBJID_ARMY_MASK;
    owner_army--;
    if (owner_army == -1) {
        return 1;
    }
    uint32_t owner_army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(owner_army);
    return g_armies[owner_army_slot].active;
}
