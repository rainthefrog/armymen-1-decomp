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

#include "hybrid/066_army_5.h"

/* 0x4348a0 */
uint32_t Explosions_Init(void)
{
    AM_TRACE(0x4348a0);

    if (g_6918dc != 0) {
        return 0;
    }

    ((struct ObjUntyped *)((int32_t)a_4e2f59))->DriveManager_ChdirDotThenPath();
    Globals507eec_Clear();

    g_6918d8 = LoadAxsFile((char *)s_4b48a0, 0);

    if (g_6918d8 == 0) {
        return 0xffffffff;
    }

    CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0(g_6918d8, (uint32_t)a_4b4860);
    ((struct Rec429400Table *)(a_4b4860))->Table429400_ResolveMissingValuesFromSource(0);

    g_6918dc = 1;

    return 0;
}

/* 0x434900 */
uint32_t ReleaseSpriteCatalog_434900(void)
{
    AM_TRACE(0x434900);
    if (g_6918dc != 0) {
        ((struct CSpriteCatalog *)((void *)g_6918d8))->SpriteCatalog_Release();
        g_6918dc = 0;
    }
    return 0;
}

/* 0x434930 */
void ObjE4Table67b498_ClearAndCreateAll_434930(void)
{
    AM_TRACE(0x434930);
    g_objRingIndex = 0;
    {
        uint8_t *esi = (uint8_t *)a_67b578;
        uint8_t *end = (uint8_t *)a_6919b8;
        do {
            ObjE4_ClearAndCreateObject_4146f0(0xff, 0xff, (struct ObjE4 *)(esi - 0xe0), 3);
            *(uint32_t *)esi = 0xffffffff;
            esi += 0xe4;
        } while ((int32_t)esi < (int32_t)end);
    }
}

/* 0x434970 */
uint32_t Table67b498_FreeAllEntryBuffers(void)
{
    AM_TRACE(0x434970);
    void **esi = (void **)a_67b510;
    do {
        ((struct ObjUntyped *)((uint32_t)(esi - 0x78 / sizeof(void *))))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
        if (*esi != 0) {
            lib_free(*esi);
        }
        esi += 0xe4 / sizeof(void *);
    } while (esi < (void **)a_691950);
    return 0;
}

/* 0x4349a0 */
uint32_t Nop_4349a0(void)
{
    AM_TRACE(0x4349a0);
    return 0;
}

/* 0x4349b0 */
uint32_t AM_FASTCALL Obj67b498Pool_InitNextRingSlot(uint32_t start, uint32_t x_low, int32_t y, int32_t arg)
{
    AM_TRACE(0x4349b0);

    uint32_t slot = g_objRingIndex;
    uint32_t x = (start & 0xffff0000u) | (uint16_t)x_low;
    struct ObjE4 *obj;

    g_objRingIndex = (uint32_t)((int32_t)(slot + 1) % 400);
    Nop_4349a0();
    obj = &a_67b498_objs[slot];
    ObjE4_Init_414340(obj, (int32_t)x, y, (int16_t *)a_4b4860, (int32_t)start, 0, 0);
    ObjE4_SetFlag1Chain_414770(obj, 0);
    if (arg != 0)
        Obj_SetField98PlusThousand_4143c0((struct Obj4490d0 *)((int32_t)obj), (uint32_t)arg);
    ((struct ObjE4 *)(obj))->ObjE4_ClampXYToRegionWithMargin32();
    return Obj_AdvancePositionByVelocity(obj, 0, 0);
}

/* 0x434a40 */
uint32_t Noop_434a40(void)
{
    AM_TRACE(0x434a40);
    return 0;
}

/* 0x434a50 */
uint32_t ObjE4Array67b498_UpdateActiveEntries(void)
{
    AM_TRACE(0x434a50);

    Noop_434a40();

    struct ObjE4 *esi = a_67b498_objs;
    struct ObjE4 *end = (struct ObjE4 *)(a_6918d8);

    do {
        if (esi->flags_linked_0x2 & 1) {
            ((struct ObjE4 *)(esi))->ObjChain_AdvanceAnimFrames_415200();
            ((struct ObjE4 *)(esi))->ObjE4_ClampXYToRegionWithMargin32();
            Obj_AdvancePositionByVelocity(esi, 0, 0);
        }
        esi++;
    } while ((int32_t)esi < (int32_t)end);

    return Noop_434a40();
}

/* 0x434a90 */
uint32_t ObjE4::ObjE4_434a90(void)
{
    struct ObjE4 * obj = this;
    struct SoundPlayRecord *record;

    AM_TRACE(0x434a90);
    record = obj->sound_record;
    if (record == NULL)
        return UINT32_MAX;

    ObjList_Dispatch3ArgsToAllExcept(record->field_0x000[0], record->field_0x000[1],
              (const int16_t *)(uintptr_t)record->area_bounds,
              record->field_0x004, record->damage_scale,
              (struct Obj42ff20 *)(uintptr_t)record->excluded_object,
              record->explosion_sequence,
              record->sound_id);
    lib_free(record);
    obj->sound_record = NULL;
    ((struct ObjE4 *)(obj))->ObjE4_ClearCC_D0_414860();
    return 0;
}

/* 0x434af0 */
void AM_FASTCALL ObjList_Dispatch3ArgsToAllExcept(int16_t arg_1, int16_t arg_2, const int16_t *arg_3, int32_t arg_4, int32_t arg_5, struct Obj42ff20 *arg_6, uint32_t arg_7, uint32_t arg_8)
{
    const int16_t *bounds;
    int32_t rect[4];
    uint32_t packed_pt;
    struct Obj42ff20 *obj;

    AM_TRACE(0x434af0);
    (void)arg_7;
    bounds = (arg_3 != NULL) ? arg_3 : (const int16_t *)a_4b4878;
    packed_pt = ((uint32_t)(uint16_t)arg_2 << 16) | (uint32_t)(uint16_t)arg_1;
    rect[0] = (int32_t)bounds[2] + (int32_t)arg_1;
    rect[1] = (int32_t)bounds[3] + (int32_t)arg_2;
    rect[2] = (int32_t)bounds[0] + rect[0];
    rect[3] = (int32_t)bounds[1] + rect[1];

    obj = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)rect))->Grids_FindOverlapsInRectAllThree_42ff20();
    while (obj != NULL) {
        struct Obj42ff20 *next = obj->field_0x060;
        if (obj != arg_6) {
            int32_t dmg = ((int32_t)obj->overlap_scale * arg_5) >> 8;
            ObjKind_Dispatch3Args_431f60(&obj->head, dmg, arg_4, &packed_pt, arg_8);
        }
        obj = next;
    }
}

