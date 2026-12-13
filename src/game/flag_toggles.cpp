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
    uint8_t previous_flag = g_suppressPrimarySargeSighting;
    uint8_t toggled_flag = (previous_flag == 0);
    g_suppressPrimarySargeSighting = toggled_flag;
    return 0;
}

/* 0x45bbe0 */
uint32_t Flag6975d8_Toggle(void)
{
    uint8_t previous_flag = g_allahMode;
    uint8_t toggled_flag = (previous_flag == 0);
    g_allahMode = toggled_flag;
    return 0;
}
