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

/* 0x461bd0 */
uint32_t AirSupport_LoadAircraftImages(void)
{

    char directory_path[80];

    AirSupport_Reset();
    if (g_useImageCache == 0) {
        lib_sprintf(directory_path, g_miscAssetPathFormat, g_explosionCatalogDirectory);
    } else {
        lib_sprintf(directory_path, g_miscDirectoryFormat, g_explosionCatalogDirectory);
    }
    ((struct ObjUntyped *)((int32_t)(uintptr_t)directory_path))->DriveManager_ChdirDotThenPath();

    Image_LoadMaskByName(g_aircraftImageAddress, 0x19b, 1, 2, (unsigned int)(g_aircraftAssetDirName), g_defaultRemapTable);
    Image_LoadMaskByName(g_alternateAircraftImageAddress, 0x19b, 2, 2, (unsigned int)(g_aircraftAssetDirName), g_defaultRemapTable);

    ((struct Image *)(uintptr_t)g_aircraftImage)->hotspot_x = 0;
    ((struct Image *)(uintptr_t)g_aircraftImage)->hotspot_y = 0;
    ((struct Image *)(uintptr_t)g_alternateAircraftImage)->hotspot_x = 0;
    ((struct Image *)(uintptr_t)g_alternateAircraftImage)->hotspot_y = 0;

    uint32_t image_right = (uint32_t)((struct Image *)(uintptr_t)g_aircraftImage)->source_rect.right;
    g_aircraftTravelDistance = image_right * 2 + 0x280;
    return image_right;
}

/* 0x461c90 */
uint32_t AirSupport_Reset(void)
{
    g_aircraftElapsed = 0;
    g_airSupportActive = 0;
    g_airSupportElapsed = 0;
    g_parachuteElapsed = 0;
    g_deploymentElapsed = 0;
    g_queuedEventCount = 0;
    g_sightingCountdownMs = 0;
    return 0;
}

/* 0x461cc0 */
uint32_t AirSupport_ReleaseAircraftImages(void)
{
    if (g_aircraftImage != 0) {
        ((struct ObjUntyped *)(g_aircraftImageAddress))->Image_ReleaseSlot();
    }
    if (g_alternateAircraftImage != 0) {
        ((struct ObjUntyped *)(g_alternateAircraftImageAddress))->Image_ReleaseSlot();
    }
    return AirSupport_Reset();
}

/* 0x461cf0 */
uint32_t AM_STDCALL AirSupport_StartParachute(uint32_t packed_point)
{
    if ((int32_t)g_parachuteElapsed <= 0) {
        int16_t point_x = (int16_t)(packed_point & 0xffff);
        int32_t parachute_width = (int32_t)g_parachuteWidth;
        int32_t half_width = parachute_width >> 1;
        int32_t parachute_left = point_x - half_width;
        int16_t point_y = (int16_t)(packed_point >> 16);
        struct tagRECT parachute_rect, out;
        parachute_rect.left = parachute_left;
        parachute_rect.right = parachute_left + parachute_width;
        parachute_rect.top = point_y - (int32_t)g_parachuteHeight;
        parachute_rect.bottom = point_y;
        if (Rect_Intersect((const struct tagRECT *)(g_viewportAddress), (const struct tagRECT *)&parachute_rect, &out) != 0) {
            Image_LoadParachutes();
            g_parachutePoint = packed_point;
            g_parachuteElapsed = 1;
        }
    }
    return 0;
}

