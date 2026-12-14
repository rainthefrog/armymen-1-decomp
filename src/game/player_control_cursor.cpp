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
#include "army.h"

/* 0x43e5f0 */
uint32_t AM_FASTCALL Point_OffsetByHeadingScaled(int32_t heading, int32_t step_distance, uint32_t packed_point)
{
    double scaled_distance;
    volatile uint16_t offset_x;
    volatile uint16_t offset_y;
    uint16_t projected_x;
    uint16_t projected_y;

    scaled_distance = (double)step_distance;
    offset_x = (uint16_t)(int64_t)(g_directionX[heading] * scaled_distance);
    offset_y = (uint16_t)(int64_t)(g_directionY[heading] * scaled_distance);
    projected_x = (uint16_t)((packed_point & 0xffffU) + offset_x);
    projected_y = (uint16_t)((packed_point >> 16) + offset_y);

    return ((uint32_t)projected_y << 16) | (uint32_t)projected_x;
}

/* 0x43e630 */
uint32_t Range_InitSweep(void)
{
    g_sweepSelector = 2;
    g_sweepStartMs = 0;
    g_sweepWeaponType = 0;
    return 0;
}

/* 0x43e650 */
uint32_t Range_ClearSweepStart(void)
{
    g_sweepStartMs = 0;
    return 0;
}

/* 0x43e660 */
uint32_t ObjUntyped::Range_BeginSweep(void)
{
    int32_t sweep_selector = (int32_t)this;

    if (sweep_selector < 2) {
        g_sweepSelector = (uint32_t)sweep_selector;
        g_sweepPercent = 0;
        g_sweepStartMs = g_game->simulation_time_ms - 0x1f4U;
    }

    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    int32_t weapon_type = *(int32_t *)obj->current_weapon;
    uint32_t type_difference = (uint32_t)weapon_type - 2U;

    if (type_difference != 0) {
        g_sweepWeaponType = 0;
        type_difference -= 3U;
        if (type_difference != 0)
            return type_difference;
    }

    g_sweepWeaponType = (uint32_t)weapon_type;
    return type_difference;
}

/* 0x43e6c0 */
uint32_t Range_ResetSweep(void)
{
    g_sweepStartMs = 0;
    g_sweepWeaponType = 0;
    g_sweepPercent = 0;
    g_sweepHoldMs = 0;
    return 0;
}

/* 0x43e6e0 */
uint32_t Range_GetSweepPercent(void)
{
    uint32_t sweep_start;
    uint32_t sweep_phase;
    int32_t sweep_percent;

    sweep_start = g_sweepStartMs;
    if (sweep_start == 0)
        return g_sweepPercent;

    sweep_phase = ((uint32_t)g_game->simulation_time_ms - sweep_start) % 2000u;
    if ((int32_t)sweep_phase < 1000)
        sweep_percent = ((int32_t)sweep_phase * 100) / 1000;
    else
        sweep_percent = ((2000 - (int32_t)sweep_phase) * 100) / 1000;

    g_sweepPercent = (uint32_t)sweep_percent;
    return (uint32_t)sweep_percent;
}

/* 0x43e760 */
uint32_t Range_StopSweep(void)
{
    uint32_t sweep_percent;

    sweep_percent = Range_GetSweepPercent();
    g_sweepHoldMs = 0x7d0;
    g_sweepStartMs = 0x0;
    return sweep_percent;
}

/* 0x43e780 */
uint32_t Range_GetActiveSweepPercent(void)
{
    if (g_sweepStartMs != 0) {
        return Range_GetSweepPercent();
    }
    return 0;
}

