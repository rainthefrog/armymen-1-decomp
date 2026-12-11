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

#include "hybrid/068_waypoint.h"

/* 0x4377c0 */
uint32_t AM_FASTCALL Obj4377c0_ResetOrGetWaypoint_4377c0(struct PathFollower *path, uint32_t flags, uint32_t target, uint32_t position, uint32_t unused)
{
    AM_TRACE(0x4377c0);
    (void)unused;

    if (Point16_AreEqual(path->target, target) &&
        (uint16_t)target != 0 && (uint16_t)position != 0) {
        if (path->route_failed == -1 && Point16_AreEqual(position, path->waypoint)) {
            return g_4e3aa4;
        }

        uint32_t frame = g_505d0c;
        if ((uint32_t)path->last_update_frame != frame) {
            path->last_update_frame = frame;
            return ((struct PathFollower *)(path))->Obj4377c0_GetWaypoint_4378f0(position);
        }

        int32_t width = g_4e368c;
        int32_t waypoint_cell = (path->waypoint_y >> 4) * width +
                                (path->field_0x00c_low >> 4);
        int32_t position_cell = ((int16_t)(position >> 16) >> 4) * width +
                                ((int16_t)position >> 4);
        if (Map_AreCellsAdjacent(position_cell, waypoint_cell)) {
            return path->reset_point;
        }
        flags |= 4;
    }

    path->last_update_frame = g_505d0c;
    path->target = target;
    path->reset_point = g_4e3aa4;
    path->queued_waypoint_count = 0;
    path->arrived = 0;
    path->flags = flags;
    path->route_failed = 0;
    path->skip_waypoints_delay = 0;
    if ((uint16_t)position != 0 && (uint16_t)target != 0) {
        ((struct PathFollower *)(path))->Obj4377c0_GetWaypoint_4378f0(position);
    }
    return path->reset_point;
}

/* 0x4378f0 */
static int32_t cell_of(uint32_t point)
{
    return (int32_t)(int16_t)((int16_t)(point >> 16) >> 4) * (int32_t)g_4e368c +
           (int32_t)(int16_t)((int16_t)point >> 4);
}

/* 0x4378f0 */
uint32_t PathFollower::Obj4377c0_GetWaypoint_4378f0(uint32_t position)
{
    struct PathFollower * path = this;
    uint32_t route[2000];
    uint32_t target;
    int32_t position_cell;
    int32_t target_cell;
    int32_t waypoint_cell;
    int32_t count;
    int32_t i;
    int32_t n;

    AM_TRACE(0x4378f0);
    if ((uint16_t)position == 0) {
        return g_4e3aa4;
    }
    position_cell = cell_of(position);
    target = (uint32_t)path->target;
    target_cell = cell_of(target);
    if (target_cell == 0 || path->arrived != 0) {
        return g_4e3aa4;
    }
    if (position_cell == target_cell) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)path))->SetThis4To1ThisCFromG4e3aa4This10To0_437b50();
        return g_4e3aa4;
    }
    waypoint_cell = cell_of(path->reset_point);
    if (waypoint_cell == position_cell) {
        path->reset_point = g_4e3aa4;
    } else if (((struct PathFollower *)((int32_t)(uintptr_t)path))->Obj_IsCellCrossProductNonNeg_437cb0(position) != 0) {
        if (Map_ApproxDistanceCells((uint32_t)waypoint_cell, (uint32_t)position_cell) >= 2) {
            path->queued_waypoint_count = 0;
        }
        path->reset_point = g_4e3aa4;
    }
    if (path->field_0x00c_low != 0) {
        return path->reset_point;
    }
    if (path->queued_waypoint_count != 0) {
        if (path->skip_waypoints_delay != 0) {
            path->skip_waypoints_delay--;
        }
        ((struct ObjUntyped *)((int32_t)(uintptr_t)path))->Queue_RemoveFirstDwordShiftDown(position);
        if (path->field_0x00c_low != 0) {
            goto	finish;
        }
    }
    Path_BuildPoints_42b0d0((uint32_t)path->unit_id, path->flags, position, target,
              (struct PathResult *)route, 2000);
    if (path->flags & 4) {
        path->skip_waypoints_delay = 10;
        path->flags ^= 4;
    }
    count = (int16_t)route[0];
    if (count == 0) {
        if (g_4e2e74 != 0) {
            ((struct ObjUntyped *)(path->unit_id))->ObjId_Lookup();
        }
        Obj4377c0_ResetOrGetWaypoint_4377c0(path, path->flags, target, g_4e3aa4, 0);
        path->route_failed = -1;
        path->waypoint = (int32_t)position;
        return g_4e3aa4;
    }
    path->reset_point = route[2];
    n = 0;
    for (i = 3; i < count && i < 100; i++) {
        path->field_0x014[n++] = route[i];
    }
    path->queued_waypoint_count = n;
