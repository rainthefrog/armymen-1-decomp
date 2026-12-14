#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x4162d0 */
uint32_t AM_FASTCALL Map_CanPlaceFootprint(uint32_t unknown_forwarded_argument, int32_t footprint)
{

    struct FootprintMask *mask = (struct FootprintMask *)(uintptr_t)footprint;
    uint32_t row_index = 0;
    uint16_t *mask_row = &mask->row_bits[0];

    do {
        uint32_t column_index = 0;
        uint32_t bit_index = 0xf;

        do {
            uint32_t cell_bit = 1u << bit_index;
            if (*mask_row & cell_bit) {
                if (!Map_IsCellClear((int32_t)column_index + mask->origin_x,
                               (int32_t)row_index + mask->origin_y,
                               unknown_forwarded_argument)) {
                    return 0;
                }
            }
            column_index++;
            bit_index--;
        } while (bit_index != 0xffffffff);

        mask_row++;
        row_index++;
    } while (row_index < 0x10);

    return 1;
}

/* 0x416350 */
uint32_t AM_FASTCALL Map_IsCellClear(int32_t cell_x, int32_t cell_y, uint32_t unknown_unused_argument)
{
    int32_t x;
    x = cell_x;
    int32_t y;
    y = cell_y;
    uint32_t eax;
    uint32_t cell_index;

    if (x < 0) goto	L_fail;
    if (y < 0) goto	L_fail;

    eax = (uint32_t)g_mapCellWidth;
    if (x >= (int32_t)eax) goto	L_fail;

    cell_index = (uint32_t)g_mapCellHeight;
    if (y >= (int32_t)cell_index) goto	L_fail;

    cell_index = (uint32_t)y * eax;
    cell_index += (uint32_t)x;
    eax = g_terrainBlockCellAddress;
    if ((int8_t)(*(uint8_t *)(cell_index + eax)) >= 0x0f) goto	L_fail;

    eax = Army_FindItemAtCell(x, y);
    if (eax != 0) goto	L_fail;

    return 1;

L_fail:
    return 0;
}

/* 0x4163a0 */
void ObjUntyped::Map_DecrementFootprintOccupancy(void)
{
    const struct FootprintMask * footprint = (const struct FootprintMask *)this;
    for (int32_t r = 0; r < 16; r++) {
        int32_t cell_y = r + footprint->origin_y;
        if (cell_y < 0 || cell_y >= (int32_t)g_mapCellHeight)
            continue;
        for (int32_t c = 0; c < 16; c++) {
            int32_t cell_x = footprint->origin_x + c;
            if (cell_x < 0 || cell_x >= (int32_t)g_mapCellWidth)
                continue;
            if (footprint->row_bits[r] & (1u << (15 - c)))
                g_vehicleBlockCells[cell_y * g_footprintGridStride + cell_x]--;
        }
    }
}

/* 0x416430 */
void Vehicle::RemoveFootprint(void)
{
    struct Vehicle * vehicle = this;
    ((struct ObjUntyped *)(&vehicle->footprint_mask))->Map_DecrementFootprintOccupancy();
}

/* 0x416440 */
void Vehicle::AddFootprint(void)
{
    struct Vehicle * vehicle = this;
    const struct FootprintMask *footprint = &vehicle->footprint_mask;
    for (int32_t r = 0; r < 16; r++) {
        int32_t cell_y = r + footprint->origin_y;
        if (cell_y < 0 || cell_y >= (int32_t)g_mapCellHeight)
            continue;
        for (int32_t c = 0; c < 16; c++) {
            int32_t cell_x = footprint->origin_x + c;
            if (cell_x < 0 || cell_x >= (int32_t)g_mapCellWidth)
                continue;
            if (footprint->row_bits[r] & (1u << (15 - c)))
                g_vehicleBlockCells[cell_y * g_footprintGridStride + cell_x]++;
        }
    }
}

/* 0x4164e0 */
uint32_t Vehicle::ClearRegisteredFootprint(void)
{
    struct Vehicle * vehicle = this;

    if (vehicle->footprint_state != 2)
        return 0;

    ((struct Vehicle *)(vehicle))->RemoveFootprint();
    vehicle->footprint_state = 0;
    return 2;
}

/* 0x416510 */
void AM_FASTCALL Vehicle_RegisterFootprint(struct Vehicle *vehicle, int32_t register_footprint)
{

    if (register_footprint != 0) {
        ((struct Vehicle *)(vehicle))->AddFootprint();
        vehicle->footprint_state = 2;
    }
}

/* 0x416530 */
uint32_t AM_FASTCALL Map_CountFootprintAndOccupiedCells(uint32_t unknown_forwarded_argument, int32_t footprint, void *covered_count_out, void *blocked_count_out)
{
    struct FootprintMask *mask = (struct FootprintMask *)(uintptr_t)footprint;
    uint32_t *covered_count = (uint32_t *)covered_count_out;
    uint32_t *blocked_count = (uint32_t *)blocked_count_out;
    int32_t mask_row = 0;
    int32_t mask_column;
    uint32_t eax = 0;

    *covered_count = 0;
    *blocked_count = 0;
    do {
        mask_column = 0;
        for (int32_t bit = 0xf; bit >= 0; bit--) {
            eax = 1u << bit;
            if ((mask->row_bits[mask_row] & eax) != 0) {
                *covered_count += 1;
                eax = Map_IsCellClear(mask_column + (int32_t)mask->origin_x,
                                mask_row + (int32_t)mask->origin_y,
                                unknown_forwarded_argument);
                if (eax == 0) {
                    *blocked_count += 1;
                    eax = (uint32_t)(uintptr_t)blocked_count_out;
                }
            }
            mask_column++;
        }
        mask_row++;
    } while (mask_row < 0x10);
    return eax;
}

/* 0x4165d0 */
void AM_FASTCALL Map_CountFootprintAndBlockedCells(uint32_t n, const struct FootprintMask *footprint, int32_t *covered_count, int32_t *blocked_count)
{
    *covered_count = 0;
    *blocked_count = 0;
    for (int32_t r = 0; r < 16; r++) {
        for (int32_t c = 0; c < 16; c++) {
            if (!(footprint->row_bits[r] & (1u << (15 - c))))
                continue;
            (*covered_count)++;
            if (Map_IsCellBelowBlockThreshold(footprint->origin_x + c, footprint->origin_y + r, n) == 0)
                (*blocked_count)++;
        }
    }
}

/* 0x416670 */
uint32_t AM_FASTCALL Map_IsCellBelowBlockThreshold(int32_t cell_x, int32_t cell_y, uint32_t unknown_unused_argument)
{
    int32_t x;
    x = cell_x;
    int32_t y;
    y = cell_y;
    uint16_t map_width;
    uint16_t map_height;
    uint32_t is_clear;

    if (x < 0) {
        is_clear = 0;
        goto	done;
    }

    if (y < 0) {
        is_clear = 0;
        goto	done;
    }

    map_width = g_mapCellWidth;
    if (x >= (int32_t)map_width) {
        is_clear = 0;
        goto	done;
    }

    map_height = g_mapCellHeight;
    if (y >= (int32_t)map_height) {
        is_clear = 0;
        goto	done;
    }

    y = y * (int32_t)map_width + x;
    is_clear = g_terrainBlockCellAddress;
    if (((int8_t)((uint8_t *)is_clear)[y]) >= 0x0f) {
        is_clear = 0;
        goto	done;
    }

    is_clear = 1;

done:
    return is_clear;
}

