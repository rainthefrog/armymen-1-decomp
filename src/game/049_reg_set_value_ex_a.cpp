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

#include "hybrid/049_reg_set_value_ex_a.h"

/* 0x427860 */
uint32_t NetConnection::RegSetValueExA_Succeeded_427860(uint32_t a, uint32_t b, uint32_t c)
{
    struct NetConnection * obj = this;
    AM_TRACE(0x427860);
    return wrap_RegSetValueExA_4324d0((void *)(uintptr_t)obj->registry_key_handle, (char *)(uintptr_t)a,
                                      (void *)(uintptr_t)b, c) == 0;
}

/* 0x427890 */
uint32_t NetConnection::RegSetValueExA_Succeeded(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    struct NetConnection * arg_1 = this;
    AM_TRACE(0x427890);
    uint32_t eax;
    uint32_t edx;
    uint32_t ecx;

    eax = arg_2;
    edx = arg_3;
    ecx = arg_1->registry_key_handle;

    return wrap_RegSetValueExA_4324f0((void *)(ecx), (char *)(eax), (void *)(edx), arg_4) == 0;
}

/* 0x4278c0 */
uint32_t NetConnection::CheckRegValue(uint32_t a, uint32_t b, uint32_t c)
{
    struct NetConnection * obj = this;
    AM_TRACE(0x4278c0);
    return wrap_RegQueryValueExA((void *)(uintptr_t)obj->registry_key_handle, (char *)(uintptr_t)a,
                                 (void *)(uintptr_t)b, (void *)(uintptr_t)c) == 0;
}
