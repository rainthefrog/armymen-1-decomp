#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/024_command_list.h"

/* 0x4157e0 */
void ObjE4SeqTable::CommandList_Check(void)
{
    struct ObjE4SeqTable * table = this;
    AM_TRACE(0x4157e0);
    int32_t count = table->entry_count;
    struct ObjE4SeqEntry *entry = table->sequence_entries;

    for (int32_t i = 0; i < count; ++i, ++entry) {
        struct ObjE4Seq *seq = entry->anim_seq;
        if (seq != NULL && seq->command_count > 32) {
            ShowError(s_4b28f4, i);
        }
    }
}

/* 0x415830 */
void ObjUntyped::CommandList_CheckSmashed(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x415830);
    ((struct ObjE4SeqTable *)((void *)((struct Game *)(arg_1))->boot_camp_active))->CommandList_Check();
}

/* 0x415840 */
uint32_t AM_FASTCALL Obj416430_TurnTurretByMouseOrCommand_415840(struct Vehicle *obj, int32_t cmd, int32_t ref)
{
    AM_TRACE(0x415840);

    struct ObjE4 *sprites = obj->sprite;

    if ((int32_t)obj->timer_ms >= 60) {
        int32_t angle = obj->turret_facing_angle;
        int32_t dx, dy;

        obj->timer_ms = 0;
        dx = g_mouse_dx;
        if (g_4b8a94 != 0 && dx != 0) {
            if (dx > 8)
                angle -= 8;
            else if (dx < -8)
                angle += 8;
            else
                angle -= dx;
        } else {
            dy = g_mouse_dy;
            if (dx == 0 && dy == 0) {
                switch (cmd) {
                case 1: angle += 8; break;
                case 2: angle -= 8; break;
                case 5: angle += 2; break;
                case 6: angle -= 2; break;
                case 7: angle += 1; break;
                case 8: angle -= 1; break;
                default:
                    angle = (int32_t)((uint32_t)angle + (uint32_t)cmd - 1000u);
                    break;
                }
            } else {
                int32_t ax = dx < 0 ? (int32_t)(0u - (uint32_t)dx) : dx;
                int32_t ay = dy < 0 ? (int32_t)(0u - (uint32_t)dy) : dy;

                if (ay <= ax && dx != 0) {
                    if (angle >= 0xda || angle <= 0x26)
                        angle -= dx;
                    else if (angle >= 0x5a && angle <= 0xa6)
                        angle += dx;
                    else if (angle > 0x40 && angle < 0xc0)
                        angle += dx >> 1;
                    else
                        angle -= dx >> 1;
                }
                if (dy != 0) {
                    if (angle >= 0x9a && angle <= 0xe6)
                        angle -= dy;
                    else if (angle >= 0x1c && angle <= 0x66)
                        angle += dy;
                    else if (angle >= 0x80)
                        angle -= dy >> 1;
                    else
                        angle += dy >> 1;
                }
            }
        }

        angle = ((struct ObjUntyped *)(angle))->Math_Mod256_414160();

        g_4f73d4 += g_game->frame_delta_ms;
        if ((int32_t)g_4f73d4 > 120)
            g_4f73d4 = 1;

        if (((obj->packed_type_flags >> 16) & 0x3f) == 4) {
            int32_t diff = angle - ref;
            if (diff < 0)
                diff = (int32_t)(0u - (uint32_t)diff);
            if (diff > 0x20 && diff < 0xe0)
                return 0;
        }

        obj->turret_facing_angle = (int16_t)angle;
        ObjE4_SetFieldA0_4146c0(&sprites[1], angle);
    }

    return 1;
}