/* 0x461d70 */
void AirSupport_AdvanceAndDraw(void)
{

    if ((int32_t)g_aircraftElapsed > 0) {
        int32_t elapsed_ms = (int32_t)g_aircraftElapsed;
        int32_t travel_distance = (int32_t)g_aircraftTravelDistance;
        int32_t duration_ms = (int32_t)g_aircraftDuration;
        int32_t start_y = (int32_t)g_aircraftStartY;
        double flight_slope = AM_AT(double, (uintptr_t)&g_aircraftSlope);
        int32_t travel_x = (int32_t)((uint32_t)travel_distance * elapsed_ms) / duration_ms;
        int32_t draw_x = (int32_t)((uint32_t)travel_x + g_aircraftStartX);
        long double dist_scaled = (long double)travel_distance * flight_slope;
        long double ratio = dist_scaled * elapsed_ms / duration_ms;
        long double position = start_y - ratio;
        int32_t draw_y = 0;
        if (position >= -9223372036854775808.0L && position < 9223372036854775808.0L)
            draw_y = (int32_t)(int64_t)position;
        uint32_t aircraft_image = g_alternateAircraftImage;
        uint32_t normal_aircraft_image = g_aircraftImage;
        if (g_useAlternateAircraft == 0)
            aircraft_image = normal_aircraft_image;
        Image_DrawClipped((struct Image *)(uintptr_t)aircraft_image, draw_x, draw_y);

        g_aircraftElapsed += g_game->frame_delta_ms;
        if ((int32_t)g_aircraftElapsed >= (int32_t)g_aircraftDuration)
            g_aircraftElapsed = 0;
    }

    if ((int32_t)g_parachuteElapsed > 0) {
        int32_t elapsed_ms = (int32_t)g_parachuteElapsed;
        int32_t half_duration = (int32_t)g_parachuteDuration >> 1;
        int32_t draw_x = (int32_t)((uint32_t)(int16_t)g_parachutePoint - g_viewportBounds.left);
        uint32_t draw_y = (uint32_t)(int16_t)g_parachuteY - g_parachuteOffsetY - g_viewportTop;
        if (elapsed_ms < half_duration)
            draw_y -= 114;
        else
            elapsed_ms = (int32_t)((uint32_t)elapsed_ms - half_duration);

        int32_t frame_index = (int32_t)((uint32_t)elapsed_ms * g_parachuteFrameCount) / half_duration;
        struct Image **sprites = (struct Image **)(uintptr_t)g_parachuteImages;
        Image_DrawClipped(sprites[frame_index], draw_x, (int32_t)draw_y);

        g_parachuteElapsed += g_game->frame_delta_ms;
        if ((int32_t)g_parachuteElapsed >= (int32_t)g_parachuteDuration) {
            Image_FreeParachutes();
            g_parachuteElapsed = 0;
        }
    }

    if ((int32_t)g_deploymentElapsed > 0) {
        g_deploymentElapsed += g_game->frame_delta_ms;
        if ((int32_t)g_deploymentElapsed >= (int32_t)g_parachuteDuration) {
            if (((struct ObjUntyped *)((int32_t)g_airSupportArmy))->Army_IsLocallyControlled())
                AirSupport_DeployParatroopers();
            g_airSupportActive = 0;
        }
    }

    if ((int32_t)g_airSupportElapsed > 0) {
        g_airSupportElapsed += g_game->frame_delta_ms;
        if (g_airSupportArmy == 0) {
            int32_t draw_x = (int16_t)g_airSupportPoint;
            int32_t draw_y = (int16_t)g_airSupportY;
            int32_t rect_left = draw_x - 480;
            int32_t rect_top = draw_y - 480;
            int32_t rect_right = (int32_t)(g_mapWidth - 1u);
            int32_t rect_bottom = (int32_t)(g_mapHeight - 1u);
            if (rect_left < 0)
                rect_left = 0;
            if (rect_top < 0)
                rect_top = 0;
            if (rect_right > draw_x + 480)
                rect_right = draw_x + 480;
            if (rect_bottom > draw_y + 480)
                rect_bottom = draw_y + 480;

            uint32_t min_point = (uint16_t)rect_left | ((uint32_t)(uint16_t)rect_top << 16);
            uint32_t max_point = (uint16_t)rect_right | ((uint32_t)(uint16_t)rect_bottom << 16);
            ((struct ObjUntyped *)(0))->Army_RecordObjectsInRect(min_point, max_point);
        }

        if ((int32_t)g_airSupportElapsed >= (int32_t)g_aircraftDuration) {
            g_airSupportElapsed = 0;
            if (((struct ObjUntyped *)((int32_t)g_airSupportArmy))->Army_IsLocallyControlled())
                AirSupport_ApplyEffect();
            else
                g_airSupportActive = 0;
        }
    }

    if (g_queuedEventCount != 0 && g_airSupportActive == 0)
        AirSupport_DispatchQueuedEvent();
}

