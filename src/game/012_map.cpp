#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/012_map.h"

/* 0x409d90 */
int32_t AM_FASTCALL File_ReadAllWithChecksum(uint32_t filename, void *size_out, void *sum_out)
{
    AM_TRACE(0x409d90);
    uint32_t *out_size = (uint32_t *)size_out;
    int32_t *out_sum = (int32_t *)sum_out;

    uint32_t handle = lib_fopen(filename, (uint32_t)(uintptr_t)s_4b03d0);
    struct LibFile *file = (struct LibFile *)(uintptr_t)handle;
    *out_size = 0;
    if (!handle)
        return 0;
    if (lib_fseek(handle, 0, 2) != 0)
        return 0;

    uint32_t file_size = lib_ftell(handle);
    lib_fseek(handle, 0, 0);

    uint32_t buffer = lib_malloc(file_size + 8);
    uint8_t *bytes = (uint8_t *)(uintptr_t)buffer;
    uint8_t flags = (uint8_t)file->field_0x00c;
    uint32_t total = 0;

    if ((flags & 0x10) == 0) {
        do {
            uint32_t got = lib_fread(buffer + total, 1, 0x100, handle);
            total += got;
            flags = (uint8_t)file->field_0x00c;
            if ((int32_t)total > (int32_t)file_size || (flags & 0x20) != 0) {
                lib_free(bytes);
                lib_fclose(handle);
                return 0;
            }
        } while ((flags & 0x10) == 0);
    }

    bytes[total] = 0;
    *out_size = total;
    lib_fclose(handle);

    for (uint32_t i = 0; (int32_t)i < (int32_t)total; i++)
        *out_sum += (int8_t)bytes[i];

    return (int32_t)buffer;
}

/* 0x409e80 */
int32_t ObjUntyped::JoinTextFiles(void)
{
    int32_t n = (int32_t)this;
    AM_TRACE(0x409e80);
    uint32_t size = 0;
    int32_t result = 0;
    int32_t number = n + 1;
    uint32_t len = 0;
    char path[0x34];
    char *text = (char *)lib_malloc(8);
    text[0] = 0;
    ((struct ObjUntyped *)((int32_t)0x4b03f0))->DriveManager_ChdirDotThenPath();
    for (int32_t i = 0; i < g_4e35b8_count; i++) {
        const char *name = g_4e35bc_names[i];
        if (strcmp(name, (const char *)0x4b03e8) == 0)
            lib_sprintf(path, (const char *)0x4b03e0, name);
        else
            lib_sprintf(path, (const char *)0x4b03d4, name, number);
        char *data = (char *)File_ReadAllWithChecksum((uint32_t)path, &size, &result);
        char *old = text;
        text = (char *)lib_malloc(len + size + 9);
        memcpy(text, old, len);
        text[len] = ' ';
        memcpy(text + len + 1, data, size);
        lib_free(data);
        len += size + 1;
        text[len] = 0;
        lib_free(old);
    }
    g_4e363c_text = text;
    return result;
}

/* 0x409ff0 */
uint32_t ObjUntyped::ObjHeader_Load(void)
{
    int32_t arg_1 = (int32_t)this;
    uint32_t header_size = 0;
    uint32_t map_size = 0;
    uint32_t allocation_size;
    int32_t result = 0;
    char path[0x20];
    char *header;
    char *map = NULL;
    char *text;

    AM_TRACE(0x409ff0);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b03f0))->DriveManager_ChdirDotThenPath();
    lib_sprintf(path, s_4b03f8);
    header = (char *)(uintptr_t)File_ReadAllWithChecksum(
        (uint32_t)(uintptr_t)path, &header_size, &result);

    if (strlen((const char *)a_4e35fc) != 0) {
        ++arg_1;
        lib_sprintf(path, s_4b03d4, a_4e35fc, arg_1);
        map = (char *)(uintptr_t)File_ReadAllWithChecksum(
            (uint32_t)(uintptr_t)path, &map_size, &result);
    }

    allocation_size = header_size + map_size + 8;
    text = (char *)(uintptr_t)lib_malloc(allocation_size);
    text[0] = 0;
    if (header != NULL) {
        memcpy(text, header, header_size);
    }
    if (map != NULL) {
        memcpy(text + header_size, map, map_size);
    }
    text[header_size + map_size] = 0;

    if (header != NULL) {
        lib_free(header);
    }
    if (map != NULL) {
        lib_free(map);
    }

    g_objHeaderPtr = (uint32_t)(uintptr_t)text;
    return (uint32_t)result;
}

/* 0x40a120 */
int32_t AM_FASTCALL Rec4214d0_GetField6_40a120(uint32_t arg_1, uint32_t arg_2)
{
    struct AiKeyEntry *rec;

    AM_TRACE(0x40a120);
    rec = Tables4ff2c4_4feaf8_FindRecordByKey(arg_1, arg_2, 0);
    if (rec == NULL) {
        return 1;
    }
    return (int32_t)rec->field_0x006;
}

/* 0x40a140 */
uint32_t Rec4e30ec_Reallocate_40a140(void)
{
    AM_TRACE(0x40a140);

    int16_t volatile *const group_counts = (int16_t volatile *)g_4e318c_counts;
    struct MapObject *volatile *const groups = (struct MapObject *volatile *)g_4e31c0_groups;
    int32_t const group_count = ((uintptr_t)groups - (uintptr_t)group_counts) / sizeof(*group_counts);
    uint32_t extra = 0;

    g_4fdfd0 = 0;
    for (int32_t i = 0; i < g_4e30e8_count; ++i) {
        struct MapObject *record = &g_4e30ec_recs[i];
        if (group_counts[record->field_0x068] == 0)
            continue;

        int32_t copies = Rec4214d0_GetField6_40a120(record->field_0x068, record->field_0x06a);
        extra += (uint32_t)copies - 1;
        record = &g_4e30ec_recs[i];
        int32_t group = record->field_0x068;
        group_counts[group] = (int16_t)(group_counts[group] + (uint32_t)copies - 1);

        int32_t end = (int32_t)((uint32_t)copies + record->field_0x06a);
        if (end >= g_4e30f0_counts[group])
            g_4e30f0_counts[group] = (int16_t)((uint32_t)end + 1);
    }

    uint32_t bytes = ((uint32_t)g_4e30e8_count + extra) * sizeof(struct MapObject);
    struct MapObject *records = (struct MapObject *)(uintptr_t)lib_malloc(bytes);
    int32_t used = 0;
    for (int32_t group = 0; group < group_count; ++group) {
        if (group_counts[group] == 0)
            continue;

        groups[group] = &records[used];
        for (int32_t i = 0; i < g_4e30e8_count; ++i) {
            struct MapObject *source = &g_4e30ec_recs[i];
            if (source->field_0x068 != group)
                continue;

            int32_t copies = Rec4214d0_GetField6_40a120(group, source->field_0x06a);
            if (copies <= 1) {
                records[used++] = g_4e30ec_recs[i];
                continue;
            }

            struct MapObject *first = &records[used];
            for (int32_t j = 0; j < copies; ++j) {
                struct MapObject *record = &first[j];
                *record = g_4e30ec_recs[i];
                record->next = &first[(j + 1) % copies];
                record->previous_record = &first[(int32_t)((uint32_t)copies + j - 1) % copies];
                record->field_0x06a = (int16_t)((uint32_t)record->field_0x06a + j + 1);
                if (j != 0) {
                    record->field_0x070 &= 0xf7;
                    record->field_0x071 |= 0x80;
                    record->string = NULL;
                }

                const struct AiKeyEntry *entry = Tables4ff2c4_4feaf8_FindRecordByKey(record->field_0x068, record->field_0x06a, 0);
                if (entry != NULL) {
                    record->object_layer = (uint32_t)(int32_t)entry->layer;
                    record->max_health = entry->field_0x00a;
                    record->field_0x01c = entry->field_0x00a;
                    record->field_0x073 = entry->height;
                    record->cell_value_4e3564 = entry->cell_value_4e3564;
                    record->field_0x078 = entry->field_0x00f;
                    record->damage_reduction = entry->damage_reduction;
                }
            }
            used += copies;
        }
    }

    struct MapObject *old_records = g_4e30ec_recs;
    g_4e30e8_count = (int32_t)((uint32_t)g_4e30e8_count + extra);
    lib_free(old_records);
    int32_t skip_remap = g_4bcd04;
    g_4e30ec_recs = records;

    if (skip_remap == 0) {
        for (int32_t group = 0; group < group_count; ++group) {
            if (group_counts[group] == 0)
                continue;

            struct MapObject *first = groups[group];
            int16_t *indices = (int16_t *)(uintptr_t)lib_malloc((uint32_t)g_4e30f0_counts[group] * sizeof(*indices));
            memset(indices, 0, (uint32_t)g_4e30f0_counts[group] * sizeof(*indices));
            for (int32_t i = 0; i < group_counts[group]; ++i)
                indices[first[i].field_0x06a] = 1;

            int32_t distinct = 0;
            for (int32_t i = 0; i < g_4e30f0_counts[group]; ++i) {
                if (indices[i] != 0)
                    indices[i] = (int16_t)distinct++;
            }
            g_4e30f0_counts[group] = (int16_t)distinct;

            int32_t i;
            for (i = 0; i < group_counts[group]; ++i)
                first[i].frame_index = indices[first[i].field_0x06a];

            lib_free(indices);
            if (distinct != 0) {
                uint32_t size = (uint32_t)distinct * sizeof(struct ObjectAnimation);
                struct ObjectAnimation *descriptors = (struct ObjectAnimation *)(uintptr_t)lib_malloc(size);
                g_4e3124_groups[group] = descriptors;
                memset(descriptors, 0, size);
            } else {
                g_4e3124_groups[i] = NULL;
            }
        }
    }

    uint16_t volatile initialized[26] = {0};
    lib_srand(1);
    if (g_4abb38 != 0) {
        lib_srand(g_storedTimeSeconds);
        uint32_t random = lib_rand();
        g_storedTimeSeconds += random;
    }

    for (int32_t i = 0; i < g_4e30e8_count; ++i) {
        Rec4e30ec_ResolveArmyAndInit_40c1d0(&g_4e30ec_recs[i], i);
        ++initialized[g_4e30ec_recs[i].field_0x068];
    }

    for (int32_t i = 0; i < g_4e30e8_count; ++i) {
        struct MapObject *record = &g_4e30ec_recs[i];
        if (record->cell != 0 && record->field_0x068 == 9 && record->field_0x06a == 11) {
            int32_t value = record->field_0x074;
            if (value != 0)
                record->field_0x070 |= 0x10;
            Grid608424_OrBitIntoIndexAnd8Neighbours((int32_t)record->cell, value);
        }
    }

    return (uint32_t)(uintptr_t)g_4e30ec_recs;
}

