#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x468560 */
uint32_t ObjUntyped::Lobby_ParseRuleFile(void)
{
    char * rule_filename = (char *)this;
    uint32_t parse_status;
    parse_status = 1;
    char name[0x20];
    char script_directory[0x40];
    char script_name[0x20];
    struct FileStream *file;
    int *rule_checksum_ptr;
    uint32_t file_checksum;

    g_game->rule_checksum = 0;
    g_ruleDescriptionStart = 0;
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    if (*rule_filename == '\0')
        return 2;

    file = (struct FileStream *)(uintptr_t)lib_fopen((uint32_t)(uintptr_t)rule_filename,
                                                 (uint32_t)(uintptr_t)g_textReadMode);
    if (file == NULL)
        return 2;

    if (lib_fgets((char *)&g_ruleDescriptionStart, 0x100, file) == NULL)
        goto	done;
    ((struct ObjUntyped *)((char *)&g_ruleDescriptionStart))->String_StripTrailingNewline();

    if (lib_fgets(name, sizeof(name), file) == NULL)
        goto	done;
    ((struct ObjUntyped *)(name))->String_StripTrailingNewline();
    if (g_game->network_role == 1)
        ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(name);

    if (lib_fgets(script_directory, sizeof(script_directory), file) == NULL)
        goto	done;
    ((struct ObjUntyped *)(script_directory))->String_StripTrailingNewline();
    parse_status = 0;

    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
    rule_checksum_ptr = &g_game->rule_checksum;
    file_checksum = ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_aiFilename))->File_ComputeXorChecksum();
    *rule_checksum_ptr ^= file_checksum;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)script_directory))->DriveManager_ChdirDotThenPath();
    rule_checksum_ptr = &g_game->rule_checksum;
    file_checksum = ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_aiFilename))->File_ComputeXorChecksum();
    *rule_checksum_ptr ^= file_checksum;
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();

    if (lib_fgets((char *)&g_ruleFourthLine, 0x20, file) == NULL)
        goto	done;
    ((struct ObjUntyped *)((char *)&g_ruleFourthLine))->String_StripTrailingNewline();

    if (lib_fgets(g_ruleBriefingImageName, 0x40, file) == NULL)
        goto	done;
    ((struct ObjUntyped *)(g_ruleBriefingImageName))->String_StripTrailingNewline();

    script_name[0] = '\0';
    for (int32_t slot = 0; lib_fgets(script_name, sizeof(script_name), file) != NULL; ++slot) {
        ((struct ObjUntyped *)(script_name))->String_StripTrailingNewline();
        StringSlots_StoreString(script_name, slot);
        rule_checksum_ptr = &g_game->rule_checksum;
        file_checksum = ((struct ObjUntyped *)(script_name))->File_ChecksumTextVariant();
        *rule_checksum_ptr ^= file_checksum;
        script_name[0] = '\0';
    }

done:
    if (g_netConnection->is_host != 0)
        g_game->expected_rule_checksum = g_game->rule_checksum;
    lib_fclose((int32_t)(uintptr_t)file);
    return parse_status;
}

/* 0x468760 */
uint32_t LobbyRules_ReturnZero(void)
{
    return 0;
}

/* 0x468770 */
uint32_t LobbyRules_Nop1(void)
{
    return 0;
}

/* 0x468780 */
uint32_t LobbyRules_Nop2(void)
{
    return 0;
}

/* 0x468790 */
uint32_t AM_FASTCALL String_CopyBeforeFirstDot(char *destination_name, char *source_name)
{
    size_t copy_size = 0;
    while (source_name[copy_size] != '\0')
        copy_size++;
    copy_size++;
    memcpy(destination_name, source_name, copy_size);
    char *first_dot = (char *)(uintptr_t)lib_strchr((void *)destination_name, '.');
    *first_dot = '\0';
    return (uint32_t)(uintptr_t)first_dot;
}

/* 0x4687d0 */
uint32_t ObjUntyped::String_StripTrailingNewline(void)
{
    char * text = (char *)this;
    char *text_cursor = text;
    uint32_t scan_remaining = 0xffffffff;
    uint8_t character;

    do {
        if (scan_remaining == 0) break;
        scan_remaining--;
        character = *text_cursor;
        text_cursor++;
    } while (character != 0);

    uint32_t last_character_index = ~scan_remaining - 2;

    if (text[last_character_index] == 0x0a) {
        text[last_character_index] = 0x00;
    }

    return 0;
}
