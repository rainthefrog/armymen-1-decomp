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

#include "hybrid/028_army_2.h"

/* 0x418420 */
uint32_t ObjE4::ObjE4_ClearAndAppendRecord_418420(void)
{
    struct ObjE4 * obj = this;
    AM_TRACE(0x418420);
    struct Vehicle *param = (struct Vehicle *)obj->field_0x00c;
    ((struct Vehicle *)(param))->Obj_RunAndClearIfField148Eq2();
    ((struct ObjE4 *)(obj))->ObjE4_ClearCC_D0_414860();
    ((struct ObjUntyped *)(param))->Records6a99c0_AppendAndInitFromObj_46c3d0();
    Obj_IncrementGridMaskAndSetField148(param, 1);
    param->field_0x068 = 3;
    return 1;
}

/* 0x418460 */
int32_t AM_FASTCALL Obj416430_Damage_418460(void *arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4, int32_t arg_5)
{
    AM_TRACE(0x418460);
    struct Vehicle *obj = (struct Vehicle *)arg_1;
    int32_t amount = arg_2;
    int32_t army = (int32_t)((obj->packed_type_flags >> 26) & 7) - 1;
    int32_t old_hp, keep;
    struct ArmyItem *other;

    if (obj->reverse_link != NULL && g_invulnerable != 0 && army == 0)
        return (int16_t)obj->field_0x01c;
    old_hp = (int16_t)obj->field_0x01c;
    if (arg_3 == 6) {
        Audio_PlayBufferScaledByCategory1(0x3fd, (int32_t)(uintptr_t)obj);
        Rand_Call44cba0RandomTimes(arg_4, ((struct ObjUntyped *)(army))->Table4f75e8_GetEntry_418ba0(), 0);
    }
    if (((struct ObjUntyped *)(army))->Army_IsOccupied_41ac10() == 0) {
        NetMsg_SendSubtype1((const uint32_t *)obj, (uint32_t)amount, (uint32_t)arg_3,
                            (const struct Pair434450 *)(uintptr_t)arg_4);
        return (int16_t)obj->field_0x01c;
    }
    other = (struct ArmyItem *)((struct ObjUntyped *)(arg_5))->ObjId_Lookup();
    if (other != NULL) {
        if (((other->unit_type >> 22) & 0xf) - 1 == 4)
            other = other->field_0x094_item;
        ArmyItem_SetDefenderTarget_423300(other, (struct ArmyItem *)obj);
    }
    if (old_hp == 0)
        return 0;
    if ((int16_t)obj->field_0x01c <= amount) {
        ((struct Vehicle *)(obj))->Obj416430_EnterState2AndClearArmyLinks_4185f0();
        if ((((uint32_t)arg_5 >> 22) & 0xf) - 1 == 5)
            g_armies[(int32_t)(((uint32_t)arg_5 >> 26) & 7) - 1].kills_by_kind5_attacker++;
    } else {
        if (arg_3 == 7 && amount > 1) {
            keep = amount;
            if ((lib_rand() & 0xff) < 0x60)
                keep = amount - 1;
        } else {
            keep = obj->field_0x0c6_s16 / 10;
            if (amount > 1 && keep >= amount)
                amount = keep + 1;
        }
        if (keep < amount)
            obj->field_0x01c = (uint16_t)(obj->field_0x01c + (keep - amount));
    }
    Obj_Dispatch44f080_Type4_IfArgsMatch(obj, old_hp, (int16_t)obj->field_0x01c, (int16_t)obj->max_health);
    return (int16_t)obj->field_0x01c;
}