/* 0x40a660 */
uint32_t Map_LoadTileFileAndInitOnce(void)
{
    AM_TRACE(0x40a660);
    if (g_4e3ab4 != 0) {
        return 1;
    }
    ((struct ObjUntyped *)((int32_t)s_4b03f0))->DriveManager_ChdirDotThenPath();
    if (((struct ObjUntyped *)((uint32_t)a_4e2f7a))->Map_LoadTileFile() == 0) {
        return 0;
    }
    ((struct ObjUntyped *)((uint32_t)a_4e2f7a))->LoadObjects();
    g_4e30e4 = 1;
    g_4e3ab4 = 1;
    return 1;
}

/* 0x40a6b0 */
void Rec4e30ec_GrowArray_40a6b0(void)
{
    AM_TRACE(0x40a6b0);

    int32_t add_c = 0;
    int32_t add_b = 0;
    int32_t i;

    for (i = 0; i < g_4e30e8_count; i++) {
        struct MapObject *rec = &g_4e30ec_recs[i];
        if (rec->field_0x068 == 0x19) {
            int32_t n = rec->olay_property;
            if (n == 0)
                n = 5;
            if (rec->field_0x06a == 0xc)
                add_c += n;
            else if (rec->field_0x06a == 0xb)
                add_b += n;
        }
    }

    uint32_t size = (uint32_t)(add_c + add_b + g_4e30e8_count) * sizeof(struct MapObject);
    struct MapObject *recs = (struct MapObject *)lib_malloc(size);
    memset(recs, 0, size);
    memcpy(recs, g_4e30ec_recs, (uint32_t)g_4e30e8_count * sizeof(struct MapObject));
    lib_free(g_4e30ec_recs);
    g_4e30ec_recs = recs;

    for (i = g_4e30e8_count; i < add_c + g_4e30e8_count; i++) {
        struct MapObject *rec = &g_4e30ec_recs[i];
        rec->field_0x070 |= 0x20;
        rec->field_0x068 = 9;
        rec->field_0x06a = 0xc;
        rec->object_layer = 1;
        rec->field_0x071 = 0;
        rec->field_0x074 = -1;
        rec->traversal_peer_select = 0;
        if ((int16_t)g_4e3102 <= 0xc)
            g_4e3102 = 0xd;
        g_4e319e++;
    }
    g_4e30e8_count += add_c;

    for (i = g_4e30e8_count; i < add_b + g_4e30e8_count; i++) {
        struct MapObject *rec = &g_4e30ec_recs[i];
        rec->field_0x070 |= 0x20;
        rec->field_0x068 = 9;
        rec->field_0x06a = 0xb;
        rec->object_layer = 0;
        rec->field_0x071 = 0;
        rec->field_0x074 = -1;
        rec->traversal_peer_select = 0;
        rec->field_0x0b8 = 0x834;
        if ((int16_t)g_4e3102 <= 0xb)
            g_4e3102 = 0xc;
        g_4e319e++;
    }
    g_4e30e8_count += add_b;
}

/* 0x40a890 */
uint32_t ObjUntyped::Map_ReadFormHeader(void)
{
    const char * filename = (const char *)this;
    AM_TRACE(0x40a890);
    uint32_t tag;
    uint32_t checksum = 0;
    uint32_t chunk_size;
    uint32_t form_size;
    uint32_t fp;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b03f0))->DriveManager_ChdirDotThenPath();
    fp = lib_fopen((uint32_t)(uintptr_t)filename, (uint32_t)(uintptr_t)a_4abaf8);
    if (fp != 0) {
        File_ReadChecked((uint32_t)(uintptr_t)&tag, 1, 4, fp, (uint32_t)(uintptr_t)s_4b0408, 0x431);
        if (tag == 0x4d524f46) {
            File_ReadChecked((uint32_t)(uintptr_t)&form_size, 1, 4, fp, (uint32_t)(uintptr_t)s_4b0408, 0x434);
            File_ReadChecked((uint32_t)(uintptr_t)&tag, 1, 4, fp, (uint32_t)(uintptr_t)s_4b0408, 0x437);
            if (tag == 0x2050414d) {
                File_ReadChecked((uint32_t)(uintptr_t)&tag, 1, 4, fp, (uint32_t)(uintptr_t)s_4b0408, 0x43a);
                File_ReadChecked((uint32_t)(uintptr_t)&chunk_size, 1, 4, fp, (uint32_t)(uintptr_t)s_4b0408, 0x43b);
                if (tag == 0x4d555343 && chunk_size == 4) {
                    File_ReadChecked((uint32_t)(uintptr_t)&checksum, 1, 4, fp, (uint32_t)(uintptr_t)s_4b0408, 0x43e);
                }
            }
        }
        lib_fclose((int32_t)fp);
    }
    return checksum;
}

struct MapTileLayer {
    uint16_t field_0x0;
    uint16_t field_0x2;
    uint16_t field_0x4;
    uint16_t field_0x6;
    uint16_t *field_0x8;
};
AM_STATIC_ASSERT(sizeof(struct MapTileLayer) == 12, "MapTileLayer stride");

struct MapObjectProperty {
    uint32_t tag;
    uint32_t size;
};

#define MAP_TAG(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define MAP_READ(dst, count, line) \
    File_ReadChecked((uint32_t)(uintptr_t)(dst), 1, (count), file, \
                     (uint32_t)(uintptr_t)s_4b0408, (line))
#define MAP_SEEK(count) lib_fseek(file, (count), 1)

