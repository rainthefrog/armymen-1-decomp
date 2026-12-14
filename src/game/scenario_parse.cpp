#include <windows.h>
#include <stddef.h>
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

struct ScenarioInput4210f0 {
    int8_t count;
    uint8_t unknown_0x001[3];
    struct ScenarioHeader entries[1];
};

/* 0x4210f0 */
int32_t AM_FASTCALL Scenario_ParseGroups(char *scenario_input, uint32_t cursor_arg)
{
    struct ScenarioInput4210f0 *input = (struct ScenarioInput4210f0 *)scenario_input;
    int32_t group_count = input->count;
    struct ScenarioGroup *records;
    uint8_t *input_cursor = (uint8_t *)(void *)input->entries;
    int32_t groups_left;

    records = (struct ScenarioGroup *)(uintptr_t)lib_malloc((uint32_t)(group_count * 7 * 16));
    g_scenarioGroups = records;
    g_scenarioGroupCount = (uint16_t)group_count;

    (void)cursor_arg;

    if (group_count <= 0)
        return group_count;

    groups_left = group_count;
    while (1) {
        struct ScenarioHeader header;
        struct ScenarioGroup *record;
        int32_t group_index;
        uint32_t army_index;

        header = *(const struct ScenarioHeader *)(const void *)input_cursor;
        input_cursor += sizeof(header);
        crt_strncmp((const char *)&header, g_scenarioTag, 8);

        if ((uint8_t)header.group_digit != 0)
            group_index = (int32_t)(int8_t)(uint8_t)header.group_digit - 0x31;
        else
            group_index = 0;

        record = &records[group_index];
        record->tag_prefix = header.tag_prefix;
        record->tag_suffix = header.tag_suffix;
        record->group_digit = header.group_digit;
        record->reserved = header.reserved;

        for (army_index = 0; army_index < ARMY_COUNT; ++army_index) {
            uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot((int32_t)army_index);
            int32_t bytes_consumed = Scenario_ParseArmyDeployments(&record->armies[army_slot], input_cursor);
            input_cursor += bytes_consumed;
        }

        groups_left--;
        if (groups_left == 0)
            break;
    }

    return group_count;
}

/* 0x421200 */
int32_t AM_FASTCALL Scenario_ParseArmyDeployments(struct ScenarioArmy *army_deployments, const uint8_t *input_cursor)
{
    uint32_t bytes_consumed = 8;
    uint8_t *army_bytes = (uint8_t *)army_deployments;
    int32_t n1, n2, n3, count, i;
    struct MissionDeployment *rec;
    uint32_t deployment_bytes;

    memset(army_deployments, 0, sizeof(*army_deployments));

    memcpy(&n1, input_cursor, sizeof(n1));
    input_cursor += 8;
    if (n1 > 0) {
        bytes_consumed += (uint32_t)n1 * 4;
        for (i = 0; i < n1; i++) {
            army_bytes[i] = input_cursor[0];
            input_cursor += 4;
        }
    }

    memcpy(&n2, input_cursor, sizeof(n2));
    input_cursor += 4;
    memcpy(&n3, input_cursor, sizeof(n3));
    input_cursor += 4;
    bytes_consumed += 8;
    if (n2 > 0) {
        bytes_consumed += (uint32_t)n2 * 4;
        for (i = 0; i < n2; i++) {
            army_bytes[offsetof(struct ScenarioArmy, vehicle_counts) + 1 + i] = input_cursor[0];
            input_cursor += 4;
        }
    }
    if (n3 > 0) {
        bytes_consumed += (uint32_t)n3 * 4;
        for (i = 0; i < n3; i++) {
            army_bytes[offsetof(struct ScenarioArmy, extra_counts) + 1 + i] = input_cursor[0];
            input_cursor += 4;
        }
    }

    memcpy(&count, input_cursor, sizeof(count));
    input_cursor += 4;
    bytes_consumed += 4;
    army_deployments->deployment_count = (int16_t)count;
    if (count == 0)
        return (int32_t)bytes_consumed;

    deployment_bytes = (uint32_t)count * sizeof(*rec);
    rec = (struct MissionDeployment *)(uintptr_t)lib_malloc(deployment_bytes);
    army_deployments->deployments = rec;
    if (rec == NULL)
        return 0;
    memset(rec, 0, deployment_bytes);

    for (i = 0; i < count; i++, rec++) {
        uint8_t unit_count;
        int8_t encoded_name_length;

        memcpy(&rec->type_flags, input_cursor, sizeof(rec->type_flags));
        input_cursor += 4;
        memcpy(&rec->position_x, input_cursor, sizeof(rec->position_x));
        input_cursor += 4;
        memcpy(&rec->position_y, input_cursor, sizeof(rec->position_y));
        input_cursor += 4;
        rec->angle = *input_cursor++;
        rec->deployed = *input_cursor++ == 0;
        unit_count = *input_cursor++;
        rec->trooper_count = unit_count;
        rec->skip_deploy = 0;
        rec->stored_position = g_emptyPosition;
        if (unit_count == 0)
            rec->trooper_count = 1;
        encoded_name_length = (int8_t)*input_cursor++;
        if (encoded_name_length != 0) {
            const char *name = (const char *)input_cursor;
            size_t name_bytes = strlen(name) + 1;

            memcpy(rec->unit_name, name, name_bytes);
            input_cursor += encoded_name_length;
            bytes_consumed += (uint32_t)encoded_name_length;
        } else {
            rec->unit_name[0] = 0;
        }
        bytes_consumed += 16;
    }
    return (int32_t)bytes_consumed;
}

/* 0x4213c0 */
uint32_t Scenario_FreeGroups(void)
{

    struct ScenarioGroup *records = g_scenarioGroups;
    uint16_t group_count = g_scenarioGroupCount;

    if (records != NULL) {
        if (group_count > 0) {
            for (uint16_t group = 0; group < group_count; ++group) {
                for (uint32_t army = 0; army < ARMY_COUNT; ++army) {
                    ((struct ObjUntyped *)(&records[group].armies[army]))->Scenario_FreeArmyDeployments();
                }
            }
        }

        lib_free(records);
    }

    g_armyResetCounter = 0;
    g_scenarioGroups = 0;
    return 0;
}

/* 0x421420 */
uint32_t ObjUntyped::Scenario_FreeArmyDeployments(void)
{
    void * army_deployments = (void *)this;
    struct NetConnection * obj;
    obj = (struct NetConnection *)army_deployments;
    uint32_t deployments;
    deployments = obj->send_ring_index;
    if (deployments == 0) {
        goto	clear_session_fields;
    }
    lib_free((void *)deployments);
clear_session_fields:
    uint32_t * clear_cursor;
    clear_cursor = (uint32_t *)obj;
    uint32_t words_left;
    words_left = 6;
    uint32_t zero_word;
    zero_word = 0;
    while (words_left > 0) {
        *clear_cursor = zero_word;
        clear_cursor++;
        words_left--;
    }
    return 0;
}
