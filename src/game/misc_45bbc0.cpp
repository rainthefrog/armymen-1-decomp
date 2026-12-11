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

/* 0x45bbc0 */
uint32_t Flag6975d0_Toggle(void)
{
    uint8_t cl = g_6975d0;
    uint8_t al = (cl == 0);
    g_6975d0 = al;
    return 0;
}

/* 0x45bbe0 */
uint32_t Flag6975d8_Toggle(void)
{
    uint8_t cl = g_flipAllahMode;
    uint8_t al = (cl == 0);
    g_flipAllahMode = al;
    return 0;
}