/* 0x461fd0 */
uint32_t AirSupport_DispatchQueuedEvent(void)
{
    uint32_t *event_cursor;
    uint32_t events_left;

    if (g_queuedEventCount == 0)
        return 0;

    AirSupport_DispatchEvent(g_firstEventType, g_firstEventArmy, g_firstEventPoint);
    events_left = g_queuedEventCount;
    if ((int32_t)events_left >= 2) {
        event_cursor = (uint32_t *)g_secondEventAddress;
        do {
            event_cursor[-2] = event_cursor[1];
            event_cursor[-3] = event_cursor[0];
            event_cursor[-1] = event_cursor[2];
            event_cursor += 3;
            events_left--;
        } while (events_left - 1 != 0);
    }

    g_queuedEventCount = events_left - 1;
    return events_left - 1;
}

/* 0x462030 */
int32_t AirSupport_DeployParatroopers(void)
{
    uint32_t army_index;
    struct Control *obj;
    int32_t item_value;
    struct Trooper *paratrooper;
    uint32_t damage_roll;

    g_deploymentElapsed = 0;
    army_index = g_airSupportArmy;
    obj = (struct Control *)((struct ObjUntyped *)(army_index))->Army_FindReserveParatrooper();
    if (obj == NULL) {
        return 0;
    }
    ArmyItem_DeployAndNotify((struct ArmyItem *)((uint32_t)obj), (unsigned int *)(g_airSupportPointAddress), 0, 2);
    item_value = obj->font_index;
    paratrooper = (struct Trooper *)(obj->state);
    if (item_value < 0) {
        return 0;
    }
    damage_roll = lib_rand();
    if ((int32_t)(damage_roll % 0x19) != 0xd) {
        return 0;
    }
    Trooper_ApplyDamage((struct Trooper *)((uint32_t)paratrooper), (int)(paratrooper->position), 0, 6, (uint32_t)paratrooper);
    return 0;
}

/* 0x4620a0 */
uint32_t AirSupport_ApplyEffect(void)
{
    uint32_t event_type = g_airSupportType;

    if (event_type == 0) {
        uint32_t effect_result;
        int burst_index;

        for (burst_index = 0; burst_index < 17; ++burst_index) {
            int32_t offset_x = 0;
            int32_t offset_y = 0;
            struct Sarge *obj;
            uint32_t owner_id;
            int32_t random_variation;
            uint32_t sequence_index;
            uint32_t sequence_entry;
            uint32_t effect_x;
            uint32_t packed_effect_y;

            if (burst_index < 16) {
                offset_x = (int32_t)lib_rand() % 150;
                offset_x += (int32_t)lib_rand() % 150 - 150;
                offset_y = (int32_t)lib_rand() % 150;
                offset_y += (int32_t)lib_rand() % 150 - 150;
            }
            obj = ((struct ObjUntyped *)((int32_t)g_airSupportArmy))->Army_GetSarge();
            owner_id = obj->object_id;
            random_variation = (int32_t)lib_rand() % 10;
            sequence_index = lib_rand() % 7u;
            effect_x = g_airSupportPoint + (uint32_t)offset_x;
            sequence_entry = ((const uint32_t *)g_airSupportExplosionSequences)[sequence_index];
            packed_effect_y = (sequence_entry & 0xffff0000u) | (uint16_t)(g_airSupportY + offset_y);
            effect_result = (uint32_t)Explosion_StartWithSfx(effect_x, packed_effect_y, sequence_entry, 0, 0x45, 0x14, 0,
                                           1, random_variation, owner_id, 0x3ec);
        }
        g_airSupportActive = 0;
        return effect_result;
    }

    if (event_type == 1) {
        uint32_t recon_timer = g_sightingCountdownMs;
        g_airSupportActive = 0;
        if ((int32_t)recon_timer <= 0)
            g_sightingCountdownMs = g_reconDuration;
        return recon_timer;
    }

    if (event_type == 2) {
        uint32_t target_point;
        struct Sarge *obj;
        uint32_t effect_result;

        AirSupport_StartParachute(g_airSupportPoint);
        target_point = g_airSupportPoint;
        obj = ((struct ObjUntyped *)((int32_t)g_airSupportArmy))->Army_GetSarge();
        effect_result = Net_QueueArmyCounterEvent(obj, 3, target_point);
        g_deploymentElapsed = 1;
        return effect_result;
    }

    return event_type - 2u;
}