/* 0x43e790 */
uint32_t ObjUntyped::Cursor_GetUnitImageOffset(void)
{
    void * unit = (void *)this;
    if (unit == NULL) {
        return 0;
    }
    uint32_t object_id = *(uint32_t *)unit;
    uint32_t object_type = (object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    if (object_type != OBJ_TYPE_UNIT && object_type != OBJ_TYPE_VEHICLE) {
        return 0;
    }
    uint32_t object_subtype = (object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK;
    if (object_type == OBJ_TYPE_VEHICLE) {
        switch (object_subtype) {
        case 2:
            return 6;
        case 3:
            return 8;
        case 4:
            return 7;
        case 5:
            return 9;
        default:
            return 0;
        }
    }
    switch (object_subtype) {
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 6:
        return 5;
    default:
        return 1;
    }
}

/* 0x43e840 */
int32_t ObjUntyped::Army_CollectSlotUnits(void)
{
    int32_t unit_slots = (int32_t)this;
    int32_t group_index;
    int32_t item_ids[256];

    group_index = 0;
    int32_t record_count;
    record_count = 0;

    do {
        int32_t id_count;
        id_count = Army_CollectReserveItemIds(0, group_index, item_ids);
        if (id_count <= 0) {
            goto	skip_first_loop;
        }
        int32_t ids_left;
        ids_left = id_count;
        int32_t slot_pointer;
        slot_pointer = unit_slots + record_count * 4;
        int32_t * id_pointer;
        id_pointer = (int32_t *)item_ids;

        do {
            struct Sarge * eax2;
            eax2 = (struct Sarge *)((struct ObjUntyped *)((uint32_t)*id_pointer))->Army_FindItemById();
            if (eax2 != 0 && eax2->action != 0) {
                *(int32_t *)slot_pointer = (int32_t)eax2;
                record_count++;
                slot_pointer += 4;
            }
            id_pointer++;
            ids_left--;
        } while (ids_left != 0);

    skip_first_loop:
        group_index++;
    } while (group_index < 8);

    group_index = 1;
    int32_t unit_count;
    unit_count = record_count;

    do {
        int32_t id_count;
        id_count = Army_CollectItemsByType(0, group_index, item_ids);
        if (id_count <= 0) {
            goto	skip_second_loop;
        }
        int32_t ids_left;
        ids_left = id_count;
        int32_t slot_pointer;
        slot_pointer = unit_slots + unit_count * 4;
        int32_t * id_pointer;
        id_pointer = (int32_t *)item_ids;

        unit_count += id_count;

        do {
            struct Sarge * eax2;
            eax2 = (struct Sarge *)((struct ObjUntyped *)((uint32_t)*id_pointer))->Army_GetItemById();
            *(int32_t *)slot_pointer = (int32_t)eax2;
            slot_pointer += 4;
            id_pointer++;
            ids_left--;
        } while (ids_left != 0);

    skip_second_loop:
        group_index++;
    } while (group_index <= 4);

    return unit_count;
}

/* 0x43e900 */
uint32_t AM_FASTCALL Deployment_CanPlaceUnit(struct ObjectHeader *unit, void *target_position)
{
    int32_t cell_x;
    int32_t cell_y;
    int32_t cell_index;
    uint32_t unit_id;
    uint32_t unit_type;

    struct DeferredAreaDamage *point = (struct DeferredAreaDamage *)target_position;

    cell_x = (int32_t)point->point[0] >> 4;
    cell_y = (int32_t)point->point[1] >> 4;

    if (cell_x < 0x12)
        return 0;
    if (cell_x >= (int32_t)((uint16_t)g_mapCellWidth - 0x12))
        return 0;
    if (cell_y < 0x12)
        return 0;
    if (cell_y >= (int32_t)((uint16_t)g_mapCellHeight - 0x12))
        return 0;

    unit_id = unit->object_id;
    unit_type = (unit_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;

    if (unit_type == 2) {
        cell_index = cell_y * (int32_t)(uint16_t)g_mapCellWidth + cell_x;
        if (((struct ObjUntyped *)(cell_index))->Map_IsCellBlocked() != 0)
            return 0;

        {
            uint32_t cell_row_offset = (uint32_t)cell_y << (g_mapCellWidthShift & 0x1f);
            uint8_t map_value = *((uint8_t *)g_cellTerrainBytes + cell_row_offset +
                                  (uint32_t)cell_x);
            int32_t cell_owner = (int32_t)(map_value & 7) - 1;
            uint32_t player_index = ((struct NetConnection *)(g_netConnection))->Net_ReadSlotArmy(0);

            if ((uint32_t)cell_owner != player_index && cell_owner != g_sharedTerrainSide)
                return 0;
        }
        return 1;
    }

    if (unit_type != 3)
        return 1;

    {
        int32_t footprint_index = (int32_t)OBJID_SUBTYPE(unit_id) - 1;

        if (Vehicle_IsFootprintClear(target_position, 0x21, footprint_index) == 0)
            return 0;

        return Vehicle_HasArmyEntryInFootprint(target_position, 0x21, footprint_index) > 0 ? 0 : 1;
    }
}

/* 0x43ea30 */
uint32_t AM_FASTCALL Deployment_PlaceUnitAndSend(void *unit, uint32_t target_position)
{
    void *deploy_unit = unit;
    uint32_t deploy_position = target_position;
    uint32_t deployment_branch = Deployment_CanPlaceUnit((struct ObjectHeader *)(deploy_unit), (void *)deploy_position);
    if (deployment_branch == 0) {
        return 0xffffffff;
    }
    deployment_branch = *(uint32_t *)deploy_unit;
    deployment_branch = deployment_branch >> OBJID_TYPE_SHIFT;
    deployment_branch = deployment_branch & OBJID_TYPE_MASK;
    deployment_branch = deployment_branch - 1;
    deployment_branch = deployment_branch - 1;
    if (deployment_branch == 0) {
        ArmyItem_DeployAndNotify((struct ArmyItem *)(deploy_unit), (unsigned int *)((void *)deploy_position), 0, 2);
        return 1;
    }
    deployment_branch = deployment_branch - 1;
    if (deployment_branch == 0) {
        Vehicle_DeployAndNotify(deploy_position, (unsigned int)(deploy_unit), 0x21);
        return 1;
    }
    return 0xffffffff;
}

/* 0x43ea90 */
uint32_t Viewport_RequestRecenter(void)
{
    g_recenterViewport = 0x1;
    return 0;
}

/* 0x43eaa0 */
void Cursor_LoadImages(void)
{
    int i, j;

    if (g_cursorImagesLoaded != 0)
        return;

    memset(g_cursorImages, 0, 0x26 * sizeof(uint32_t));

    if (g_useImageCache != 0) {
        for (i = 0; i < 11; i++) {
            char key_digits[4];

        lib_crt_strncpy(key_digits, (char *)&g_cursorBitmapNames[i][5], 3);
            key_digits[3] = '\0';
            g_cursorImages[i] = (unsigned int)(ObjectArchive_AcquireImage(200, lib_atoi((uint32_t)key_digits), 1));
        }
        if (g_game->network_role != 0) {
            {
                uint32_t *first_image_slot = &g_deploymentCursorImageSlots[0][0];
                uint32_t *image_slots_end = &g_deploymentCursorImageSlots[1][0];
                int image_key = 1;

                for (; first_image_slot < image_slots_end; first_image_slot++, image_key++) {
                    uint32_t *image_slot = first_image_slot;

                    for (j = 1; j <= 3; j++) {
                        int16_t player_color = (int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping();

                        *image_slot = (unsigned int)(ObjectArchive_AcquireImage(player_color + 201, image_key, j));
                        image_slot += 9;
                    }
                }
            }
        }
    } else {
        const char *color_directories[4];

        color_directories[0] = g_greenDirectory;
        color_directories[1] = (const char *)g_tanDirectory;
        color_directories[2] = g_blueDirectory;
        color_directories[3] = g_greyDirectory;

        ((struct ObjUntyped *)((int32_t)g_cursorDirectory))->DriveManager_ChdirDotThenPath();
        for (i = 0; i < 10; i++) {
            struct Image *image = (struct Image *)lib_malloc(sizeof(struct Image));

            g_cursorImages[i] = (uint32_t)image;
      Image_LoadBitmap(image, g_cursorBitmapNames[i], 0);
        }
        if (g_game->network_role != 0) {
            char color_path[80];

            lib_sprintf(color_path, g_directoryJoinFormat, g_cursorDirectory, color_directories[(int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping()]);
            ((struct ObjUntyped *)((int32_t)color_path))->DriveManager_ChdirDotThenPath();
      {
        uint32_t *image_slot = &g_deploymentCursorImageSlots[0][0];

        for (i = 0; i < 27; i++, image_slot++) {
          struct Image *image = (struct Image *)lib_malloc(sizeof(struct Image));

          *image_slot = (uint32_t)image;
          Image_LoadBitmap(image, g_deploymentCursorBitmapNames[i], 0);
        }
            }
        }
    }

    g_selectedCursorImage = g_cursorImages[0];
    g_cursorImagesLoaded = 1;
}

/* 0x43ec40 */
uint32_t Cursor_ReleaseImages(void)
{
    uint32_t *image_slot;

    if (g_cursorImagesLoaded != 0) {
        image_slot = g_cursorImages;
        do {
            if (*image_slot != 0) {
                struct Image *object =
                    (struct Image *)(uintptr_t)*image_slot;
                if (g_useImageCache == 0) {
                    if (object->source_surface != NULL)
                        ((struct Image *)(object))->Release();
                    lib_free(object);
                } else {
                    ((struct Image *)((int32_t)(uintptr_t)object))->ObjectArchive_ReleaseImage();
                }
                *image_slot = 0;
            }
            ++image_slot;
        } while (image_slot < (uint32_t *)g_cursorImagesEnd);
        g_cursorImagesLoaded = 0;
    }
    return 0;
}

/* 0x43eca0 */
uint32_t Cursor_Show(void)
{
    g_cursorVisible = 1;
    return 0;
}

/* 0x43ecb0 */
uint32_t Cursor_Hide(void)
{
    g_cursorVisible = 0;
    return 0;
}

/* 0x43ecc0 */
uint32_t AM_FASTCALL Image_RemapClippedCentered(const uint16_t *source_image, uint32_t color_map, int32_t center_x, int32_t center_y)
{
    uint32_t remap_status = 0;
    RECT screen_rect = { 0, 0, 0x27f, 0x1df };
    RECT image_bounds;
    RECT clipped_rect;

    if (source_image != NULL) {
        int32_t image_width = (int32_t)source_image[0];
        int32_t image_height = (int32_t)source_image[1];

        image_bounds.left = center_x - (image_width >> 1);
        image_bounds.top = center_y - (image_height >> 1);
        image_bounds.right = image_bounds.left + image_width;
        image_bounds.bottom = image_bounds.top + image_height;

        remap_status = Rect_Intersect(&screen_rect, &image_bounds, &clipped_rect);
        if (remap_status != 0) {
            uint32_t screen_x = (uint32_t)clipped_rect.left;
            uint32_t screen_y = (uint32_t)clipped_rect.top;
            int32_t visible_width = clipped_rect.right - clipped_rect.left;
            int32_t visible_height = clipped_rect.bottom - clipped_rect.top;

            clipped_rect.right = clipped_rect.left - image_bounds.left + visible_width;
            clipped_rect.left -= image_bounds.left;
            clipped_rect.bottom = clipped_rect.top - image_bounds.top + visible_height;
            clipped_rect.top -= image_bounds.top;

            remap_status = Surface_RemapBackMask(screen_x, screen_y, (const uint8_t *)source_image,
                               (struct Sprite *)&clipped_rect, color_map);
        }
    }

    return remap_status;
}

/* 0x43ed90 */
uint32_t Cursor_Draw(void)
{

    if (g_cursorImagesLoaded == 0) {
        goto	end;
    }

    if (g_cursorVisible == 0) {
        goto	end;
    }

    if (g_sargeControlMode == 2) {
        uint16_t target_position[2];
        target_position[1] = (uint16_t)g_cursorY;
        target_position[0] = (uint16_t)g_cursorX;
        ((struct Point16 *)(target_position))->Point_AddViewportOrigin();

        int32_t next_image_index;
        next_image_index = 0;
        int change_image;
        change_image = 0;
        int32_t current_image_index;
        current_image_index = (int32_t)g_cursorImageIndex;
        if ((int32_t)g_cursorY > 0x17c) {
            if (current_image_index < 0xb || current_image_index > 0x13) {
                next_image_index = (int32_t)g_deploymentCursorOffset + 0xb;
                change_image = 1;
            }
        } else {
            uint32_t can_place_unit;
            can_place_unit = Deployment_CanPlaceUnit((struct ObjectHeader *)(uintptr_t)g_pendingUnit, target_position);
            if (can_place_unit != 0) {
                if (current_image_index < 0x1d || current_image_index > 0x25) {
                    next_image_index = (int32_t)g_deploymentCursorOffset + 0x1d;
                    change_image = 1;
                }
            } else {
                if (current_image_index < 0x14 || current_image_index > 0x1c) {
                    next_image_index = (int32_t)g_deploymentCursorOffset + 0x14;
                    change_image = 1;
                }
            }
        }
        if (change_image) {
            Cursor_SelectImage(next_image_index, g_deploymentCursorOffset);
        }
    }

    if (g_sargeControlMode == 0) {
        goto	get_sarge;
    }

    if ((int32_t)g_forceAimCursor > 0) {
        goto	get_sarge;
    }

    if (g_selectedCursorImage != 0) {
        Image_DrawClipped((struct Image *)g_selectedCursorImage,
                  (int32_t)g_cursorX, (int32_t)g_cursorY);
    }
    goto	end;

get_sarge:
    struct Sarge * obj;
    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();

    if ((int16_t)obj->hit_points <= 0) {
        goto	end;
    }

    struct Vehicle * inner;
    inner = obj->vehicle;
    if (inner != NULL) {
        void * vehicle_weapon;
        vehicle_weapon = inner->weapon;
        if (vehicle_weapon == NULL) {
            goto	end;
        }
        if (*(uint32_t *)vehicle_weapon == 0) {
            goto	end;
        }
        Image_DrawClipped((struct Image *)((void **)g_aimCursorImages)[g_cursorWhite],
                  (int32_t)(int16_t)g_aimCursorX, (int32_t)(int16_t)g_aimCursorY);
        goto	end;
    }

    void * unit_weapon;
    unit_weapon = obj->current_weapon;
    if (unit_weapon == NULL) {
        goto	end;
    }
    if (*(uint32_t *)unit_weapon == 0) {
        goto	end;
    }
    Image_DrawClipped((struct Image *)((void **)g_aimCursorImages)[g_cursorWhite],
              (int32_t)(int16_t)g_aimCursorX, (int32_t)(int16_t)g_aimCursorY);
    goto	end;

end:
    return 0;
}

/* 0x43eef0 */
int32_t ObjUntyped::Range_InterpolateAimDistance(void)
{
    int32_t unit_pointer = (int32_t)this;
    struct NetConnection *self = (struct NetConnection *)unit_pointer;
    int32_t aim_distance = 0x5f;
    int32_t weapon_type;
    int32_t range_index;
    int32_t distance_span;

    if (self->stats_reset_tick != 0) {
        return aim_distance;
    }
    if (g_sweepStartMs == 0) {
        if ((int32_t)g_sweepHoldMs > 0) {
            g_sweepHoldMs = (uint32_t)((int32_t)g_sweepHoldMs - (int32_t)g_game->frame_delta_ms);
        } else {
            g_sweepHoldMs = 0;
            g_sweepPercent = (int32_t)g_sweepPercent > 2 ? g_sweepPercent - 2 : 0;
        }
    }

    weapon_type = *(int32_t *)(uintptr_t)self->packet_buffer;
    if (weapon_type == WEAPON_GRENADE || weapon_type == WEAPON_MORTAR) {
        range_index = weapon_type;
        aim_distance = ((struct ObjUntyped *)(range_index))->Weapon_GetMinRange();
        distance_span = ((struct ObjUntyped *)(*(int32_t *)(uintptr_t)self->packet_buffer))->Weapon_GetMaxRange() - aim_distance;
        aim_distance += distance_span * (int32_t)Range_GetSweepPercent() / 100;
        return aim_distance;
    }
    if ((int32_t)g_sweepWeaponType <= 0) {
        return aim_distance;
    }
    range_index = (int32_t)g_sweepWeaponType;
    aim_distance = ((struct ObjUntyped *)(range_index))->Weapon_GetMinRange();
    distance_span = ((struct ObjUntyped *)((int32_t)g_sweepWeaponType))->Weapon_GetMaxRange() - aim_distance;
    aim_distance += distance_span * (int32_t)Range_GetSweepPercent() / 100;
    if ((int32_t)g_sweepPercent > 2) {
        return aim_distance;
    }
    g_sweepWeaponType = 0;
    return aim_distance;
}

/* 0x43eff0 */
uint32_t Cursor_UpdateAimPoint(void)
{
    struct Sarge *obj;
    struct Vehicle *inner;
    int16_t aim_origin[2];
    int32_t projection_angle;
    int32_t x0, y0;
    double scale, t;
    int16_t x, y;

    if (g_armies[0].active == 0)
        return 0;
    if (g_sargeControlMode != 0 && (int32_t)g_forceAimCursor <= 0)
        return 0;
    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj == NULL)
        return 0;

    inner = obj->vehicle;
    if (inner != NULL) {
        Vehicle_GetWeaponOrigin((struct Vehicle *)((int32_t)(uintptr_t)inner), aim_origin);
        projection_angle = inner->turret_angle;
    } else {
        aim_origin[0] = obj->xy[0];
        aim_origin[1] = obj->xy[1];
        aim_origin[0] += (int16_t)g_aimOriginOffsetX;
        switch (((struct ObjectHeader *)((struct ObjectHeader *)obj))->Object_GetRelativeHeight()) {
        case 4: aim_origin[1] -= (int16_t)g_typeFourAimOffsetY; break;
        case 6: aim_origin[1] -= (int16_t)g_typeSixAimOffsetY; break;
        case 8: aim_origin[1] -= (int16_t)g_typeEightAimOffsetY; break;
        default: break;
        }
        projection_angle = obj->aim_angle;
    }
    ((struct ObjUntyped *)(aim_origin))->Point_SubtractViewportOrigin();

    scale = (double)(int32_t)g_aimDistance;
    x0 = aim_origin[0];
    y0 = aim_origin[1];
    x = (int16_t)(int64_t)(g_directionX[projection_angle] * scale + x0);
    y = (int16_t)(int64_t)(g_directionY[projection_angle] * scale + y0);

    if (x > 0x280) {
        t = (double)(0x280 - x0) / (double)(x - x0);
        x = 0x280;
        y = (int16_t)(int64_t)((double)(y - y0) * t + y0);
    } else if (x < 0) {
        t = (double)x0 / (double)(x0 - x);
        x = 0;
        y = (int16_t)(int64_t)(y0 - (double)(y0 - y) * t);
    }

    if (y > 0x177) {
        t = (double)(0x177 - y0) / (double)(y - y0);
        y = 0x177;
        x = (int16_t)(int64_t)((double)(x - x0) * t + x0);
    } else if (y < 0) {
        t = (double)y0 / (double)(y0 - y);
        y = 0;
        x = (int16_t)(int64_t)(x0 - (double)(x0 - x) * t);
    }

    g_aimCursorX = (uint16_t)x;
    g_aimCursorY = (uint16_t)y;
    return 0;
}

/* 0x43f210 */
uint32_t AM_FASTCALL Cursor_AddClampedDelta(uint32_t delta_x, uint32_t delta_y)
{
    uint32_t next_cursor_x = g_cursorMessageX;
    int16_t offset_x = (int16_t)(delta_x & 0xffff);
    int16_t offset_y = (int16_t)(delta_y & 0xffff);
    next_cursor_x += offset_x;
    g_cursorMessageX = next_cursor_x;
    uint32_t next_cursor_y = g_cursorMessageY;
    next_cursor_y += offset_y;
    g_cursorMessageY = next_cursor_y;
    if ((int32_t)next_cursor_x > 0x274) {
        g_cursorMessageX = 0x274;
    }
    if ((int32_t)next_cursor_x < 8) {
        g_cursorMessageX = 8;
    }
    if ((int32_t)next_cursor_y > 0x160) {
        g_cursorMessageY = next_cursor_y - offset_y;
    }
    if ((int32_t)next_cursor_y < 8) {
        g_cursorMessageY = 8;
    }
    return 0;
}

/* 0x43f270 */
void AM_FASTCALL Viewport_ScrollWithCursor(int16_t delta_x, int16_t delta_y)
{
    int16_t remaining_x = delta_x;
    int16_t remaining_y = delta_y;
    int16_t applied_x;
    int16_t applied_y;
    int32_t cursor_x;
    int32_t cursor_y;

    cursor_x = g_cursorX;
    if (remaining_x > 0 && cursor_x < 0x134) {
        int16_t center_delta = (int16_t)(0x134 - cursor_x);
        if (remaining_x <= center_delta) {
            cursor_x += (int32_t)remaining_x;
            remaining_x = 0;
        } else {
            cursor_x += (int32_t)center_delta;
            remaining_x = (int16_t)(remaining_x - center_delta);
        }
        g_cursorX = cursor_x;
    }
    if (remaining_x < 0 && cursor_x > 0x134) {
        int16_t center_delta = (int16_t)(0x134 - cursor_x);
        if (remaining_x >= center_delta) {
            cursor_x += (int32_t)remaining_x;
            remaining_x = 0;
        } else {
            cursor_x += (int32_t)center_delta;
            remaining_x = (int16_t)(remaining_x - center_delta);
        }
        g_cursorX = cursor_x;
    }

    cursor_y = g_cursorY;
    if (remaining_y > 0 && cursor_y < 0xb0) {
        int16_t center_delta = (int16_t)(0xb0 - cursor_y);
        if (remaining_y <= center_delta) {
            cursor_y += (int32_t)remaining_y;
            remaining_y = 0;
        } else {
            cursor_y += (int32_t)center_delta;
            remaining_y = (int16_t)(remaining_y - center_delta);
        }
        g_cursorY = cursor_y;
    }
    if (remaining_y < 0 && cursor_y > 0xb0) {
        int16_t center_delta = (int16_t)(0xb0 - cursor_y);
        if (remaining_y >= center_delta) {
            cursor_y += (int32_t)remaining_y;
            remaining_y = 0;
        } else {
            cursor_y += (int32_t)center_delta;
            remaining_y = (int16_t)(remaining_y - center_delta);
        }
        g_cursorY = cursor_y;
    }

    applied_x = remaining_x;
    applied_y = remaining_y;
    Viewport_ApplyAndGetCenterDelta((uint32_t)(uint16_t)remaining_x, (uint32_t)(uint16_t)remaining_y, &applied_x, &applied_y);
    if (remaining_x != applied_x || remaining_y != applied_y) {
        Cursor_AddClampedDelta((uint32_t)(uint16_t)(remaining_x - applied_x), (uint32_t)(uint16_t)(remaining_y - applied_y));
    }
}

/* 0x43f3e0 */
uint32_t ObjUntyped::Viewport_CenterAndUpdateUnitRect(void)
{
    uint32_t unit_pointer = (uint32_t)this;
    struct Sarge *obj = (struct Sarge *)unit_pointer;
    struct ActionState *subobj = obj->action_state;
    uint32_t viewport_target = (uint32_t)(uintptr_t)subobj->sprite;
    Viewport_CenterOnSprite((void *)(viewport_target), 1, 0, 0);
    return ((struct Sarge *)(unit_pointer))->StoreViewportRect();
}

/* 0x43f410 */
int32_t AM_FASTCALL Heading_GetCircularDistance(int32_t first_heading, int32_t second_heading)
{
    int32_t heading_delta = second_heading - first_heading;
    int32_t sign_mask = heading_delta >> 31;
    int32_t absolute_delta = (heading_delta ^ sign_mask) - sign_mask;
    if (absolute_delta <= 0x7f) {
        return absolute_delta;
    }
    int32_t wrapped_delta = 0x100 - absolute_delta;
    return wrapped_delta;
}

/* 0x43f430 */
void Viewport_FollowOrScroll(void)
{
    int32_t delta_x = 0;
    int32_t delta_y = 0;

    switch ((int8_t)g_sargeControlMode + 1) {
    case 1: {
        struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
        int32_t aim_distance = ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Range_InterpolateAimDistance();
        int32_t viewport_flag = 0;
        int32_t center_offset = 0;
        struct Sprite *sprite;

        g_aimDistance = (uint32_t)aim_distance;
        if (obj->vehicle != NULL) {
            struct Vehicle *unit = obj->vehicle;
            double speed_scale;

            sprite = unit->sprites;
            if (unit->use_second_sprite != 0) {
                sprite = sprite + 1;
                speed_scale = (double)(64 - Heading_GetCircularDistance(unit->turret_angle, unit->direction)) *
                        AM_AT(double, (uintptr_t)&g_turnSpeedScale);
            } else {
                speed_scale = AM_AT(double, (uintptr_t)&g_vehicleSpeedScale);
            }
            center_offset = (int32_t)(int64_t)((double)unit->current_speed * speed_scale);
        } else {
            if (obj->action_state == NULL)
                return;
            sprite = obj->action_state->sprite;
            if (obj->visibility_flags & 8)
                viewport_flag = 1;
            if (obj->current_weapon->type == 5 || g_sweepWeaponType == 5)
                center_offset = aim_distance;
        }

        if (g_recenterViewport != 0) {
            Viewport_CenterOnSprite(sprite, 1, viewport_flag, center_offset);
            g_recenterViewport = 0;
        } else {
            Viewport_ApproachSprite(sprite, 1, viewport_flag, center_offset);
        }
        Cursor_UpdateAimPoint();
        ((struct Sarge *)((int32_t)(uintptr_t)obj))->StoreViewportRect();
        return;
    }
    case 2:
    case 3:
        if (g_cursorTimeoutMs != 0) {
            uint32_t elapsed_ms = g_game->frame_delta_ms;
            if (elapsed_ms < g_cursorTimeoutMs)
                g_cursorTimeoutMs -= elapsed_ms;
            else
                PlayerControl_ResetScrollInPlay();
        }
        if (g_recenterViewport != 0) {
            struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
            Viewport_SetClampedCenter(obj->xy[0], (int16_t)obj->position_y);
            g_recenterViewport = 0;
            return;
        }
        if ((g_controlInputBits & 0x02) != 0 || g_cursorAtTopEdge != 0)
            delta_y = -12;
        if ((g_controlInputBits & 0x04) != 0 || g_cursorAtBottomEdge != 0)
            delta_y = 12;
        if ((g_controlInputBits & 0x20) != 0 || g_cursorAtRightEdge != 0)
            delta_x = 12;
        if ((g_controlInputBits & 0x10) != 0 || g_cursorAtLeftEdge != 0)
            delta_x = -12;
        Viewport_ScrollWithCursor((int16_t)delta_x, (int16_t)delta_y);
        return;
    default:
        return;
    }
}

/* 0x43f610 */
uint32_t AM_FASTCALL Cursor_SelectImage(int32_t image_index, uint32_t unknown_unused_argument)
{
    g_cursorImageIndex = image_index;
    g_selectedCursorImage = ((uint32_t *)g_cursorImagesAddress)[image_index];
    return g_selectedCursorImage;
}

/* 0x43f630 */
uint32_t PlayerControl_ResetScrollInPlay(void)
{
    int play_substate = ((struct Game *)(g_game))->GetSubstate();
    if (play_substate == 1) {
        g_sargeControlMode = 0;
        play_substate = (int)Cursor_SelectImage(0, 0);
        g_cursorTimeoutMs = 0;
        g_recenterViewport = 1;
        g_scrollActive = 0;
    }
    return (uint32_t)play_substate;
}

/* 0x43f670 */
uint32_t Deployment_ClearPendingUnit(void)
{
    if (g_sargeControlMode != 2) {
        return 0;
    }
    {
        int32_t slot_index = 0;
        uint32_t *slot_pointer = (uint32_t *)g_armyItemSlotsAddress;
        while (1) {
            if (*slot_pointer == 0) {
                g_pendingUnit = 0;
                slot_pointer[slot_index] = g_pendingUnit;
                break;
            }
            slot_pointer++;
            slot_index++;
            if ((int32_t)slot_pointer >= (int32_t)g_cancelSlotScanEnd) {
                break;
            }
        }
    }
    g_sargeControlMode = 1;
    Cursor_SelectImage(0, 0);
    return 0;
}

/* 0x43f6c0 */
uint32_t ObjUntyped::PlayerControl_ToggleScroll(void)
{
    int32_t center_on_selection = (int32_t)this;
    uint8_t control_mode = g_sargeControlMode;
    int32_t center_requested = center_on_selection;

    if (control_mode != 0) {
        if (control_mode == 2) {
            Deployment_ClearPendingUnit();
            return 0;
        }
        PlayerControl_ResetScrollInPlay();
        return 0;
    }

    Cursor_SelectImage(1, 0);
    g_sargeControlMode = 1;

    if (center_requested != 0 && g_selectedItem != 0) {
        Viewport_RestoreCommittedCenter();
        int16_t *selected_position = (int16_t *)(uintptr_t)g_selectedItem;
        Viewport_SetClampedCenter((int32_t)selected_position[2], (int32_t)selected_position[3]);
    }

    g_scrollActive = 1;
    g_cursorMessageX = 0x134;
    g_cursorMessageY = 0xb0;

    return 0;
}

/* 0x43f740 */
uint32_t Deployment_SelectCursorImage(void)
{
    uint64_t slot_return = (((struct ObjUntyped *)((void *)g_pendingUnit))->*am_pmf_at(am_fnaddr_of(&ObjUntyped::Cursor_GetUnitImageOffset).v, (uint64_t (ObjUntyped::**)(void))0))();
    uint32_t cursor_slot = (uint32_t)slot_return;
    uint32_t returned_edx = (uint32_t)(slot_return >> 32);
    g_deploymentCursorOffset = cursor_slot - 1;
    uint32_t cursor_image = Cursor_SelectImage((int32_t)(g_deploymentCursorOffset + 0xb), returned_edx);
    g_sargeControlMode = 2;
    return cursor_image;
}

/* 0x43f770 */
int32_t Network_CountActiveSlots(void)
{
    int32_t slot_index = 1;
    int32_t active_slot_count = 1;

    do {
        int32_t slot_status = ((struct NetConnection *)(g_netConnection))->Net_GetSlotOccupancy(slot_index);
        if (slot_status == 1) {
            active_slot_count++;
        }
        slot_index++;
    } while (slot_index < 4);

    if (g_game->network_role == 1 && active_slot_count < 2) {
        active_slot_count = 2;
    }

    return active_slot_count;
}

/* 0x43f7b0 */
uint32_t Dashboard_SubmitChat(void)
{
    struct Dashboard *obj = g_dashboard;
    if (obj->chat_text_length != 0) {
        obj->chat_text_length--;
        obj->chat_text[obj->chat_text_length] = 0;
        if (obj->chat_text[0] != 0) {
            char chat_packet[32];
            int16_t prefix_index = (int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping();
            chat_packet[0] = ((const char *)g_chatPrefixCodes)[prefix_index * 4];
            const char *text = (const char *)&obj->chat_text[0];
            uint32_t copy_index = 0;
            do {
                chat_packet[1 + copy_index] = text[copy_index];
            } while (text[copy_index++] != 0);
            for (int32_t slot = 1; slot < 4; slot++)
                if ((1u << slot) & g_entryBits)
                    Net_SendTextToPlayer(chat_packet, slot);
            Dashboard_AppendText(chat_packet);
            uint32_t clear_length = obj->chat_text_length;
            for (uint32_t m = 0; m < clear_length; m++)
                ((uint8_t *)&obj->chat_text[0])[m] = 0;
        }
    }
    obj->chat_text_length = 0;
    return (uint32_t)g_dashboard;
}

/* 0x43f8a0 */
uint32_t Dashboard_EndChatInput(void)
{
    if (g_dashboard->chat_input_active != 0) {
        g_dashboard->chat_input_active = 0;
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(0);
        g_activeBindingLists = (struct InputBinding **)(uintptr_t)g_chatSavedBindingLists;
        g_chatSavedBindingLists = 0;
        return 1;
    }
    return 0;
}

/* 0x43f8f0 */
uint32_t AM_STDCALL Dashboard_BeginChatInput(uint32_t unknown_unused_argument)
{
    (void)unknown_unused_argument;

    if (g_dashboard->chat_input_active == 0) {
        g_dashboard->chat_input_active = 1;
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback((uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Dashboard_EditChatInput));
        g_dashboard->chat_text_length = 0;
        g_dashboard->chat_text[g_dashboard->chat_text_length] = 0x5f;
        g_dashboard->chat_text_length = g_dashboard->chat_text_length + 1;
        g_chatSavedBindingLists = (uint32_t)(uintptr_t)g_activeBindingLists;
        g_activeBindingLists = (struct InputBinding **)g_chatKeyBindings;
    }
    return (uint32_t)(uintptr_t)g_dashboard;
}

/* 0x43f970 */
uint32_t ObjUntyped::Dashboard_EditChatInput(void)
{
    char typed_character = (char)this;

    if (typed_character == 8) {
        g_dashboard->chat_text_edited = 1;
        int32_t shortened_length = g_dashboard->chat_text_length - 1;
        if (shortened_length > 0) {
            g_dashboard->chat_text_length = shortened_length;
            g_dashboard->chat_text[g_dashboard->chat_text_length] = 0;
            g_dashboard->chat_text[g_dashboard->chat_text_length - 1] = '_';
        }
        return 1;
    }
    if (typed_character == 13) {
        g_dashboard->chat_text_edited = 1;
        Dashboard_SubmitChat();
        PlayerControl_EndChat();
        return 1;
    }
    if (typed_character == 27) {
        g_dashboard->chat_text_edited = 1;
        memset(g_dashboard->chat_text, 0, g_dashboard->chat_text_length);
        g_dashboard->chat_text_length = 0;
        PlayerControl_EndChat();
        return 1;
    }
    if ((signed char)typed_character < 32) {
        return 0;
    }

    g_dashboard->chat_text_edited = 1;
    g_dashboard->chat_text[g_dashboard->chat_text_length - 1] = typed_character;
    if (Dashboard_CheckChatLimit() != 0) {
        Dashboard_SubmitChat();
        g_dashboard->chat_text[g_dashboard->chat_text_length] = typed_character;
        g_dashboard->chat_text_length++;
    }
    g_dashboard->chat_text[g_dashboard->chat_text_length] = '_';
    g_dashboard->chat_text_length++;
    return 1;
}

/* 0x43fae0 */
uint32_t Dashboard_CheckChatLimit(void)
{
    struct Dashboard *v0 = g_dashboard;
    if (v0->chat_text_length < 0x1a) {
        char *v1 = (char *)(&v0->chat_text);
        int32_t measured_width = Font_MeasureText(v1, 0, 0);
        uint32_t wrap_width = g_textWrapWidth;
        return wrap_width < (uint32_t)measured_width;
    }
    return 1;
}

typedef uint32_t (AM_FASTCALL *RegionCallback)(uint32_t, uint32_t);
typedef uint32_t (AM_FASTCALL *RegionTextCallback)(int32_t, uint32_t, void *);

/* 0x43fb20 */
uint32_t AM_FASTCALL DashboardWidget_ActivateRegion(struct HitRegion *hit_region, uint32_t callback_argument, int32_t visible_row)
{
    struct DashboardEntry *entry;

    if (hit_region == NULL)
        return 0;
    entry = hit_region->entry;
    if (entry == NULL)
        return 0;

    switch (entry->type) {
    case 0: {
        struct ImageWidgetState *data = (struct ImageWidgetState *)(entry->widget);
        RegionCallback callback;
        data->payload = 3;
        callback = (RegionCallback)data->activate_callback;
        return callback ? callback(callback_argument, 0) : 0;
    }
    case 1: {
        struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)(entry->widget);
        RegionCallback callback = (RegionCallback)data->activate_callback;
        data->unused_000 = 3;
        return callback ? callback(callback_argument, data->image_index) : (uint32_t)(uintptr_t)data;
    }
    case 2: {
        struct ImageWidgetState *data = (struct ImageWidgetState *)(entry->widget);
        RegionCallback callback;
        uint32_t selected = data->selected == 0;
        data->selected = (uint8_t)selected;
        callback = (RegionCallback)data->activate_callback;
        return callback ? callback(selected, callback_argument) : 0;
    }
    case 3: {
        struct ImageSelectionWidgetState *data = (struct ImageSelectionWidgetState *)(entry->widget);
        RegionCallback callback;
        uint32_t selected = hit_region->part_index;
        if (selected >= data->image_count)
            return (uint32_t)(uintptr_t)data;

        if (selected != data->selected_index) {
            data->selected_index = (uint8_t)selected;
        } else if (data->selection_mode == 2) {
            data->selected_index = 0xFF;
            selected = UINT32_MAX;
        } else if (data->selection_mode != 1) {
            return (uint32_t)(uintptr_t)data;
        }

        callback = (RegionCallback)data->activate_callback;
        return callback ? callback(selected, callback_argument) : 0;
    }
    case 4: {
        struct TextWidget *data = (struct TextWidget *)(entry->widget);
        uint32_t widget_pointer = (uint32_t)(uintptr_t)data;
        switch (hit_region->part_index) {
        case 0: {
            RegionTextCallback callback;
            int32_t selected;
            uint8_t line_selection_mode;
            int selection_changed = 0;

            if (visible_row >= data->line_capacity)
                return widget_pointer;
            selected = (int32_t)((uint32_t)visible_row + data->first_visible_line);
            if (selected >= data->line_count)
                return widget_pointer;

            line_selection_mode = data->selection_mode;
            if (line_selection_mode != 3) {
                if (selected != data->selected_index) {
                    selection_changed = 1;
                } else if (line_selection_mode == 2) {
                    selected = -1;
                    selection_changed = 1;
                } else if (line_selection_mode != 1) {
                    return widget_pointer;
                }
            }

            callback = (RegionTextCallback)data->activate_callback;
            if (selection_changed)
                data->selected_index = (uint8_t)selected;
            return callback ? callback(selected, callback_argument, data->line_table_base) : widget_pointer;
        }
        case 1:
            if (data->scroll_up_flash != NULL)
                *data->scroll_up_flash = 3;
            if (data->first_visible_line != 0)
                --data->first_visible_line;
            return widget_pointer;
        case 2:
            if (data->scroll_down_flash != NULL)
                *data->scroll_down_flash = 3;
            if (data->first_visible_line + data->line_capacity < data->line_count)
                ++data->first_visible_line;
            return widget_pointer;
        default:
            return widget_pointer;
        }
    }
    default:
        return (uint32_t)(uintptr_t)entry;
    }
}

typedef void (AM_FASTCALL *TextDrawnCallback)(struct TextWidget *);

/* 0x43fd40 */
void DashboardEntry::DashboardWidget_DrawToBackSurface(void)
{
    struct DashboardEntry * dashboard_entry = this;
    if (dashboard_entry->widget == NULL)
        return;
    switch (dashboard_entry->type) {
    case 0: {
        struct FlashImageWidget *data = (struct FlashImageWidget *)(dashboard_entry->widget);
        if (data->flash_frames_left != 0) {
            if (data->second_image != NULL)
                Image_BlitToBack((struct Image *)(data->second_image), data->x, data->y);
            data->flash_frames_left--;
        } else if (data->normal_image != NULL) {
            Image_BlitToBack((struct Image *)(data->normal_image), data->x, data->y);
        }
        break;
    }
    case 1: {
        struct FlashImageSetWidget *data = (struct FlashImageSetWidget *)(dashboard_entry->widget);
        uint32_t index = data->image_index;
        if (data->flash_frames_left != 0) {
            void *draw_image = data->flash_images[index];
            if (draw_image != NULL)
                Image_BlitToBack((struct Image *)(draw_image), data->x, data->y);
            data->flash_frames_left--;
        } else {
            void *draw_image = data->ptr_010[index];
            if (draw_image != NULL)
                Image_BlitToBack((struct Image *)(draw_image), data->x, data->y);
        }
        break;
    }
    case 2: {
        struct DashboardEntryType2Data *data = (struct DashboardEntryType2Data *)(dashboard_entry->widget);
        void *draw_image = data->images[data->image_index];
        if (draw_image != NULL)
            Image_BlitToBack((struct Image *)(draw_image), data->x, data->y);
        break;
    }
    case 3: {
        struct ImageSelectionWidget *data = (struct ImageSelectionWidget *)(dashboard_entry->widget);
        for (int32_t i = 0; i < data->image_count; i++) {
            void *draw_image = i == data->selected_index ? data->selected_images[i] : data->normal_images[i];
            if (draw_image != NULL)
                Image_BlitToBack((struct Image *)(draw_image), data->positions[i].x, data->positions[i].y);
        }
        break;
    }
    case 4: {
        struct TextWidget *data = (struct TextWidget *)(dashboard_entry->widget);
        Text_SetColors(0xff00, 0);
        for (int32_t i = 0; i < data->line_capacity; i++) {
            int32_t line_index = i + data->first_visible_line;
            if (line_index == data->selected_index && data->selection_mode != 3) {
                Text_SetColors(0, 0xffffff);
                Text_DrawWrappedTextOnSurface(g_backSurface, data->x,
                          data->y + data->line_height * i,
                          data->line_buffers[i + data->first_visible_line], 0, NULL, 0xfa);
                Text_SetColors(0xffffff, 0);
            } else {
                Text_DrawWrappedTextOnSurface(g_backSurface, data->x,
                          data->y + data->line_height * i,
                          data->line_buffers[line_index], 0, NULL, 0xfa);
            }
        }
        TextDrawnCallback after_draw = (TextDrawnCallback)data->draw_callback;
        if (after_draw != NULL)
            after_draw(data);
        break;
    }
    case 5: {
        struct TextLinesWidget *data = (struct TextLinesWidget *)(dashboard_entry->widget);
        Text_SetColors(0xff00, 0);
        int32_t count = data->line_count < data->visible_line_count ? data->line_count : data->visible_line_count;
        for (int32_t i = 0; i < count; i++) {
            Text_DrawWrappedTextOnSurface(g_backSurface, data->x,
                      data->y + i * data->line_height,
                       (const char *)(data->lines[i]), 0, NULL, 0xfa);
        }
        break;
    }
    }
}

/* 0x43ffa0 */
uint32_t DashboardEntry::DashboardWidget_DrawToPrimarySurface(void)
{
    struct DashboardEntry * dashboard_entry = this;
    if (dashboard_entry == NULL || dashboard_entry->widget == NULL ||
        (uint32_t)dashboard_entry->type > 5)
        return 0;

    switch (dashboard_entry->type) {
    case 0: {
        struct FlashImageWidget *data = (struct FlashImageWidget *)(dashboard_entry->widget);
        if (data->flash_frames_left != 0) {
            if (data->second_image != NULL)
                Image_BlitToPrimary((struct Image *)(data->second_image), data->x, data->y);
            data->flash_frames_left--;
        } else if (data->normal_image != NULL) {
            Image_BlitToPrimary((struct Image *)(data->normal_image), data->x, data->y);
        }
        break;
    }
    case 1: {
        struct FlashImageSetWidget *data = (struct FlashImageSetWidget *)(dashboard_entry->widget);
        void *draw_image;
        if (data->flash_frames_left != 0) {
            draw_image = data->flash_images[data->image_index];
            if (draw_image != NULL)
                Image_BlitToPrimary((struct Image *)(draw_image), data->x, data->y);
            data->flash_frames_left--;
        } else {
            draw_image = data->ptr_010[data->image_index];
            if (draw_image != NULL)
                Image_BlitToPrimary((struct Image *)(draw_image), data->x, data->y);
        }
        break;
    }
    case 2: {
        struct DashboardEntryType2Data *data = (struct DashboardEntryType2Data *)(dashboard_entry->widget);
        void *draw_image = data->images[data->image_index];
        if (draw_image != NULL)
            Image_BlitToPrimary((struct Image *)(draw_image), data->x, data->y);
        break;
    }
    case 3: {
        struct ImageSelectionWidget *data = (struct ImageSelectionWidget *)(dashboard_entry->widget);
        for (int32_t i = 0; i < data->image_count; ++i) {
            void *draw_image = i == data->selected_index ? data->selected_images[i] : data->normal_images[i];
            if (draw_image != NULL)
                Image_BlitToPrimary((struct Image *)(draw_image), data->positions[i].x,
                          data->positions[i].y);
        }
        break;
    }
    case 4: {
        struct ScrollTextWidgetView *data = (struct ScrollTextWidgetView *)(dashboard_entry->widget);
        Text_SetColors(0xff00, 0);
        for (int32_t i = 0; i < data->visible_line_count; ++i) {
            int32_t line_index = i + data->first_visible_line;
            if (line_index == data->selected_index && data->selection_mode != 3) {
                Text_SetColors(0, 0xffffff);
                Text_DrawWrappedTextOnSurface(g_primarySurface, data->x,
                          data->y + data->line_height * i,
                          data->lines[line_index], 0, NULL, 0xfa);
                Text_SetColors(0xffffff, 0);
            } else {
                Text_DrawWrappedTextOnSurface(g_primarySurface, data->x,
                          data->y + data->line_height * i,
                          data->lines[line_index], 0, NULL, 0xfa);
            }
        }
        if (data->callback != NULL)
            (data->*(data->callback))();
        break;
    }
    case 5: {
        struct TextLinesWidgetView *data = (struct TextLinesWidgetView *)(dashboard_entry->widget);
        Text_SetColors(0xff00, 0);
        int32_t count = data->line_count < data->visible_line_count ?
            data->line_count : data->visible_line_count;
        for (int32_t i = 0; i < count; ++i)
            Text_DrawWrappedTextOnSurface(g_primarySurface, data->x,
                      data->y + i * data->line_height,
                      data->lines[i], 0, NULL, 0xfa);
        break;
    }
    }
    return 0;
}

/* 0x440210 */
uint32_t Dashboard::DrawToBackSurface(void)
{
    struct Dashboard * dashboard = this;

    if (dashboard == NULL) {
        return 0;
    }

    int16_t ax = dashboard->background_y;
    int16_t dx = dashboard->background_x;
    void *ecx_val = dashboard->background_image;

    Image_BlitToBack((struct Image *)(ecx_val), (int32_t)dx, (int32_t)ax);

    struct DashboardEntry **esi = dashboard->entries;
    int32_t entries_left = 0x4e;

    while (entries_left != 0) {
        struct DashboardEntry *entry = *esi;
        if (entry != NULL) {
            if (dashboard->entry_enabled[(int32_t)entry->enable_flag_index] != 0) {
                ((struct DashboardEntry *)(entry))->DashboardWidget_DrawToBackSurface();
            }
        }
        esi++;
        entries_left--;
    }

    return 0;
}

/* 0x440260 */
uint32_t Dashboard::DrawToPrimarySurface(void)
{
    struct Dashboard * dashboard = this;
    if (dashboard != NULL) {
        Image_BlitToPrimary((struct Image *)dashboard->background_image,
                  (int32_t)dashboard->background_x, (int32_t)dashboard->background_y);

        struct DashboardEntry **entries = dashboard->entries;
        for (int32_t i = 0; i < 0x4e; ++i) {
            struct DashboardEntry *entry = entries[i];
            if (entry != NULL && dashboard->entry_enabled[entry->enable_flag_index] != 0)
                ((struct DashboardEntry *)(entry))->DashboardWidget_DrawToPrimarySurface();
        }
    }
    return 0;
}

/* 0x4402b0 */
uint32_t Dashboard_RefreshWidgets(void)
{

    if (g_dashboard == NULL || g_armies[0].active == 0)
        return (uint32_t)(uintptr_t)g_dashboard;

    struct DashboardEntry *entry = g_dashboard->entries[16];
    if (entry != NULL) {
        struct TextLinesWidget *data = (struct TextLinesWidget *)entry->widget;
        if (g_selectedItem != 0) {
            uint32_t unit_name = ((struct ArmyItem *)((struct ArmyItem *)(uintptr_t)g_selectedItem))->GetName();
            lib_sprintf((char *)data->lines[0], g_stringFormat, (const char *)(uintptr_t)unit_name);
        } else {
            lib_sprintf((char *)data->lines[0], g_noUnitText);
        }
    }

    entry = g_dashboard->entries[22];
    if (entry != NULL) {
        struct TextLinesWidget *data = (struct TextLinesWidget *)entry->widget;
        int32_t second_slot_count = ((struct ObjUntyped *)(1))->Sarge_GetWeaponSlotCount();
        if (second_slot_count > 0)
            lib_sprintf((char *)data->lines[0], (const char *)g_integerFormat, second_slot_count % 100);
        else
            lib_sprintf((char *)data->lines[0], (const char *)g_emptyCountFormat);

        int32_t third_slot_count = ((struct ObjUntyped *)(2))->Sarge_GetWeaponSlotCount();
        if (third_slot_count > 0)
            lib_sprintf((char *)data->lines[1], (const char *)g_integerFormat, third_slot_count % 100);
        else
            lib_sprintf((char *)data->lines[1], (const char *)g_emptyCountFormat);
    }

    entry = g_dashboard->entries[19];
    if (entry != NULL) {
        struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
        data->image_index = ((struct ObjUntyped *)(1))->Sarge_GetWeaponSlotType();
    }

    entry = g_dashboard->entries[20];
    if (entry != NULL) {
        struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
        data->image_index = ((struct ObjUntyped *)(2))->Sarge_GetWeaponSlotType();
    }

    int32_t selected_weapon_slot = ((struct ObjUntyped *)(0))->Army_GetSargeWeaponIndex();
    uint32_t weapon_ready = Sarge_IsWeaponReady();
    if (Sarge_GetVehicleType() != 0) {
        struct Vehicle *item = ((struct ObjUntyped *)(0))->Army_GetSarge()->vehicle;
        if (item != NULL && item->weapon != NULL && item->weapon->type == 0)
            selected_weapon_slot = -1;
    }

    const uint32_t *entry_index_pointer;
    int32_t entry_index;

    entry_index = 0;
    for (entry_index_pointer = (const uint32_t *)g_weaponSelectionEntries; entry_index_pointer < (const uint32_t *)g_weaponSelectionEnd; ++entry_index_pointer, ++entry_index) {
        entry = g_dashboard->entries[*entry_index_pointer];
        if (entry != NULL) {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            if (selected_weapon_slot == entry_index)
                data->image_index = weapon_ready != 0 ? 2u : 1u;
            else
                data->image_index = 0u;
        }
    }

    const int32_t *meter_thresholds = (const int32_t *)g_meterThresholds;
    const uint32_t *unit_meter_entries = (const uint32_t *)g_unitMeterEntries;
    int32_t unit_percent = Sarge_GetHealthPercent();
    for (entry_index = 0; entry_index < 8; ++entry_index) {
        entry = g_dashboard->entries[unit_meter_entries[entry_index]];
        if (entry != NULL) {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            *(uint8_t *)&data->payload = unit_percent >= meter_thresholds[entry_index];
        }
    }

    const uint32_t *player_meter_entries = (const uint32_t *)g_playerMeterEntries;
    int32_t player_percent = (int32_t)Sarge_GetVehicleHealthPercent();
    for (entry_index = 0; entry_index < 8; ++entry_index) {
        entry = g_dashboard->entries[player_meter_entries[entry_index]];
        if (entry != NULL) {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            *(uint8_t *)&data->payload = player_percent >= meter_thresholds[entry_index];
        }
    }

    int32_t paratroop_count = Army_GetField0x42e();
    entry_index = 0;
    for (entry_index_pointer = (const uint32_t *)g_paratroopCountEntries; entry_index_pointer < (const uint32_t *)g_paratroopCountEntriesEnd; ++entry_index_pointer, ++entry_index) {
        entry = g_dashboard->entries[*entry_index_pointer];
        if (entry != NULL) {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            *(uint8_t *)&data->payload = paratroop_count > entry_index;
        }
    }

    int32_t air_strike_count = Army_GetField_42d();
    entry_index = 0;
    for (entry_index_pointer = (const uint32_t *)g_airStrikeCountEntries; entry_index_pointer < (const uint32_t *)g_airStrikeCountEntriesEnd; ++entry_index_pointer, ++entry_index) {
        entry = g_dashboard->entries[*entry_index_pointer];
        if (entry != NULL) {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            *(uint8_t *)&data->payload = air_strike_count > entry_index;
        }
    }

    int32_t air_recon_count = Army0_GetField42f();
    entry_index = 0;
    for (entry_index_pointer = (const uint32_t *)g_airReconCountEntries; entry_index_pointer < (const uint32_t *)g_airReconCountEntriesEnd; ++entry_index_pointer, ++entry_index) {
        entry = g_dashboard->entries[*entry_index_pointer];
        if (entry != NULL) {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            *(uint8_t *)&data->payload = air_recon_count > entry_index;
        }
    }

    entry = g_dashboard->entries[21];
    if (entry != NULL) {
        struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
        data->image_index = Sarge_GetVehicleType();
    }

    entry = g_dashboard->entries[17];
    if (entry != NULL) {
        struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
        uint32_t weapon_image_index = 0;
        if (Sarge_GetVehicleType() != 0) {
            struct Vehicle *item = ((struct ObjUntyped *)(0))->Army_GetSarge()->vehicle;
            if (item != NULL && item->weapon != NULL) {
                int32_t weapon_type = item->weapon->type;
                if (weapon_type == WEAPON_LARGE_CANNON)
                    weapon_image_index = 3;
                else if (weapon_type == WEAPON_MEDIUM_MACHINE_GUN || weapon_type == WEAPON_HEAVY_MACHINE_GUN)
                    weapon_image_index = 4;
            }
        } else {
            uint32_t weapon_type = ((struct ObjUntyped *)(0))->Sarge_GetWeaponSlotType();
            if (weapon_type != 0)
                weapon_image_index = weapon_type == WEAPON_AUTO_RIFLE ? 2 : 1;
        }
        data->image_index = weapon_image_index;
    }

    entry = g_dashboard->entries[18];
    if (entry != NULL) {
        struct TextLinesWidget *data = (struct TextLinesWidget *)entry->widget;
        struct Vehicle *item = ((struct ObjUntyped *)(0))->Army_GetSarge()->vehicle;
        int32_t vehicle_weapon_count = -1;
        if (item != NULL && item->weapon != NULL && item->weapon->type != 0)
            vehicle_weapon_count = ((struct ObjUntyped *)((int32_t)(uintptr_t)item))->Vehicle_GetWeaponCount();
        if (vehicle_weapon_count >= 0)
            lib_sprintf((char *)data->lines[0], (const char *)g_integerFormat, vehicle_weapon_count);
        else
            lib_sprintf((char *)data->lines[0], (const char *)g_emptyCountFormat);
    }

    const uint32_t *unit_slot_entries = (const uint32_t *)g_unitSlotEntries;
    void *const *units = (void *const *)g_armyItemSlotsAddress;
    for (entry_index = 0; entry_index < 18; ++entry_index) {
        entry = g_dashboard->entries[unit_slot_entries[entry_index]];
        if (entry != NULL) {
            void *slot_unit = units[entry_index];
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
            data->image_index = slot_unit != NULL ? ((struct ObjUntyped *)(slot_unit))->Cursor_GetUnitImageOffset() : 0;
        }
    }

    entry_index = 0;
    for (entry_index_pointer = (const uint32_t *)g_networkSlotEntries; entry_index_pointer < (const uint32_t *)g_networkSlotEntriesEnd; ++entry_index_pointer, ++entry_index) {
        entry = g_dashboard->entries[*entry_index_pointer];
        if (entry != NULL) {
            const int32_t *network_slot_flags = &g_netConnection->player_ready_1;
            struct ImageWidgetState *data = (struct ImageWidgetState *)entry->widget;
            data->payload = network_slot_flags[entry_index] != 0 ? 10 : 0;
        }
    }

    entry = g_dashboard->entries[77];
    if (entry == NULL)
        return 0;

    struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)entry->widget;
    uint32_t final_image_index = Army0Obj_GetField298();
    data->image_index = final_image_index;
    if ((int32_t)final_image_index >= 30)
        data->image_index = 0;
    return final_image_index;
}

/* 0x440700 */
void AM_FASTCALL Dashboard_ActivateRegionAtPoint(struct Dashboard *dashboard, const struct tagPOINT *screen_point, uint32_t callback_argument)
{
    int32_t hit_region_count = dashboard->region_count;
    if (hit_region_count <= 0)
        return;

    int32_t visible_row = 0;
    struct HitRegion *regions = dashboard->regions;
    for (int32_t i = 0; i < hit_region_count; ++i) {
        struct HitRegion *region = &regions[i];
        int32_t screen_x = screen_point->x;
        if (screen_x < region->left || screen_x >= region->right)
            continue;

        int32_t screen_y = screen_point->y;
        if (screen_y < region->top || screen_y >= region->bottom)
            continue;

        if (region->row_height != 0)
            visible_row = (int32_t)((uint32_t)screen_y - (uint32_t)region->top) / region->row_height;
        if (region->entry == NULL)
            return;
        if (dashboard->entry_enabled[region->entry->enable_flag_index] != 0) {
            DashboardWidget_ActivateRegion(region, callback_argument, visible_row);
            return;
        }
    }
}

/* 0x4407b0 */
uint32_t AM_STDCALL Viewport_ConvertScreenPoint(int16_t screen_x, int32_t screen_y)
{
    if (g_screenPointConversionEnabled == 0) {
        return 0;
    }
    if (screen_y >= 0x180) {
        return 0;
    }
    {
        uint16_t map_x = (uint16_t)screen_x + g_viewportX;
        uint16_t map_y = (uint16_t)screen_y + g_viewportY;
        uint32_t packed_map_point = ((uint32_t)map_y << 16) | map_x;
        Nop_Ret4(packed_map_point);
        return 1;
    }
}

/* 0x440800 */
uint32_t AM_STDCALL Input_HandleLeftButtonDown(uint32_t screen_x, int32_t screen_y)
{
    struct Game * game;
    game = g_game;
    if (((struct Game *)(game))->GetFlags() != 0) {
        goto	done;
    }
    if (Viewport_ConvertScreenPoint((int16_t)screen_x, screen_y) != 0) {
        goto	done;
    }
    if (game->substate == PLAY_SUB_STATE && g_sargeControlMode == 0) {
        goto	done;
    }
    if (game->input_delay != 0) {
        goto	done;
    }
    PlayerControl_EndChat();
    g_mouseFireDown = 0;
    if (g_dashboard == 0 || screen_y < g_dashboard->hit_region_top) {
        ArmySub124_Init6c70IfField2d0Zero();
        ((struct ObjUntyped *)(1))->PlayerControl_ConfirmCursorAction();
        goto	done;
    }
    {
        int32_t screen_point[2];
        int16_t map_point[2];
        uint8_t control_mode;
        screen_point[0] = (int32_t)screen_x;
        screen_point[1] = screen_y;
        uint32_t map_conversion_status;
        map_conversion_status = MapView_UnprojectPoint(g_mapView, screen_point, map_point);
        control_mode = g_sargeControlMode;
        if (map_conversion_status == 0) {
            if (control_mode == 1 || control_mode == 2) {
                Viewport_SetClampedCenter((int32_t)map_point[0], (int32_t)map_point[1]);
            }
            goto	done;
        }
        if (control_mode == 2) {
            uint32_t * unit_slots;
            unit_slots = (uint32_t *)&g_armyItemSlots;
            int32_t free_slot_index;
            free_slot_index = 0;
            if (unit_slots[0] != 0) {
                do { free_slot_index++; } while (unit_slots[free_slot_index] != 0);
            }
            uint32_t pending_unit;
            pending_unit = g_pendingUnit;
            g_pendingUnit = 0;
            unit_slots[free_slot_index] = pending_unit;
            ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
            goto	done;
        }
        int32_t hit_point[2] = { (int32_t)screen_x, screen_y };
        Dashboard_ActivateRegionAtPoint(g_dashboard, (const struct tagPOINT *)hit_point, 0);
    }
done:
    return 0;
}

/* 0x440940 */
uint32_t Input_ActivateAtCursor(void)
{
    POINT hit_point = { g_cursorX, g_cursorY };
    int32_t screen_point[2] = { g_cursorX, g_cursorY };
    struct {
        int16_t map_x;
        int16_t map_y;
    } output;

    if (g_dashboard == NULL || g_cursorY < g_dashboard->hit_region_top) {
        ArmySub124_Init6c70IfField2d0Zero();
        return ((struct ObjUntyped *)(1))->PlayerControl_ConfirmCursorAction();
    }

    uint32_t map_conversion_status = MapView_UnprojectPoint(g_mapView, screen_point, &output);
    uint8_t control_mode = g_sargeControlMode;
    if (map_conversion_status != 0) {
        if (control_mode == 2) {
            uint32_t free_slot_index = 0;
            if (g_armyItemSlots != 0) {
                uint32_t *slot_pointer = &g_armyItemSlots;
                do {
                    ++slot_pointer;
                    ++free_slot_index;
                } while (*slot_pointer != 0);
            }
            g_pendingUnit = 0;
            (&g_armyItemSlots)[free_slot_index] = g_pendingUnit;
            return ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
        }
        Dashboard_ActivateRegionAtPoint(g_dashboard, &hit_point, 0);
        return 0;
    }

    if (control_mode == 1 || control_mode == 2)
        return Viewport_SetClampedCenter((int32_t)output.map_x, (int32_t)output.map_y);
    return 0;
}

/* 0x440a20 */
uint32_t AM_STDCALL Input_IgnoreLeftButtonUp(uint32_t unknown_unused_argument_1, uint32_t unknown_unused_argument_2)
{
    return 0;
}

/* 0x440a30 */
uint32_t Army_AttackWithSelectedUnit(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj != NULL) {
        if (obj->action_state != NULL && obj->hit_points != 0 && g_selectedItem != 0) {
            Army_IssueItemOrders((struct ArmyItem *)g_selectedItem, 2, *(uint32_t *)(g_selectedItem + 4), 0, 0);
        }
    }
    return 0;
}

/* 0x440a70 */
uint32_t Army_DefendWithSelectedUnit(void)
{
    struct Sarge *obj;
    struct ArmyItem *item;
    uint32_t selected_unit;

    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->action_state == NULL || obj->hit_points == 0)
        return (uint32_t)(uintptr_t)obj;

    selected_unit = g_selectedItem;
    if (selected_unit == 0)
        return (uint32_t)(uintptr_t)obj;

    item = (struct ArmyItem *)(uintptr_t)selected_unit;
    return Army_IssueItemOrders((struct ArmyItem *)((int32_t)(uintptr_t)item), 1, (uint32_t)item->position, 0, 0);
}

/* 0x440ab0 */
uint32_t ObjUntyped::Army_AttackAtCursor(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj != NULL && obj->action_state != NULL && obj->hit_points != 0 && g_selectedItem != 0) {
        uint16_t cursor_x = (uint16_t)g_cursorMessageX;
        uint16_t cursor_y = (uint16_t)g_cursorMessageY;
        uint32_t packed_point = (cursor_y << 16) | cursor_x;
        ((struct Point16 *)((void *)packed_point))->Point_AddViewportOrigin();
        int shift_key_state = imp_GetKeyState(VK_SHIFT);
        int shift_pressed = shift_key_state < 0;
        Army_IssueItemOrders((struct ArmyItem *)(packed_point), 0, shift_pressed, 0, 2);
    }
    return 0;
}

