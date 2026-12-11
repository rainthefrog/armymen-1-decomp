#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"

/* 0x4025a0 */
void Table4d8108_StopAndReleaseEntriesByCategory(void)
{
    AM_TRACE(0x4025a0);
    if (g_audioOpen == 0)
        return;
    for (uint32_t i = 0; i < g_4e2140; i++) {
        struct AudioEntry *r = &g_4d8108_table[i];
        if (r->field_0x004 == -1)
            continue;
        uint8_t flags = (uint8_t)r->field_0x008;
        if ((flags & 4) == 4) {
            ((struct ObjUntyped *)(r->field_0x004))->Timer_KillEvent_469320();
            ((struct ObjUntyped *)(r->field_0x004))->Timer_KillEventByIdAndCall402b40();
        } else if ((flags & 8) == 8) {
            ((struct ObjUntyped *)(r->field_0x004))->Timer_KillEntryTimerById_411530();
            ((struct ObjUntyped *)(r->field_0x004))->Audio_FreeTimerAndClearEntryById();
        } else if ((flags & 1) == 1) {
            ((struct ObjUntyped *)(r->field_0x004))->Audio_StopEntryByKey_40f7f0();
            ((struct ObjUntyped *)(r->field_0x004))->Table4e3ac8_ReleaseEntry();
            ((struct ObjUntyped *)(r->field_0x004))->Table4d8108_ClearEntryById();
        }
    }
}