/* 0x434b90 */
uint32_t AM_FASTCALL Obj_PlaySoundWithZeroArg_434b90(uint32_t cx, uint32_t dx, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5, uint32_t s6, uint32_t s7, uint32_t s8)
{
    AM_TRACE(0x434b90);
    return (uint32_t)Obj_PlaySound_434be0((uint16_t)cx, (uint16_t)dx, s1, s2, s3, (int32_t)s4, s5,
                               (int32_t)s6, 0, s7, (int32_t)s8);
}

/* 0x434be0 */
int32_t AM_FASTCALL Obj_PlaySound_434be0(uint32_t x, uint32_t y, uint32_t sequence, uint32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9, uint32_t arg10, int32_t sound)
{
    AM_TRACE(0x434be0);
    int16_t point[2];
    int32_t cell_x, cell_y, strength, index, level, handle, next;
    struct SoundPlayRecord *record;

    point[0] = (int16_t)x;
    point[1] = (int16_t)y;
    cell_x = point[0] >> 4;
    cell_y = point[1] >> 4;
    if (cell_x < 7 || cell_x > g_4e368c - 7 ||
        cell_y < 7 || cell_y > g_4e2ef0 - 7)
        return Audio_StartSoundScaledByDistance(sound, (uintptr_t)point);

    switch (sequence) {
    case 0x81: strength = 3; break;
    case 0x82: case 0x8b: strength = 8; break;
    case 0x83: case 0x8c: strength = 10; break;
    case 0x8a: strength = 5; break;
    default: strength = 0; break;
    }
    if (strength != 0)
        Extents4e3034_UpdateMaxByDistance_40ddb0(point, strength);

    Nop_4349a0();
    ObjE4_Init_414340(&a_67b498_objs[g_objRingIndex], (int16_t)x, (int16_t)y,
              (int16_t *)a_4b4860, sequence, 0, 0);
    if (arg8 != 0)
        Net_AppendMsgType0xa_438120((int16_t)x, (int16_t)y, sequence, arg9, sound);

    index = g_objRingIndex;
    a_67b498_objs[index].time_ms = g_game->time_ms_a & 0x7fff;
    a_67b498_objs[index].sound_id = -1;
    if (g_6918e4 != 6 && sound != -1) {
        level = ((struct ObjUntyped *)((uintptr_t)point))->Obj_DistancePercentOf1500_403190();
        if (level != 0) {
            if (((struct ObjUntyped *)(sound))->Audio_FindEntryById() == UINT32_MAX) {
                handle = Audio_CreateBufferDispatchByFlags(g_4e2130, sound, 0, 1);
                Audio_AddEntry(sound, handle, 1);
            } else {
                handle = Audio_CreateBufferDispatchByFlags(g_4e2130, sound, 0, 0x4001);
            }
            if (handle != -1) {
                a_67b498_objs[g_objRingIndex].sound_id = handle;
                if (arg9 == 0)
                    ((struct ObjUntyped *)(handle))->Audio_StartEntryById();
                Audio_SetVolumeFromPercent(handle, level, 0);
                ++g_6918e4;
            }
        }
        index = g_objRingIndex;
    }

    if (arg6 != 0) {
        record = (struct SoundPlayRecord *)lib_malloc(sizeof(*record));
        record->field_0x000[0] = (int16_t)x;
        record->field_0x000[1] = (int16_t)y;
        record->field_0x004 = (int16_t)arg5;
        record->area_bounds = arg4;
        record->damage_scale = arg6;
        record->excluded_object = arg7;
        record->explosion_sequence = sequence;
        record->sound_id = sound;
        index = g_objRingIndex;
        a_67b498_objs[index].sound_record = record;
        ObjE4_SetFrameCallback(&a_67b498_objs[index],
                  (AM_THISCALL void (*)(struct ObjE4 *))(void *)am_fnaddr_of(&ObjE4::ObjE4_434a90), 3, sequence);
        index = g_objRingIndex;
    }
#ifdef _MSC_VER
    ObjE4_SetFlag1Chain_414770(&a_67b498_objs[g_objRingIndex], 0);
#else
    ObjE4_SetFlag1Chain_414770(&a_67b498_objs[index], 0);
#endif
    if (arg9 != 0)
        Obj_SetField98PlusThousand_4143c0((struct Obj4490d0 *)&a_67b498_objs[g_objRingIndex], arg9);
    ((struct ObjE4 *)(&a_67b498_objs[g_objRingIndex]))->ObjE4_ClampXYToRegionWithMargin32();
    Obj_AdvancePositionByVelocity(&a_67b498_objs[g_objRingIndex], 0, 0);

    next = (int32_t)(g_objRingIndex + 1);
    g_objRingIndex = next % 400;
    if (strength > 3)
        return List6975f8_FillNodeFromTable6975f4_44da60((int16_t)x, (int16_t)y, (int32_t)lib_rand() % 3);
    return next / 400;
}

/* 0x4351e0 */
uint32_t AM_FASTCALL ArmyItem_AllocObjE4AtField68(struct Projectile *rec, uint32_t army_index, uint32_t unused)
{
    AM_TRACE(0x4351e0);
    (void)unused;
    uint32_t result = 0;

    Army_Get((int32_t)army_index);
    struct ObjE4 *obj = (struct ObjE4 *)lib_malloc(0xe4);
    rec->next_obj = obj;
    if (obj != NULL) {
        ObjE4_ClearAndCreateObject_4146f0(10, 10, obj, 2);
        result = 1;
    }
    return result;
}

/* 0x435220 */
uint32_t ObjUntyped::ArmyItem_FreeObjE4AtField68(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x435220);
    struct Game *game = (struct Game *)arg_1;
    if (game->net_role != 0) {
        ((struct ObjUntyped *)((uint32_t)game->net_role))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
        lib_free((void *)game->net_role);
        game->net_role = 0;
    }
    return 0;
}