/* 0x440b20 */
uint32_t ObjUntyped::Army_DefendAtCursor(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj != NULL && obj->action_state != NULL && obj->hit_points != 0 && g_selectedItem != 0) {
        uint16_t cursor_x = (uint16_t)g_cursorMessageX;
        uint16_t cursor_y = (uint16_t)g_cursorMessageY;
        uint32_t packed_point = (cursor_y << 16) | cursor_x;
        ((struct Point16 *)((void *)packed_point))->Point_AddViewportOrigin();
        SHORT shift_key_state = imp_GetKeyState(VK_SHIFT);
        uint32_t shift_pressed = (shift_key_state < 0) ? 1 : 0;
        Army_IssueItemOrders((struct ArmyItem *)(packed_point), 0, shift_pressed, 0, 1);
    }
    return 0;
}

/* 0x440b90 */
uint32_t Army_FollowWithSelectedUnit(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj != NULL && obj->action_state != 0 && obj->hit_points != 0 && g_selectedItem != 0) {
        int16_t shift_key_state = (int16_t)imp_GetKeyState(VK_SHIFT);
        Army_IssueItemOrders((struct ArmyItem *)(uintptr_t)g_selectedItem, 3, *(uint32_t *)g_emptyPositionAddress, 0, (shift_key_state < 0) ? 1 : 0);
    }
    return 0;
}