/* 0x4166c0 */
uint32_t Deploy_Nop(void)
{
    return 0;
}

/* 0x4166d0 */
uint32_t AM_FASTCALL FootprintMask_SubtractOverlap(struct FootprintMask *base_mask, struct FootprintMask *source_mask, struct FootprintMask *dest_mask)
{
    *dest_mask = *source_mask;

    int32_t xdiff = (int32_t)source_mask->origin_x -
                    (int32_t)base_mask->origin_x;
    int32_t column_distance = xdiff < 0 ? -xdiff : xdiff;
    if (column_distance > 15)
        return 0;

    int32_t ydiff = (int32_t)source_mask->origin_y -
                    (int32_t)base_mask->origin_y;
    int32_t source_column = xdiff < 0 ? -xdiff : 0;
    int32_t overlap_width = xdiff > 0 ? 16 - xdiff : 16;
    int32_t destination_row = ydiff < 0 ? -ydiff : 0;
    int32_t overlap_height = ydiff > 0 ? 16 - ydiff : 16;

    if (destination_row >= overlap_height)
        return 0;

    overlap_height -= destination_row;
    for (int32_t row = 0; row < overlap_height; row++) {
        uint16_t *destination_bits = &dest_mask->row_bits[destination_row + row];
        const uint16_t source_bits = base_mask->row_bits[ydiff + destination_row + row];

        if (source_column < overlap_width) {
            int32_t cell_bit = 15 - source_column;
            int32_t remaining_count = overlap_width - source_column;
            for (int32_t i = 0; i < remaining_count; i++, cell_bit--) {
                int32_t src_bit = cell_bit + (int32_t)base_mask->origin_x -
                                  (int32_t)source_mask->origin_x;
                if (source_bits & (uint16_t)(1u << (src_bit & 0x1f)))
                    *destination_bits &= (uint16_t)~(1u << (cell_bit & 0x1f));
            }
        }
    }

    return 0;
}

/* 0x4167f0 */
uint32_t AM_FASTCALL FootprintMask_ContainsCell(int32_t cell_x, int32_t cell_y, const struct FootprintMask *footprint)
{
    int32_t mx = footprint->origin_x;
    if (cell_x < mx || cell_x > mx + 15)
        return 0;
    int32_t my = footprint->origin_y;
    if (cell_y < my || cell_y > my + 15)
        return 0;
    return (footprint->row_bits[cell_y - my] & (1u << (mx - cell_x + 15))) != 0;
}

/* 0x416860 */
int32_t AM_FASTCALL Army_FindItemAtCell(uint32_t cell_x, uint32_t cell_y)
{

    for (int32_t army_index = 0; army_index < ARMY_COUNT; army_index++) {
        struct Army *army = Army_Get(army_index);

        if ((int8_t)army->vehicle_count <= 0) {
            continue;
        }

        int32_t item_index = 0;
        do {
            struct Vehicle *obj = army->vehicles[item_index];

            if (obj->deployment_state == 1 && obj->cell_index != 0 &&
                FootprintMask_ContainsCell((int32_t)cell_x, (int32_t)cell_y,
                                  &obj->footprint_mask) != 0) {
                return (int32_t)(uintptr_t)obj;
            }

            item_index++;
        } while (item_index < (int32_t)(int8_t)army->vehicle_count);
    }

    return 0;
}

/* 0x4168e0 */
uint32_t Vehicle_LoadSprites(void)
{
    char vehicle_path[0x20];
    char sprite_name[0x40];
    int32_t file_count;
    int32_t loaded_count;
    int32_t index;
    int32_t file_index;
    int32_t army_index;
    int32_t catalog;

    if (g_vehicleSpritesLoaded != 0) {
        return 1;
    }
    lib_sprintf(vehicle_path, g_vehiclePathFormat, (const char *)g_objectArchiveDirectory);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)vehicle_path))->DriveManager_ChdirDotThenPath();

    file_count = 0;
    loaded_count = 0x2ee0;
    for (index = 1; index <= 4; index++) {
        int32_t sum = 0;
        int32_t progress;

        for (file_index = 0; file_index < 4; file_index++) {
            sum += g_armySlots[file_index].vehicle_counts[index];
        }
        if (sum == 0) {
            continue;
        }

        progress = loaded_count;
        file_count += 2;
        loaded_count += 0xbe;
        for (army_index = 0; army_index < 2; army_index++) {
            SpriteCatalog_ResetByteCounts();
            lib_sprintf(sprite_name, g_pathJoinFormat, (const char *)(uintptr_t)((struct ObjUntyped *)(index))->Vehicle_GetTypeName(), g_vehicleSpriteFileNames[army_index]);
            catalog = SpriteCatalog_LoadFile(sprite_name, 0x480);
            if (catalog != 0) {
                CSpriteCatalog_ForwardSlotBuild((uint32_t)catalog, (uint32_t)(uintptr_t)g_vehicleFirstSetSlotTables[index - 1]);
                g_vehicleFirstSetCatalogs[index][army_index] = catalog;
            }
            Progress_DrawBar(progress, 0x4e20);
            progress += 0x5f;
        }
        ((struct ObjUntyped *)(index))->Vehicle_GetTypeName();
        ((struct SlotTable *)(g_vehicleFirstSetSlotTables[index - 1]))->BorrowMissingPayloads(NULL);

        progress = loaded_count;
        file_count += 2;
        loaded_count += 0xbe;
        for (army_index = 0; army_index < 2; army_index++) {
            SpriteCatalog_ResetByteCounts();
            lib_sprintf(sprite_name, g_pathJoinFormat, (const char *)(uintptr_t)((struct ObjUntyped *)(index))->Vehicle_GetTypeName(), g_vehicleSecondSpriteFileNames[army_index]);
            catalog = SpriteCatalog_LoadFile(sprite_name, 0x480);
            if (catalog != 0) {
                CSpriteCatalog_ForwardSlotBuild((uint32_t)catalog, (uint32_t)(uintptr_t)g_vehicleSecondSetSlotTables[index - 1]);
                g_vehicleSecondSetCatalogs[index][army_index] = catalog;
            }
            Progress_DrawBar(progress, 0x4e20);
            progress += 0x5f;
        }
        ((struct ObjUntyped *)(index))->Vehicle_GetTypeName();
        ((struct SlotTable *)(g_vehicleSecondSetSlotTables[index - 1]))->BorrowMissingPayloads(NULL);
    }

    loaded_count = file_count * 0x5f + 0x2ee0;
    for (file_index = 0; file_index < 2; file_index++) {
        uint32_t flags = 0x80;

        if (crt_strncmp(crt_strupr(g_sharedVehicleSpriteFileNames[file_index]), g_shadowSpriteName, 4) == 0) {
            flags = 0;
        }
        catalog = SpriteCatalog_LoadFile(g_sharedVehicleSpriteFileNames[file_index], flags);
        if (catalog != 0) {
            CSpriteCatalog_ForwardSlotBuild((uint32_t)catalog, (uint32_t)(uintptr_t)&g_vehicleTable);
            g_sharedVehicleSpriteCatalogs[file_index] = (void *)(uintptr_t)catalog;
        }
        Progress_DrawBar(loaded_count, 0x4e20);
        loaded_count += 0x5f;
    }
    ((struct SlotTable *)(&g_vehicleTable))->BorrowMissingPayloads(NULL);
    g_vehicleSpritesLoaded = 1;
    Geometry_BuildFootprintSpans();
    return g_vehicleSpritesLoaded;
}

