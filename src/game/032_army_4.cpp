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
#include "army.h"

#include "hybrid/032_army_4.h"

/* 0x41b990 */
uint32_t AM_FASTCALL ArmyItem_StorePos94AndCell98_41b990(int32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9)
{
    AM_TRACE(0x41b990);
    struct ArmyItem *item = (struct ArmyItem *)arg_1;
    uint32_t pos;
    uint32_t value;
    struct Obj4490d0 *army;
    char text[200];

    if (item == NULL)
        return 0;
    if (item->field_0x070 == 0 || item->field_0x070 == 6)
        return item->field_0x070;
    item->arrived_at_target_cell = 0;
    if ((int32_t)item->field_0x070 < 2)
        return item->field_0x070;
    if (item->field_0x070 == 2 && item->field_0x0ac_link->requested_speed != 0)
        return item->follow_target;

    army = ((struct ObjUntyped *)((((int32_t)item->unit_type >> 26) & 7) - 1))->Army_GetObj4490d0();
    if (arg_2 == 3 && item->field_0x0ac_link != NULL && army != NULL &&
        army->vehicle == item->field_0x0ac_link)
        return (uint32_t)army;

    if (item->field_0x070 == 2)
        Obj_SetPosNotifyCell_44b080((uint32_t)item, (uint32_t)&item->field_0x0ac_link->packed_point);

    if ((uint16_t)arg_3 != 0) {
        arg_3 = ((struct ArmyItem *)(item))->ArmyItem_41d250(arg_3);
        if ((uint16_t)arg_3 != 0)
            arg_3 = ((struct ArmyItem *)(item))->ArmyItem_41d570(arg_3);
    }
    pos = arg_3;

    if (g_4fe148 != 0 && arg_4 != 0)
        lib_sprintf(text, s_4b2840, ((struct ArmyItem *)((void *)arg_4))->FormatUnitString());

    item->idle_order = arg_5;
    item->order_kind = arg_2;
    item->target_mode_en_route = arg_6;
    item->target_mode_at_cell = arg_7;
    item->deadline_tick_ms = 0;
    value = (uint32_t)(((int16_t)(pos >> 16) >> 4) * (int32_t)g_4e368c + ((int16_t)pos >> 4));
    item->order_target_cell = value;
    if ((uint16_t)pos != 0)
        pos = ((struct ObjUntyped *)(value))->Grid_CellIndexToCenterXY();
    item->order_target_position = pos;
    item->field_0x090 = arg_4;
    item->event_arg = arg_8;
    item->event_id = arg_9;
    item->field_0x09c_value = 0;
    item->field_0x0ec = g_4e3aa4;
    item->field_0x0f0 = g_4e3aa4;
    if (item->field_0x070 == 2)
        ArmyItem_41d8a0(item, 0, g_4e3aa4);

    if (item->field_0x00c != item->order_target_cell)
        return item->order_target_cell;
    item->field_0x09c_value = 1;
    item->arrived_at_target_cell = 1;
    return 1;
}

/* 0x41bb80 */
uint32_t ArmyItem::ArmyItem_41bb80(uint32_t pos)
{
    struct ArmyItem * self = this;
    AM_TRACE(0x41bb80);

    for (int i = 0; i < 9; i++) {
        uint16_t x = (uint16_t)((uint16_t)pos + (uint16_t)g_4b2df0_offsets[i][0]);
        uint16_t y = (uint16_t)((uint16_t)(pos >> 16) + (uint16_t)g_4b2df0_offsets[i][1]);
        int32_t cell = ((int32_t)((int16_t)y >> 4)) * (int32_t)(uint32_t)g_4e368c
                     + (int32_t)((int16_t)x >> 4);

        if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0) {
            continue;
        }

        int free_cell = 1;
        int32_t last_idx = self->last_used_index;
        for (int32_t j = 0; j <= last_idx; j++) {
            if (cell == self->unit_slots[j]->cell) {
                free_cell = 0;
                break;
            }
        }

        if (free_cell) {
            return (uint32_t)x | ((uint32_t)y << 16);
        }
    }

    return pos;
}

/* 0x41bc40 */
uint32_t Units_LoadSprites(void)
{
    AM_TRACE(0x41bc40);
    char path[32];
    char name[32];
    int32_t progress = 0xe10;
    int32_t i, j, k;

    lib_sprintf(path, s_4b3040, g_obj_4e2f59);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)path))->DriveManager_ChdirDotThenPath();

    for (i = 0; i < 8; i++) {
        int32_t sum = 0;
        int32_t bar;

        for (k = 0; k < ARMY_COUNT; k++) {
            sum += g_4f7808_slots[k].obj_sums[i];
        }
        sum += (int8_t)g_4f91a4[i];
        if (sum == 0 || g_4b5920_table[i] == NULL) {
            continue;
        }

        bar = progress;
        progress += 0x3b6;
        for (j = 0; j < 10; j++) {
            int32_t axs;

            lib_sprintf(name, s_4b2c88, (uint32_t)((struct ObjUntyped *)(i))->TrooperType_Name(), g_4b2e20_names[j]);
            axs = LoadAxsFile(name, 0x80);
            if (axs != 0) {
                CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0((uint32_t)axs, (uint32_t)(uintptr_t)g_4b5920_table[i]);
                g_4fdfd8_table[i * 10 + j] = (void *)(uintptr_t)axs;
            }
            Progress_DrawBar_441990(bar, 0x4e20);
            bar += 0x5f;
        }
        {
            struct Rec429400Table *first = (struct Rec429400Table *)g_4b5920_table[0];

            ((struct ObjUntyped *)(i))->TrooperType_Name();
            ((struct Rec429400Table *)((struct Rec429400Table *)g_4b5920_table[i]))->Table429400_ResolveMissingValuesFromSource(first);
        }
    }
    return 0;
}

/* 0x41bd90 */
uint32_t AM_FASTCALL ArmyItem_Reset_41bd90(uint32_t arg_1, uint32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x41bd90);
    struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)arg_3;

    ArmyItem_Init_41bdb0((int32_t)arg_1, (struct ArmyItem *)((int32_t)arg_3), arg_2);
    item->time_ms = -1;
    item->field_0x038 = -1;
    item->field_0x03c = -1;
    item->field_0x040 = -1;
    return 0xffffffffu;
}

/* 0x41bdb0 */
uint32_t AM_FASTCALL ArmyItem_Init_41bdb0(int32_t army_index, struct ArmyItem *item, uint32_t arg3)
{
    AM_TRACE(0x41bdb0);
    int32_t diff;
    int32_t index;

    diff = (int32_t)((uint32_t)(uintptr_t)item - (uint32_t)(uintptr_t)g_armies[army_index].items_begin);
    index = diff / (int32_t)sizeof(struct ArmyItem);

    ObjHead_449bd0(item, (uint32_t)army_index, 1, arg3, (uint32_t)index);

    item->field_0x070 = 1;
    item->field_0x008_low = 0;
    item->field_0x014_low = 0;
    item->order_kind = 0;
    item->field_0x090 = 0;
    item->order_target_cell = 0;
    item->order_target_position = g_4e3aa4;
    item->para_assigned = 0;
    item->field_0x00c = 0;
    item->field_0x004_x = 0;
    item->position_y = 0;

    return 0;
}

/* 0x41be40 */
uint32_t AM_FASTCALL Obj4490d0_ResetAndNewObj43b480s_41be40(struct Obj4490d0 *self, int32_t count_override)
{
    AM_TRACE(0x41be40);
    int32_t idx = (((int32_t)self->field_0x000 >> 16) & 0x3f) - 1;
    struct AiTrooperData *rec = &((struct AiTrooperData *)a_504344)[idx];
    int32_t count = rec->troop_count;
    if (count_override != 0) {
        count = count_override;
    }

    self->field_0x01c = 0;
    self->field_0x01e = 0;
    self->action = 0;
    self->obj43b480_count = -1;
    self->field_0x06c = 0;

    for (int32_t i = 0; i < count; i++) {
        void *mem = (void *)(uintptr_t)lib_malloc(0x2f0);
        uint32_t type = (rec->member_uses_second_type[i] != 0) ? rec->field_0x004 : rec->trooper_type;
        Obj43b480_InitObj43b480_43b480((unsigned int *)((uint32_t)(uintptr_t)self), (struct Trooper *)(mem), (int32_t)type);
    }

    return 0;
}

/* 0x41bec0 */
void ArmyItem::Item_Release_41bec0(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41bec0);
    ((struct ObjUntyped *)((int32_t)item))->Game_FreeString();
    for (int32_t i = 0; i <= item->last_used_index; i++) {
        struct Trooper *o = item->unit_slots[i];
        if (o != NULL) {
            ((struct Trooper *)((int32_t)o))->Obj_FreeMember26c_IfSet();
            lib_free(o);
            item->unit_slots[i] = NULL;
        }
    }
    item->last_used_index = -1;
    ((struct ObjUntyped *)((int32_t)item))->ArmyItem_Unlink_41bf30();
}

/* 0x41bf30 */
uint32_t ObjUntyped::ArmyItem_Unlink_41bf30(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41bf30);
    struct Game *game = (struct Game *)arg_1;
    if (game->sfx_enabled != 0) {
        Nop_41d340();
        ((struct ObjUntyped *)((void *)game->sfx_enabled))->Obj_Unlink_423540();
        game->sfx_enabled = 0;
        Nop_41d340();
    }
    return 0;
}

/* 0x41bf60 */
uint32_t Armies_SetItemsField70_41bf60(void)
{
    AM_TRACE(0x41bf60);
    int32_t army_idx;
    struct Army *army;
    struct ArmyItem *item;
    int32_t state;
    uint32_t call_result;

    army_idx = 0;
    do {
        army = Army_Get(army_idx);
        item = army->items_begin;
        while (item < army->items_end) {
            state = (int32_t)item->field_0x070;
            if (state >= 2 && state != 6) {
                if (state != 2) {
                    call_result = ((struct ArmyItem *)((int32_t)item))->ArmyItem_IsTargetWithinRange_41bfc0();
                    state = (call_result != 0) + 4;
                }
                item->field_0x070 = (uint32_t)state;
            }
            item++;
        }
        army_idx = ((struct ObjUntyped *)(army_idx))->Army_FindNextOccupied_41ac60();
    } while (army_idx < 4);

    return (uint32_t)army_idx;
}

/* 0x41bfc0 */
uint32_t ArmyItem::ArmyItem_IsTargetWithinRange_41bfc0(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41bfc0);

    struct ObjHead *target = item->field_0x0e4_object;
    if (target == NULL)
        return 0;

    uint32_t state = item->field_0x09c_value != 0
                   ? item->target_mode_at_cell : (uint32_t)item->target_mode_en_route;
    if (state == 0 ||
        (state == 1 && item->deploy_time_ms + 10000u < g_game->time_ms_a))
        return 0;

    if (item->order_kind == 3) {
        struct ObjHead *object = item->order_target_object;
        if (object == NULL) {
            item->arrived_at_target_cell = 1;
            ArmyItem_StorePos94AndCell98_41b990((int32_t)(intptr_t)item, 1, item->position, 0,
                      1, 2, item->target_mode_at_cell, (uint32_t)-2, 0);
            return 0;
        }

        int32_t cell_distance = Map_ApproxDistanceCells(item->field_0x00c,
                                                       object->field_0x00c);
        if (item->unit_slots[item->field_0x06c_dword]->field_0x07c != 1) {
            int32_t limit;
            if (item->field_0x070 == 5) {
                const uint32_t *limit_ptr = &g_4b2e4c;
                limit = (int32_t)*limit_ptr;
            } else {
                const uint32_t *limit_ptr = &g_4b2e48;
                limit = (int32_t)*limit_ptr;
            }
            if (cell_distance > limit)
                return 0;
        }
    }

    int32_t distance = Math_ApproxDistanceShortPoints(&item->position,
                                                      &target->field_0x004);
    uint32_t target_range = ((struct ObjUntyped *)(target))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
    int32_t item_range = ((struct ArmyItem *)(item))->Obj_MaxOf427b50OverSlotsB4();

    state = item->field_0x09c_value != 0
          ? item->target_mode_at_cell : (uint32_t)item->target_mode_en_route;
    if (state == 8)
        return 0;

    return distance <= (int32_t)(target_range + 64u) ||
           distance <= (int32_t)((uint32_t)item_range + 16u);
}

/* 0x41c120 */
uint32_t ObjHead::Obj_GetPositionOrCenteredIfCellBlocked_41c120(void)
{
    struct ObjHead * obj = this;
    uint32_t pos;
    int32_t cell;

    AM_TRACE(0x41c120);
    if (obj == NULL)
        return g_4e3aa4;
    pos = obj->field_0x004;
    cell = (int16_t)((int16_t)(pos >> 16) >> 4) * (int32_t)g_4e368c + (int16_t)((int16_t)pos >> 4);
    if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0)
        return pos;
    return ((struct ObjUntyped *)(Map_FindFirstCellInExpandingSquareRings((uint32_t)obj, obj->field_0x00c, 10, am_fnaddr_of(&ObjUntyped::Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0))))->Grid_CellIndexToCenterXY();
}

