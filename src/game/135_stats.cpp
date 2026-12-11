#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "mfc.h"

#include "hybrid/135_stats.h"

/* 0x46a5e0 */
uint32_t InitPlayerStats(void)
{
    AM_TRACE(0x46a5e0);

    g_6a6458 = 0x54415453;

    g_6a645c = 0x30;

    {
        uint32_t *p = (uint32_t *)a_6a6460;
        uint32_t i;
        for (i = 0; i < 10; i++) {
            *p = 0;
            p++;
        }
    }

    {
        uint32_t *p = (uint32_t *)a_6a6490;
        uint32_t i;
        for (i = 0; i < 10; i++) {
            *p = 0;
            p++;
        }
    }

    {
        uint32_t *p = (uint32_t *)a_6a6430;
        uint32_t i;
        for (i = 0; i < 10; i++) {
            *p = 0;
            p++;
        }
    }

    g_selectedPlayerIndex = 0xffffffff;

    {
        uint32_t *p = (uint32_t *)g_playerNames;
        uint32_t i;
        for (i = 0; i < 0x12; i++) {
            *p = 0;
            p++;
        }
    }

    {
        const char *src = (const char *)a_4d3b30;
        char *dst = (char *)g_playerNames;
        const char *src_end = (const char *)s_4d3b40;

        do {
            uint32_t ebp_val;
            uint32_t loc_4;

            ebp_val = *(uint32_t *)src;

            *dst = 0;

            loc_4 = 0x12;

            ((struct NetConnection *)(g_obj_4b4188))->CheckRegValue(ebp_val, (unsigned int)(dst), (unsigned int)(&loc_4));

            if (*dst == 0) {
                const char *s = (const char *)s_4bd368;
                char *d = dst;
                uint32_t len;

                len = 0;
                while (s[len]) {
                    len++;
                }

                {
                    uint32_t i = len >> 2;
                    while (i--) {
                        *(uint32_t *)d = *(uint32_t *)s;
                        s += 4;
                        d += 4;
                    }
                }
                {
                    uint32_t i = len & 3;
                    while (i--) {
                        *d++ = *s++;
                    }
                }

                uint32_t len2 = 0;
                while (dst[len2]) {
                    len2++;
                }

                ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded(ebp_val, (unsigned int)(dst), len2);
            }

            src += 4;
            dst += 0x12;

        } while ((int32_t)src < (int32_t)src_end);
    }

    ((struct ObjUntyped *)(0))->g_6a6488_Set_46a7d0();

    UpdatePlayerStats(-1, 1, 0);

    return 0;
}

/* 0x46a6e0 */
uint32_t Nop_46a6e0(void)
{
    AM_TRACE(0x46a6e0);
    return 0;
}

/* 0x46a6f0 */
uint32_t Table4fe4c0_SelectIndicesFromObj4b3f70(void)
{
    AM_TRACE(0x46a6f0);

    struct Game *g = g_game;
    int32_t idx = ((struct ObjUntyped *)((uint32_t)g->record_id))->Table4fe4c0_FindIndexById();
    g_currentEntryIndex = (uint32_t)idx;

    if (idx != -1 && g->net_role == 0) {
        struct AiDefaultRecord *rec = g_4fe4c0_table[idx];
        int32_t sub_idx = Rec4fe4c0_FindSubIndexByWord(rec, (uint32_t)g->sub_record_id);
        g_subRecordIndex = (uint32_t)sub_idx;
        struct AiDefaultSubRecord *sub = &rec->sub_entries[sub_idx];
        int32_t leaf_idx = Rec4fe4c0Sub_FindIndexByKey(sub, (uint32_t)g->key);
        g_leafEntryIndex = (uint32_t)leaf_idx;
        return (uint32_t)leaf_idx;
    }

    struct AiDefaultRecord *rec0 = g_4fe4c0_table[0];
    g_currentEntryIndex = 0;
    g_subRecordIndex = 0;
    g_leafEntryIndex = 0;
    g->record_id = (int)rec0->record_id;
    struct AiDefaultSubRecord *sub0 = &rec0->sub_entries[g_subRecordIndex];
    g->sub_record_id = (int)sub0->key;
    g->key = (int)sub0->leaf_entries[g_leafEntryIndex].key;
    return (uint32_t)(uintptr_t)g;
}

