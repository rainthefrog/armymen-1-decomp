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

/* 0x427860 */
uint32_t NetConnection::Registry_WriteSetting(uint32_t registry_name, uint32_t setting_buffer, uint32_t buffer_size)
{
    struct NetConnection * connection = this;
    return Registry_WriteString((void *)(uintptr_t)connection->registry_key, (char *)(uintptr_t)registry_name,
                                      (void *)(uintptr_t)setting_buffer, buffer_size) == 0;
}

/* 0x427890 */
uint32_t NetConnection::Registry_WriteRecord(uint32_t registry_name, uint32_t record_buffer, uint32_t buffer_size)
{
    struct NetConnection * connection = this;
    uint32_t name_pointer;
    uint32_t record_pointer;
    uint32_t ecx;

    name_pointer = registry_name;
    record_pointer = record_buffer;
    ecx = connection->registry_key;

    return Registry_SetString((void *)(ecx), (char *)(name_pointer), (void *)(record_pointer), buffer_size) == 0;
}

/* 0x4278c0 */
uint32_t NetConnection::Registry_ReadValue(uint32_t registry_name, uint32_t read_buffer, uint32_t size_pointer)
{
    struct NetConnection * connection = this;
    return Registry_QueryValue((void *)(uintptr_t)connection->registry_key, (char *)(uintptr_t)registry_name,
                                 (void *)(uintptr_t)read_buffer, (void *)(uintptr_t)size_pointer) == 0;
}