/* 0x440be0 */
uint32_t ObjUntyped::PlayerControl_SelectAttack(void)
{
    int32_t dispatch_immediately = (int32_t)this;
    struct Sarge *obj;
    int32_t attack_source;
    uint32_t random_sample;
    uint32_t absolute_sample;
    uint32_t voice_variant;
    uint32_t voice_key;
    uint8_t control_mode;

    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    attack_source = (int)(obj->action_state);
    if (attack_source == 0) {
        goto	return_zero;
    }
    if (obj->hit_points == 0) {
        goto	return_zero;
    }
    if (dispatch_immediately != 0) {
        Army_AttackWithSelectedUnit();
        return 0;
    }

    attack_source = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(0);
    random_sample = lib_rand();
    absolute_sample = random_sample;
    if ((int32_t)random_sample >= 0) {
        absolute_sample = random_sample;
    } else {
        absolute_sample = ~random_sample + 1;
    }
    voice_variant = absolute_sample & 1;
    if (voice_variant == 0) {
        voice_key = *(uint32_t *)(attack_source * 4 + (uint32_t)g_attackVoiceKeysB);
    } else {
        voice_key = *(uint32_t *)(attack_source * 4 + (uint32_t)g_attackVoiceKeysA);
    }
    Audio_StartSoundWithText(voice_key, 0x64);

    control_mode = g_sargeControlMode;
    if (control_mode == 0) {
        goto	enable_scroll;
    }
    if (control_mode == 1) {
        goto	select_cursor_image_2;
    }
    return 0;

enable_scroll:
    Army_SetFields6cAnd70IfField2d0Zero();
    ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();

select_cursor_image_2:
    Cursor_SelectImage(2, 0);

return_zero:
    return 0;
}