/* 0x435250 */
uint32_t AM_FASTCALL Army_InitNextObjE4_435250(int32_t army_idx, struct Weapon *weapon, int32_t x, int32_t y, int32_t height_override, uint32_t dir, int32_t range, uint8_t arg8, struct Vehicle *vehicle, uint32_t owner_id)
{
    AM_TRACE(0x435250);

    struct Army *army = &g_armies[army_idx];
    uint32_t slot = army->next_entry_index;
    int32_t kind = weapon->kind;
    int32_t speed = (int32_t)weapon->speed;
    int32_t z_vel = (int32_t)weapon->height_velocity;

    int32_t height;
    uint32_t obj_type;
    int32_t sprite_start;
    int32_t shadow_start;
    uint32_t grid_type;

    switch (kind) {
    case 1:
    case 9:
    case 10:
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        height = 0;
        x += (int32_t)(int64_t)(g_4ea778_dir_dx[dir] * -10.0);
        y += (int32_t)(int64_t)(g_4e9f78_dir_dy[dir] * -10.0);
        grid_type = 1;
        break;

    case 2: {
        float f_range = (float)range;
        obj_type = 3;
        sprite_start = 0x5a;
        shadow_start = 0x5c;
        height = 8;
        int32_t r1 = ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60();
        int32_t base_speed = (int32_t)g_4b48c0;
        speed = (int32_t)(int64_t)(((double)f_range / (double)r1) * (double)(speed - base_speed) + (double)base_speed);
        int32_t r2 = ((struct ObjUntyped *)(weapon->kind))->Table50504e_GetShortByIndex_445c60();
        int32_t base_z = (int32_t)g_4b48bc;
        z_vel = (int32_t)(int64_t)(((double)f_range / (double)r2) * (double)(z_vel - base_z) + (double)base_z);
        range = 1000;
        grid_type = 2;
        break;
    }

    case 4:
    case 6:
        obj_type = 1;
        sprite_start = 0x5a;
        shadow_start = 0x5c;
        height = 8;
        grid_type = 1;
        break;

    case 5: {
        float f_range = (float)range;
        obj_type = 3;
        sprite_start = 0x5a;
        shadow_start = 0x5c;
        height = 8;
        int32_t r1 = ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60();
        int32_t base_z = (int32_t)g_4b48b4;
        z_vel = (int32_t)(int64_t)(((double)f_range / (double)r1) * (double)(z_vel - base_z) + (double)base_z);
        int32_t r2 = ((struct ObjUntyped *)(weapon->kind))->Table50504e_GetShortByIndex_445c60();
        int32_t base_speed = (int32_t)g_4b48b8;
        speed = (int32_t)(int64_t)(((double)f_range / (double)r2) * (double)(speed - base_speed) + (double)base_speed);
        range = 1000;
        grid_type = 2;
        break;
    }

    case 7:
    case 8:
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        height = 6;
        x += (int32_t)(int64_t)(g_4ea778_dir_dx[dir] * 10.0);
        y += (int32_t)(int64_t)(g_4e9f78_dir_dy[dir] * 10.0);
        grid_type = 1;
        break;

    case 21:
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        height = 0x60;
        z_vel = (int32_t)(int64_t)((-1000.0 / (double)range) * 96.0);
        grid_type = 1;
        break;

    default:
        height = range;
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        grid_type = 1;
        break;
    }

    if (height_override > 0) {
        height = height_override;
    }

    if (vehicle != NULL && vehicle->current_speed != 0) {
        int32_t diff = (int32_t)vehicle->angle - (int32_t)vehicle->turret_facing_angle;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < 0x30 || diff > 0xd0) {
            int32_t new_speed = speed + (int32_t)vehicle->current_speed;
            range = (new_speed * range) / speed;
            speed = new_speed;
        }
    }

    struct Projectile *rec = &army->objE4_entries[slot];
    struct ObjE4 *sprite = rec->next_obj;

    rec->owner_id = owner_id;
    rec->entry_index = -1;
    rec->field_0x084 = -1;
    rec->height_calculation_index = (uint32_t)weapon->kind;
    rec->launch_height = arg8;
    ObjHead_449bd0(rec, (uint32_t)army_idx, 3, obj_type, slot);

    y += height;
    if (sprite->field_0x070 != grid_type) {
        ((struct ObjE4 *)(sprite))->Obj_ReleaseEntryArrayAndFree_42d420();
        CreateObject(10, 10, sprite, grid_type);
    }

    ObjE4_Init_414340(sprite, x, y, (int16_t *)a_4b2b18, sprite_start, (int32_t)dir, -128);
    ObjE4_SetField18KeepPrevInField1A_4143e0(sprite, (uint32_t)height, (uint16_t)z_vel);
    sprite->field_0x0c0 = 0;
    sprite->frame_elapsed_ms = 0;
    sprite->field_0x03c = 0;
    ObjE4_SetFieldDC_414990(sprite, -128, speed);
    ObjE4_SetFlag1Chain_414770(sprite, 0);
    ObjE4_SetField8_4154b0((struct ObjE4 *)(intptr_t)sprite, ((struct ObjUntyped *)(army_idx))->Table4f75e8_GetEntry_418ba0());

    rec->travel_distance = 0;
    rec->max_range = range;

    struct Projectile *shadow_rec = &army->field_0xed4_entries[slot];
    struct ObjE4 *shadow_sprite = shadow_rec->next_obj;

    shadow_rec->owner_id = owner_id;
    shadow_rec->height_calculation_index = (uint32_t)weapon->kind;
    shadow_sprite->frame_elapsed_ms = 0;
    ObjHead_449bd0(shadow_rec, (uint32_t)army_idx, 3, obj_type, slot);

    ObjE4_Init_414340(shadow_sprite, x, y, (int16_t *)a_4b2b18, shadow_start, (int32_t)dir, -128);
    ObjE4_SetField18KeepPrevInField1A_4143e0(shadow_sprite, 0, 0);
    ObjE4_SetFieldDC_414990(shadow_sprite, -128, speed);
    ObjE4_SetFlag1Chain_414770(shadow_sprite, 0);

    shadow_rec->travel_distance = 0;
    shadow_rec->max_range = range;

    army->next_entry_index++;
    if ((int32_t)army->next_entry_index >= 20) {
        army->next_entry_index = 0;
    }

    return (uint32_t)(uintptr_t)rec;
}

/* 0x435750 */
uint32_t AM_FASTCALL Army_SetNextEntryAndAdvanceIndex_435750(int32_t army, struct Weapon *obj, int16_t x, int16_t y, int32_t dir, uint32_t arg6, int32_t arg7, uint32_t id)
{
    AM_TRACE(0x435750);
    struct Army *a = &g_armies[army];
    int32_t slot = a->next_entry_index;
    struct Projectile *rec = &a->objE4_entries[slot];

    rec->owner_id = id;
    rec->entry_index = -1;
    rec->height_calculation_index = 3;

    if (g_game->time_ms_a - obj->last_call_time_ms < 300 && obj->last_entry_slot >= 0) {
        struct Projectile *prev = &a->objE4_entries[obj->last_entry_slot];
        if ((prev->next_obj->flags_linked_0x2 & 1) && prev->height_calculation_index == 3)
            prev->entry_index = (int16_t)slot;
    }
    obj->last_entry_slot = (int16_t)slot;
    obj->last_call_time_ms = g_game->time_ms_a;

    int32_t angle = dir + (int32_t)(lib_rand() & 7) - 3;
    if (angle < 0)
        angle += 0x100;
    else if (angle > 0xff)
        angle -= 0x100;

    int32_t px = x + (int32_t)(g_4ea778_dir_dx[angle] * *(const double *)&g_4a0ce0);
    int32_t py = y + (int32_t)(g_4e9f78_dir_dy[angle] * *(const double *)&g_4a0ce0);
    rec->field_0x004 = (int16_t)px;
    rec->current_y = (int16_t)py;
    rec->launch_height = (uint8_t)(arg7 > 0 ? arg7 : 0);

    ObjHead_449bd0(rec, army, 3, 5, a->next_entry_index);

    struct ObjE4 *sprite = rec->next_obj;
    if (sprite->field_0x070 != 3) {
        ((struct ObjE4 *)(sprite))->Obj_ReleaseEntryArrayAndFree_42d420();
        CreateObject(0x40, 0x40, sprite, 3);
    }
    sprite->target_dir_index = (int16_t)angle;
    sprite->dir_index = (int16_t)angle;
    int16_t dir8 = (int16_t)(((angle + 0x10) >> 5) & 7);
    sprite->frame_index = 0;
    sprite->frame_elapsed_ms = 0;
    sprite->field_0x0b6 = 0;
    sprite->dir_slot = dir8;
    sprite->image_records = 0;
    sprite->seq_table = 0;
    sprite->current_sequence = 0;
    sprite->frame_array = 0;
    sprite->current_image = ((struct ObjE4Image **)(uintptr_t)g_flamImageGrid)[(int32_t)g_flamGridColumns * dir8];
    sprite->mode = 0x80;
    sprite->upper_half = 0;
    sprite->step_y = 0;
    sprite->height = 0;
    sprite->field_0x0b8 = 0;
    int32_t s = (int32_t)arg6 >> 31;
    sprite->speed = (int16_t)((arg6 ^ (uint32_t)s) - (uint32_t)s + g_4be3ac);
    sprite->field_0x0bc = 0;
    sprite->field_0x0c0 = 0;
    sprite->packed_point = rec->current_x;
    sprite->field_0x03c = 0x7fff;
    ObjE4_SetFlag1Chain_414770(sprite, 0);

    rec->max_range = 300;
    rec->travel_distance = 0;
    if ((int32_t)++a->next_entry_index >= 20)
        a->next_entry_index = 0;
    return 0;
}