/* 0x40a9a0 */
uint32_t ObjUntyped::Map_Load(void)
{
    char * filename = (char *)this;
    AM_TRACE(0x40a9a0);
    if (g_4e3ab0)
        return 1;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b03f0))->DriveManager_ChdirDotThenPath();
    uint32_t file;
    file = lib_fopen((uint32_t)(uintptr_t)filename, (uint32_t)(uintptr_t)a_4abaf8);
    uint32_t ok;
    ok = 0;
    uint32_t tag;
    uint32_t form_size;
    if (!file)
    goto	map_load_finish;
    MAP_READ(&tag, 4, 0x46c);
    if (tag != MAP_TAG('F', 'O', 'R', 'M'))
    goto	map_load_finish;
    MAP_READ(&form_size, 4, 0x476);
    MAP_READ(&tag, 4, 0x479);
    if (tag != MAP_TAG('M', 'A', 'P', ' '))
    goto	map_load_finish;

    {
    memset(a_4e2f38, 0, 0x710);
    {const char *end = filename;
    while (*end)
        ++end;
  lib_crt_strncpy(a_4e2f38, filename, (uint32_t)(end - filename) - 4u);
  }

    uint32_t position;
    position = 12;
    uint32_t size;
    uint32_t version[2] = {0};
    uint32_t dimensions[3] = {0};
    uint32_t object_layer;
    object_layer = 0;
    uint32_t count;
    int32_t property_count;
    uint32_t property_index;
    uint32_t property_value;
    uint32_t object_data[4];
    char header[64];
    char script[192];
    int has_property_table;
    has_property_table = 1;
    struct MapObjectProperty * properties;
    properties = g_4b01e8_properties;

    ok = 1;
    do {
        MAP_READ(&tag, 4, 0x489);
        MAP_READ(&size, 4, 0x48a);
        void *storage;
        uint32_t line;
        switch (tag) {
        case MAP_TAG('D', 'E', 'S', 'C'):
            storage = &g_4e3644;
            line = 0x4ad;
            goto	read_text;
        case MAP_TAG('A', 'S', 'C', 'R'):
            storage = &g_4e363c_text;
            line = 0x4ef;
            goto	read_text;
        case MAP_TAG('P', 'S', 'C', 'R'):
            storage = &g_objHeaderPtr;
            line = 0x4e0;
        read_text: {
            uint32_t buffer;
            buffer = lib_malloc(size);
            memcpy(storage, &buffer, sizeof(buffer));
            if (buffer)
                MAP_READ(buffer, size, line);
            else {
                ok = 0;
                MAP_SEEK(size);
            }
            break;
        }

        case MAP_TAG('B', 'P', 'A', 'D'):
            storage = &g_4e354c;
            line = 0x671;
            goto	read_cells;
        case MAP_TAG('N', 'P', 'A', 'D'):
            storage = &g_4e3550;
            line = 0x684;
            goto	read_cells;
        case MAP_TAG('M', 'O', 'V', 'E'):
            storage = &g_4e3554_cells;
            line = 0x630;
            goto	read_cells;
        case MAP_TAG('T', 'R', 'I', 'G'):
            storage = &g_mapCellFlags;
            line = 0x659;
            goto	read_cells;
        case MAP_TAG('E', 'L', 'O', 'W'):
            storage = &g_4e355c;
            line = 0x647;
        read_cells: {
            uint32_t cells;
            cells = (uint32_t)g_4e2f9c * g_4e2fa0;
            if ((int32_t)size < (int32_t)cells) {
                MAP_SEEK(size);
                break;
            }
            uint32_t buffer;
            buffer = lib_malloc(cells);
            memcpy(storage, &buffer, sizeof(buffer));
            MAP_READ(buffer, cells, line);
            if (tag == MAP_TAG('T', 'R', 'I', 'G'))
                Map_MarkBorderAndValueFCells();
            if ((int32_t)size > (int32_t)cells)
                MAP_SEEK(size - cells);
            break;
        }

        case MAP_TAG('A', 'F', 'I', 'L'):
            if ((int32_t)size < 64)
                MAP_READ(header, size, 0x4c7);
            else {
                MAP_READ(header, 64, 0x4cb);
                MAP_SEEK(size - 64);
            }
            if (g_game->net_role == 0) {
                StrSlots_Set_40e730(s_4b03e8, 0);
                StrSlots_Set_40e730(header, 1);
            }
            CopyToNames_40e790();
            break;

        case MAP_TAG('O', 'F', 'I', 'L'):
        case MAP_TAG('P', 'F', 'I', 'L'):
            if (size < 64)
                MAP_READ(a_4e35fc, size, 0x4bb);
            else {
                MAP_READ(a_4e35fc, 64, 0x4bf);
                MAP_SEEK(size - 64);
            }
            break;

        case MAP_TAG('O', 'N', 'A', 'M'):
        case MAP_TAG('T', 'N', 'A', 'M'): {
            int object_name;
            object_name = tag == MAP_TAG('O', 'N', 'A', 'M');
            uint8_t * name;
            name = object_name ? g_obj_4e2f59 : g_obj_4e2f7a;
            int32_t count;
            count = (int32_t)size < 33 ? (int32_t)size : 33;
            MAP_READ(name, (uint32_t)count, object_name ? 0x573 : 0x538);
            name[count] = 0;
            break;
        }

        case MAP_TAG('S', 'C', 'E', 'N'): {
            char * scenario;
            scenario = (char *)(uintptr_t)lib_malloc(size);
            if (scenario) {
                MAP_READ(scenario, size, 0x61a);
                Scenario_Parse(scenario, size);
                lib_free(scenario);
            }
            break;
        }

        case MAP_TAG('V', 'E', 'R', 'S'):
            if ((int32_t)size < 8) {
                MAP_SEEK(size);
                break;
            }
            MAP_READ(version, 8, 0x499);
            if (version[0] == 5 && version[1] == 0)
                has_property_table = 0;
            if ((int32_t)size > 8)
                MAP_SEEK(size - 8);
            break;

        case MAP_TAG('M', 'H', 'D', 'R'): {
            if ((int32_t)size < 12) {
                MAP_SEEK(size);
                ok = 0;
                break;
            }
            MAP_READ(dimensions, 12, 0x502);
            if ((int32_t)size > 12)
                MAP_SEEK(size - 12);
            g_4e368c = (uint16_t)dimensions[0];
            g_4e2ef0 = (uint16_t)dimensions[1];
            g_4e2f9c = (uint16_t)dimensions[0];
            g_4e2fa0 = (uint16_t)dimensions[1];
            uint32_t shift;
            shift = ((struct ObjUntyped *)((uint16_t)dimensions[0]))->Flag_PowerOfTwoToIndex();
            g_4e2fa4 = shift;
            g_6083c8 = (uint32_t)g_4e2f9c * g_4e2fa0;
            g_mapCoordMask = (1u << (shift & 31)) - 1;
            Map_AllocCellBuffers();

            uint16_t width;
            width = (uint16_t)((uint32_t)g_4e2f9c << 4);
            uint16_t height;
            height = (uint16_t)(g_4e2fa0 << 4);
            g_4e2fac = g_4e2fae = g_4e2fb4 = g_4e2fb6 = g_4e2fbc = g_4e2fbe = 0;
            g_4e2fc4 = g_4e2fc8 = 0;
            g_4e2fc0 = width;
            g_4e2fc2 = height;
            g_4e2fcc = (int16_t)width;
            g_4e2fd0 = (int16_t)height;
            for (int i = 0; i < 4; ++i)
                Grid_ResizeAndClearCells(&g_4e3568_grids[i], g_4e368c, g_4e2ef0, i == 0 ? 5 : 7);
            uint32_t cells;
            cells = (uint32_t)g_4e2f9c * g_4e2fa0;
            g_cellMaxObjValueBytes = lib_malloc(cells);
            memset((void *)(uintptr_t)g_cellMaxObjValueBytes, 0, cells);
            Map_Init_40c630();
            break;
        }

        case MAP_TAG('T', 'L', 'A', 'Y'): {
            uint32_t data[5] = {0};
            MAP_READ(data, 20, 0x53f);
            uint32_t bytes;
            bytes = data[1] * data[2] * 2u;
            if (!bytes)
                break;
            uint32_t required;
            required = bytes + 20;
            if ((int32_t)size < (int32_t)required) {
                MAP_SEEK(size);
                ok = 0;
                break;
            }
            struct MapTileLayer * layer;
            layer = &((struct MapTileLayer *)a_4e306c)[g_mapTileLayerCount];
            layer->field_0x4 = (uint16_t)data[1];
            layer->field_0x6 = (uint16_t)data[2];
            layer->field_0x0 = (uint16_t)data[3];
            layer->field_0x2 = (uint16_t)data[4];
            layer->field_0x8 = (uint16_t *)(uintptr_t)lib_malloc(bytes);
            MAP_READ(layer->field_0x8, bytes, 0x558);
            ++g_mapTileLayerCount;
            if ((int32_t)size > (int32_t)required)
                MAP_SEEK(size - bytes);
            break;
        }

        case MAP_TAG('O', 'L', 'A', 'Y'): {
            MAP_READ(&count, 4, 0x583);
            if ((int32_t)size < (int32_t)(count * 16u + 4)) {
                MAP_SEEK(size);
                break;
            }
            int32_t old_count;
            old_count = g_4e30e8_count;
            struct MapObject * old;
            old = g_4e30ec_recs;
            g_4e30e8_count = (int32_t)((uint32_t)old_count + count);
            g_4e30ec_recs = (struct MapObject *)(uintptr_t)
                lib_malloc((uint32_t)g_4e30e8_count * sizeof(*old));
            memset(g_4e30ec_recs, 0, (uint32_t)g_4e30e8_count * sizeof(*old));
            if (old_count > 0)
                memcpy(g_4e30ec_recs, old, (uint32_t)old_count * sizeof(*old));
            lib_free(old);

            for (int32_t i = old_count; i < g_4e30e8_count; ++i) {
                MAP_READ(object_data, 16, 0x59a);
                struct MapObject * record;
                record = &g_4e30ec_recs[i];
                uint32_t kind;
                kind = object_data[0];
                uint32_t subtype;
                subtype = object_data[1];
                record->field_0x068 = (int16_t)kind;
                record->field_0x06a = (int16_t)subtype;
                if (kind == 9 && subtype == 11) {
                    object_data[2] = (object_data[2] & ~15u) + 8;
                    object_data[3] = (object_data[3] & ~15u) + 8;
                }
                record->field_0x08c = (int16_t)object_data[2];
                record->position_y = (int16_t)object_data[3];
                record->object_layer = object_layer;
                record->field_0x074 = -1;
                record->traversal_peer_select = 0;
                if ((int32_t)subtype >= g_4e30f0_counts[kind])
                    g_4e30f0_counts[kind] = (int16_t)(subtype + 1);
                ++g_4e318c_counts[kind];
            }

            if (has_property_table) {
                uint32_t property_header;
                uint32_t property_bytes;
                MAP_READ(&property_header, 4, 0x5b6);
                MAP_READ(&property_bytes, 4, 0x5b7);
                MAP_READ(&property_count, 4, 0x5ba);
                for (int32_t i = 0; i < property_count; ++i) {
                    MAP_READ(&properties[i].tag, 4, 0x5c2);
                    MAP_READ(&properties[i].size, 4, 0x5c3);
                }
                position += 8 + property_bytes;
            } else {
                property_count = 7;
            }
            MAP_READ(&count, 4, 0x5d3);
            for (int32_t i = 0; i < (int32_t)count; ++i) {
                for (int32_t j = 0; j < property_count; ++j) {
                    MAP_READ(&property_value, properties[j].size, 0x5da);
                    uint8_t value;
                    value = (uint8_t)property_value;
                    switch (properties[j].tag) {
                    case MAP_TAG('I', 'N', 'D', 'X'):
                        property_index = (uint32_t)old_count + property_value;
                        break;
                    case MAP_TAG('M', 'O', 'V', 'E'):
                        g_4e30ec_recs[property_index].field_0x06f = value;
                        break;
                    case MAP_TAG('N', 'U', 'M', 'B'):
                        g_4e30ec_recs[property_index].olay_property = value;
                        break;
                    case MAP_TAG('T', 'R', 'I', 'G'):
                        g_4e30ec_recs[property_index].field_0x070 = value;
                        g_4e30ec_recs[property_index].field_0x071 = 0;
                        break;
                    case MAP_TAG('E', 'L', 'O', 'W'):
                        g_4e30ec_recs[property_index].field_0x073 = value >> 4;
                        g_4e30ec_recs[property_index].field_0x074 = (value & 7) - 1;
                        break;
                    case MAP_TAG('G', 'R', 'U', 'P'):
                        g_4e30ec_recs[property_index].traversal_peer_select = value;
                        break;
                    case MAP_TAG('S', 'C', 'R', 'I'):
                        if (property_value) {
                            struct MapObject * record;
                            record = &g_4e30ec_recs[property_index];
                            MAP_READ(script, property_value, 0x5fe);
                            Obj5c_SetStringTruncatedAtCtrl((int32_t)(uintptr_t)record, script);
                        }
                        break;
                    }
                }
            }
            if (object_layer <= 1)
                ++object_layer;
            break;
        }

        default:
            MAP_SEEK(size);
            break;
        }
        position += 8 + size;
    } while ((int32_t)position < (int32_t)form_size);

    Rec4e30ec_GrowArray_40a6b0();
    orig_fn_403ef0((intptr_t)g_obj_4e2f59);

    g_4e3004 = g_4e3008 = 14;
    g_4e2ff4 = g_4e2ff8 = 224;
    g_4e3010 = g_4e2fa0 - 14;
    g_4e300c = (uint32_t)g_4e2f9c - 14;
    g_4e2ffc = g_4e2fcc - 224;
    g_4e3000 = g_4e2fd0 - 224;
    g_4e301c = g_4e2fcc - 240;
    g_4e302c = g_4e2fcc - 64;
    g_4e3020 = g_4e2fd0 - 240;
    g_4e30e4 = 1;
    g_4e3014 = 240;
    g_4e3018 = 256;
    g_4e3024 = g_4e3028 = 64;
    g_4e3030 = g_4e2fd0 - 64;
  g_4e3034 = g_4e3038 = g_4e303c = g_4e3040 = g_4e3044 = 0;
    }
map_load_finish:
    if (file)
        lib_fclose((int32_t)file);
    g_4e3ab0 = 1;
    return ok;
}

/* 0x40b850 */
uint32_t Map_MarkBorderAndValueFCells(void)
{
    AM_TRACE(0x40b850);
    uint32_t count = g_6083c8;
    if (count == 0) {
        return 0;
    }
    uint32_t i = 0;
    do {
        uint8_t *p_flags = (uint8_t *)(g_4e3554 + i);
        if (*p_flags == 0x0f) {
            ((uint8_t *)(g_mapCellFlags + i))[0] |= 0x40;
        } else {
            uint16_t mod = g_4e368c & 0xffff;
            uint32_t rem = i % mod;
            uint32_t div = i / mod;
            uint16_t sub = g_4e2ef0 & 0xffff;
            if (((int32_t)rem < 5) ||
                ((int32_t)(mod - 5) <= (int32_t)rem) ||
                ((int32_t)div < 5) ||
                ((int32_t)(sub - 5) <= (int32_t)div)) {
                ((uint8_t *)(g_mapCellFlags + i))[0] |= 0x40;
            }
        }
        i++;
    } while (i < count);
    return 0;
}

