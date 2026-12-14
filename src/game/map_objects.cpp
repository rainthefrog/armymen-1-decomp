#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x409d90 */
int32_t AM_FASTCALL File_ReadAllWithChecksum(uint32_t filename, void *size_output, void *checksum_output)
{
    uint32_t *size_pointer = (uint32_t *)size_output;
    int32_t *checksum_pointer = (int32_t *)checksum_output;

    uint32_t stream = lib_fopen(filename, (uint32_t)(uintptr_t)g_textReadModeRt);
    struct LibFile *file = (struct LibFile *)(uintptr_t)stream;
    *size_pointer = 0;
    if (!stream)
        return 0;
    if (lib_fseek(stream, 0, 2) != 0)
        return 0;

    uint32_t file_size = lib_ftell(stream);
    lib_fseek(stream, 0, 0);

    uint32_t buffer = lib_malloc(file_size + 8);
    uint8_t *bytes = (uint8_t *)(uintptr_t)buffer;
    uint8_t flags = (uint8_t)file->stream_flags;
    uint32_t bytes_read = 0;

    if ((flags & 0x10) == 0) {
        do {
            uint32_t block_bytes = lib_fread(buffer + bytes_read, 1, 0x100, stream);
            bytes_read += block_bytes;
            flags = (uint8_t)file->stream_flags;
            if ((int32_t)bytes_read > (int32_t)file_size || (flags & 0x20) != 0) {
                lib_free(bytes);
                lib_fclose(stream);
                return 0;
            }
        } while ((flags & 0x10) == 0);
    }

    bytes[bytes_read] = 0;
    *size_pointer = bytes_read;
    lib_fclose(stream);

    for (uint32_t i = 0; (int32_t)i < (int32_t)bytes_read; i++)
        *checksum_pointer += (int8_t)bytes[i];

    return (int32_t)buffer;
}

/* 0x409e80 */
int32_t ObjUntyped::Map_JoinScriptFiles(void)
{
    int32_t file_index = (int32_t)this;
    uint32_t file_size = 0;
    int32_t checksum = 0;
    int32_t file_number = file_index + 1;
    uint32_t text_length = 0;
    char path[0x34];
    char *text = (char *)lib_malloc(8);
    text[0] = 0;
    ((struct ObjUntyped *)((int32_t)am_addr_0x4b03f0))->DriveManager_ChdirDotThenPath();
    for (int32_t i = 0; i < g_textNameCount; i++) {
        const char *basename = g_textNames[i];
        if (strcmp(basename, (const char *)am_addr_0x4b03e8) == 0)
            lib_sprintf(path, (const char *)am_addr_0x4b03e0, basename);
        else
            lib_sprintf(path, (const char *)am_addr_0x4b03d4, basename, file_number);
        char *file_text = (char *)File_ReadAllWithChecksum((uint32_t)path, &file_size, &checksum);
        char *previous_text = text;
        text = (char *)lib_malloc(text_length + file_size + 9);
        memcpy(text, previous_text, text_length);
        text[text_length] = ' ';
        memcpy(text + text_length + 1, file_text, file_size);
        lib_free(file_text);
        text_length += file_size + 1;
        text[text_length] = 0;
        lib_free(previous_text);
    }
    g_mapScriptText = text;
    return checksum;
}

/* 0x409ff0 */
uint32_t ObjUntyped::Map_LoadObjectScript(void)
{
    int32_t file_index = (int32_t)this;
    uint32_t header_size = 0;
    uint32_t map_size = 0;
    uint32_t allocation_size;
    int32_t checksum = 0;
    char path[0x20];
    char *header_text;
    char *map_text = NULL;
    char *text;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    lib_sprintf(path, g_objectHeaderFilename);
    header_text = (char *)(uintptr_t)File_ReadAllWithChecksum(
        (uint32_t)(uintptr_t)path, &header_size, &checksum);

    if (strlen((const char *)g_objectScriptBasename) != 0) {
        ++file_index;
        lib_sprintf(path, g_numberedScriptFormat, g_objectScriptBasename, file_index);
        map_text = (char *)(uintptr_t)File_ReadAllWithChecksum(
            (uint32_t)(uintptr_t)path, &map_size, &checksum);
    }

    allocation_size = header_size + map_size + 8;
    text = (char *)(uintptr_t)lib_malloc(allocation_size);
    text[0] = 0;
    if (header_text != NULL) {
        memcpy(text, header_text, header_size);
    }
    if (map_text != NULL) {
        memcpy(text + header_size, map_text, map_size);
    }
    text[header_size + map_size] = 0;

    if (header_text != NULL) {
        lib_free(header_text);
    }
    if (map_text != NULL) {
        lib_free(map_text);
    }

    g_objectScriptText = (uint32_t)(uintptr_t)text;
    return (uint32_t)checksum;
}

/* 0x40a120 */
int32_t AM_FASTCALL ObjectDefinition_GetCopyCount(uint32_t type, uint32_t subtype)
{
    struct AiKeyEntry *rec;

    rec = ObjectDefinition_FindByKey(type, subtype, 0);
    if (rec == NULL) {
        return 1;
    }
    return (int32_t)rec->defined_flag;
}

/* 0x40a140 */
uint32_t Map_RebuildObjectGroups(void)
{

    int16_t volatile *const group_counts = (int16_t volatile *)g_objectGroupCounts;
    struct MapObject *volatile *const groups = (struct MapObject *volatile *)g_objectGroups;
    int32_t const group_count = ((uintptr_t)groups - (uintptr_t)group_counts) / sizeof(*group_counts);
    uint32_t extra_objects = 0;

    g_extraParatrooperCount = 0;
    for (int32_t object_index = 0; object_index < g_mapObjectCount; ++object_index) {
        struct MapObject *record = &g_mapObjects[object_index];
        if (group_counts[record->type] == 0)
            continue;

        int32_t copy_count = ObjectDefinition_GetCopyCount(record->type, record->subtype);
        extra_objects += (uint32_t)copy_count - 1;
        record = &g_mapObjects[object_index];
        int32_t group = record->type;
        group_counts[group] = (int16_t)(group_counts[group] + (uint32_t)copy_count - 1);

        int32_t subtype_end = (int32_t)((uint32_t)copy_count + record->subtype);
        if (subtype_end >= g_objectSubtypeCounts[group])
            g_objectSubtypeCounts[group] = (int16_t)((uint32_t)subtype_end + 1);
    }

    uint32_t allocation_size = ((uint32_t)g_mapObjectCount + extra_objects) * sizeof(struct MapObject);
    struct MapObject *records = (struct MapObject *)(uintptr_t)lib_malloc(allocation_size);
    int32_t objects_used = 0;
    for (int32_t group = 0; group < group_count; ++group) {
        if (group_counts[group] == 0)
            continue;

        groups[group] = &records[objects_used];
        for (int32_t object_index = 0; object_index < g_mapObjectCount; ++object_index) {
            struct MapObject *source = &g_mapObjects[object_index];
            if (source->type != group)
                continue;

            int32_t copy_count = ObjectDefinition_GetCopyCount(group, source->subtype);
            if (copy_count <= 1) {
                records[objects_used++] = g_mapObjects[object_index];
                continue;
            }

            struct MapObject *first = &records[objects_used];
            for (int32_t j = 0; j < copy_count; ++j) {
                struct MapObject *record = &first[j];
                *record = g_mapObjects[object_index];
                record->next_peer = &first[(j + 1) % copy_count];
                record->previous_object = &first[(int32_t)((uint32_t)copy_count + j - 1) % copy_count];
                record->subtype = (int16_t)((uint32_t)record->subtype + j + 1);
                if (j != 0) {
                    record->pickup_flags &= 0xf7;
                    record->carry_flags |= 0x80;
                    record->name = NULL;
                }

                const struct AiKeyEntry *definition = ObjectDefinition_FindByKey(record->type, record->subtype, 0);
                if (definition != NULL) {
                    record->layer = (uint32_t)(int32_t)definition->layer;
                    record->max_hit_points = definition->hit_points;
                    record->hit_points = definition->hit_points;
                    record->relative_height = definition->height;
                    record->cell_trace_value = definition->cell_trace_value;
                    record->hit_threshold = definition->hit_threshold;
                    record->damage_reduction = definition->damage_reduction;
                }
            }
            objects_used += copy_count;
        }
    }

    struct MapObject *old_records = g_mapObjects;
    g_mapObjectCount = (int32_t)((uint32_t)g_mapObjectCount + extra_objects);
    lib_free(old_records);
    int32_t skip_remap = g_useImageCache;
    g_mapObjects = records;

    if (skip_remap == 0) {
        for (int32_t group = 0; group < group_count; ++group) {
            if (group_counts[group] == 0)
                continue;

            struct MapObject *first = groups[group];
            int16_t *subtype_indices = (int16_t *)(uintptr_t)lib_malloc((uint32_t)g_objectSubtypeCounts[group] * sizeof(*subtype_indices));
            memset(subtype_indices, 0, (uint32_t)g_objectSubtypeCounts[group] * sizeof(*subtype_indices));
            for (int32_t object_index = 0; object_index < group_counts[group]; ++object_index)
                subtype_indices[first[object_index].subtype] = 1;

            int32_t distinct_count = 0;
            for (int32_t object_index = 0; object_index < g_objectSubtypeCounts[group]; ++object_index) {
                if (subtype_indices[object_index] != 0)
                    subtype_indices[object_index] = (int16_t)distinct_count++;
            }
            g_objectSubtypeCounts[group] = (int16_t)distinct_count;

            int32_t object_index;
            for (object_index = 0; object_index < group_counts[group]; ++object_index)
                first[object_index].animation_index = subtype_indices[first[object_index].subtype];

            lib_free(subtype_indices);
            if (distinct_count != 0) {
                uint32_t allocation_bytes = (uint32_t)distinct_count * sizeof(struct ObjectAnimation);
                struct ObjectAnimation *descriptors = (struct ObjectAnimation *)(uintptr_t)lib_malloc(allocation_bytes);
                g_objectAnimationGroups[group] = descriptors;
                memset(descriptors, 0, allocation_bytes);
            } else {
                g_objectAnimationGroups[object_index] = NULL;
            }
        }
    }

    uint16_t volatile initialized[26] = {0};
    lib_srand(1);
    if (g_reseedObjectRandom != 0) {
        lib_srand(g_sessionStartTime);
        uint32_t random_seed = lib_rand();
        g_sessionStartTime += random_seed;
    }

    for (int32_t object_index = 0; object_index < g_mapObjectCount; ++object_index) {
        MapObject_AssignArmyAndInit(&g_mapObjects[object_index], object_index);
        ++initialized[g_mapObjects[object_index].type];
    }

    for (int32_t object_index = 0; object_index < g_mapObjectCount; ++object_index) {
        struct MapObject *record = &g_mapObjects[object_index];
        if (record->cell_index != 0 && record->type == 9 && record->subtype == 11) {
            int32_t value = record->army_index;
            if (value != 0)
                record->pickup_flags |= 0x10;
            Map_SetNeighborSlotBits((int32_t)record->cell_index, value);
        }
    }

    return (uint32_t)(uintptr_t)g_mapObjects;
}