/* 0x435990 */
uint32_t AM_FASTCALL Display_SetPixelIfInRect4e2fd4(uint16_t arg_1, uint16_t arg_2)
{
    uint32_t point;

    AM_TRACE(0x435990);
    point = (uint32_t)arg_1 | ((uint32_t)arg_2 << 16);
    if (Rect_ContainsPoint16(&g_4e2fd4_viewport, &point) != 0) {
        return Display_SetPixelViaSurfaceDC(&point, 0x14fff2);
    }
    return 0;
}

/* 0x4359c0 */
uint32_t AM_FASTCALL fn_4359c0(void *arg_1, int32_t arg_2)
{
    AM_TRACE(0x4359c0);
    uint32_t v1;
    v1 = *(uint32_t *)arg_1;
    uint32_t v2;
    v2 = v1 >> 0x16;
    uint32_t v3;
    v3 = v2 & 0xf;
    uint32_t v4;
    v4 = v3 - 1;
    if (v4 == 4) {
        goto	check_param;
    }
    if (v4 != 5) {
        goto	default_ret;
    }
check_param:
    if (arg_2 == 2) {
        goto	default_ret;
    }
    if (arg_2 <= 3) {
        goto	compute_result;
    }
    if (arg_2 > 6) {
        goto	default_ret;
    }
compute_result:
    v2 = v1 >> 0x1a;
    v3 = v2 & 7;
    v4 = v3 - 1;
    if (v4 != g_6918f8) {
        return 0;
    }
    return 1;
default_ret:
    return 1;
}

/* 0x435a10 */
uint32_t AM_FASTCALL ObjE4_CollectHitsAtPoint_435a10(struct tagPOINTS *point, struct Obj42ff20 **hit)
{
    AM_TRACE(0x435a10);
    *hit = NULL;
    struct Projectile * source;
    source = g_6918ec_rec;
    int32_t height;
    int32_t filter;

    switch (source->height_calculation_index) {
    case 1:
    case 4:
    case 9:
    case 10: {
        struct ObjE4 * sprite;
        sprite = (struct ObjE4 *)(uintptr_t)g_691900;
        height = (int32_t)(int64_t)((double)sprite->height - (double)sprite->height_fraction);
        filter = source->travel_distance;
        break;
    }
    default: {
        struct ObjE4 * sprite;
        sprite = (struct ObjE4 *)(uintptr_t)g_691900;
        height = sprite->height;
        filter = 0;
        break;
    }
    }

    struct Obj42ff20 * candidate;
    candidate = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)(&point->x))->Grid_CollectHitsAtPoint();
    struct Projectile *other;
    for (; candidate != NULL; candidate = candidate->field_0x060) {
        source = g_6918ec_rec;
        uint32_t eligible;
        eligible = Obj_CheckHitHeight_435c80(candidate, source, height, filter);
        other = (struct Projectile *)(uintptr_t)g_6918f0;
        if (!eligible)
            continue;

        uint32_t index;
        index = other->height_calculation_index;
        int32_t category;
        category = (int8_t)g_4b4570_bytes[index];
        int32_t value;
        value = g_505044[index].effect_amount_percent;
        uint32_t kind;
        kind = OBJID_KIND(candidate->head.field_0x000);

        switch (kind) {
        case 5:
        case 6:
            if (g_6918e8 != 0) {
                source = g_6918ec_rec;
                switch (source->height_calculation_index) {
                case 1:
                case 7:
                case 8:
                case 9:
                case 10:
                case 21:
                    value = Obj_DoubleValueIfInAngleRange_432050(value, other->next_obj->dir_index,
                                      (struct ObjE4 *)candidate);
                    break;
                }
                source = g_6918ec_rec;
                ObjKind_Dispatch3Args_431f60(&candidate->head, value, category,
                                             (uint32_t *)point, source->owner_id);
            }
            *hit = candidate;
            goto	accepted;
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
            if (g_6918e8 != 0) {
                source = g_6918ec_rec;
                ObjKind_Dispatch3Args_431f60(&candidate->head, value, category,
                                             (uint32_t *)point, source->owner_id);
            }
            *hit = candidate;
            goto	accepted;
        case 4:
        default:
            continue;
        }
    }

    {
        int32_t cell;
        cell = (point->y >> 4) * (int32_t)g_4e368c + (point->x >> 4);
        int32_t terrain_height;
        terrain_height = (g_4e355c_cells[cell] >> 2) & 0x3c;
        source = g_6918ec_rec;
        if (source->height_calculation_index == 6)
            height = (int32_t)((uint32_t)height + 4u);
        if (terrain_height < height)
            return 0;
    }

accepted:
    other = (struct Projectile *)(uintptr_t)g_6918f0;
    ObjE4_SetField9E_414900(other->next_obj, 0, 0);
    source = g_6918ec_rec;
    ObjE4_SetField9E_414900(source->next_obj, 0, 0);
    return 1;
}