/* 0x41c190 */
uint32_t ObjUntyped::Obj_FindFreeCellNearOffsetPos_41c190(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41c190);
    struct ArmyItem *esi = (struct ArmyItem *)arg_1;

    if (esi == NULL) {
        return g_4e3aa4;
    }

    int32_t field_0x004 = esi->position;
    uint32_t field_0x00c = esi->field_0x00c;
    uint32_t val = field_0x00c & 3;

    int16_t low = (int16_t)(field_0x004 & 0xFFFF);
    int16_t high = (int16_t)((field_0x004 >> 16) & 0xFFFF);

    if (val == 0) {
        low += 0x20;
    } else if (val == 1) {
        high += 0x20;
    } else if (val == 2) {
        low += 0xFFE0;
    } else {
        high += 0xFFE0;
    }

    uint32_t combined = ((uint32_t)(uint16_t)high << 16) | (uint32_t)(uint16_t)low;

    int32_t arg = ((int16_t)(high >> 4)) * (int32_t)(uint16_t)g_4e368c
                + (int16_t)(low >> 4);

    if (((struct ObjUntyped *)((uint32_t)arg))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0) {
        return combined;
    }

    uint32_t var1 = Map_FindFirstCellInExpandingSquareRings((uint32_t)esi, field_0x00c, 10, &ObjUntyped::Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0);
    return ((struct ObjUntyped *)(var1))->Grid_CellIndexToCenterXY();
}

/* 0x41c230 */
uint32_t Armies_ExpireItemsField2bc_41c230(void)
{
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *items_end;
    uint32_t state;

    AM_TRACE(0x41c230);

    army_index = 0;
    do {
        army = Army_Get(army_index);
        item = army->items_begin;
        items_end = army->items_end;
        while (item < items_end) {
            if (item->deadline_tick_ms != 0 &&
                (uint32_t)item->deadline_tick_ms < g_game->last_tick_ms) {
                item->deadline_tick_ms = 0;
                item->arrived_at_target_cell = 1;
            }
            state = item->field_0x070;
            if (state == 3 || state == 4 || state == 5) {
                if (state == 5) {
                    g_4fe160 = (uint32_t)(uintptr_t)item;
                } else if (state != 2) {
                    ((struct ArmyItem *)(item))->ArmyItem_ChooseDestinationAndRequestWaypoint_41c2c0();
                }
            }
            item++;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextOccupied_41ac60();
    } while (army_index < 4);

    return (uint32_t)army_index;
}

/* 0x41c2c0 */
void ArmyItem::ArmyItem_ChooseDestinationAndRequestWaypoint_41c2c0(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41c2c0);
    uint32_t target;
    target = (uint32_t)item;

    if (item->field_0x09c_value == 0) {
        if (item->target_mode_en_route == 8 && item->field_0x0e4 != 0) {
            target = ((struct ArmyItem *)((int32_t)item))->ArmyItem_FindCellCenter_41c570();
            if ((uint16_t)target != 0) {
                goto	send;
            }
        }
        if (item->field_0x090 != 0) {
            target = (uint32_t)((struct ArmyItem *)(item))->ArmyItem_ReplacePos94Cell98ByDistanceOrRand_41c630();
        } else if ((uint16_t)item->order_target_position != 0) {
            target = item->order_target_position;
            if (item->field_0x00c == item->order_target_cell) {
                if (item->pending_count == 0 && (((int32_t)item->unit_type >> 0x1a) & 7) == 1) {
                    ((struct ObjUntyped *)(8))->Audio_StartMappedSoundForCode();
                }
                item->field_0x09c_value = 1;
                item->arrived_at_target_cell = 1;
            }
        }
    }

    if (item->field_0x09c_value != 0) {
        if (item->order_kind == 3) {
            item->field_0x09c_value = 0;
            item->field_0x070 = 3;
        }
        if (item->target_mode_at_cell == 3) {
            if (item->field_0x090 != 0) {
                target = (uint32_t)((struct ArmyItem *)(item))->ArmyItem_ReplacePos94Cell98ByDistanceOrRand_41c630();
            } else {
                target = ((struct ArmyItem *)((int32_t)item))->ArmyItem_ReturnE4Field4OrField94_41c490();
            }
            if (Point16_AreEqual((uint32_t)item->position, target) != 0) {
                item->field_0x070 = 3;
                goto	send;
            }
        } else if (item->target_mode_at_cell == 8) {
            if (item->field_0x0e4 != 0) {
                target = ((struct ArmyItem *)((int32_t)item))->ArmyItem_FindCellCenter_41c570();
            } else {
                item->field_0x070 = 3;
                target = ((struct ArmyItem *)((int32_t)item))->GetE4Field4OrField94_41c500();
            }
            goto	send;
        } else {
            int32_t cell;
            target = ((struct ArmyItem *)((int32_t)item))->GetE4Field4OrField94_41c500();
            cell = (int32_t)(int16_t)((int16_t)(target >> 16) >> 4) * (int32_t)g_4e368c
                 + (int32_t)(int16_t)((int16_t)target >> 4);
            if (item->field_0x00c == (uint32_t)cell) {
                item->field_0x070 = 3;
                goto	send;
            }
        }
        item->field_0x0f0_path.arrived = 0;
    }

send:
    item->field_0x0ec = target;
    Obj4377c0_ResetOrGetWaypoint_4377c0(&item->field_0x0f0_path, 0x40, target, (uint32_t)item->position,
              (uint32_t)(int32_t)item->field_0x008_low);
    if (item->field_0x0f0_path.field_0x00c_low == 0) {
        item->field_0x070 = 3;
        if (item->field_0x0f0_path.arrived == 0 && item->deadline_tick_ms == 0) {
            item->deadline_tick_ms = (int32_t)(g_game->last_tick_ms + 3000);
        }
    }
}

/* 0x41c490 */
uint32_t ArmyItem::ArmyItem_ReturnE4Field4OrField94_41c490(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41c490);
    struct ObjE4 *sprite = (struct ObjE4 *)item->field_0x0e4;

    if (item->field_0x09c != NULL && sprite != NULL) {
        int32_t cell_x = (int16_t)(uint16_t)(item->order_target_position & 0xffff) >> 4;
        int32_t cell_y = (int16_t)(uint16_t)(item->order_target_position >> 16) >> 4;
        uint32_t cell = (uint32_t)cell_y * (uint32_t)(uint16_t)g_4e368c + (uint32_t)cell_x;
        int32_t r = Map_ApproxDistanceCells(sprite->field_0x00c, cell);
        if (r <= (int32_t)g_4b2e18) {
            return (uint32_t)sprite->current_image;
        }
    }
    return item->order_target_position;
}

/* 0x41c500 */
uint32_t ArmyItem::GetE4Field4OrField94_41c500(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41c500);
    struct ObjE4 *sprite = (struct ObjE4 *)item->field_0x0e4;
    if (item->field_0x09c != NULL && sprite != NULL) {
        int32_t cell_x = (int16_t)((int16_t)(item->order_target_position & 0xffff) >> 4);
        int32_t cell_y = (int16_t)((int16_t)(item->order_target_position >> 16) >> 4);
        uint32_t cell = (uint32_t)cell_y * (uint32_t)(uint16_t)g_4e368c + (uint32_t)cell_x;
        int32_t r = Map_ApproxDistanceCells(sprite->field_0x00c, cell);
        if (r <= (int32_t)g_4b2e14) {
            return (uint32_t)sprite->current_image;
        }
    }
    return item->order_target_position;
}

/* 0x41c570 */
uint32_t ArmyItem::ArmyItem_FindCellCenter_41c570(void)
{
    struct ArmyItem * self_ = this;
    AM_TRACE(0x41c570);
    struct Obj4490d0 *obj = (struct Obj4490d0 *)self_->field_0x0e4_object;
    if (obj->field_0x01c == 0) {
        return g_4e3aa4;
    }

    int32_t index = (int32_t)((self_->unit_type >> 26) & 7) - 1;
    if (Obj_HasIndexEntry_449ab0(index, obj) == 0) {
        return g_4e3aa4;
    }

    obj = (struct Obj4490d0 *)self_->field_0x0e4_object;
    if (Math_ApproxDistanceShortPoints(&obj->field_0x004, &self_->position) > 0xbe) {
        return g_4e3aa4;
    }

    obj = (struct Obj4490d0 *)self_->field_0x0e4_object;
    g_4fe130 = (uint32_t)obj->field_0x00c;
    g_4fe128 = self_->field_0x00c;
    g_4fe138 = (uint32_t)Map_ApproxDistanceCells(g_4fe130, g_4fe128);
    Map_FindFirstCellInExpandingSquareRings((uint32_t)self_, self_->field_0x00c, 10, am_fnaddr_of(&ObjUntyped::Map_UpdateFarthestCell));
    return ((struct ObjUntyped *)(g_4fe128))->Grid_CellIndexToCenterXY();
}

/* 0x41c600 */
uint32_t ObjUntyped::Map_UpdateFarthestCell(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x41c600);
    uint32_t esi;
    esi = arg_1;
    uint32_t eax;
    eax = ((struct ObjUntyped *)(esi))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (eax != 0) {
        goto	end;
    }
    eax = Map_ApproxDistanceCells(esi, g_4fe130);
    if (eax < g_4fe138) {
        goto	end;
    }
    g_4fe138 = eax;
    g_4fe128 = esi;
end:
    return 0;
}

/* 0x41c630 */
int32_t ArmyItem::ArmyItem_ReplacePos94Cell98ByDistanceOrRand_41c630(void)
{
    struct ArmyItem * item = this;
    uint32_t pos;
    uint32_t adjusted;
    int32_t dist;
    int replace;
    struct ArmyItem *target;

    AM_TRACE(0x41c630);
    g_4fe13c = (uint32_t)item;
    pos = ((struct ObjUntyped *)((int32_t)item->field_0x090))->Obj_FindFreeCellNearOffsetPos_41c190();
    dist = Math_ApproxDistanceShortPoints(&item->order_target_position, &pos);
    if ((uint16_t)pos != 0) {
        adjusted = ((struct ArmyItem *)((struct ArmyItem *)g_4fe13c))->ArmyItem_41d570(pos);
        if (Point16_AreEqual(adjusted, pos) == 0) {
            dist = 1000;
            pos = adjusted;
        }
    }

    if ((uint16_t)item->order_target_position == 0) {
        replace = 1;
    } else {
        target = (struct ArmyItem *)item->field_0x090;
        if (OBJID_KIND(target->unit_type) == 3 && item->order_kind == 3)
            replace = dist > 0x180 && (lib_rand() & 0xf) == 1;
        else
            replace = dist > 0x80 && (lib_rand() & 0xf) == 1;
    }
    if (replace) {
        item->order_target_position = pos;
        item->order_target_cell = (int32_t)(int16_t)((int16_t)(pos >> 16) >> 4) * (int32_t)g_4e368c
                          + (int16_t)((int16_t)pos >> 4);
    }

    if (Math_ApproxDistanceShortPoints(&pos, &item->position) <= 0x3f) {
        target = (struct ArmyItem *)item->field_0x090;
        if (OBJID_ARMY_PLUS1(item->unit_type) - 1 != OBJID_ARMY_PLUS1(target->unit_type) - 1)
            return item->position;
    }

    pos = item->order_target_position;
    target = (struct ArmyItem *)item->field_0x090;
    if (target->field_0x01c != 0 &&
        Obj_HasIndexEntry_449ab0((int32_t)OBJID_ARMY_PLUS1(item->unit_type) - 1, (struct Obj4490d0 *)target) != 0)
        return (int32_t)pos;

    item->field_0x090 = 0;
    item->field_0x09c_value = 0;
    pos = g_4e3aa4;
    if (item->order_kind == 3) {
        item->arrived_at_target_cell = 1;
        ArmyItem_StorePos94AndCell98_41b990((int32_t)item, 1, (uint32_t)item->position, 0, 1, 2, item->target_mode_at_cell,
                  0xfffffffe, 0);
    }
    return (int32_t)pos;
}

/* 0x41c7c0 */
uint32_t ObjUntyped::Obj_CheckDistanceAndSendMsg_41c7c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41c7c0);
    struct MapObject *self = (struct MapObject *)(uintptr_t)arg_1;
    struct Weapon *weapon = self->weapon;
    if (weapon == NULL || self->field_0x01c == 0 || g_cheatParalysis != 0)
        return 0;

    ((struct Weapon *)(weapon))->Obj_AddGlobal4b3f70Field4c_ToField8();
    if (g_game->sub_state == 2 || weapon->count == 0 || ((struct Weapon *)(weapon))->Weapon_IntervalElapsed_446120() == 0)
        return 0;

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
    if (node == NULL)
        return 0;

    struct MapObject *target = (struct MapObject *)node->field_0x00c;
    if (target == NULL)
        return 0;

    int32_t result = Obj_CheckDistanceBandThenTraceLine(
        weapon, (struct ObjHead *)self, target->cell);
    if (result <= 0)
        return 0;

    ((struct ObjE4 *)((struct ObjE4 *)weapon))->Obj_ClearWeaponElapsedMs_446110();
    return Obj_ComputeRandomizedHeadingAndSendMsgType2_4382f0(self, target);
}

/* 0x41c840 */
uint32_t Armies_RefreshItemTargets_41c840(void)
{
    AM_TRACE(0x41c840);
    int32_t army_index = 0;
    int32_t result;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *end;
    int32_t i;

    result = 0;
    do {
        ((struct ObjUntyped *)(result))->Table691968_RevalidateNodesHavingAllFlagBits_4234c0();
        result = ((struct ObjUntyped *)(result))->Army_FindNextOccupied_41ac60();
    } while (result < 4);

    Lists691968_TickDownByte138();
    Nop_41d340();

    army_index = 0;
    do {
        army = Army_Get(army_index);
        item = army->items_begin;
        end = army->items_end;
        while ((uintptr_t)item < (uintptr_t)end) {
            if (item->field_0x070 == 3 || item->field_0x070 == 4 || item->field_0x070 == 5) {
                struct Vehicle *owner = (struct Vehicle *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)item))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
                struct Trooper *obj = NULL;
                if (owner != NULL) {
                    obj = (struct Trooper *)(uintptr_t)owner->cell;
                }
                if (obj == NULL || obj->hit_points == 0) {
                    item->field_0x0e4 = 0;
                } else {
                    Nop_41d340();
                    ArmyItem_SetField0x0e4_41c920(item, (uint32_t)(uintptr_t)obj);
                    Nop_41d340();
                }
            }
            item++;
        }

        i = 0;
        if ((int32_t)army->count > 0) {
            do {
                ((struct ObjUntyped *)(((uint32_t *)(uintptr_t)army->rec4e30ec_ptrs)[i]))->Obj_CheckDistanceAndSendMsg_41c7c0();
                i++;
            } while (i < (int32_t)army->count);
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextOccupied_41ac60();
    } while (army_index < 4);
    return (uint32_t)army_index;
}