#ifdef _MSC_VER
#pragma optimize("g", off)
#endif
/* 0x40b8c0 */
uint32_t Objs4e30ec_BuildPerArmyPointerArrays(void)
{
    AM_TRACE(0x40b8c0);
    uint32_t slots[4] = {0};

    for (int32_t i = 0; i < g_4e30e8_count; ++i) {
        struct MapObject *record = &g_4e30ec_recs[i];
        if (record->army_list_class != 6)
            continue;

        int32_t army_index = (int32_t)((record->object_id >> 26) & 7u) - 1;
        Obj_SetPositionAndCreateNode691968((uint32_t)army_index, (int32_t)(uintptr_t)record,
                  &record->point_x);

        int16_t kind = record->field_0x06a;
        if (kind >= 0xc9 && kind <= 0xca) {
            struct Weapon *obj = Obj446190_Init_446190(record->weapon, 0x15, -1);
            record->weapon = obj;
            ObjE4_SetCurrentImage_446700((int32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)record);
        }

        ++slots[army_index];
    }

    for (int32_t i = 0; i < 4; ++i) {
        struct Army *army = Army_Get(i);
        uint32_t count = slots[i];
        army->count = count;
        army->rec4e30ec_ptrs = (int32_t)count > 0 ? lib_malloc(count * 4u) : 0;
        slots[i] = 0;
    }

    int32_t count = g_4e30e8_count;
    for (int32_t i = 0; i < count; count = g_4e30e8_count) {
        struct MapObject *record = &g_4e30ec_recs[i];
        if (record->army_list_class == 6) {
            int32_t army_index = (int32_t)((record->object_id >> 26) & 7u) - 1;
            struct Army *army = Army_Get(army_index);
            struct MapObject **list = (struct MapObject **)(uintptr_t)army->rec4e30ec_ptrs;
            list[slots[army_index]] = record;
            ++slots[army_index];
        }
        ++i;
    }

    return (uint32_t)count;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

/* 0x40ba00 */
uint32_t ObjUntyped::Army_FreePtrList120AndClear(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40ba00);
    struct Army *army = Army_Get(arg_1);
    uint32_t count = army->count;
    uint32_t i = 0;

    if (count > 0) {
        uint32_t *items = (uint32_t *)army->rec4e30ec_ptrs;
        while (i < count) {
            struct ArmyItem *item = (struct ArmyItem *)items[i];
            ((struct ObjUntyped *)(item))->Obj_FreeField20Block();
            if (item->link_object != 0) {
                Nop_41d340();
                ((struct ObjUntyped *)(item->link_object))->Obj_Unlink_423540();
                item->link_object = 0;
                Nop_41d340();
            }
            if ((item->target_mode_at_cell | 1) != 0) {
                ((struct MapObject *)(item))->Rec4e30ec_ClearPosAndGridMask_40e560();
                item->field_0x070 |= 0x24;
            }
            i++;
        }
    }

    if (army->rec4e30ec_ptrs != 0) {
        lib_free((void *)army->rec4e30ec_ptrs);
    }
    army->rec4e30ec_ptrs = 0;
    army->count = 0;

    return 0;
}

/* 0x40ba90 */
uint32_t ObjUntyped::Map_LoadTileFile(void)
{
    uint32_t name = (uint32_t)this;
    AM_TRACE(0x40ba90);
    uint32_t magic;
    int32_t size;
    int32_t form_size;
    uint32_t version[2] = {0, 0};
    struct TileFileHeader header;
    header.width = 0;
    header.height = 0;
    header.count = 0;
    header.field_0x00c = 0;
    header.color_key_rgb = 0;
    struct DibImage rec;
    DDSCAPS caps;
    DWORD total, avail;
    int32_t pos;
    uint32_t result;
    result = 1;
    uint32_t file;
    file = lib_fopen(name, (uint32_t)a_4abaf8);

    if (file == 0) {
        ShowError(s_4b043c, name, s_4b0408, 0x73c);
        goto	fail;
    }
    File_ReadChecked((uint32_t)&magic, 1, 4, file, (uint32_t)s_4b0408, 0x741);
    if (magic != 0x4d524f46)
        goto	fail;
    File_ReadChecked((uint32_t)&form_size, 1, 4, file, (uint32_t)s_4b0408, 0x74b);
    File_ReadChecked((uint32_t)&magic, 1, 4, file, (uint32_t)s_4b0408, 0x74e);
    pos = 0xc;
    if (magic != 0x454c4954)
        goto	fail;
    do {
        File_ReadChecked((uint32_t)&magic, 1, 4, file, (uint32_t)s_4b0408, 0x759);
        File_ReadChecked((uint32_t)&size, 1, 4, file, (uint32_t)s_4b0408, 0x75a);
        if (magic == 0x20424944) {
            uint32_t color_key;

            caps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
            IDirectDraw2_GetAvailableVidMem(g_4e2e44_ddraw2, &caps, &total, &avail);
            rec.flags = (g_4e2ea0 << 8) < avail ? 0 : DDSCAPS_OFFSCREENPLAIN;
            if (Bitmap_ReadAndConvertDib(file, (uint32_t)&rec) == 0)
                goto	fail;
            IDirectDraw2_GetAvailableVidMem(g_4e2e44_ddraw2, &caps, &total, &avail);
            g_tileSurface = (IDirectDrawSurface *)rec.surface;
            color_key = Pal_NearestIndex_405610(g_tileSurface, header.color_key_rgb);
            Surface_SetSrcColorKey_4056f0(g_tileSurface, color_key);
        } else if (magic == 0x52444854) {
            if (size < 0x14) {
                lib_fseek(file, size, SEEK_CUR);
                goto	fail;
            }
            File_ReadChecked((uint32_t)&header, 1, 0x14, file, (uint32_t)s_4b0408, 0x777);
            if (size > 0x14)
                lib_fseek(file, size - 0x14, SEEK_CUR);
            g_4e2ea0 = header.count;
            g_4e2e98 = header.width;
            g_4e2e9c = header.height;
            if (header.width != 0x10 || header.height != header.width || header.field_0x00c != 0x20)
                ShowError(s_4b0420);
        } else if (magic == 0x53524556) {
            if (size < 8) {
                lib_fseek(file, size, SEEK_CUR);
            } else {
                File_ReadChecked((uint32_t)version, 1, 8, file, (uint32_t)s_4b0408, 0x765);
                if (size > 8)
                    lib_fseek(file, size - 8, SEEK_CUR);
            }
        }
        pos = (int32_t)((uint32_t)pos + (uint32_t)size + 8);
    } while (pos < form_size);
    goto	done;

fail:
    result = 0;
done:
    if (file != 0)
        lib_fclose(file);
    return result;
}

/* 0x40bd50 */
void Map_RestoreLostTileSurface(void)
{
    AM_TRACE(0x40bd50);
    if (g_tileSurface == NULL)
        return;
    if (IDirectDrawSurface_IsLost(g_tileSurface) != DDERR_SURFACELOST)
        return;
    IDirectDrawSurface_Release(g_tileSurface);
    ((struct ObjUntyped *)((int32_t)0x4b03f0))->DriveManager_ChdirDotThenPath();
    g_tileSurface = NULL;
    ((struct ObjUntyped *)((uint32_t)g_obj_4e2f7a))->Map_LoadTileFile();
}

/* 0x40bd90 */
int32_t ObjHead::ObjHead_40bd90(void)
{
    struct ObjHead * obj = this;
    AM_TRACE(0x40bd90);
    if (obj == NULL)
        return 3;

    const struct ActionState *sprite;
    switch (OBJID_KIND(obj->field_0x000)) {
    case 5:
        sprite = ((struct Trooper *)obj)->field_0x26c;
        break;
    case 6:
        sprite = ((struct Obj4490d0 *)obj)->field_0x268;
        break;
    case 7:
        return 4;
    default:
        return 3;
    }

    switch (((struct ObjUntyped *)(sprite))->Obj4395b0_GetTable4b83b0Entry8_43a140()) {
    case 11:
        return 2;
    case 12:
        return 3;
    case 13:
        return 1;
    default:
        return (intptr_t)obj;
    }
}

/* 0x40be00 */
uint32_t ObjUntyped::Table4e3564_IsByteLessThan(int32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40be00);
    uint8_t val = *(uint8_t *)(arg_1 + g_cellMaxObjValueBytes);
    int32_t cmp = arg_2;
    int32_t result = (int32_t)val < cmp;
    return result;
}

/* 0x40be20 */
uint32_t AM_FASTCALL Table4af4c0_WalkWithinRange_40be20(void *arg_1, void *arg_2, void *arg_3)
{
    AM_TRACE(0x40be20);
    int16_t *a1 = (int16_t *)arg_1;
    int16_t *a2 = (int16_t *)arg_2;
    int *a3 = (int *)arg_3;

    if (a3 == NULL) {
        return 0;
    }

    int32_t dx = (int32_t)a1[0];
    int32_t dy = (int32_t)a1[1];
    int32_t cx = (int32_t)a2[0];
    int32_t cy = (int32_t)a2[1];

    int32_t diff_x = cx - dx;
    int32_t diff_y = cy - dy;

    int32_t abs_diff_x = (diff_x ^ (diff_x >> 31)) - (diff_x >> 31);
    int32_t abs_diff_y = (diff_y ^ (diff_y >> 31)) - (diff_y >> 31);

    if (abs_diff_x > 0x14 || abs_diff_y > 0x14) {
        return 0;
    }

    if (abs_diff_x < 2 && abs_diff_y < 2) {
        return 1;
    }

    int32_t idx = (diff_x + diff_y * 0x29) * 4 + (int32_t)a_4af4c0;
    int16_t val = *(int16_t *)idx;

    if (val < 0) {
        return 0;
    }

    int mode = (a3[0] >> 0x16) & 0xf;
    int16_t threshold = (mode == 2 || mode == 5) ? 0x442 : 0x532;

    if (val >= threshold) {
        return 0;
    }

    int32_t ret = ((struct ObjHead *)(a_4af4c0))->ObjHead_40bd90();
    int32_t count = 0;
    int16_t stack[500];
    stack[0] = val;

    while (1) {
        int32_t i = count;
        int16_t cur = stack[i];
        int32_t offset = (int32_t)cur * 8;

        int16_t v14 = *(int16_t *)((char *)a_4abe14 + offset);
        if (v14 == 0) {
            return 1;
        }

        int16_t v16 = *(int16_t *)((char *)a_4abe16 + offset);
        if (v16 <= 0) {
            if (v14 > 0) {
                int32_t res = ((struct ObjUntyped *)(ret))->Table4e3564_IsByteLessThan(ret);
                if (res == 0) {
                    return 0;
                }
                count++;
                stack[count - 1] = v14;
            } else {
                return 0;
            }
        } else {
            int32_t res = ((struct ObjUntyped *)(ret))->Table4e3564_IsByteLessThan(ret);
            if (res != 0) {
                count++;
                stack[count - 1] = v14;
            }
            res = ((struct ObjUntyped *)(ret))->Table4e3564_IsByteLessThan(ret);
            if (res == 0) {
                return 0;
            }
            stack[count - 1] = v16;
        }

        if (count < 0) {
            return 1;
        }
    }
}

/* 0x40c090 */
uint32_t AM_FASTCALL fn_40c090(uint32_t arg_1, uint32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x40c090);

    if (arg_3 == 0) {
        return 0;
    }

    uint32_t shift_amount = g_4e2fa4 & 0x1f;

    uint32_t loc_a = (arg_1 & g_mapCoordMask)
                     | (((uint32_t)((int32_t)arg_1 >> shift_amount)) << 16);
    uint32_t loc_b = (arg_2 & g_mapCoordMask)
                     | (((uint32_t)((int32_t)arg_2 >> shift_amount)) << 16);

    return Table4af4c0_WalkWithinRange_40be20(&loc_a, &loc_b, (void *)(intptr_t)arg_3);
}