/* 0x435c80 */
uint32_t AM_FASTCALL Obj_CheckHitHeight_435c80(struct Obj42ff20 *obj, struct Projectile *rec, uint32_t height, int32_t arg_4)
{
    AM_TRACE(0x435c80);

    uint32_t obj_id = obj->head.field_0x000;
    if (obj_id == rec->owner_id) {
        return 0;
    }

    uint32_t kind = (obj_id >> 22) & 0xf;
    switch (kind) {
    case 3:
        if (obj->field_0x01c == 0) {
            return 0;
        }
        return Obj_IsDxAtMostKindValuePlusCellNibble_418a80((uint32_t)obj, height);

    case 4:
        return 0;

    case 5:
        if (obj->field_0x01c == 0) {
            return 0;
        }
        if (rec->height_calculation_index != 3 &&
            ((obj_id >> 26) & 7) == ((rec->field_0x000 >> 26) & 7)) {
            return 0;
        }
        if (arg_4 != 0 && arg_4 < 0x30) {
            return 1;
        }
        return (int32_t)height <= ((struct ObjHead *)(&obj->head))->Obj_GetKindValuePlusCellNibble_449f20() + 2;

    case 6:
        if (obj->field_0x01c == 0) {
            return 0;
        }
        if (rec->height_calculation_index != 3 &&
            ((obj_id >> 26) & 7) == ((rec->field_0x000 >> 26) & 7)) {
            return 0;
        }
        if (arg_4 != 0 && arg_4 < 0x30) {
            return 1;
        }
        return (int32_t)height <= ((struct ObjHead *)(&obj->head))->Obj_GetKindValuePlusCellNibble_449f20();

    case 7:
    case 8:
    case 9:
    case 10:
        if (LinkedRing_CheckFlags70_432010((int32_t)obj, (uint32_t)rec) != 0) {
            return 0;
        }
        if (obj->field_0x06f == 0 && (uint32_t)obj->height != height) {
            return 0;
        }
        return Obj_CheckKindValueAtLeast_40e600(obj, (int16_t)height);

    default:
        return 0;
    }
}

/* 0x435dc0 */
int32_t ObjUntyped::TileGrid_GetCellValuePlusMaxObjValueAtPoint(void)
{
    int16_t * point = (int16_t *)this;
    AM_TRACE(0x435dc0);
    int16_t row = (int16_t)(point[1] >> 4);
    uint32_t cell_index = (uint32_t)(int32_t)row * (uint32_t)g_4e368c
                          + (uint32_t)(int32_t)(int16_t)(point[0] >> 4);
    uint8_t cell = g_4e355c_cells[cell_index];
    int32_t bits = (int32_t)(((uint32_t)cell & 0xf0) >> 2);

    int32_t best = 0;
    struct Obj42ff20 *node = (struct Obj42ff20 *)((struct ObjUntyped *)(point))->Grid_CollectHitsAtPoint();
    while (node != NULL) {
        int32_t value = (int32_t)((struct ObjHead *)(&node->head))->ObjHead_449e90();
        if (value > best) {
            best = value;
        }
        node = node->field_0x060;
    }
    return best + bits;
}

#ifdef _MSC_VER
#define __builtin_fabsl(x) fabs((double)(x))

#endif

#define SOURCE  ((struct Projectile *)(uintptr_t)g_6918ec)
#define DRIVER  ((struct Projectile *)(uintptr_t)g_6918f0)
#define LEAD    ((struct ObjE4 *)(uintptr_t)g_6918fc)
#define SPRITE  ((struct ObjE4 *)(uintptr_t)g_691900)
#define KIND_BITS(rec) (((rec)->field_0x000 >> 16) & 0x3f)

typedef uint32_t (AM_FASTCALL *Place4366e0)(struct Obj4490d0 *, int32_t, int32_t, int32_t, int32_t);
#define PLACE(rec, px, py, h, h2) \
    (((Place4366e0)Rec435220_SetPosAndPlaySound_4366e0)((struct Obj4490d0 *)(rec), (px), (py), (h), (h2)))

typedef int32_t (AM_FASTCALL *InRect404d90)(void *, void *);
#define IN_RECT(rect, pt) (((InRect404d90)Rect_ContainsPoint16)((rect), (pt)))