/* 0x46a7c0 */
uint32_t g_6a6488_Get(void)
{
    AM_TRACE(0x46a7c0);
    return g_selectedPlayerIndex;
}

/* 0x46a7d0 */
uint32_t ObjUntyped::g_6a6488_Set_46a7d0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46a7d0);
    g_selectedPlayerIndex = arg_1;
    return 0;
}

/* 0x46a7e0 */
uint32_t AM_FASTCALL UpdatePlayerStats(int32_t row, uint32_t flags, int32_t save)
{
    AM_TRACE(0x46a7e0);
    uint32_t result = flags & 1;

    if (save != 0) {
        if (flags & 1) {
            if (row == -1) {
                char *dst = g_playerNames[g_6a6488_Get()];
                result = strlen(g_playerName) + 1;
                strcpy(dst, g_playerName);
            } else {
                result = ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded(((uint32_t *)a_4d3b30)[row], (uint32_t)(uintptr_t)g_playerNames[row], strlen(g_playerNames[row]));
            }
        }
        return result;
    }

    if (flags & 1) {
        if (row == -1) {
            strcpy(g_playerName, g_playerNames[g_6a6488_Get()]);
            result = 0;
        } else {
            uint32_t size = 0x11;
            result = ((struct NetConnection *)(g_obj_4b4188))->CheckRegValue(((uint32_t *)a_4d3b30)[row], (uint32_t)(uintptr_t)g_playerNames[row], (uint32_t)(uintptr_t)&size);
        }
    }
    if ((flags & 2) && row == -1) {
        g_playerStats = g_game->key;
        g_6a6494 = ((struct ObjUntyped *)(0))->Army_SumItemField68WhereField70AtLeast2();
        g_6a6498 = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_GetField20();
        g_6a649c = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_GetField24();
        g_6a64a4 = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_SumField20ExceptIndex();
        g_6a64a8 = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_SumField24ExceptIndex();
        g_6a64a0 = ((struct ObjUntyped *)(0))->PlayerTable4f91c4_GetField28();
        g_6a64ac = ((struct ObjUntyped *)(0))->Army_GetField198c_41a3c0();
        g_6a64b0 = ((struct ObjUntyped *)(0))->Army4f91c4_SumFirst4Dwords();
        result = ((struct ObjUntyped *)(0))->Army_SumOtherSlotsTable4f91b4();
        g_6a64b4 = result;
    }
    return result;
}

/* 0x46a970 */
uint32_t AM_FASTCALL SavePlayerStats(int32_t player, uint32_t value)
{
    struct Game *game;
    char filename[16];
    uint16_t header_value;
    uint32_t header_magic;
    uint32_t file;

    AM_TRACE(0x46a970);
    game = g_game;
    header_value = (uint16_t)value;
    header_magic = 0x54415453U;

    if (game->running_from_cdrom != 0)
        return (uint32_t)(uintptr_t)game;

    lib_sprintf(filename, s_4b2d7c,
                g_playerNames[(uint32_t)player & 0xffffU],
                (uint32_t)player & 0xffffU);
    UpdatePlayerStats(player, 1U, 0);
    UpdatePlayerStats(-1, 2U, 0);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();

    file = lib_fopen((uint32_t)(uintptr_t)filename, (uint32_t)(uintptr_t)a_4abb30);
    if (file == 0)
        return 0;

    lib_fwrite((uint32_t)(uintptr_t)&header_magic, 4U, 1U, file);
    lib_fwrite((uint32_t)(uintptr_t)&header_value, 4U, 1U, file);
    lib_fwrite((uint32_t)(uintptr_t)a_6a6490, 0x28U, 1U, file);
    ((struct ObjUntyped *)(file))->SaveMissionData();
    return lib_fclose((int32_t)file);
}