finish:
    path->waypoint = (int32_t)position;
    if (path->skip_waypoints_delay == 0) {
        ((struct PathFollower *)(path))->Obj4377c0_SkipVisibleWaypoints_437e00();
    }
    if (path->field_0x00c_low != 0) {
        path->field_0x00c_low = (int16_t)((path->field_0x00c_low & 0xfff0) + 8);
        path->waypoint_y = (int16_t)((path->waypoint_y & 0xfff0) + 8);
    }
    return path->reset_point;
}

/* 0x437b20 */
uint32_t ObjUntyped::Queue_RemoveFirstDwordShiftDown(uint32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x437b20);
    struct NetConnection *self_ = (struct NetConnection *)arg_1;
    uint32_t tmp = self_->field_0x014;
    self_->field_0x00c = tmp;
    lib_memmove(&self_->field_0x014, &self_->field_0x018, self_->field_0x010 * 4u - 4u);
    self_->field_0x010 = self_->field_0x010 - 1;
    return 0;
}

/* 0x437b50 */
uint32_t ObjUntyped::SetThis4To1ThisCFromG4e3aa4This10To0_437b50(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x437b50);
    struct PathFollower *obj = (struct PathFollower *)arg_1;
    obj->arrived = 1;
    obj->reset_point = g_4e3aa4;
    obj->queued_waypoint_count = 0;
    return 0;
}

/* 0x437b70 */
uint32_t AM_FASTCALL Obj_DrawClippedPathLines(int32_t arg_1, void *arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x437b70);
    struct PathFollower *path = (struct PathFollower *)arg_2;
    uint32_t loc_0 = arg_3;
    uint32_t loc_14;

    if ((uint16_t)path->target != 0 && path->arrived == 0 &&
        (uint16_t)path->reset_point != 0 && arg_1 != 0) {
        loc_14 = path->reset_point;
        if (Rect_ClipLineSegmentToRect4e2de8(
                (struct tagPOINTS *)&loc_0, (struct tagPOINTS *)&loc_14) != 0) {
            Gdi_DrawLineWithPen((void *)(arg_1), &loc_0, &loc_14, arg_4, 1);
        }

        for (int32_t i = 0; i < path->queued_waypoint_count; ++i) {
            loc_0 = loc_14;
            loc_14 = path->field_0x014[i];
            if (Rect_ClipLineSegmentToRect4e2de8(
                    (struct tagPOINTS *)&loc_0, (struct tagPOINTS *)&loc_14) != 0) {
                Gdi_DrawLineWithPen((void *)(arg_1), &loc_0, &loc_14, arg_4, 1);
            }
        }

        loc_0 = loc_14;
        loc_14 = path->target;
        if ((((uint32_t)path->unit_id >> 22) & 0xf) == 2) {
            DrawBoxAtPoint_43b270(path->target);
        }
        if (Rect_ClipLineSegmentToRect4e2de8(
                (struct tagPOINTS *)&loc_0, (struct tagPOINTS *)&loc_14) != 0) {
            Gdi_DrawLineWithPen((void *)(arg_1), &loc_0, &loc_14, arg_4, 1);
        }
    }
    return 0;
}

/* 0x437c80 */
uint32_t ObjUntyped::SetPoint16IfDifferent_437c80(uint32_t arg_2)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x437c80);
    uint32_t result;
    result = Point16_AreEqual(*(uint32_t *)arg_1, arg_2);
    if (result != 0) {
        goto	end;
    }
    *(uint32_t *)arg_1 = arg_2;
    ((struct NetConnection *)arg_1)->field_0x014 = g_4e3aa4;
    ((struct NetConnection *)arg_1)->field_0x018 = 0;
    ((struct NetConnection *)arg_1)->field_0x014 = 1;
end:
    return result;
}

/* 0x437cb0 */
uint32_t PathFollower::Obj_IsCellCrossProductNonNeg_437cb0(uint32_t position)
{
    struct PathFollower * path = this;
    AM_TRACE(0x437cb0);

    int16_t waypoint[2] = {
        path->field_0x00c_low,
        path->waypoint_y
    };
    int16_t prev[2] = {
        (int16_t)path->waypoint,
        (int16_t)(path->waypoint >> 16)
    };

    int32_t dist = Math_ApproxDistanceShortPoints(waypoint, &position);
    int32_t max_dist = ((path->flags & 0xe00) != 0) ? 0x64 : 0x0f;
    if (dist > max_dist) {
        return 0;
    }

    int16_t dir = (int16_t)Math_AngleBetweenShortPoints(prev, waypoint);
    int32_t perp_dir = Math_AddThenMaskMagnitude0xff(dir, 0x40);

    int16_t perp_x = (int16_t)(int64_t)(g_4ea778_dir_dx[perp_dir] * 32.0 + (double)waypoint[0]);
    int16_t perp_y = (int16_t)(int64_t)(g_4e9f78_dir_dy[perp_dir] * 32.0 + (double)waypoint[1]);

    int32_t width = g_4e368c;
    int32_t pos_cell = ((int16_t)(position >> 16) >> 4) * width + ((int16_t)position >> 4);
    int32_t perp_cell = (perp_y >> 4) * width + (perp_x >> 4);
    int32_t cur_cell = (waypoint[1] >> 4) * width + (waypoint[0] >> 4);

    return (uint32_t)(Map_CellCrossProduct(cur_cell, perp_cell, pos_cell) >= 0);
}