/* 0x416b80 */
void Vehicle_ReleaseSprites(void)
{
    if (g_vehicleSpritesLoaded == 0)
        return;
    for (int group = 0; group < 4; group++) {
        for (int k = 0; k < 2; k++) {
            ((struct CSpriteCatalog *)(g_vehicleShadowCatalogs[group * 2 + k]))->SpriteCatalog_Release();
            g_vehicleShadowCatalogs[group * 2 + k] = NULL;
        }
        for (int k = 0; k < 2; k++) {
            ((struct CSpriteCatalog *)(g_vehicleSpriteCatalogs[group * 2 + k]))->SpriteCatalog_Release();
            g_vehicleSpriteCatalogs[group * 2 + k] = NULL;
        }
    }
    for (int k = 0; k < 2; k++) {
        ((struct CSpriteCatalog *)(g_sharedVehicleSpriteCatalogs[k]))->SpriteCatalog_Release();
        g_sharedVehicleSpriteCatalogs[k] = NULL;
    }
    g_vehicleSpritesLoaded = 0;
}

/* 0x416c00 */
uint32_t AM_FASTCALL Vehicle_GetWeaponOrigin(struct Vehicle *vehicle, int16_t *origin_out)
{

    struct Sprite *sprite = vehicle->sprites;
    if (vehicle->use_second_sprite != 0) {
        sprite += 1;
    }

    struct AnimationFrame *frame = &sprite->frames[sprite->frame_index];
    origin_out[0] = (int16_t)(frame->x_offset + sprite->x);
    origin_out[1] = (int16_t)(frame->y_offset + sprite->y);

    return (uint32_t)sprite;
}

/* 0x416c60 */
uint32_t Vehicle::FireWeapon(void)
{
    struct Vehicle * vehicle = this;

    struct Weapon *weapon = vehicle->weapon;
    if (weapon == NULL || weapon->type == 0) {
        return 0;
    }

    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1((int32_t)vehicle->object_id) - 1))->Army_IsLocallyControlled() != 0) {
        if (((struct Weapon *)(weapon))->IsReloaded() == 0 || weapon->use_count == 0) {
            return 0;
        }
        if (weapon->use_count > 0) {
            weapon->use_count--;
        }
        ((struct Sprite *)((struct Sprite *)weapon))->Weapon_ResetReload();
        ((struct ObjUntyped *)(vehicle))->Net_QueueVehicleFire();
    }

    ((struct ObjUntyped *)((uint32_t)vehicle))->Object_StoreAllArmySightings();

    uint32_t fire_origin = (uint32_t)vehicle;
    Vehicle_GetWeaponOrigin(vehicle, (int16_t *)&fire_origin);
    ((struct Vehicle *)(vehicle))->SetFireRangeAndAngle(fire_origin);

    uint32_t id = vehicle->object_id;
    uint32_t terrain_height = ((struct ObjectHeader *)((struct ObjectHeader *)vehicle))->Object_GetTerrainHeight();
    int32_t angle = (int16_t)vehicle->fire_angle;
    uint32_t range = vehicle->fire_range;
    uint32_t fire_height = ((struct ObjectHeader *)((struct ObjectHeader *)vehicle))->Object_GetTerrainHeight() + 8;

    Weapon_DispatchFire(OBJID_ARMY_PLUS1((int32_t)vehicle->object_id) - 1, weapon,
              (const struct tagPOINTS *)&fire_origin, fire_height, range, angle, terrain_height, id);

    return 0;
}

/* 0x416d10 */
uint32_t Vehicle::SetFireRangeAndAngle(uint32_t fire_origin)
{
    struct Vehicle * vehicle = this;
    uint64_t range_and_angle = Weapon_ComputeFireAngleAndRange(vehicle->weapon, &fire_origin, (int32_t)vehicle->turret_angle, NULL);
    vehicle->fire_range = (uint8_t)range_and_angle;
    vehicle->fire_angle = (uint16_t)(range_and_angle >> 32);
    return (uint32_t)range_and_angle;
}

/* 0x416d40 */
uint32_t AM_FASTCALL Army_AllocateVehicle(uint32_t army_index, int32_t vehicle_type)
{

    struct Army *army = Army_Get(army_index);
    if (army->vehicle_count == 50)
        return 1;

    uint32_t allocation_failed = 1;
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)lib_malloc(0x160);
    if (obj != NULL) {
        memset(obj, 0, 0x160);
        obj->deployment_state = 0;
        obj->sound_handle = -1;
        Object_SetPackedId(obj, army_index, 2, vehicle_type, (int8_t)army->vehicle_count);
        ((struct Vehicle *)(obj))->InitFromType();
        army->vehicles[(int8_t)army->vehicle_count] = obj;
        army->vehicle_count++;

        obj->sprites = (struct Sprite *)(uintptr_t)lib_malloc(0x1c8);
        if (obj->sprites != NULL) {
            Sprite_CreateObject(0xff, 0xff, &obj->sprites[0], 1);
            obj->sprites[0].time_ms = 5000;
            Sprite_CreateObject(0xff, 0xff, &obj->sprites[1], 1);
            obj->sprites[1].time_ms = 5000;
            if (vehicle_type != 4) {
                Sprite_LinkChild(&obj->sprites[0], &obj->sprites[1]);
                obj->use_second_sprite = 1;
            }
            uint32_t body_remap = ((struct ObjUntyped *)(army_index))->Army_GetSlotRemap();
            Sprite_SetDrawRemap(&obj->sprites[0], body_remap);
            uint32_t turret_remap = ((struct ObjUntyped *)(army_index))->Army_GetSlotRemap();
            Sprite_SetDrawRemap(&obj->sprites[1], turret_remap);
            Sprite_SetLookupId(&obj->sprites[0], (int32_t)(intptr_t)obj);
            allocation_failed = 0;
        }
    }
    return allocation_failed;
}