/* 0x46aa50 */
uint32_t AM_FASTCALL SaveAsf(int32_t row, uint32_t dx, uint32_t a, uint32_t b)
{
    AM_TRACE(0x46aa50);
    char name[32];
    lib_sprintf(name, s_4d3b70, g_playerNames[row]);
    return Stats_Save((uint32_t)name, (uint16_t)dx, (int16_t)a, (int32_t)b);
}

/* 0x46aaa0 */
uint32_t Stats_Load(void)
{
    AM_TRACE(0x46aaa0);
    struct StatsFileEntry entries[256];
    char name[32];
    uint32_t left;
    uint32_t count = 0;
    struct CrtFile *f;
    int32_t i, j, k;

    memset(entries, 0, sizeof(entries));
    lib_sprintf(name, s_4d3b70, g_playerNames[g_6a6488_Get()]);
    ((struct ObjUntyped *)((int32_t)(intptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    f = (struct CrtFile *)lib_fopen((uint32_t)name, (uint32_t)a_4abaf8);
    if (f != NULL) {
        if (File_ScanToDword(f, 0x43525453)) {
            File_ReadChecked((uint32_t)&left, 1, 4, (uint32_t)f, (uint32_t)s_4d3b78, 0x27c);
            if (!(f->_flag & CRT_IOEOF)) {
                while (left != 0) {
                    File_ReadChecked((uint32_t)&entries[count].field_0x0, 1, 2, (uint32_t)f,
                                     (uint32_t)s_4d3b78, 0x282);
                    left -= 2;
                    File_ReadChecked((uint32_t)&entries[count].field_0x2, 1, 1, (uint32_t)f,
                                     (uint32_t)s_4d3b78, 0x284);
                    left -= 1;
                    File_ReadChecked((uint32_t)&entries[count].field_0x3, 1, 1, (uint32_t)f,
                                     (uint32_t)s_4d3b78, 0x286);
                    left -= 1;
                    count++;
                    if (f->_flag & CRT_IOEOF)
                        break;
                }
            }
        }
        lib_fclose((int32_t)f);
    }

    for (i = 0; i < (int32_t)g_campaignCount; i++) {
        struct AiDefaultRecord *rec = g_4fe4c0_table[i];
        if (rec == NULL)
            continue;
        Stats_LookupFlagsAndSelectRecord(rec, (const struct Entry46b0e0 *)entries, count);
        for (j = 0; j < rec->field_0x0d0; j++) {
            struct AiDefaultSubRecord *sub = &rec->sub_entries[j];
            if (sub == NULL)
                continue;
            Stats_LookupFlagsAndSelectSubRecord((struct Obj46b040 *)sub, (void *)entries, count);
            for (k = 0; k < sub->leaf_index_upper_bound; k++) {
                struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[k];
                if (leaf == NULL)
                    continue;
                StatsEntry_LoadDwordFromByteTable((struct Obj46b080 *)leaf, (void *)entries, count);
                StatsEntry_LoadByteFromByteTable(leaf, (uint16_t *)entries, count);
            }
        }
    }

    if (g_main_wnd->records_marked != 0)
        return Rec4fe4c0_SetBit0OnAllRecordsAndSubentries();
    return (uint32_t)g_main_wnd;
}

/* 0x46acd0 */
uint32_t AM_FASTCALL Stats_Save(uint32_t filename, uint32_t key, int16_t leaf_key, int32_t bump)
{
    AM_TRACE(0x46acd0);
    struct WordKeyByteEntry entries[256];
    uint32_t tag;
    uint32_t length;
    uint16_t key16 = (uint16_t)key;
    int32_t count;
    int32_t i;
    int32_t found_rec;
    int32_t found_leaf;
    struct CrtFile *file;
    struct AiDefaultRecord *rec;
    struct AiDefaultSubRecord *sub;
    struct AiDefaultLeafRecord *leaf;

    {
        struct Game *game = g_game;
        if (game->running_from_cdrom != 0)
            return (uint32_t)(uintptr_t)game;
    }

    memset(entries, 0, sizeof(entries));
    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    file = (struct CrtFile *)(uintptr_t)lib_fopen(filename, (uint32_t)(uintptr_t)a_4abaf8);
    count = 0;
    if (file != NULL) {
        if (File_ScanToDword(file, 0x43525453  ) != 0) {
            struct WordKeyByteEntry *e = entries;
            File_ReadChecked((uint32_t)(uintptr_t)&length, 1, 4, (uint32_t)(uintptr_t)file,
                             (uint32_t)(uintptr_t)s_4d3b78, 0x2f8);
            while (!(file->_flag & CRT_IOEOF) && length != 0) {
                File_ReadChecked((uint32_t)(uintptr_t)&e->key_word, 1, 2,
                                 (uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)s_4d3b78, 0x2fe);
                length -= 2;
                File_ReadChecked((uint32_t)(uintptr_t)&e->byte_after_key, 1, 1,
                                 (uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)s_4d3b78, 0x300);
                length--;
                File_ReadChecked((uint32_t)(uintptr_t)&e->byte_result, 1, 1,
                                 (uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)s_4d3b78, 0x302);
                length--;
                e++;
                count++;
            }
        }
        lib_fclose((int32_t)(uintptr_t)file);
    }

    rec = g_4fe4c0_table[((struct ObjUntyped *)(key16))->Table4fe4c0_FindIndexById()];
    sub = &rec->sub_entries[Rec4fe4c0_FindSubIndexByWord(rec, (uint32_t)g_game->sub_record_id)];
    leaf = &sub->leaf_entries[Rec4fe4c0Sub_FindIndexByKey(sub, (uint32_t)(uint16_t)leaf_key)];

    found_rec = 0;
    found_leaf = 0;
    for (i = 0; i < count; i++) {
        struct WordKeyByteEntry *e = &entries[i];
        if (e->key_word == key16) {
            e->byte_after_key = (uint8_t)rec->field_0x000;
            found_rec = 1;
        } else if (e->key_word == (uint16_t)leaf_key) {
            e->byte_after_key = (uint8_t)leaf->entry_status_code;
            if (bump != 0)
                e->byte_result = ++leaf->output_byte;
            found_leaf = 1;
        }
        if (found_rec && found_leaf)
            break;
    }
    if (!found_rec && i < 0xff) {
        entries[i].key_word = rec->record_id;
        entries[i].byte_after_key = (uint8_t)rec->field_0x000;
        i++;
        count++;
    }
    if (!found_leaf && i < 0xff) {
        entries[i].key_word = leaf->key;
        entries[i].byte_after_key = (uint8_t)leaf->entry_status_code;
        if (bump != 0)
            leaf->output_byte++;
        entries[i].byte_result = leaf->output_byte;
        count++;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    file = (struct CrtFile *)(uintptr_t)lib_fopen(filename, (uint32_t)(uintptr_t)a_4abb30);
    if (file == NULL)
        return 0;
    length = (uint32_t)count * 4;
    tag = 0x43525453;
    lib_fwrite((uint32_t)(uintptr_t)&tag, 4, 1, (uint32_t)(uintptr_t)file);
    lib_fwrite((uint32_t)(uintptr_t)&length, 4, 1, (uint32_t)(uintptr_t)file);
    for (i = 0; i < count; i++) {
        lib_fwrite((uint32_t)(uintptr_t)&entries[i].key_word, 2, 1, (uint32_t)(uintptr_t)file);
        lib_fwrite((uint32_t)(uintptr_t)&entries[i].byte_after_key, 1, 1, (uint32_t)(uintptr_t)file);
        lib_fwrite((uint32_t)(uintptr_t)&entries[i].byte_result, 1, 1, (uint32_t)(uintptr_t)file);
    }
    return lib_fclose((int32_t)(uintptr_t)file);
}

/* 0x46afe0 */
uint32_t Block6a6490_CopyFrom6a64c0(void)
{
    AM_TRACE(0x46afe0);
    uint32_t *esi = (uint32_t *)a_6a64c0;
    uint32_t *edi = (uint32_t *)a_6a6490;
    int ecx = 10;

    while (ecx != 0) {
        *edi = *esi;
        esi++;
        edi++;
        ecx--;
    }

    return 0;
}

/* 0x46b000 */
uint32_t AM_FASTCALL Stats_LookupFlagsAndSelectRecord(struct AiDefaultRecord *self, const struct Entry46b0e0 *table, int32_t count)
{
    int32_t loc_0 = 0;
    uint32_t result;

    AM_TRACE(0x46b000);
    result = Table_FindByteByWordKey(((uint32_t)count & 0xffff0000u) |
                       (uint32_t)self->record_id,
                       table, count, &loc_0);
    if (result != 0)
        self->field_0x000 = (uint32_t)loc_0;

    result = (uint32_t)loc_0 & 5u;
    if (result == 5u)
        result = ((struct ObjUntyped *)((uint32_t)self->record_id))->List4fe4c0_SelectRecordById();
    return result;
}

struct Obj46b040 {
  uint32_t field_0x00;
  uint16_t field_0x04;
};

/* 0x46b040 */
void AM_FASTCALL Stats_LookupFlagsAndSelectSubRecord(struct Obj46b040 *self, void *table, int32_t count)
{
  AM_TRACE(0x46b040);
  uint32_t val = 0;

  if (Table_FindByteByWordKey(((uint32_t)count & 0xFFFF0000U) | (uint32_t)self->field_0x04,
                (const struct Entry46b0e0 *)table, count, (int *)&val) != 0) {
    self->field_0x00 = val;
  }
  if ((val & 5U) == 5U) {
    ((struct ObjUntyped *)((uint32_t)self->field_0x04))->List4fe4c0_SelectSubRecordById();
  }
}

struct Obj46b080 {
    int32_t field_0x00;
    uint8_t pad_0x04[4];
    uint16_t field_0x08;
    uint16_t pad_0x0a;
};

/* 0x46b080 */
uint32_t AM_FASTCALL StatsEntry_LoadDwordFromByteTable(struct Obj46b080 *obj, void *table, int32_t count)
{
    AM_TRACE(0x46b080);
    int32_t val = 0;
    uint32_t key = ((uint32_t)count & 0xffff0000u) | (uint32_t)obj->field_0x08;
    uint32_t res = Table_FindByteByWordKey(key, (const struct Entry46b0e0 *)(table), count, &val);
    if (res != 0) {
        obj->field_0x00 = val;
    }
    return res;
}

/* 0x46b0b0 */
uint32_t AM_FASTCALL StatsEntry_LoadByteFromByteTable(struct AiDefaultLeafRecord *leaf, uint16_t *table, uint32_t count)
{
    uint8_t local_m3;
    uint32_t result;

    AM_TRACE(0x46b0b0);
    local_m3 = 0;
    result = Table_FindByteAtOffset3ByWordKey((count & 0xffff0000U) |
                       (uint32_t)leaf->key,
                       table, (int32_t)count, &local_m3);
    if (result != 0)
        leaf->output_byte = local_m3;
    return result;
}

struct Entry46b0e0 {
    uint16_t field_0x00;
    int8_t   field_0x02;
    uint8_t  pad_0x03;
};
AM_STATIC_ASSERT(sizeof(struct Entry46b0e0) == 4, "Entry46b0e0 size");

/* 0x46b0e0 */
uint32_t AM_FASTCALL Table_FindByteByWordKey(uint16_t key, const struct Entry46b0e0 *table, int32_t count, int32_t *out_val)
{
    AM_TRACE(0x46b0e0);
    int32_t i = 0;
    uint32_t found = 0;
    const struct Entry46b0e0 *cur = table;

    *out_val = 0;
    while (i < count) {
        if (cur->field_0x00 == key) {
            found = 1;
            break;
        }
        cur++;
        i++;
    }

    if (found != 0) {
        *out_val = (int32_t)cur->field_0x02;
    }

    return found;
}

/* 0x46b120 */
uint32_t AM_FASTCALL Table_FindByteAtOffset3ByWordKey(uint16_t key, void *table, int32_t count, uint8_t *out)
{
    AM_TRACE(0x46b120);
    struct WordKeyByteEntry *entry = (struct WordKeyByteEntry *)(table);
    int32_t i;
    uint32_t found = 0;

    for (i = 0; i < count; i++, entry++) {
        if (entry->key_word == key) {
            found = 1;
            break;
        }
    }

    if (found != 0)
        *out = entry->byte_result;

    return found;
}

/* 0x46b160 */
uint32_t AM_FASTCALL File_LoadStatChunk(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x46b160);
    struct CrtFile *file;
    uint32_t result = 1;
    uint32_t max_len;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    file = (struct CrtFile *)(uintptr_t)lib_fopen(arg_2,
            (uint32_t)(uintptr_t)a_4abaf8);
    if (file == NULL)
        return result;

    if (File_ScanToDword(file, 0x54415453) != 0) {
        max_len = 0x28;
        result = File_ReadClampedBlock((uint32_t)(uintptr_t)file, arg_1,
                &max_len);
    }
    lib_fclose((int32_t)(uintptr_t)file);
    return result;
}

/* 0x46b1d0 */
void * AM_FASTCALL Asf_GetSlotRecord(int32_t arg_1, uint16_t arg_2)
{
    AM_TRACE(0x46b1d0);

    char *row = g_playerNames[arg_1];
    const char *new_player = s_4bd368;
    int32_t cmp_result = 0;
    char sprintf_buf[32];
    uint16_t loc_20 = arg_2;
    void *result = a_6a6430;

    for (;;) {
        uint8_t row_byte = (uint8_t)row[0];
        uint8_t name_byte = (uint8_t)new_player[0];
        if (row_byte != name_byte) {
            cmp_result = row_byte < name_byte ? -1 : 1;
            break;
        }
        if (row_byte == 0) {
            break;
        }

        row_byte = (uint8_t)row[1];
        name_byte = (uint8_t)new_player[1];
        if (row_byte != name_byte) {
            cmp_result = row_byte < name_byte ? -1 : 1;
            break;
        }
        row += 2;
        new_player += 2;
        if (row_byte == 0) {
            break;
        }
    }

    if (cmp_result != 0) {
        lib_sprintf(sprintf_buf, s_4b2d7c, g_playerNames[arg_1],
                    (uint32_t)loc_20 & 0xffff);
        if (File_LoadStatChunk((uint32_t)a_6a6430,
                               (uint32_t)sprintf_buf) != 0) {
            result = NULL;
        }
    }

    if (result != NULL &&
        ((struct Data6a6430 *)result)->id !=
            ((uint32_t)loc_20 & 0xffff)) {
        result = NULL;
    }
    return result;
}

/* 0x46b280 */
uint32_t AM_FASTCALL File_IsMissing(const char *name)
{
    AM_TRACE(0x46b280);
    uint32_t missing = 1;
    ((struct ObjUntyped *)((int32_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    uint32_t stream = lib_fopen((uint32_t)name, (uint32_t)a_4abaf8);
    if (stream != 0) {
        lib_fclose(stream);
        missing = 0;
    }
    return missing;
}

/* 0x46b2c0 */
uint32_t ObjUntyped::Block6a6490_GetDword1BySelector(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b2c0);
    if (arg_1 != -1) {
        return ((struct Data6a6430 *)a_6a6430)->field_0x004;
    }
    return ((struct StatsBlock *)a_6a6490)->field_0x004;
}