/* 0x437dd0 */
uint32_t AM_STDCALL Point16_AreEqual(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x437dd0);
    if (((uint16_t)arg_1 == (uint16_t)arg_2) && ((arg_1 >> 16) == (arg_2 >> 16))) {
        return 1;
    }
    return 0;
}

/* 0x437fd0 */
static int fn_437e00_visible(int32_t a, int32_t b, int32_t either)
{
    if (either) {
        return Grid_TraceCellLine((uint32_t)a, (uint32_t)b, either) != 0 ||
               Grid_TraceCellLine((uint32_t)b, (uint32_t)a, either) != 0;
    }
    return Grid_TraceCellLine((uint32_t)a, (uint32_t)b, 0) != 0 &&
           Grid_TraceCellLine((uint32_t)b, (uint32_t)a, 0) != 0;
}

/* 0x437e00 */
void PathFollower::Obj4377c0_SkipVisibleWaypoints_437e00(void)
{
    struct PathFollower * path = this;
    AM_TRACE(0x437e00);

    int32_t cell;
    int32_t either;
    int32_t count;
    int32_t i;

    cell = (path->last_position_y >> 4) * (int32_t)g_4e368c + (path->field_0x1b0_low >> 4);
    either = ((path->unit_id >> 16) & 0x3f) == 3;
    count = path->queued_waypoint_count;
    Set6083d0AndMask608438ByFlags_42c370(path->flags, path->unit_id);

    for (i = 0; i < count; i++) {
        int32_t wp = (path->field_0x014_xy[i].high >> 4) * (int32_t)g_4e368c +
                     (path->field_0x014_xy[i].low >> 4);
        if (!fn_437e00_visible(cell, wp, either))
            break;
    }

    if (i == count && count < 99) {
        int32_t target = (path->target_y >> 4) * (int32_t)g_4e368c +
                         (path->field_0x000_low >> 4);
        if (fn_437e00_visible(cell, target, either) && target != 0) {
            path->queued_waypoint_count = 0;
            path->reset_point = path->target;
            return;
        }
    }

    if (i != 0) {
        path->reset_point = path->field_0x014[i - 1];
        lib_memmove(&path->field_0x014[0], &path->field_0x014[i], (uint32_t)(count - i) * 4);
        path->queued_waypoint_count -= i;
    }
}

typedef AM_THISCALL uint32_t (*CellTestFn437fd0)(uint32_t cell);

/* 0x437fd0 */
uint32_t AM_FASTCALL Grid_TraceCellLine(uint32_t arg_1, uint32_t arg_2, int32_t arg_3)
{
    uint32_t width;
    uint32_t col0;
    uint32_t row0;
    int32_t dcol;
    int32_t drow;
    int32_t steps;
    int32_t adrow;
    int32_t acc_col;
    int32_t acc_row;
    int32_t i;
    uint32_t cell;
    int16_t point[2];
    struct Obj42ff20 *obj;

    AM_TRACE(0x437fd0);
    if (arg_1 == arg_2)
        return 1;
    width = g_4e368c;
    col0 = arg_1 % width;
    row0 = arg_1 / width;
    dcol = (int32_t)(arg_2 % width - col0);
    drow = (int32_t)(arg_2 / width - row0);
    steps = dcol < 0 ? -dcol : dcol;
    adrow = drow < 0 ? -drow : drow;
    if (steps < adrow)
        steps = adrow;
    acc_col = 0;
    acc_row = 0;
    if (steps <= 1)
        return 1;
    for (i = 1; i < steps; i++) {
        acc_row += drow;
        acc_col += dcol;
        cell = col0 + (uint32_t)(acc_row / steps + (int32_t)row0) * g_4e368c
             + (uint32_t)(acc_col / steps);
        if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() == 0)
            continue;
        if (arg_3 == 0)
            return 0;
        point[0] = (int16_t)(cell % g_4e368c);
        point[1] = (int16_t)(cell / g_4e368c);
        for (obj = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)(point))->Grid_CollectHitsAtPoint(); obj != NULL; obj = obj->field_0x060) {
            if (OBJID_KIND(obj->head.field_0x000) == 3) {
                point[0] = 0;
                break;
            }
        }
        if (point[0] != 0)
            return 0;
    }
    return 1;
}