#ifdef _MSC_VER
#pragma optimize("g", off)
#endif
/* 0x435e20 */
uint32_t Rec435220_AdvanceByDeltaMsAndCollide_435e20(void)
{
    AM_TRACE(0x435e20);
    uint32_t delta;
    delta = g_game->frame_delta_ms;
    struct Projectile * driver;
    driver = DRIVER;
    struct Projectile * source;
    source = SOURCE;
    struct ObjE4 *lead, *sprite;
    int32_t found;
    found = 0;
    int32_t height;
    float dist;

    g_deltaMs = delta;
    g_6918fc = (uint32_t)(uintptr_t)driver->next_obj;
    g_691900 = (uint32_t)(uintptr_t)source->next_obj;
    lead = LEAD;
    sprite = SPRITE;
    if (lead->speed == 0 || delta == 0)
        return delta;

    if (KIND_BITS(source) == 2) {
        Obj_PlaySoundWithZeroArg_434b90((uint16_t)sprite->x,
                  (uint16_t)(sprite->y - sprite->height),
                  0x79, (uint32_t)(uintptr_t)a_4b4868,   0x45, 0, 0, 0, 0, (uint32_t)-1);
        lead = LEAD;
        sprite = SPRITE;
        source = SOURCE;
        delta = g_deltaMs;
    }

    dist = (float)((long double)lead->speed * (int32_t)delta * 0.001f);

    switch (source->height_calculation_index) {
    case 1:
    case 9:
    case 10:
        if (sprite->height > 0) {
            long double range = source->travel_distance;
            if ((long double)dist + range > 48.0f) {
                sprite->height_fraction = (float)((long double)(sprite->height - source->launch_height)
                                                    * range / source->max_range);
                sprite = SPRITE;
                source = SOURCE;
            }
        }
        height = (int32_t)(int64_t)((long double)sprite->height - sprite->height_fraction);
        delta = g_deltaMs;
        break;
    case 4:
        if (sprite->height > 0) {
            sprite->height_fraction = (float)((long double)(sprite->height - source->launch_height)
                                                * source->travel_distance / source->max_range);
            sprite = SPRITE;
            source = SOURCE;
        }
        height = (int32_t)(int64_t)((long double)sprite->height - sprite->height_fraction);
        delta = g_deltaMs;
        break;
    default:
        height = sprite->height;
        break;
    }

    if (sprite->height_velocity != 0 && delta != 0) {
        int32_t whole;
        sprite->height_fraction = (float)((long double)delta * sprite->height_velocity * 0.001f
                                            + sprite->height_fraction);
        sprite = SPRITE;
        whole = (int32_t)(int64_t)sprite->height_fraction;
        sprite->height_fraction = (float)((long double)sprite->height_fraction - whole);
        SPRITE->height += (int16_t)whole;
        if (SPRITE->height <= 0) {
            SPRITE->height = 0;
            SPRITE->height_velocity = 0;
        } else {
            uint32_t fall;
            fall = (g_deltaMs * g_4b48b0) / 1000u;
            SPRITE->height_velocity -= (int16_t)fall;
            if (SPRITE->height_velocity == 0)
                SPRITE->height_velocity = -1;
        }
        height = SPRITE->height;
    } else if (sprite->height > 0) {
        source->travel_distance += (int32_t)(int64_t)dist;
        height = (int32_t)(int64_t)((long double)SPRITE->height - SPRITE->height_fraction);
    }

    lead = LEAD;
    int32_t x;
    x = lead->x;
    int32_t y;
    y = lead->y;
    lead->position_x = (float)((long double)g_4ea778_dir_dx[lead->dir_index] * dist
                                      + lead->position_x);
    lead = LEAD;
    lead->y_fraction = (float)((long double)g_4e9f78_dir_dy[lead->dir_index] * dist
                                      + lead->y_fraction);
    lead = LEAD;
    int32_t step_x;
    step_x = (int32_t)(int64_t)lead->position_x;
    int32_t step_y;
    step_y = (int32_t)(int64_t)lead->y_fraction;
    float fx;
    fx = (float)step_x;
    float fy;
    fy = (float)step_y;
    lead->upper_half = (int16_t)step_x;
    LEAD->step_y = (int16_t)step_y;
    LEAD->position_x = (float)((long double)LEAD->position_x - fx);
    LEAD->y_fraction = (float)((long double)LEAD->y_fraction - fy);

    int32_t new_x;
    new_x = x + (int16_t)step_x;
    int32_t new_y;
    new_y = y + (int16_t)step_y;
    POINTS point;
    struct Obj42ff20 *hit;
    point.x = (int16_t)new_x;
    point.y = (int16_t)new_y;

    if (!IN_RECT(a_4e2ff4, &point)) {
        if (!IN_RECT(a_4e3024, &point)) {
            PLACE(SOURCE, SOURCE->field_0x004, SOURCE->current_y, height, 0);
            found = 1;
            goto	check_range;
        }
        if (LEAD->speed > 0 && (SOURCE->height_calculation_index == 2 || SOURCE->height_calculation_index == 5))
            LEAD->speed = 25;
    }

    point.y = (int16_t)(new_y - height);
    if ((int16_t)(new_y - height) <= (int32_t)g_4e3028)
        SPRITE->height = (int16_t)(new_y - (int32_t)g_4e3028 - 1);

    int32_t lift;
    lift = KIND_BITS(SOURCE) == 2 ? -(int32_t)SPRITE->height : 0;

    if (!(__builtin_fabsl(fx) < __builtin_fabsl(fy))) {
        long double slope = (long double)fy / __builtin_fabsl(fx);
        float step;
        step = (float)(slope + slope);
        float acc;
        acc = (float)y;
        if (fx > 0.0f) {
            while (x < new_x) {
                x += 2;
                if (x < new_x) {
                    long double sum = (long double)acc + step;
                    acc = (float)sum;
                    y = (int32_t)(int64_t)sum;
                } else {
                    x = new_x;
                    y = new_y;
                }
                point.x = (int16_t)x;
                point.y = (int16_t)(lift + y);
                if (ObjE4_CollectHitsAtPoint_435a10(&point, &hit))
                    goto	struck;
            }
        } else if (fx < 0.0f) {
            while (x > new_x) {
                x -= 2;
                if (x > new_x) {
                    long double sum = (long double)acc + step;
                    acc = (float)sum;
                    y = (int32_t)(int64_t)sum;
                } else {
                    x = new_x;
                    y = new_y;
                }
                point.x = (int16_t)x;
                point.y = (int16_t)(lift + y);
                if (ObjE4_CollectHitsAtPoint_435a10(&point, &hit))
                    goto	struck;
            }
        }
    } else {
        long double slope = (long double)fx / __builtin_fabsl(fy);
        float step;
        step = (float)(slope + slope);
        float acc;
        acc = (float)x;
        if (fy > 0.0f) {
            while (y < new_y) {
                y += 2;
                if (y < new_y) {
                    long double sum = (long double)acc + step;
                    acc = (float)sum;
                    x = (int32_t)(int64_t)sum;
                } else {
                    x = new_x;
                    y = new_y;
                }
                point.x = (int16_t)x;
                point.y = (int16_t)(lift + y);
                if (ObjE4_CollectHitsAtPoint_435a10(&point, &hit))
                    goto	struck;
            }
        } else if (fy < 0.0f) {
            while (y > new_y) {
                y -= 2;
                if (y > new_y) {
                    long double sum = (long double)acc + step;
                    acc = (float)sum;
                    x = (int32_t)(int64_t)sum;
                } else {
                    x = new_x;
                    y = new_y;
                }
                point.x = (int16_t)x;
                point.y = (int16_t)(lift + y);
                if (ObjE4_CollectHitsAtPoint_435a10(&point, &hit))
                    goto	struck;
            }
        }
    }
    goto	move;

struck:
    PLACE(DRIVER, x, y, height, (int32_t)(uintptr_t)hit);
    found = 1;

move:
    ((struct ObjE4 *)(LEAD))->ObjChain_AdvanceAnimFrames_415200();
    ((struct ObjE4 *)(SPRITE))->ObjChain_AdvanceAnimFrames_415200();
    {
        int16_t speed;
        speed = (int16_t)(int64_t)dist;
        LEAD->move_distance = speed;
        SPRITE->move_distance = speed;
    }
    LEAD->x = (int16_t)new_x;
    LEAD->y = (int16_t)new_y;
    SPRITE->packed_point = LEAD->packed_point;
    if (KIND_BITS(SOURCE) == 2 || KIND_BITS(SOURCE) == 4) {
        int32_t ground;
        ground = ((struct ObjUntyped *)(&LEAD->packed_point))->TileGrid_GetCellValuePlusMaxObjValueAtPoint();
        LEAD->height = (int16_t)ground;
    }
    if (!(__builtin_fabsl(LEAD->position_x) >= 0.001))
        LEAD->field_0x0b8 = 0;
    if (!(__builtin_fabsl(LEAD->y_fraction) >= 0.001))
        LEAD->field_0x0bc = 0;
    SOURCE->previous_point = SOURCE->current_x;
    SOURCE->current_x = SPRITE->packed_point;
    SOURCE->angle = (uint16_t)SPRITE->dir_index;
    DRIVER->previous_point = DRIVER->current_x;
    DRIVER->current_x = LEAD->packed_point;
    DRIVER->angle = (uint16_t)LEAD->dir_index;
    DRIVER->travel_distance += (int32_t)(int64_t)dist;

check_range:
    {
        int32_t range;
        range = ((struct ObjUntyped *)((int32_t)SOURCE->height_calculation_index))->Table50504e_GetShortByIndex_445c60();
        if (!found && DRIVER->travel_distance <= range
            && (LEAD->speed != 0 || SPRITE->height_velocity != 0)) {
            ObjE4_ForceRelinkGridCells_42d4e0(LEAD, 0);
            return ObjE4_ForceRelinkGridCells_42d4e0(SPRITE, 0);
        }
    }
    if (!found)
        PLACE(SOURCE, SOURCE->field_0x004, SOURCE->current_y, height, 0);
    ObjE4_SetField9E_414900(LEAD, 0, (uint16_t)LEAD->dir_index);
    ObjE4_SetField9E_414900(SPRITE, 0, (uint16_t)SPRITE->dir_index);
    ((struct ObjUntyped *)(SOURCE->field_0x084))->StopEntryById_401fe0();
    ObjE4_ForceRelinkGridCells_42d4e0(LEAD, 0);
    return ObjE4_ForceRelinkGridCells_42d4e0(SPRITE, 0);
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

/* 0x4366e0 */
uint32_t AM_FASTCALL Rec435220_SetPosAndPlaySound_4366e0(struct Obj4490d0 *arg_1, uint16_t arg_2, uint16_t arg_3, int16_t arg_4, int32_t arg_5)
{
    AM_TRACE(0x4366e0);
    struct Obj4490d0_068 *rec = (struct Obj4490d0_068 *)(uintptr_t)arg_1->action;
    rec->point_low_word = arg_2;
    rec->point_high_word = arg_3;

    uint32_t point = (uint32_t)arg_2 | ((uint32_t)arg_3 << 16);
    arg_1->field_0x004 = point;

    uint32_t idx = (uint32_t)arg_1->field_0x07c;
    int32_t kind = (int8_t)g_4b4570_bytes[idx];
    int32_t table = g_505044[idx].effect_amount_percent;

    if (g_6918e8 == 0) {
        return (uint32_t)(uintptr_t)arg_1;
    }

    uint32_t loc_4 = point;

    if (arg_5 == 0) {
        uint16_t hi = (uint16_t)(loc_4 >> 16);
        uint16_t lo = (uint16_t)loc_4;
        int32_t col = (int32_t)(int16_t)((int16_t)hi >> 4) * (int32_t)(uint16_t)g_4e368c;
        int32_t row = (int32_t)(int16_t)((int16_t)lo >> 4);
        const uint8_t *cell = (const uint8_t *)(uintptr_t)((uint32_t)g_mapCellFlags + (uint32_t)col + (uint32_t)row);

        if ((*cell & 1) != 0) {
            return Obj_PlaySoundWithZeroArg_434b90(point, (uint32_t)hi, 0x92, (uint32_t)(uintptr_t)a_4b4868,
                             (uint32_t)kind, (uint32_t)table, 0, 1, (uint32_t)arg_1->last_action,
                             0x3f1);
        }
    }

    uint16_t new_hi = (uint16_t)((loc_4 >> 16) - (uint16_t)arg_4);
    loc_4 = (loc_4 & 0xffffu) | ((uint32_t)new_hi << 16);
    return Sound_PlayByKindAtPoint_445a50(0, table, (uint32_t)kind, (int16_t *)&loc_4, 0,
                     (uint32_t)arg_1->last_action);
}

/* 0x4367c0 */
uint32_t AM_FASTCALL CheckGridHits_4367c0(int16_t *arg_1, int32_t arg_2)
{
    AM_TRACE(0x4367c0);

    struct ObjE4 *sprite = g_6918ec_rec->next_obj;
    if (sprite->field_0x0b6 < 0x20) {
        return 0;
    }
    sprite->field_0x0b6 = (int16_t)(sprite->field_0x0b6 - 0x20);

    uint32_t idx = g_6918ec_rec->height_calculation_index;
    int32_t kind = (int8_t)g_4b4570_bytes[idx];
    int32_t dmg = g_505044[idx].effect_amount_percent;
    uint32_t hit = 0;

    struct Obj42ff20 *obj = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Grid_CollectHitsAtPoint();
    while (obj != NULL) {
        if (Obj_CheckHitHeight_435c80(obj, g_6918ec_rec, 0, 0) != 0) {
            if (g_6918e8 != 0) {
                ObjKind_Dispatch3Args_431f60(&obj->head, dmg, kind, (uint32_t *)arg_1, g_6918ec_rec->owner_id);
            }
            uint32_t obj_kind = OBJID_KIND(obj->head.field_0x000);
            if (obj_kind == 3 || (obj_kind >= 7 && obj_kind <= 10)) {
                if (((struct ObjHead *)(&obj->head))->Obj_GetKindValuePlusCellNibble_449f20() >= arg_2) {
                    hit = 1;
                }
            }
        }
        obj = obj->field_0x060;
    }

    int32_t cell = (int32_t)(int16_t)(arg_1[1] >> 4) * (int32_t)(uint16_t)g_4e368c
                 + (int32_t)(int16_t)(arg_1[0] >> 4);
    int32_t elev = (int32_t)((g_4e355c_cells[cell] & 0xf0u) >> 2);
    if (arg_2 < elev) {
        hit = 1;
    }

    return hit;
}

/* 0x4368f0 */
uint32_t Sprite_AnimateAndMove_4368f0(void)
{
    AM_TRACE(0x4368f0);

    struct Game *game = g_game;
    uint32_t delta = game->frame_delta_ms;
    g_deltaMs = delta;

    struct Projectile *rec = g_6918ec_rec;
    struct ObjE4 *sprite = rec->next_obj;
    int16_t speed = sprite->speed;
    if (speed == 0 || delta == 0)
        return (uint32_t)(uintptr_t)game;

    sprite->frame_elapsed_ms += (int16_t)game->frame_delta_ms;
    sprite->field_0x0b6 += (int16_t)g_game->frame_delta_ms;
    int16_t frame = sprite->frame_index;
    int32_t frame_duration = ((const int32_t *)a_4be3b0)[frame];
    if (sprite->frame_elapsed_ms > frame_duration) {
        sprite->frame_elapsed_ms -= (int16_t)frame_duration;
        frame = ++sprite->frame_index;
        if (frame >= (int32_t)g_flamGridColumns) {
            sprite->flags_linked_0x2 = 0;
            return ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0);
        }
        sprite->speed = (int16_t)(speed + ((const int32_t *)a_4be400)[frame]);
        int32_t image = (int32_t)(sprite->dir_slot * g_flamGridColumns + frame);
        sprite->current_image = ((struct ObjE4Image **)(uintptr_t)g_flamImageGrid)[image];
    }

    union {
        uint32_t bits;
        float value;
    } scale = { g_4a0ce8 };
    int16_t direction = sprite->dir_index;
    float distance = (float)((long double)g_deltaMs * sprite->speed * scale.value);
    long double x = (long double)g_4ea778_dir_dx[direction] * distance + sprite->position_x;
    int32_t step_x = (int32_t)(int64_t)x;
    sprite->position_x = (float)(x - step_x);
    long double y = (long double)g_4e9f78_dir_dy[direction] * distance + sprite->y_fraction;
    int32_t step_y = (int32_t)(int64_t)y;
    sprite->y_fraction = (float)(y - step_y);

    POINTS point = {
        (int16_t)(sprite->x + (int16_t)step_x),
        (int16_t)(sprite->y + (int16_t)step_y)
    };
    if (Rect_ContainsPoint16(a_4e3024, &point) == 0) {
        sprite->flags_linked_0x2 = 0;
        return ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0);
    }

    sprite->x = point.x;
    sprite->y = point.y;
    sprite->upper_half = (int16_t)step_x;
    sprite->step_y = (int16_t)step_y;
    int32_t whole_distance = (int32_t)(int64_t)distance;
    sprite->move_distance = (int16_t)whole_distance;

    rec = g_6918ec_rec;
    rec->previous_point = rec->current_x;
    rec->current_x = sprite->packed_point;
    rec->angle = sprite->dir_index;
    rec->travel_distance = (int32_t)((uint32_t)rec->travel_distance + whole_distance);

    struct ObjE4 *target = NULL;
    if (rec->entry_index >= 0) {
        struct Army *army = (struct Army *)(uintptr_t)g_updatingArmy;
        target = army->objE4_entries[rec->entry_index].next_obj;
    }

    int32_t dx = 0;
    int32_t dy = 0;
    int32_t squared = 0;
    if (rec->entry_index >= 0 && (target->flags_linked_0x2 & 1)) {
        dx = target->x - sprite->x;
        dy = target->y - sprite->y;
        squared = (int32_t)((uint32_t)dx * dx + (uint32_t)dy * dy);
    } else if (rec->entry_index >= 0 || rec->travel_distance > 10) {
        int32_t range = rec->travel_distance;
        if (range >= (int32_t)g_4b48c4)
            range = (int32_t)g_4b48c4;
        direction = sprite->dir_index;
        dx = (int32_t)(0u - (uint32_t)(int64_t)((long double)g_4ea778_dir_dx[direction] * range));
        dy = (int32_t)(0u - (uint32_t)(int64_t)((long double)g_4e9f78_dir_dy[direction] * range));
        squared = (int32_t)((uint32_t)range * range);
    }

    uint32_t hits = 0;
    if (squared > 25) {
        if (squared < 100) {
            point.x = (int16_t)(sprite->x + (dx >> 1));
            point.y = (int16_t)(sprite->y + (dy >> 1));
            RecArray698d70_AddType3Rec(point.x, point.y, sprite->dir_slot, sprite->frame_index);
            hits = CheckGridHits_4367c0(&point.x, g_6918ec_rec->launch_height);
        } else if (squared < 400) {
            int32_t quarter_x = dx >> 2;
            int32_t quarter_y = dy >> 2;
            point.x = (int16_t)(sprite->x + quarter_x);
            point.y = (int16_t)(sprite->y + quarter_y);
            RecArray698d70_AddType3Rec(point.x, point.y, sprite->dir_slot, sprite->frame_index);
            hits = CheckGridHits_4367c0(&point.x, g_6918ec_rec->launch_height);

            point.x = (int16_t)(sprite->x + quarter_x * 2);
            point.y = (int16_t)(sprite->y + quarter_y * 2);
            RecArray698d70_AddType3Rec(point.x, point.y, sprite->dir_slot, sprite->frame_index);
            hits += CheckGridHits_4367c0(&point.x, g_6918ec_rec->launch_height);
        } else {
            int32_t quarter_x = dx >> 2;
            int32_t quarter_y = dy >> 2;
            point.x = (int16_t)(sprite->x + quarter_x);
            point.y = (int16_t)(sprite->y + quarter_y);
            RecArray698d70_AddType3Rec(point.x, point.y, sprite->dir_slot, sprite->frame_index);
            hits = CheckGridHits_4367c0(&point.x, g_6918ec_rec->launch_height);

            point.x = (int16_t)(sprite->x + (dx >> 1));
            point.y = (int16_t)(sprite->y + (dy >> 1));
            RecArray698d70_AddType3Rec(point.x, point.y, sprite->dir_slot, sprite->frame_index);
            hits += CheckGridHits_4367c0(&point.x, g_6918ec_rec->launch_height);

            point.x = (int16_t)(sprite->x + (uint32_t)dx - quarter_x);
            point.y = (int16_t)(sprite->y + (uint32_t)dy - quarter_y);
            RecArray698d70_AddType3Rec(point.x, point.y, sprite->dir_slot, sprite->frame_index);
        }
    }

    hits += CheckGridHits_4367c0(&sprite->x, g_6918ec_rec->launch_height);
    rec = g_6918ec_rec;
    if (hits != 0) {
        int32_t stop_range = (int32_t)((uint32_t)rec->max_range - 16);
        if (rec->travel_distance < stop_range) {
            rec->travel_distance = stop_range;
            sprite->speed = 30;
            sprite->frame_index = (int16_t)(g_flamGridColumns - 3);
            sprite->frame_elapsed_ms = 0;
            int32_t image = (int32_t)(sprite->dir_slot * g_flamGridColumns + sprite->frame_index);
            sprite->current_image = ((struct ObjE4Image **)(uintptr_t)g_flamImageGrid)[image];
        }
    }
    if (rec->travel_distance > rec->max_range)
        sprite->flags_linked_0x2 = 0;

    return ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0);
}

