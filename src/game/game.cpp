#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "orig.h"

/* 0x423b10 */
AM_THISCALL void Game_Destruct(struct Game *game)
{
    AM_TRACE(0x423b10);
    CString_Destruct(&game->string_5c);
    CString_Destruct(&game->map_name);
}
