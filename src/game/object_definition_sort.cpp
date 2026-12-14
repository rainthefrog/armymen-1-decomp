#include <windows.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x421440 */
uint32_t Keywords_ClearDefinitions(void)
{
    uint32_t *clear_cursor = (uint32_t *)g_keywordStorageFirstWordAddress;
    uint32_t words_remaining = 0x1b05;
    while (words_remaining != 0) {
        *clear_cursor = 0;
        clear_cursor = clear_cursor + 1;
        words_remaining = words_remaining - 1;
    }
    g_variantDefinitionCount = 0;
    g_defaultDefinitionCount = 0;
    return 0;
}

/* 0x421460 */
uint32_t ObjUntyped::ObjectDefinition_FindNextStage(void)
{
    void * definition = (void *)this;
    uintptr_t definition_address = (uintptr_t)definition;
    uintptr_t last_pair_address;
    struct AiKeyEntry *entry;

    if (definition_address > (uintptr_t)g_variantDefinitionsAddress) {
        last_pair_address = (uintptr_t)g_variantDefinitionsBeforeFirst + (uintptr_t)g_variantDefinitionCount * 20U;
        if (definition_address <= last_pair_address) {
            entry = (struct AiKeyEntry *)definition;
            if (entry->category_key == entry[1].category_key &&
                entry->variant_key == entry[1].variant_key)
                return (uint32_t)(uintptr_t)&entry[1];
        }
    }

    if (definition_address > (uintptr_t)g_defaultDefinitions) {
        last_pair_address = (uintptr_t)g_defaultDefinitionsBeforeFirst + (uintptr_t)g_defaultDefinitionCount * 20U;
        if (definition_address <= last_pair_address) {
            entry = (struct AiKeyEntry *)definition;
            if (entry->category_key == entry[1].category_key &&
                entry->variant_key == entry[1].variant_key)
                return (uint32_t)(uintptr_t)&entry[1];
        }
    }

    return 0;
}

/* 0x4214d0 */
struct AiKeyEntry * AM_FASTCALL ObjectDefinition_FindByKey(int32_t key_part1, int32_t key_part2, int32_t key_part3)
{
    int32_t variant_search_key;
    int32_t default_search_key;
    int32_t lower_bound;
    int32_t upper_bound;

    variant_search_key = (((key_part1 << 10) + key_part2) << 5) + key_part3;
    if (key_part2 != 0) {
        struct AiKeyEntry *tbl1 = (struct AiKeyEntry *)g_variantDefinitionsAddress;
        lower_bound = 0;
        upper_bound = (int32_t)g_variantDefinitionCount;
        while (lower_bound < upper_bound) {
            int32_t middle_index = ((upper_bound - lower_bound) >> 1) + lower_bound;
            struct AiKeyEntry *e = &tbl1[middle_index];
            int32_t entry_key = ((((int32_t)e->category_key << 10) + (int32_t)e->variant_key) << 5) +
                          (int32_t)e->stage_index;
            if (entry_key == variant_search_key) {
                return e;
            }
            if (entry_key < variant_search_key) {
                lower_bound = middle_index + 1;
            } else {
                upper_bound = middle_index;
            }
        }
    }

    default_search_key = (key_part1 << 15) + key_part3;
    {
        struct AiKeyEntry *tbl2 = (struct AiKeyEntry *)g_defaultDefinitions;
        lower_bound = 0;
        upper_bound = (int32_t)g_defaultDefinitionCount;
        while (lower_bound < upper_bound) {
            int32_t middle_index = ((upper_bound - lower_bound) >> 1) + lower_bound;
            struct AiKeyEntry *e = &tbl2[middle_index];
            int32_t entry_key = ((int32_t)e->category_key << 15) + (int32_t)e->stage_index;
            if (entry_key == default_search_key) {
                return e;
            }
            if (entry_key < default_search_key) {
                lower_bound = middle_index + 1;
            } else {
                upper_bound = middle_index;
            }
        }
    }
    return NULL;
}

/* 0x4215a0 */
uint32_t AM_FASTCALL ObjectDefinition_SwapEntries(void *first_entry, void *second_entry)
{
    uint32_t saved_words[5];
    uint32_t *first_source = (uint32_t *)first_entry;
    uint32_t *second_source = (uint32_t *)second_entry;
    uint32_t *first_destination = (uint32_t *)first_entry;
    uint32_t *second_destination = (uint32_t *)second_entry;

    for (int i = 0; i < 5; i++) {
        saved_words[i] = first_source[i];
    }

    for (int i = 0; i < 5; i++) {
        first_destination[i] = second_source[i];
    }

    for (int i = 0; i < 5; i++) {
        second_destination[i] = saved_words[i];
    }

    return 0;
}

