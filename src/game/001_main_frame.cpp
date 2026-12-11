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
AM_STDCALL uint32_t CMainFrame_401700(uint32_t arg_1)
{
    AM_TRACE(0x401700);
    return 4;
}

/* 0x401710 */
AM_STDCALL uint32_t Mem_OperatorDeleteStdcall(uint32_t arg_1)
{
    AM_TRACE(0x401710);
    return lib_operator_delete(arg_1);
}

/* 0x401720 */
AM_THISCALL void CMainFrame_401720(struct CMainFrame *this)
{
    AM_TRACE(0x401720);
    (void)this;
}

/* 0x401730 */
AM_STDCALL uint32_t CMainFrame_401730(uint32_t arg_1)
{
    AM_TRACE(0x401730);
    return 0x4;
}
