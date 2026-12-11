#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "game_decls.h"

/* 0x423b10 */
void Game::Game_Destruct(void)
{
    struct Game * game = this;
    ((struct ObjUntyped *)(&game->string_5c))->CString_Destruct();
    ((struct ObjUntyped *)(&game->map_name))->CString_Destruct();
}