/* 0x416ea0 */
uint32_t ObjUntyped::Vehicle_Free(void)
{
    int32_t vehicle = (int32_t)this;
    ((struct Vehicle *)(vehicle))->ClearRegisteredFootprint();
    ((struct ObjUntyped *)(vehicle))->Object_FreeName();
    if (((struct Sarge *)vehicle)->owned_allocation != 0) {
        lib_free((void *)((struct Sarge *)vehicle)->owned_allocation);
        ((struct Sarge *)vehicle)->owned_allocation = 0;
    }
    if (((struct Sarge *)vehicle)->cell_node != 0) {
        Armies_NopBracket();
        ((struct ObjUntyped *)((void *)((struct Sarge *)vehicle)->cell_node))->NodeList_UnlinkOwner();
        ((struct Sarge *)vehicle)->cell_node = 0;
        Armies_NopBracket();
    }
    if (((struct Sarge *)vehicle)->sprite != 0) {
        if (((struct Sarge *)vehicle)->sprite + 0xe4 != 0) {
            ((struct ObjUntyped *)((uint32_t)((struct Sarge *)vehicle)->sprite + 0xe4))->Sprite_ReleaseChainHead();
        }
        if (((struct Sarge *)vehicle)->sprite != 0) {
            ((struct ObjUntyped *)((uint32_t)((struct Sarge *)vehicle)->sprite))->Sprite_ReleaseChainHead();
        }
        lib_free((void *)((struct Sarge *)vehicle)->sprite);
        ((struct Sarge *)vehicle)->sprite = 0;
    }
    lib_free((void *)vehicle);
    return 0;
}

/* 0x416f40 */
void Vehicle::Deactivate(void)
{
    struct Vehicle * self = this;
    struct Sprite *sprite = self->sprites;

    self->deployment_state = 0;
    self->hit_points = 0;
    ((struct Vehicle *)(self))->ClearRegisteredFootprint();

    int32_t army_index = OBJID_ARMY_PLUS1((int32_t)self->object_id) - 1;
    struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
    if (obj->vehicle == self) {
        ((struct Sarge *)(obj))->ExitVehicle();
    }

    self->requested_speed = 0;
    sprite->speed = 0;
    if (self->target_node != NULL) {
        Armies_NopBracket();
        ((struct ObjUntyped *)(self->target_node))->NodeList_UnlinkOwner();
        self->target_node = NULL;
        Armies_NopBracket();
    }

    Sprite_DeactivateChain(self->sprites, 1);
    Object_SetPositionAndNotifyScripts((uint32_t)(uintptr_t)self, (uint32_t)(uintptr_t)g_emptyPositionAddress);
    ((struct Vehicle *)(self))->InitFromType();
}

/* 0x416fd0 */
uint32_t AM_FASTCALL Army_ClaimAndDeployVehicle(uint32_t army_index, uint32_t vehicle_type, uint32_t deploy_point, uint32_t deploy_angle)
{
    uint32_t claimed_vehicle;
    claimed_vehicle = Army_ClaimVehicle(army_index, vehicle_type);
    if (claimed_vehicle != 0) {
        return Vehicle_DeployAndNotify(claimed_vehicle, deploy_point, deploy_angle);
    }
    return claimed_vehicle;
}

/* 0x416ff0 */
uint32_t ObjUntyped::Map_GetCellWithRequiredFlag(void)
{
    uint32_t point = (uint32_t)this;
    uint32_t potential_target_cell = ((struct ObjUntyped *)(point))->Map_AcceptCellWithoutVehicle();
    if (potential_target_cell != 0) {
        uint32_t flagged_cell = ((struct ObjUntyped *)(point))->Map_GetCellWithDirectionFlag();
        int32_t flag_mask = -(int32_t)(flagged_cell != 0);
        return (uint32_t)((int32_t)point & flag_mask);
    }
    return 0;
}

/* 0x417010 */
uint32_t AM_FASTCALL Vehicle_Deploy(struct Vehicle *vehicle, int16_t *deploy_point, int16_t deploy_angle)
{
    int32_t type_index = (int32_t)OBJID_SUBTYPE(vehicle->object_id) - 1;
    if (OBJID_ARMY_PLUS1(vehicle->object_id) != 1 && g_game->network_role == 0)
        vehicle->collision_mode = 1;
    ((struct Vehicle *)(vehicle))->InitFromType();

    uint32_t cell_index = (int16_t)(deploy_point[1] >> 4) * (int32_t)g_mapCellWidth + (int16_t)(deploy_point[0] >> 4);
    if (((struct ObjUntyped *)(cell_index))->Map_AcceptCellWithoutVehicle() == 0 || ((struct ObjUntyped *)(cell_index))->Map_GetCellWithDirectionFlag() == 0) {
        int32_t point_y = deploy_point[1];
        int32_t point_x = deploy_point[0];
        Indicator_Nop_log(g_illegalDeploymentFormat, ((struct ArmyItem *)((struct ArmyItem *)vehicle))->Object_FormatDescription(), point_x, point_y);
        cell_index = Map_FindCellInSquareRings((uintptr_t)vehicle, cell_index, 100, &ObjUntyped::Map_GetCellWithRequiredFlag);
        deploy_point[0] = (int16_t)((cell_index % g_mapCellWidth) << 4);
        uint32_t row = (cell_index / g_mapCellWidth) << 4;
        deploy_point[1] = (int16_t)row;
        if (deploy_point[0] == 0)
            return row;
    }

    Object_SetPositionAndNotifyScripts((uintptr_t)vehicle, (uintptr_t)deploy_point);
    vehicle->deployment_state = 1;
    vehicle->direction = deploy_angle;
    vehicle->angle_delta = 0;
    vehicle->deploy_reset_word = 0;
    Sprite_InitSequenceAndPosition(vehicle->sprites, (uint16_t)vehicle->position[0], (uint16_t)vehicle->position[1],
              ((int16_t **)g_vehicleSpriteSequences)[type_index], 0x51, deploy_angle, -128);
    ((struct Sprite *)(vehicle->sprites))->ComputePivotExtents();
    Sprite_ActivateChain(vehicle->sprites, 0);
    if (vehicle->use_second_sprite != 0) {
        vehicle->turret_angle = vehicle->direction;
        Sprite_InitSequenceAndPosition(&vehicle->sprites[1], (uint16_t)vehicle->position[0], (uint16_t)vehicle->position[1],
                  ((int16_t **)g_vehicleSecondSpriteSequences)[type_index], 0x51, vehicle->direction, -128);
        Sprite_ActivateChain(&vehicle->sprites[1], 0);
    }
    vehicle->requested_speed = 0;
    Sprite_SetSpeedMode(vehicle->sprites, -128, 0);
    Sprite_AdvancePosition(vehicle->sprites, 0, 0);
    if (vehicle->position[0] != vehicle->sprites->x ||
        vehicle->position[1] != vehicle->sprites->y)
        Indicator_Nop_log(g_vehicleEdgeDeploymentFormat, ((struct ArmyItem *)((struct ArmyItem *)vehicle))->Object_FormatDescription());
    Vehicle_SetWeaponCount((int32_t)(uintptr_t)vehicle,
              (uint32_t)(int32_t)g_vehicleLoadouts[type_index].weapon_count);
    NodeList_LinkOwner(OBJID_ARMY_PLUS1(vehicle->object_id) - 1, 2, (struct TargetOwner *)vehicle, 0);
    int32_t facing = vehicle->direction;
    int32_t type = (int32_t)OBJID_SUBTYPE(vehicle->object_id) - 1;
    uint32_t position = vehicle->packed_point;
    Vehicle_BuildFootprint(facing, type, position, &vehicle->footprint_mask);
    vehicle->pending_event_id = -2;

    int32_t direction = (((facing + 4) % 256) >> 3) & 0x1f;
    int32_t quarter_x = (position >> 2) & 3;
    int32_t quarter_y = (position >> 18) & 3;
    uint8_t span = g_footprintSpans_typed[((type * 32 + direction) * 4 + quarter_x) * 4 + quarter_y][15];
    uint32_t end = span & 0xf;
    if (span == 0x40)
        return span;
    return (uint32_t)(span >> 4) > end ? end : 0;
}

