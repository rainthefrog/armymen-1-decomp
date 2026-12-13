#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x46a5a0 */
uint32_t ObjUntyped::Audio_SetVoiceStartAudible(void)
{
    uint32_t voice_start_audible = (uint32_t)this;
    g_voiceStartAudible = voice_start_audible;
    return 0;
}

/* 0x46a5b0 */
uint32_t Audio_GetVoiceStartAudible(void)
{
    return g_voiceStartAudible;
}

/* 0x46a5c0 */
uint32_t Audio_ToggleVoiceStartAudible(void)
{
    g_voiceStartAudible ^= 1;
    return 0;
}

/* 0x46a5d0 */
uint32_t Audio_ReturnZero(void)
{
    return 0;
}
