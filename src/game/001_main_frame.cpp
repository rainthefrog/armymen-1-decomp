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

/* 0x401700 */
uint32_t AM_STDCALL CMainFrame_401700(uint32_t arg_1)
{
    return 4;
}

/* 0x401710 */
uint32_t AM_STDCALL Mem_OperatorDeleteStdcall(uint32_t arg_1)
{
    return lib_operator_delete(arg_1);
}

/* 0x401720 */
void CMainFrame::CMainFrame_401720(void)
{
    struct CMainFrame * self_ = this;
    (void)self_;
}

/* 0x401730 */
uint32_t AM_STDCALL CMainFrame_401730(uint32_t arg_1)
{
    return 0x4;
}