/* 0x41c920 */
void AM_FASTCALL ArmyItem_SetField0x0e4_41c920(struct ArmyItem *item, uint32_t v)
{
    AM_TRACE(0x41c920);
    uint32_t prev = item->field_0x2b0;
    item->field_0x0e4 = v;
    if (prev != v && item->pending_count == 0 && OBJID_ARMY_PLUS1(item->unit_type) == 1) {
        item->field_0x2b0 = v;
        ((struct ObjUntyped *)(6))->Audio_StartMappedSoundForCode();
    }
    if (item->field_0x09c == (struct ObjE4 *)(1) && item->target_mode_at_cell == 3)
        item->field_0x090 = v;
}

/* 0x41c980 */
static int32_t army_of_41c980(uint32_t id) { return (int32_t)((id >> 26) & 7) - 1; }

/* 0x41c980 */
uint32_t ArmyItem_ResetAndUnlink_41c980(void)
{
    AM_TRACE(0x41c980);
    int32_t index = 0;
    do {
        struct Army *army = Army_Get(index);
        struct Obj4490d0 *head = ((struct ObjUntyped *)(index))->Army_GetObj4490d0();
        struct ArmyItem *item;
        for (item = army->items_begin; item < army->items_end; item++) {
            struct Vehicle *target, *sel;
            uint32_t r449b10;
            int32_t i, alive = 0;

            if ((int32_t)item->field_0x070 < 2)
                continue;
            target = (struct Vehicle *)(uintptr_t)item->field_0x090;
            if (target != NULL && target->field_0x01c == 0) {
                item->field_0x090 = 0;
                item->order_target_position = (uint32_t)item->position;
                if (item->order_kind == 3) {
                    item->arrived_at_target_cell = 1;
                    ArmyItem_StorePos94AndCell98_41b990((int32_t)(uintptr_t)item, 1, (uint32_t)item->position, 0, 1, 2,
                              item->target_mode_at_cell, 0xfffffffeu, 0);
                }
            }
            r449b10 = Obj_WasSightedByArmyIndexRecently_449b10(0, item);
            if (item->last_used_index >= 0) {
                for (i = 0; i <= item->last_used_index; i++) {
                    struct Trooper *unit = item->unit_slots[i];
                    if (((struct ObjUntyped *)(army_of_41c980((uint32_t)unit->object_id)))->Army_IsOccupied_41ac10() != 0
                        && unit->hit_points <= 0 && unit->field_0x068 != 2)
                        ((struct Trooper *)(unit))->Unit_PlayRandomSoundAndSendMsg();
                    if (unit->hit_points > 0)
                        alive = 1;
                    if (r449b10 == 0 || item->field_0x2b4 != 0)
                        unit->flags_0x4_image_bit30_0x8_seq63_64 |= 4;
                    else
                        unit->flags_0x4_image_bit30_0x8_seq63_64 &= 0xfb;
                }
            }
            if (!alive) {
                ((struct ObjUntyped *)((int32_t)(uintptr_t)item))->ArmyItem_Unlink_41bf30();
                item->field_0x090 = 0;
                item->order_target_position = (uint32_t)item->position;
                if (item->order_kind == 3)
                    item->order_kind = 1;
            }
            sel = NULL;
            target = (struct Vehicle *)(uintptr_t)item->field_0x090;
            if (target != NULL) {
                uint32_t kind = ((target->packed_type_flags >> 22) & 0xf) - 1;
                if (kind == 2)
                    sel = target;
                else if (kind == 5)
                    sel = head->vehicle;
            }
            if (item->last_used_index == -1 && item->field_0x070 != 0) {
                ((struct ArmyItem *)(item))->ArmyItem_Dispatch_41b350();
            } else if (((struct ObjUntyped *)(army_of_41c980(item->unit_type)))->Army_IsOccupied_41ac10() != 0 && item->field_0x070 != 2
                       && item->order_kind == 3 && sel != NULL && sel->requested_speed == 0
                       && item->field_0x01c != 0 && ((struct ObjUntyped *)(sel))->Obj_HasBits16to21Equal4Or5() != 0
                       && Map_ApproxDistanceCells(sel->cell, item->field_0x00c) < 8) {
                return ArmyItem_41d800(item, (struct ArmyItem *)sel);
            }
            if (item->arrived_at_target_cell != 0 && item->field_0x01c != 0 && item->field_0x00c != 0) {
                item->arrived_at_target_cell = 0;
                ((struct ArmyItem *)(item))->ArmyItem_SetField0xa4ToMinus2_41cbd0();
            } else {
                item->arrived_at_target_cell = 0;
            }
        }
        index = ((struct ObjUntyped *)(index))->Army_FindNextWithFirstDwordSet();
    } while (index < 4);
    return (uint32_t)index;
}

/* 0x41cbd0 */
void ArmyItem::ArmyItem_SetField0xa4ToMinus2_41cbd0(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41cbd0);
    uint32_t old = item->event_arg;
    item->event_arg = (uint32_t)-2;
    if (old == (uint32_t)-3) {
        item->pending_count--;
        if (g_69195c == 0 && item->pending_count == 0)
            g_69195c = ((struct ObjUntyped *)(0))->ArmyRecords_FindNextEligibleWrapping();
    } else if (old != (uint32_t)-2) {
        Event_DispatchOrQueue(item->event_id, old, item->unit_type, 0, 0);
    }
}

/* 0x41cc30 */
uint32_t Army_ProcessItems(void)
{
    AM_TRACE(0x41cc30);

    int32_t army_index = 0;

    do {
        struct Army *army = Army_Get(army_index);
        struct ArmyItem *item;

        for (item = army->items_begin; item < army->items_end; item++) {
            if ((int32_t)item->field_0x070 >= 2 && item->field_0x2b4 != 1) {
                int use_arg = 0;

                if (g_cheatParalysis == 0 || army_index == 0) {
                    switch (item->field_0x070) {
                    case 3:
                    case 6:
                        use_arg = 1;
                        break;
                    case 4:
                        ((struct ArmyItem *)((int32_t)(uintptr_t)item))->ArmyItem_Clear278AndUpdateFollowTargetsOfOthers_43b790(item->field_0x0fc);
                        break;
                    case 5:
                        ((struct ArmyItem *)((int32_t)(uintptr_t)item))->ArmyItem_ClearObj43b480_43b810();
                        break;
                    default:
                        break;
                    }
                } else {
                    use_arg = 1;
                }

                if (use_arg) {
                    uint32_t arg;
                    if (item->field_0x0e4 != 0) {
                        arg = ((struct Trooper *)(uintptr_t)item->field_0x0e4)->field_0x004_packed;
                    } else {
                        arg = g_4e3aa4;
                    }
                    ArmyItem_Update_43b710((struct ArmyItem *)((int32_t)(uintptr_t)item), (const short *)((uint32_t)(uintptr_t)&arg));
                }
            }
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextOccupied_41ac60();
    } while (army_index < 4);

    return Armies_ProcessItemsWithStateOver2();
}

/* 0x41cd30 */
uint32_t Armies_ProcessItemsWithStateOver2(void)
{
    int32_t army_index = 0;
    int32_t result;

    AM_TRACE(0x41cd30);
    do {
        struct Army *army = Army_Get(army_index);
        struct ArmyItem *item = army->items_begin;

        while (item < army->items_end) {
            if ((int32_t)item->field_0x070 > 2) {
                ((struct ArmyItem *)(item))->ArmyItem_43c0b0();
                ((struct ArmyItem *)((int32_t)(intptr_t)item))->Item_UpdatePosition_41cd80();
            }
            item++;
        }
        result = ((struct ObjUntyped *)(army_index))->Army_FindNextWithFirstDwordSet();
        army_index = result;
    } while (result < 4);
    return (uint32_t)result;
}

/* 0x41cd80 */
void ArmyItem::Item_UpdatePosition_41cd80(void)
{
    struct ArmyItem * self_ = this;
    AM_TRACE(0x41cd80);
    struct Trooper *unit;

    if (self_->field_0x070 == 2) {
        ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_, self_->follow_target + 4);
        return;
    }

    unit = self_->unit_slots[self_->field_0x06c_dword];
    if (unit != NULL) {
        ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_,
                  (uint32_t)(uintptr_t)&unit->position);
        self_->field_0x008_low = unit->direction;
    }
}

/* 0x41cdc0 */
uint32_t Armies_RecordSightings_41cdc0(void)
{
    int32_t army_index;
    AM_TRACE(0x41cdc0);
    Armies_SetObjsField44From41d0c0_41d000();
    army_index = 0;
    for (;;) {
        struct Army *army = Army_Get(army_index);
        struct Obj4490d0 *region = ((struct ObjUntyped *)(army_index))->Army_GetObj4490d0();
        struct ArmyItem *item;
        int32_t other;
        int32_t i;

        if (region->field_0x00c != 0) {
            other = 0;
            do {
                if (g_armies[other].active != 0 && other != army_index)
                    Army_RecordSighting_41cf20((int32_t)(uintptr_t)region, (uint32_t)other);
                other = ((struct ObjUntyped *)(other))->Army_FindNextWithFirstDwordSet();
            } while (other < 4);
        }

        for (item = army->items_begin; (uintptr_t)item < (uintptr_t)army->items_end; item++) {
            if ((int32_t)item->field_0x070 > 2) {
                other = 0;
                do {
                    if (other != army_index)
                        Army_RecordSighting_41cf20((int32_t)(uintptr_t)item, (uint32_t)other);
                    other = ((struct ObjUntyped *)(other))->Army_FindNextWithFirstDwordSet();
                } while (other < 4);
            }
        }

        for (i = 0; i < (int8_t)army->deploy_count; i++) {
            item = army->items[i];
            if (item->unit_count == 1 && item->field_0x00c != 0) {
                other = 0;
                do {
                    if (other != army_index)
                        Army_RecordSighting_41cf20((int32_t)(uintptr_t)item, (uint32_t)other);
                    other = ((struct ObjUntyped *)(other))->Army_FindNextWithFirstDwordSet();
                } while (other < 4);
            }
        }

        for (i = 0; i < (int32_t)army->count; i++) {
            item = ((struct ArmyItem **)(uintptr_t)army->rec4e30ec_ptrs)[i];
            if (item->link_object != 0) {
                other = 0;
                do {
                    if (other != army_index)
                        Army_RecordSighting_41cf20((int32_t)(uintptr_t)item, (uint32_t)other);
                    other = ((struct ObjUntyped *)(other))->Army_FindNextWithFirstDwordSet();
                } while (other < 4);
            }
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextOccupied_41ac60();
        if (army_index >= 4)
            break;
    }
    return Army_DispatchOrQueueEventsForObjs_41d100();
}

/* 0x41cf20 */
uint32_t AM_FASTCALL Army_RecordSighting_41cf20(int32_t arg_1, uint32_t arg_2)
{
    struct Obj4490d0 *src = (struct Obj4490d0 *)(uintptr_t)arg_1;
    struct Army *army;
    struct ArmyItem *item;
    struct Obj4490d0 *obj;
    int32_t i;
    AM_TRACE(0x41cf20);

    if (src->field_0x00c == 0 || src->field_0x01c == 0)
        return 0;
    army = Army_Get(arg_2);
    for (item = army->items_begin; item < army->items_end; item++) {
        if ((int32_t)item->field_0x070 >= 2 && item->follow_target == 0)
            Obj_RecordSightingByArmy(src, (struct SightedObject *)item);
    }
    obj = ((struct ObjUntyped *)(arg_2))->Army_GetObj4490d0();
    if (obj->vehicle == 0)
        Obj_RecordSightingByArmy(src, (struct SightedObject *)obj);
    for (i = 0; i < (int8_t)army->deploy_count; i++) {
        struct Vehicle *v = army->vehicles[i];
        if (v->cell != 0)
            Obj_RecordSightingByArmy(src, (struct SightedObject *)v);
    }
    for (i = 0; i < (int32_t)army->count; i++)
        Obj_RecordSightingByArmy(src, ((struct SightedObject **)(uintptr_t)army->rec4e30ec_ptrs)[i]);
    return 0;
}

/* 0x41d000 */
uint32_t Armies_SetObjsField44From41d0c0_41d000(void)
{
    AM_TRACE(0x41d000);

    int32_t army_index = 0;
    int32_t result;

    do {
        struct Army *army;
        struct Obj4490d0 *obj;
        struct ArmyItem *item;
        struct ArmyItem *end;
        int32_t i;

        army = Army_Get(army_index);
        obj = ((struct ObjUntyped *)(army_index))->Army_GetObj4490d0();
        obj->field_0x044 = ((struct ObjUntyped *)(obj))->Army_HasOtherArmyWhere449ab0_41d0c0();

        item = army->items_begin;
        end = army->items_end;
        if ((uintptr_t)item < (uintptr_t)end) {
            do {
                item->field_0x044 = ((struct ObjUntyped *)(item))->Army_HasOtherArmyWhere449ab0_41d0c0();
                item++;
            } while ((uintptr_t)item < (uintptr_t)end);
        }

        if ((int8_t)army->deploy_count > 0) {
            for (i = 0; i < (int8_t)army->deploy_count; i++) {
                item = army->items[i];
                item->field_0x044 = ((struct ObjUntyped *)(item))->Army_HasOtherArmyWhere449ab0_41d0c0();
            }
        }

        if ((int32_t)army->count > 0) {
            for (i = 0; i < (int32_t)army->count; i++) {
                item = ((struct ArmyItem **)(uintptr_t)army->rec4e30ec_ptrs)[i];
                item->field_0x044 = ((struct ObjUntyped *)(item))->Army_HasOtherArmyWhere449ab0_41d0c0();
            }
        }

        result = ((struct ObjUntyped *)(army_index))->Army_FindNextOccupied_41ac60();
        army_index = result;
    } while (result < 4);

    return (uint32_t)result;
}

/* 0x41d0c0 */
uint32_t ObjUntyped::Army_HasOtherArmyWhere449ab0_41d0c0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x41d0c0);
    int esi = 0;
    int eax;
    int edx;
    int ecx;

    do {
        eax = *(int *)arg_1;
        eax = eax >> 0x1a;
        eax = eax & 0x7;
        eax = eax - 1;
        if (esi != eax) {
            ecx = esi;
            edx = (int)(arg_1);
            eax = Obj_HasIndexEntry_449ab0(ecx, (struct Obj4490d0 *)(edx));
            if (eax != 0) {
                return 1;
            }
        }
        ecx = esi;
        esi = ((struct ObjUntyped *)(ecx))->Army_FindNextWithFirstDwordSet();
    } while (esi < 4);

    return 0;
}