/* 0x40c0f0 */
uint32_t ObjUntyped::Rec4e30ec_InitFromTable_40c0f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40c0f0);

    struct MapObject *record = (struct MapObject *)(uintptr_t)(uint32_t)arg_1;
    struct AiKeyEntry *entry = Tables4ff2c4_4feaf8_FindRecordByKey(record->field_0x068,
                                        record->field_0x06a,
                                        (uint8_t)record->animation_state);
    if (entry == NULL) {
        record->max_health = 0;
        record->field_0x01c = 0;
        record->field_0x073 = 0;
        record->field_0x06f = 0;
        record->cell_value_4e3564 = 0;
        record->field_0x078 = 0;
        record->damage_reduction = 0;
        return 0;
    }

    record->max_health = entry->field_0x00a;
    record->field_0x01c = entry->field_0x00a;
    record->field_0x073 = entry->height;
    record->field_0x06f = entry->cell_4e3554_increment;
    record->cell_value_4e3564 = entry->cell_value_4e3564;
    record->field_0x078 = entry->field_0x00f;
    record->damage_reduction = entry->damage_reduction;

    if (record->field_0x068 == 0) {
        int32_t index = record->field_0x06a;
        if (index >= 0xd4 && index <= 0xe0)
            record->object_layer = 0;
        return (uint32_t)index;
    }

    if (record->field_0x068 == 1) {
        record->object_layer = 0;
        return 0;
    }

    if (record->field_0x068 == 25) {
        int32_t index = (int32_t)record->field_0x06a - 2;
        if ((uint32_t)index <= 25) {
            if (index <= 3 || (index >= 8 && index <= 10) || index == 18 || index >= 20)
                record->object_layer = 0;
        }
        return (uint32_t)index;
    }

    return (uint32_t)((int32_t)record->field_0x068 - 25);
}

/* 0x40c1d0 */
uint32_t AM_FASTCALL Rec4e30ec_ResolveArmyAndInit_40c1d0(struct MapObject *rec, uint32_t arg_2)
{
    AM_TRACE(0x40c1d0);

    uint32_t army = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218((int32_t)rec->field_0x074);
    rec->field_0x074 = (int8_t)army;

    switch ((int32_t)rec->field_0x068) {
    case 0:
        rec->army_list_class = 8;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 9:
    case 20:
    case 23:
        rec->army_list_class = 8;
        rec->field_0x070 |= 0x2;
        break;
    case 7:
    case 12:
    case 13:
    case 17:
        rec->army_list_class = 7;
        rec->field_0x070 |= 0x2;
        break;
    case 10:
    case 11:
    case 18:
        rec->army_list_class = 6;
        rec->field_0x070 |= 0x2;
        break;
    case 25:
        rec->army_list_class = 8;
        rec->field_0x070 |= 0x2;
        ((struct ObjUntyped *)((uint32_t)(int32_t)rec->field_0x06a))->Army_IncrementByteTable4f91a4_419e80();
        rec->weapon = Obj446190_Init_446190(rec->weapon, (int32_t)rec->field_0x06a, (int32_t)rec->olay_property);
        if (rec->field_0x06a == 25) {
            g_4fdfd0 += (uint32_t)rec->olay_property;
        }
        break;
    default:
        break;
    }

    ObjHead_449bd0(rec, army, (uint32_t)(uint8_t)rec->army_list_class, (uint32_t)(int32_t)rec->field_0x068, arg_2);
    ObjHead_449bf0((struct ObjHead *)rec, &rec->field_0x08c);
    ((struct ObjHead *)((struct ObjHead *)rec))->ObjHead_449c80();
    return ((struct ObjUntyped *)((int32_t)(uintptr_t)rec))->Rec4e30ec_InitFromTable_40c0f0();
}

/* 0x40c310 */
void ImageTables4e3124_ReleaseAndFreeAll(void)
{
    IDirectDrawSurface *surface;

    AM_TRACE(0x40c310);

    if (g_4e3ab4 == 0) {
        return;
    }

    surface = g_tileSurface;
    if (surface != NULL) {
        IDirectDrawSurface_Release(surface);
    }
    g_tileSurface = NULL;

    if (g_4bcd04 == 0) {
        int32_t g;
        for (g = 0; g < 26; g++) {
            struct ObjectAnimation *desc = g_4e3124_groups[g];
            if (desc != NULL) {
                int32_t i;
                for (i = 0; i < (int32_t)g_4e30f0_counts[g]; i++, desc++) {
                    int32_t j;
                    for (j = 0; j < (int32_t)desc->image_count; j++) {
                        ((struct Image *)((struct Image *)&desc->images[j]))->Image_Release();
                    }
                    lib_free(desc->images);
                }
            }
        }
    }

    g_4e3ab4 = 0;
}

/* 0x40c3d0 */
uint32_t PlayState_FreeAllBuffersAndTables(void)
{
    AM_TRACE(0x40c3d0);
    uint32_t result;

    if (g_4e3ab0 == 0) {
        return 0;
    }

    struct MapTileLayer {
        uint8_t unknown_0x000[8];
        uint16_t *field_0x008;
    };
    AM_STATIC_ASSERT(sizeof(struct MapTileLayer) == 12, "MapTileLayer stride");
    struct MapTileLayer *layers = (struct MapTileLayer *)a_4e306c;
    for (int32_t i = 0; i < (int32_t)g_mapTileLayerCount; ++i) {
        if (layers[i].field_0x008 != NULL) {
            lib_free(layers[i].field_0x008);
        }
        layers[i].field_0x008 = NULL;
    }
    g_mapTileLayerCount = 0;

    if (g_4e30ec_recs != NULL) {
        int32_t i;
        for (i = 0; i < g_4e30e8_count; i++) {
            struct MapObject *rec = &g_4e30ec_recs[i];
            if (rec != NULL) {
                ((struct ObjUntyped *)((uint32_t)(uintptr_t)&rec->embedded_sprite))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
            }
            if (rec->string != NULL) {
                lib_free(rec->string);
                rec->string = NULL;
            }
            ((struct ObjUntyped *)((int32_t)(uintptr_t)rec))->Obj_FreeField20Block();
        }
        lib_free(g_4e30ec_recs);
        g_4e30ec_recs = NULL;
    }

    if (g_4bcd04 == 0) {
        int32_t i;
        for (i = 0; i < 26; i++) {
            if (g_4e3124_groups[i] != NULL) {
                lib_free(g_4e3124_groups[i]);
                g_4e3124_groups[i] = NULL;
            }
        }
    }

    if (g_4e355c_cells != NULL) {
        lib_free(g_4e355c_cells);
        g_4e355c_cells = NULL;
    }
    if (g_4e3554_cells != NULL) {
        lib_free((void *)g_4e3554_cells);
        g_4e3554_cells = NULL;
    }
    if (g_cellMaxObjValueBytes != 0) {
        lib_free((void *)(uintptr_t)g_cellMaxObjValueBytes);
        g_cellMaxObjValueBytes = 0;
    }
    if (g_mapCellFlags != 0) {
        lib_free((void *)(uintptr_t)g_mapCellFlags);
        g_mapCellFlags = 0;
    }
    if (g_4e354c != 0) {
        lib_free((void *)(uintptr_t)g_4e354c);
        g_4e354c = 0;
    }
    if (g_4e3550 != 0) {
        lib_free((void *)(uintptr_t)g_4e3550);
        g_4e3550 = 0;
    }
    if (g_4e3644 != 0) {
        lib_free((void *)(uintptr_t)g_4e3644);
        g_4e3644 = 0;
    }
    if (g_4e363c_text != NULL) {
        lib_free(g_4e363c_text);
        g_4e363c_text = NULL;
    }
    if (g_objHeaderPtr != 0) {
        lib_free((void *)(uintptr_t)g_objHeaderPtr);
        g_objHeaderPtr = 0;
    }

    ((struct ObjUntyped *)(&g_4e3568_grids[2]))->Array2d_ZeroEntriesFreeAndReset();
    ((struct ObjUntyped *)(&g_4e3568_grids[1]))->Array2d_ZeroEntriesFreeAndReset();
    ((struct ObjUntyped *)(&g_4e3568_grids[0]))->Array2d_ZeroEntriesFreeAndReset();
    ((struct ObjUntyped *)(&g_4e3568_grids[3]))->Array2d_ZeroEntriesFreeAndReset();
    result = Obj4fdfac_FreeAll();
    g_4e3ab0 = 0;

    return result;
}

/* 0x40c5c0 */
uint32_t Set_g_4e30e4_40c5c0(void)
{
    AM_TRACE(0x40c5c0);
    g_4e30e4 = 1;
    return Map_Init_40c630();
}

/* 0x40c5d0 */
uint32_t Copy_40c5d0(void)
{
    AM_TRACE(0x40c5d0);
    g_4e2e00 = g_4e3690;
    g_4e2e04 = g_4e3694;
    g_4e2e08 = g_4e3698;
    g_4e2e0c = g_4e369c;
    return 0;
}

/* 0x40c600 */
uint32_t Globals4e2e18_CopyTo4e2e00_40c600(void)
{
    AM_TRACE(0x40c600);
    g_4e2e00 = g_4e2e18;
    g_4e2e04 = g_4e2e1c;
    g_4e2e08 = g_4e2e20;
    g_4e2e0c = g_4e2e24;
    return 0;
}

/* 0x40c630 */
uint32_t Map_Init_40c630(void)
{
    AM_TRACE(0x40c630);

    uint32_t eax = g_4e2e18;
    uint32_t ecx = g_4e2e1c;
    g_4e3690 = eax;

    eax = g_4e2e20;
    g_4e3694 = ecx;

    ecx = g_4e2e24;
    uint32_t edx = (uint32_t)g_4e2fb4 | ((uint32_t)g_4e2fb6 << 16);

    g_4e3698 = eax;
    g_4e369c = ecx;

    g_viewportWidth = (uint16_t)eax;

    ecx = ecx - 0x5e;
    eax = eax + 0x10;

    g_4e369c = ecx;
    g_4e2fba = (uint16_t)ecx;

    eax = (uint32_t)((int32_t)eax >> 4);
    ecx = ecx + 0x10;

    g_4e2fb0 = (uint16_t)eax;

    eax = (uint32_t)g_viewportWidth | ((uint32_t)g_4e2fba << 16);

    g_4e2de8_pair = edx;

    ecx = (uint32_t)((int32_t)ecx >> 4);
    g_4e2fb2 = (uint16_t)ecx;

    g_viewportSize = eax;
    return eax;
}

/* 0x40c6b0 */
struct MapObject * AM_FASTCALL Table4e31c0_FindEntryAtPoint(int16_t x, int16_t y, int32_t group)
{
    AM_TRACE(0x40c6b0);

    struct MapObject *records = g_4e31c0_groups[group];
    int32_t i;

