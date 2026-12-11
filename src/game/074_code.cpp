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

#include "hybrid/074_code.h"

/* 0x439c50 */
AM_FASTCALL int32_t Obj4395b0_SetAction_439c50(int32_t action, int32_t alternate, uint32_t direction,
                              int32_t unused, struct ActionState *obj)
{
    AM_TRACE(0x439c50);
    struct ObjE4 *image = obj->sprite;
    struct Trooper *unit = image->field_0x00c_unit;
    const struct ActionStep *record;
    int16_t frame;
    int32_t adjusted;
    int32_t result;

    (void)unused;
    if (action == 5 || action == 6 || action == 7) {
        switch (unit->weapon->kind) {
        case 2:
        case 3:
        case 4:
            if (alternate == 13)
                alternate = 11;
            break;
        case 5:
        case 11:
        case 12:
            alternate = 11;
            break;
        }
        if (alternate != Obj4395b0_GetTable4b83b0Entry8_43a140(obj))
            action = alternate;
    }

    record = (const struct ActionStep *)(intptr_t)Table4b83b0_GetEntryPtr(obj, action);
    obj->requested_action = action;
    frame = record->frame;
    result = record->field_0x002 != 0;
    if (unit->use_aim_direction)
        direction = unit->aim_direction;
    adjusted = (int16_t)Obj_Mod256ArgIfIdIn13_31to35_3f_40_43a2f0(image, frame, direction);

    if (action >= 5 && action <= 7) {
        if (Weapon_IntervalElapsed_446120(unit->weapon)) {
            Fire_ProcessOrStoreTargetRange_43a1d0(unit, (uint32_t)adjusted);
            if (frame == -1) {
                Obj_ClearWeaponElapsedMs_446110((struct ObjE4 *)unit->weapon);
                Obj_ClearByte26_UpdateIfBits22to25Eq5Else447c30(unit);
            } else {
                ObjE4_SetFrameCallback(image, (AM_THISCALL void (*)(struct ObjE4 *))Obj_ClearByte26AndClearCC_43a190, 0xffffffffu,
                          (uint16_t)record->callback_sequence_id);
            }
        } else {
            Fire_ProcessOrStoreTargetRange_43a220(unit, (uint32_t)adjusted);
            if (action == 6 && obj->action != 4) {
                action = 4;
                record = (const struct ActionStep *)(intptr_t)Table4b83b0_GetEntryPtr(obj, 4);
                frame = record->frame;
            } else {
                frame = -1;
            }
            result = 0;
        }
    } else {
        unit->use_aim_direction = 0;
    }

    if (action >= 15 && action <= 17) {
        if (frame != image->sequence_id) {
            ObjE4_SetFlag1Chain_414770(image, 0);
            ObjE4_SetField9E_414900(image, frame, adjusted);
        }
    } else if (action >= 15 && action <= 20) {
        ObjE4_SetFlag1Chain_414770(image, 0);
        ObjE4_SetField9E_414900(image, frame, adjusted);
    } else {
        if (action == 22) {
            ObjE4_ClearBit0Chain_4147c0(image, 1);
            Obj_AdvancePositionByVelocity(image, 0, 0);
            return 1;
        }
        if (frame == 13) {
            int32_t count = image->current_sequence->direction_step;
            int32_t index = ((count / 2 + adjusted) & 0xff) / count;
            if (image->dir_slot != index)
                frame = Math_SubtractMod256(index, image->dir_slot) >= 0x80 ? 0x44 : 0x36;
        }
        ObjE4_SetFlag1Chain_414770(image, 0);
        ObjE4_SetDirTarget_414880(image, frame, adjusted);
    }

    ObjChain_AdvanceAnimFrames_415200(image);
    Obj_AdvancePositionByVelocity(image, 0, 0);
    Obj_CollectHitsAndVisitSurroundingCells_439800(obj);
    image->flags_linked_0x2 &= 0xbfffffffu;
    if (unit->flags_0x4_image_bit30_0x8_seq63_64 & 4)
        image->flags_linked_0x2 |= 0x40000000u;
    obj->action = action;
    obj->entry_index = image->sequence_id;
    obj->last_direction = (int32_t)direction;
    obj->direction = (int32_t)direction;
    return result;
}

/* 0x439f10 */
AM_THISCALL int32_t Table4b83b0_GetEntryWord2OrOneForCodes15To20_439f10(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x439f10);

    if (arg_1 >= 0xf && arg_1 <= 0x14)
        return 1;

    const struct ActionStep *record =
        (const struct ActionStep *)(intptr_t)Table4b83b0_GetEntryPtr(
            (struct ActionState *)(intptr_t)arg_2, arg_1);
    return record->field_0x002;
}

/* 0x439f40 */
AM_FASTCALL uint32_t Obj4395b0_Code14OrSeq_439f40(int32_t code, struct ActionState *obj)
{
    const int16_t *rec;
    struct ObjE4 *e4;
    struct ObjE4Seq *seq;

    AM_TRACE(0x439f40);
    rec = (const int16_t *)Table4b83b0_GetEntryPtr(obj, code);
    if (code == 0x14)
        return 1;
    e4 = obj->sprite;
    seq = e4->current_sequence;
    if (seq == NULL)
        return 0;
    if (rec[0] != -2 && rec[2] != obj->entry_index)
        return 0;
    return e4->frame_index == seq->frame_count - 1;
}

