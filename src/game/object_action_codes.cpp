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

/* 0x439c50 */
int32_t AM_FASTCALL ActionState_SetAction(int32_t action_id, int32_t alternate_action, uint32_t requested_direction, int32_t unused, struct ActionState *action_state)
{
    struct Sprite *image = action_state->sprite;
    struct Trooper *unit = image->unit;
    const struct ActionStep *action_step;
    int16_t frame;
    int32_t adjusted_direction;
    int32_t result;

    (void)unused;
    if (action_id == 5 || action_id == 6 || action_id == 7) {
        switch (unit->weapon->type) {
        case 2:
        case 3:
        case 4:
            if (alternate_action == 13)
                alternate_action = 11;
            break;
        case 5:
        case 11:
        case 12:
            alternate_action = 11;
            break;
        }
        if (alternate_action != ((struct ObjUntyped *)(action_state))->ActionState_GetSequenceAction())
            action_id = alternate_action;
    }

    action_step = (const struct ActionStep *)(intptr_t)ActionState_ResolveStep(action_state, action_id);
    action_state->requested_action = action_id;
    frame = action_step->sequence_id;
    result = action_step->step_flag != 0;
    if (unit->use_aim_direction)
        requested_direction = unit->aim_direction;
    adjusted_direction = (int16_t)Sprite_AdjustSequenceDirection(image, frame, requested_direction);

    if (action_id >= 5 && action_id <= 7) {
        if (((struct Weapon *)(unit->weapon))->IsReloaded()) {
            Unit_StoreFireAimOnce(unit, (uint32_t)adjusted_direction);
            if (frame == -1) {
                ((struct Sprite *)((struct Sprite *)unit->weapon))->Weapon_ResetReload();
                ((struct ObjUntyped *)(unit))->Unit_DispatchWeaponFire();
            } else {
                Sprite_SetFrameCallback(image, (void (*)(struct Sprite *))(void *)am_fnaddr_of(&Sprite::FireWeaponAndClearCallback), 0xffffffffu,
                          (uint16_t)action_step->callback_sequence_id);
            }
        } else {
            Unit_RefreshFireAim(unit, (uint32_t)adjusted_direction);
            if (action_id == 6 && action_state->action != 4) {
                action_id = 4;
                action_step = (const struct ActionStep *)(intptr_t)ActionState_ResolveStep(action_state, 4);
                frame = action_step->sequence_id;
            } else {
                frame = -1;
            }
            result = 0;
        }
    } else {
        unit->use_aim_direction = 0;
    }

    if (action_id >= 15 && action_id <= 17) {
        if (frame != image->sequence_id) {
            Sprite_ActivateChain(image, 0);
            Sprite_RestartSequence(image, frame, adjusted_direction);
        }
    } else if (action_id >= 15 && action_id <= 20) {
        Sprite_ActivateChain(image, 0);
        Sprite_RestartSequence(image, frame, adjusted_direction);
    } else {
        if (action_id == 22) {
            Sprite_DeactivateChain(image, 1);
            Sprite_AdvancePosition(image, 0, 0);
            return 1;
        }
        if (frame == 13) {
            int32_t direction_step = image->current_sequence->angle_step;
            int32_t index = ((direction_step / 2 + adjusted_direction) & 0xff) / direction_step;
            if (image->direction_slot != index)
                frame = Math_SubtractWrappedAngles(index, image->direction_slot) >= 0x80 ? 0x44 : 0x36;
        }
        Sprite_ActivateChain(image, 0);
        Sprite_SetNextSequenceAndAngle(image, frame, adjusted_direction);
    }

    ((struct Sprite *)(image))->AdvanceChainFrames();
    Sprite_AdvancePosition(image, 0, 0);
    ((struct ActionState *)(action_state))->ProcessSpriteOverlaps();
    image->flags &= 0xbfffffffu;
    if (unit->flags_0x4_image_bit30_0x8_seq63_64 & 4)
        image->flags |= 0x40000000u;
    action_state->action = action_id;
    action_state->sequence_id = image->sequence_id;
    action_state->last_direction = (int32_t)requested_direction;
    action_state->direction = (int32_t)requested_direction;
    return result;
}