/* 0x440c70 */
uint32_t ObjUntyped::PlayerControl_SelectDefend(void)
{
    int32_t dispatch_immediately = (int32_t)this;
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();

    if (obj->action_state == NULL || obj->hit_points == 0)
        return (uint32_t)(uintptr_t)obj;

    if (dispatch_immediately != 0)
        return Army_DefendWithSelectedUnit();

    uint32_t player_index = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(0);
    const uint32_t *voice_keys = (const unsigned int *)((lib_rand() & 1) ? g_defendVoiceKeysA : g_defendVoiceKeysB);
    Audio_StartSoundWithText(voice_keys[player_index], 100);

    int32_t control_mode = (int8_t)g_sargeControlMode;
    if (control_mode == 0) {
        Army_SetFields6cAnd70IfField2d0Zero();
        ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
    } else if (control_mode != 1) {
        return (uint32_t)(control_mode - 1);
    }
    return Cursor_SelectImage(3, 0);
}

/* 0x440d00 */
uint32_t PlayerControl_DispatchFollow(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->action_state != 0 && obj->hit_points != 0) {
        int8_t control_mode = (int8_t)g_sargeControlMode;
        if (control_mode >= 0 && control_mode <= 1) {
            return Army_FollowWithSelectedUnit();
        }
    }
    return 0;
}