    if (g_4e318c_counts[group] <= 0)
        return NULL;

    for (i = 0; i < g_4e318c_counts[group]; i++) {
        struct MapObject *rec = &records[i];
        struct ObjE4Image *img = rec->sprite_image;
        int16_t point[2];
        DDSURFACEDESC desc;

        if (rec->field_0x06a == -1 || img == NULL)
            continue;

        point[0] = (int16_t)(img->hotspot_x - rec->field_0x08c + x);
        point[1] = (int16_t)(img->hotspot_y - rec->position_y + y);
        if (Rect_ContainsPoint16(&img->source_rect_left, point) == 0)
            continue;

        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);

        if (img->mask != NULL) {
            int32_t t = img->image_width + 7;
            int32_t pitch = ((t + ((t >> 31) & 7)) >> 3) & ~3;
            uint8_t *bits = (uint8_t *)img->mask;

            if (bits[pitch * point[1] + point[0]] == 0)
                return NULL;
        } else if (img->flag_bits & 4) {
            if (PointHitTest_403fd0(
                    (uint32_t)(uint16_t)point[0] | ((uint32_t)(uint16_t)point[1] << 16),
                    (uint32_t)(uint16_t)point[1],
                    img->sprite_data) == 0)
                return NULL;
        } else if (img->flag_bits & 0x18) {
            if (Rle_HitTestPoint(
                    (uint32_t)(uint16_t)point[0] | ((uint32_t)(uint16_t)point[1] << 16),
                    (uint32_t)(uint16_t)point[1],
                    img->sprite_data) == 0)
                return NULL;
        } else {
            IDirectDrawSurface *surface = img->field_0x000_surface;

            if (IDirectDrawSurface_Lock(surface, NULL, &desc, 0x11, NULL) == 0) {
                uint8_t pixel = ((uint8_t *)desc.lpSurface)[desc.lPitch * point[1] + point[0]];

                IDirectDrawSurface_Unlock(surface, desc.lpSurface);
                if (pixel == img->pixel_value)
                    return NULL;
            }
        }
        return rec;
    }
    return NULL;
}

/* 0x40c870 */
struct MapObject * AM_FASTCALL Table4e31c0_FindEntryHitByPoint(const int16_t *point, int32_t index)
{
    AM_TRACE(0x40c870);

    struct MapObject *group = g_4e31c0_groups[index];
    uint32_t point_bits;
    int32_t i;

    memcpy(&point_bits, point, sizeof(point_bits));
    volatile uint32_t initial_point = point_bits;
    (void)initial_point;

    for (i = 0; i < g_4e318c_counts[index]; i++) {
        struct MapObject *rec = &group[i];
        struct ObjE4Image *image;
        int16_t local[2];

        if (rec->field_0x06a == -1)
            continue;
        image = rec->sprite_image;
        if (image == 0)
            continue;
        local[0] = (int16_t)(image->hotspot_x - rec->field_0x08c + point[0]);
        local[1] = (int16_t)(point[1] + image->hotspot_y - rec->position_y);
        if (!Rect_ContainsPoint16(&image->source_rect_left, local))
            continue;

        uint32_t packed_point = (uint16_t)local[0] | ((uint32_t)(uint16_t)local[1] << 16);
        if (image->flag_bits & 4) {
            if (PointHitTest_403fd0(packed_point, (uint16_t)local[1], image->sprite_data))
                return rec;
            return 0;
        }
        if (image->flag_bits & 0x18) {
            if (Rle_HitTestPoint(packed_point, (uint16_t)local[1], image->sprite_data))
                return rec;
            return 0;
        }
        {
            struct IDirectDrawSurface *surface = image->field_0x000_surface;
            DDSURFACEDESC desc;
            uint8_t pixel;

            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            if (IDirectDrawSurface_Lock(surface, NULL, &desc, DDLOCK_WAIT | DDLOCK_READONLY, NULL))
                return rec;
            pixel = ((const uint8_t *)desc.lpSurface)[desc.lPitch * local[1] + local[0]];
            IDirectDrawSurface_Unlock(surface, desc.lpSurface);
            if (pixel == image->pixel_value)
                return 0;
            return rec;
        }
    }
    return 0;
}

/* 0x40c9e0 */
int32_t AM_FASTCALL Table4e31c0_FindEntryWhoseAdjustedRectContainsPoint(uint32_t point, int32_t group_index)
{
    AM_TRACE(0x40c9e0);
    int16_t count = g_4e318c_counts[group_index];
    if (count <= 0)
        return 0;

    struct MapObject *group = g_4e31c0_groups[group_index];
    for (int32_t index = 0; index < count; ++index) {
        struct MapObject *entry = &group[index];
        if (entry->field_0x06a != -1) {
            struct ObjE4Image *image = entry->sprite_image;
            int32_t half_width =
                (image->image_width - image->source_rect_left) / 2 - 0x10;
            int32_t half_height =
                (image->image_height - image->source_rect_top) / 2 - 0x10;
            int32_t rect[4];

            rect[0] = image->source_rect_left + entry->field_0x08c + half_width;
            rect[1] = image->source_rect_top + entry->position_y + half_height;
            rect[2] = image->image_width + entry->field_0x08c - half_width;
            rect[3] = image->image_height + entry->position_y - half_height;

            if (Rect_ContainsPoint16(rect, (void *)(uintptr_t)point) != 0)
                return (int32_t)(uintptr_t)entry;
        }
    }

    return 0;
}

/* 0x40cb00 */
uint32_t AM_FASTCALL Map_FillCellIndexesOfRect(const struct Rec42e950Area *rect, int32_t *dst, int32_t limit)
{
    AM_TRACE(0x40cb00);

    int32_t row_end = (rect->bottom >> 4) + 1;
    int32_t col_start = rect->left >> 4;
    int32_t col_end = (rect->right >> 4) + 1;
    int32_t row_start = rect->top >> 4;
    int32_t count = 0;

    if (row_start < row_end) {
        for (int32_t row = row_start; row < row_end; row++) {
            if (col_start < col_end) {
                int32_t col = col_start;
                do {
                    dst[count] = row * g_4e2f9c + col;
                    count++;
                    if (count >= limit)
                        return (uint32_t)count;
                    col++;
                } while (col < col_end);
            }
        }
    }
    return (uint32_t)count;
}

/* 0x40cb80 */
uint32_t AM_FASTCALL Obj_InitCellMask_40cb80(struct ObjE4 *obj, struct CellMask810 *mask)
{
    AM_TRACE(0x40cb80);

    memset(mask, 0, sizeof *mask);

    struct ObjE4Image *img = obj->current_image;
    int32_t x = obj->x - img->hotspot_x;
    int32_t y = obj->y - img->hotspot_y;
    uint8_t val = (uint8_t)((img->flag_bits >> 7) & 1);

    mask->first_column = x >> 4;
    mask->first_row = y >> 4;
    mask->end_column = ((x + img->image_width) >> 4) + 1;
    mask->end_row = ((y + img->image_height) >> 4) + 1;

    uint32_t k = 0;
    for (int32_t row = mask->first_row; row < mask->end_row; row++) {
        for (int32_t col = mask->first_column; col < mask->end_column; col++) {
            mask->cells[k++] = val;
        }
    }

    return 1;
}

/* 0x40cc10 */
int32_t AM_FASTCALL Obj_BuildCellMaskFromSurface_40cc10(struct ObjE4 *obj, struct CellMask810 *mask)
{
    AM_TRACE(0x40cc10);
    DDSURFACEDESC desc;
    int32_t result = 0;
    uint32_t k = 0;

    memset(mask, 0, sizeof *mask);
    struct ObjE4Image *img = obj->current_image;
    if (img->flag_bits & 0x20)
        return 0;
    if ((img->flag_bits & 0x1e) || !(img->flag_bits & 0x80))
        return Obj_InitCellMask_40cb80(obj, mask);
    if (img->field_0x000_surface == NULL)
        return 0;

    desc.dwSize = sizeof desc;
    if (IDirectDrawSurface_Lock(img->field_0x000_surface, NULL, &desc, DDLOCK_WAIT, NULL) != 0)
        return 0;

    img = obj->current_image;
    int32_t x = obj->x - img->hotspot_x;
    int32_t y = obj->y - img->hotspot_y;
    mask->first_column = x >> 4;
    mask->first_row = y >> 4;
    mask->end_row = ((img->image_height + y) >> 4) + 1;
    mask->end_column = ((img->image_width + x) >> 4) + 1;

    uint8_t *row = (uint8_t *)desc.lpSurface;
    uint8_t key = *row;
    int32_t startx = (x & 0xfff0) - x;
    int32_t w = img->image_width;
    int32_t h = img->image_height;
    int32_t cy = (y & 0xfff0) - y;
    int32_t remy = h - cy;

    for (; cy < h; cy += 16, remy -= 16) {
        int32_t bh = 16;
        if (cy < 0)
            bh = cy + 16;
        if (bh + cy >= h)
            bh = remy;

        uint8_t *cell = row;
        int32_t cx = startx;
        int32_t remx = w - cx;
        for (; cx < w; cx += 16, remx -= 16) {
            int32_t bw = 16;
            if (cx < 0)
                bw = cx + 16;
            if (bw + cx >= w)
                bw = remx;

            int32_t found = 0;
            uint8_t *p = cell;
            for (int32_t j = 0; j < bh; j++) {
                for (int32_t i = 0; i < bw; i++) {
                    if (p[i] != key)
                        found = 1;
                }
                p += desc.lPitch;
                if (found)
                    break;
            }
            if (found) {
                mask->cells[k] = 1;
                result = 1;
            }
            cell += bw;
            k++;
        }
        row += bh * desc.lPitch;
    }

    IDirectDrawSurface_Unlock(img->field_0x000_surface, desc.lpSurface);
    return result;
}

