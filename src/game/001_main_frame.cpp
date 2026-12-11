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

#include "hybrid/001_main_frame.h"

/* 0x401700 */
uint32_t AM_STDCALL CMainFrame_401700(uint32_t arg_1)
{
    AM_TRACE(0x401700);
    return 4;
}

/* 0x401710 */
uint32_t AM_STDCALL Mem_OperatorDeleteStdcall(uint32_t arg_1)
{
    AM_TRACE(0x401710);
    return lib_operator_delete(arg_1);
}

/* 0x401720 */
void CMainFrame::CMainFrame_401720(void)
{
    struct CMainFrame * self_ = this;
    AM_TRACE(0x401720);
    (void)self_;
}

/* 0x401730 */
uint32_t AM_STDCALL CMainFrame_401730(uint32_t arg_1)
{
    AM_TRACE(0x401730);
    return 0x4;
}
