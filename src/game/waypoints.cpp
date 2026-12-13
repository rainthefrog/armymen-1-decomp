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

/* 0x4377c0 */
uint32_t AM_FASTCALL PathFollower_SetTargetAndGetWaypoint(struct PathFollower *follower, uint32_t path_flags, uint32_t target, uint32_t current_position, uint32_t unused)
{
    (void)unused;

    if (Point_AreEqual(follower->target_point, target) &&
        (uint16_t)target != 0 && (uint16_t)current_position != 0) {
        if (follower->route_failed == -1 && Point_AreEqual(current_position, follower->last_position)) {
            return g_emptyPosition;
        }

        uint32_t frame_number = g_frameNumber;
        if ((uint32_t)follower->last_update_frame != frame_number) {
            follower->last_update_frame = frame_number;
            return ((struct PathFollower *)(follower))->PathFollower_UpdateWaypoint(current_position);
        }

        int32_t map_cell_width = g_mapCellWidth;
        int32_t waypoint_cell = (follower->waypoint_y >> 4) * map_cell_width +
                                (follower->waypoint_x >> 4);
        int32_t position_cell = ((int16_t)(current_position >> 16) >> 4) * map_cell_width +
                                ((int16_t)current_position >> 4);
        if (Map_AreCellsAdjacent(position_cell, waypoint_cell)) {
            return follower->current_waypoint;
        }
        path_flags |= 4;
    }

    follower->last_update_frame = g_frameNumber;
    follower->target_point = target;
    follower->current_waypoint = g_emptyPosition;
    follower->queued_waypoint_count = 0;
    follower->arrived = 0;
    follower->flags = path_flags;
    follower->route_failed = 0;
    follower->waypoint_skip_delay = 0;
    if ((uint16_t)current_position != 0 && (uint16_t)target != 0) {
        ((struct PathFollower *)(follower))->PathFollower_UpdateWaypoint(current_position);
    }
    return follower->current_waypoint;
}

/* 0x4378f0 */
static int32_t cell_of(uint32_t point)
{
    return (int32_t)(int16_t)((int16_t)(point >> 16) >> 4) * (int32_t)g_mapCellWidth +
           (int32_t)(int16_t)((int16_t)point >> 4);
}

/* 0x4378f0 */
uint32_t PathFollower::PathFollower_UpdateWaypoint(uint32_t current_position)
{
    struct PathFollower * follower = this;
    uint32_t route_points[2000];
    uint32_t target;
    int32_t current_cell;
    int32_t destination_cell;
    int32_t current_waypoint_cell;
    int32_t route_count;
    int32_t route_index;
    int32_t waypoint_count;

    if ((uint16_t)current_position == 0) {
        return g_emptyPosition;
    }
    current_cell = cell_of(current_position);
    target = (uint32_t)follower->target_point;
    destination_cell = cell_of(target);
    if (destination_cell == 0 || follower->arrived != 0) {
        return g_emptyPosition;
    }
    if (current_cell == destination_cell) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)follower))->PathFollower_MarkArrival();
        return g_emptyPosition;
    }
    current_waypoint_cell = cell_of(follower->current_waypoint);
    if (current_waypoint_cell == current_cell) {
        follower->current_waypoint = g_emptyPosition;
    } else if (((struct PathFollower *)((int32_t)(uintptr_t)follower))->PathFollower_HasPassedWaypoint(current_position) != 0) {
        if (Map_ApproximateCellDistance((uint32_t)current_waypoint_cell, (uint32_t)current_cell) >= 2) {
            follower->queued_waypoint_count = 0;
        }
        follower->current_waypoint = g_emptyPosition;
    }
    if (follower->waypoint_x != 0) {
        return follower->current_waypoint;
    }
    if (follower->queued_waypoint_count != 0) {
        if (follower->waypoint_skip_delay != 0) {
            follower->waypoint_skip_delay--;
        }
        ((struct ObjUntyped *)((int32_t)(uintptr_t)follower))->PathFollower_PopWaypoint(current_position);
        if (follower->waypoint_x != 0) {
            goto	finish;
        }
    }
    Path_BuildWaypoints((uint32_t)follower->unit_id, follower->flags, current_position, target,
              (struct PathResult *)route_points, 2000);
    if (follower->flags & 4) {
        follower->waypoint_skip_delay = 10;
        follower->flags ^= 4;
    }
    route_count = (int16_t)route_points[0];
    if (route_count == 0) {
        if (g_waypointMode != 0) {
            ((struct ObjUntyped *)(follower->unit_id))->ObjectId_Find();
        }
        PathFollower_SetTargetAndGetWaypoint(follower, follower->flags, target, g_emptyPosition, 0);
        follower->route_failed = -1;
        follower->last_position = (int32_t)current_position;
        return g_emptyPosition;
    }
    follower->current_waypoint = route_points[2];
    waypoint_count = 0;
    for (route_index = 3; route_index < route_count && route_index < 100; route_index++) {
        follower->queued_waypoints[waypoint_count++] = route_points[route_index];
    }
    follower->queued_waypoint_count = waypoint_count;