/* 0x417250 */
void AM_FASTCALL Vehicle_BuildFootprint(int32_t facing_angle, int32_t vehicle_type, uint32_t position, struct FootprintMask *footprint)
{
    int16_t point_x = (int16_t)position, y = (int16_t)(position >> 16);
    int32_t quarter_x = ((int8_t)point_x >> 2) & 3;
    int32_t quarter_y = ((int8_t)y >> 2) & 3;
    int32_t direction_index = (((facing_angle + 4) % 256) >> 3) & 0x1f;
    footprint->origin_x = (int16_t)((point_x >> 4) - 8);
    footprint->origin_y = (int16_t)((y >> 4) - 8);
    memset(footprint->row_bits, 0, sizeof footprint->row_bits);
    const uint8_t *footprint_record = g_footprintSpans_typed[((vehicle_type * 32 + direction_index) * 4 + quarter_x) * 4 + quarter_y];
    for (int32_t r = 0; r < 16; r++) {
        int32_t row_index = footprint_record[r];
        if (row_index == 0x40)
            continue;
        int32_t first_column = row_index >> 4, last = row_index & 0xf;
        if (first_column > last)
            continue;
        uint16_t bits = footprint->row_bits[r];
        for (int32_t c = first_column; c <= last; c++)
            bits |= (uint16_t)(1u << (15 - c));
        footprint->row_bits[r] = bits;
    }
}

/* 0x417330 */
uint32_t AM_FASTCALL ArmyItem_SetDword6cWord70(struct ArmyItem *army_item, uint32_t *src, uint16_t value)
{
    uint32_t loaded = *src;
    army_item->lead_trooper_index = loaded;
    army_item->deployment_state_word = value;
    return loaded;
}

/* 0x417350 */
uint32_t AM_FASTCALL Vehicle_DeployAndNotify(uint32_t vehicle, uint32_t deploy_point, uint32_t deploy_angle)
{
    ((uint32_t (AM_FASTCALL *)(void *, void *, uint32_t))Vehicle_Deploy)(
        (void *)(uintptr_t)vehicle, (void *)(uintptr_t)deploy_point, deploy_angle);
    return ((struct ObjUntyped *)((void *)(uintptr_t)vehicle))->Net_QueueVehicleDeploy();
}

/* 0x417370 */
int32_t AM_FASTCALL Army_ClaimVehicle(uint32_t army_index, int32_t vehicle_type)
{
    struct Army *army = Army_Get(army_index);
    int8_t count = (int8_t)army->vehicle_count;
    if (count <= 0) {
        return 0;
    }
    for (int32_t i = 0; i < count; i++) {
        struct ArmyItem *item = army->vehicle_items[i];
        if (item->trooper_count == 0) {
            int32_t vehicle_id = (int32_t)OBJID_SUBTYPE(item->object_id) - 1;
            if (vehicle_id == vehicle_type) {
                if (item->allocated == 0) {
                    item->allocated = 1;
                    return (int32_t)item;
                }
            }
        }
    }
    return 0;
}