/* 0x439fa0 */
AM_FASTCALL uint32_t Obj43b480_ComputeAndStorePos_439fa0(int32_t action, int32_t alternate, uint32_t direction,
                              int32_t flag, struct ActionState *obj)
{
    AM_TRACE(0x439fa0);

    const volatile struct ObjE4 *image = obj->sprite;
    const struct Trooper *unit = image->field_0x00c_unit;
    if (action >= 15 && action <= 20)
        return Obj_GetPtr1cField10_43a2e0((int32_t)(intptr_t)obj);

    if (action >= 5 && action <= 7) {
        switch (unit->weapon->kind) {
        case 2:
        case 3:
        case 4:
            if (alternate == 13)
                alternate = 11;
            break;
        case 5:
        case 11:
        case 12:
            alternate = 11;
            break;
        }
        if (alternate != Obj4395b0_GetTable4b83b0Entry8_43a140(obj))
            action = alternate;
    }

    const volatile int16_t *record = (const volatile int16_t *)(intptr_t)Table4b83b0_GetEntryPtr(obj, action);
    int32_t index = *record;
    if (unit->use_aim_direction)
        direction = unit->aim_direction;

    int32_t adjusted = (int16_t)Obj_Mod256ArgIfIdIn13_31to35_3f_40_43a2f0((struct ObjE4 *)((int32_t)(intptr_t)obj->sprite), index, direction);
    if (action >= 5 && action <= 7 && !Weapon_IntervalElapsed_446120((int32_t)(intptr_t)unit->weapon)) {
        index = -1;
        if (action == 6 && obj->action != 4) {
            record = (const volatile int16_t *)(intptr_t)Table4b83b0_GetEntryPtr(obj, 4);
            index = *record;
        }
    }

    uint64_t offsets = ObjE4_AccumulateDirDelta_414ff0(obj->sprite, (uint32_t)index, (uint32_t)adjusted, flag != 0);
    const struct ObjE4 *position = obj->sprite;
    uint32_t x = (uint32_t)(int32_t)position->x + (uint32_t)offsets;
    obj->frame_position_x = (int32_t)x;
    uint32_t y = (uint32_t)(int32_t)position->y + (uint32_t)(offsets >> 32);
    obj->frame_position_y = (int32_t)y;
    return (y << 16) | (uint16_t)x;
}

/* 0x43a0f0 */
AM_FASTCALL int32_t Table4b83b0_GetEntryPtr(struct ActionState *arg_1, int32_t arg_2)
{
    AM_TRACE(0x43a0f0);

    struct ActionRecord *row =
        g_4b83b0_table[arg_1->row] + arg_1->entry_index;
    uint8_t *base = (uint8_t *)row->data_base;
    struct ActionStep *record =
        (struct ActionStep *)row->records + arg_2;

    if (row->records == NULL)
        return (int32_t)(intptr_t)(base + (uint32_t)arg_2 * 6U);

    if ((uint16_t)record->frame == 0xff80U) {
        int32_t target = record->field_0x002;
        return (int32_t)(intptr_t)(base +
            (uint32_t)(arg_2 - target) * 6U);
    }

    return (int32_t)(intptr_t)record;
}

/* 0x43a140 */
AM_THISCALL int32_t Obj4395b0_GetTable4b83b0Entry8_43a140(const struct ActionState *obj)
{
    AM_TRACE(0x43a140);
    return g_4b83b0_table[obj->row][obj->entry_index].field_0x008;
}

/* 0x43a160 */
AM_FASTCALL int32_t Forward_Obj4395b0_GetTable4b83b0Entry8_43a160(int32_t unused, const struct ActionState *obj)
{
    (void)unused;
    AM_TRACE(0x43a160);
    return Obj4395b0_GetTable4b83b0Entry8_43a140(obj);
}

/* 0x43a170 */
AM_THISCALL uint32_t ObjId_ResolveByTypeNibble(int32_t this)
{
    AM_TRACE(0x43a170);

    uint32_t val = (uint32_t)this;
    val = val >> 0x16;
    val = val & 0xf;
    val = val - 1;

    if (val == 4) {
        return (uint32_t)ObjId_FindInArmyItemSlots(this);
    }
    if (val == 5) {
        return (uint32_t)ObjId_GetArmyObj4490d0(this);
    }
    return 0;
}

/* 0x43a190 */
AM_THISCALL uint32_t Obj_ClearByte26AndClearCC_43a190(struct ObjE4 *self)
{
    AM_TRACE(0x43a190);
    struct Obj4490d0 *target = self->field_0x00c_army;
    Obj_ClearWeaponElapsedMs_446110((struct ObjE4 *)target->current_weapon);
    Obj_ClearByte26_UpdateIfBits22to25Eq5Else447c30(target);
    return ObjE4_ClearCC_D0_414860(self);
}

