#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/036_scenario.h"

struct ScenarioInput4210f0 {
    int8_t count;
    uint8_t unknown_0x001[3];
    struct ScenarioEntry4210f0 entries[1];
};

/* 0x4210f0 */
int32_t AM_FASTCALL Scenario_Parse(char *input_arg, uint32_t cursor_arg)
{
    AM_TRACE(0x4210f0);
    struct ScenarioInput4210f0 *input = (struct ScenarioInput4210f0 *)input_arg;
    int32_t count = input->count;
    struct ScenarioGroup *records;
    uint8_t *cursor = (uint8_t *)(void *)input->entries;
    int32_t remaining;

    records = (struct ScenarioGroup *)(uintptr_t)lib_malloc((uint32_t)(count * 7 * 16));
    g_4fdfac = records;
    g_paraItemCount = (uint16_t)count;

    (void)cursor_arg;

    if (count <= 0)
        return count;

    remaining = count;
    while (1) {
        struct ScenarioEntry4210f0 header;
        struct ScenarioGroup *record;
        int32_t scenario;
        uint32_t army;

        header = *(const struct ScenarioEntry4210f0 *)(const void *)cursor;
        cursor += sizeof(header);
        crt_strncmp((const char *)&header, s_4b31fc, 8);

        if ((uint8_t)header.scenario_char != 0)
            scenario = (int32_t)(int8_t)(uint8_t)header.scenario_char - 0x31;
        else
            scenario = 0;

        record = &records[scenario];
        record->field_0x000 = header.field_0x000;
        record->field_0x004 = header.field_0x004;
        record->scenario_char = header.scenario_char;
        record->field_0x00c = header.field_0x00c;

        for (army = 0; army < 4; ++army) {
            uint32_t index = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218((int32_t)army);
            int32_t used = Scenario_ParseByteListsAndRecords_421200(&record->armies[index], cursor);
            cursor += used;
        }

        remaining--;
        if (remaining == 0)
            break;
    }

    return count;
}

/* 0x421200 */
int32_t AM_FASTCALL Scenario_ParseByteListsAndRecords_421200(struct ScenarioGroupArmy *out, const uint8_t *data)
{
    AM_TRACE(0x421200);
    uint32_t used = 8;
    uint8_t *out_bytes = (uint8_t *)out;
    int32_t n1, n2, n3, count, i;
    struct MissionDeployment *rec;
    uint32_t alloc_size;

    memset(out, 0, sizeof(*out));

    memcpy(&n1, data, sizeof(n1));
    data += 8;
    if (n1 > 0) {
        used += (uint32_t)n1 * 4;
        for (i = 0; i < n1; i++) {
            out_bytes[i] = data[0];
            data += 4;
        }
    }

    memcpy(&n2, data, sizeof(n2));
    data += 4;
    memcpy(&n3, data, sizeof(n3));
    data += 4;
    used += 8;
    if (n2 > 0) {
        used += (uint32_t)n2 * 4;
        for (i = 0; i < n2; i++) {
            out_bytes[offsetof(struct ScenarioGroupArmy, group_byte_sum) + 1 + i] = data[0];
            data += 4;
        }
    }
    if (n3 > 0) {
        used += (uint32_t)n3 * 4;
        for (i = 0; i < n3; i++) {
            out_bytes[offsetof(struct ScenarioGroupArmy, extra_unit_counts) + 1 + i] = data[0];
            data += 4;
        }
    }

    memcpy(&count, data, sizeof(count));
    data += 4;
    used += 4;
    out->count = (int16_t)count;
    if (count == 0)
        return (int32_t)used;

    alloc_size = (uint32_t)count * sizeof(*rec);
    rec = (struct MissionDeployment *)(uintptr_t)lib_malloc(alloc_size);
    out->records = rec;
    if (rec == NULL)
        return 0;
    memset(rec, 0, alloc_size);

    for (i = 0; i < count; i++, rec++) {
        uint8_t flag;
        int8_t len;

        memcpy(&rec->field_0x00, data, sizeof(rec->field_0x00));
        data += 4;
        memcpy(&rec->pos_x, data, sizeof(rec->pos_x));
        data += 4;
        memcpy(&rec->pos_y, data, sizeof(rec->pos_y));
        data += 4;
        rec->angle = *data++;
        rec->deployed = *data++ == 0;
        flag = *data++;
        rec->field_0x12 = flag;
        rec->skip_deploy = 0;
        rec->stored_pos = g_4e3aa4;
        if (flag == 0)
            rec->field_0x12 = 1;
        len = (int8_t)*data++;
        if (len != 0) {
            const char *name = (const char *)data;
            size_t name_size = strlen(name) + 1;

            memcpy(rec->mission_string, name, name_size);
            data += len;
            used += (uint32_t)len;
        } else {
            rec->mission_string[0] = 0;
        }
        used += 16;
    }
    return (int32_t)used;
}

/* 0x4213c0 */
uint32_t Obj4fdfac_FreeAll(void)
{
    AM_TRACE(0x4213c0);

    struct ScenarioGroup *records = g_4fdfac;
    uint16_t count = g_paraItemCount;

    if (records != NULL) {
        if (count > 0) {
            for (uint16_t group = 0; group < count; ++group) {
                for (uint32_t army = 0; army < 4; ++army) {
                    ((struct ObjUntyped *)(&records[group].armies[army]))->Slot6dw_FreeBufferAndClear();
                }
            }
        }

        lib_free(records);
    }

    g_4fdfa8 = 0;
    g_4fdfac = 0;
    return 0;
}

/* 0x421420 */
uint32_t ObjUntyped::Slot6dw_FreeBufferAndClear(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x421420);
    struct NetConnection * obj;
    obj = (struct NetConnection *)arg_1;
    uint32_t field_0x014;
    field_0x014 = obj->field_0x014;
    if (field_0x014 == 0) {
        goto	loc_421433;
    }
    lib_free((void *)field_0x014);
loc_421433:
    uint32_t * dest;
    dest = (uint32_t *)obj;
    uint32_t count;
    count = 6;
    uint32_t val;
    val = 0;
    while (count > 0) {
        *dest = val;
        dest++;
        count--;
    }
    return 0;
}