/* 0x440d30 */
uint32_t PlayerControl_SelectParatroop(void)
{
    int paratroop_count;
    struct Sarge *eax_ptr;

    paratroop_count = Army_GetField0x42e();
    eax_ptr = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (eax_ptr->action_state != 0 && (int16_t)eax_ptr->hit_points != 0) {
        if (paratroop_count <= 0) {
            Audio_StartSoundWithText(0x1008, 0x64);
            return 0;
        }
        uint32_t voice_variant = lib_rand();
        int32_t sign_mask = (int32_t)(voice_variant >> 31);
        voice_variant ^= sign_mask;
        voice_variant -= sign_mask;
        voice_variant &= 1;
        voice_variant ^= sign_mask;
        voice_variant -= sign_mask;
        if (voice_variant != 0) {
            Audio_StartSoundWithText(0xfa6, 0x64);
        } else {
            Audio_StartSoundWithText(0xfa7, 0x64);
        }
        int8_t control_mode = (int8_t)g_sargeControlMode;
        if (control_mode == 0) {
            Army_SetFields6cAnd70IfField2d0Zero();
            ((struct ObjUntyped *)(0))->PlayerControl_ToggleScroll();
        } else if (control_mode != 1) {
            return 0;
        }
        Cursor_SelectImage(6, 0);
    }
    return 0;
}