/* 0x4185f0 */
uint32_t Vehicle::Obj416430_EnterState2AndClearArmyLinks_4185f0(void)
{
    struct Vehicle * self = this;
    AM_TRACE(0x4185f0);
    int32_t army_plus_one = OBJID_ARMY_PLUS1(self->packed_type_flags);
    struct ObjE4 *sprites = self->sprite;
    self->field_0x068 = 2;
    self->field_0x01c = 0;
    ++AM_AT(uint32_t, (uintptr_t)a_4f7800 + army_plus_one * sizeof(struct Army));

    if (self->target_node != NULL) {
        Nop_41d340();
        ((struct ObjUntyped *)(self->target_node))->Obj_Unlink_423540();
        self->target_node = NULL;
        Nop_41d340();
    }

    self->requested_speed = 0;
    sprites[0].speed = 0;
    Obj_SetField9eUnlessMinus1_4148f0(&sprites[0], 0x55);
    Obj_SetField9eUnlessMinus1_4148f0(&sprites[1], 0);
    ObjE4_SetFrameCallback(sprites, (AM_THISCALL void (*)(struct ObjE4 *))(void *)am_fnaddr_of(&ObjE4::ObjE4_ClearAndAppendRecord_418420), 0, 0x54);
    Rect_AppendRandomFields_44d1c0((int32_t)((self->packed_type_flags >> 16) & 0x3f) - 1,
              (uintptr_t)&sprites->packed_point, sprites->field_0x008);
    ((struct Vehicle *)(self))->Obj_RunAndClearIfField148Eq2();
    self->stored_pos = self->packed_point;
    Obj_SetPosNotifyCell_44b080((uintptr_t)self, (uintptr_t)a_4e3aa4);

    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(self->packed_type_flags) - 1))->Army_IsOccupied_41ac10()) {
        ((struct Vehicle *)(self))->NetMsg_SendSubtype13h();
        Obj_ControlLoopedAudioHandle((intptr_t)self, 6);
    }

    struct Obj4490d0 *region = ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(self->packed_type_flags) - 1))->Army_GetObj4490d0();
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(region->field_0x000) - 1))->Army_IsOccupied_41ac10()
        && region->vehicle == self) {
        ((struct Obj4490d0 *)(region))->Obj4490d0_UnlinkAndPlaceAtNearbyCell();
    }

    struct Army *army = Army_Get((int32_t)OBJID_ARMY_PLUS1(self->packed_type_flags) - 1);
    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(self->packed_type_flags) - 1))->Army_IsOccupied_41ac10()) {
        for (struct ArmyItem *item = army->items_begin;
             (uintptr_t)item < (uintptr_t)army->items_end; ++item) {
            if (item->field_0x0ac_link != self || item->field_0x070 == 1)
                continue;

            item->field_0x0ac_link = NULL;
            for (int32_t i = 0; i <= item->last_used_index; ++i) {
                struct Trooper *unit = item->unit_slots[i];
                Obj43b480_SubtractField1cAndHandleZero_43c350(unit, (int32_t)unit->hit_points,
                          0, unit->field_0x004_packed, 0);
            }
        }
    }

    return ((struct SightedObject *)((struct SightedObject *)self))->Obj_Dispatch44f080_Type3();
}

/* 0x4187b0 */
uint32_t AM_FASTCALL Obj_ControlLoopedAudioHandle(int32_t object, int32_t command)
{
    AM_TRACE(0x4187b0);
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)object;

    uint32_t type_flags = ((const volatile struct Vehicle *)obj)->packed_type_flags;

    switch (command) {
    case 4: {
        int32_t level = obj->requested_speed * 100 / obj->forward_speed_limit;
        if (level < 0)
            level = -level;
        if (level < 20)
            level = 20;

        int32_t handle = obj->looped_audio_handle;
        if (handle != -1)
            return Audio_SetVolumeFromPercent(handle, level, 0);

        const int32_t *sound_ids = (const int *)(a_4b2b50);
        int32_t index = (int32_t)((type_flags >> 16) & 0x3f) - 1;
        int32_t sound_id = sound_ids[index];
        uint32_t result = ((struct ObjUntyped *)(sound_id))->Audio_FindEntryById();
        int missing = result == UINT32_MAX;
        handle = Audio_CreateBufferDispatchByFlags(g_4e2130, sound_id, 0, 0x801);
        result = (uint32_t)handle;
        if (missing)
            result = Audio_AddEntry(sound_id, handle, 1);

        obj->looped_audio_handle = handle;
        if (handle == -1)
            return result;

        ((struct ObjUntyped *)(handle))->Audio_StartEntryById();
        return Audio_SetVolumeFromPercent(handle, level, 0);
    }
    case 5:
        if (obj->looped_audio_handle != -1)
            return Audio_SetVolumeFromPercent(obj->looped_audio_handle, 0, 0);
        return 1;
    case 6:
        if (obj->looped_audio_handle != -1) {
            ((struct ObjUntyped *)(obj->looped_audio_handle))->Table4e3ac8_ReleaseEntry();
            uint32_t result = ((struct ObjUntyped *)(obj->looped_audio_handle))->Table4d8108_ClearEntryById();
            obj->looped_audio_handle = -1;
            return result;
        }
        return 0;
    default:
        return (uint32_t)command - 6u;
    }
}