/* 0x41d100 */
uint32_t Army_DispatchOrQueueEventsForObjs_41d100(void)
{
    AM_TRACE(0x41d100);
    int32_t army_idx = 0;
    struct ArmyItem *last = NULL;

    do {
        struct Army *army = Army_Get(army_idx);
        struct Obj4490d0 *obj = ((struct ObjUntyped *)(army_idx))->Army_GetObj4490d0();
        uint32_t active = ((struct ObjUntyped *)(obj))->Army_HasOtherArmyWhere449ab0_41d0c0();
        if (obj->field_0x044 == 0 && active != 0 && obj->field_0x01c != 0) {
            Event_DispatchOrQueue(6, obj->field_0x058, 0, 0, 0);
        }

        struct ArmyItem *item;
        for (item = army->items_begin; item < army->items_end; item++) {
            active = ((struct ObjUntyped *)(item))->Army_HasOtherArmyWhere449ab0_41d0c0();
            if (item->field_0x044 == 0 && active != 0 && item->field_0x01c != 0) {
                Event_DispatchOrQueue(6, item->field_0x058, 0, 0, 0);
            }
        }

        int32_t i;
        for (i = 0; i < (int8_t)army->deploy_count; i++) {
            last = army->items[i];
            active = ((struct ObjUntyped *)(last))->Army_HasOtherArmyWhere449ab0_41d0c0();
            if (last->field_0x044 == 0 && active != 0 && last->field_0x01c != 0) {
                Event_DispatchOrQueue(6, last->field_0x058, 0, 0, 0);
            }
        }

        for (i = 0; i < (int32_t)army->count; i++) {
            struct ArmyItem *entry = ((struct ArmyItem **)army->rec4e30ec_ptrs)[i];
            active = ((struct ObjUntyped *)(entry))->Army_HasOtherArmyWhere449ab0_41d0c0();
            if (entry->field_0x044 == 0 && active != 0 && last->field_0x01c != 0) {
                Event_DispatchOrQueue(6, entry->field_0x058, 0, 0, 0);
            }
        }

        army_idx = ((struct ObjUntyped *)(army_idx))->Army_FindNextOccupied_41ac60();
    } while (army_idx < 4);
    return (uint32_t)army_idx;
}

/* 0x41d250 */
uint32_t ArmyItem::ArmyItem_41d250(uint32_t target_pos)
{
    struct ArmyItem * self = this;
    AM_TRACE(0x41d250);

    uint32_t path_buf[3000];
    int32_t ty = (int16_t)(target_pos >> 16) >> 4;
    int32_t tx = (int16_t)(target_pos & 0xffff) >> 4;
    uint32_t target_tile = (uint32_t)g_4e368c * (uint32_t)ty + (uint32_t)tx;

    if (target_tile == self->field_0x00c) {
        return target_pos;
    }

    if (((struct ObjUntyped *)((int32_t)target_tile))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0) {
        return target_pos;
    }

    target_tile = (uint32_t)g_4e368c * (uint32_t)ty + (uint32_t)tx;
    Map_TraceCellLine_42a360(self->field_0x00c, target_tile, path_buf);

    uint32_t count = path_buf[0];
    if (count == 0) {
        return target_pos;
    }

    uint32_t result = target_pos;
    uint32_t *cur = &path_buf[count];
    do {
        uint32_t pos = ((struct ObjUntyped *)(*cur))->Grid_CellIndexToCenterXY();
        int32_t py = (int16_t)(pos >> 16) >> 4;
        int32_t px = (int16_t)(pos & 0xffff) >> 4;
        int32_t tile = (int32_t)((uint32_t)g_4e368c * (uint32_t)py + (uint32_t)px);
        result = pos;
        if (((struct ObjUntyped *)(tile))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0) {
            return pos;
        }
        count--;
        cur--;
    } while (count != 0);

    return result;
}

/* 0x41d340 */
uint32_t Nop_41d340(void)
{
    AM_TRACE(0x41d340);
    return 0;
}

/* 0x41d350 */
uint32_t Obj4490d0::Map_FindCell_41d350(void)
{
    struct Obj4490d0 * obj = this;
    AM_TRACE(0x41d350);
    struct Obj4490d0 *fallback = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();

    if (obj == NULL) {
        obj = fallback;
    } else if (obj->field_0x00c == 0) {
        return 0;
    }

    int32_t radius = (int32_t)g_4b432c;
    g_4fe118 = (uint32_t)obj;
    return Map_FindFirstCellInExpandingSquareRings((uint32_t)obj, (uint32_t)obj->field_0x00c,
                                                  radius, &ObjUntyped::Map_FindCell_Callback_41d390);
}

/* 0x41d390 */
uint32_t ObjUntyped::Map_FindCell_Callback_41d390(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x41d390);
    ObjHead_44af10((struct ObjHead *)(g_4fe118), arg_1);
    return 0;
}

/* 0x41d3a0 */
uint32_t ArmyItem::Obj_SetSlotMaxGlobalsAndFindCells_41d3a0(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41d3a0);
    struct Obj4490d0 *obj;
    int32_t val;
    int32_t kind;
    void *target;
    uint32_t target_0xc;

    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (item == NULL) {
        val = (int32_t)((struct ObjUntyped *)(obj))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
        g_4fe134 = (uint32_t)val;
        g_4fe11c = (uint32_t)((val * 7) / 10);
        g_4fe12c = (uint32_t)((struct ObjUntyped *)(*(int32_t *)obj->current_weapon))->Table50504c_GetShort_445c50();
        kind = *(int32_t *)obj->current_weapon;
        g_4fe124 = (kind == 2 || kind == 5) ? 0u : 1u;
        target = obj;
        target_0xc = (uint32_t)obj->field_0x00c;
    } else {
        if (item->field_0x00c == 0) {
            return 0;
        }
        val = ((struct ArmyItem *)(item))->Obj_MaxOf427b50OverSlotsB4();
        g_4fe134 = (uint32_t)val;
        g_4fe11c = (uint32_t)((val * 7) / 10);
        g_4fe12c = ((struct Obj4490d0 *)((struct Obj4490d0 *)item))->Obj_Table50504cShortOfMaxSlotValue_41d4b0();
        kind = item->unit_slots[item->field_0x06c_dword]->weapon->kind;
        g_4fe124 = (kind == 2 || kind == 5) ? 0u : 1u;
        target = item;
        target_0xc = item->field_0x00c;
    }

    g_4fe118 = (uint32_t)target;
    return (uint32_t)Map_FindFirstCellInExpandingSquareRings((uint32_t)target, target_0xc,
                               (int32_t)g_4fe134 >> 4, am_fnaddr_of(&ObjUntyped::ObjHead_Distance_41d520));
}

/* 0x41d4b0 */
uint32_t Obj4490d0::Obj_Table50504cShortOfMaxSlotValue_41d4b0(void)
{
    struct Obj4490d0 * arg_1 = this;
    AM_TRACE(0x41d4b0);
    int32_t count = arg_1->obj43b480_count;
    struct Trooper **ptr = (struct Trooper ** )(arg_1->obj43b480_array);
    int32_t i = 0;
    uint32_t max_value = 0;
    uint32_t result = 0;

    if (count >= 0) {
        do {
            uint32_t val = ((struct ObjUntyped *)((void *)ptr[i]))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
            if (max_value < val) {
                struct Obj4490d0 *obj = (struct Obj4490d0 *)ptr[i]->weapon;
                result = ((struct ObjUntyped *)(obj->current_weapon))->Table50504c_GetShort_445c50();
                max_value = val;
            }
            i++;
        } while (i <= count);
    }

    return result;
}

/* 0x41d520 */
uint32_t ObjUntyped::ObjHead_Distance_41d520(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x41d520);

    struct ObjHead * obj;
    obj = (struct ObjHead *)g_4fe118;
    int32_t result;
    result = Map_ApproxDistanceCells(obj->field_0x00c, self_);

    uint32_t shifted;
    shifted = (uint32_t)(result << 4);

    if ((int32_t)shifted > (int32_t)g_4fe134)
        goto	l_41d55d;
    if ((int32_t)shifted < (int32_t)g_4fe12c)
        goto	l_41d55d;
    if (g_4fe124 == 0)
        goto	l_41d55d;

    ObjHead_44af10(obj, self_);

l_41d55d:
    return 0;
}

/* 0x41d570 */
uint32_t ArmyItem::ArmyItem_41d570(uint32_t pos)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41d570);
    int32_t cell = (int16_t)((int16_t)(pos >> 16) >> 4) * (int32_t)g_4e368c
                   + (int16_t)((int16_t)pos >> 4);
    int32_t index = (((int32_t)item->unit_type >> 26) & 7) - 1;
    struct Army *army = Army_Get(index);
    struct Obj4490d0 *obj;
    struct ArmyItem *other;

    g_4fe15c = (uint32_t)(uintptr_t)army->cell_buffer;
    obj = ((struct ObjUntyped *)(index))->Army_GetObj4490d0();
    if (obj != 0)
        ((uint8_t *)(uintptr_t)g_4fe15c)[obj->field_0x00c] |= 0x80;

    for (other = army->items_begin; other < army->items_end; other++) {
        uint32_t a, b;
        const int16_t *off;

        if ((int32_t)other->field_0x070 <= 2)
            continue;
        if (other == item)
            break;
        a = other->order_target_cell;
        if (other->order_target_object != 0)
            a = other->order_target_object->field_0x00c;
        if (a == 0 || a >= g_6083c8)
            continue;
        ((uint8_t *)(uintptr_t)g_4fe15c)[a] |= 0x80;
        b = other->field_0x00c;
        ((uint8_t *)(uintptr_t)g_4fe15c)[b] |= 0x80;
        off = (const int16_t *)a_4b2e70;
        do {
            ((uint8_t *)(uintptr_t)g_4fe15c)[(int32_t)g_4e368c * off[1] + a + off[0]] |= 0x80;
            ((uint8_t *)(uintptr_t)g_4fe15c)[(int32_t)g_4e368c * off[1] + b + off[0]] |= 0x80;
            off += 2;
        } while ((int32_t)(uintptr_t)off <= (int32_t)(uintptr_t)a_4b2ecc);
    }

    if (((uint8_t *)(uintptr_t)g_4fe15c)[cell] & 0x80)
        pos = ((struct ObjUntyped *)(Map_AddCellsToList_44aca0(0, cell, 10, (CellCallback44aca0)&ObjUntyped::Map_CellOrZeroIfBlocked_41d7d0)))->Grid_CellIndexToCenterXY();

    for (other = army->items_begin; other < army->items_end; other++) {
        uint32_t a, b;
        const int16_t *off;

        if ((int32_t)other->field_0x070 <= 2)
            continue;
        if (other == item)
            break;
        a = other->order_target_cell;
        if (other->order_target_object != 0)
            a = other->order_target_object->field_0x00c;
        if (a == 0 || a >= g_6083c8)
            continue;
        ((uint8_t *)(uintptr_t)g_4fe15c)[a] &= 0x7f;
        b = other->field_0x00c;
        ((uint8_t *)(uintptr_t)g_4fe15c)[b] &= 0x7f;
        off = (const int16_t *)a_4b2e70;
        do {
            ((uint8_t *)(uintptr_t)g_4fe15c)[(int32_t)g_4e368c * off[1] + a + off[0]] &= 0x7f;
            ((uint8_t *)(uintptr_t)g_4fe15c)[(int32_t)g_4e368c * off[1] + b + off[0]] &= 0x7f;
            off += 2;
        } while ((int32_t)(uintptr_t)off <= (int32_t)(uintptr_t)a_4b2ecc);
    }

    if (obj != 0)
        ((uint8_t *)(uintptr_t)g_4fe15c)[obj->field_0x00c] &= 0x7f;
    return pos;
}

/* 0x41d7d0 */
uint32_t ObjUntyped::Map_CellOrZeroIfBlocked_41d7d0(void)
{
    uint32_t self_ = (uint32_t)this;
    uint8_t *flags = (uint8_t *)(uintptr_t)g_4fe15c;
    uint32_t eax;

    AM_TRACE(0x41d7d0);
    if ((flags[self_] & 0x80) != 0)
        return 0;
    eax = ((struct ObjUntyped *)(self_))->Map_IsCellAtLeast0fOrVehicleBlocked();
    return eax == 0 ? self_ : 0;
}