/* 0x439f10 */
int32_t ObjUntyped::ActionState_GetStepFlag(uint32_t action_state)
{
    int32_t action_id = (int32_t)this;

    if (action_id >= 0xf && action_id <= 0x14)
        return 1;

    const struct ActionStep *record =
        (const struct ActionStep *)(intptr_t)ActionState_ResolveStep(
            (struct ActionState *)(intptr_t)action_state, action_id);
    return record->step_flag;
}

/* 0x439f40 */
uint32_t AM_FASTCALL ActionState_HasCompletedSequence(int32_t action_id, struct ActionState *action_state)
{
    const int16_t *action_step;
    struct Sprite *e4;
    struct AnimationSequence *seq;

    action_step = (const int16_t *)ActionState_ResolveStep(action_state, action_id);
    if (action_id == 0x14)
        return 1;
    e4 = action_state->sprite;
    seq = e4->current_sequence;
    if (seq == NULL)
        return 0;
    if (action_step[0] != -2 && action_step[2] != action_state->sequence_id)
        return 0;
    return e4->frame_index == seq->frame_count - 1;
}

/* 0x439fa0 */
uint32_t AM_FASTCALL ActionState_ProjectPosition(int32_t action_id, int32_t alternate_action, uint32_t requested_direction, int32_t apply_movement, struct ActionState *action_state)
{

    const volatile struct Sprite *linked_sprite = action_state->sprite;
    const struct Trooper *trooper = linked_sprite->unit;
    if (action_id >= 15 && action_id <= 20)
        return ((struct ActionState *)((int32_t)(intptr_t)action_state))->GetSpritePosition();

    if (action_id >= 5 && action_id <= 7) {
        switch (trooper->weapon->type) {
        case 2:
        case 3:
        case 4:
            if (alternate_action == 13)
                alternate_action = 11;
            break;
        case 5:
        case 11:
        case 12:
            alternate_action = 11;
            break;
        }
        if (alternate_action != ((struct ObjUntyped *)(action_state))->ActionState_GetSequenceAction())
            action_id = alternate_action;
    }

    const volatile int16_t *action_step = (const volatile int16_t *)(intptr_t)ActionState_ResolveStep(action_state, action_id);
    int32_t sequence_id = *action_step;
    if (trooper->use_aim_direction)
        requested_direction = trooper->aim_direction;

    int32_t adjusted_direction = (int16_t)Sprite_AdjustSequenceDirection((struct Sprite *)((int32_t)(intptr_t)action_state->sprite), sequence_id, requested_direction);
    if (action_id >= 5 && action_id <= 7 && !((struct Weapon *)((int32_t)(intptr_t)trooper->weapon))->IsReloaded()) {
        sequence_id = -1;
        if (action_id == 6 && action_state->action != 4) {
            action_step = (const volatile int16_t *)(intptr_t)ActionState_ResolveStep(action_state, 4);
            sequence_id = *action_step;
        }
    }

    uint64_t position_deltas = Sprite_ProjectSequenceDisplacement(action_state->sprite, (uint32_t)sequence_id, (uint32_t)adjusted_direction, apply_movement != 0);
    const struct Sprite *position = action_state->sprite;
    uint32_t projected_x = (uint32_t)(int32_t)position->x + (uint32_t)position_deltas;
    action_state->frame_position_x = (int32_t)projected_x;
    uint32_t projected_y = (uint32_t)(int32_t)position->y + (uint32_t)(position_deltas >> 32);
    action_state->frame_position_y = (int32_t)projected_y;
    return (projected_y << 16) | (uint16_t)projected_x;
}

