#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/126_misc_464bd0.h"

/* 0x464bd0 */
uint32_t ObjUntyped::Obj_SetG2cAndRestoreFlag1EntriesVolume_464bd0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x464bd0);
    struct Obj45cc50 *group;
    struct Obj6a5050 *object;
    struct Obj6a5050 *self = (struct Obj6a5050 *)arg_1;

    g_game->sfx_enabled = 1;
    Table4d8108_RestoreFlag1EntriesVolume();
    group = g_lobby->children[1];
    object = (struct Obj6a5050 *)group->children[1];
    group->needs_redraw = 1;
    Obj6a5050_SetState(object, 0);
    object->needs_redraw = 1;
    self->flags |= 0x800;
    self->needs_redraw = 1;
    return 1;
}

/* 0x464c20 */
uint32_t Obj6a5050::Obj_ClearG2cAndMuteFlag1Entries_464c20(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x464c20);
    g_game->sfx_enabled = 0;
    Table4d8108_MuteFlag1Entries();

    struct Obj45cc50 *group = g_lobby->children[1];
    struct Obj6a5050 *obj = (struct Obj6a5050 *)group->children[0];
    group->needs_redraw = 1;
    Obj6a5050_SetState(obj, 0);
    obj->needs_redraw = 1;

    self->flags |= 0x800;
    self->needs_redraw = 1;
    return 1;
}