/* 0x40ce70 */
uint32_t AM_FASTCALL Rec4e30ec_UpdateCells_40ce70(struct MapObject *rec, void *prev, uint32_t value)
{
    AM_TRACE(0x40ce70);

    const struct CellMask810 *old = (const struct CellMask810 *)prev;
    struct CellMask810 mask;
    int32_t use_42c330 = 0;
    int32_t step_count = -1;

    if ((rec->field_0x070 & 0x20) != 0 || (rec->embedded_sprite & 1) == 0 ||
        rec->field_0x06f == 0 || rec->sprite_image == NULL)
        return 0;

    struct ObjE4Image *img = rec->sprite_image;
    if (rec->field_0x068 == 0x14) {
        use_42c330 = 1;
        step_count = rec->field_0x074;
    }
    if (img->mask != NULL)
        ObjE4_BuildCellMask_40d1a0((int32_t)(uintptr_t)&rec->embedded_sprite, &mask);
    else if ((img->flag_bits & 0x20) != 0)
        ObjE4_FillRectCellMask_40d0d0((struct ObjE4 *)&rec->embedded_sprite, &mask);
    else
        Obj_BuildCellMaskFromSurface_40cc10((struct ObjE4 *)((int32_t)(uintptr_t)&rec->embedded_sprite), &mask);

    int32_t k = 0;
    int32_t row;
    for (row = mask.first_row; row < mask.end_row; row++) {
        int32_t col = mask.first_column;
        int32_t cell = row * g_4e2f9c + col;
        for (; col < mask.end_column; col++, cell++, k++) {
            if (old != NULL) {
                int32_t changed;
                if (row < old->first_row || row >= old->end_row ||
                    col < old->first_column || col >= old->end_column)
                    changed = mask.cells[k] != 0;
                else
                    changed = old->cells[(row - old->first_row) *
                                                   (old->end_column - old->first_column) +
                                               col - old->first_column] != mask.cells[k];
                if (changed) {
                    int16_t point[2];
                    point[0] = (int16_t)((col << 4) + 8);
                    point[1] = (int16_t)((row << 4) + 8);
                    struct Obj42ff20 *o;
                    for (o = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)(point))->Grid_CollectHitsAtPoint(); o != NULL;
                         o = o->field_0x060) {
                        if ((const void *)o == (const void *)rec)
                            continue;
                        switch (((int32_t)o->head.field_0x000 >> 22) & 0xf) {
                        case 3:
                        case 5:
                        case 6:
                        case 10:
                            ObjKind_Dispatch3Args_431f60(&o->head, (int32_t)value, 0, (uint32_t *)point, 0);
                            break;
                        }
                    }
                }
            }
            if (mask.cells[k] != 0) {
                if (use_42c330)
                    Grid608434_SetBit_42c330(cell, step_count);
                ((uint8_t *)g_4e3554_cells)[cell] += rec->field_0x06f;
                ((struct ObjUntyped *)(cell))->Map_SetBitsFromStepCounts_42a820();
                if (rec->cell_value_4e3564 > ((uint8_t *)(uintptr_t)g_cellMaxObjValueBytes)[cell])
                    ((uint8_t *)(uintptr_t)g_cellMaxObjValueBytes)[cell] = rec->cell_value_4e3564;
                if ((rec->field_0x070 & 2) != 0)
                    ((uint8_t *)(uintptr_t)g_mapCellFlags)[cell] |= 2;
            }
        }
    }
    return (uint32_t)row;
}

/* 0x40d0d0 */
int32_t AM_FASTCALL ObjE4_FillRectCellMask_40d0d0(struct ObjE4 *obj, struct CellMask810 *mask)
{
    AM_TRACE(0x40d0d0);
    memset(mask, 0, sizeof *mask);
    struct ObjE4Image *img = obj->current_image;
    if (img->right == img->left || img->bottom == img->top)
        return 0;
    int32_t x = obj->x - img->hotspot_x;
    int32_t y = obj->y - img->hotspot_y;
    mask->end_column = ((x + img->right) >> 4) + 1;
    mask->first_column = (x + img->left) >> 4;
    mask->first_row = (y + img->top) >> 4;
    mask->end_row = ((y + img->bottom) >> 4) + 1;
    int32_t set = 0, k = 0;
    for (int32_t row = mask->first_row; row < mask->end_row; row++)
        for (int32_t col = mask->first_column; col < mask->end_column; col++) {
            set = 1;
            mask->cells[k++] = 1;
        }
    return set;
}

/* 0x40d1a0 */
uint32_t AM_FASTCALL ObjE4_BuildCellMask_40d1a0(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x40d1a0);
    const struct ObjE4 *obj = (const struct ObjE4 *)(uintptr_t)arg_1;
    struct CellMask810 *out = (struct CellMask810 *)arg_2;
    const struct ObjE4Image *img;
    const uint8_t *mask;
    uint32_t any = 0;
    int32_t x0, y0, x1, y1;
    int32_t cols, row_bits, row_bytes, x_mod16, parity, mask_idx, y;
    uint32_t base_off, row_off;

    memset(out, 0, sizeof(*out));

    img = obj->current_image;
    mask = (const uint8_t *)img->mask;
    x0 = (int32_t)obj->x - (int32_t)img->hotspot_x;
    y0 = (int32_t)obj->y - (int32_t)img->hotspot_y;
    y1 = (int32_t)((uint32_t)img->image_height + (uint32_t)y0);
    x1 = (int32_t)((uint32_t)img->image_width + (uint32_t)x0);

    out->first_column = x0 >> 4;
    out->first_row = y0 >> 4;
    out->end_column = (x1 >> 4) + 1;
    out->end_row = (y1 >> 4) + 1;

    cols = (x1 >> 4) + 1 - (x0 >> 4);
    row_bits = (int32_t)((uint32_t)x1 - (uint32_t)x0 + 31U);
    row_bits = (int32_t)((uint32_t)x1 - (uint32_t)(row_bits % 32) - (uint32_t)x0 + 31U);
    row_bytes = row_bits >> 3;
    if (row_bits == 0)
        return 0;

    x_mod16 = x0 % 16;
    if (x_mod16 < 8) {
        parity = 1;
        mask_idx = 8 - x_mod16;
    } else {
        parity = 0;
        mask_idx = 16 - x_mod16;
    }

    base_off = (uint32_t)row_bytes * (uint32_t)y0;
    row_off = base_off;
    for (y = y0; y < y1; y++, row_off += (uint32_t)row_bytes) {
        int32_t col = 0;
        int32_t byte_idx = (int32_t)(row_off - base_off);
        do {
            if (parity == byte_idx % 2) {
                if (((const uint8_t *)a_4b0228)[mask_idx] & mask[byte_idx]) {
                    any = 1;
                    out->cells[((y >> 4) - (y0 >> 4)) * cols + col] = 1;
                }
                col++;
                if (col == cols)
                    break;
                if (((const uint8_t *)a_4b0230)[mask_idx] & mask[byte_idx]) {
                    any = 1;
                    out->cells[((y >> 4) - (y0 >> 4)) * cols + col] = 1;
                }
            } else if (mask[byte_idx] != 0) {
                any = 1;
                out->cells[((y >> 4) - (y0 >> 4)) * cols + col] = 1;
            }
            byte_idx++;
        } while (byte_idx % row_bytes != 0);
    }
    return any;
}

/* 0x40d3a0 */
uint32_t AM_FASTCALL ObjE4_BuildCellMaskAndApplyToGrids_40d3a0(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x40d3a0);

    struct MapObject *rec = (struct MapObject *)(uintptr_t)arg_1;
    struct CellMask810 *mask = (struct CellMask810 *)arg_2;
    struct CellMask810 local;
    struct ObjE4 *obj;
    struct ObjE4Image *img;

    obj = (struct ObjE4 *)&rec->embedded_sprite;
    if (obj->x == 0 && obj->y == 0)
        return 0;
    if (rec->field_0x06f == 0 || rec->sprite_image == NULL)
        return 0;
    img = rec->sprite_image;
    if (mask == NULL)
        mask = &local;

    if (img->mask != NULL)
        ObjE4_BuildCellMask_40d1a0((int32_t)(uintptr_t)&rec->embedded_sprite, mask);
    else if ((img->flag_bits & 0x20) != 0)
        ObjE4_FillRectCellMask_40d0d0((struct ObjE4 *)&rec->embedded_sprite, mask);
    else
        Obj_BuildCellMaskFromSurface_40cc10((struct ObjE4 *)&rec->embedded_sprite, mask);

    int32_t k = 0;
    int32_t row;
    for (row = mask->first_row; row < mask->end_row; row++) {
        int32_t col = mask->first_column;
        int32_t cell = row * g_4e2f9c + col;
        for (; col < mask->end_column; col++, cell++, k++) {
            if (mask->cells[k] != 0) {
                ((uint8_t *)g_4e3554_cells)[cell] -= rec->field_0x06f;
                ((struct ObjUntyped *)(cell))->Map_SetBitsFromStepCounts_42a820();
                if (((uint8_t *)(uintptr_t)g_cellMaxObjValueBytes)[cell] == rec->cell_value_4e3564)
                    ((uint8_t *)(uintptr_t)g_cellMaxObjValueBytes)[cell] = 0;
            }
        }
    }
    return 0;
}

/* 0x40d4a0 */
uint32_t AM_FASTCALL Map_GetCellByteAheadOfPointByHeading(void *point, int16_t heading)
{
    AM_TRACE(0x40d4a0);

    struct Obj696eacPos16 *pos = (struct Obj696eacPos16 *)point;
    int32_t y_step = (int32_t)(int64_t)(g_4e9f78_dir_dy[heading] * *(const double *)&g_4a0828);
    int32_t x_step = (int32_t)(int64_t)(g_4ea778_dir_dx[heading] * *(const double *)&g_4a0828);
    int32_t row = ((int16_t)y_step + pos->y) >> 4;
    int32_t col = ((int16_t)x_step + pos->x) >> 4;
    int32_t offset = row * g_4e2f9c + col;
    uint32_t base = (uint32_t)(uintptr_t)g_4e3554_cells;

    return (base & 0xffffff00u) |
           (uint32_t)(uint8_t)g_4e3554_cells[offset];
}

/* 0x40d500 */
uint32_t Obj4490d0::Obj_PlaySoundIfField4Nonzero_40d500(void)
{
    struct Obj4490d0 * arg_1 = this;
    AM_TRACE(0x40d500);
    if (arg_1->field_0x004_low != 0) {
        return Obj_PlaySoundWithZeroArg_434b90(arg_1->field_0x004_low, arg_1->point_y,
                         0x7f, 0, 0x45, 0, 0, 0, 0, 0xffffffff);
    }
    return (uint32_t)(uintptr_t)arg_1;
}

/* 0x40d530 */
uint32_t Counter4e3ab8_IncrementMod29(void)
{
    AM_TRACE(0x40d530);
    uint32_t val = g_4e3ab8;
    val++;
    g_4e3ab8 = val % 0x1d;
    return val / 0x1d;
}

/* 0x40d550 */
uint32_t AM_STDCALL PlaySoundFromTable4b0238_40d550(uint32_t a1, int32_t a2)
{
    AM_TRACE(0x40d550);
    if (g_4e3abc == 0) {
        return 0;
    }
    if (a2 >= 0x180) {
        return 0;
    }
    uint16_t lo = (uint16_t)(a1 + g_4e2fb4);
    uint16_t hi = (uint16_t)((uint16_t)a2 + g_4e2fb6);
    uint32_t packed_a1 = (uint32_t)lo | ((uint32_t)hi << 16);
    uint32_t packed_dx = (uint32_t)hi | ((uint32_t)(uint16_t)a2 << 16);
    uint32_t idx = g_4e3ab8;
    uint32_t ptr_val = g_4b0238_recs[idx].base_index;
    if (ptr_val == 0) {
        return 1;
    }
    Obj_PlaySoundWithZeroArg_434b90(packed_a1, packed_dx, ptr_val, 0, 0x45, g_4b0238_recs[idx].field_0x004, 0, 1,
              g_4f7944, 0xffffffffu);
    return 1;
}

