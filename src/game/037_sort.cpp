#include <windows.h>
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

#include "hybrid/037_sort.h"

/* 0x421440 */
uint32_t Tables4fe600_4fe708_Clear(void)
{
    AM_TRACE(0x421440);
    uint32_t *dst = (uint32_t *)a_4fe730;
    uint32_t count = 0x1b05;
    while (count != 0) {
        *dst = 0;
        dst = dst + 1;
        count = count - 1;
    }
    g_4fe708 = 0;
    g_rockToSitemCount = 0;
    return 0;
}

/* 0x421460 */
uint32_t ObjUntyped::Next_421460(void)
{
    void * arg_1 = (void *)this;
    uintptr_t address = (uintptr_t)arg_1;
    uintptr_t end;
    struct AiKeyEntry *entry;

    AM_TRACE(0x421460);

    if (address > (uintptr_t)a_4ff2c4) {
        end = (uintptr_t)a_4ff2b0 + (uintptr_t)g_4fe708 * 20U;
        if (address <= end) {
            entry = (struct AiKeyEntry *)arg_1;
            if (entry->field_0x000 == entry[1].field_0x000 &&
                entry->field_0x002 == entry[1].field_0x002)
                return (uint32_t)(uintptr_t)&entry[1];
        }
    }

    if (address > (uintptr_t)a_4feaf4) {
        end = (uintptr_t)a_4feae0 + (uintptr_t)g_rockToSitemCount * 20U;
        if (address <= end) {
            entry = (struct AiKeyEntry *)arg_1;
            if (entry->field_0x000 == entry[1].field_0x000 &&
                entry->field_0x002 == entry[1].field_0x002)
                return (uint32_t)(uintptr_t)&entry[1];
        }
    }

    return 0;
}

/* 0x4214d0 */
struct AiKeyEntry * AM_FASTCALL Tables4ff2c4_4feaf8_FindRecordByKey(int32_t key_part1, int32_t key_part2, int32_t key_part3)
{
    int32_t key1;
    int32_t key2;
    int32_t lo;
    int32_t hi;