/* 0x43a0f0 */
int32_t AM_FASTCALL ActionState_ResolveStep(struct ActionState *action_state, int32_t action_id)
{

    struct SequenceActions *row =
        g_actionRecordRows[action_state->sprite_row] + action_state->sequence_id;
    uint8_t *base = (uint8_t *)row->base_steps;
    struct ActionStep *record =
        (struct ActionStep *)row->steps + action_id;

    if (row->steps == NULL)
        return (int32_t)(intptr_t)(base + (uint32_t)action_id * 6U);

    if ((uint16_t)record->sequence_id == 0xff80U) {
        int32_t relative_step_index = record->step_flag;
        return (int32_t)(intptr_t)(base +
            (uint32_t)(action_id - relative_step_index) * 6U);
    }

    return (int32_t)(intptr_t)record;
}

/* 0x43a140 */
int32_t ObjUntyped::ActionState_GetSequenceAction(void)
{
    const struct ActionState * action_state = (const struct ActionState *)this;
    return g_actionRecordRows[action_state->sprite_row][action_state->sequence_id].sequence_action;
}

/* 0x43a160 */
int32_t AM_FASTCALL ActionState_GetSequenceActionFromSecondArgument(int32_t unused, const struct ActionState *action_state)
{
    (void)unused;
    return ((struct ObjUntyped *)(action_state))->ActionState_GetSequenceAction();
}

/* 0x43a170 */
uint32_t ObjUntyped::Object_ResolveUnitId(void)
{
    int32_t object_id = (int32_t)this;

    uint32_t object_type_index = (uint32_t)object_id;
    object_type_index = object_type_index >> OBJID_TYPE_SHIFT;
    object_type_index = object_type_index & OBJID_TYPE_MASK;
    object_type_index = object_type_index - 1;

    if (object_type_index == OBJ_TYPE_TROOPER - 1) {
        return (uint32_t)((struct ObjUntyped *)(object_id))->ArmyItem_FindTrooperById();
    }
    if (object_type_index == OBJ_TYPE_SARGE - 1) {
        return (uint32_t)((struct ObjUntyped *)(object_id))->Army_GetSargeByObjectId();
    }
    return 0;
}

/* 0x43a190 */
uint32_t Sprite::FireWeaponAndClearCallback(void)
{
    struct Sprite * sprite = this;
    struct Sarge *target = sprite->linked_unit;
    ((struct Sprite *)((struct Sprite *)target->current_weapon))->Weapon_ResetReload();
    ((struct ObjUntyped *)(target))->Unit_DispatchWeaponFire();
    return ((struct Sprite *)(sprite))->ClearFrameCallback();
}

/* 0x43a1b0 */
uint32_t ObjUntyped::Unit_DispatchWeaponFire(void)
{
    void * unit = (void *)this;
    ((struct Sarge *)unit)->fire_pending = 0x0;
    if ((((uint32_t)*(int **)unit) >> OBJID_TYPE_SHIFT & OBJID_TYPE_MASK) == OBJ_TYPE_TROOPER) {
        ((struct Trooper *)(unit))->FireWeapon();
        return 0;
    }
    ((struct Sarge *)(unit))->Object_UseWeapon();
    return 0;
}

/* 0x43a1d0 */
uint32_t AM_FASTCALL Unit_StoreFireAimOnce(void *unit, uint32_t aim_direction)
{
    int32_t object_id;
    object_id = *(int32_t *)unit;
    int32_t army_index;
    army_index = object_id >> OBJID_ARMY_SHIFT;
    army_index &= OBJID_ARMY_MASK;
    army_index--;
    if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() == 0) {
        goto	end;
    }
    object_id = *(int32_t *)unit;
    int32_t object_type_index;
    object_type_index = object_id >> OBJID_TYPE_SHIFT;
    object_type_index &= OBJID_TYPE_MASK;
    object_type_index--;
    if (object_type_index == OBJ_TYPE_SARGE - 1) {
        ((struct Sarge *)(unit))->Object_StoreFireParameters();
        goto	end;
    }
    if (((char *)unit)[0x26] == 0) {
        ((char *)unit)[0x26] = 1;
        if (object_type_index == OBJ_TYPE_TROOPER - 1) {
            Trooper_CalculateAim((struct Trooper *)(unit), aim_direction);
        }
    }