finish:
    follower->last_position = (int32_t)current_position;
    if (follower->waypoint_skip_delay == 0) {
        ((struct PathFollower *)(follower))->PathFollower_SkipVisibleWaypoints();
    }
    if (follower->waypoint_x != 0) {
        follower->waypoint_x = (int16_t)((follower->waypoint_x & 0xfff0) + 8);
        follower->waypoint_y = (int16_t)((follower->waypoint_y & 0xfff0) + 8);
    }
    return follower->current_waypoint;
}

/* 0x437b20 */
uint32_t ObjUntyped::PathFollower_PopWaypoint(uint32_t arg_2)
{
    int32_t follower = (int32_t)this;
    struct NetConnection *self_ = (struct NetConnection *)follower;
    uint32_t next_waypoint = self_->send_ring_index;
    self_->map_object_cell_alias = next_waypoint;
    lib_memmove(&self_->send_ring_index, &self_->receive_ring_index, self_->linked_record * 4u - 4u);
    self_->linked_record = self_->linked_record - 1;
    return 0;
}

/* 0x437b50 */
uint32_t ObjUntyped::PathFollower_MarkArrival(void)
{
    int32_t follower = (int32_t)this;
    struct PathFollower *obj = (struct PathFollower *)follower;
    obj->arrived = 1;
    obj->current_waypoint = g_emptyPosition;
    obj->queued_waypoint_count = 0;
    return 0;
}

/* 0x437b70 */
uint32_t AM_FASTCALL PathFollower_DrawClippedPath(int32_t device_context, void *follower, uint32_t current_position, uint32_t pen)
{
    struct PathFollower *path = (struct PathFollower *)follower;
    uint32_t segment_start = current_position;
    uint32_t segment_end;

    if ((uint16_t)path->target_point != 0 && path->arrived == 0 &&
        (uint16_t)path->current_waypoint != 0 && device_context != 0) {
        segment_end = path->current_waypoint;
        if (Viewport_ClipLine(
                (struct tagPOINTS *)&segment_start, (struct tagPOINTS *)&segment_end) != 0) {
            Gdi_DrawLine((void *)(device_context), &segment_start, &segment_end, pen, 1);
        }

        for (int32_t i = 0; i < path->queued_waypoint_count; ++i) {
            segment_start = segment_end;
            segment_end = path->queued_waypoints[i];
            if (Viewport_ClipLine(
                    (struct tagPOINTS *)&segment_start, (struct tagPOINTS *)&segment_end) != 0) {
                Gdi_DrawLine((void *)(device_context), &segment_start, &segment_end, pen, 1);
            }
        }

        segment_start = segment_end;
        segment_end = path->target_point;
        if ((((uint32_t)path->unit_id >> 22) & 0xf) == 2) {
            Map_DrawMarkerAtPackedPoint(path->target_point);
        }
        if (Viewport_ClipLine(
                (struct tagPOINTS *)&segment_start, (struct tagPOINTS *)&segment_end) != 0) {
            Gdi_DrawLine((void *)(device_context), &segment_start, &segment_end, pen, 1);
        }
    }
    return 0;
}

