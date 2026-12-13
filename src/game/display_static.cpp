#include <windows.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x4278f0 */
uint32_t Display_InitStatic(void)
{
    Display_GetStaticMode();
    return Display_RegisterExitDestructor();
}

/* 0x427900 */
uint32_t Display_GetStaticMode(void)
{
    return ((struct ObjUntyped *)(g_displayModeStorage))->Display_ReturnModeAddress();
}

/* 0x427910 */
int Display_RegisterExitDestructor(void)
{
    return crt_atexit((am_fn_void)Display_DestroyStatic);
}

/* 0x427920 */
uint32_t Display_DestroyStatic(void)
{
    return 0;
}

/* 0x427930 */
uint32_t ObjUntyped::Display_ReturnModeAddress(void)
{
    uint32_t display_mode = (uint32_t)this;
    return display_mode;
}

/* 0x427950 */
void DisplayMode::Display_SetFullscreen(int32_t value)
{
    struct DisplayMode * display_mode = this;
    display_mode->fullscreen = value;
}