/* 0x40d5d0 */
uint32_t AM_FASTCALL IntArray_ContainsValue(int32_t arg_1, void *arg_2, int32_t arg_3)
{
    AM_TRACE(0x40d5d0);
    int esi = 0;
    int eax = 0;
    int *edx = (int *)arg_2;

    while (1) {
        if (esi >= arg_3) {
            break;
        }
        if (arg_1 == *edx) {
            eax = 1;
            break;
        }
        esi++;
        edx++;
    }

    return (uint32_t)eax;
}

/* 0x40d600 */
uint32_t AM_FASTCALL fn_40d600(struct ObjE4 *obj, uint32_t arg_2)
{
    AM_TRACE(0x40d600);

    struct ObjE4Image *img = obj->current_image;

    if (img != NULL && img->mask != NULL) {
        int32_t loc_8;
        int32_t loc_c;
        int32_t loc_10;
        int32_t loc_14;

        loc_8 = (int32_t)obj->x - (int32_t)img->hotspot_x;
        loc_10 = (int32_t)img->image_width + loc_8;
        loc_c = (int32_t)obj->y - (int32_t)img->hotspot_y;
        loc_14 = (int32_t)img->image_height + loc_c;

        uint8_t ret = Rect_ContainsPoint16(&loc_8, (void *)(arg_2));
        if (ret != 0) {
            return ((struct ObjE4 *)(obj))->ObjE4_AnyImageMaskBitSetInTileSpan_40d710();
        }
        return ret;
    }

    if (img != NULL && (img->flag_bits & 0x20) != 0) {
        return ObjE4_ContainsPoint_40d6b0((struct ObjE4 *)((uint32_t)(uintptr_t)obj), (const short *)(arg_2));
    }

    int32_t loc_8;
    int32_t loc_c;
    int32_t loc_10;
    int32_t loc_14;

    loc_8 = (int32_t)obj->x - (int32_t)img->hotspot_x;
    loc_10 = (int32_t)img->image_width + loc_8;
    loc_c = (int32_t)obj->y - (int32_t)img->hotspot_y;
    loc_14 = (int32_t)img->image_height + loc_c;

    return Rect_ContainsPoint16(&loc_8, (void *)(arg_2));
}

/* 0x40d6b0 */
uint32_t AM_FASTCALL ObjE4_ContainsPoint_40d6b0(struct ObjE4 *obj, const int16_t *point)
{
    AM_TRACE(0x40d6b0);

    struct ObjE4Image *img = obj->current_image;
    int32_t dx = (int32_t)obj->x - (int32_t)img->hotspot_x;
    int32_t dy = (int32_t)obj->y - (int32_t)img->hotspot_y;
    uint32_t bounds[4];

    bounds[0] = img->left + (uint32_t)dx;
    bounds[1] = img->top + (uint32_t)dy;
    bounds[2] = img->right + (uint32_t)dx;
    bounds[3] = img->bottom + (uint32_t)dy;

    return (uint32_t)Rect_ContainsPoint16(bounds, (void *)point);
}

/* 0x40d710 */
uint32_t ObjE4::ObjE4_AnyImageMaskBitSetInTileSpan_40d710(void)
{
    struct ObjE4 * obj = this;
    struct ObjE4Image *img;
    const uint8_t *mask;
    const uint8_t *hi_masks;
    const uint8_t *lo_masks;
    int32_t x0;
    int32_t y0;
    int32_t x1;
    int32_t y1;
    int32_t cell_cols;
    int32_t w_pad;
    int32_t row_bits;
    int32_t row_bytes;
    int32_t x0_mod16;
    int32_t boundary_parity;
    int32_t mask_idx;
    int32_t y;
    uint32_t base_off;
    uint32_t row_off;

    AM_TRACE(0x40d710);
    img = obj->current_image;
    mask = (const uint8_t *)img->mask;
    x0 = (int32_t)obj->x - (int32_t)img->hotspot_x;
    y0 = (int32_t)obj->y - (int32_t)img->hotspot_y;
    y1 = (int32_t)((uint32_t)img->image_height + (uint32_t)y0);
    x1 = (int32_t)((uint32_t)img->image_width + (uint32_t)x0);

    cell_cols = (int32_t)((uint32_t)(x1 >> 4) - (uint32_t)(x0 >> 4) + 1U);

    w_pad = (int32_t)((uint32_t)x1 - (uint32_t)x0 + 31U);
    row_bits = (int32_t)((uint32_t)x1 - (uint32_t)(w_pad % 32) - (uint32_t)x0 + 31U);
    row_bytes = row_bits >> 3;
    if (row_bits == 0) {
        return 0U;
    }

    x0_mod16 = x0 % 16;
    if (x0_mod16 < 8) {
        boundary_parity = 1;
        mask_idx = 8 - x0_mod16;
    } else {
        boundary_parity = 0;
        mask_idx = 16 - x0_mod16;
    }

    if (y0 >= y1) {
        return 0U;
    }

    hi_masks = (const uint8_t *)a_4b0228;
    lo_masks = (const uint8_t *)a_4b0230;
    base_off = (uint32_t)row_bytes * (uint32_t)y0;
    row_off = base_off;

    for (y = y0; y < y1; y++) {
        int32_t cell_col = 0;
        int32_t byte_idx = (int32_t)(row_off - base_off);
        do {
            uint8_t mask_byte = mask[byte_idx];
            if (boundary_parity == (byte_idx % 2)) {
                if ((hi_masks[mask_idx] & mask_byte) != 0) {
                    return 1U;
                }
                cell_col = (int32_t)((uint32_t)cell_col + 1U);
                if (cell_col == cell_cols) {
                    break;
                }
                if ((lo_masks[mask_idx] & mask_byte) != 0) {
                    return 1U;
                }
            } else if (mask_byte != 0) {
                return 1U;
            }
            byte_idx = (int32_t)((uint32_t)byte_idx + 1U);
        } while ((byte_idx % row_bytes) != 0);
        row_off += (uint32_t)row_bytes;
    }

    return 0U;
}

/* 0x40d860 */
int32_t AM_FASTCALL ObjE4_GetBestCellValue_40d860(struct ObjE4 *obj, struct CellByteMap *grid)
{
    AM_TRACE(0x40d860);
    struct CellMask810 mask;
    struct tagRECT bounds;
    struct tagRECT cells;
    struct tagRECT clip;
    struct ObjE4Image *img;
    int32_t best = 0;

    cells.left = grid->cell_rect.left << 4;
    cells.top = grid->cell_rect.top << 4;
    cells.right = grid->cell_rect.right << 4;
    cells.bottom = grid->cell_rect.bottom << 4;
    img = obj->current_image;
    bounds.left = obj->x - img->hotspot_x;
    bounds.right = img->image_width + bounds.left;
    bounds.top = obj->y - img->hotspot_y;
    bounds.bottom = img->image_height + bounds.top;
    if (Rect_Intersect(&bounds, &cells, 0) == 0)
        return best;

    img = obj->current_image;
    if (img->mask != 0)
        ObjE4_BuildCellMask_40d1a0((int32_t)(uintptr_t)obj, &mask);
    else if (img->flag_bits & 0x20)
        ObjE4_FillRectCellMask_40d0d0(obj, &mask);
    else
        Obj_BuildCellMaskFromSurface_40cc10((struct ObjE4 *)((int32_t)(uintptr_t)obj), &mask);

    if (Rect_Intersect((const struct tagRECT *)&mask, &grid->cell_rect, &clip) != 0) {
        int32_t row = clip.top;
        int32_t i = (row - grid->cell_rect.top) * (grid->cell_rect.right - grid->cell_rect.left);
        for (; row < clip.bottom; row++) {
            int32_t col;
            for (col = grid->cell_rect.left; col < grid->cell_rect.right; col++, i++) {
                if (col >= clip.left && col < clip.right) {
                    int32_t value = grid->cell_values[i];
                    if (value != 0
                        && mask.cells[(row - mask.first_row) * (mask.end_column - mask.first_column)
                                            + col - mask.first_column] != 0
                        && value >= best)
                        best = value;
                }
            }
        }
    }
    return best;
}

/* 0x40d9d0 */
uint32_t AM_FASTCALL fn_40d9d0(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x40d9d0);
    uint32_t v0 = lib_malloc(0);
    struct S40d9d0 {
        uint16_t field_0x000;
        uint32_t field_0x004;
    };
    struct S40d9d0 *ptr = (struct S40d9d0 *)arg_2;
    ptr->field_0x004 = v0;
    ptr->field_0x000 = 0;
    return 0;
}

/* 0x40d9f0 */
void ObjectAnimation_UpdateFrames_40d9f0(void)
{
    struct Rec4e322c *entries = (struct Rec4e322c *)a_4e322c;
    struct ObjectAnimation *const *groups = (struct ObjectAnimation *const *)a_4e3124;
    int32_t i;

    AM_TRACE(0x40d9f0);
    if (g_4bcd04 != 0) {
        return;
    }
    for (i = 0; i < (int32_t)(int16_t)g_objectAnimationGroupCount; i++) {
        struct Rec4e322c *entry = &entries[i];
        struct MapObject *rec = entry->record;
        struct ObjectAnimation *desc = &groups[rec->field_0x068][rec->frame_index];
        if (rec->animation_state == 0) {
            if (entry->elapsed_ms < desc->frame_count) {
                entry->elapsed_ms = (int16_t)((uint16_t)g_game->frame_delta_ms + (uint16_t)entry->elapsed_ms);
            } else {
                int16_t frame;
                entry->elapsed_ms = 0;
                frame = (int16_t)(((int32_t)entry->frame_index + 1) % (int32_t)desc->frame_count_divisor);
                entry->frame_index = frame;
                if (frame == 0) {
                    rec->sprite_image = desc->images;
                } else {
                    rec->sprite_image = desc->images + ((int32_t)desc->image_count + (int32_t)frame - 1);
                }
                ObjE4_ForceRelinkGridCells_42d4e0(&entry->record->embedded_sprite, 1U);
            }
        }
    }
}

/* 0x40dab0 */
int32_t ObjUntyped::JoinTextFiles_FreePrevious_40dab0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40dab0);
    int32_t esi = g_4e363c;
    ((struct ObjUntyped *)(arg_1))->JoinTextFiles();
    if (esi != g_4e363c) {
        lib_free((void *)esi);
    }
    return g_4e363c;
}

/* 0x40dae0 */
int32_t ObjUntyped::ObjHeader_LoadAndFreeReplaced(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40dae0);
    int32_t esi = g_objHeaderPtr;
    ((struct ObjUntyped *)(arg_1))->ObjHeader_Load();
    if (esi != g_objHeaderPtr) {
        lib_free((void *)esi);
    }
    return g_objHeaderPtr;
}
