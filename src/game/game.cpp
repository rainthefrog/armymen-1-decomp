#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "game_decls.h"

/* 0x423b10 */
void Game::Game_Destroy(void)
{
    struct Game * game = this;
    ((struct ObjUntyped *)(&game->rule_filename))->CString_Destruct();
    ((struct ObjUntyped *)(&game->map_filename))->CString_Destruct();
}