/* 0x41d800 */
uint32_t AM_FASTCALL ArmyItem_41d800(struct ArmyItem *a1, struct ArmyItem *a2)
{
    AM_TRACE(0x41d800);
    int32_t count;
    int32_t i;
    struct Trooper *slot;
    int32_t kind;
    uint32_t eax = 0;

    if (a2->field_0x01c != 0) {
        count = a1->last_used_index;
        if (count >= 0) {
            for (i = 0; i <= count; i++) {
                slot = a1->unit_slots[i];
                if (slot->field_0x068 == 2) {
                    return (uint32_t)slot;
                }
                kind = slot->field_0x078;
                if (kind == 0 || kind == 1 || kind == 3 || kind == 5) {
                    return (uint32_t)kind;
                }
            }
        }

        a1->follow_target = (uint32_t)a2;
        a1->field_0x070 = 2;
        ((struct ObjUntyped *)((int32_t)a1))->ArmyItem_Unlink_41bf30();

        if (((struct ObjUntyped *)((((int32_t)a1->unit_type >> 0x1a) & 7) - 1))->Army_IsOccupied_41ac10() != 0) {
            ArmyItem_4370c0(a1, (uint32_t)a2, 1);
        }
        eax = ((struct ArmyItem *)(a1))->ArmyItem_43b660();
    }

    eax = (eax & 0xffffff00u) | a1->pending_count;
    if (a1->pending_count != 0) {
        a1->arrived_at_target_cell = 1;
    }
    return eax;
}

/* 0x41d8a0 */
uint32_t AM_FASTCALL ArmyItem_41d8a0(struct ArmyItem *self, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x41d8a0);

    struct Vehicle *link = self->field_0x0ac_link;
    uint32_t value;

    ((struct Vehicle *)(link))->Obj_RunAndClearIfField148Eq2();
    Obj_IncrementGridMaskAndSetField148(link, 1);

    value = arg_3;
    if ((uint16_t)value == 0)
        value = ((struct ObjUntyped *)((uint32_t)(uintptr_t)link))->ArmyItem_CellCenterNearProjectedPos_41f130();

    self->field_0x070 = 4;
    ArmyItem_41aff0(self, arg_2, value);

    Node691968_CreateForOwner((int32_t)(((self->unit_type >> 26) & 7) - 1), 1,
              (struct Node691968Owner *)(uintptr_t)self, 0x08000000);

    self->follow_target = 0;
    if (((struct ObjUntyped *)((int32_t)(((self->unit_type >> 26) & 7) - 1)))->Army_IsOccupied_41ac10() != 0)
        ArmyItem_4370c0(self, self->follow_target, 0);

    return ((struct ArmyItem *)(self))->ArmyItem_43b6c0();
}

/* 0x41d940 */
uint32_t AM_FASTCALL Army_ItemCellTarget_41d940(int32_t id, uint32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, uint32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9)
{
    struct ArmyItem *unit = NULL;
    struct ArmyItem *item = NULL;
    struct Obj4490d0 *obj = NULL;
    uint32_t kind;
    uint32_t r;
    uint32_t target;
    uint32_t idle;
    uint32_t eax;
    int32_t army;

    AM_TRACE(0x41d940);

    if (id == -4 || id == -3 || id == -5 || id == -2)
        return Army_ForEachItem_41de60(id, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);

    army = (id >> 26) & 7;
    if (g_armies[army - 1].active == 0)
        return (uint32_t)army;

    kind = ((uint32_t)(id >> 22) & 0xf) - 1;
    if (kind == 1) {
        struct Army *a;
        struct ArmyItem *it;

        unit = ((struct ObjUntyped *)((uint32_t)id))->Army_GetRecordById();
        if (unit == NULL)
            return 0;
        r = ((struct ArmyItem *)(unit))->ArmyItem_41dd10();
        if (r == 0)
            return 0;
        a = Army_Get((int32_t)((unit->unit_type >> 26) & 7) - 1);
        for (it = a->items_begin; it < a->items_end; it++) {
            if (it->source_item_id == (uint32_t)id)
                Army_ItemCellTarget_41d940((int32_t)it->unit_type, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
        }
        if (unit->field_0x070 == 0 || unit->field_0x070 == 6 || (int32_t)unit->field_0x070 < 2)
            return unit->field_0x070;
    } else if (kind == 5) {
        obj = ((struct ObjUntyped *)((uint32_t)id))->ObjId_GetArmyObj4490d0();
        if (obj == NULL)
            return 0;
        r = ((struct ArmyItem *)((struct ArmyItem *)obj))->ArmyItem_41dd10();
        if (r == 0)
            return 0;
        if (obj->field_0x01c == 0 || obj->field_0x00c == 0)
            return r;
    } else if (kind == 2) {
        item = ((struct ObjUntyped *)((uint32_t)id))->Army_GetItemById();
        if (item == NULL)
            return 0;
        r = ((struct ArmyItem *)(item))->ArmyItem_41dd10();
        if (r == 0)
            return 0;
        if (item->field_0x01c == 0 || item->field_0x00c == 0)
            return r;
    }

    idle = (arg5 == 0);
    target = ObjId_SnapPositionToCellCenter((int32_t)arg7, (const uint32_t *)arg6);
    eax = 0;
    if (unit != NULL) {
        ArmyItem_StorePos94AndCell98_41b990((int32_t)unit, 1, target, 0, idle, (uint32_t)arg3, (uint32_t)arg4, (uint32_t)arg8,
                  (uint32_t)arg9);
        unit->field_0x2c0 = (int32_t)g_505d0c;
        eax = g_505d0c;
    } else if (item != NULL) {
        item->field_0x0f4 = arg3;
        item->order_frame = (int32_t)g_505d0c;
        item->field_0x100 = arg8;
        item->field_0x0f8 = arg4;
        item->field_0x0e4 = target;
        item->field_0x0f0 = (int32_t)idle;
        item->field_0x108 = 0;
        item->field_0x104 = arg9;
        if (item->path_object == NULL)
            ((struct ObjUntyped *)(item))->Obj_AllocField0xe0Rec1e4AndInit_430040();
        item->path_object->target = (int32_t)g_4e3aa4;
        item->path_object->arrived = 0;
        eax = item->field_0x0e0;
    } else if (obj != NULL) {
        obj->field_0x08c = arg3;
        obj->field_0x090 = arg4;
        obj->target_pos = (int32_t)target;
        obj->field_0x260 = (int32_t)idle;
        obj->field_0x2d4 = arg8;
        obj->field_0x2d8 = arg9;
        obj->field_0x304 = 0;
        obj->field_0x09c_path.target = (int32_t)g_4e3aa4;
        obj->field_0x09c_path.arrived = 0;
        eax = g_4e3aa4;
    }

    if (g_4fe148 != 0 && (unit != NULL || item != NULL || obj != NULL)) {
        struct PathFollower path;
        uint32_t head;
        uint32_t pos;
        int16_t dir;

        if (obj != NULL) {
            head = obj->field_0x000;
            pos = obj->field_0x004;
            dir = obj->field_0x008_low;
        } else {
            struct ArmyItem *u = unit != NULL ? unit : item;
            head = u->unit_type;
            pos = (uint32_t)u->position;
            dir = u->field_0x008_low;
        }
        path.unit_id = (int32_t)head;
        path.target = (int32_t)g_4e3aa4;
        return Obj4377c0_ResetOrGetWaypoint_4377c0(&path, ((uint32_t)((int32_t)head >> 22) & 0xf) - 1 == 2 ? 0x440 : 0x40,
                         target, pos, (uint32_t)(int32_t)dir);
    }
    return (eax & 0xffffff00u) | g_4fe148;
}

/* 0x41dd10 */
uint32_t ArmyItem::ArmyItem_41dd10(void)
{
    struct ArmyItem * arg_1 = this;
    AM_TRACE(0x41dd10);
    int32_t val = (int32_t)arg_1->unit_type;
    val >>= 0x16;
    val &= 0xf;
    val--;

    if (val == 5) {
        if (arg_1->field_0x26c != 0) {
            return 1;
        }
    }
    if (val == 1) {
        if (arg_1->pending_count != 0) {
            return 1;
        }
    }
    if (val == 2) {
        if (arg_1->deploy_time_ms != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x41dd60 */
uint32_t AM_FASTCALL ObjId_SnapPositionToCellCenter(int32_t id, const uint32_t *fallback)
{
    AM_TRACE(0x41dd60);
    struct ObjHead *obj = id ? (struct ObjHead *)((struct ObjUntyped *)(id))->ObjId_Lookup() : NULL;
    uint32_t v;
    if (obj == NULL) {
        v = (fallback != NULL && *(const int16_t *)fallback != 0) ? *fallback : g_4e3aa4;
    } else {
        switch (OBJID_KIND(obj->field_0x000)) {
        case 2: case 5: case 6: case 10:
            v = obj->field_0x004;
            break;
        case 3:
            v = ((struct ObjUntyped *)((uint32_t)obj))->ArmyItem_CellCenterNearProjectedPos_41f130();
            break;
        case 7: case 8: case 9: {
            int32_t o2 = ((struct ObjUntyped *)((int32_t)obj))->Army_FindObj4490d0ByField28cOr290();
            v = (uint32_t)((struct ObjHead *)(o2 ? (void *)o2 : (void *)obj))->ObjHead_449d10();
            break;
        }
        default:
            v = (uint32_t)id;
            break;
        }
        if ((uint16_t)v == 0) {
            v = (uint32_t)((struct ObjHead *)(obj))->ObjHead_44b0a0();
            if ((uint16_t)v == 0 && OBJID_KIND(obj->field_0x000) == 2)
                {
                const struct ArmyItem *item = (const struct ArmyItem *)obj;
                v = (uint16_t)item->deploy_position_x | (uint32_t)(uint16_t)item->deploy_position_y << 16;
            }
        }
    }
    if ((uint16_t)v != 0)
        return Point_SnapToCellCenter(v);
    return v;
}

/* 0x41de30 */
int32_t ObjUntyped::Army_FindObj4490d0ByField28cOr290(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41de30);
    int32_t esi;
    esi = 0;
    struct Obj4490d0 *eax;

    do {
        eax = ((struct ObjUntyped *)(esi))->Army_GetObj4490d0();
        if (eax != 0) {
            if (eax->field_0x28c == (void *)(arg_1) ) {
                goto	end;
            }
            if (eax->field_0x290 == (void *)(arg_1) ) {
                goto	end;
            }
        }
        esi++;
    } while (esi < 4);

    eax = 0;

end:
    return (int32_t)eax;
}

/* 0x41de60 */
uint32_t AM_FASTCALL Army_ForEachItem_41de60(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9)
{
    AM_TRACE(0x41de60);

    uint32_t u_v4;
    int32_t esi;
    int32_t ebp;
    struct Army *army;

    if (arg_1 == -4) {
        u_v4 = 2;
    } else if (arg_1 == -5) {
        u_v4 = 3;
    } else if (arg_1 == -2) {
        u_v4 = 0;
    } else if (arg_1 == -3) {
        u_v4 = 1;
    } else {
        goto	label_41de9a;
    }

    ((struct NetConnection *)((struct NetConnection *)g_obj_4b4188))->Obj4b4188_FindIndexInArray218((int32_t)u_v4);

label_41de9a:
    army = Army_Get(0);

    esi = army->item_count;
    ebp = army->item_count;

    if (esi < ebp) {
        do {
            if (((struct ArmyItem *)esi)->deployed != 0) {
                Army_ItemCellTarget_41d940(arg_1, arg_2, arg_3, arg_4, arg_5, arg_6, arg_7, esi, arg_2);
            }

            esi += 0x2c4;
        } while (esi < ebp);
    }

    if (army->deploy_count > 0) {
        int32_t i;
        i = 0;
        int32_t edi;
        edi = (int32_t)&army->items;

        do {
            Army_ItemCellTarget_41d940(arg_1, arg_2, 1, arg_4, arg_5, arg_6, arg_7, *(int32_t *)edi, arg_2);

            i++;
            edi += 4;
        } while (i < army->deploy_count);
    }

    return 0;
}

/* 0x41df50 */
uint32_t AM_FASTCALL ArmyItem_Call43b6c0Or43b660_41df50(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41df50);
    int32_t idx = (arg_1 >> 26) & 7;
    int32_t offset = idx * 0x19e8;
    void *ptr = *(void **)((char *)a_4f77c8 + offset);

    if (ptr == NULL) {
        return 0;
    }

    int32_t sub_idx = (arg_1 >> 22) & 0xf;
    if (sub_idx != 2) {
        return 0;
    }

    struct ArmyItem *result_ptr = ((struct ObjUntyped *)(arg_1))->Army_GetRecordById();
    uint32_t result = (uint32_t)result_ptr;
    if (result == 0) {
        return 0;
    }

    struct Obj4490d0 *obj = (struct Obj4490d0 *)result;
    int32_t field_70 = obj->field_0x070;
    if (field_70 == 0) {
        return 0;
    }

    if (field_70 == 6 || field_70 == 1 || field_70 < 2) {
        return 0;
    }

    if (arg_2 != 0) {
        ((struct ArmyItem *)(result))->ArmyItem_43b6c0();
    } else {
        ((struct ArmyItem *)(result))->ArmyItem_43b660();
    }

    return 0;
}

/* 0x41dfc0 */
uint32_t AM_FASTCALL DispatchUnitDeployment(int32_t id, uint32_t arg2, uint32_t point, uint32_t from_id)
{
    AM_TRACE(0x41dfc0);

    uint32_t resolved, position, type, eax;
    int32_t side;

    if (id == -2) {
        eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(0);
        return ((struct ObjUntyped *)(eax))->Army_Deploy_41e140();
    }
    if (id == -3) {
        eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(1);
        return ((struct ObjUntyped *)(eax))->Army_Deploy_41e140();
    }
    if (id == -4) {
        eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(2);
        return ((struct ObjUntyped *)(eax))->Army_Deploy_41e140();
    }
    if (id == -5) {
        eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(3);
        return ((struct ObjUntyped *)(eax))->Army_Deploy_41e140();
    }

    resolved = ObjId_SnapPositionToCellCenter((int32_t)from_id, (const uint32_t *)(uintptr_t)point);
    side = (int32_t)OBJID_ARMY_PLUS1(id) - 1;
    eax = g_armies[side].active;
    if (eax == 0)
        return 0;
    position = point;
    if ((uint16_t)resolved != 0)
        position = resolved;

    type = (uint32_t)(id >> 22) & 0xf;
    eax = type;

    if (type == 2) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)id))->Army_GetRecordById();
        if (item == NULL || item->field_0x070 == 0 || item->field_0x070 == 6 ||
            item->field_0x070 != type - 1)
            return (uint32_t)(uintptr_t)item;
        if ((uint16_t)resolved == 0)
            position = (uint16_t)item->deploy_position_x |
                       (uint32_t)(uint16_t)item->deploy_position_y << 16;
        return DeployUnit_41ae60(item, (int16_t)item->field_0x08e, position, arg2, 0);
    } else if (type == 3) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)id))->Army_GetItemById();
        if (item == NULL)
            return 0;
        if (item->unit_count != 0)
            return item->unit_count;
        if ((uint16_t)resolved == 0)
            position = (uint32_t)item->field_0x06c_dword;
        DeployUnit_417010((struct Vehicle *)item, (int16_t *)&position, (int16_t)item->field_0x070);
        item->field_0x0f4 = (int32_t)arg2;
        item->field_0x0f8 = (int32_t)arg2;
        eax = arg2;
    } else if (type == 6) {
        struct Obj4490d0 *obj = ((struct ObjUntyped *)((uint32_t)id))->ObjId_GetArmyObj4490d0();
        if (obj == NULL)
            return 0;
        if ((uint16_t)resolved == 0)
            position = (uint32_t)obj->deploy_position;
        DeployUnit(obj, &position, (int16_t)obj->field_0x2cc, 0);
        obj->field_0x08c = (int32_t)arg2;
        obj->field_0x090 = (int32_t)arg2;
        eax = arg2;
    }
    return eax;
}