/* 0x43a1b0 */
AM_THISCALL uint32_t Obj_ClearByte26_UpdateIfBits22to25Eq5Else447c30(void * arg_1)
{
    AM_TRACE(0x43a1b0);
    ((struct Obj4490d0 *)arg_1)->field_0x026 = 0x0;
    if ((((uint32_t)*(int **)arg_1) >> 0x16 & 0xf) == 5) {
        Obj43b480_FireWeaponFromSpritePoint_43c150(arg_1);
        return 0;
    }
    Obj4490d0_FireOrUseCurrentWeapon_447c30(arg_1);
    return 0;
}

/* 0x43a1d0 */
AM_FASTCALL uint32_t Fire_ProcessOrStoreTargetRange_43a1d0(void * arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43a1d0);
    int32_t ecx;
    ecx = *(int32_t *)arg_1;
    int32_t tmp;
    tmp = ecx >> 0x1a;
    tmp &= 0x7;
    tmp--;
    if (Army_IsOccupied_41ac10(tmp) == 0) {
        goto	end;
    }
    ecx = *(int32_t *)arg_1;
    int32_t eax;
    eax = ecx >> 0x16;
    eax &= 0xf;
    eax--;
    if (eax == 5) {
        Obj_StoreFireRangeAngleAndKind_447d80(arg_1);
        goto	end;
    }
    if (((char *)arg_1)[0x26] == 0) {
        ((char *)arg_1)[0x26] = 1;
        if (eax == 4) {
            Obj_StoreFireRangeAndAngleToTarget_43c280((struct Trooper *)(arg_1), arg_2);
        }
    }
end:
    return 0;
}

/* 0x43a220 */
AM_FASTCALL uint32_t Fire_ProcessOrStoreTargetRange_43a220(void * arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43a220);
    int32_t esi;
    esi = (int32_t)arg_1;
    uint32_t edi;
    edi = arg_2;
    int32_t ecx;
    ecx = *(int32_t *)esi;
    ecx >>= 0x1a;
    ecx &= 0x7;
    ecx--;
    if (Army_IsOccupied_41ac10(ecx) == 0) {
        goto	end;
    }
    ecx = *(int32_t *)esi;
    ecx >>= 0x16;
    ecx &= 0xf;
    ecx--;
    if (ecx == 5) {
        Obj_StoreFireRangeAngleAndKind_447d80(esi);
        goto	end;
    }
    ((char *)arg_1)[0x26] = 1;
    if (ecx == 4) {
        Obj_StoreFireRangeAndAngleToTarget_43c280((struct Trooper *)(esi), edi);
    }
end:
    return 0;
}

/* 0x43a270 */
AM_FASTCALL uint32_t Code_Map0B0C0DAtLeastArg2_43a270(uint32_t arg_1, int16_t arg_2)
{
    AM_TRACE(0x43a270);
    int32_t eax = Code_Map0B0C0D(arg_1);
    if (eax < 0) {
        return 0;
    }
    if (eax < (int32_t)arg_2) {
        return 0;
    }
    return 1;
}

/* 0x43a290 */
AM_THISCALL uint32_t Obj_IsField14In8To10_43a290(int32_t arg_1)
{
    AM_TRACE(0x43a290);
    if (arg_1 != 0) {
        if (7 < ((struct NetConnection *)arg_1)->field_0x014 && ((struct NetConnection *)arg_1)->field_0x014 < 0xb) {
            return 1;
        }
    }
    return 0;
}

/* 0x43a2b0 */
AM_THISCALL uint32_t Code_Map0B0C0D(int32_t arg_1)
{
    AM_TRACE(0x43a2b0);
    if (arg_1 == 0xb) {
        return 6;
    }
    if (arg_1 == 0xc) {
        return 8;
    }
    if (arg_1 == 0xd) {
        return 4;
    }
    return 0xffffffff;
}

/* 0x43a2e0 */
AM_THISCALL uint32_t Obj_GetPtr1cField10_43a2e0(struct ActionState *obj)
{
    AM_TRACE(0x43a2e0);
    return obj->sprite->packed_point;
}

/* 0x43a2f0 */
AM_FASTCALL uint32_t Obj_Mod256ArgIfIdIn13_31to35_3f_40_43a2f0(struct ObjE4 *obj, int32_t index, uint32_t direction)
{
    AM_TRACE(0x43a2f0);

    if (index == -1) {
        index = obj->sequence_id;
    }

    if (index == 0x3f || index == 0x40) {
        return (uint32_t)Math_Mod256_414160((int32_t)(int16_t)direction + 0x80);
    }
    if (index == 0x32 || index == 0x33 || index == 0x34) {
        return (uint32_t)Math_Mod256_414160((int32_t)(int16_t)direction + 0x40);
    }
    if (index == 0x13 || index == 0x31 || index == 0x35) {
        return (uint32_t)Math_Mod256_414160((int32_t)(int16_t)direction - 0x40);
    }

    return direction;
}
