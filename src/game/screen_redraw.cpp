#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x4687f0 */
uint32_t AM_FASTCALL Obj6a5944_CallOn45dfb0ForEachChild(uint32_t arg_1, uint32_t arg_2)
{
    struct Screen *ctx = g_screen;
    if (ctx != NULL) {
        int32_t count = ctx->child_count;
        for (int32_t i = 0; i < count; ++i) {
            struct Widget *child = ctx->groups[i];
            if (child != NULL) {
                ((struct ObjUntyped *)(child))->Obj45cc50_CallOnChildren_45dfb0();
                ctx = g_screen;
            }
        }
    }
    return (uint32_t)(uintptr_t)ctx;
}

/* 0x468830 */
uint32_t Screen_PropagateRedrawFlag(void)
{
    struct Screen *ctx = g_screen;
    uint32_t redraw_flag = 0;

    if (ctx == 0) {
        return 0;
    }

    uint32_t screen_redraw = ctx->needs_redraw;
    uint32_t group_count = ctx->child_count;
    uint32_t group_index = 0;

    if (screen_redraw == 0) {
        struct Widget **group_ptr = ctx->groups;

        while (1) {
            if (group_count <= group_index) {
                break;
            }

            struct Widget *group = *group_ptr;
            uint32_t group_redraw = group->needs_redraw;
            uint32_t field_0x0e4 = group->child_count;

            if (group_redraw == 0) {
                void **child_cursor = group->children;
                uint32_t child_index = 0;

                while (1) {
                    if (field_0x0e4 <= child_index) {
                        break;
                    }

                    void *child = *child_cursor;
                    child_index++;
                    child_cursor++;
                    uint32_t child_redraw = ((struct Weapon *)child)->use_count;
                    redraw_flag = child_redraw;

                    if (child_redraw != 0) {
                        break;
                    }
                }
            } else {
                redraw_flag = group_redraw;
            }

            group_index++;
            group_ptr++;

            if (redraw_flag != 0) {
                break;
            }
        }
    } else {
        redraw_flag = screen_redraw;
    }

    ctx->needs_redraw = redraw_flag;
    return redraw_flag;
}