/* 0x4215e0 */
uint32_t ObjectDefinition_SortVariants(void)
{

    for (;;) {
        const uint32_t *count_address = &g_variantDefinitionCount;
        uint32_t definition_count = *count_address;
        if ((int32_t)definition_count < 1) {
            return definition_count;
        }

        int32_t target_key = (((int32_t)(int16_t)g_variantDefinitions << 10) +
                              (int32_t)(int16_t)g_firstVariantKey) << 5;
        target_key += (int32_t)(int16_t)g_firstVariantStage;
        struct AiKeyEntry *target = (struct AiKeyEntry *)g_variantDefinitionsAddress;
        uint32_t swapped = 0;

        int32_t pair_count = (int32_t)(definition_count - 1);
        if (pair_count > 0) {
            struct AiKeyEntry *entry = (struct AiKeyEntry *)g_secondVariantDefinition;
            for (int32_t i = 0; i < pair_count; i++, entry++) {
                int32_t entry_key = (((int32_t)entry->category_key << 10) +
                                     (int32_t)entry->variant_key) << 5;
                entry_key += (int32_t)entry->stage_index;

                if (target_key <= entry_key) {
                    target = entry;
                    target_key = entry_key;
                } else {
                    ObjectDefinition_SwapEntries(target, entry);
                    swapped = 1;
                }
            }
        }

        if (swapped == 0) {
            return g_variantDefinitionCount;
        }
    }
}

/* 0x421670 */
void ObjectDefinition_SortDefaults(void)
{
    struct AiKeyEntry *best;
    struct AiKeyEntry *entry;
    int32_t reference_key;
    int32_t entry_key;
    uint32_t definition_count;
    uint32_t swapped;
    int32_t pair_index;

    definition_count = g_defaultDefinitionCount;
    if ((int32_t)definition_count < 1)
        return;

    for (;;) {
        best = (struct AiKeyEntry *)g_defaultDefinitions;
        reference_key = ((((int32_t)best->category_key * 1024) + (int32_t)best->variant_key) * 32)
                  + (int32_t)best->stage_index;
        swapped = 0;

        if ((int32_t)(definition_count - 1u) > 0) {
            pair_index = 0;
            entry = (struct AiKeyEntry *)g_secondDefaultDefinition;
            do {
                entry_key = ((((int32_t)entry->category_key * 1024) + (int32_t)entry->variant_key) * 32)
                            + (int32_t)entry->stage_index;
                if (reference_key <= entry_key) {
                    best = entry;
                    reference_key = entry_key;
                } else {
                    ObjectDefinition_SwapEntries(best, entry);
                    swapped = 1;
                }
                pair_index++;
                entry++;
                definition_count = g_defaultDefinitionCount;
            } while (pair_index < (int32_t)(definition_count - 1u));
        }

        if (swapped == 0)
            break;
    }
}

/* 0x421700 */
uint32_t ObjectDefinition_SortAndProbeStages(void)
{
    struct AiKeyEntry *rec;
    int32_t definition_index;
    uint32_t probe_result;

    ObjectDefinition_SortVariants();
    ObjectDefinition_SortDefaults();

    rec = (struct AiKeyEntry *)g_variantDefinitionsAddress;
    definition_index = 0;
    if ((int32_t)(g_variantDefinitionCount - 1) > 0) {
        do {
            if ((int32_t)rec->stage_index > 1) {
                ObjectDefinition_FindByKey((int32_t)rec->category_key, (int32_t)rec->variant_key, 0);
                ObjectDefinition_FindByKey((int32_t)rec->category_key, (int32_t)rec->variant_key,
                          (int32_t)rec->stage_index - 1);
            }
            rec++;
            definition_index++;
        } while (definition_index < (int32_t)(g_variantDefinitionCount - 1));
    }

    rec = (struct AiKeyEntry *)g_defaultDefinitions;
    definition_index = 0;
    probe_result = g_defaultDefinitionCount - 1;
    if ((int32_t)probe_result > 0) {
        do {
            if ((int32_t)rec->stage_index > 1) {
                ObjectDefinition_FindByKey((int32_t)rec->category_key, (int32_t)rec->variant_key, 0);
                probe_result = (uint32_t)(uintptr_t)ObjectDefinition_FindByKey((int32_t)rec->category_key,
                                                     (int32_t)rec->variant_key,
                                                     (int32_t)rec->stage_index - 1);
            }
            rec++;
            definition_index++;
        } while (definition_index < (int32_t)(g_defaultDefinitionCount - 1));
    }

    return probe_result;
}