/* 0x440dc0 */
uint32_t PlayerControl_SelectAirStrike(void)
{

    int32_t air_strike_count = Army_GetField_42d();
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    uint32_t voice_key;
    int8_t control_mode;

    if (obj->action_state == NULL || obj->hit_points == 0) {
        return (uint32_t)(uintptr_t)obj;
    }

    if (air_strike_count <= 0) {
        return Audio_StartSoundWithText(0x1008, 100);
    }

    voice_key = (lib_rand() & 1) != 0 ? 0xfaa : 0xfab;
    Audio_StartSoundWithText(voice_key, 100);

    control_mode = (int8_t)g_sargeControlMode;
    if (control_mode == 0) {
        Army_SetFields6cAnd70IfField2d0Zero();
        ((struct ObjUntyped *)(0))->PlayerControl_ToggleScroll();
    } else if (control_mode != 1) {
        return (uint32_t)(control_mode - 1);
    }

    return Cursor_SelectImage(5, 0);
}

/* 0x440e50 */
uint32_t ObjUntyped::PlayerControl_QueueAirReconAtCursor(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    int32_t air_recon_count;
    struct Sarge *eax_2;
    uint16_t map_point[2];
    uint32_t recon_outcome;
    uint32_t sign_mask;

    air_recon_count = Army0_GetField42f();
    eax_2 = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if ((eax_2->action_state != 0) && (eax_2->hit_points != 0)) {
        if (air_recon_count > 0) {
            map_point[1] = g_cursorY;
            map_point[0] = g_cursorX;
            ((struct Point16 *)((struct Point16 *)map_point))->Point_AddViewportOrigin();
            recon_outcome = AirSupport_RequestEvent(1, 0, *(uint32_t *)map_point);
            if (recon_outcome == 0xfffffffe) {
                Audio_StartSoundWithText(0x1007, 0x64);
                return 0;
            }
            recon_outcome = lib_rand();
            sign_mask = recon_outcome >> 31;
            recon_outcome ^= sign_mask;
            recon_outcome -= sign_mask;
            recon_outcome &= 1;
            recon_outcome ^= sign_mask;
            recon_outcome -= sign_mask;
            if (recon_outcome != 0) {
                Audio_StartSoundWithText(0xfa8, 0x64);
            } else {
                Audio_StartSoundWithText(0xfa9, 0x64);
            }
        } else {
            Audio_StartSoundWithText(0x1008, 0x64);
        }
    }
    return 0;
}

