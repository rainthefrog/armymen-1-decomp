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

#include "hybrid/048_net_2.h"

/* 0x427410 */
int32_t NetConnection::NetConnection_GetSlotStatus_427410(int32_t idx)
{
    struct NetConnection * self = this;
    AM_TRACE(0x427410);

    if (self->army_slot_used_by_army[idx] == 0) {
        return 0;
    }

    return (self->player_id_by_army[idx] != -1) ? 1 : -1;
}

/* 0x427440 */
uint32_t NetConnection::fn_427440(int32_t idx)
{
    struct NetConnection * self = this;
    AM_TRACE(0x427440);

    if (self->player_id_by_army[idx] == -1) {
        return 0xffffffff;
    }

    return (uint32_t)(self->army_slot_used_by_army[idx] != 0);
}

/* 0x427470 */
uint32_t NetConnection::StoreOneInDwordArrayAt4ByIndex_427470(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x427470);
    arg_1->army_slot_used_by_army[arg_2] = 1;
    return arg_2;
}

/* 0x427480 */
uint32_t NetConnection::ClearDwordAtIndexFrom4_427480(int32_t index)
{
    struct NetConnection * self_ = this;
    AM_TRACE(0x427480);
    self_->field_0x004_by_index[index] = 0;
    return (uint32_t)index;
}

/* 0x427490 */
uint32_t NetConnection::fn_427490(void)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x427490);
    return (uint32_t)arg_1->registry_key_handle;
}

/* 0x4274a0 */
uint32_t ObjUntyped::SetField2ec_4274a0(uint32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4274a0);
    ((struct Obj6a5050 *)arg_1)->variant0_source = arg_2;
    return 0;
}

/* 0x4274b0 */
uint32_t ObjUntyped::fn_4274b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4274b0);
    return ((struct Obj6a5050 *)arg_1)->variant0_source;
}

/* 0x4274c0 */
uint32_t AM_STDCALL Table4b4188_RemoveEntryAndShiftDown(int32_t id)
{
    AM_TRACE(0x4274c0);
    int32_t slot = (int32_t)Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0((uint32_t)id);
    if (slot == 0) {
        return 0;
    }
    g_obj_4b4188->slot_count--;
    if (id != -1) {
        ((struct ObjUntyped *)(id))->Net_RemovePlayer();
    }
    int32_t removed = g_obj_4b4188->army_slots[slot];
    for (int32_t i = slot; i < g_obj_4b4188->slot_count; i++) {
        g_obj_4b4188->army_slots[i] = g_obj_4b4188->army_slots[i + 1];
        g_obj_4b4188->player_id_by_army[i] = g_obj_4b4188->player_id_by_army[i + 1];
        g_obj_4b4188->army_ready_state[i] = g_obj_4b4188->army_ready_state[i + 1];
        strcpy(g_obj_4b4188->army_name_buffers[i], g_obj_4b4188->army_name_buffers[i + 1]);
        g_obj_4b4188->army_slot_used_by_army[i] = g_obj_4b4188->army_slot_used_by_army[i + 1];
        g_obj_4b4188->bad_checksum_count_by_army[i] = g_obj_4b4188->bad_checksum_count_by_army[i + 1];
        g_obj_4b4188->unanswered_send_count_by_army[i] = g_obj_4b4188->unanswered_send_count_by_army[i + 1];
        g_obj_4b4188->field_0x270_by_army[i] = g_obj_4b4188->field_0x270_by_army[i + 1];
        g_obj_4b4188->last_receive_tick_by_army[i] = g_obj_4b4188->last_receive_tick_by_army[i + 1];
    }
    g_obj_4b4188->player_id_by_army[g_obj_4b4188->slot_count] = 0;
    g_obj_4b4188->army_slot_used_by_army[g_obj_4b4188->slot_count] = 0;
    g_obj_4b4188->army_name_buffers[g_obj_4b4188->slot_count][0] = 0;
    g_obj_4b4188->army_slots[g_obj_4b4188->slot_count] = removed;
    return 1;
}

/* 0x427630 */
uint32_t NetConnection::RemovePlayer_427630(int32_t arg_2)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x427630);
    int32_t eax = arg_1->net_session_active;
    if (eax == 0) {
        return 0;
    }
    if (arg_2 == 0) {
        return 0;
    }
    if (arg_2 == -1) {
        return 0;
    }
    ((struct ObjUntyped *)(arg_2))->Net_RemovePlayer();
    uint32_t esi = Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0((uint32_t)arg_2);
    if (esi == 0) {
        return 0;
    }
    struct NetConnection *p_obj = g_obj_4b4188;
    ((int32_t *)p_obj)[0x240 / 4 + esi] = -1;
    ((struct NetConnection *)(p_obj))->ClearDwordAtIndexFrom4_427480((int32_t)esi);
    if (esi == 1) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x400);
    }
    if (esi == 2) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x800);
    }
    if (esi == 3) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x1000);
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
    if (esi == 1) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x8000);
    }
    if (esi == 2) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x10000);
    }
    if (esi == 3) {
        ((struct Game *)(g_game))->Game_ClearFlags(0x20000);
    }
    int32_t sub_state = ((struct Game *)(g_game))->GameState_GetSubState();
    if (sub_state == 2) {
        ((int32_t *)p_obj)[0x2ac / 4 + esi] = 1;
    }
    return 1;
}

/* 0x427780 */
uint32_t NetConnection::NetConnection_NoFlaggedSlot_427780(void)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x427780);
    int32_t count = g_obj_4b4188->slot_count;

    if (count <= 0) {
        return 1;
    }

    for (int32_t i = 0; i < count; i++) {
        int32_t entry = arg_1->player_id_by_army[i];
        if (entry != 0 && entry != -1 &&
            arg_1->army_ready_state[i] != 0) {
            return 0;
        }
    }

    return 1;
}

/* 0x4277d0 */
uint32_t NetConnection::AllValidSlotsHaveFlag2bc_4277d0(void)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x4277d0);
    int32_t count = g_obj_4b4188->slot_count;
    int32_t i;

    if (count <= 0) {
        return 1;
    }

    for (i = 0; i < count; i++) {
        int32_t army = arg_1->player_id_by_army[i];
        if (army != 0 && army != -1 && arg_1->field_0x2bc_by_army[i] == 0) {
            return 0;
        }
    }

    return 1;
}

/* 0x427820 */
uint32_t ObjUntyped::Obj_GetArmyDwordByOwnerBits_427820(void)
{
    int32_t arg = (int32_t)this;
    AM_TRACE(0x427820);
    int32_t v = arg >> 0x1a;
    v &= 0x7;
    v--;
    if (v == -1) {
        return 1;
    }
    uint32_t idx = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(v);
    return g_armies[idx].active;
}