end:
    return 0;
}

/* 0x43a220 */
uint32_t AM_FASTCALL Unit_RefreshFireAim(void *unit, uint32_t aim_direction)
{
    int32_t unit_address;
    unit_address = (int32_t)unit;
    uint32_t direction_argument;
    direction_argument = aim_direction;
    int32_t decoded_id_index;
    decoded_id_index = *(int32_t *)unit_address;
    decoded_id_index >>= OBJID_ARMY_SHIFT;
    decoded_id_index &= OBJID_ARMY_MASK;
    decoded_id_index--;
    if (((struct ObjUntyped *)(decoded_id_index))->Army_IsLocallyControlled() == 0) {
        goto	end;
    }
    decoded_id_index = *(int32_t *)unit_address;
    decoded_id_index >>= OBJID_TYPE_SHIFT;
    decoded_id_index &= OBJID_TYPE_MASK;
    decoded_id_index--;
    if (decoded_id_index == 5) {
        ((struct Sarge *)(unit_address))->Object_StoreFireParameters();
        goto	end;
    }
    ((char *)unit)[0x26] = 1;
    if (decoded_id_index == 4) {
        Trooper_CalculateAim((struct Trooper *)(unit_address), direction_argument);
    }
end:
    return 0;
}

/* 0x43a270 */
uint32_t AM_FASTCALL Action_TestHeightThreshold(uint32_t action_id, int16_t height_threshold)
{
    int32_t action_height = ((struct ObjUntyped *)(action_id))->Action_GetHeight();
    if (action_height < 0) {
        return 0;
    }
    if (action_height < (int32_t)height_threshold) {
        return 0;
    }
    return 1;
}

/* 0x43a290 */
uint32_t ObjUntyped::ActionState_IsActionInRange(void)
{
    int32_t action_state = (int32_t)this;
    if (action_state != 0) {
        if (7 < ((struct NetConnection *)action_state)->send_ring_index && ((struct NetConnection *)action_state)->send_ring_index < 0xb) {
            return 1;
        }
    }
    return 0;
}

/* 0x43a2b0 */
uint32_t ObjUntyped::Action_GetHeight(void)
{
    int32_t action_id = (int32_t)this;
    if (action_id == 0xb) {
        return 6;
    }
    if (action_id == 0xc) {
        return 8;
    }
    if (action_id == 0xd) {
        return 4;
    }
    return 0xffffffff;
}

/* 0x43a2e0 */
uint32_t ActionState::GetSpritePosition(void)
{
    struct ActionState * action_state = this;
    return action_state->sprite->packed_point;
}

/* 0x43a2f0 */
uint32_t AM_FASTCALL Sprite_AdjustSequenceDirection(struct Sprite *sprite, int32_t index, uint32_t base_direction)
{

    if (index == -1) {
        index = sprite->sequence_id;
    }

    if (index == 0x3f || index == 0x40) {
        return (uint32_t)((struct ObjUntyped *)((int32_t)(int16_t)base_direction + 0x80))->Math_WrapAngle();
    }
    if (index == 0x32 || index == 0x33 || index == 0x34) {
        return (uint32_t)((struct ObjUntyped *)((int32_t)(int16_t)base_direction + 0x40))->Math_WrapAngle();
    }
    if (index == 0x13 || index == 0x31 || index == 0x35) {
        return (uint32_t)((struct ObjUntyped *)((int32_t)(int16_t)base_direction - 0x40))->Math_WrapAngle();
    }

    return base_direction;
}
