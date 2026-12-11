#include "game.h"
#include "army.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x441dd0 */
AM_THISCALL uint32_t Army_SetDword1OfArmy0IfArgIs1_441dd0(int32_t x)
{
    AM_TRACE(0x441dd0);
    return Army_SetDwordAt4f9194(0, 1, x == 1);
}

/* 0x441df0 */
AM_THISCALL uint32_t Army_SetDword2OfArmy0IfArgIs1_441df0(int32_t x)
{
    AM_TRACE(0x441df0);
    return Army_SetDwordAt4f9194(0, 2, x == 1);
}

/* 0x441e20 */
AM_THISCALL uint32_t Army_SetDword3OfArmy0IfArgIs1_441e20(int32_t x)
{
    AM_TRACE(0x441e20);
    return Army_SetDwordAt4f9194(0, 3, x == 1);
}