/* 0x40a660 */
uint32_t Map_LoadGraphicsOnce(void)
{
    if (g_enablePositionClear != 0) {
        return 1;
    }
    ((struct ObjUntyped *)((int32_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    if (((struct ObjUntyped *)((uint32_t)g_tileFilenameAddress))->Map_LoadTileSurface() == 0) {
        return 0;
    }
    ((struct ObjUntyped *)((uint32_t)g_tileFilenameAddress))->LoadObjects();
    g_viewportRedrawState = 1;
    g_enablePositionClear = 1;
    return 1;
}

/* 0x40a6b0 */
void Map_AppendObjectSlots(void)
{

    int32_t extra_type_c = 0;
    int32_t extra_type_b = 0;
    int32_t object_index;

    for (object_index = 0; object_index < g_mapObjectCount; object_index++) {
        struct MapObject *rec = &g_mapObjects[object_index];
        if (rec->type == 0x19) {
            int32_t n = rec->group_quantity;
            if (n == 0)
                n = 5;
            if (rec->subtype == 0xc)
                extra_type_c += n;
            else if (rec->subtype == 0xb)
                extra_type_b += n;
        }
    }

    uint32_t allocation_size = (uint32_t)(extra_type_c + extra_type_b + g_mapObjectCount) * sizeof(struct MapObject);
    struct MapObject *recs = (struct MapObject *)lib_malloc(allocation_size);
    memset(recs, 0, allocation_size);
    memcpy(recs, g_mapObjects, (uint32_t)g_mapObjectCount * sizeof(struct MapObject));
    lib_free(g_mapObjects);
    g_mapObjects = recs;

    for (object_index = g_mapObjectCount; object_index < extra_type_c + g_mapObjectCount; object_index++) {
        struct MapObject *rec = &g_mapObjects[object_index];
        rec->pickup_flags |= 0x20;
        rec->type = 9;
        rec->subtype = 0xc;
        rec->layer = 1;
        rec->carry_flags = 0;
        rec->army_index = -1;
        rec->peer_selector = 0;
        if ((int16_t)g_syntheticSubtypeLimit <= 0xc)
            g_syntheticSubtypeLimit = 0xd;
        g_syntheticObjectCount++;
    }
    g_mapObjectCount += extra_type_c;

    for (object_index = g_mapObjectCount; object_index < extra_type_b + g_mapObjectCount; object_index++) {
        struct MapObject *rec = &g_mapObjects[object_index];
        rec->pickup_flags |= 0x20;
        rec->type = 9;
        rec->subtype = 0xb;
        rec->layer = 0;
        rec->carry_flags = 0;
        rec->army_index = -1;
        rec->peer_selector = 0;
        rec->record_key = 0x834;
        if ((int16_t)g_syntheticSubtypeLimit <= 0xb)
            g_syntheticSubtypeLimit = 0xc;
        g_syntheticObjectCount++;
    }
    g_mapObjectCount += extra_type_b;
}

/* 0x40a890 */
uint32_t ObjUntyped::Map_ReadFormChecksum(void)
{
    const char * filename = (const char *)this;
    uint32_t chunk_tag;
    uint32_t checksum = 0;
    uint32_t chunk_size;
    uint32_t form_size;
    uint32_t file;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    file = lib_fopen((uint32_t)(uintptr_t)filename, (uint32_t)(uintptr_t)s_rb);
    if (file != 0) {
        File_ReadExact((uint32_t)(uintptr_t)&chunk_tag, 1, 4, file, (uint32_t)(uintptr_t)g_mapSourcePath, 0x431);
        if (chunk_tag == 0x4d524f46) {
            File_ReadExact((uint32_t)(uintptr_t)&form_size, 1, 4, file, (uint32_t)(uintptr_t)g_mapSourcePath, 0x434);
            File_ReadExact((uint32_t)(uintptr_t)&chunk_tag, 1, 4, file, (uint32_t)(uintptr_t)g_mapSourcePath, 0x437);
            if (chunk_tag == 0x2050414d) {
                File_ReadExact((uint32_t)(uintptr_t)&chunk_tag, 1, 4, file, (uint32_t)(uintptr_t)g_mapSourcePath, 0x43a);
                File_ReadExact((uint32_t)(uintptr_t)&chunk_size, 1, 4, file, (uint32_t)(uintptr_t)g_mapSourcePath, 0x43b);
                if (chunk_tag == 0x4d555343 && chunk_size == 4) {
                    File_ReadExact((uint32_t)(uintptr_t)&checksum, 1, 4, file, (uint32_t)(uintptr_t)g_mapSourcePath, 0x43e);
                }
            }
        }
        lib_fclose((int32_t)file);
    }
    return checksum;
}

struct MapTileLayer {
    uint16_t unknown_header_word_3;
    uint16_t unknown_header_word_4;
    uint16_t width;
    uint16_t height;
    uint16_t *tiles;
};
AM_STATIC_ASSERT(sizeof(struct MapTileLayer) == 12, "MapTileLayer stride");

struct MapObjectProperty {
    uint32_t tag;
    uint32_t size;
};

#define MAP_TAG(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define MAP_READ(dst, count, line) \
    File_ReadExact((uint32_t)(uintptr_t)(dst), 1, (count), file, \
                     (uint32_t)(uintptr_t)g_mapSourcePath, (line))
#define MAP_SEEK(count) lib_fseek(file, (count), 1)

/* 0x40a9a0 */
uint32_t ObjUntyped::Map_LoadChunks(void)
{
    char * filename = (char *)this;
    if (g_mapBuffersLoaded)
        return 1;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    uint32_t file;
    file = lib_fopen((uint32_t)(uintptr_t)filename, (uint32_t)(uintptr_t)s_rb);
    uint32_t success;
    success = 0;
    uint32_t chunk_tag;
    uint32_t form_size;
    if (!file)
    goto	map_load_finish;
    MAP_READ(&chunk_tag, 4, 0x46c);
    if (chunk_tag != MAP_TAG('F', 'O', 'R', 'M'))
    goto	map_load_finish;
    MAP_READ(&form_size, 4, 0x476);
    MAP_READ(&chunk_tag, 4, 0x479);
    if (chunk_tag != MAP_TAG('M', 'A', 'P', ' '))
    goto	map_load_finish;

    {
    memset(g_stringSlotEnd, 0, 0x710);
    {const char *end = filename;
    while (*end)
        ++end;
  lib_crt_strncpy(g_stringSlotEnd, filename, (uint32_t)(end - filename) - 4u);
  }

    uint32_t form_position;
    form_position = 12;
    uint32_t chunk_size;
    uint32_t version[2] = {0};
    uint32_t dimensions[3] = {0};
    uint32_t object_layer;
    object_layer = 0;
    uint32_t entry_count;
    int32_t property_count;
    uint32_t object_index;
    uint32_t property_entry;
    uint32_t object_words[4];
    char header[64];
    char script_text[192];
    int has_property_table;
    has_property_table = 1;
    struct MapObjectProperty * properties;
    properties = g_objectProperties;

    success = 1;
    do {
        MAP_READ(&chunk_tag, 4, 0x489);
        MAP_READ(&chunk_size, 4, 0x48a);
        void *storage;
        uint32_t source_line;
        switch (chunk_tag) {
        case MAP_TAG('D', 'E', 'S', 'C'):
            storage = &g_mapDescription;
            source_line = 0x4ad;
            goto	read_text;
        case MAP_TAG('A', 'S', 'C', 'R'):
            storage = &g_mapScriptText;
            source_line = 0x4ef;
            goto	read_text;
        case MAP_TAG('P', 'S', 'C', 'R'):
            storage = &g_objectScriptText;
            source_line = 0x4e0;
        read_text: {
            uint32_t buffer;
            buffer = lib_malloc(chunk_size);
            memcpy(storage, &buffer, sizeof(buffer));
            if (buffer)
                MAP_READ(buffer, chunk_size, source_line);
            else {
                success = 0;
                MAP_SEEK(chunk_size);
            }
            break;
        }

        case MAP_TAG('B', 'P', 'A', 'D'):
            storage = &g_cellPadMasks;
            source_line = 0x671;
            goto	read_cells;
        case MAP_TAG('N', 'P', 'A', 'D'):
            storage = &g_cellPadNumbers;
            source_line = 0x684;
            goto	read_cells;
        case MAP_TAG('M', 'O', 'V', 'E'):
            storage = &g_terrainBlockCells;
            source_line = 0x630;
            goto	read_cells;
        case MAP_TAG('T', 'R', 'I', 'G'):
            storage = &g_mapCellFlags;
            source_line = 0x659;
            goto	read_cells;
        case MAP_TAG('E', 'L', 'O', 'W'):
            storage = &g_elowCells;
            source_line = 0x647;
        read_cells: {
            uint32_t cell_count;
            cell_count = (uint32_t)g_footprintGridStride * g_cellListStride;
            if ((int32_t)chunk_size < (int32_t)cell_count) {
                MAP_SEEK(chunk_size);
                break;
            }
            uint32_t buffer;
            buffer = lib_malloc(cell_count);
            memcpy(storage, &buffer, sizeof(buffer));
            MAP_READ(buffer, cell_count, source_line);
            if (chunk_tag == MAP_TAG('T', 'R', 'I', 'G'))
                Map_FlagBorderAndMovementCells();
            if ((int32_t)chunk_size > (int32_t)cell_count)
                MAP_SEEK(chunk_size - cell_count);
            break;
        }

        case MAP_TAG('A', 'F', 'I', 'L'):
            if ((int32_t)chunk_size < 64)
                MAP_READ(header, chunk_size, 0x4c7);
            else {
                MAP_READ(header, 64, 0x4cb);
                MAP_SEEK(chunk_size - 64);
            }
            if (g_game->network_role == 0) {
                StringSlots_StoreString(g_headerBasename, 0);
                StringSlots_StoreString(header, 1);
            }
            StringSlots_CopyToNames();
            break;

        case MAP_TAG('O', 'F', 'I', 'L'):
        case MAP_TAG('P', 'F', 'I', 'L'):
            if (chunk_size < 64)
                MAP_READ(g_objectScriptBasename, chunk_size, 0x4bb);
            else {
                MAP_READ(g_objectScriptBasename, 64, 0x4bf);
                MAP_SEEK(chunk_size - 64);
            }
            break;

        case MAP_TAG('O', 'N', 'A', 'M'):
        case MAP_TAG('T', 'N', 'A', 'M'): {
            int is_terrain_name;
            is_terrain_name = chunk_tag == MAP_TAG('O', 'N', 'A', 'M');
            uint8_t * chunk_name;
            chunk_name = is_terrain_name ? g_objectArchiveDirectory : g_tileFilename;
            int32_t entry_count;
            entry_count = (int32_t)chunk_size < 33 ? (int32_t)chunk_size : 33;
            MAP_READ(chunk_name, (uint32_t)entry_count, is_terrain_name ? 0x573 : 0x538);
            chunk_name[entry_count] = 0;
            break;
        }

        case MAP_TAG('S', 'C', 'E', 'N'): {
            char * scenario_text;
            scenario_text = (char *)(uintptr_t)lib_malloc(chunk_size);
            if (scenario_text) {
                MAP_READ(scenario_text, chunk_size, 0x61a);
                Scenario_ParseGroups(scenario_text, chunk_size);
                lib_free(scenario_text);
            }
            break;
        }

        case MAP_TAG('V', 'E', 'R', 'S'):
            if ((int32_t)chunk_size < 8) {
                MAP_SEEK(chunk_size);
                break;
            }
            MAP_READ(version, 8, 0x499);
            if (version[0] == 5 && version[1] == 0)
                has_property_table = 0;
            if ((int32_t)chunk_size > 8)
                MAP_SEEK(chunk_size - 8);
            break;

        case MAP_TAG('M', 'H', 'D', 'R'): {
            if ((int32_t)chunk_size < 12) {
                MAP_SEEK(chunk_size);
                success = 0;
                break;
            }
            MAP_READ(dimensions, 12, 0x502);
            if ((int32_t)chunk_size > 12)
                MAP_SEEK(chunk_size - 12);
            g_mapCellWidth = (uint16_t)dimensions[0];
            g_mapCellHeight = (uint16_t)dimensions[1];
            g_footprintGridStride = (uint16_t)dimensions[0];
            g_cellListStride = (uint16_t)dimensions[1];
            uint32_t row_shift;
            row_shift = ((struct ObjUntyped *)((uint16_t)dimensions[0]))->Flag_GetBitIndex();
            g_mapCellWidthShift = row_shift;
            g_mapCellCount = (uint32_t)g_footprintGridStride * g_cellListStride;
            g_mapCoordinateMask = (1u << (row_shift & 31)) - 1;
            Map_AllocateCellBuffers();

            uint16_t pixel_width;
            pixel_width = (uint16_t)((uint32_t)g_footprintGridStride << 4);
            uint16_t pixel_height;
            pixel_height = (uint16_t)(g_cellListStride << 4);
            g_viewportTileX = g_viewportTileY = g_viewportX = g_viewportY = g_targetGridBoundsLeft = g_targetGridBoundsTop = 0;
            g_overlapSearchBoundsLeft = g_overlapSearchBoundsTop = 0;
            g_mapRightBound = pixel_width;
            g_mapBottomBound = pixel_height;
            g_mapWidth = (int16_t)pixel_width;
            g_mapHeight = (int16_t)pixel_height;
            for (int i = 0; i < 4; ++i)
                Grid_Resize(&g_spriteGrids[i], g_mapCellWidth, g_mapCellHeight, i == 0 ? 5 : 7);
            uint32_t cell_count;
            cell_count = (uint32_t)g_footprintGridStride * g_cellListStride;
            g_cellMaxObjectWeights = lib_malloc(cell_count);
            memset((void *)(uintptr_t)g_cellMaxObjectWeights, 0, cell_count);
            Map_SyncViewport();
            break;
        }

        case MAP_TAG('T', 'L', 'A', 'Y'): {
            uint32_t layer_words[5] = {0};
            MAP_READ(layer_words, 20, 0x53f);
            uint32_t layer_bytes;
            layer_bytes = layer_words[1] * layer_words[2] * 2u;
            if (!layer_bytes)
                break;
            uint32_t required_bytes;
            required_bytes = layer_bytes + 20;
            if ((int32_t)chunk_size < (int32_t)required_bytes) {
                MAP_SEEK(chunk_size);
                success = 0;
                break;
            }
            struct MapTileLayer * layer;
            layer = &((struct MapTileLayer *)g_mapTileLayers)[g_mapTileLayerCount];
            layer->width = (uint16_t)layer_words[1];
            layer->height = (uint16_t)layer_words[2];
            layer->unknown_header_word_3 = (uint16_t)layer_words[3];
            layer->unknown_header_word_4 = (uint16_t)layer_words[4];
            layer->tiles = (uint16_t *)(uintptr_t)lib_malloc(layer_bytes);
            MAP_READ(layer->tiles, layer_bytes, 0x558);
            ++g_mapTileLayerCount;
            if ((int32_t)chunk_size > (int32_t)required_bytes)
                MAP_SEEK(chunk_size - layer_bytes);
            break;
        }

        case MAP_TAG('O', 'L', 'A', 'Y'): {
            MAP_READ(&entry_count, 4, 0x583);
            if ((int32_t)chunk_size < (int32_t)(entry_count * 16u + 4)) {
                MAP_SEEK(chunk_size);
                break;
            }
            int32_t previous_count;
            previous_count = g_mapObjectCount;
            struct MapObject * old;
            old = g_mapObjects;
            g_mapObjectCount = (int32_t)((uint32_t)previous_count + entry_count);
            g_mapObjects = (struct MapObject *)(uintptr_t)
                lib_malloc((uint32_t)g_mapObjectCount * sizeof(*old));
            memset(g_mapObjects, 0, (uint32_t)g_mapObjectCount * sizeof(*old));
            if (previous_count > 0)
                memcpy(g_mapObjects, old, (uint32_t)previous_count * sizeof(*old));
            lib_free(old);

            for (int32_t i = previous_count; i < g_mapObjectCount; ++i) {
                MAP_READ(object_words, 16, 0x59a);
                struct MapObject * record;
                record = &g_mapObjects[i];
                uint32_t type;
                type = object_words[0];
                uint32_t subtype;
                subtype = object_words[1];
                record->type = (int16_t)type;
                record->subtype = (int16_t)subtype;
                if (type == 9 && subtype == 11) {
                    object_words[2] = (object_words[2] & ~15u) + 8;
                    object_words[3] = (object_words[3] & ~15u) + 8;
                }
                record->position_x = (int16_t)object_words[2];
                record->position_y = (int16_t)object_words[3];
                record->layer = object_layer;
                record->army_index = -1;
                record->peer_selector = 0;
                if ((int32_t)subtype >= g_objectSubtypeCounts[type])
                    g_objectSubtypeCounts[type] = (int16_t)(subtype + 1);
                ++g_objectGroupCounts[type];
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
                form_position += 8 + property_bytes;
            } else {
                property_count = 7;
            }
            MAP_READ(&entry_count, 4, 0x5d3);
            for (int32_t i = 0; i < (int32_t)entry_count; ++i) {
                for (int32_t j = 0; j < property_count; ++j) {
                    MAP_READ(&property_entry, properties[j].size, 0x5da);
                    uint8_t property_byte;
                    property_byte = (uint8_t)property_entry;
                    switch (properties[j].tag) {
                    case MAP_TAG('I', 'N', 'D', 'X'):
                        object_index = (uint32_t)previous_count + property_entry;
                        break;
                    case MAP_TAG('M', 'O', 'V', 'E'):
                        g_mapObjects[object_index].cell_increment = property_byte;
                        break;
                    case MAP_TAG('N', 'U', 'M', 'B'):
                        g_mapObjects[object_index].group_quantity = property_byte;
                        break;
                    case MAP_TAG('T', 'R', 'I', 'G'):
                        g_mapObjects[object_index].pickup_flags = property_byte;
                        g_mapObjects[object_index].carry_flags = 0;
                        break;
                    case MAP_TAG('E', 'L', 'O', 'W'):
                        g_mapObjects[object_index].relative_height = property_byte >> 4;
                        g_mapObjects[object_index].army_index = (property_byte & 7) - 1;
                        break;
                    case MAP_TAG('G', 'R', 'U', 'P'):
                        g_mapObjects[object_index].peer_selector = property_byte;
                        break;
                    case MAP_TAG('S', 'C', 'R', 'I'):
                        if (property_entry) {
                            struct MapObject * record;
                            record = &g_mapObjects[object_index];
                            MAP_READ(script_text, property_entry, 0x5fe);
                            Object_SetName((int32_t)(uintptr_t)record, script_text);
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
            MAP_SEEK(chunk_size);
            break;
        }
        form_position += 8 + chunk_size;
    } while ((int32_t)form_position < (int32_t)form_size);

    Map_AppendObjectSlots();
    Palette_LoadFinalIfFrameSlotClear_ecx((intptr_t)g_objectArchiveDirectory);

    g_hitBoundsLeft = g_hitBoundsTop = 14;
    g_viewportLeftBound = g_viewportTopBound = 224;
    g_hitBoundsBottom = g_cellListStride - 14;
    g_hitBoundsRight = (uint32_t)g_footprintGridStride - 14;
    g_viewportRightBound = g_mapWidth - 224;
    g_viewportBottomBound = g_mapHeight - 224;
    g_movementBoundsRight = g_mapWidth - 240;
    g_effectBoundsRight = g_mapWidth - 64;
    g_movementBoundsBottom = g_mapHeight - 240;
    g_viewportRedrawState = 1;
    g_movementBounds = 240;
    g_movementBoundsTop = 256;
    g_effectBounds = g_projectileTopBound = 64;
    g_effectBoundsBottom = g_mapHeight - 64;
  g_shakeRemainingDuration = g_shakeOffsetX = g_shakeVelocityX = g_shakeOffsetY = g_shakeVelocityY = 0;
    }
map_load_finish:
    if (file)
        lib_fclose((int32_t)file);
    g_mapBuffersLoaded = 1;
    return success;
}

/* 0x40b850 */
uint32_t Map_FlagBorderAndMovementCells(void)
{
    uint32_t cell_count = g_mapCellCount;
    if (cell_count == 0) {
        return 0;
    }
    uint32_t cell_index = 0;
    do {
        uint8_t *movement_byte = (uint8_t *)(g_terrainBlockCellAddress + cell_index);
        if (*movement_byte == 0x0f) {
            ((uint8_t *)(g_mapCellFlags + cell_index))[0] |= 0x40;
        } else {
            uint16_t map_width = g_mapCellWidth & 0xffff;
            uint32_t column = cell_index % map_width;
            uint32_t row = cell_index / map_width;
            uint16_t map_height = g_mapCellHeight & 0xffff;
            if (((int32_t)column < 5) ||
                ((int32_t)(map_width - 5) <= (int32_t)column) ||
                ((int32_t)row < 5) ||
                ((int32_t)(map_height - 5) <= (int32_t)row)) {
                ((uint8_t *)(g_mapCellFlags + cell_index))[0] |= 0x40;
            }
        }
        cell_index++;
    } while (cell_index < cell_count);
    return 0;
}

#pragma optimize("g", off)
/* 0x40b8c0 */
uint32_t Army_BuildObjectLists(void)
{
    uint32_t army_slots[4] = {0};

    for (int32_t i = 0; i < g_mapObjectCount; ++i) {
        struct MapObject *record = &g_mapObjects[i];
        if (record->army_list_class != 6)
            continue;

        int32_t army_index = (int32_t)((record->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
        Object_PlaceAndRegister((uint32_t)army_index, (int32_t)(uintptr_t)record,
                  &record->x);

        int16_t object_class = record->subtype;
        if (object_class >= 0xc9 && object_class <= 0xca) {
            struct Weapon *obj = Weapon_Init(record->weapon, 0x15, -1);
            record->weapon = obj;
            Sprite_SetCurrentImage((int32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)record);
        }

        ++army_slots[army_index];
    }

    for (int32_t i = 0; i < 4; ++i) {
        struct Army *army = Army_Get(i);
        uint32_t object_count = army_slots[i];
        army->map_object_count = object_count;
        army->map_objects = (int32_t)object_count > 0 ? lib_malloc(object_count * 4u) : 0;
        army_slots[i] = 0;
    }

    int32_t object_count = g_mapObjectCount;
    for (int32_t i = 0; i < object_count; object_count = g_mapObjectCount) {
        struct MapObject *record = &g_mapObjects[i];
        if (record->army_list_class == 6) {
            int32_t army_index = (int32_t)((record->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
            struct Army *army = Army_Get(army_index);
            struct MapObject **list = (struct MapObject **)(uintptr_t)army->map_objects;
            list[army_slots[army_index]] = record;
            ++army_slots[army_index];
        }
        ++i;
    }

    return (uint32_t)object_count;
}
#pragma optimize("", on)

/* 0x40ba00 */
uint32_t ObjUntyped::Army_FreeObjectList(void)
{
    uint32_t army_index = (uint32_t)this;
    struct Army *army = Army_Get(army_index);
    uint32_t object_count = army->map_object_count;
    uint32_t object_index = 0;

    if (object_count > 0) {
        uint32_t *objects = (uint32_t *)army->map_objects;
        while (object_index < object_count) {
            struct ArmyItem *item = (struct ArmyItem *)objects[object_index];
            ((struct ObjUntyped *)(item))->Object_FreeWeapon();
            if (item->link_object != 0) {
                Armies_NopBracket();
                ((struct ObjUntyped *)(item->link_object))->NodeList_UnlinkOwner();
                item->link_object = 0;
                Armies_NopBracket();
            }
            if ((item->target_mode_at_cell | 1) != 0) {
                ((struct MapObject *)(item))->ClearPositionAndGrid();
                item->deployment_state |= 0x24;
            }
            object_index++;
        }
    }

    if (army->map_objects != 0) {
        lib_free((void *)army->map_objects);
    }
    army->map_objects = 0;
    army->map_object_count = 0;

    return 0;
}

/* 0x40ba90 */
uint32_t ObjUntyped::Map_LoadTileSurface(void)
{
    uint32_t filename = (uint32_t)this;
    uint32_t chunk_tag;
    int32_t chunk_size;
    int32_t form_size;
    uint32_t version[2] = {0, 0};
    struct TileFileHeader header;
    header.width = 0;
    header.height = 0;
    header.tile_count = 0;
    header.tile_format = 0;
    header.color_key_rgb = 0;
    struct ConvertedBitmap rec;
    DDSCAPS surface_caps;
    DWORD total, avail;
    int32_t form_position;
    uint32_t success;
    success = 1;
    uint32_t file;
    file = lib_fopen(filename, (uint32_t)s_rb);

    if (file == 0) {
        Dialog_ShowError(g_tileOpenError, filename, g_mapSourcePath, 0x73c);
        goto	fail;
    }
    File_ReadExact((uint32_t)&chunk_tag, 1, 4, file, (uint32_t)g_mapSourcePath, 0x741);
    if (chunk_tag != 0x4d524f46)
        goto	fail;
    File_ReadExact((uint32_t)&form_size, 1, 4, file, (uint32_t)g_mapSourcePath, 0x74b);
    File_ReadExact((uint32_t)&chunk_tag, 1, 4, file, (uint32_t)g_mapSourcePath, 0x74e);
    form_position = 0xc;
    if (chunk_tag != 0x454c4954)
        goto	fail;
    do {
        File_ReadExact((uint32_t)&chunk_tag, 1, 4, file, (uint32_t)g_mapSourcePath, 0x759);
        File_ReadExact((uint32_t)&chunk_size, 1, 4, file, (uint32_t)g_mapSourcePath, 0x75a);
        if (chunk_tag == 0x20424944) {
            uint32_t color_key;

            surface_caps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
            IDirectDraw2_GetAvailableVidMem(g_directDrawTwo, &surface_caps, &total, &avail);
            rec.format_flags = (g_tileCount << 8) < avail ? 0 : DDSCAPS_OFFSCREENPLAIN;
            if (Bitmap_ConvertFromStream(file, (uint32_t)&rec) == 0)
                goto	fail;
            IDirectDraw2_GetAvailableVidMem(g_directDrawTwo, &surface_caps, &total, &avail);
            g_tileSurface = (IDirectDrawSurface *)rec.storage;
            color_key = Palette_MatchSurfaceColor(g_tileSurface, header.color_key_rgb);
            Surface_SetSourceColorKey(g_tileSurface, color_key);
        } else if (chunk_tag == 0x52444854) {
            if (chunk_size < 0x14) {
                lib_fseek(file, chunk_size, SEEK_CUR);
                goto	fail;
            }
            File_ReadExact((uint32_t)&header, 1, 0x14, file, (uint32_t)g_mapSourcePath, 0x777);
            if (chunk_size > 0x14)
                lib_fseek(file, chunk_size - 0x14, SEEK_CUR);
            g_tileCount = header.tile_count;
            g_tileWidth = header.width;
            g_tileHeight = header.height;
            if (header.width != 0x10 || header.height != header.width || header.tile_format != 0x20)
                Dialog_ShowError(g_tileSizeError);
        } else if (chunk_tag == 0x53524556) {
            if (chunk_size < 8) {
                lib_fseek(file, chunk_size, SEEK_CUR);
            } else {
                File_ReadExact((uint32_t)version, 1, 8, file, (uint32_t)g_mapSourcePath, 0x765);
                if (chunk_size > 8)
                    lib_fseek(file, chunk_size - 8, SEEK_CUR);
            }
        }
        form_position = (int32_t)((uint32_t)form_position + (uint32_t)chunk_size + 8);
    } while (form_position < form_size);
    goto	done;

fail:
    success = 0;
done:
    if (file != 0)
        lib_fclose(file);
    return success;
}

/* 0x40bd50 */
void Map_ReloadLostTileSurface(void)
{
    if (g_tileSurface == NULL)
        return;
    if (IDirectDrawSurface_IsLost(g_tileSurface) != DDERR_SURFACELOST)
        return;
    IDirectDrawSurface_Release(g_tileSurface);
    ((struct ObjUntyped *)((int32_t)am_addr_0x4b03f0))->DriveManager_ChdirDotThenPath();
    g_tileSurface = NULL;
    ((struct ObjUntyped *)((uint32_t)g_tileFilename))->Map_LoadTileSurface();
}

/* 0x40bd90 */
int32_t ObjectHeader::Object_ClassifyActionState(void)
{
    struct ObjectHeader * object = this;
    if (object == NULL)
        return 3;

    const struct ActionState *sprite;
    switch (OBJID_TYPE(object->object_id)) {
    case OBJ_TYPE_TROOPER:
        sprite = ((struct Trooper *)object)->action_state;
        break;
    case OBJ_TYPE_SARGE:
        sprite = ((struct Sarge *)object)->action_state;
        break;
    case OBJ_TYPE_7:
        return 4;
    default:
        return 3;
    }

    switch (((struct ObjUntyped *)(sprite))->ActionState_GetSequenceAction()) {
    case 11:
        return 2;
    case 12:
        return 3;
    case 13:
        return 1;
    default:
        return (intptr_t)object;
    }
}

/* 0x40be00 */
uint32_t ObjUntyped::Map_IsCellObjectByteBelow(int32_t threshold)
{
    int32_t cell_index = (int32_t)this;
    uint8_t cell_byte = *(uint8_t *)(cell_index + g_cellMaxObjectWeights);
    int32_t comparison = threshold;
    int32_t below_threshold = (int32_t)cell_byte < comparison;
    return below_threshold;
}

/* 0x40be20 */
uint32_t AM_FASTCALL Map_WalkCellOffsetTable(void *start_cell, void *end_cell, void *object)
{
    int16_t *start_coordinates = (int16_t *)start_cell;
    int16_t *end_coordinates = (int16_t *)end_cell;
    int *object_words = (int *)object;

    if (object_words == NULL) {
        return 0;
    }

    int32_t start_column = (int32_t)start_coordinates[0];
    int32_t start_row = (int32_t)start_coordinates[1];
    int32_t end_column = (int32_t)end_coordinates[0];
    int32_t end_row = (int32_t)end_coordinates[1];

    int32_t column_delta = end_column - start_column;
    int32_t row_delta = end_row - start_row;

    int32_t absolute_column_delta = (column_delta ^ (column_delta >> 31)) - (column_delta >> 31);
    int32_t absolute_row_delta = (row_delta ^ (row_delta >> 31)) - (row_delta >> 31);

    if (absolute_column_delta > 0x14 || absolute_row_delta > 0x14) {
        return 0;
    }

    if (absolute_column_delta < 2 && absolute_row_delta < 2) {
        return 1;
    }

    int32_t offset_address = (column_delta + row_delta * 0x29) * 4 + (int32_t)g_cellOffsetEntries;
    int16_t entry_index = *(int16_t *)offset_address;

    if (entry_index < 0) {
        return 0;
    }

    int object_type = (object_words[0] >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    int16_t threshold = (object_type == OBJ_TYPE_UNIT || object_type == OBJ_TYPE_TROOPER) ? 0x442 : 0x532;

    if (entry_index >= threshold) {
        return 0;
    }

    int32_t action_code = ((struct ObjectHeader *)(g_cellOffsetEntries))->Object_ClassifyActionState();
    int32_t stack_count = 0;
    int16_t stack[500];
    stack[0] = entry_index;

    while (1) {
        int32_t stack_index = stack_count;
        int16_t current_entry = stack[stack_index];
        int32_t entry_offset = (int32_t)current_entry * 8;

        int16_t first_link = *(int16_t *)((char *)g_firstOffsetLinks + entry_offset);
        if (first_link == 0) {
            return 1;
        }

        int16_t second_link = *(int16_t *)((char *)g_secondOffsetLinks + entry_offset);
        if (second_link <= 0) {
            if (first_link > 0) {
                int32_t comparison = ((struct ObjUntyped *)(action_code))->Map_IsCellObjectByteBelow(action_code);
                if (comparison == 0) {
                    return 0;
                }
                stack_count++;
                stack[stack_count - 1] = first_link;
            } else {
                return 0;
            }
        } else {
            int32_t comparison = ((struct ObjUntyped *)(action_code))->Map_IsCellObjectByteBelow(action_code);
            if (comparison != 0) {
                stack_count++;
                stack[stack_count - 1] = first_link;
            }
            comparison = ((struct ObjUntyped *)(action_code))->Map_IsCellObjectByteBelow(action_code);
            if (comparison == 0) {
                return 0;
            }
            stack[stack_count - 1] = second_link;
        }

        if (stack_count < 0) {
            return 1;
        }
    }
}

/* 0x40c090 */
uint32_t AM_FASTCALL Map_WalkBetweenCellIndices(uint32_t start_index, uint32_t end_index, int32_t object)
{

    if (object == 0) {
        return 0;
    }

    uint32_t row_shift = g_mapCellWidthShift & 0x1f;

    uint32_t start_point = (start_index & g_mapCoordinateMask)
                     | (((uint32_t)((int32_t)start_index >> row_shift)) << 16);
    uint32_t end_point = (end_index & g_mapCoordinateMask)
                     | (((uint32_t)((int32_t)end_index >> row_shift)) << 16);

    return Map_WalkCellOffsetTable(&start_point, &end_point, (void *)(intptr_t)object);
}

/* 0x40c0f0 */
uint32_t ObjUntyped::MapObject_InitFromDefinition(void)
{
    int32_t object = (int32_t)this;

    struct MapObject *record = (struct MapObject *)(uintptr_t)(uint32_t)object;
    struct AiKeyEntry *entry = ObjectDefinition_FindByKey(record->type,
                                        record->subtype,
                                        (uint8_t)record->animation_frame);
    if (entry == NULL) {
        record->max_hit_points = 0;
        record->hit_points = 0;
        record->relative_height = 0;
        record->cell_increment = 0;
        record->cell_trace_value = 0;
        record->hit_threshold = 0;
        record->damage_reduction = 0;
        return 0;
    }

    record->max_hit_points = entry->hit_points;
    record->hit_points = entry->hit_points;
    record->relative_height = entry->height;
    record->cell_increment = entry->cell_increment;
    record->cell_trace_value = entry->cell_trace_value;
    record->hit_threshold = entry->hit_threshold;
    record->damage_reduction = entry->damage_reduction;

    if (record->type == 0) {
        int32_t definition_index = record->subtype;
        if (definition_index >= 0xd4 && definition_index <= 0xe0)
            record->layer = 0;
        return (uint32_t)definition_index;
    }

    if (record->type == 1) {
        record->layer = 0;
        return 0;
    }

    if (record->type == 25) {
        int32_t definition_index = (int32_t)record->subtype - 2;
        if ((uint32_t)definition_index <= 25) {
            if (definition_index <= 3 || (definition_index >= 8 && definition_index <= 10) || definition_index == 18 || definition_index >= 20)
                record->layer = 0;
        }
        return (uint32_t)definition_index;
    }

    return (uint32_t)((int32_t)record->type - 25);
}

/* 0x40c1d0 */
uint32_t AM_FASTCALL MapObject_AssignArmyAndInit(struct MapObject *object, uint32_t object_index)
{

    uint32_t army = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot((int32_t)object->army_index);
    object->army_index = (int8_t)army;

    switch ((int32_t)object->type) {
    case 0:
        object->army_list_class = 8;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 9:
    case 20:
    case 23:
        object->army_list_class = 8;
        object->pickup_flags |= 0x2;
        break;
    case 7:
    case 12:
    case 13:
    case 17:
        object->army_list_class = 7;
        object->pickup_flags |= 0x2;
        break;
    case 10:
    case 11:
    case 18:
        object->army_list_class = 6;
        object->pickup_flags |= 0x2;
        break;
    case 25:
        object->army_list_class = 8;
        object->pickup_flags |= 0x2;
        ((struct ObjUntyped *)((uint32_t)(int32_t)object->subtype))->Sprites_CountAdditionalTrooperType();
        object->weapon = Weapon_Init(object->weapon, (int32_t)object->subtype, (int32_t)object->group_quantity);
        if (object->subtype == 25) {
            g_extraParatrooperCount += (uint32_t)object->group_quantity;
        }
        break;
    default:
        break;
    }

    Object_SetPackedId(object, army, (uint32_t)(uint8_t)object->army_list_class, (uint32_t)(int32_t)object->type, object_index);
    Object_SetPositionAndCell((struct ObjectHeader *)object, &object->position_x);
    ((struct ObjectHeader *)((struct ObjectHeader *)object))->Object_SavePositionAndCell();
    return ((struct ObjUntyped *)((int32_t)(uintptr_t)object))->MapObject_InitFromDefinition();
}

/* 0x40c310 */
void Map_FreeGraphics(void)
{
    IDirectDrawSurface *surface;

    if (g_enablePositionClear == 0) {
        return;
    }

    surface = g_tileSurface;
    if (surface != NULL) {
        IDirectDrawSurface_Release(surface);
    }
    g_tileSurface = NULL;

    if (g_useImageCache == 0) {
        int32_t type;
        for (type = 0; type < 26; type++) {
            struct ObjectAnimation *desc = g_objectAnimationGroups[type];
            if (desc != NULL) {
                int32_t animation_index;
                for (animation_index = 0; animation_index < (int32_t)g_objectSubtypeCounts[type]; animation_index++, desc++) {
                    int32_t image_index;
                    for (image_index = 0; image_index < (int32_t)desc->base_image_count; image_index++) {
                        ((struct Image *)((struct Image *)&desc->images[image_index]))->Release();
                    }
                    lib_free(desc->images);
                }
            }
        }
    }

    g_enablePositionClear = 0;
}

/* 0x40c3d0 */
uint32_t Map_FreeBuffers(void)
{
    uint32_t result;

    if (g_mapBuffersLoaded == 0) {
        return 0;
    }

    struct MapTileLayer {
        uint8_t unknown_0x000[8];
        uint16_t *tiles;
    };
    AM_STATIC_ASSERT(sizeof(struct MapTileLayer) == 12, "MapTileLayer stride");
    struct MapTileLayer *layers = (struct MapTileLayer *)g_mapTileLayers;
    for (int32_t object_index = 0; object_index < (int32_t)g_mapTileLayerCount; ++object_index) {
        if (layers[object_index].tiles != NULL) {
            lib_free(layers[object_index].tiles);
        }
        layers[object_index].tiles = NULL;
    }
    g_mapTileLayerCount = 0;

    if (g_mapObjects != NULL) {
        int32_t object_index;
        for (object_index = 0; object_index < g_mapObjectCount; object_index++) {
            struct MapObject *rec = &g_mapObjects[object_index];
            if (rec != NULL) {
                ((struct ObjUntyped *)((uint32_t)(uintptr_t)&rec->embedded_sprite))->Sprite_ReleaseChainHead();
            }
            if (rec->name != NULL) {
                lib_free(rec->name);
                rec->name = NULL;
            }
            ((struct ObjUntyped *)((int32_t)(uintptr_t)rec))->Object_FreeWeapon();
        }
        lib_free(g_mapObjects);
        g_mapObjects = NULL;
    }

    if (g_useImageCache == 0) {
        int32_t object_index;
        for (object_index = 0; object_index < 26; object_index++) {
            if (g_objectAnimationGroups[object_index] != NULL) {
                lib_free(g_objectAnimationGroups[object_index]);
                g_objectAnimationGroups[object_index] = NULL;
            }
        }
    }

    if (g_cellTerrainBytes != NULL) {
        lib_free(g_cellTerrainBytes);
        g_cellTerrainBytes = NULL;
    }
    if (g_terrainBlockCells != NULL) {
        lib_free((void *)g_terrainBlockCells);
        g_terrainBlockCells = NULL;
    }
    if (g_cellMaxObjectWeights != 0) {
        lib_free((void *)(uintptr_t)g_cellMaxObjectWeights);
        g_cellMaxObjectWeights = 0;
    }
    if (g_mapCellFlags != 0) {
        lib_free((void *)(uintptr_t)g_mapCellFlags);
        g_mapCellFlags = 0;
    }
    if (g_cellPadMasks != 0) {
        lib_free((void *)(uintptr_t)g_cellPadMasks);
        g_cellPadMasks = 0;
    }
    if (g_cellPadNumbers != 0) {
        lib_free((void *)(uintptr_t)g_cellPadNumbers);
        g_cellPadNumbers = 0;
    }
    if (g_mapDescription != 0) {
        lib_free((void *)(uintptr_t)g_mapDescription);
        g_mapDescription = 0;
    }
    if (g_mapScriptText != NULL) {
        lib_free(g_mapScriptText);
        g_mapScriptText = NULL;
    }
    if (g_objectScriptText != 0) {
        lib_free((void *)(uintptr_t)g_objectScriptText);
        g_objectScriptText = 0;
    }

    ((struct ObjUntyped *)(&g_spriteGrids[2]))->Grid_FreeCells();
    ((struct ObjUntyped *)(&g_spriteGrids[1]))->Grid_FreeCells();
    ((struct ObjUntyped *)(&g_spriteGrids[0]))->Grid_FreeCells();
    ((struct ObjUntyped *)(&g_spriteGrids[3]))->Grid_FreeCells();
    result = Scenario_FreeGroups();
    g_mapBuffersLoaded = 0;

    return result;
}

/* 0x40c5c0 */
uint32_t Map_RequestInitAndSyncViewport(void)
{
    g_viewportRedrawState = 1;
    return Map_SyncViewport();
}

/* 0x40c5d0 */
uint32_t DisplayClip_UseMapViewport(void)
{
    g_displayClipRectLeft = g_mapViewportLeft;
    g_displayClipRectTop = g_mapViewportTop;
    g_displayClipRectRight = g_mapViewportRight;
    g_displayClipRectBottom = g_mapViewportBottom;
    return 0;
}

/* 0x40c600 */
uint32_t DisplayClip_UseBackSurface(void)
{
    g_displayClipRectLeft = g_backSurfaceRectLeft;
    g_displayClipRectTop = g_backSurfaceRectTop;
    g_displayClipRectRight = g_backSurfaceRectRight;
    g_displayClipRectBottom = g_backSurfaceRectBottom;
    return 0;
}

/* 0x40c630 */
uint32_t Map_SyncViewport(void)
{

    uint32_t viewport_width = g_backSurfaceRectLeft;
    uint32_t settings_word = g_backSurfaceRectTop;
    g_mapViewportLeft = viewport_width;

    viewport_width = g_backSurfaceRectRight;
    g_mapViewportTop = settings_word;

    settings_word = g_backSurfaceRectBottom;
    uint32_t packed_origin = (uint32_t)g_viewportX | ((uint32_t)g_viewportY << 16);

    g_mapViewportRight = viewport_width;
    g_mapViewportBottom = settings_word;

    g_viewportWidth = (uint16_t)viewport_width;

    settings_word = settings_word - 0x5e;
    viewport_width = viewport_width + 0x10;

    g_mapViewportBottom = settings_word;
    g_viewportHeight = (uint16_t)settings_word;

    viewport_width = (uint32_t)((int32_t)viewport_width >> 4);
    settings_word = settings_word + 0x10;

    g_initialViewportWidth = (uint16_t)viewport_width;

    viewport_width = (uint32_t)g_viewportWidth | ((uint32_t)g_viewportHeight << 16);

    g_drawViewOrigin = packed_origin;

    settings_word = (uint32_t)((int32_t)settings_word >> 4);
    g_initialViewportHeight = (uint16_t)settings_word;

    g_drawViewWidth = viewport_width;
    return viewport_width;
}

/* 0x40c6b0 */
struct MapObject * AM_FASTCALL Map_FindObjectAtCoordinates(int16_t x, int16_t y, int32_t type)
{

    struct MapObject *records = g_objectGroups[type];
    int32_t object_index;

    if (g_objectGroupCounts[type] <= 0)
        return NULL;

    for (object_index = 0; object_index < g_objectGroupCounts[type]; object_index++) {
        struct MapObject *rec = &records[object_index];
        struct ObjectSpriteImage *img = rec->image;
        int16_t point[2];
        DDSURFACEDESC surface_desc;

        if (rec->subtype == -1 || img == NULL)
            continue;

        point[0] = (int16_t)(img->pivot_x - rec->position_x + x);
        point[1] = (int16_t)(img->pivot_y - rec->position_y + y);
        if (Rect_ContainsPoint(&img->source_rect_left, point) == 0)
            continue;

        memset(&surface_desc, 0, sizeof(surface_desc));
        surface_desc.dwSize = sizeof(surface_desc);

        if (img->pixel_mask != NULL) {
            int32_t rectangle = img->width + 7;
            int32_t pitch = ((rectangle + ((rectangle >> 31) & 7)) >> 3) & ~3;
            uint8_t *pixels = (uint8_t *)img->pixel_mask;

            if (pixels[pitch * point[1] + point[0]] == 0)
                return NULL;
        } else if (img->flags & 4) {
            if (Rle_TestPointLongOffsets(
                    (uint32_t)(uint16_t)point[0] | ((uint32_t)(uint16_t)point[1] << 16),
                    (uint32_t)(uint16_t)point[1],
                    img->sprite_pixels) == 0)
                return NULL;
        } else if (img->flags & 0x18) {
            if (Rle_TestPointShortOffsets(
                    (uint32_t)(uint16_t)point[0] | ((uint32_t)(uint16_t)point[1] << 16),
                    (uint32_t)(uint16_t)point[1],
                    img->sprite_pixels) == 0)
                return NULL;
        } else {
            IDirectDrawSurface *surface = img->surface;

            if (IDirectDrawSurface_Lock(surface, NULL, &surface_desc, 0x11, NULL) == 0) {
                uint8_t pixel = ((uint8_t *)surface_desc.lpSurface)[surface_desc.lPitch * point[1] + point[0]];

                IDirectDrawSurface_Unlock(surface, surface_desc.lpSurface);
                if (pixel == img->transparent_index)
                    return NULL;
            }
        }
        return rec;
    }
    return NULL;
}

/* 0x40c870 */
struct MapObject * AM_FASTCALL Map_FindObjectAtPoint(const int16_t *point, int32_t type)
{

    struct MapObject *group = g_objectGroups[type];
    uint32_t point_bits;
    int32_t object_index;

    memcpy(&point_bits, point, sizeof(point_bits));
    volatile uint32_t initial_point = point_bits;
    (void)initial_point;

    for (object_index = 0; object_index < g_objectGroupCounts[type]; object_index++) {
        struct MapObject *rec = &group[object_index];
        struct ObjectSpriteImage *image;
        int16_t image_relative_point[2];

        if (rec->subtype == -1)
            continue;
        image = rec->image;
        if (image == 0)
            continue;
        image_relative_point[0] = (int16_t)(image->pivot_x - rec->position_x + point[0]);
        image_relative_point[1] = (int16_t)(point[1] + image->pivot_y - rec->position_y);
        if (!Rect_ContainsPoint(&image->source_rect_left, image_relative_point))
            continue;

        uint32_t packed_point = (uint16_t)image_relative_point[0] | ((uint32_t)(uint16_t)image_relative_point[1] << 16);
        if (image->flags & 4) {
            if (Rle_TestPointLongOffsets(packed_point, (uint16_t)image_relative_point[1], image->sprite_pixels))
                return rec;
            return 0;
        }
        if (image->flags & 0x18) {
            if (Rle_TestPointShortOffsets(packed_point, (uint16_t)image_relative_point[1], image->sprite_pixels))
                return rec;
            return 0;
        }
        {
            struct IDirectDrawSurface *surface = image->surface;
            DDSURFACEDESC surface_desc;
            uint8_t pixel;

            memset(&surface_desc, 0, sizeof(surface_desc));
            surface_desc.dwSize = sizeof(surface_desc);
            if (IDirectDrawSurface_Lock(surface, NULL, &surface_desc, DDLOCK_WAIT | DDLOCK_READONLY, NULL))
                return rec;
            pixel = ((const uint8_t *)surface_desc.lpSurface)[surface_desc.lPitch * image_relative_point[1] + image_relative_point[0]];
            IDirectDrawSurface_Unlock(surface, surface_desc.lpSurface);
            if (pixel == image->transparent_index)
                return 0;
            return rec;
        }
    }
    return 0;
}

/* 0x40c9e0 */
int32_t AM_FASTCALL Map_FindObjectBoundsAtPoint(uint32_t point, int32_t type)
{
    int16_t object_count = g_objectGroupCounts[type];
    if (object_count <= 0)
        return 0;

    struct MapObject *group = g_objectGroups[type];
    for (int32_t index = 0; index < object_count; ++index) {
        struct MapObject *entry = &group[index];
        if (entry->subtype != -1) {
            struct ObjectSpriteImage *image = entry->image;
            int32_t half_width =
                (image->width - image->source_rect_left) / 2 - 0x10;
            int32_t half_height =
                (image->height - image->source_rect_top) / 2 - 0x10;
            int32_t bounds[4];

            bounds[0] = image->source_rect_left + entry->position_x + half_width;
            bounds[1] = image->source_rect_top + entry->position_y + half_height;
            bounds[2] = image->width + entry->position_x - half_width;
            bounds[3] = image->height + entry->position_y - half_height;

            if (Rect_ContainsPoint(bounds, (void *)(uintptr_t)point) != 0)
                return (int32_t)(uintptr_t)entry;
        }
    }

    return 0;
}

/* 0x40cb00 */
uint32_t AM_FASTCALL Map_CollectRectCellIndices(const struct DrawBounds *rect, int32_t *cell_indices, int32_t capacity)
{

    int32_t end_row = (rect->bottom >> 4) + 1;
    int32_t first_column = rect->left >> 4;
    int32_t end_column = (rect->right >> 4) + 1;
    int32_t first_row = rect->top >> 4;
    int32_t cell_count = 0;

    if (first_row < end_row) {
        for (int32_t row = first_row; row < end_row; row++) {
            if (first_column < end_column) {
                int32_t column = first_column;
                do {
                    cell_indices[cell_count] = row * g_footprintGridStride + column;
                    cell_count++;
                    if (cell_count >= capacity)
                        return (uint32_t)cell_count;
                    column++;
                } while (column < end_column);
            }
        }
    }
    return (uint32_t)cell_count;
}

/* 0x40cb80 */
uint32_t AM_FASTCALL Sprite_FillCellMaskFromFlag(struct Sprite *sprite, struct CellMask *cell_mask)
{

    memset(cell_mask, 0, sizeof *cell_mask);

    struct ObjectSpriteImage *img = sprite->current_image;
    int32_t origin_x = sprite->x - img->pivot_x;
    int32_t origin_y = sprite->y - img->pivot_y;
    uint8_t fill_flag = (uint8_t)((img->flags >> 7) & 1);

    cell_mask->first_column = origin_x >> 4;
    cell_mask->first_row = origin_y >> 4;
    cell_mask->end_column = ((origin_x + img->width) >> 4) + 1;
    cell_mask->end_row = ((origin_y + img->height) >> 4) + 1;

    uint32_t mask_index = 0;
    for (int32_t row = cell_mask->first_row; row < cell_mask->end_row; row++) {
        for (int32_t col = cell_mask->first_column; col < cell_mask->end_column; col++) {
            cell_mask->cell_flags[mask_index++] = fill_flag;
        }
    }

    return 1;
}

/* 0x40cc10 */
int32_t AM_FASTCALL Sprite_BuildCellMaskFromSurface(struct Sprite *sprite, struct CellMask *cell_mask)
{
    DDSURFACEDESC surface_desc;
    int32_t success = 0;
    uint32_t mask_index = 0;

    memset(cell_mask, 0, sizeof *cell_mask);
    struct ObjectSpriteImage *img = sprite->current_image;
    if (img->flags & 0x20)
        return 0;
    if ((img->flags & 0x1e) || !(img->flags & 0x80))
        return Sprite_FillCellMaskFromFlag(sprite, cell_mask);
    if (img->surface == NULL)
        return 0;

    surface_desc.dwSize = sizeof surface_desc;
    if (IDirectDrawSurface_Lock(img->surface, NULL, &surface_desc, DDLOCK_WAIT, NULL) != 0)
        return 0;

    img = sprite->current_image;
    int32_t origin_x = sprite->x - img->pivot_x;
    int32_t origin_y = sprite->y - img->pivot_y;
    cell_mask->first_column = origin_x >> 4;
    cell_mask->first_row = origin_y >> 4;
    cell_mask->end_row = ((img->height + origin_y) >> 4) + 1;
    cell_mask->end_column = ((img->width + origin_x) >> 4) + 1;

    uint8_t *pixel_row = (uint8_t *)surface_desc.lpSurface;
    uint8_t color_key = *pixel_row;
    int32_t start_x = (origin_x & 0xfff0) - origin_x;
    int32_t w = img->width;
    int32_t h = img->height;
    int32_t cell_row = (origin_y & 0xfff0) - origin_y;
    int32_t remaining_height = h - cell_row;

    for (; cell_row < h; cell_row += 16, remaining_height -= 16) {
        int32_t block_height = 16;
        if (cell_row < 0)
            block_height = cell_row + 16;
        if (block_height + cell_row >= h)
            block_height = remaining_height;

        uint8_t *cell_pixel = pixel_row;
        int32_t column = start_x;
        int32_t remaining_width = w - column;
        for (; column < w; column += 16, remaining_width -= 16) {
            int32_t block_width = 16;
            if (column < 0)
                block_width = column + 16;
            if (block_width + column >= w)
                block_width = remaining_width;

            int32_t has_pixel = 0;
            uint8_t *pixel_pointer = cell_pixel;
            for (int32_t j = 0; j < block_height; j++) {
                for (int32_t i = 0; i < block_width; i++) {
                    if (pixel_pointer[i] != color_key)
                        has_pixel = 1;
                }
                pixel_pointer += surface_desc.lPitch;
                if (has_pixel)
                    break;
            }
            if (has_pixel) {
                cell_mask->cell_flags[mask_index] = 1;
                success = 1;
            }
            cell_pixel += block_width;
            mask_index++;
        }
        pixel_row += block_height * surface_desc.lPitch;
    }

    IDirectDrawSurface_Unlock(img->surface, surface_desc.lpSurface);
    return success;
}

/* 0x40ce70 */
uint32_t AM_FASTCALL MapObject_UpdateCellGrids(struct MapObject *object, void *previous_mask, uint32_t value)
{

    const struct CellMask *old_mask = (const struct CellMask *)previous_mask;
    struct CellMask mask;
    int32_t use_grid_bit = 0;
    int32_t step_count = -1;

    if ((object->pickup_flags & 0x20) != 0 || (object->embedded_sprite & 1) == 0 ||
        object->cell_increment == 0 || object->image == NULL)
        return 0;

    struct ObjectSpriteImage *img = object->image;
    if (object->type == 0x14) {
        use_grid_bit = 1;
        step_count = object->army_index;
    }
    if (img->pixel_mask != NULL)
        Sprite_BuildCellMaskFromPixels((int32_t)(uintptr_t)&object->embedded_sprite, &mask);
    else if ((img->flags & 0x20) != 0)
        Sprite_FillCellMaskFromBounds((struct Sprite *)&object->embedded_sprite, &mask);
    else
        Sprite_BuildCellMaskFromSurface((struct Sprite *)((int32_t)(uintptr_t)&object->embedded_sprite), &mask);

    int32_t mask_index = 0;
    int32_t row;
    for (row = mask.first_row; row < mask.end_row; row++) {
        int32_t column = mask.first_column;
        int32_t cell_index = row * g_footprintGridStride + column;
        for (; column < mask.end_column; column++, cell_index++, mask_index++) {
            if (old_mask != NULL) {
                int32_t changed;
                if (row < old_mask->first_row || row >= old_mask->end_row ||
                    column < old_mask->first_column || column >= old_mask->end_column)
                    changed = mask.cell_flags[mask_index] != 0;
                else
                    changed = old_mask->cell_flags[(row - old_mask->first_row) *
                                                   (old_mask->end_column - old_mask->first_column) +
                                               column - old_mask->first_column] != mask.cell_flags[mask_index];
                if (changed) {
                    int16_t point[2];
                    point[0] = (int16_t)((column << 4) + 8);
                    point[1] = (int16_t)((row << 4) + 8);
                    struct GridObject *o;
                    for (o = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)(point))->Grid_CollectPointHits(); o != NULL;
                         o = o->next_hit) {
                        if ((const void *)o == (const void *)object)
                            continue;
                        switch (OBJID_TYPE((int32_t)o->first_hit.object_id)) {
                        case OBJ_TYPE_VEHICLE:
                        case OBJ_TYPE_TROOPER:
                        case OBJ_TYPE_SARGE:
                        case OBJ_TYPE_10:
                            Object_DispatchDamageByType(&o->first_hit, (int32_t)value, 0, (uint32_t *)point, 0);
                            break;
                        }
                    }
                }
            }
            if (mask.cell_flags[mask_index] != 0) {
                if (use_grid_bit)
                    Map_SetCellDirectionBit(cell_index, step_count);
                ((uint8_t *)g_terrainBlockCells)[cell_index] += object->cell_increment;
                ((struct ObjUntyped *)(cell_index))->Map_SetCardinalClearanceBits();
                if (object->cell_trace_value > ((uint8_t *)(uintptr_t)g_cellMaxObjectWeights)[cell_index])
                    ((uint8_t *)(uintptr_t)g_cellMaxObjectWeights)[cell_index] = object->cell_trace_value;
                if ((object->pickup_flags & 2) != 0)
                    ((uint8_t *)(uintptr_t)g_mapCellFlags)[cell_index] |= 2;
            }
        }
    }
    return (uint32_t)row;
}

/* 0x40d0d0 */
int32_t AM_FASTCALL Sprite_FillCellMaskFromBounds(struct Sprite *sprite, struct CellMask *cell_mask)
{
    memset(cell_mask, 0, sizeof *cell_mask);
    struct ObjectSpriteImage *img = sprite->current_image;
    if (img->right == img->left || img->bottom == img->top)
        return 0;
    int32_t origin_x = sprite->x - img->pivot_x;
    int32_t origin_y = sprite->y - img->pivot_y;
    cell_mask->end_column = ((origin_x + img->right) >> 4) + 1;
    cell_mask->first_column = (origin_x + img->left) >> 4;
    cell_mask->first_row = (origin_y + img->top) >> 4;
    cell_mask->end_row = ((origin_y + img->bottom) >> 4) + 1;
    int32_t has_cells = 0, k = 0;
    for (int32_t row = cell_mask->first_row; row < cell_mask->end_row; row++)
        for (int32_t col = cell_mask->first_column; col < cell_mask->end_column; col++) {
            has_cells = 1;
            cell_mask->cell_flags[k++] = 1;
        }
    return has_cells;
}

/* 0x40d1a0 */
uint32_t AM_FASTCALL Sprite_BuildCellMaskFromPixels(int32_t sprite, void *mask_output)
{
    const struct Sprite *object = (const struct Sprite *)(uintptr_t)sprite;
    struct CellMask *out = (struct CellMask *)mask_output;
    const struct ObjectSpriteImage *image;
    const uint8_t *mask;
    uint32_t has_cells = 0;
    int32_t x0, y0, x1, y1;
    int32_t cols, row_bits, row_bytes, x_mod16, parity, mask_idx, y;
    uint32_t base_off, row_off;

    memset(out, 0, sizeof(*out));

    image = object->current_image;
    mask = (const uint8_t *)image->pixel_mask;
    x0 = (int32_t)object->x - (int32_t)image->pivot_x;
    y0 = (int32_t)object->y - (int32_t)image->pivot_y;
    y1 = (int32_t)((uint32_t)image->height + (uint32_t)y0);
    x1 = (int32_t)((uint32_t)image->width + (uint32_t)x0);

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
        int32_t column = 0;
        int32_t byte_index = (int32_t)(row_off - base_off);
        do {
            if (parity == byte_index % 2) {
                if (((const uint8_t *)g_highPixelMasks)[mask_idx] & mask[byte_index]) {
                    has_cells = 1;
                    out->cell_flags[((y >> 4) - (y0 >> 4)) * cols + column] = 1;
                }
                column++;
                if (column == cols)
                    break;
                if (((const uint8_t *)g_lowPixelMasks)[mask_idx] & mask[byte_index]) {
                    has_cells = 1;
                    out->cell_flags[((y >> 4) - (y0 >> 4)) * cols + column] = 1;
                }
            } else if (mask[byte_index] != 0) {
                has_cells = 1;
                out->cell_flags[((y >> 4) - (y0 >> 4)) * cols + column] = 1;
            }
            byte_index++;
        } while (byte_index % row_bytes != 0);
    }
    return has_cells;
}

/* 0x40d3a0 */
uint32_t AM_FASTCALL MapObject_RemoveCellContributions(int32_t object, void *cell_mask)
{

    struct MapObject *rec = (struct MapObject *)(uintptr_t)object;
    struct CellMask *mask = (struct CellMask *)cell_mask;
    struct CellMask local;
    struct Sprite *obj;
    struct ObjectSpriteImage *img;

    obj = (struct Sprite *)&rec->embedded_sprite;
    if (obj->x == 0 && obj->y == 0)
        return 0;
    if (rec->cell_increment == 0 || rec->image == NULL)
        return 0;
    img = rec->image;
    if (mask == NULL)
        mask = &local;

    if (img->pixel_mask != NULL)
        Sprite_BuildCellMaskFromPixels((int32_t)(uintptr_t)&rec->embedded_sprite, mask);
    else if ((img->flags & 0x20) != 0)
        Sprite_FillCellMaskFromBounds((struct Sprite *)&rec->embedded_sprite, mask);
    else
        Sprite_BuildCellMaskFromSurface((struct Sprite *)&rec->embedded_sprite, mask);

    int32_t mask_index = 0;
    int32_t row;
    for (row = mask->first_row; row < mask->end_row; row++) {
        int32_t column = mask->first_column;
        int32_t cell_index = row * g_footprintGridStride + column;
        for (; column < mask->end_column; column++, cell_index++, mask_index++) {
            if (mask->cell_flags[mask_index] != 0) {
                ((uint8_t *)g_terrainBlockCells)[cell_index] -= rec->cell_increment;
                ((struct ObjUntyped *)(cell_index))->Map_SetCardinalClearanceBits();
                if (((uint8_t *)(uintptr_t)g_cellMaxObjectWeights)[cell_index] == rec->cell_trace_value)
                    ((uint8_t *)(uintptr_t)g_cellMaxObjectWeights)[cell_index] = 0;
            }
        }
    }
    return 0;
}

/* 0x40d4a0 */
uint32_t AM_FASTCALL Map_ReadMovementCellAhead(void *point, int16_t heading)
{

    struct SignedPoint *pos = (struct SignedPoint *)point;
    int32_t y_step = (int32_t)(int64_t)(g_directionY[heading] * *(const double *)&g_headingStepScale);
    int32_t x_step = (int32_t)(int64_t)(g_directionX[heading] * *(const double *)&g_headingStepScale);
    int32_t row = ((int16_t)y_step + pos->y) >> 4;
    int32_t column = ((int16_t)x_step + pos->x) >> 4;
    int32_t cell_index = row * g_footprintGridStride + column;
    uint32_t movement_address = (uint32_t)(uintptr_t)g_terrainBlockCells;

    return (movement_address & 0xffffff00u) |
           (uint32_t)(uint8_t)g_terrainBlockCells[cell_index];
}

/* 0x40d500 */
uint32_t Sarge::Explosion_StartAtObjectPoint(void)
{
    struct Sarge * object = this;
    if (object->point_x != 0) {
        return Explosion_StartAtShortPoint(object->point_x, object->position_y,
                         0x7f, 0, 0x45, 0, 0, 0, 0, 0xffffffff);
    }
    return (uint32_t)(uintptr_t)object;
}

/* 0x40d530 */
uint32_t Cheat_IncrementCounter(void)
{
    uint32_t next_index = g_cheatCounter;
    next_index++;
    g_cheatCounter = next_index % 0x1d;
    return next_index / 0x1d;
}

/* 0x40d550 */
uint32_t AM_STDCALL Cheat_StartExplosionAtScreenPoint(uint32_t viewport_x, int32_t viewport_y)
{
    if (g_cheatFlag == 0) {
        return 0;
    }
    if (viewport_y >= 0x180) {
        return 0;
    }
    uint16_t map_x = (uint16_t)(viewport_x + g_viewportX);
    uint16_t map_y = (uint16_t)((uint16_t)viewport_y + g_viewportY);
    uint32_t packed_point = (uint32_t)map_x | ((uint32_t)map_y << 16);
    uint32_t packed_argument = (uint32_t)map_y | ((uint32_t)(uint16_t)viewport_y << 16);
    uint32_t sound_index = g_cheatCounter;
    uint32_t sound_id = g_cheatExplosions[sound_index].base_index;
    if (sound_id == 0) {
        return 1;
    }
    Explosion_StartAtShortPoint(packed_point, packed_argument, sound_id, 0, 0x45, g_cheatExplosions[sound_index].damage_scale, 0, 1,
              g_cheatExplosionArg7, 0xffffffffu);
    return 1;
}

/* 0x40d5d0 */
uint32_t AM_FASTCALL IntArray_ContainsNumber(int32_t search_number, void *numbers, int32_t number_count)
{
    int number_index = 0;
    int found = 0;
    int *number_pointer = (int *)numbers;

    while (1) {
        if (number_index >= number_count) {
            break;
        }
        if (search_number == *number_pointer) {
            found = 1;
            break;
        }
        number_index++;
        number_pointer++;
    }

    return (uint32_t)found;
}

/* 0x40d600 */
uint32_t AM_FASTCALL Sprite_TestPointAgainstBoundsAndMask(struct Sprite *sprite, uint32_t point)
{

    struct ObjectSpriteImage *img = sprite->current_image;

    if (img != NULL && img->pixel_mask != NULL) {
        int32_t left;
        int32_t top;
        int32_t right;
        int32_t bottom;

        left = (int32_t)sprite->x - (int32_t)img->pivot_x;
        right = (int32_t)img->width + left;
        top = (int32_t)sprite->y - (int32_t)img->pivot_y;
        bottom = (int32_t)img->height + top;

        uint8_t contains_point = Rect_ContainsPoint(&left, (void *)(point));
        if (contains_point != 0) {
            return ((struct Sprite *)(sprite))->HasPixelsInCellSpan();
        }
        return contains_point;
    }

    if (img != NULL && (img->flags & 0x20) != 0) {
        return Sprite_TestPointAgainstBounds((struct Sprite *)((uint32_t)(uintptr_t)sprite), (const short *)(point));
    }

    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;

    left = (int32_t)sprite->x - (int32_t)img->pivot_x;
    right = (int32_t)img->width + left;
    top = (int32_t)sprite->y - (int32_t)img->pivot_y;
    bottom = (int32_t)img->height + top;

    return Rect_ContainsPoint(&left, (void *)(point));
}

/* 0x40d6b0 */
uint32_t AM_FASTCALL Sprite_TestPointAgainstBounds(struct Sprite *sprite, const int16_t *point)
{

    struct ObjectSpriteImage *img = sprite->current_image;
    int32_t origin_x = (int32_t)sprite->x - (int32_t)img->pivot_x;
    int32_t origin_y = (int32_t)sprite->y - (int32_t)img->pivot_y;
    uint32_t bounds[4];

    bounds[0] = img->left + (uint32_t)origin_x;
    bounds[1] = img->top + (uint32_t)origin_y;
    bounds[2] = img->right + (uint32_t)origin_x;
    bounds[3] = img->bottom + (uint32_t)origin_y;

    return (uint32_t)Rect_ContainsPoint(bounds, (void *)point);
}

/* 0x40d710 */
uint32_t Sprite::HasPixelsInCellSpan(void)
{
    struct Sprite * sprite = this;
    struct ObjectSpriteImage *img;
    const uint8_t *mask;
    const uint8_t *high_masks;
    const uint8_t *low_masks;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    int32_t cell_columns;
    int32_t padded_width;
    int32_t row_bits;
    int32_t row_bytes;
    int32_t column_alignment;
    int32_t boundary_parity;
    int32_t mask_index;
    int32_t row;
    uint32_t base_offset;
    uint32_t row_offset;

    img = sprite->current_image;
    mask = (const uint8_t *)img->pixel_mask;
    left = (int32_t)sprite->x - (int32_t)img->pivot_x;
    top = (int32_t)sprite->y - (int32_t)img->pivot_y;
    bottom = (int32_t)((uint32_t)img->height + (uint32_t)top);
    right = (int32_t)((uint32_t)img->width + (uint32_t)left);

    cell_columns = (int32_t)((uint32_t)(right >> 4) - (uint32_t)(left >> 4) + 1U);

    padded_width = (int32_t)((uint32_t)right - (uint32_t)left + 31U);
    row_bits = (int32_t)((uint32_t)right - (uint32_t)(padded_width % 32) - (uint32_t)left + 31U);
    row_bytes = row_bits >> 3;
    if (row_bits == 0) {
        return 0U;
    }

    column_alignment = left % 16;
    if (column_alignment < 8) {
        boundary_parity = 1;
        mask_index = 8 - column_alignment;
    } else {
        boundary_parity = 0;
        mask_index = 16 - column_alignment;
    }

    if (top >= bottom) {
        return 0U;
    }

    high_masks = (const uint8_t *)g_highPixelMasks;
    low_masks = (const uint8_t *)g_lowPixelMasks;
    base_offset = (uint32_t)row_bytes * (uint32_t)top;
    row_offset = base_offset;

    for (row = top; row < bottom; row++) {
        int32_t cell_column = 0;
        int32_t byte_index = (int32_t)(row_offset - base_offset);
        do {
            uint8_t mask_byte = mask[byte_index];
            if (boundary_parity == (byte_index % 2)) {
                if ((high_masks[mask_index] & mask_byte) != 0) {
                    return 1U;
                }
                cell_column = (int32_t)((uint32_t)cell_column + 1U);
                if (cell_column == cell_columns) {
                    break;
                }
                if ((low_masks[mask_index] & mask_byte) != 0) {
                    return 1U;
                }
            } else if (mask_byte != 0) {
                return 1U;
            }
            byte_index = (int32_t)((uint32_t)byte_index + 1U);
        } while ((byte_index % row_bytes) != 0);
        row_offset += (uint32_t)row_bytes;
    }

    return 0U;
}

/* 0x40d860 */
int32_t AM_FASTCALL Sprite_FindHighestCellByte(struct Sprite *sprite, struct CellByteMap *cell_map)
{
    struct CellMask mask;
    struct tagRECT bounds;
    struct tagRECT cells;
    struct tagRECT clip;
    struct ObjectSpriteImage *img;
    int32_t highest_byte = 0;

    cells.left = cell_map->cell_bounds.left << 4;
    cells.top = cell_map->cell_bounds.top << 4;
    cells.right = cell_map->cell_bounds.right << 4;
    cells.bottom = cell_map->cell_bounds.bottom << 4;
    img = sprite->current_image;
    bounds.left = sprite->x - img->pivot_x;
    bounds.right = img->width + bounds.left;
    bounds.top = sprite->y - img->pivot_y;
    bounds.bottom = img->height + bounds.top;
    if (Rect_Intersect(&bounds, &cells, 0) == 0)
        return highest_byte;

    img = sprite->current_image;
    if (img->pixel_mask != 0)
        Sprite_BuildCellMaskFromPixels((int32_t)(uintptr_t)sprite, &mask);
    else if (img->flags & 0x20)
        Sprite_FillCellMaskFromBounds(sprite, &mask);
    else
        Sprite_BuildCellMaskFromSurface((struct Sprite *)((int32_t)(uintptr_t)sprite), &mask);

    if (Rect_Intersect((const struct tagRECT *)&mask, &cell_map->cell_bounds, &clip) != 0) {
        int32_t row = clip.top;
        int32_t mask_index = (row - cell_map->cell_bounds.top) * (cell_map->cell_bounds.right - cell_map->cell_bounds.left);
        for (; row < clip.bottom; row++) {
            int32_t column;
            for (column = cell_map->cell_bounds.left; column < cell_map->cell_bounds.right; column++, mask_index++) {
                if (column >= clip.left && column < clip.right) {
                    int32_t cell_byte = cell_map->cell_bytes[mask_index];
                    if (cell_byte != 0
                        && mask.cell_flags[(row - mask.first_row) * (mask.end_column - mask.first_column)
                                            + column - mask.first_column] != 0
                        && cell_byte >= highest_byte)
                        highest_byte = cell_byte;
                }
            }
        }
    }
    return highest_byte;
}

/* 0x40d9d0 */
uint32_t AM_FASTCALL MapObjects_InitEmptyBuffer(uint32_t unknown_unused_argument, void *output)
{
    uint32_t allocation = lib_malloc(0);
    struct S40d9d0 {
        uint16_t entry_count;
        uint32_t buffer;
    };
    struct S40d9d0 *ptr = (struct S40d9d0 *)output;
    ptr->buffer = allocation;
    ptr->entry_count = 0;
    return 0;
}

/* 0x40d9f0 */
void Map_AdvanceObjectAnimations(void)
{
    struct ActiveAnimation *entries = (struct ActiveAnimation *)g_activeAnimations;
    struct ObjectAnimation *const *groups = (struct ObjectAnimation *const *)g_objectAnimationGroupsAddress;
    int32_t i;

    if (g_useImageCache != 0) {
        return;
    }
    for (i = 0; i < (int32_t)(int16_t)g_activeAnimationCount; i++) {
        struct ActiveAnimation *entry = &entries[i];
        struct MapObject *rec = entry->map_object;
        struct ObjectAnimation *desc = &groups[rec->type][rec->animation_index];
        if (rec->animation_frame == 0) {
            if (entry->elapsed_ms < desc->frame_duration_ms) {
                entry->elapsed_ms = (int16_t)((uint16_t)g_game->frame_delta_ms + (uint16_t)entry->elapsed_ms);
            } else {
                int16_t frame;
                entry->elapsed_ms = 0;
                frame = (int16_t)(((int32_t)entry->frame_index + 1) % (int32_t)desc->frame_count);
                entry->frame_index = frame;
                if (frame == 0) {
                    rec->image = desc->images;
                } else {
                    rec->image = desc->images + ((int32_t)desc->base_image_count + (int32_t)frame - 1);
                }
                Sprite_ForceRelinkCells(&entry->map_object->embedded_sprite, 1U);
            }
        }
    }
}

/* 0x40dab0 */
int32_t ObjUntyped::Map_ReplaceScriptText(void)
{
    uint32_t file_index = (uint32_t)this;
    int32_t previous_text = (int32_t)(intptr_t)g_mapScriptText;
    ((struct ObjUntyped *)(file_index))->Map_JoinScriptFiles();
    if (previous_text != (int32_t)(intptr_t)g_mapScriptText) {
        lib_free((void *)previous_text);
    }
    return (int32_t)(intptr_t)g_mapScriptText;
}

/* 0x40dae0 */
int32_t ObjUntyped::Map_ReplaceObjectScriptText(void)
{
    uint32_t file_index = (uint32_t)this;
    int32_t previous_text = g_objectScriptText;
    ((struct ObjUntyped *)(file_index))->Map_LoadObjectScript();
    if (previous_text != g_objectScriptText) {
        lib_free((void *)previous_text);
    }
    return g_objectScriptText;
}