/* 0x41e140 */
uint32_t ObjUntyped::Army_Deploy_41e140(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x41e140);

    struct Army *army = Army_Get(arg_1);
    struct ArmyItem *item = army->items_begin;

    while (item < army->items_end) {
        if (item->field_0x070 == 1 && item->para_assigned == 0 &&
            item->deploy_position_x >= 5) {
            uint32_t position = item->field_0x08a_dword;
            item->deployed = 1;
            DeployUnit_41ae60(item, (int16_t)item->field_0x08e, position, 3, 0);
            item->pending_count++;
        }
        item++;
    }

    for (int32_t i = 0; i < (int8_t)army->deploy_count; i++) {
        struct Vehicle *vehicle = army->vehicles[i];
        if (vehicle->field_0x068 == 0 && vehicle->deployment_point[0] >= 5) {
            DeployUnit_417010(vehicle, vehicle->deployment_point,
                              vehicle->deployment_angle);
            uint32_t position = vehicle->packed_point;
            vehicle->aim_mode_without_target_point = 3;
            vehicle->aim_mode_with_target_point = 3;
            vehicle->health_threshold_mode = 0;
            vehicle->target_point = position;
            vehicle->collision_mode++;
        }
    }

    struct Obj4490d0 *result = ((struct ObjUntyped *)((int32_t)arg_1))->Army_GetObj4490d0();
    if (result != NULL) {
        result->field_0x26c++;
        result->field_0x090 = 3;
        result->field_0x08c = 3;
        result->target_pos = result->field_0x004;
    }

    return (uint32_t)(uintptr_t)result;
}

/* 0x41e250 */
uint32_t AM_FASTCALL Army_CopyObj1eTo1cOrRaise42dOr42fTo3ByEdx_41e250(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41e250);
    int32_t ecx = arg_1;
    int32_t ebp = arg_2;
    int32_t eax;
    int32_t edx;
    struct NetConnection *obj;
    struct Army *army;
    struct Obj4490d0 *item;
    uint32_t val;

    eax = ecx + ecx * 2;
    eax = eax * 8 - ecx;
    eax = eax + eax * 8;
    edx = ecx + eax * 4;

    obj = (struct NetConnection *)*(void **)((char *)&g_armies[0].active + edx * 8);
    if (obj == NULL) {
        return 0;
    }

    if (ecx == -2) {
        val = 0;
    } else if (ecx == -3) {
        val = 1;
    } else if (ecx == -4) {
        val = 2;
    } else if (ecx == -5) {
        val = 3;
    } else {
        return 0;
    }

    obj = (struct NetConnection *)((struct NetConnection *)(obj))->Obj4b4188_FindIndexInArray218((int32_t)val);
    if (obj == NULL) {
        return 0;
    }

    army = Army_Get((int)obj);

    item = ((struct ObjUntyped *)((intptr_t)army))->Army_GetObj4490d0();
    if (item == NULL) {
        return 0;
    }

    if (ebp == 1) {
        uint16_t tmp = item->field_0x01e;
        item->field_0x01c = tmp;
    } else if (ebp == 2) {
        if ((int8_t)army->limit_level_state2 < 3) {
            army->limit_level_state2 = 3;
        }
    } else if (ebp == 3) {
        if ((int8_t)army->limit_level_state4 < 3) {
            army->limit_level_state4 = 3;
        }
    }

    return 0;
}

/* 0x41e300 */
uint32_t ObjUntyped::ObjId_DispatchByKind_41e300(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41e300);

    uint32_t loc_4;
    int32_t army_index;
    int32_t kind;
    struct ArmyItem *item;
    struct Obj4490d0 *object;

    if (arg_1 == -2) {
        loc_4 = 0;
    } else if (arg_1 == -3) {
        loc_4 = 1;
    } else if (arg_1 == -4) {
        loc_4 = 2;
    } else if (arg_1 == -5) {
        loc_4 = 3;
    } else {
        army_index = (int32_t)(((uint32_t)arg_1 >> 26) & 7) - 1;
        if (g_armies[army_index].active == 0) {
            return 0;
        }

        kind = (int32_t)(((uint32_t)arg_1 >> 22) & 0xf);
        if (kind == 2) {
            item = ((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetRecordById();
            if (item == NULL || item->field_0x070 == 0 ||
                item->field_0x070 == 6 || item->field_0x070 == 1 ||
                item->position == 0) {
                return 0;
            }
            item->position_bytes[0] = (uint8_t)item->position;
            item->position_bytes[1] = (uint8_t)(item->position >> 8);
            item->position_bytes[2] = (uint8_t)(item->position >> 16);
            item->position_bytes[3] = (uint8_t)(item->position >> 24);
            return ((struct ArmyItem *)(item))->ArmyItem_41b3d0();
        }
        if (kind == 3) {
            object = (struct Obj4490d0 *)((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetItemById();
            if (object == NULL || object->field_0x01c == 0 ||
                object->field_0x004 == 0) {
                return 0;
            }
            object->field_0x158 = object->field_0x004;
            ((struct Vehicle *)((struct Vehicle *)object))->Obj_ClearAndDeploy_416f40();
            return 0;
        }
        if (kind == 6) {
            object = ((struct ObjUntyped *)((uint32_t)arg_1))->ObjId_GetArmyObj4490d0();
            if (object == NULL ||
                ((((uint32_t)object->field_0x000 >> 26) & 7) - 1) != 0 ||
                object->field_0x01c == 0 || object->field_0x004 == 0) {
                return 0;
            }
            object->field_0x300 = object->field_0x004;
            return ((struct ObjUntyped *)(army_index))->Army_ClearField0x2d0AndFreeString_4486a0();
        }
        return 0;
    }

    loc_4 = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218((int32_t)loc_4);
    return ((struct ObjUntyped *)((int32_t)loc_4))->Army_SendMsgType0x19AndFree_41e420();
}

/* 0x41e420 */
uint32_t ObjUntyped::Army_SendMsgType0x19AndFree_41e420(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41e420);

    int32_t ebx = arg_1;
    int32_t ebp = 0;

    if (g_obj_4b4188->is_host != 0 && g_game->net_role != 0) {
        do {
            struct Obj4490d0 *esi = ((struct ObjUntyped *)(ebp))->Army_GetObj4490d0();
            if (esi) {
                uint32_t edi = (unsigned int)(esi->field_0x290);
                if (edi && esi->field_0x074 == (int8_t)ebx) {
                    ObjHead_449bf0((struct ObjHead *)((void *)&esi->field_0x004), (short *)((void *)edi));
                    Net_SendMsgType0x19(3, (void *)&esi->field_0x004, 2, 0);
                    Army_SendMsgType0x19ForSlot_4496b0((struct Obj4490d0 *)(ebp), esi->field_0x004, 2);
                }
                edi = (unsigned int)(esi->field_0x28c);
                if (edi && esi->field_0x074 == (int8_t)ebx) {
                    ObjHead_449bf0((struct ObjHead *)((void *)&esi->field_0x004), (short *)((void *)edi));
                    Net_SendMsgType0x19(3, (void *)&esi->field_0x004, 1, 0);
                    Army_SendMsgType0x19ForSlot_4496b0((struct Obj4490d0 *)(ebp), esi->field_0x004, 1);
                }
            }
            ebp = ((struct ObjUntyped *)(ebp))->Army_FindNextWithFirstDwordSet();
        } while ((int32_t)ebp < 4);
    }

    struct Obj4490d0 *esi = ((struct ObjUntyped *)(ebx))->Army_GetObj4490d0();
    if (esi) {
        Army_SendMsgType0x19ForSlot_4496b0((struct Obj4490d0 *)(ebx), esi->field_0x004, 2);
        Army_SendMsgType0x19ForSlot_4496b0((struct Obj4490d0 *)(ebx), esi->field_0x004, 1);
    }

    Army_FreeAndClear(ebx, 1);
    return 0;
}

/* 0x41e530 */
uint32_t ObjUntyped::ObjId_LookupDispatch_41e530(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x41e530);
    int32_t index = (int32_t)(((uint32_t)id >> 26) & 7u) - 1;
    uint32_t eax = (uint32_t)index * 829u;
    struct ObjHead *obj;

    if (index != -1) {
        if (g_armies[index].active == 0U) {
            return eax;
        }
    }
    obj = (struct ObjHead *)((struct ObjUntyped *)(id))->ObjId_Lookup();
    eax = (uint32_t)(intptr_t)obj;
    if (obj == NULL || g_699a94 != 2) {
        return eax;
    }
    eax = ObjKind_Dispatch3Args_431f60(obj, 0x2710, 9, &obj->field_0x004, 0);
    return eax;
}

/* 0x41e580 */
uint32_t AM_FASTCALL ArmyItem_CopyFieldsFromItemById(uint32_t arg_1, uint32_t arg_2)
{
    struct ArmyItem *dst;
    struct ArmyItem *src;
    uint32_t state;

    AM_TRACE(0x41e580);
    dst = ((struct ObjUntyped *)(arg_1))->Army_GetRecordById();
    if (dst == NULL)
        return 0;
    if (((struct ArmyItem *)(dst))->ArmyItem_41dd10() == 0)
        return 0;

    src = ((struct ObjUntyped *)(arg_2))->Army_GetRecordById();
    if (src == NULL)
        return 0;

    state = src->field_0x070;
    if (state == 0 || state == 6 || (int32_t)state < 2)
        return state;

    dst->pending_count = 0;
    if (g_69195c == 0)
        g_69195c = ((struct ObjUntyped *)(0))->ArmyRecords_FindNextEligibleWrapping();

    if (src->field_0x01c == 0)
        return Army_DispatchToItems_41b1a0((struct ArmyItem *)((int32_t)(uintptr_t)dst), 3, g_4e3aa4, 0, 1);

    dst->order_kind = src->order_kind;
    dst->idle_order = src->idle_order;
    dst->target_mode_en_route = src->target_mode_en_route;
    dst->target_mode_at_cell = src->target_mode_at_cell;
    dst->order_target_cell = src->order_target_cell;
    dst->order_target_position = src->order_target_position;
    dst->field_0x090 = src->field_0x090;
    dst->event_arg = (uint32_t)-2;
    dst->field_0x09c_value = 0;
    dst->event_id = src->event_id;
    dst->field_0x0ec = src->field_0x0ec;
    dst->field_0x0f0 = g_4e3aa4;
    dst->source_item_id = src->unit_type;
    return g_4e3aa4;
}

/* 0x41e6a0 */
uint32_t AM_FASTCALL Army_SetRecordField07c_41e6a0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41e6a0);
    uint32_t esi;
    esi = arg_2;
    uint32_t eax;
    eax = (uint32_t)((struct ObjUntyped *)(arg_1))->Army_GetRecordById();
    if (eax == 0) {
        goto	lbl_41e6af;
    }
    ((struct NetConnection *)eax)->field_0x07c = esi;
lbl_41e6af:
    return 0;
}