/* 0x437c80 */
uint32_t ObjUntyped::PathFollower_ReplaceTarget(uint32_t arg_2)
{
    void * follower = (void *)this;
    uint32_t target_is_equal;
    struct PathFollower *path = (struct PathFollower *)follower;
    target_is_equal = Point_AreEqual(*(uint32_t *)follower, arg_2);
    if (target_is_equal != 0) {
        goto	end;
    }
    path->target_point = (int32_t)arg_2;
    path->current_waypoint = g_emptyPosition;
    path->queued_waypoint_count = 0;
    path->arrived = 1;
end:
    return target_is_equal;
}

/* 0x437cb0 */
uint32_t PathFollower::PathFollower_HasPassedWaypoint(uint32_t current_position)
{
    struct PathFollower * follower = this;

    int16_t waypoint[2] = {
        follower->waypoint_x,
        follower->waypoint_y
    };
    int16_t prev[2] = {
        (int16_t)follower->last_position,
        (int16_t)(follower->last_position >> 16)
    };

    int32_t waypoint_distance = Math_ApproximatePointDistance(waypoint, &current_position);
    int32_t max_waypoint_distance = ((follower->flags & 0xe00) != 0) ? 0x64 : 0x0f;
    if (waypoint_distance > max_waypoint_distance) {
        return 0;
    }

    int16_t waypoint_direction = (int16_t)Math_GetPointAngle(prev, waypoint);
    int32_t perpendicular_direction = Math_AddSignedRemainder(waypoint_direction, 0x40);

    int16_t perpendicular_x = (int16_t)(int64_t)(g_directionX[perpendicular_direction] * 32.0 + (double)waypoint[0]);
    int16_t perpendicular_y = (int16_t)(int64_t)(g_directionY[perpendicular_direction] * 32.0 + (double)waypoint[1]);

    int32_t map_cell_width = g_mapCellWidth;
    int32_t current_cell = ((int16_t)(current_position >> 16) >> 4) * map_cell_width + ((int16_t)current_position >> 4);
    int32_t perpendicular_cell = (perpendicular_y >> 4) * map_cell_width + (perpendicular_x >> 4);
    int32_t waypoint_cell = (waypoint[1] >> 4) * map_cell_width + (waypoint[0] >> 4);

    return (uint32_t)(Map_CrossCellVectors(waypoint_cell, perpendicular_cell, current_cell) >= 0);
}

/* 0x437dd0 */
uint32_t AM_STDCALL Point_AreEqual(uint32_t first_point, uint32_t second_point)
{
    if (((uint16_t)first_point == (uint16_t)second_point) && ((first_point >> 16) == (second_point >> 16))) {
        return 1;
    }
    return 0;
}

/* 0x437fd0 */
static int fn_437e00_visible(int32_t a, int32_t b, int32_t either)
{
    if (either) {
        return Grid_IsCellLineClear((uint32_t)a, (uint32_t)b, either) != 0 ||
               Grid_IsCellLineClear((uint32_t)b, (uint32_t)a, either) != 0;
    }
    return Grid_IsCellLineClear((uint32_t)a, (uint32_t)b, 0) != 0 &&
           Grid_IsCellLineClear((uint32_t)b, (uint32_t)a, 0) != 0;
}

