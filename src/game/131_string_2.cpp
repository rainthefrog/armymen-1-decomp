#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/131_string_2.h"

/* 0x468560 */
AM_THISCALL uint32_t Lobby_ParseRuleFile(char *path)
{
    AM_TRACE(0x468560);
    uint32_t result;
    result = 1;
    char name[0x20];
    char directory[0x40];
    char line[0x20];
    struct CrtFile *file;
    int *checksum;
    uint32_t value;

    g_game->rule_file_checksum = 0;
    g_6a5948 = 0;
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);
    if (*path == '\0')
        return 2;

    file = (struct CrtFile *)(uintptr_t)lib_fopen((uint32_t)(uintptr_t)path,
                                                 (uint32_t)(uintptr_t)a_4b283c);
    if (file == NULL)
        return 2;

    if (lib_fgets((char *)&g_6a5948, 0x100, file) == NULL)
        goto	done;
    String_StripTrailingNewline((char *)&g_6a5948);

    if (lib_fgets(name, sizeof(name), file) == NULL)
        goto	done;
    String_StripTrailingNewline(name);
    if (g_game->net_role == 1)
        CString_AssignSz(&g_game->map_name, name);

    if (lib_fgets(directory, sizeof(directory), file) == NULL)
        goto	done;
    String_StripTrailingNewline(directory);
    result = 0;

    DriveManager_ChdirDotThenPath(0);
    checksum = &g_game->rule_file_checksum;
    value = File_ComputeDwordXorChecksum((uint32_t)(uintptr_t)g_4bd2a0_name);
    *checksum ^= value;

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)directory);
    checksum = &g_game->rule_file_checksum;
    value = File_ComputeDwordXorChecksum((uint32_t)(uintptr_t)g_4bd2a0_name);
    *checksum ^= value;
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);

    if (lib_fgets((char *)&g_6a5920, 0x20, file) == NULL)
        goto	done;
    String_StripTrailingNewline((char *)&g_6a5920);

    if (lib_fgets(a_4e3648, 0x40, file) == NULL)
        goto	done;
    String_StripTrailingNewline(a_4e3648);

    line[0] = '\0';
    for (int32_t slot = 0; lib_fgets(line, sizeof(line), file) != NULL; ++slot) {
        String_StripTrailingNewline(line);
        StrSlots_Set_40e730(line, slot);
        checksum = &g_game->rule_file_checksum;
        value = File_ChecksumOfNamePlus_1txt(line);
        *checksum ^= value;
        line[0] = '\0';
    }

done:
    if (g_obj_4b4188->is_host != 0)
        g_game->expected_rule_file_checksum = g_game->rule_file_checksum;
    lib_fclose((int32_t)(uintptr_t)file);
    return result;
}

/* 0x468760 */
uint32_t fn_468760(void)
{
    AM_TRACE(0x468760);
    return 0;
}

/* 0x468770 */
uint32_t fn_468770(void)
{
    AM_TRACE(0x468770);
    return 0;
}

/* 0x468780 */
uint32_t fn_468780(void)
{
    AM_TRACE(0x468780);
    return 0;
}

/* 0x468790 */
AM_FASTCALL uint32_t String_CopyTruncateAtFirstDot(char *dest, char *src)
{
    AM_TRACE(0x468790);
    size_t length = 0;
    while (src[length] != '\0')
        length++;
    length++;
    memcpy(dest, src, length);
    char *dot = (char *)(uintptr_t)lib_strchr((void *)dest, '.');
    *dot = '\0';
    return (uint32_t)(uintptr_t)dot;
}

/* 0x4687d0 */
AM_THISCALL uint32_t String_StripTrailingNewline(char * arg_1)
{
    AM_TRACE(0x4687d0);
    char *edi = arg_1;
    uint32_t ecx = 0xffffffff;
    uint8_t al;

    do {
        if (ecx == 0) break;
        ecx--;
        al = *edi;
        edi++;
    } while (al != 0);

    uint32_t idx = ~ecx - 2;

    if (arg_1[idx] == 0x0a) {
        arg_1[idx] = 0x00;
    }

    return 0;
}