/* 0x4173d0 */
void Vehicle::InitFromType(void)
{
    struct Vehicle * vehicle = this;

    int32_t type_index = (int32_t)(((vehicle->object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK_U) - 1u);
    const struct VehicleTypeRecord *vehicle_type = &g_vehicleTypeRecords[type_index];

    uint16_t val_08 = vehicle_type->hit_points;
    vehicle->max_hit_points = val_08;
    vehicle->hit_points = val_08;
    vehicle->forward_speed_limit = vehicle_type->forward_speed_limit;
    vehicle->reverse_speed_limit = vehicle_type->reverse_speed_limit;
    vehicle->acceleration_divisor = (int32_t)vehicle_type->acceleration_divisor;
    vehicle->reverse_acceleration_divisor = (int32_t)vehicle_type->mode_divisor;
    vehicle->deceleration_divisor = (int32_t)vehicle_type->deceleration_divisor;

    struct Weapon *sub = (struct Weapon *)vehicle->embedded_obj;
    vehicle->weapon = sub;

    int32_t type = vehicle_type->weapon_type;
    int32_t count = (int32_t)vehicle_type->weapon_count;
    if (type != 0) {
        Weapon_Init(sub, type, count);
        Sprite_SetCurrentImage((int32_t)(uintptr_t)vehicle->weapon, (uint32_t)(uintptr_t)vehicle);
    }

    vehicle->collision_damage = vehicle_type->collision_weight;
    vehicle->damage_resistance = vehicle_type->damage_resistance;
    vehicle->type_record = &g_vehicleSpriteTypeRecords[type_index];
    vehicle->driver = NULL;
}

/* 0x4174a0 */
uint32_t AM_FASTCALL Vehicle_IsFootprintClear(void *position, int32_t facing_angle, int32_t vehicle_type)
{
    const struct DeferredAreaDamage *deploy_point = (const struct DeferredAreaDamage *)position;
    int16_t point_x = deploy_point->point[0];
    int16_t point_y = deploy_point->point[1];
    int32_t quarter_x = ((int8_t)point_x >> 2) & 3;
    int32_t quarter_y = ((int8_t)point_y >> 2) & 3;
    int32_t direction_index = (((facing_angle + 4) % 256) >> 3) & 0x1f;
    int16_t cell_x = (int16_t)(point_x >> 4);
    int16_t cell_y = (int16_t)(point_y >> 4);
    int32_t owner = (int32_t)((struct NetConnection *)(g_netConnection))->Net_ReadSlotArmy(0);
    const uint8_t *footprint_record = g_footprintSpans_typed[((vehicle_type * 32 + direction_index) * 4 + quarter_x) * 4 + quarter_y];

    for (int32_t i = 0; i < 16; i++) {
        int32_t row_index = footprint_record[i];
        if (row_index == 0x40)
            continue;
        int32_t first_column = row_index >> 4, last = row_index & 0xf;
        if (first_column > last)
            continue;
        for (int32_t j = first_column; j <= last; j++) {
            if (Map_IsCellClear(j + cell_x - 8, i + cell_y - 8, (uint32_t)vehicle_type) == 0)
                return 0;
            int32_t offset = (int32_t)((uint32_t)(j + cell_y - 8) << (g_mapCellWidthShift & 0x1f)) + j + cell_x - 8;
            int32_t side = (g_cellTerrainBytes[offset] & 7) - 1;
            if (side != owner && side != g_sharedTerrainSide)
                return 0;
        }
    }
    return 1;
}

/* 0x4175f0 */
uint32_t AM_FASTCALL Vehicle_HasArmyEntryInFootprint(void *deploy_point, int32_t facing_angle, uint32_t vehicle_type)
{
    struct DeferredAreaDamage *point = (struct DeferredAreaDamage *)deploy_point;

    int32_t cell_origin_x = (int32_t)point->point[0] >> 4;
    int32_t cell_origin_y = (int32_t)point->point[1] >> 4;

    int32_t quarter_x = ((int8_t)point->point[0] >> 2) & 3;
    int32_t quarter_y = ((int8_t)point->point[1] >> 2) & 3;

    int32_t v = facing_angle + 4;
    int32_t sgn = v >> 31;
    int32_t t8 = ((((v ^ sgn) - sgn) & 0xff) ^ sgn) - sgn;
    int32_t t = (t8 >> 3) & 0x1f;

    uint32_t ebp = (vehicle_type << 5) + (uint32_t)t;
    uint32_t row = ((ebp * 4) + (uint32_t)quarter_x) * 4 + (uint32_t)quarter_y;
    const uint8_t *cells = g_footprintSpans_typed[row];

    for (int32_t r = 0; r < 16; r++) {
        uint8_t span = cells[r];
        if (span == 0x40)
            continue;
        int32_t first = span >> 4;
        int32_t last = span & 0xf;
        if (first > last)
            continue;

        int32_t cell_y = cell_origin_y + r - 8;
        int32_t cell_x = cell_origin_x + first;
        for (int32_t c = first; c <= last; c++, cell_x++) {
            if (Armies_FindTrooperAtCell(cell_x - 8, cell_y) != 0)
                return 1;
            if (Army_FindSargeAtCell(cell_x - 8, cell_y) != 0)
                return 1;
        }
    }
    return 0;
}

/* 0x4176f0 */
void Vehicle::UpdateMovement(void)
{
    struct Vehicle * vehicle = this;

    union {
        uint32_t packed;
        int16_t point_coords[2];
    } destination, proposed;
    struct Sprite *sprite;
    int32_t speed, magnitude = 0;
    int16_t turn = ((volatile struct Vehicle *)vehicle)->angle_delta;
    int override = 0;

    if (vehicle->deployment_state != 1 && vehicle->deployment_state != 2)
        return;

    sprite = vehicle->sprites;
    destination.packed = ((struct ObjUntyped *)(turn + sprite->direction_index))->Math_WrapAngle();

    if (vehicle->signed_coords[0] != 0) {
        int32_t cell, terrain;

        vehicle->turret_angle = vehicle->secondary_sprite_angle;
        Sprite_QueueTargetAngle(&sprite[1], vehicle->turret_angle);
        speed = vehicle->override_speed;
        magnitude = speed < 0 ? -speed : speed;
        vehicle->current_speed = (int16_t)speed;

        cell = (vehicle->signed_coords[1] >> 4) * g_mapCellWidth
             + (vehicle->signed_coords[0] >> 4);
        if (Map_ApproximateCellDistance(vehicle->cell_index, cell) < 2) {
            destination.packed = vehicle->override_point;
            vehicle->signed_coords[0] = 0;
        } else {
            terrain = Map_ApproximateCellDistance(vehicle->cell_index, cell);
            uint32_t elapsed_time = g_game->simulation_time_ms;
            if (terrain < 4 || elapsed_time > vehicle->next_override_time) {
                long double distance = terrain < 4 ? g_lowTerrainDistanceScale : g_highTerrainDistanceScale;
                vehicle->next_override_time = elapsed_time + 30;
                int16_t angle = (int16_t)Math_GetPointAngle(vehicle->position,
                                                  vehicle->signed_coords);
                destination.point_coords[0] = (int16_t)(int64_t)(vehicle->position[0]
                    - (long double)g_directionX[angle] * distance);
                destination.point_coords[1] = (int16_t)(int64_t)(vehicle->position[1]
                    - (long double)g_directionY[angle] * distance);
            } else {
                destination.packed = vehicle->packed_point;
            }
        }
        Sprite_QueueTargetAngle(sprite, vehicle->sprite_angle);
        override = 1;
    } else if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(vehicle->object_id) - 1))->Army_IsLocallyControlled() == 0) {
        speed = vehicle->current_speed;
        magnitude = speed < 0 ? -speed : speed;
        destination.packed = g_emptyPosition;
        int32_t limit = speed < 0 ? vehicle->reverse_speed_limit : vehicle->forward_speed_limit;
        uint32_t angle = (uint16_t)vehicle->sprite_angle;
        if (speed < 0)
            angle |= 0xffff0000u;
        proposed.packed = Sprite_ProjectPosition(sprite, angle, limit);
        if (Rect_ContainsPoint(g_movementBoundsAddress, proposed.point_coords) == 0) {
            speed = 0;
            vehicle->requested_speed = 0;
        }
    } else {
        int linked = vehicle->driver != NULL;
        int32_t limit;
        int32_t collision = 0, overlap = 0;
        struct FootprintMask proposed_mask, difference_mask;

        vehicle->previous_speed = vehicle->current_speed;
        if (linked || vehicle->collision_mode != 0) {
            speed = vehicle->requested_speed;
            magnitude = 0;
            if (speed != 0) {
                int32_t minimum = vehicle->collision_mode != 0 ? 10 : 30;
                magnitude = speed < 0 ? -speed : speed;
                if (magnitude > 800)
                    magnitude = 800;
                if (magnitude < minimum)
                    magnitude = minimum;
                if (speed < 0) {
                    speed = -magnitude;
                    turn = (int16_t)-turn;
                } else {
                    speed = magnitude;
                }
            }
            uint32_t type = (vehicle->object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK;
            if (linked && (type == 2 || type == 5)) {
                turn = (int16_t)((2 * turn * magnitude) / vehicle->forward_speed_limit);
                if (turn < -8)
                    turn = -8;
                if (turn > 8)
                    turn = 8;
            }
        } else {
            speed = vehicle->current_speed;
            if (speed > 0)
                speed -= 2;
            else if (speed < 0)
                speed += 2;
            vehicle->current_speed = (int16_t)speed;
        }

        limit = speed < 0 ? vehicle->reverse_speed_limit : vehicle->forward_speed_limit;
        if (linked) {
            proposed.packed = Sprite_ProjectPosition(sprite, destination.packed, limit);
            if (Rect_ContainsPoint(g_movementBoundsAddress, proposed.point_coords) == 0) {
                speed = 0;
                vehicle->requested_speed = 0;
            }
        }

        if (speed != 0 || turn != 0) {
            proposed.packed = Sprite_ProjectPosition(sprite, destination.packed, speed);
            Sprite_ProjectPosition(sprite, destination.packed, limit);
            Vehicle_BuildFootprint(destination.packed, (int32_t)OBJID_SUBTYPE(vehicle->object_id) - 1,
                      proposed.packed, &proposed_mask);
            FootprintMask_SubtractOverlap(&vehicle->footprint_mask, &proposed_mask, &difference_mask);
            collision = Vehicle_CollectFootprintHits(vehicle, &difference_mask, &overlap);

            if (vehicle->collision_mode != 0) {
                if (collision > 0 || Sprite_IsPositionOutOfBounds(sprite, proposed.point_coords[0], proposed.point_coords[1]) == 0 ||
                    g_terrainBlockCells[(proposed.point_coords[1] >> 4) * g_mapCellWidth +
                                  (proposed.point_coords[0] >> 4)] >= 15) {
                    vehicle->requested_speed = 0;
                    speed = 0;
                    turn = 0;
                }
            } else {
                int32_t count, blocked;
                Map_CountFootprintAndBlockedCells(OBJID_SUBTYPE(vehicle->object_id) - 1, &proposed_mask,
                          &count, &blocked);

                int32_t next_collision = (int32_t)((uint32_t)collision + 1);
                if (blocked > next_collision)
                    collision = next_collision;
                if ((collision <= 1 && blocked < 4) || vehicle->saved_collision_count > blocked ||
                    g_movementOverride != 0) {
                    if (overlap != 0)
                        vehicle->collision_count = 0;
                    vehicle->saved_collision_count = (int16_t)blocked;
                } else {
                    int32_t ticks = (int32_t)++vehicle->collision_count;
                    if (ticks >= 20) {
                        if (collision <= ticks / 20 && blocked <= 4)
                            vehicle->collision_count = 0;
                        vehicle->saved_collision_count = (int16_t)blocked;
                    }
                    if (vehicle->collision_count != 0) {
                        int32_t current = vehicle->sprites->speed;
                        int32_t threshold = current < 0 ? -vehicle->reverse_speed_limit : vehicle->forward_speed_limit;
                        if ((current < 0 ? -current : current) >= threshold) {
                            Audio_PlaySfxAtObject(0x3fc, (int32_t)(uintptr_t)vehicle);
                            Viewport_AddShakeByDistance(proposed.point_coords, 3);
                        }
                        vehicle->requested_speed = 0;
                        speed = 0;
                        turn = 0;
                    }
                }
            }
        }

        if (turn != 0) {
            int32_t angle = ((struct ObjUntyped *)(sprite->direction_index + turn))->Math_WrapAngle();
            Sprite_QueueTargetAngle(sprite, angle);
            Vehicle_AddTurretAngle(vehicle, turn);
        }
        vehicle->angle_delta = 0;
        vehicle->current_speed = (int16_t)speed;
        destination.packed = g_emptyPosition;
    }

    Sprite_SetSpeedMode(sprite, -128, speed);
    if (vehicle->hit_points != 0) {
        int32_t sequence = 81;
        if (speed != 0)
            sequence = magnitude >= 150 ? 83 : 80;
        Sprite_SetNextSequence(sprite, sequence);
    }
    ((struct Sprite *)(sprite))->AdvanceChainFrames();

    if (destination.point_coords[0] == 0) {
        Sprite_AdvancePosition(sprite, 1, 0);
    } else {
        sprite->packed_point = destination.packed;
        ((struct Sprite *)(sprite))->UpdateChainFromRoot();
    }

    vehicle->direction = sprite->direction_index;
    if (override || speed != 0 || turn != 0) {
        ((struct Vehicle *)(vehicle))->ClearRegisteredFootprint();
    } else if (vehicle->deployment_state == 1 && (int16_t)vehicle->footprint_state < 2) {
        if (++vehicle->footprint_state == 2)
            ((struct Vehicle *)(vehicle))->AddFootprint();
    }

    Vehicle_BuildFootprint(vehicle->direction, (int32_t)OBJID_SUBTYPE(vehicle->object_id) - 1,
              vehicle->packed_point, &vehicle->footprint_mask);
    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(vehicle->object_id) - 1))->Army_IsLocallyControlled() != 0)
        ((struct ObjUntyped *)(vehicle))->Net_QueueVehicleUpdate();

    vehicle->previous_turret_angle = vehicle->turret_angle;
    ((struct Weapon *)(vehicle->weapon))->AdvanceReload();
    if (Object_IsVisibleToArmy(0, vehicle) != 0)
        vehicle->visibility_flags &= (uint8_t)~4u;
    else
        vehicle->visibility_flags |= 4;

    sprite->flags &= ~0x40000000u;
    sprite[1].flags &= ~0x40000000u;
    if (vehicle->visibility_flags & 4) {
        sprite->flags |= 0x40000000u;
        sprite[1].flags |= 0x40000000u;
    }
    Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)vehicle, (uint32_t)(uintptr_t)&sprite->packed_point);
    vehicle->steering_timer_ms += g_game->frame_delta_ms;
    vehicle->turret_timer_ms += g_game->frame_delta_ms;
}