/* 0x4188c0 */
struct ArmyItem * ObjUntyped::Army_GetItemById(void)
{
    uint32_t id = (uint32_t)this;
    AM_TRACE(0x4188c0);
    int army = (int)OBJID_ARMY_PLUS1(id) - 1;
    if (g_armies[army].active != 0) {
        struct ArmyItem *item = Army_Get(army)->items[(id & 0xffff) - 1];
        if (item->unit_type == id)
            return item;
    }
    return NULL;
}

/* 0x418910 */
void Sarge_EnterOrExitVehicle_418910(void)
{
    AM_TRACE(0x418910);

    struct Obj4490d0 *sarge = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (g_4b8a88 != 0) {
        return;
    }

    struct Vehicle *vehicle = sarge->vehicle;
    if (vehicle != NULL) {
        if (vehicle->requested_speed == 0) {
            Obj_ControlLoopedAudioHandle((int32_t)vehicle, 6);
            ((struct Obj4490d0 *)(sarge))->Obj4490d0_UnlinkAndPlaceAtNearbyCell();
        }
        return;
    }

    struct Army *army = Army_Get(0);
    struct Vehicle *best = NULL;
    int32_t best_dist = 0x2710;

    for (int32_t i = 0; i < (int8_t)army->deploy_count; i++) {
        struct Vehicle *cand = army->vehicles[i];
        if (cand == NULL || cand->field_0x068 != 1 || cand->collision_mode != 0) {
            continue;
        }

        uint32_t pos = (uint32_t)((struct ObjHead *)((struct ObjHead *)cand))->ObjHead_449d10();
        int16_t x = (int16_t)pos;
        int16_t y = (int16_t)(pos >> 16);
        int32_t cell = ((int32_t)y >> 4) * (int32_t)(uint32_t)g_4e368c + ((int32_t)x >> 4);

        int32_t dist = Map_ApproxDistanceCells((uint32_t)cell, (uint32_t)sarge->field_0x00c);
        if (dist <= 6 && dist < best_dist) {
            best_dist = dist;
            best = cand;
        }
    }

    if (best != NULL) {
        Army_EnterVehicle((struct Obj4490d0 *)((int32_t)sarge), (struct Vehicle *)((int32_t)best));
    }
}

/* 0x418a20 */
int32_t AM_FASTCALL Army_CollectItemsMatchingIdField(uint32_t arg_1, int32_t arg_2, void *arg_3)
{
    AM_TRACE(0x418a20);
    struct Army *army = Army_Get(arg_1);
    int8_t count = (int8_t)army->deploy_count;
    int32_t result = 0;
    if (count <= 0) {
        return 0;
    }
    uint32_t *dst = (uint32_t *)arg_3;
    for (int32_t i = 0; i < count; i++) {
        struct ArmyItem *item = army->items[i];
        if (item->unit_count == 0) {
            uint32_t val = item->unit_type;
            int32_t extracted = (int32_t)((val >> 16) & 0x3f) - 1;
            if (extracted == arg_2) {
                *dst = val;
                dst++;
                result++;
            }
        }
    }
    return result;
}

/* 0x418a80 */
uint32_t AM_FASTCALL Obj_IsDxAtMostKindValuePlusCellNibble_418a80(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x418a80);
    int32_t value = ((struct ObjHead *)((struct ObjHead *)(uintptr_t)arg_1))->Obj_GetKindValuePlusCellNibble_449f20();
    return ((int32_t)(int16_t)arg_2 <= value) ? 1u : 0u;
}

/* 0x418aa0 */
uint32_t ReleaseLoopedAudio_418aa0(void)
{
    AM_TRACE(0x418aa0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->vehicle != NULL) {
        return Obj_ControlLoopedAudioHandle((int32_t)(uintptr_t)obj->vehicle, 6);
    }
    return 0;
}

/* 0x418ac0 */
uint32_t Obj4490d0_ControlLoopedAudioIfField2D0_418ac0(void)
{
    AM_TRACE(0x418ac0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->vehicle != NULL) {
        return Obj_ControlLoopedAudioHandle((int32_t)(uintptr_t)obj->vehicle, 4);
    }
    return 0;
}

/* 0x418ae0 */
void Block4f7808_ZeroFill(void)
{
    AM_TRACE(0x418ae0);
    g_4fdfa8 = 0;
    g_4fdfac = 0;
    memset(g_4f7808_block, 0, 0x19e8 * 4);
}

/* 0x418b00 */
uint32_t Armies_FreeAllWithBufs_418b00(void)
{
    AM_TRACE(0x418b00);
    Bufs6968ac_6968b0_FreeAll();
    return Armies_FreeAndClearAll();
}
