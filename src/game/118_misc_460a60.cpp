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

#include "hybrid/118_misc_460a60.h"

/* 0x460a60 */
uint32_t fn_460a60(void)
{
    AM_TRACE(0x460a60);
    return (uint32_t)s_4d0028;
}

/* 0x460a90 */
uint32_t fn_460a90(void)
{
    AM_TRACE(0x460a90);
    return (uint32_t)s_4cffbc;
}