/* 0x41e6c0 */
uint32_t ObjUntyped::ObjId_ClearKindFlag_41e6c0(void)
{
    int32_t obj_id = (int32_t)this;
    AM_TRACE(0x41e6c0);
    uint32_t kind = ((uint32_t)obj_id >> 22) & 0xf;

    switch (kind) {
    case 2: {
        struct ArmyItem *record = ((struct ObjUntyped *)(obj_id))->Army_GetRecordById();
        if (record && record->pending_count) {
            int32_t threshold = (int32_t)record->field_0x070;
            record->pending_count = 0;
            if (threshold >= 2 && record->field_0x01c)
                g_69195c = (uint32_t)(uintptr_t)record;
        }
        return (uint32_t)(uintptr_t)record;
    }
    case 6: {
        struct Obj4490d0 *obj = ((struct ObjUntyped *)(obj_id))->ObjId_GetArmyObj4490d0();
        if (obj && obj->field_0x26c) {
            struct TargetNode *node = (struct TargetNode *)(obj->released_object);
            obj->field_0x26c = 0;
            return Obj_SetOrClearFlagBitsField8(node, 0x08000000, 1);
        }
        return (uint32_t)(uintptr_t)obj;
    }
    case 3: {
        struct ArmyItem *item = ((struct ObjUntyped *)(obj_id))->Army_GetItemById();
        if (item && item->deploy_time_ms)
            item->deploy_time_ms = 0;
        return (uint32_t)(uintptr_t)item;
    }
    default:
        return kind - 1;
    }
}

/* 0x41e750 */
uint32_t ObjUntyped::Army_SetFlagByIdKind_41e750(void)
{
    int32_t arg_1 = (int32_t)this;
    uint32_t kind;
    AM_TRACE(0x41e750);
    kind = ((uint32_t)(arg_1 >> 0x16) & 0xfU) - 1U;

    if (kind == 1U) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetRecordById();
        uint32_t result = (uint32_t)(uintptr_t)item;
        if (item != NULL) {
            item->pending_count = 1;
            if (g_69195c == result) {
                result = ((struct ObjUntyped *)(result))->ArmyRecords_FindNextEligibleWrapping();
                g_69195c = result;
            }
        }
        return result;
    }

    if (kind == 5U) {
        struct Obj4490d0 *obj = ((struct ObjUntyped *)((uint32_t)arg_1))->ObjId_GetArmyObj4490d0();
        uint32_t result = (uint32_t)(uintptr_t)obj;
        if (obj == NULL)
            return result;
        if (obj->field_0x26c == 0) {
            result = Obj_SetOrClearFlagBitsField8((struct TargetNode *)obj->released_object,
              0x8000000U, 0);
        }
        obj->field_0x26c = 1;
        return result;
    }

    if (kind == 2U) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetItemById();
        if (item != NULL)
            item->deploy_time_ms = 1;
        return (uint32_t)(uintptr_t)item;
    }

    return kind;
}

/* 0x41e7e0 */
uint32_t AM_FASTCALL ObjId_HealByPercent(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41e7e0);
    uint32_t eax = (uint32_t)arg_1;
    uint32_t ebx = (uint32_t)arg_2;
    uint32_t u_v3 = (uint32_t)((int32_t)eax >> 0x16) & 0xf;
    uint32_t result = 0;

    if (u_v3 == 2) {
        struct ArmyItem *esi = ((struct ObjUntyped *)(eax))->Army_GetRecordById();
        if (esi != NULL) {
            int32_t count = esi->last_used_index;
            if (count >= 0) {
                struct ArmyItem **items = (struct ArmyItem **)(esi->unit_slots);
                int32_t ebp = 0;
                do {
                    struct ArmyItem *item = items[ebp];
                    if (item != NULL) {
                        int16_t val_1c = item->field_0x01c;
                        if (val_1c != 0) {
                            int16_t val_1e = item->max_hit_points;
                            int32_t mul_res = (int32_t)ebx * (int32_t)val_1e;
                            int32_t div_res;
                            div_res = (int32_t)(((int64_t)mul_res * 0x51eb851f) >> 0x3f);
                            div_res = (div_res >> 5) + (div_res >> 31);
                            int32_t new_val = (int32_t)val_1c + div_res;
                            if ((int16_t)new_val > (int16_t)val_1e) {
                                new_val = (int32_t)val_1e;
                            }
                            item->field_0x01c = (int16_t)new_val;
                            esi->field_0x01c = esi->field_0x01c - val_1c + (int16_t)new_val;
                        }
                    }
                    ebp++;
                } while (ebp <= count);
            }
        }
    } else if (u_v3 == 6) {
        struct Obj4490d0 *obj = ((struct ObjUntyped *)(eax))->ObjId_GetArmyObj4490d0();
        if (obj != NULL) {
            int16_t val_1c = obj->field_0x01c;
            if (val_1c != 0) {
                int16_t val_1e = obj->field_0x01e;
                int32_t mul_res = (int32_t)ebx * (int32_t)val_1e;
                int32_t div_res;
                div_res = (int32_t)(((int64_t)mul_res * 0x51eb851f) >> 0x3f);
                div_res = (div_res >> 5) + (div_res >> 31);
                int32_t new_val = (int32_t)val_1c + div_res;
                obj->field_0x01c = (int16_t)new_val;
                if ((int16_t)new_val > (int16_t)val_1e) {
                    obj->field_0x01c = val_1e;
                }
            }
        }
    }
    return result;
}

/* 0x41e8e0 */
uint32_t ObjUntyped::Army_GetRecordById_41e8e0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x41e8e0);
    return (uint32_t)((struct ObjUntyped *)(arg_1))->Army_GetRecordById();
}

/* 0x41e8f0 */
uint32_t AM_FASTCALL Army_CallFn41e9c0OnFlaggedItems_41e8f0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    AM_TRACE(0x41e8f0);
    uint32_t slot = 0;
    uint32_t eax;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem **slot_ptr;
    int32_t i;

    if (arg_1 == -4) {
        slot = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(2);
    } else if (arg_1 == -5) {
        slot = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(3);
    } else if (arg_1 == -2) {
        slot = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(0);
    } else if (arg_1 == -3) {
        slot = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(1);
    }

    army = Army_Get(slot);
    item = army->items_begin;
    if (item < army->items_end) {
        do {
            if (item->deployed != 0) {
                Event_ArmyItemStoreObjectPosition_41e9c0(item->unit_type, arg_2, arg_3, arg_4, arg_5, arg_6);
            }
            item++;
        } while (item < army->items_end);
    }

    eax = (uint32_t)(uintptr_t)army->items_end;
    eax = (eax & 0xffffff00u) | army->deploy_count;
    if ((int8_t)army->deploy_count > 0) {
        slot_ptr = &army->items[0];
        i = 0;
        do {
            item = *slot_ptr;
            item->field_0x0f0 = 0;
            eax = Event_ArmyItemStoreObjectPosition_41e9c0(item->unit_type, arg_2, arg_3, arg_4, arg_5, arg_6);
            i++;
            slot_ptr++;
        } while (i < (int8_t)army->deploy_count);
    }
    return eax;
}

/* 0x41e9c0 */
uint32_t AM_FASTCALL Event_ArmyItemStoreObjectPosition_41e9c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    struct ArmyItem *rec;
    uint32_t kind_minus_1;
    int32_t state;
    void *obj;
    uint32_t eax;

    AM_TRACE(0x41e9c0);
    if (arg_1 == -4 || arg_1 == -3 || arg_1 == -5 || arg_1 == -2)
        return Army_CallFn41e9c0OnFlaggedItems_41e8f0(arg_1, arg_2, arg_3, arg_4, arg_5, arg_6);

    kind_minus_1 = (uint32_t)((arg_1 >> 0x16) & 0xf) - 1;
    if (kind_minus_1 != 1)
        return kind_minus_1;
    rec = ((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetRecordById();
    if (rec == NULL)
        return 0;
    eax = ((struct ArmyItem *)(rec))->ArmyItem_41dd10();
    if (eax == 0)
        return 0;
    state = (int32_t)rec->field_0x070;
    if (state == 0 || state == 6 || state <= 2)
        return (uint32_t)state;
    if (((arg_1 >> 0x1a) & 7) == 1 && rec->pending_count == 0 && g_4b4324 != 3)
        return (uint32_t)state & 0xffffff00u;
    obj = ((struct ObjUntyped *)((int32_t)arg_2))->ObjId_Lookup();
    if (obj == NULL)
        return 0;
    eax = ArmyItem_StorePos94AndCell98_41b990((int32_t)(uintptr_t)rec, 3, g_4e3aa4, (int32_t)(uintptr_t)obj, 1,
                    arg_3, arg_4, arg_5, arg_6);
    rec->field_0x2c0 = (int32_t)g_505d0c;
    return eax;
}

/* 0x41eac0 */
uint32_t AM_FASTCALL SnapPositionAndQueueEvent_41eac0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41eac0);
    uint32_t v0 = ObjId_SnapPositionToCellCenter(arg_2, (const unsigned int *)(arg_1));
    Army_ConsumeKindCounterAndQueueEvent(0, 1, v0);
    return v0;
}

/* 0x41eae0 */
uint32_t AM_FASTCALL Army_SnapPosThenConsumeKindCounterAndQueueEvent_41eae0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x41eae0);
    uint32_t v0 = ObjId_SnapPositionToCellCenter(2, &arg_1);
    uint32_t v1 = Army_ConsumeKindCounterAndQueueEvent(2, arg_3, v0);
    return v1;
}

/* 0x41eb00 */
uint32_t AM_FASTCALL ObjId_DispatchByTypeField(int32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x41eb00);

    uint32_t var1 = ObjId_SnapPositionToCellCenter((int32_t)arg_3, (const uint32_t *)arg_2);

    int32_t switch_key = ((int32_t)arg_1 >> 0x16) & 0xf;

    if (switch_key == 2) {
        arg_3 = var1;
        struct ArmyItem *var2 = ((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetRecordById();
        if (var2 != NULL) {
            int32_t idx = ((int32_t)var2->unit_type >> 0x1a) & 7;
            idx -= 1;
            if (((struct ObjUntyped *)(idx))->Army_IsOccupied_41ac10() != 0) {
                int32_t idx2 = ((int32_t)var2->unit_type >> 0x1a) & 7;
                int32_t idx3 = ((int32_t)var2->unit_type >> 0x10) & 0x3f;
                idx2 -= 1;
                idx3 -= 1;
                ArmyItem_Reset_41bd90((uint32_t)idx2, (uint32_t)idx3, (int32_t)(uintptr_t)var2);
                Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0((int32_t)(uintptr_t)var2, var2->field_0x0e0);
                DeployUnit_41ae60(var2, (int16_t)0, arg_3, 2, 0);
                return 0;
            }
        }
        return 0;
    } else if (switch_key == 6) {
        arg_3 = var1;
        struct Obj4490d0 *var4 = ((struct ObjUntyped *)((uint32_t)arg_1))->ObjId_GetArmyObj4490d0();
        if (var4 != NULL) {
            int32_t idx = ((int32_t)*(int32_t *)var4 >> 0x1a) & 7;
            idx -= 1;
            if (((struct ObjUntyped *)(idx))->Army_IsOccupied_41ac10() != 0) {
                DeployUnit_NotifyAndCenterViewport((struct Obj4490d0 *)((void *)(uintptr_t)var4), (unsigned int)(&arg_3), 0);
                return 0;
            }
        }
        return 0;
    } else if (switch_key == 3) {
        arg_3 = var1;
        struct ArmyItem *var3 = ((struct ObjUntyped *)((uint32_t)arg_1))->Army_GetItemById();
        if (var3 != NULL) {
            int32_t idx = ((int32_t)var3->unit_type >> 0x1a) & 7;
            idx -= 1;
            if (((struct ObjUntyped *)(idx))->Army_IsOccupied_41ac10() != 0) {
                uint16_t dx = (uint16_t)var3->field_0x070;
                uint32_t combined = ((arg_2 & 0xFFFF0000) | dx);
                DeployUnit_AndSendNetMsg((uint32_t)(uintptr_t)var3, (unsigned int)(&arg_3), combined);
                return 0;
            }
        }
        return 0;
    }

    return 0;
}

/* 0x41ebf0 */
uint32_t AM_FASTCALL Army_SetDwordAt4f9194BothWays_41ebf0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41ebf0);
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    {
        struct NetConnection *ecx = g_obj_4b4188;
        eax = ((struct NetConnection *)(ecx))->Obj4b4188_FindIndexInArray218(arg_1);
        esi = eax;
    }
    {
        struct NetConnection *ecx = g_obj_4b4188;
        edi = ((struct NetConnection *)(ecx))->Obj4b4188_FindIndexInArray218(arg_2);
    }
    Army_SetDwordAt4f9194(esi, edi, 1);
    Army_SetDwordAt4f9194(edi, esi, 1);
    return 0;
}

/* 0x41ec30 */
uint32_t AM_FASTCALL Army_ClearDword_41ec30(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41ec30);
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;
    uint32_t ecx;
    uint32_t edx;

    ecx = (unsigned int)(g_obj_4b4188);
    edi = arg_2;
    eax = ((struct NetConnection *)(ecx))->Obj4b4188_FindIndexInArray218(arg_1);
    ecx = (unsigned int)(g_obj_4b4188);
    esi = eax;
    eax = ((struct NetConnection *)(ecx))->Obj4b4188_FindIndexInArray218(arg_2);
    edi = eax;
    ecx = esi;
    edx = edi;
    eax = Army_SetDwordAt4f9194(ecx, edx, 0);
    edx = esi;
    ecx = edi;
    eax = Army_SetDwordAt4f9194(ecx, edx, 0);
    return eax;
}