/* 0x437e00 */
void PathFollower::PathFollower_SkipVisibleWaypoints(void)
{
    struct PathFollower * follower = this;

    int32_t current_cell;
    int32_t allow_either_direction;
    int32_t waypoint_count;
    int32_t waypoint_index;

    current_cell = (follower->last_position_y >> 4) * (int32_t)g_mapCellWidth + (follower->last_position_x >> 4);
    allow_either_direction = ((follower->unit_id >> 16) & 0x3f) == 3;
    waypoint_count = follower->queued_waypoint_count;
    Path_ConfigureCellTest(follower->flags, follower->unit_id);

    for (waypoint_index = 0; waypoint_index < waypoint_count; waypoint_index++) {
        int32_t wp = (follower->waypoint_coordinates[waypoint_index].high >> 4) * (int32_t)g_mapCellWidth +
                     (follower->waypoint_coordinates[waypoint_index].low >> 4);
        if (!fn_437e00_visible(current_cell, wp, allow_either_direction))
            break;
    }

    if (waypoint_index == waypoint_count && waypoint_count < 99) {
        int32_t target = (follower->target_y >> 4) * (int32_t)g_mapCellWidth +
                         (follower->target_x >> 4);
        if (fn_437e00_visible(current_cell, target, allow_either_direction) && target != 0) {
            follower->queued_waypoint_count = 0;
            follower->current_waypoint = follower->target_point;
            return;
        }
    }

    if (waypoint_index != 0) {
        follower->current_waypoint = follower->queued_waypoints[waypoint_index - 1];
        lib_memmove(&follower->queued_waypoints[0], &follower->queued_waypoints[waypoint_index], (uint32_t)(waypoint_count - waypoint_index) * 4);
        follower->queued_waypoint_count -= waypoint_index;
    }
}

typedef AM_THISCALL uint32_t (*CellTestFn437fd0)(uint32_t cell);

/* 0x437fd0 */
uint32_t AM_FASTCALL Grid_IsCellLineClear(uint32_t start_cell, uint32_t end_cell, int32_t allow_vehicle_cells)
{
    uint32_t map_cell_width;
    uint32_t start_column;
    uint32_t start_row;
    int32_t column_delta;
    int32_t row_delta;
    int32_t step_count;
    int32_t absolute_row_delta;
    int32_t column_accumulator;
    int32_t row_accumulator;
    int32_t step_index;
    uint32_t cell_index;
    int16_t cell_coordinates[2];
    struct GridObject *obj;

    if (start_cell == end_cell)
        return 1;
    map_cell_width = g_mapCellWidth;
    start_column = start_cell % map_cell_width;
    start_row = start_cell / map_cell_width;
    column_delta = (int32_t)(end_cell % map_cell_width - start_column);
    row_delta = (int32_t)(end_cell / map_cell_width - start_row);
    step_count = column_delta < 0 ? -column_delta : column_delta;
    absolute_row_delta = row_delta < 0 ? -row_delta : row_delta;
    if (step_count < absolute_row_delta)
        step_count = absolute_row_delta;
    column_accumulator = 0;
    row_accumulator = 0;
    if (step_count <= 1)
        return 1;
    for (step_index = 1; step_index < step_count; step_index++) {
        row_accumulator += row_delta;
        column_accumulator += column_delta;
        cell_index = start_column + (uint32_t)(row_accumulator / step_count + (int32_t)start_row) * g_mapCellWidth
             + (uint32_t)(column_accumulator / step_count);
        if ((((struct ObjUntyped *)(cell_index))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() == 0)
            continue;
        if (allow_vehicle_cells == 0)
            return 0;
        cell_coordinates[0] = (int16_t)(cell_index % g_mapCellWidth);
        cell_coordinates[1] = (int16_t)(cell_index / g_mapCellWidth);
        for (obj = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)(cell_coordinates))->Grid_CollectPointHits(); obj != NULL; obj = obj->next_hit) {
            if (OBJID_KIND(obj->first_hit.field_0x000) == 3) {
                cell_coordinates[0] = 0;
                break;
            }
        }
        if (cell_coordinates[0] != 0)
            return 0;
    }
    return 1;
}