/* 0x436e50 */
uint32_t ObjUntyped::Army_UpdateRec435220EntriesByKind_436e50(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x436e50);
    g_6918f8 = arg_1;
    uint32_t eax;
    eax = ((struct ObjUntyped *)(arg_1))->Army_IsOccupied_41ac10();
    g_6918e8 = eax;
    uint32_t ecx;
    ecx = arg_1 + arg_1 * 2;
    ecx = ecx << 3;
    ecx = ecx - arg_1;
    uint32_t edi;
    edi = 0;
    ecx = ecx + ecx * 8;
    ecx = arg_1 + ecx * 4;
    ecx = ecx * 8 + (uint32_t)g_armies;
    g_updatingArmy = ecx;
    uint32_t esi;
    esi = 0;
    do {
        uint32_t eax2;
        eax2 = ecx + esi + 0x434;
        g_6918ec = eax2;
        struct Projectile * rec;
        rec = (struct Projectile *)eax2;
        uint32_t edx;
        edx = (uint32_t)rec->next_obj;
        if ((*(uint8_t *)edx & 1) == 0) {
            goto	loop_continue;
        }
        uint32_t eax3;
        eax3 = *(uint32_t *)eax2;
        eax3 = eax3 >> 0x10;
        eax3 = eax3 & 0x3f;
        eax3--;
        if (eax3 == 5) {
            g_6918f0 = edi;
            Sprite_AnimateAndMove_4368f0();
        } else {
            g_6918f0 = ecx + esi + 0xed4;
            Rec435220_AdvanceByDeltaMsAndCollide_435e20();
        }
    loop_continue:
        esi += 0x88;
    } while (esi < 0xaa0);
    return eax;
}