/* 0x417eb0 */
void AM_FASTCALL Vehicle_AddTurretAngle(struct Vehicle *vehicle, int32_t angle_delta)
{
    int16_t old_angle;
    struct Sprite *sprites;
    int16_t new_angle;

    old_angle = vehicle->turret_angle;
    sprites = vehicle->sprites;
    new_angle = (int16_t)((struct ObjUntyped *)((int32_t)((uint32_t)angle_delta + (uint32_t)(int32_t)old_angle)))->Math_WrapAngle();
    vehicle->turret_angle = new_angle;
    Sprite_QueueTargetAngle(&sprites[1], (int32_t)new_angle);
}

/* 0x417ef0 */
int32_t AM_FASTCALL Vehicle_CollectFootprintHits(struct Vehicle *vehicle, struct FootprintMask *footprint, int32_t *cell_count_out)
{
    uint32_t vehicle_id = vehicle->object_id;
    int32_t c4 = vehicle->collision_weight;
    int32_t hit_weight = 0;
    int32_t flagged_cells = 0;
    uint32_t own_terrain_height = ((struct ObjectHeader *)((struct ObjectHeader *)vehicle))->Object_GetTerrainHeight();
    int32_t speed;
    int32_t speed_limit;
    float speed_ratio;
    int32_t row, col, bit;
    union {
        int16_t xy[2];
        uint32_t packed_point;
    } point;

    *cell_count_out = 0;
    if (OBJID_SUBTYPE(vehicle->object_id) == 3) {
        int16_t s = vehicle->current_speed;
        if (s >= 0) {
            int32_t half = vehicle->forward_speed_limit >> 1;
            speed = half > s ? half : s;
        } else {
            int32_t a = -((int32_t)vehicle->reverse_speed_limit / 2);
            int32_t b = -(int32_t)s;
            speed = a > b ? a : b;
        }
    } else {
        speed = vehicle->current_speed < 0 ? -(int32_t)vehicle->current_speed : vehicle->current_speed;
    }
    speed_limit = vehicle->forward_speed_limit;
    speed_ratio = (float)((double)speed / speed_limit);

    for (row = 0; row < 16; row++) {
        for (bit = 15, col = 0; bit >= 0; bit--, col++) {
            int32_t cell_x = footprint->origin_x + col;
            int32_t cell_y = row + footprint->origin_y;
            int32_t cell, count;
            const uint8_t *cell_flags;
            struct GridObject *o;
            if (cell_x < (int32_t)g_hitBoundsLeft || cell_y < (int32_t)g_hitBoundsTop
                || cell_x > (int32_t)g_hitBoundsRight || cell_y > (int32_t)g_hitBoundsBottom)
                continue;
            if (((uint32_t)footprint->row_bits[row] & (1u << bit)) == 0)
                continue;
            cell = (int32_t)((uint32_t)g_mapCellWidth * (uint32_t)cell_y + (uint32_t)cell_x);
            ++*cell_count_out;
            point.xy[0] = (int16_t)(((uint16_t)(footprint->origin_x + col) << 4) + 8);
            point.xy[1] = (int16_t)(((uint16_t)(footprint->origin_y + row) << 4) + 8);
            count = 0;
            for (o = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)(point.xy))->Grid_CollectPointHits(); o != NULL; o = o->next_hit) {
                uint32_t oid = o->first_hit.object_id;
                int hit = 0;
                switch (OBJID_TYPE(oid)) {
                case OBJ_TYPE_VEHICLE:
                    if (oid != vehicle_id) {
                        int32_t other = ((struct Vehicle *)o)->damage_reduction;
                        count += 3;
                        if (other - vehicle->damage_reduction <= 10) {
                            int32_t d = c4 - other;
                            if (d < 0)
                                d = 0;
                            Object_DispatchDamageByType(&o->first_hit, speed_limit != 0 ? (int32_t)(int64_t)((double)d * speed_ratio) : 0, 0,
                                      &point.packed_point, vehicle_id);
                            count += 2;
                        } else if (speed_ratio > g_halfSpeedRatio) {
                            Object_DispatchDamageByType((struct ObjectHeader *)vehicle, 1, 0, &point.packed_point, oid);
                        }
                    }
                    break;
                case OBJ_TYPE_TROOPER:
                case OBJ_TYPE_SARGE: {
                    uint32_t d = own_terrain_height - ((struct ObjectHeader *)(&o->first_hit))->Object_GetTerrainHeight();
                    if ((int32_t)((int32_t)d < 0 ? 0u - d : d) <= 4)
                        hit = 1;
                    break;
                }
                case 7:
                case 8:
                case 9: {
                    uint32_t sub = (oid >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK;
                    if (o->height_gate_signed > 0 && vehicle->collision_mode == 0)
                        count++;
                    if (sub == 2 || sub == 6 || sub == 10)
                        hit = 1;
                    break;
                }
                case 10:
                    count++;
                    hit = 1;
                    break;
                default:
                    break;
                }
                if (hit)
                    Object_DispatchDamageByType(&o->first_hit, speed_limit != 0 ? (int32_t)(int64_t)((double)c4 * speed_ratio) : 0, 0,
                              &point.packed_point, vehicle_id);
            }
            cell_flags = (const uint8_t *)(uintptr_t)g_mapCellFlags;
            if (count == 0 && g_terrainBlockCells[cell] >= 15
                && (cell_flags[cell] & 0x40) != 0
                && vehicle->collision_mode == 0)
                count = 1;
            if ((cell_flags[cell] & 1) != 0 && vehicle->collision_mode == 0)
                flagged_cells++;
            hit_weight += count;
        }
    }
    if (flagged_cells != 0)
        flagged_cells = 1;
    return hit_weight - flagged_cells;
}