/* 0x462220 */
uint32_t ObjUntyped::Map_HasOtherArmyObjectNearPoint(uint32_t packed_point)
{
    int32_t army_index = (int32_t)this;

    int32_t object_count = (int32_t)(int16_t)g_nearbyObjectCount;
    if (object_count <= 0) {
        return 0;
    }

    int32_t x = (int32_t)(int16_t)(packed_point & 0xffffu);
    int32_t y = (int32_t)(int16_t)(packed_point >> 16);
    int32_t rect_left = x - 0x1e0;
    int32_t rect_right = x + 0x1e0;
    int32_t rect_top = y - 0x1e0;
    int32_t rect_bottom = y + 0x1e0;

    struct MapObject *rec = (struct MapObject *)(uintptr_t)g_nearbyObjects;
    for (int32_t i = 0; i < object_count; i++, rec++) {
        int32_t object_x = (int32_t)rec->x;
        int32_t object_y = (int32_t)rec->y;
        if (object_x > rect_left && object_x < rect_right && object_y > rect_top && object_y < rect_bottom) {
            int32_t object_army = (int32_t)((rec->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
            if (object_army != army_index && rec->hit_points > 0) {
                return 1;
            }
        }
    }

    return 0;
}

/* 0x4622d0 */
void AM_FASTCALL AirSupport_DispatchEvent(int32_t event_type, uint32_t army_index, uint32_t target_point)
{
    if (event_type == 3) {
        AirSupport_StartParachute(target_point);
        return;
    }

    if (event_type == 2 && ((struct ObjUntyped *)(g_airSupportArmy))->Army_IsLocallyControlled() != 0) {
        if (((struct ObjUntyped *)(g_airSupportArmy))->Army_FindReserveParatrooper() == 0)
            return;

        int32_t cell = ((int16_t)(target_point >> 16) >> 4) * g_mapCellWidth
                     + ((int16_t)target_point >> 4);
        int32_t target_cell = Map_FindCellInSquareRings(0, cell, 25, &ObjUntyped::Map_AcceptCellWithoutHits);
        if (target_cell == 0) {
            Audio_StartSoundWithText(0x1006, 100);
            return;
        }
        target_point = ((struct ObjUntyped *)(target_cell))->Grid_GetCellCenter();
    }

    g_airSupportType = event_type;
    g_airSupportActive = 1;
    g_airSupportPoint = target_point;
    g_airSupportArmy = army_index;
    g_airSupportElapsed = 1;
    g_aircraftElapsed = 1;

    int32_t aircraft_roll = (int32_t)lib_rand() % 100;
    g_useAlternateAircraft = g_allahMode == 2 || aircraft_roll == 69;

    Audio_PlaySfxAtObject(0x40f, (int32_t)(intptr_t)((struct ObjUntyped *)(0))->Army_GetSarge());
    if (((struct ObjUntyped *)(g_airSupportArmy))->Army_IsLocallyControlled() != 0)
        Net_QueueArmyCounterEvent(((struct ObjUntyped *)(g_airSupportArmy))->Army_GetSarge(), event_type, target_point);

    Armies_AlertTroopersNearPoint(g_airSupportPoint);
}

/* 0x462410 */
uint32_t AM_FASTCALL AirSupport_RequestEvent(int32_t event_type, uint32_t army_index, uint32_t target_point)
{
    struct Army *army;

    if (event_type != 1 && ((struct ObjUntyped *)(army_index))->Map_HasOtherArmyObjectNearPoint(target_point) != 0)
        return (uint32_t)-2;

    army = Army_Get(army_index);
    switch (event_type) {
    case 0:
        if (army->strike_count == 0)
            return (uint32_t)-1;
        ((struct ObjUntyped *)(army_index))->Army_DecrementField_42d();
        break;
    case 1:
        if (army->recon_count == 0)
            return (uint32_t)-1;
        ((struct ObjUntyped *)(army_index))->Army_DecrementField_42f();
        break;
    case 2:
        if (army->paradrop_count == 0)
            return (uint32_t)-1;
        ((struct ObjUntyped *)(army_index))->Army_DecrementCounter_42e();
        break;
    }

    if (g_airSupportActive != 0) {
        struct QueuedEvent *entry;
        if ((int32_t)g_queuedEventCount > 30)
            return (uint32_t)-1;
        g_queuedEventCount++;
        entry = &((struct QueuedEvent *)g_eventQueueBase)[g_queuedEventCount];
        entry->packed_point = target_point;
        entry->type = event_type;
        entry->army_index = army_index;
        return 1;
    }

    AirSupport_DispatchEvent(event_type, army_index, target_point);
    return 1;
}

/* 0x462500 */
uint32_t ObjUntyped::Army_RecordObjectsInRect(uint32_t min_point, uint32_t max_point)
{
    int32_t observer_army = (int32_t)this;
    int32_t army_index = 0;
    int32_t next_army;

    for (;;) {
        if (army_index != observer_army) {
            struct Army *army = Army_Get(army_index);
            struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();

            if (((struct ObjUntyped *)((const struct ObjectHeader *)obj))->Object_IsInsideRect(min_point, max_point) != 0U)
                Object_StoreArmySighting(observer_army, obj);

            {
                int8_t deploy_count = (int8_t)army->vehicle_count;
                int32_t item_index;
                for (item_index = 0; item_index < deploy_count; item_index++) {
                    struct ArmyItem *item = army->vehicle_items[item_index];
                    if (((struct ObjUntyped *)((const struct ObjectHeader *)item))->Object_IsInsideRect(min_point, max_point) != 0U)
                        Object_StoreArmySighting(observer_army, (struct Sarge *)item);
                }
            }

            {
                struct ArmyItem *item;
                for (item = army->items_begin; item < army->items_end; item++) {
                    if (((struct ObjUntyped *)((const struct ObjectHeader *)item))->Object_IsInsideRect(min_point, max_point) != 0U)
                        Object_StoreArmySighting(observer_army, (struct Sarge *)item);
                }
            }
        }

        next_army = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
        if (next_army >= 4)
            return (uint32_t)next_army;
        army_index = next_army;
    }
}

/* 0x4625f0 */
uint32_t ObjUntyped::Object_IsInsideRect(uint32_t min_point, uint32_t max_point)
{
    const struct ObjectHeader * object = (const struct ObjectHeader *)this;
    int16_t object_x;
    int16_t object_y;

    object_x = object->x;
    if (object_x < (int16_t)(min_point & 0xffffU)) {
        return 0U;
    }
    if (object_x > (int16_t)(max_point & 0xffffU)) {
        return 0U;
    }
    object_y = object->y;
    if (object_y < (int16_t)(min_point >> 16)) {
        return 0U;
    }
    return (object_y <= (int16_t)(max_point >> 16)) ? 1U : 0U;
}

/* 0x462630 */
uint32_t Player_InitTable(void)
{
    g_ruleDescriptionStart = 2;
    *(uint8_t *)g_ruleFourthLineAddress = 0;
    *(uint8_t *)g_ruleDescriptionStartAddress = 0;
    *(uint8_t *)g_ruleBasename = 0;
    Widget_InitRegistry();
    return 0;
}

/* 0x462650 */
uint32_t Screen_FreeResources(void)
{
    Lobby_FreeRuleNames();
    if (g_screen != 0) {
        Widget_FreeRegistry();
        lib_free((void *)g_screen);
        g_screen = 0;
    }
    return (uint32_t)SharedControl_DestroyAll();
}
