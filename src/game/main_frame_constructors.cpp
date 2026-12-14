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
uint32_t AM_STDCALL VtableStub_ReturnFourSlot08(uint32_t unused_arg_1)
{
    return 4;
}

/* 0x401710 */
uint32_t AM_STDCALL Memory_Delete(uint32_t allocation)
{
    return lib_operator_delete(allocation);
}

/* 0x401720 */
void CMainFrame::VtableStub_NopSlot0c(void)
{
    struct CMainFrame * frame = this;
    (void)frame;
}

/* 0x401730 */
uint32_t AM_STDCALL VtableStub_ReturnFourSlot10(uint32_t unused_arg_1)
{
    return 0x4;
}
