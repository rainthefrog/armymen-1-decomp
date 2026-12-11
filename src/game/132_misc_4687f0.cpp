#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/132_misc_4687f0.h"

/* 0x4687f0 */
uint32_t AM_FASTCALL Obj6a5944_CallOn45dfb0ForEachChild(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4687f0);
    struct Obj6a5944 *ctx = g_lobby;
    if (ctx != NULL) {
        int32_t count = ctx->count;
        for (int32_t i = 0; i < count; ++i) {
            struct Obj45cc50 *child = ctx->children[i];
            if (child != NULL) {
                ((struct ObjUntyped *)(child))->Obj45cc50_CallOnChildren_45dfb0();
                ctx = g_lobby;
            }
        }
    }
    return (uint32_t)(uintptr_t)ctx;
}

/* 0x468830 */
uint32_t Obj6a5944_StoreFirstNonzeroChildFlag(void)
{
    AM_TRACE(0x468830);
    struct Obj6a5944 *ctx = g_lobby;
    uint32_t result = 0;

    if (ctx == 0) {
        return 0;
    }

    uint32_t field_0x010 = ctx->needs_redraw;
    uint32_t field_0x06c = ctx->count;
    uint32_t i = 0;

    if (field_0x010 == 0) {
        struct Obj45cc50 **group_ptr = ctx->children;

        while (1) {
            if (field_0x06c <= i) {
                break;
            }

            struct Obj45cc50 *group = *group_ptr;
            uint32_t field_0x09c = group->needs_redraw;
            uint32_t field_0x0e4 = group->count;

            if (field_0x09c == 0) {
                void **inner_ptr = group->children;
                uint32_t j = 0;

                while (1) {
                    if (field_0x0e4 <= j) {
                        break;
                    }

                    void *inner_entry = *inner_ptr;
                    j++;
                    inner_ptr++;
                    uint32_t field_0x03c = ((struct Weapon *)inner_entry)->count;
                    result = field_0x03c;

                    if (field_0x03c != 0) {
                        break;
                    }
                }
            } else {
                result = field_0x09c;
            }

            i++;
            group_ptr++;

            if (result != 0) {
                break;
            }
        }
    } else {
        result = field_0x010;
    }

    ctx->needs_redraw = result;
    return result;
}