/* 0x41ec70 */
uint32_t AM_FASTCALL Event_PlaySound_41ec70(const uint32_t *fallback_pos, int32_t obj_id, int32_t arg_3)
{
    AM_TRACE(0x41ec70);
    struct ObjHead *obj = NULL;
    uint32_t pos;

    if (obj_id != 0) {
        obj = (struct ObjHead *)((struct ObjUntyped *)(obj_id))->ObjId_Lookup();
    }

    if (obj == NULL) {
        pos = *fallback_pos;
    } else {
        int32_t kind_m1 = (int32_t)OBJID_KIND(obj_id) - 1;
        if (kind_m1 >= 6 && kind_m1 <= 8) {
            struct MapObject *rec = (struct MapObject *)obj;
            if (rec->field_0x068 == 9 && rec->field_0x06a == 12) {
                rec->field_0x070 |= 4;
            }
            pos = rec->placed_position;
        } else {
            pos = obj->field_0x004;
        }

        if ((uint16_t)pos == 0) {
            pos = (uint32_t)((struct ObjHead *)(obj))->ObjHead_44b0a0();
            if ((uint16_t)pos == 0 && kind_m1 == 1) {
                const struct ArmyItem *item = (const struct ArmyItem *)obj;
                pos = (uint16_t)item->deploy_position_x | ((uint32_t)(uint16_t)item->deploy_position_y << 16);
            }
        }
    }

    if (arg_3 == -1) {
        arg_3 = 0x7f;
    }

    uint32_t s4, s8;
    if (arg_3 == 0x7e || arg_3 == 0x84) {
        s8 = (uint32_t)-1;
        s4 = 0;
    } else {
        s4 = 0x96;
        s8 = 0x3ec;
    }

    return Obj_PlaySoundWithZeroArg_434b90(pos, pos >> 16, (uint32_t)arg_3, 0, 0x45, s4, 0, 0, 0, s8);
}

/* 0x41ed40 */
uint32_t AM_FASTCALL Event_MoveRecToPosition_41ed40(int32_t arg_1, uint32_t *arg_2, int32_t arg_3)
{
    AM_TRACE(0x41ed40);

    if (arg_1 == 0) {
        return 0;
    }

    struct MapObject *rec = (struct MapObject *)((struct ObjUntyped *)(arg_1))->ObjId_Lookup();
    if (rec == NULL) {
        return 0;
    }

    if (rec->weapon != NULL && rec->weapon->count == 0) {
        return (uint32_t)(uintptr_t)rec->weapon;
    }

    int32_t esi = 0;
    do {
        if (Army_Obj4490d0HasField28cOr290_41ee20((uint32_t)esi, (int32_t)(uintptr_t)rec) != 0) {
            return 1;
        }
        esi = ((struct ObjUntyped *)(esi))->Army_FindNextWithFirstDwordSet();
    } while (esi < 4);

    int32_t kind = OBJID_KIND(arg_1) - 1;
    if (kind < 6 || kind > 8) {
        return (uint32_t)kind;
    }

    struct ObjHead *obj4 = NULL;
    if (arg_3 != 0) {
        obj4 = (struct ObjHead *)((struct ObjUntyped *)(arg_3))->ObjId_Lookup();
    }

    uint32_t loc_4;
    if (obj4 == NULL) {
        loc_4 = *arg_2;
    } else {
        int32_t kind3 = OBJID_KIND(arg_3) - 1;
        uint32_t var5;
        if (kind3 < 6 || kind3 > 8) {
            var5 = obj4->field_0x004;
        } else {
            var5 = ((struct MapObject *)obj4)->placed_position;
        }

        if ((int16_t)var5 != 0) {
            loc_4 = var5;
        } else {
            int32_t var6 = ((struct ObjHead *)(obj4))->ObjHead_44b0a0();
            if ((int16_t)var6 != 0) {
                loc_4 = (uint32_t)var6;
            }
        }
    }

    return Rec4e30ec_SetPosition(rec, (int16_t *)&loc_4);
}

/* 0x41ee20 */
uint32_t AM_FASTCALL Army_Obj4490d0HasField28cOr290_41ee20(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41ee20);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(arg_1))->Army_GetObj4490d0();
    if (obj == NULL) {
        return 0;
    }
    if (obj->field_0x28c == (void *)(arg_2) ) {
        return 1;
    }
    return (obj->field_0x290 == (void *)(arg_2) ) ? 1 : 0;
}

/* 0x41ee50 */
uint32_t AM_FASTCALL Army_IncrementDwordArray_41ee50(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x41ee50);
    uint32_t eax = 0;
    int32_t ebx = -1;
    int32_t edi = -1;
    int32_t code;

    if (arg_3 == 2) {
        g_game->draw_unoccupied_slot_icons = 1;
        eax = (uint32_t)(uintptr_t)g_game;
        return eax;
    }

    if (arg_1 == -2 || arg_1 == -3 || arg_1 == -4 || arg_1 == -5) {
        if (arg_1 == -2) {
            code = 0;
        } else if (arg_1 == -3) {
            code = 1;
        } else if (arg_1 == -4) {
            code = 2;
        } else {
            code = 3;
        }
        eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(code);
        ebx = (int32_t)eax;
    }

    if (arg_2 == -2 || arg_2 == -3 || arg_2 == -4 || arg_2 == -5) {
        if (arg_2 == -2) {
            code = 0;
        } else if (arg_2 == -3) {
            code = 1;
        } else if (arg_2 == -4) {
            code = 2;
        } else {
            code = 3;
        }
        eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(code);
        edi = (int32_t)eax;
    }

    if (ebx >= 0 && edi >= 0 && arg_3 == 1) {
        eax = Army4f91c4_IncrementDwordArrayElement(ebx, edi);
    }

    return eax;
}

/* 0x41ef00 */
uint32_t ObjUntyped::Event_ClearPosAndGridMaskOfObjId_41ef00(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41ef00);
    struct NetConnection * edi;
    edi = (struct NetConnection *)((struct ObjUntyped *)(arg_1))->ObjId_Lookup();
    if (!edi) goto	L_done;
    if (!edi->field_0x00c) goto	L_done;
    struct Game * g;
    g = g_game;
    if (g->net_role) {
        int32_t esi;
        esi = 0;
        do {
            Army_CheckObjFields_41ef60((uint32_t)esi, (int32_t)edi);
            esi = ((struct ObjUntyped *)(esi))->Army_FindNextWithFirstDwordSet();
        } while (esi < 4);
    }
    int32_t ebx;
    ebx = arg_1;
    ebx = (ebx >> 0x16) & 0xf;
    int32_t eax;
    eax = ebx - 1;
    if (eax <= 5 || eax >= 9) goto	L_done;
    if (!(edi->field_0x07c & 1)) goto	L_done;
    ((struct MapObject *)((int32_t)edi))->Rec4e30ec_ClearPosAndGridMask_40e560();
L_done:
    return 0;
}

/* 0x41ef60 */
uint32_t AM_FASTCALL Army_CheckObjFields_41ef60(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41ef60);
    struct Obj4490d0 *esi = ((struct ObjUntyped *)(arg_1))->Army_GetObj4490d0();
    if (esi != 0) {
        if (esi->field_0x28c == (void *)(arg_2) ) {
            Obj_RemoveFromSlotAndDrop_449190((struct Obj4490d0 *)(esi->field_0x004), 1, 0);
            ((struct Obj4490d0 *)((int32_t)esi))->Obj_PlaySoundIfField4Nonzero_40d500();
        }
        if (esi->field_0x290 == (void *)(arg_2) ) {
            Obj_RemoveFromSlotAndDrop_449190((struct Obj4490d0 *)(esi->field_0x004), 2, 0);
            ((struct Obj4490d0 *)((int32_t)esi))->Obj_PlaySoundIfField4Nonzero_40d500();
        }
    }
    return 0;
}

/* 0x41efb0 */
uint32_t Obj_DispatchType3ForAllArmyItemsAndRecs(void)
{
    AM_TRACE(0x41efb0);

    int32_t ebp = 0;

    do {
        struct Army *army = Army_Get(ebp);

        struct ArmyItem *esi = army->items_begin;
        struct ArmyItem *eax_limit = army->items_end;

        while ((uint32_t)esi < (uint32_t)eax_limit) {
            uint32_t field_058 = esi->field_0x058;
            if (field_058 != 0 && field_058 != (uint32_t)-2) {
                if (esi->field_0x070 == 0) {
                    ((struct SightedObject *)((struct SightedObject *)esi))->Obj_Dispatch44f080_Type3();
                }
            }
            esi = (struct ArmyItem *)((char *)esi + sizeof(struct ArmyItem));
        }

        int8_t count = (int8_t)army->deploy_count;
        if (count > 0) {
            struct ArmyItem **esi_ptr = &army->items[0];
            int32_t ebx = 0;

            do {
                struct ArmyItem *ecx_val = *esi_ptr;
                if (ecx_val->unit_count == 2) {
                    uint32_t field_058 = ecx_val->field_0x058;
                    if (field_058 != 0 && field_058 != (uint32_t)-2) {
                        ((struct SightedObject *)((struct SightedObject *)ecx_val))->Obj_Dispatch44f080_Type3();
                    }
                }
                ebx++;
                esi_ptr++;
            } while (ebx < count);
        }

        ebp = ((struct ObjUntyped *)(ebp))->Army_FindNextWithFirstDwordSet();
    } while (ebp < 4);

    int32_t rec_count = g_4e30e8_count;
    if (rec_count > 0) {
        struct MapObject *rec = g_4e30ec_recs;
        uint32_t edi = 0;

        do {
            if (rec->field_0x01c == 0 && rec->max_health != 0) {
                uint32_t field_058 = rec->item_number;
                if (field_058 != 0 && field_058 != (uint32_t)-2) {
                    ((struct SightedObject *)((struct SightedObject *)rec))->Obj_Dispatch44f080_Type3();
                }
            }
            edi++;
            rec++;
        } while (edi < (uint32_t)rec_count);
    }

    return 0;
}

/* 0x41f080 */
int32_t AM_FASTCALL Armies_FindEntryByLinearKey(int32_t arg_1, int32_t arg_2)
{
    int32_t army_index = 0;
    int32_t result = 0;
    int32_t target = (int32_t)((uint32_t)g_4e368c * (uint32_t)arg_2 +
                               (uint32_t)arg_1);

    AM_TRACE(0x41f080);
    do {
        struct Army *army = Army_Get(army_index);
        struct ArmyItem *item = army->items_begin;

        while (item < army->items_end) {
            if (item->field_0x070 >= 2) {
                int32_t count = item->last_used_index;
                if (count >= 0) {
                    for (int32_t i = 0; i <= count; i++) {
                        struct Trooper *object = item->unit_slots[i];
                        if (object->cell == target)
                            return (int32_t)(uintptr_t)object;
                    }
                }
            }
            item++;
        }

        result = ((struct ObjUntyped *)(army_index))->Army_FindNextWithFirstDwordSet();
        army_index = result;
    } while (result < 4);

    return 0;
}

/* 0x41f110 */
uint32_t ObjUntyped::Obj_HasBits16to21Equal4Or5(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x41f110);
    uint32_t val = ((uint32_t *)arg_1)[0] >> 0x10 & 0x3f;
    if (val != 5 && val != 4) {
        return 0;
    }
    return 1;
}

/* 0x41f130 */
uint32_t ObjUntyped::ArmyItem_CellCenterNearProjectedPos_41f130(void)
{
    uint32_t arg_1 = (uint32_t)this;
    struct ArmyItem *item = (struct ArmyItem *)arg_1;
    struct ObjE4 *sprite = item->field_0x09c;
    double radius = sprite->pivot_to_bottom;
    int32_t dir, row, col;

    AM_TRACE(0x41f130);
    dir = Math_AddThenMaskMagnitude0xff((int16_t)item->field_0x008, 0x80);
    row = (int16_t)(int64_t)(g_4e9f78_dir_dy[dir] * radius + sprite->y) >> 4;
    col = (int16_t)(int64_t)(g_4ea778_dir_dx[dir] * radius + sprite->x) >> 4;
    return ((struct ObjUntyped *)((uint32_t)Map_FindFirstCellInExpandingSquareRings(arg_1, row * g_4e368c + col, 8, (CellCallback44a5e0)&ObjUntyped::Map_FindCell_Callback_NoArmyItem_41f1d0)))->Grid_CellIndexToCenterXY();
}

/* 0x41f1d0 */
int32_t ObjUntyped::Map_FindCell_Callback_NoArmyItem_41f1d0(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *end;

    AM_TRACE(0x41f1d0);
    army_index = (int32_t)((AM_AT(int32_t, g_69755c) >> 0x1a) & 7) - 1;
    ((struct ObjUntyped *)((uint32_t)arg_1))->Grid_CellIndexToCenterXY();
    if (((struct ObjUntyped *)(arg_1))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0)
        return 0;

    army = Army_Get(army_index);
    item = army->items_begin;
    end = army->items_end;
    while (item < end) {
        if (item->field_0x070 >= 2) {
            if (item->field_0x00c == arg_1)
                return 0;
            for (int32_t i = 0; i <= item->last_used_index; i++) {
                if (item->unit_slots[i]->cell == arg_1)
                    return 0;
            }
        }
        item++;
    }
    return arg_1;
}

/* 0x41f260 */
uint32_t ArmyItem_SetField0x9cAndResetObjs_41f260(void)
{
  AM_TRACE(0x41f260);

  int32_t counter = 0;

  do {
    struct Army *army = Army_Get(counter);
    struct ArmyItem *item = army->items_begin;

    while (item < army->items_end) {
      if ((int32_t)item->field_0x070 >= 2 && item->field_0x01c != 0 && item->follow_target == 0) {
        ArmyItem_StorePos94AndCell98_41b990((intptr_t)item, 1, item->position, 0, 1, 2, 2, (uint32_t)-2, 0);
        item->field_0x09c_value = 1;
      }
      item++;
    }

    if ((int8_t)army->deploy_count > 0) {
      int32_t count = (int8_t)army->deploy_count;
      for (int32_t i = 0; i < count; i++) {
        struct Vehicle *vehicle = army->vehicles[i];
        if (vehicle->cell != 0) {
          vehicle->pending_event_id = -2;
          vehicle->target_point = g_4e3aa4;
          vehicle->requested_speed = 0;
          vehicle->current_speed = 0;
        }
      }
    }

    counter = ((struct ObjUntyped *)(counter))->Army_FindNextWithFirstDwordSet();
  } while (counter < 4);

  return (uint32_t)counter;
}
