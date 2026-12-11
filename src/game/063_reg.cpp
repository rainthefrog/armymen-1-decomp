#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/063_reg.h"

/* 0x4324d0 */
uint32_t AM_FASTCALL wrap_RegSetValueExA_4324d0(void *hkey, char *name, void *data, uint32_t size)
{
    AM_TRACE(0x4324d0);
    return (uint32_t)imp_RegSetValueExA((HKEY)hkey, name, 0, REG_SZ, (const BYTE *)data, size);
}

/* 0x4324f0 */
uint32_t AM_FASTCALL wrap_RegSetValueExA_4324f0(void *hKey, char *lpValueName, void *lpData, uint32_t cbData)
{
    AM_TRACE(0x4324f0);
    return (uint32_t)imp_RegSetValueExA((HKEY)hKey, (LPCSTR)lpValueName, 0, REG_SZ, (const BYTE *)lpData, (DWORD)cbData);
}

/* 0x432510 */
uint32_t AM_FASTCALL wrap_RegQueryValueExA(void *hkey, char *name, void *data, void *size)
{
    AM_TRACE(0x432510);
    return (uint32_t)imp_RegQueryValueExA((HKEY)hkey, name, NULL, (LPDWORD)(void *)&size, (LPBYTE)data,
                                          (LPDWORD)size);
}