    AM_TRACE(0x4214d0);
    key1 = (((key_part1 << 10) + key_part2) << 5) + key_part3;
    if (key_part2 != 0) {
        struct AiKeyEntry *tbl1 = (struct AiKeyEntry *)a_4ff2c4;
        lo = 0;
        hi = (int32_t)g_4fe708;
        while (lo < hi) {
            int32_t mid = ((hi - lo) >> 1) + lo;
            struct AiKeyEntry *e = &tbl1[mid];
            int32_t cur = ((((int32_t)e->field_0x000 << 10) + (int32_t)e->field_0x002) << 5) +
                          (int32_t)e->field_0x004;
            if (cur == key1) {
                return e;
            }
            if (cur < key1) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
    }

    key2 = (key_part1 << 15) + key_part3;
    {
        struct AiKeyEntry *tbl2 = (struct AiKeyEntry *)a_4feaf4;
        lo = 0;
        hi = (int32_t)g_rockToSitemCount;
        while (lo < hi) {
            int32_t mid = ((hi - lo) >> 1) + lo;
            struct AiKeyEntry *e = &tbl2[mid];
            int32_t cur = ((int32_t)e->field_0x000 << 15) + (int32_t)e->field_0x004;
            if (cur == key2) {
                return e;
            }
            if (cur < key2) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
    }
    return NULL;
}

/* 0x4215a0 */
uint32_t AM_FASTCALL Struct20_Swap(void *a, void *b)
{
    AM_TRACE(0x4215a0);
    uint32_t local_buf[5];
    uint32_t *src1 = (uint32_t *)a;
    uint32_t *src2 = (uint32_t *)b;
    uint32_t *dst1 = (uint32_t *)a;
    uint32_t *dst2 = (uint32_t *)b;

    for (int i = 0; i < 5; i++) {
        local_buf[i] = src1[i];
    }

    for (int i = 0; i < 5; i++) {
        dst1[i] = src2[i];
    }

    for (int i = 0; i < 5; i++) {
        dst2[i] = local_buf[i];
    }

    return 0;
}

/* 0x4215e0 */
uint32_t Table4ff2c4_SortByPackedKey(void)
{
    AM_TRACE(0x4215e0);

    for (;;) {
        const uint32_t *count_ptr = &g_4fe708;
        uint32_t count = *count_ptr;
        if ((int32_t)count < 1) {
            return count;
        }

        int32_t target_key = (((int32_t)(int16_t)g_4ff2c4 << 10) +
                              (int32_t)(int16_t)g_4ff2c6) << 5;
        target_key += (int32_t)(int16_t)g_4ff2c8;
        struct AiKeyEntry *target = (struct AiKeyEntry *)a_4ff2c4;
        uint32_t changed = 0;

        int32_t entries = (int32_t)(count - 1);
        if (entries > 0) {
            struct AiKeyEntry *entry = (struct AiKeyEntry *)a_4ff2d8;
            for (int32_t i = 0; i < entries; i++, entry++) {
                int32_t entry_key = (((int32_t)entry->field_0x000 << 10) +
                                     (int32_t)entry->field_0x002) << 5;
                entry_key += (int32_t)entry->field_0x004;

                if (target_key <= entry_key) {
                    target = entry;
                    target_key = entry_key;
                } else {
                    Struct20_Swap(target, entry);
                    changed = 1;
                }
            }
        }

        if (changed == 0) {
            return g_4fe708;
        }
    }
}

/* 0x421670 */
void Table4feaf4_SortByPackedKey(void)
{
    struct AiKeyEntry *best;
    struct AiKeyEntry *entry;
    int32_t ref_key;
    int32_t entry_key;
    uint32_t count;
    uint32_t called;
    int32_t visited;

    AM_TRACE(0x421670);

    count = g_rockToSitemCount;
    if ((int32_t)count < 1)
        return;

    for (;;) {
        best = (struct AiKeyEntry *)a_4feaf4;
        ref_key = ((((int32_t)best->field_0x000 * 1024) + (int32_t)best->field_0x002) * 32)
                  + (int32_t)best->field_0x004;
        called = 0;

        if ((int32_t)(count - 1u) > 0) {
            visited = 0;
            entry = (struct AiKeyEntry *)a_4feb08;
            do {
                entry_key = ((((int32_t)entry->field_0x000 * 1024) + (int32_t)entry->field_0x002) * 32)
                            + (int32_t)entry->field_0x004;
                if (ref_key <= entry_key) {
                    best = entry;
                    ref_key = entry_key;
                } else {
                    Struct20_Swap(best, entry);
                    called = 1;
                }
                visited++;
                entry++;
                count = g_rockToSitemCount;
            } while (visited < (int32_t)(count - 1u));
        }

        if (called == 0)
            break;
    }
}

/* 0x421700 */
uint32_t Tables4ff2c4_4feaf4_SortAndFindRecords(void)
{
    struct AiKeyEntry *rec;
    int32_t i;
    uint32_t eax;

    AM_TRACE(0x421700);
    Table4ff2c4_SortByPackedKey();
    Table4feaf4_SortByPackedKey();

    rec = (struct AiKeyEntry *)a_4ff2c4;
    i = 0;
    if ((int32_t)(g_4fe708 - 1) > 0) {
        do {
            if ((int32_t)rec->field_0x004 > 1) {
                Tables4ff2c4_4feaf8_FindRecordByKey((int32_t)rec->field_0x000, (int32_t)rec->field_0x002, 0);
                Tables4ff2c4_4feaf8_FindRecordByKey((int32_t)rec->field_0x000, (int32_t)rec->field_0x002,
                          (int32_t)rec->field_0x004 - 1);
            }
            rec++;
            i++;
        } while (i < (int32_t)(g_4fe708 - 1));
    }

    rec = (struct AiKeyEntry *)a_4feaf4;
    i = 0;
    eax = g_rockToSitemCount - 1;
    if ((int32_t)eax > 0) {
        do {
            if ((int32_t)rec->field_0x004 > 1) {
                Tables4ff2c4_4feaf8_FindRecordByKey((int32_t)rec->field_0x000, (int32_t)rec->field_0x002, 0);
                eax = (uint32_t)(uintptr_t)Tables4ff2c4_4feaf8_FindRecordByKey((int32_t)rec->field_0x000,
                                                     (int32_t)rec->field_0x002,
                                                     (int32_t)rec->field_0x004 - 1);
            }
            rec++;
            i++;
        } while (i < (int32_t)(g_rockToSitemCount - 1));
    }

    return eax;
}

/* 0x4217b0 */
uint32_t ObjUntyped::Ai_LoadDefault(void)
{
    uint32_t self_ = (uint32_t)this;
    const char *src;
    char *dst;
    uint32_t len;
    uint32_t h_resource;
    uint32_t h_data;
    uint32_t result;

    AM_TRACE(0x4217b0);
    g_aiLineIndex = 0xffffffff;
    src = s_4b3e40;
    len = 0;
    do {
        len++;
    } while (src[len - 1] != '\0');

    dst = g_4bd2a0_name;
    while (len != 0) {
        *dst++ = *src++;
        len--;
    }

    g_4fe5f8 = 0;
    g_4fe608 = 0;
    g_4fe4d0 = 0;
    h_resource = (uint32_t)(uintptr_t)imp_FindResourceA(NULL, g_4bd2a0_name, (const char *)(10));
    g_4fe4d0 = h_resource;
    if (h_resource != 0) {
        h_data = (uint32_t)(uintptr_t)imp_LoadResource(NULL, (HRSRC)(uintptr_t)h_resource);
        result = (uint32_t)(uintptr_t)imp_LockResource((HGLOBAL)(uintptr_t)h_data);
        g_aiDefaultData = result;
        if (result == 0) {
            goto	cleanup;
        }
        g_aiResourceData = result;
        Ai_ReadLinesAndDispatchTokenHandlers();
    } else {
        ((struct ObjUntyped *)((int32_t)self_))->DriveManager_ChdirDotThenPath();
        result = (uint32_t)(uintptr_t)lib_fopen((uint32_t)(uintptr_t)g_4bd2a0_name,
                                                (uint32_t)(uintptr_t)s_4b03d0);
        g_4fe5f8 = result;
        if (result != 0) {
            Ai_ReadLinesAndDispatchTokenHandlers();
        }
    }

cleanup:
    if (g_4fe4d0 == 0) {
        if (g_4fe5f8 != 0) {
            lib_fclose((int32_t)g_4fe5f8);
        }
        g_4fe5f8 = 0;
    }
    if (g_4fe4d0 != 0) {
        g_4fe4d0 = 0;
    }
    return Nop_422f70();
}

/* 0x4218a0 */
void ObjUntyped::Ai_LoadResource(void)
{
    const char * name = (const char *)this;
    AM_TRACE(0x4218a0);
    char saved[252];
    if (g_4fe70c != 0)
        Ai_FreeData();
    if ((int32_t)g_campaignCount == -1)
        Rec4fe4c0_SetBit0OnAllRecordsAndSubentries();
    g_aiLineIndex = (uint32_t)-1;
    strcpy(saved, g_4bd2a0_name);
    g_4fe5f8 = 0;
    strcpy(g_4bd2a0_name, name);
    g_4fe608 = 0;
    g_4fe4d0 = 0;
    g_campaignCount = 0;
    g_4fe718 = 0;
    HRSRC res = imp_FindResourceA(NULL, name, MAKEINTRESOURCEA(10));
    g_4fe4d0 = (uint32_t)res;
    int parse = 0;
    if (res != NULL) {
        void *p = imp_LockResource(imp_LoadResource(NULL, res));
        g_aiDefaultData = (uint32_t)p;
        if (p != NULL) {
            g_aiResourceData = (uint32_t)p;
            parse = 1;
        }
    } else {
        g_4fe5f8 = lib_fopen((uint32_t)name, (uint32_t)s_4b03d0);
        parse = g_4fe5f8 != 0;
    }
    if (parse) {
        Ai_ReadLinesAndDispatchTokenHandlers();
        strcpy(g_4bd2a0_name, saved);
        Table4fe4c0_SelectIndicesFromObj4b3f70();
        Stats_Load();
        g_4fe70c = 1;
    }
    if (g_4fe4d0 == 0) {
        if (g_4fe5f8 != 0)
            lib_fclose((int32_t)g_4fe5f8);
        g_4fe5f8 = 0;
    }
    if (g_4fe4d0 != 0)
        g_4fe4d0 = 0;
    Nop_422f70();
}

/* 0x421a00 */
uint32_t Ai_FreeData(void)
{
    AM_TRACE(0x421a00);

    volatile uint32_t *count_address = &g_campaignCount;
    uint32_t count = *count_address;
    uint32_t index = 0;

    if ((int32_t)count > 0) {
        struct AiDefaultRecord **entry = g_4fe4c0_table;
        do {
            lib_free(*entry);
            count = *count_address;
            *entry = 0;
            ++index;
            ++entry;
        } while ((int32_t)index < (int32_t)count);
    }

    g_campaignCount = 0;
    return count;
}

/* 0x421a40 */
uint32_t Ai_ReadLinesAndDispatchTokenHandlers(void)
{
    uint32_t done;

    AM_TRACE(0x421a40);
    done = 0;
    g_4fe5f0 = 0xffffffff;
    do {
        if (Ai_ReadNextLine() == 0) {
            done = 1;
        } else {
            struct TokenHandlerEntry *rec = (struct TokenHandlerEntry *)(uintptr_t)Table4b3208_FindEntryByToken();

            if (rec != NULL && rec->field_0x008 != NULL) {
                rec->field_0x008(rec->argument);
            }
        }
    } while (done == 0);
    return Tables4ff2c4_4feaf4_SortAndFindRecords();
}