/* 0x440f10 */
uint32_t Army_SelectNextUnitAndCenter(void)
{
    uint32_t selection_result;

    selection_result = Army_SelectNextEligibleUnit();
    if (g_sargeControlMode != 1U) {
        return selection_result;
    }
    if (g_selectedItem == 0U) {
        return 0U;
    }
    Viewport_RestoreCommittedCenter();
    {
        struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)g_selectedItem;
        int32_t unit_y = item->position_y;
        int32_t unit_x = item->position_x;
        return Viewport_SetClampedCenter(unit_x, unit_y);
    }
}

/* 0x440f40 */
uint32_t PlayerControl_HandleScroll(void)
{
    struct Sarge *eax;
    int32_t ecx;
    uint8_t control_mode;

    eax = ((struct ObjUntyped *)(0))->Army_GetSarge();
    ecx = (int)(eax->action_state);
    if (ecx == 0) {
        return 0;
    }
    if (eax->hit_points == 0) {
        return 0;
    }
    control_mode = g_sargeControlMode;
    ecx = control_mode;
    if (ecx == 0) {
        Army_SetFields6cAnd70IfField2d0Zero();
        ((struct ObjUntyped *)(0))->PlayerControl_ToggleScroll();
        return 0;
    }
    ecx = ecx - 1;
    if (ecx != 0) {
        return 0;
    }
    ArmySub124_Init6c70IfField2d0Zero();
    ((struct ObjUntyped *)(0))->PlayerControl_ToggleScroll();
    return 0;
}

/* 0x440f80 */
uint32_t PlayerControl_StartChat(void)
{
    Army_SetFields6cAnd70IfField2d0Zero();
    Dashboard_BeginChatInput(0);
    if (((struct Game *)(g_game))->GetSubstate() == 1) {
        if (g_sargeControlMode == 0) {
            g_savedChatControlMode = (int)g_sargeControlMode;
            ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
            g_sargeControlMode = 1;
        }
    }
    return 0;
}

/* 0x440fc0 */
uint32_t PlayerControl_EndChat(void)
{
    uint32_t chat_was_active = Dashboard_EndChatInput();
    if (chat_was_active == 0) {
        return 0;
    }
    ArmySub124_Init6c70IfField2d0Zero();
    int play_substate = ((struct Game *)(g_game))->GetSubstate();
    if (play_substate != 1) {
        return 0;
    }
    if (g_savedChatControlMode != 0) {
        return 0;
    }
    ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
    return 0;
}

/* 0x441000 */
uint32_t ObjUntyped::PlayerControl_ConfirmCursorAction(void)
{
    int32_t reset_after_action = (int32_t)this;
    struct Sarge *army = ((struct ObjUntyped *)(0))->Army_GetSarge();
    uint32_t action_result = (uint32_t)(uintptr_t)army;
    if (army->action_state == NULL || army->hit_points == 0)
        return action_result;

    uint8_t control_mode = g_sargeControlMode;
    if (control_mode == 1) {
        uint32_t cursor_action_index = g_cursorImageIndex - 1u;
        switch (cursor_action_index) {
        case 0:
            return reset_after_action ? PlayerControl_ResetScrollInPlay() : cursor_action_index;
        case 1:
            action_result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)army->action_state))->Army_AttackAtCursor();
            return reset_after_action ? PlayerControl_ResetScrollInPlay() : action_result;
        case 2:
            action_result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)army->action_state))->Army_DefendAtCursor();
            return reset_after_action ? PlayerControl_ResetScrollInPlay() : action_result;
        case 4:
        case 5: {
            struct Point16 point = {
                (uint16_t)g_cursorX, (uint16_t)g_cursorY
            };
            ((struct Point16 *)(&point))->Point_AddViewportOrigin();
            uint32_t packed_map_point = (uint16_t)point.x | ((uint32_t)(uint16_t)point.y << 16);
            action_result = AirSupport_RequestEvent(cursor_action_index == 4 ? 0 : 2, 0, packed_map_point);
            if ((int32_t)action_result > 0) {
                if (reset_after_action == 0)
                    return Cursor_SelectImage(1, 0);
                g_cursorTimeoutMs = cursor_action_index == 4 ? 5000 : 7500;
                return Cursor_SelectImage(10, 0);
            }
            if ((int32_t)action_result == -2)
                return Audio_StartSoundWithText(0x1007, 100);
            return action_result;
        }
        default:
            return cursor_action_index;
        }
    }

    if (control_mode != 2)
        return (action_result & 0xffffff00u) | control_mode;

    struct Point16 point = {
        (uint16_t)g_cursorX, (uint16_t)g_cursorY
    };
    action_result = (action_result & 0xffff0000u) | (uint16_t)((struct Point16 *)(&point))->Point_AddViewportOrigin();
    uint32_t pending_unit = g_pendingUnit;
    if (pending_unit == 0)
        return action_result;

    action_result = Deployment_PlaceUnitAndSend((void *)(uintptr_t)pending_unit, (uint32_t)(uintptr_t)&point);
    if ((int32_t)action_result < 0)
        return action_result;

    g_pendingUnit = 0;
    return ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
}

/* 0x4411c0 */
uint32_t ObjUntyped::Input_HandleRightButtonDown(uint32_t screen_x, int32_t screen_y)
{
    uint32_t unknown_unused_argument = (uint32_t)this;

    PlayerControl_EndChat();

    uint32_t sound_status;
    if (g_sargeControlMode == 0 && g_armies[0].active != 0) {
        sound_status = Cheat_StartExplosionAtScreenPoint((uint32_t)(int32_t)(int16_t)g_aimCursorX, (int32_t)(int16_t)g_aimCursorY);
    } else {
        sound_status = Cheat_StartExplosionAtScreenPoint(screen_x, screen_y);
    }
    if (sound_status != 0) {
        return 0;
    }

    uint8_t control_mode;
    control_mode = g_sargeControlMode;
    if (control_mode == 0) {
        if (g_rightMouseMoves == 0) {
            PlayerControl_CycleWeaponSlot();
            return 0;
        }
    } else {
        struct Dashboard * obj;
        obj = g_dashboard;
        if (obj == NULL) {
            ((struct ObjUntyped *)(0))->PlayerControl_ConfirmCursorAction();
            goto	set_flag;
        }
        if ((int32_t)screen_x < (int32_t)obj->hit_region_top) {
            ((struct ObjUntyped *)(0))->PlayerControl_ConfirmCursorAction();
            goto	set_flag;
        }
        if (control_mode != 2) {
            uint32_t point_x;
            point_x = screen_x;
            int32_t point_y;
            point_y = screen_y;
            int32_t map_conversion_status;
            map_conversion_status = (int32_t)MapView_UnprojectPoint(g_mapView, &point_x, &point_y);
            if (map_conversion_status < 0) {
                struct tagPOINT pt;
                pt.x = (LONG)screen_x;
                pt.y = (LONG)screen_y;
                Dashboard_ActivateRegionAtPoint(g_dashboard, &pt, 0);
                g_mouseAlternateDown = 0;
                return 0;
            }
        }
    }

set_flag:
    g_mouseAlternateDown = 0;
    return 0;
}

/* 0x441290 */
uint32_t AM_STDCALL Input_IgnoreRightButtonUp(uint32_t unknown_unused_argument_1, uint32_t unknown_unused_argument_2)
{
    return 0x8;
}

/* 0x4412a0 */
uint32_t AM_FASTCALL Memory_AllocateZeroedRowTable(int32_t row_count, int32_t row_width)
{
    uint32_t allocation_size = (row_width + 5) * row_count;
    uint32_t row_table = lib_malloc(allocation_size);
    if (row_table == 0) {
        return 0;
    }
    uint32_t zero_pointer = row_table;
    uint32_t dwords_left = allocation_size >> 2;
    while (dwords_left != 0) {
        *(uint32_t *)zero_pointer = 0;
        zero_pointer += 4;
        dwords_left--;
    }
    uint32_t bytes_left = allocation_size & 3;
    while (bytes_left != 0) {
        *(uint8_t *)zero_pointer = 0;
        zero_pointer++;
        bytes_left--;
    }
    uint32_t row_storage = row_table + row_count * 4;
    if (row_count > 0) {
        uint32_t row_pointer_slot = row_table;
        int32_t rows_left = row_count;
        do {
            *(uint32_t *)row_pointer_slot = row_storage;
            row_storage += row_width + 1;
            row_pointer_slot += 4;
            rows_left--;
        } while (rows_left != 0);
    }
    return row_table;
}
