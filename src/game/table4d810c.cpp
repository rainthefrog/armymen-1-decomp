#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"

/* 0x4025a0 */
void Audio_StopAndFreeAll(void)
{
    if (g_audioOpen == 0)
        return;
    for (uint32_t i = 0; i < g_activeSoundCount; i++) {
        struct ActiveSound *r = &g_activeSounds[i];
        if (r->handle == -1)
            continue;
        uint8_t flags = (uint8_t)r->play_flags;
        if ((flags & 4) == 4) {
            ((struct ObjUntyped *)(r->handle))->Voice_Stop();
            ((struct ObjUntyped *)(r->handle))->Voice_FreeAndRemove();
        } else if ((flags & 8) == 8) {
            ((struct ObjUntyped *)(r->handle))->Music_Stop();
            ((struct ObjUntyped *)(r->handle))->Music_FreeAndRemove();
        } else if ((flags & 1) == 1) {
            ((struct ObjUntyped *)(r->handle))->Sfx_Stop();
            ((struct ObjUntyped *)(r->handle))->Sfx_Free();
            ((struct ObjUntyped *)(r->handle))->Audio_RemoveActiveSound();
        }
    }
}
