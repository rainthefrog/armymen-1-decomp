#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x4324d0 */
uint32_t AM_FASTCALL Registry_WriteString(void *registry_key, char *value_name, void *string_bytes, uint32_t byte_count)
{
    return (uint32_t)imp_RegSetValueExA((HKEY)registry_key, value_name, 0, REG_SZ, (const BYTE *)string_bytes, byte_count);
}

/* 0x4324f0 */
uint32_t AM_FASTCALL Registry_SetString(void *registry_key, char *value_name, void *string_bytes, uint32_t byte_count)
{
    return (uint32_t)imp_RegSetValueExA((HKEY)registry_key, (LPCSTR)value_name, 0, REG_SZ, (const BYTE *)string_bytes, (DWORD)byte_count);
}

/* 0x432510 */
uint32_t AM_FASTCALL Registry_QueryValue(void *registry_key, char *value_name, void *output_buffer, void *size_out)
{
    return (uint32_t)imp_RegQueryValueExA((HKEY)registry_key, value_name, NULL, (LPDWORD)(void *)&size_out, (LPBYTE)output_buffer,
                                          (LPDWORD)size_out);
}