/* 0x418280 */
uint32_t AM_FASTCALL ArmyItem_AdvancePositionAndAnimation(struct ArmyItem *army_item, uint16_t point_x, uint16_t point_y)
{
    uint32_t packed_point;
    struct Sprite *sprite;

    packed_point = (uint32_t)point_x | ((uint32_t)point_y << 16);
    sprite = army_item->sprite;
    Object_SetPositionAndNotifyScripts((uint32_t)army_item, (uint32_t)&packed_point);
    ((struct Sprite *)(sprite))->AdvanceChainFrames();
    Sprite_AdvancePosition(sprite, 0, 0);
    sprite->x = army_item->position_x;
    sprite->y = army_item->position_y;
    return ((struct Sprite *)((int32_t)(uintptr_t)sprite))->PositionChildren();
}

/* 0x4182e0 */
uint32_t Vehicle::ApplyDrivingInput(void)
{
    struct Vehicle * vehicle = this;

    if (vehicle->hit_points == 0) {
        return 0;
    }

    if (vehicle->order_target != 0) {
        return 0;
    }

    int32_t target_speed;
    if (g_controlInputBits & 0x2) {
        target_speed = 0x3e8;
    } else if (g_controlInputBits & 0x4) {
        target_speed = -1000;
    } else {
        target_speed = 0;
    }

    Vehicle_RampRequestedSpeed(vehicle, target_speed);

    if ((g_controlInputBits & 0x200) == 0) {
        if (g_controlInputBits & 0x10) {
            Vehicle_AdjustAngleDelta((int32_t)(uintptr_t)vehicle, 1);
        } else if (g_controlInputBits & 0x20) {
            Vehicle_AdjustAngleDelta((int32_t)(uintptr_t)vehicle, 2);
        }
    }

    if (g_controlInputBits & 1) {
        if (((struct Weapon *)(vehicle->weapon))->Value_IsNotOneOf_1_3_7_8_10() != 0) {
            g_fireLatch = 1;
        } else {
            ((struct Vehicle *)(vehicle))->FireWeapon();
        }
    } else if (g_fireLatch != 0) {
        g_fireLatch = 0;
        ((struct Vehicle *)(vehicle))->FireWeapon();
    }

    if ((g_controlInputBits & 0x40) || g_mouseDeltaX > 0 || g_mouseDeltaY > 0) {
        return Vehicle_TurnTurret(vehicle, 5, vehicle->direction);
    }

    if ((g_controlInputBits & 0x80) || g_mouseDeltaX < 0 || g_mouseDeltaY < 0) {
        return Vehicle_TurnTurret(vehicle, 6, vehicle->direction);
    }

    g_turretTurnElapsedMs = 0;
    return 0;
}

/* 0x4183e0 */
uint32_t AM_FASTCALL Sprite_SetSequenceFrame(struct Sprite *sprite, int32_t frame_index)
{
    uint32_t linked_sprite = *(uint32_t *)&sprite->direction_slot;
    return Sprite_SetTargetAngleAndGetSlot((struct Sprite *)(int32_t)linked_sprite, frame_index);
}

/* 0x4183f0 */
int32_t Sarge::Object_GetHealthPercent(void)
{
    struct Sarge * object = this;
    int32_t health_percent = 0;
    int16_t current_health = (int16_t)object->max_hit_points;

    if (current_health != 0) {
        int16_t max_health = (int16_t)object->hit_points;
        health_percent = ((int32_t)current_health - (int32_t)max_health) * 100 / current_health;
    }

    return 100 - health_percent;
}