/* 0x4217b0 */
uint32_t ObjUntyped::Keywords_LoadDefault(void)
{
    uint32_t drive_context = (uint32_t)this;
    const char *filename_source;
    char *filename_destination;
    uint32_t filename_length;
    uint32_t resource_handle;
    uint32_t loaded_resource;
    uint32_t input_result;

    g_lineIndex = 0xffffffff;
    filename_source = g_defaultFilename;
    filename_length = 0;
    do {
        filename_length++;
    } while (filename_source[filename_length - 1] != '\0');

    filename_destination = g_aiFilename;
    while (filename_length != 0) {
        *filename_destination++ = *filename_source++;
        filename_length--;
    }

    g_inputFile = 0;
    g_lineBufferFirstByte = 0;
    g_inputResource = 0;
    resource_handle = (uint32_t)(uintptr_t)imp_FindResourceA(NULL, g_aiFilename, RT_RCDATA);
    g_inputResource = resource_handle;
    if (resource_handle != 0) {
        loaded_resource = (uint32_t)(uintptr_t)imp_LoadResource(NULL, (HRSRC)(uintptr_t)resource_handle);
        input_result = (uint32_t)(uintptr_t)imp_LockResource((HGLOBAL)(uintptr_t)loaded_resource);
        g_resourceBase = input_result;
        if (input_result == 0) {
            goto	cleanup;
        }
        g_resourceSource = input_result;
        Keywords_DispatchLines();
    } else {
        ((struct ObjUntyped *)((int32_t)drive_context))->DriveManager_ChdirDotThenPath();
        input_result = (uint32_t)(uintptr_t)lib_fopen((uint32_t)(uintptr_t)g_aiFilename,
                                                (uint32_t)(uintptr_t)g_textReadModeRt);
        g_inputFile = input_result;
        if (input_result != 0) {
            Keywords_DispatchLines();
        }
    }

cleanup:
    if (g_inputResource == 0) {
        if (g_inputFile != 0) {
            lib_fclose((int32_t)g_inputFile);
        }
        g_inputFile = 0;
    }
    if (g_inputResource != 0) {
        g_inputResource = 0;
    }
    return Keywords_Nop();
}

/* 0x4218a0 */
void ObjUntyped::Keywords_LoadInput(void)
{
    const char * input_filename = (const char *)this;
    char saved_filename[252];
    if (g_campaignsLoaded != 0)
        Campaign_FreeRecords();
    if ((int32_t)g_campaignCount == -1)
        Progress_MarkCampaignsAndScenarios();
    g_lineIndex = (uint32_t)-1;
    strcpy(saved_filename, g_aiFilename);
    g_inputFile = 0;
    strcpy(g_aiFilename, input_filename);
    g_lineBufferFirstByte = 0;
    g_inputResource = 0;
    g_campaignCount = 0;
    g_activeScenarioCount = 0;
    HRSRC resource_handle = imp_FindResourceA(NULL, input_filename, RT_RCDATA);
    g_inputResource = (uint32_t)resource_handle;
    int input_ready = 0;
    if (resource_handle != NULL) {
        void *resource_source = imp_LockResource(imp_LoadResource(NULL, resource_handle));
        g_resourceBase = (uint32_t)resource_source;
        if (resource_source != NULL) {
            g_resourceSource = (uint32_t)resource_source;
            input_ready = 1;
        }
    } else {
        g_inputFile = lib_fopen((uint32_t)input_filename, (uint32_t)g_textReadModeRt);
        input_ready = g_inputFile != 0;
    }
    if (input_ready) {
        Keywords_DispatchLines();
        strcpy(g_aiFilename, saved_filename);
        Progress_ResolveGameSelection();
        Progress_LoadPlayer();
        g_campaignsLoaded = 1;
    }
    if (g_inputResource == 0) {
        if (g_inputFile != 0)
            lib_fclose((int32_t)g_inputFile);
        g_inputFile = 0;
    }
    if (g_inputResource != 0)
        g_inputResource = 0;
    Keywords_Nop();
}

/* 0x421a00 */
uint32_t Campaign_FreeRecords(void)
{

    volatile uint32_t *count_address = &g_campaignCount;
    uint32_t campaign_count = *count_address;
    uint32_t campaign_index = 0;

    if ((int32_t)campaign_count > 0) {
        struct AiDefaultRecord **entry = g_campaignRecords;
        do {
            lib_free(*entry);
            campaign_count = *count_address;
            *entry = 0;
            ++campaign_index;
            ++entry;
        } while ((int32_t)campaign_index < (int32_t)campaign_count);
    }

    g_campaignCount = 0;
    return campaign_count;
}

/* 0x421a40 */
uint32_t Keywords_DispatchLines(void)
{
    uint32_t end_of_input;

    end_of_input = 0;
    g_recordMode = 0xffffffff;
    do {
        if (Keywords_ReadLine() == 0) {
            end_of_input = 1;
        } else {
            struct KeywordEntry *rec = (struct KeywordEntry *)(uintptr_t)Keywords_FindEntry();

            if (rec != NULL && rec->callback != NULL) {
                rec->callback(rec->argument);
            }
        }
    } while (end_of_input == 0);
    return ObjectDefinition_SortAndProbeStages();
}
