#include <windows.h>
#include <math.h>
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

#include "hybrid/114_text_3.h"

/* 0x45da70 */
uint32_t Obj45cc50::Campaign_ClearCountersAndLoadFiles(void)
{
    struct Obj45cc50 * self = this;
    AM_TRACE(0x45da70);
    g_6a4f60 = 0;
    g_6a4f64 = 0;
    return (uint32_t)((struct Obj45cc50 *)((uint32_t)self))->LoadCampaignFiles();
}

/* 0x45da90 */
uint32_t Arr6a4f60_FreeAll_45da90(void)
{
    AM_TRACE(0x45da90);
    void **esi = (void **)a_6a4f60;
    do {
        if (*esi != 0) {
            lib_free(*esi);
            *esi = 0;
        }
        esi++;
    } while ((uint32_t)esi < (uint32_t)(a_6a4f60 + 8));
    return 0;
}

/* 0x45dac0 */
int32_t AM_FASTCALL Obj45cc50_SetTextAndFlags_45dac0(struct Obj45cc50 *group, struct AiDefaultSubRecord *sub)
{
    AM_TRACE(0x45dac0);

    int16_t idx = (int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    struct Rec4c8290 *rec = g_textLabelRecs[idx];

    SetTextFromStringOrResource(group, sub->smack_file_name);

    uint32_t key = (uint32_t)sub->key << 16;
    struct tagPOINTS pos;
    pos.x = 0x28;
    pos.y = 0x2c;

    int32_t i = 0;
    if (sub->leaf_index_upper_bound > 0) {
        void **slot = group->children;
        struct AiDefaultLeafRecord *leaf = sub->leaf_entries;

        do {
            struct Obj6a5050 *obj = (struct Obj6a5050 *)*slot;
            uint32_t flags = leaf->entry_status_code;
            uint32_t val;

            if ((flags & 5U) == 5U) {
                val = 0x11U;
            } else if ((flags & 1U) == 1U) {
                if ((obj->flags & 2U) == 2U) {
                    val = (uint32_t)rec->state4_colour_index;
                } else {
                    val = (uint32_t)rec->state0_alt_colour_index;
                }
            } else {
                val = (uint32_t)rec->state4_colour_index;
            }

            Slot6a5458_SetArray14Entry_45e950(obj, 0, val);
            Obj6a5050_TranslatePositionFields(obj, (const struct Box16 *)(&pos));
            SetText_45e6f0(obj, leaf->mission_text);

            key = (key & 0xffff0000U) | (uint32_t)leaf->key;
            Obj6a5050_SetField038_45eac0((struct Obj6a5050 *)((int32_t)(intptr_t)obj), key);
            Obj_SetField28To34ByIndex_45eae0((void *)((int32_t)(intptr_t)obj), 2U, (uint32_t)(uintptr_t)am_fnaddr_of(&Obj6a5050::MapEntry_CheckFileAndEnterScreen));

            if (leaf->entry_status_code == 0U) {
                Flags_OrMaskOrClearIfZero(obj, 2U);
            } else {
                Flags_ClearMaskBitsOrZero(obj, 7U);
            }

            obj->needs_redraw = 1;
            pos.y += 0x14;
            slot++;
            i++;
            leaf++;
        } while (i < sub->leaf_index_upper_bound);
    }

    return i;
}

/* 0x45dc10 */
int32_t Obj45cc50::LoadCampaignFiles(void)
{
    struct Obj45cc50 * obj = this;
    char path[0x40];
    WIN32_FIND_DATAA find_data;
    HANDLE find;
    char **list = (char **)a_6a4f60;
    int32_t count = 0;

    AM_TRACE(0x45dc10);

    Arr6a4f60_FreeAll_45da90();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abdc0))->DriveManager_ChdirDotThenPath();

    strcpy(path, s_4c827c);
    find = imp_FindFirstFileA(path, &find_data);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (&list[count] >= (char **)a_6a4fdc)
                break;
            if (strlen(find_data.cFileName) != 0) {
                uint32_t block = lib_malloc(strlen(find_data.cFileName) + 1);
                char *name = (char *)(uintptr_t)block;
                if (name == NULL)
                    return 0;
                strcpy(name, find_data.cFileName);
                list[count] = name;
                count++;
                ((struct ObjUntyped *)(find_data.cFileName))->Ai_LoadResource();
            }
        } while (imp_FindNextFileA(find, &find_data));
    }
    imp_FindClose(find);
    list[count] = NULL;

    if ((int32_t)g_campaignCount > 4)
        ((struct Obj45cc50 *)((int32_t)(uintptr_t)obj))->PtrList_ClearLow2BitsIfBit0x200_45de50();
    ((struct Obj45cc50 *)((uint32_t)(uintptr_t)obj))->Obj_SetTextAndFlagsForFirstNIndices_45dd60((int32_t)g_campaignCount);
    return (int32_t)g_campaignCount;
}

/* 0x45dd60 */
uint32_t Obj45cc50::Obj_SetTextAndFlagsForFirstNIndices_45dd60(int32_t count)
{
    struct Obj45cc50 * group = this;
    AM_TRACE(0x45dd60);
    int16_t offset[2];
    int32_t i;

    offset[0] = 0;
    offset[1] = 0x46;

    for (i = 0; i < count; i++) {
        Obj_SetTextAndFlags_45ddb0(group, (struct Obj45ddb0Arg *)g_4fe4c0_table[i], offset, i);
        offset[1] += 0x28;
    }

    return 1;
}

/* 0x45ddb0 */
uint32_t AM_FASTCALL Obj_SetTextAndFlags_45ddb0(struct Obj45cc50 *group, struct Obj45ddb0Arg *arg, int16_t *offset, int32_t index)
{
    AM_TRACE(0x45ddb0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)group->children[index];
    int16_t pos[2];

    int16_t *src = (int16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();

    pos[0] = (int16_t)(src[0] + offset[0]);
    pos[1] = (int16_t)(src[1] + offset[1]);

    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)obj, pos);
    SetText_45e6f0(obj, (char *)arg->text);
    Obj6a5050_SetField038_45eac0((struct Obj6a5050 *)((int32_t)(uintptr_t)obj), arg->field_0x004);
    Obj_SetField28To34ByIndex_45eae0((struct Obj6a5050 *)obj, 2, (uint32_t)(uintptr_t)am_fnaddr_of(&Game::List4fe4c0_SelectRecordFromField38AndEnterState4));

    if (arg->field_0x000 != 0) {
        Flags_ClearMaskBitsOrZero(obj, 7);
    } else {
        Flags_OrMaskOrClearIfZero(obj, 2);
    }
    return 1;
}

/* 0x45de50 */
uint32_t Obj45cc50::PtrList_ClearLow2BitsIfBit0x200_45de50(void)
{
    struct Obj45cc50 * obj = this;
  AM_TRACE(0x45de50);
  int32_t i = 0;

  if (obj->count > 0) {
    do {
      struct Obj6a5050 *entry = (struct Obj6a5050 *)obj->children[i];
      uint32_t flags = entry->flags;

      if ((flags & 0x200) == 0x200) {
        entry->flags = flags & 0xfffffffc;
      }
      i++;
    } while (i < obj->count);
  }

  return (uint32_t)obj->count;
}

/* 0x45de90 */
uint32_t Obj45cc50::Obj_PropagateBit200ToBit0OfChildren_45de90(void)
{
    struct Obj45cc50 * self_ = this;
    AM_TRACE(0x45de90);

    int32_t count = self_->count;

    if (count <= 0) {
        return (uint32_t)count;
    }

    void **ptr = self_->children;
    uint32_t i = 0;

    do {
        uint32_t *addr = (uint32_t *)*ptr;
        uint32_t tmp = *addr;
        if ((tmp & 0x200) == 0x200) {
            *addr = tmp | 1;
        }
        ptr++;
        i++;
    } while (i < (uint32_t)count);

    return (uint32_t)count;
}

/* 0x45ded0 */
uint32_t AM_FASTCALL TranslatePositionFields_45ded0(int32_t arg_1, void *arg_2, int32_t arg_3)
{
    AM_TRACE(0x45ded0);
    struct Obj45cc50 *group = (struct Obj45cc50 *)arg_1;
    const struct Box16 *delta = (const struct Box16 *)arg_2;
    POINTS *pos;

    pos = (POINTS *)((struct ObjUntyped *)(arg_1))->AddrOfField0xA8_45ce30();
    pos->x = (int16_t)(pos->x + delta->x);
    pos->y = (int16_t)(pos->y + delta->y);

    pos = (POINTS *)((struct ObjUntyped *)(arg_1))->AddrOfField0xAC_45cf90();
    pos->x = (int16_t)(pos->x + delta->x);
    pos->y = (int16_t)(pos->y + delta->y);

    if (arg_3 == 0) {
        return 0;
    }

    struct Box16 step;
    step.x = 0;
    step.y = 0;
    step.width = 0;
    step.height = 0;
    for (int32_t i = 0; i < group->count; i++) {
        switch (arg_3) {
        case 1:
            Obj6a5050_TranslatePositionFields((struct Obj6a5050 *)group->children[i], delta);
            break;
        case 2:
            Obj6a5050_TranslatePositionFields((struct Obj6a5050 *)group->children[i], &step);
            step.x = (int16_t)(step.x + delta->x);
            step.y = (int16_t)(step.y + delta->y);
            break;
        }
    }
    return (uint32_t)group->count;
}

/* 0x45df70 */
uint32_t Obj45cc50::Obj_SetField3cOfChildrenAndField9c_45df70(void)
{
    struct Obj45cc50 * self_ = this;
    AM_TRACE(0x45df70);
    int32_t i = 0;
    if (self_->count > 0) {
        void **slot = self_->children;
        do {
            ((struct Obj6a5050 *)*slot)->needs_redraw = 1;
            i++;
            slot++;
        } while (i < self_->count);
    }
    self_->needs_redraw = 1;
    return (uint32_t)i;
}

/* 0x45dfb0 */
uint32_t ObjUntyped::Obj45cc50_CallOnChildren_45dfb0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x45dfb0);
    uint32_t *p = (uint32_t *)arg_1;
    ((struct Obj45cc50 *)(arg_1))->Obj45cc50_GetBox_45d0a0();
    if ((p[0] & 0x8000000) != 0x8000000) {
        int32_t count = p[0x39];
        int32_t i = 0;
        uint32_t *ptr = &p[0x3a];
        if (count > 0) {
            do {
                Obj_FirstDwordBit0_460a20();
                i++;
                ptr++;
            } while (i < count);
        }
    }
    return 0;
}

/* 0x45e000 */
uint32_t Player_Init(void)
{
    AM_TRACE(0x45e000);

    {
        uint32_t *dst = (uint32_t *)a_6a5058;
        int i = 0x100;
        while (i > 0) {
            *dst = 0;
            dst++;
            i--;
        }
    }

    {
        uint32_t *dst = (uint32_t *)a_6a5058;
        int i = 0x100;
        while (i > 0) {
            *dst = 0;
            dst++;
            i--;
        }
    }

    {
        const char *str = s_4bd368;
        uint32_t ecx = 0xffffffff;
        const char *ptr = str;
        char c;
        do {
            if (ecx == 0) break;
            ecx--;
            c = *ptr;
            ptr++;
        } while (c != '\0');

        uint32_t len = ~ecx - 1;

        g_playerListCount = 0;
        g_activePlayerEntry = 0;
        g_6a5050 = 0;
        g_6a5038 = len;
    }

    Forward_Slot6a5458_CreateAndInit_WithEdx0_WithG_4c8c20_45fd40();
    Forward_Slot6a5458_CreateAndInit_WithEdx1_WithG_4c8d60_45fd50();
    Slot6a5458_CreateAndInit4c8ea0Idx2_45fd60();
    InitSlot4_45fd70();

    return 0;
}

/* 0x45e060 */
void Arr6a5058_FreeAll_45e060(void)
{
    AM_TRACE(0x45e060);
    Obj45e2a0_ReleaseGlobal_6a5468();
    Obj45e2a0_ReleaseGlobal_6a5464();
    Obj45e2a0_ReleaseGlobal_6a5460();
    Obj45e2a0_ReleaseGlobal_6a545c();
    Obj6a5458_ReleaseAndClear_45fd80();

    if (g_playerListCount > 0) {
        int32_t i = 0;
        do {
            struct Obj6a5050 *entry = a_6a5058[i];
            if (entry != NULL) {
                if ((entry->flags & 0x800000u) == 0x800000u) {
                    if (entry->variant0_name != 0) {
                        ((struct Image *)(&entry->variant0_image))->Image_Release();
                    }
                    if (entry->variant1_name != 0) {
                        ((struct Image *)(&entry->variant1_image))->Image_Release();
                    }
                    if (entry->variant23_name != 0) {
                        ((struct Image *)(&entry->variant23_image))->Image_Release();
                    }
                    if (entry->variant4_name != 0) {
                        ((struct Image *)(&entry->variant4_image))->Image_Release();
                    }
                }
                lib_free(entry);
            }
            i++;
        } while (i < g_playerListCount);
    }
}

/* 0x45e120 */
uint32_t Obj6a5458_ReleaseAllGlobals(void)
{
    AM_TRACE(0x45e120);
    Obj45e2a0_ReleaseGlobal_6a5468();
    Obj45e2a0_ReleaseGlobal_6a5464();
    Obj45e2a0_ReleaseGlobal_6a5460();
    Obj45e2a0_ReleaseGlobal_6a545c();
    return Obj6a5458_ReleaseAndClear_45fd80();
}

/* 0x45e140 */
uint32_t AM_FASTCALL Obj6a5050_CreateAndInit_45e140(uint32_t arg_1, uint32_t arg_2, void *arg_3)
{
    AM_TRACE(0x45e140);

    uint32_t v0 = Obj6a5944_GetStateIndex();
    uint32_t idx;
    if (v0 < 5 || (v0 > 6 && v0 != 0x10)) {
        uint32_t v1 = ((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
        idx = (uint32_t)(int16_t)v1;
    } else {
        idx = 4;
    }

    ((struct ObjUntyped *)((int32_t)((void **)a_4c8348)[idx]))->DriveManager_ChdirDotThenPath();

    void *mem = (void *)lib_malloc(0x338);
    uint32_t result = (uint32_t)mem;
    if (mem) {
        uint32_t *dst = (uint32_t *)mem;
        uint32_t i;
        for (i = 0; i < 0xce; i++) {
            dst[i] = 0;
        }

        dst[0] = arg_2;
        dst[1] = 0;
        dst[2] = 0;

        uint16_t *src = (uint16_t *)arg_3;
        ((uint16_t *)mem)[0x2fc / 2] = src[0];
        ((uint16_t *)mem)[0x2fe / 2] = src[1];
        ((uint16_t *)mem)[0x300 / 2] = src[2];
        ((uint16_t *)mem)[0x302 / 2] = src[3];

        dst[0x3c / 4] = 1;

        Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)mem, (void *)arg_1);

        uint32_t v2 = ((struct ObjUntyped *)(mem))->Obj_AnyOfBits0x10To0x100Set_45f750();
        if (v2 == 0) {
            ((struct ObjUntyped *)((uint32_t)mem))->Arr6a5058_AppendEntry();
        }
    }
    return result;
}

/* 0x45e200 */
uint32_t Obj6a5050::Obj45e200_ReleaseImagesAndFree(void)
{
    struct Obj6a5050 * object = this;
    AM_TRACE(0x45e200);

    if (((struct ObjUntyped *)(object))->Obj_AnyOfBits0x10To0x100Set_45f750() != 0) {
        object->x = 0;
        object->y = 0;
        return 0;
    }

    if (object == NULL) {
        return 0;
    }

    if ((object->flags & 0x800000u) != 0) {
        if (object->variant0_name != 0) {
            ((struct Image *)(&object->variant0_image))->Image_Release();
        }
        if (object->variant1_name != 0) {
            ((struct Image *)(&object->variant1_image))->Image_Release();
        }
        if (object->variant23_name != 0) {
            ((struct Image *)(&object->variant23_image))->Image_Release();
        }
        if (object->variant4_name != 0) {
            ((struct Image *)(&object->variant4_image))->Image_Release();
        }
    }

    ((struct Obj6a5050 *)((int32_t)(intptr_t)object))->Arr6a5058_RemoveItem();
    lib_free(object);
    return 0;
}

/* 0x45e2a0 */
uint32_t Obj6a5050::Obj45e2a0_ReleaseImagesAndFree(void)
{
    struct Obj6a5050 * object = this;
    AM_TRACE(0x45e2a0);

    if (object == NULL)
        return 0;

    if ((object->flags & 0x800000u) != 0) {
        if (object->variant0_name != 0)
            ((struct Image *)(&object->variant0_image))->Image_Release();
        if (object->variant1_name != 0)
            ((struct Image *)(&object->variant1_image))->Image_Release();
        if (object->variant23_name != 0)
            ((struct Image *)(&object->variant23_image))->Image_Release();
        if (object->variant4_name != 0)
            ((struct Image *)(&object->variant4_image))->Image_Release();
    }

    if (((struct ObjUntyped *)(object))->Obj_AnyOfBits0x10To0x100Set_45f750() == 0)
        ((struct Obj6a5050 *)(object))->Arr6a5058_RemoveItem();

    return lib_free(object);
}

/* 0x45e330 */
uint32_t Arr6a5058_ReleaseAll(void)
{
    AM_TRACE(0x45e330);
    while (1) {
        if (g_playerListCount == 0) {
            break;
        }
        struct Obj6a5050 *ecx = g_playerList;
        if (ecx != 0) {
            ((struct Obj6a5050 *)(ecx))->Obj45e200_ReleaseImagesAndFree();
        }
        if (g_playerListCount == 0) {
            break;
        }
    }
    return 0;
}

/* 0x45e360 */
uint32_t Clear_g_6a5470_g_6a5050_AndReturn0_45e360(void)
{
    AM_TRACE(0x45e360);
    g_activePlayerEntry = 0;
    g_6a5050 = 0;
    return 0;
}

/* 0x45e370 */
uint32_t AM_FASTCALL Obj6a5050_SetState(struct Obj6a5050 *obj, uint32_t state)
{
    AM_TRACE(0x45e370);
    if (state == obj->field_0x004 && Obj6a5944_GetStateIndex() != 3)
        return 0;
    if (state != obj->field_0x004)
        obj->previous_state = obj->field_0x004;

    if (state == 1) {
        struct Obj6a5050 * held;
        held = g_activePlayerEntry;
        if (held != NULL) {
            if (obj != held && obj != g_6a5050) {
                Obj6a5050_SetState(held, 0);
                g_activePlayerEntry = obj;
            }
        } else if (obj != g_6a5050) {
            g_activePlayerEntry = obj;
        }
        goto	store;
    }
    if (state != 2) {
        if (state == 0)
            obj->flags &= ~0x800u;
        if (obj == g_activePlayerEntry)
            g_activePlayerEntry = NULL;
        if (obj == g_6a5050)
            g_6a5050 = NULL;
        goto	store;
    }

    if (g_6a5050 == obj) {
        ((struct Obj6a5050 *)(NULL))->Obj6a5050_ValidateEnteredName();
        return 0;
    }
    obj->field_0x334 = g_6a5050;
    struct Obj6a5050 * prev;
    prev = g_6a5050;
    if (prev != NULL) {
        uint32_t flags;
        flags = prev->flags;
        if ((flags & 0x80000000u) == 0x80000000u) {
            if (((struct Obj6a5050 *)(obj))->Obj6a5050_ValidateEnteredName() != 0)
                return 0;
        } else if ((flags & 0x80000u) == 0x80000u) {
            memset(prev->field_0x044, 0, sizeof prev->field_0x044);
            ((struct ObjUntyped *)(g_6a5050))->Obj6a5050_EndTextEntry();
            goto	leave_prev;
        } else if ((flags & 0x8000u) == 0x8000u) {
            ((struct ObjUntyped *)(prev))->Obj6a5050_Clear_4608f0();
            goto	leave_prev;
        }
    }

    uint32_t flags;
    flags = obj->flags;
    if ((flags & 0x80000000u) == 0x80000000u) {
        int16_t rec;
        rec = (int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
        Obj6a5050_SetField10(obj, g_textLabelRecs[rec]->second_colour_index);
        ((struct ObjUntyped *)(obj->field_0x038))->g_6a6488_Set_46a7d0();
        int32_t row;
        row = obj->field_0x038;
        ((struct ObjUntyped *)(row))->g_6a6488_Set_46a7d0();
        strcpy(g_playerName, obj->field_0x044);
        strcpy(g_playerNames[row], g_playerName);
        UpdatePlayerStats(row, 1, 1);
        if (crt_strncmp(obj->field_0x044, s_4bd368, g_6a5038) == 0) {
            memset(obj->field_0x044, 0, sizeof obj->field_0x044);
            ((struct ObjUntyped *)(obj))->Obj6a5050_BeginNameEntry();
            state = 3;
        }
    } else if ((flags & 0x80000u) == 0x80000u) {
        memset(obj->field_0x044, 0, sizeof obj->field_0x044);
        ((struct ObjUntyped *)(obj))->Obj6a5050_BeginNameEntryAppendCursor();
        state = 3;
    } else if ((flags & 0x8000u) == 0x8000u) {
        if (Obj6a5944_GetStateIndex() == 0x14)
            ((struct ObjUntyped *)(obj))->Obj6a5050_EnterMode3IfIdle();
        else
            ((struct ObjUntyped *)(obj))->Obj6a5050_EnterMode2IfIdle();
        state = 3;
    }
    g_6a5050 = obj;
    ((struct Obj6a5050 *)(obj))->Obj6a5944List_SetStateZeroExcept_468360();
    ((struct Obj6a5050 *)(obj))->Obj6a5944List_SetStateZeroExcept_4683a0();
    if (g_activePlayerEntry != NULL) {
        if (g_activePlayerEntry != obj)
            Obj6a5050_SetState(g_activePlayerEntry, 0);
        g_activePlayerEntry = NULL;
    }
    Audio_StartOrCreateEntryById(0x419, 0x4001);

store:
    obj->field_0x004 = state;
    obj->needs_redraw = 1;
    Obj_DispatchEventToHandlerSlot(obj, state);
    return 0;

leave_prev:
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    ((struct Obj6a5050 *)(obj))->Obj6a5944List_SetStateZeroExcept_468360();
    ((struct Obj6a5050 *)(obj))->Obj6a5944List_SetStateZeroExcept_4683a0();
    return 0;
}

/* 0x45e640 */
uint32_t Obj6a5050::Obj_GetField4_45e640(void)
{
    struct Obj6a5050 * arg_1 = this;
    AM_TRACE(0x45e640);
    return arg_1->field_0x004;
}

/* 0x45e650 */
uint32_t AM_FASTCALL Flags_OrMaskOrClearIfZero(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45e650);
    if (arg_2 != 0) {
        *(uint32_t *)arg_1 = *(uint32_t *)arg_1 | arg_2;
        return 0;
    }
    *(uint32_t *)arg_1 = 0;
    return 0;
}

/* 0x45e670 */
uint32_t AM_FASTCALL Flags_ClearMaskBitsOrZero(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45e670);
    if (arg_2 != 0) {
        *(uint32_t *)arg_1 = *(uint32_t *)arg_1 & ~arg_2;
        return 0;
    }
    *(uint32_t *)arg_1 = 0;
    return 0;
}

/* 0x45e690 */
uint32_t ObjUntyped::fn_45e690(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x45e690);
    return *(uint32_t *)arg_1;
}

/* 0x45e6a0 */
uint32_t AM_FASTCALL Flags32_MatchesMask_45e6a0(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45e6a0);
    uint32_t result = 0;
    uint32_t * p = (uint32_t *)arg_1;
    if (arg_2 == 0) {
        if (*p == 0) {
            result = 1;
        }
    } else {
        if ((*p & arg_2) == arg_2) {
            result = 1;
        }
    }
    return result;
}

/* 0x45e6d0 */
uint32_t AM_FASTCALL Obj6a5050_SetField0x0C_45e6d0(struct Obj6a5050 *obj, uint32_t val)
{
    AM_TRACE(0x45e6d0);
    obj->field_0x00c = (int32_t)val;
    return 0;
}

/* 0x45e6e0 */
uint32_t ObjUntyped::fn_45e6e0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45e6e0);
    return ((struct NetConnection *)arg_1)->field_0x00c;
}

/* 0x45e6f0 */
uint32_t AM_FASTCALL SetText_45e6f0(void *arg_1, char *arg_2)
{
    AM_TRACE(0x45e6f0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)arg_1;
    int16_t extent[4];
    const struct Box16 *box;
    uint32_t flags;
    int16_t x;

    if (arg_2 != 0) {
        if (((struct ObjUntyped *)((uint32_t)(uintptr_t)arg_2))->IsResourceId() != 0) {
            obj->variant0_source = (int32_t)(uintptr_t)arg_2;
            if (imp_LoadStringA((HINSTANCE)(uintptr_t)g_moduleInstance,
                                (UINT)(uintptr_t)&obj->variant0_name,
                                (LPSTR)obj->field_0x044, 0x40) == 0) {
                return 1;
            }
        } else {
            int32_t len = (int32_t)strlen(arg_2);
            if (len > 0x40) {
                len = 0x40;
            }
            if (len != 0) {
                memcpy(obj->field_0x044, arg_2, strlen(arg_2) + 1);
            }
            obj->field_0x044[len] = 0;
        }
    } else {
        extent[0] = obj->variant0_4_offset.x;
        extent[1] = obj->variant0_4_offset.y;
        extent[2] = obj->variant0_4_width;
        extent[3] = obj->variant0_4_height;
        obj->field_0x044[0] = 0;
        if ((obj->flags & 0x800000) == 0x800000) {
            extent[0] = 0;
            extent[1] = 0;
            extent[2] = 0;
            extent[3] = 0;
        }
    }

    box = 0;
    if ((obj->flags & 0x800000) == 0x800000) {
        box = (const struct Box16 *)(uintptr_t)((struct Obj6a5050 *)(obj))->Obj6a5050_GetStateRectPtr();
    }

    if (obj->field_0x044[0] != 0) {
        extent[0] = 0;
        extent[1] = 0;
        extent[3] = 0;
        if (Gfx_MeasureText(obj->field_0x044, extent, obj->field_0x00c) != 0) {
            return 1;
        }
    }

    flags = obj->flags;
    if ((flags & 0x4000000) == 0x4000000) {
        if ((flags & 0x800000) == 0x800000) {
            x = (int16_t)(((box->width - extent[2]) >> 1) + obj->box_x +
                          obj->x + box->x);
        } else {
            obj->x = 0;
            x = (int16_t)(((obj->box_width - extent[2]) >> 1) + obj->box_x);
        }
    } else {
        if ((flags & 0x800000) == 0x800000) {
            x = (int16_t)(((box->width - extent[2]) >> 1) + obj->box_x +
                          obj->x + box->x);
        } else {
            x = (int16_t)(obj->box_x + obj->x);
        }
    }
    obj->left = x;
    obj->top = (int16_t)(obj->box_y + obj->y);
    if ((flags & 0x800000) == 0x800000) {
        obj->y = 0;
    }
    obj->field_0x308 = extent[2];
    obj->height = extent[3];
    obj->needs_redraw = 1;
    return 0;
}

/* 0x45e920 */
int32_t ObjUntyped::fn_45e920(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45e920);
    return arg_1 + 0x44;
}

/* 0x45e930 */
uint32_t AM_FASTCALL Obj6a5050_SetField10(struct Obj6a5050 *obj, int32_t value)
{
    AM_TRACE(0x45e930);
    obj->second_colour_index = value;
    return 0;
}

/* 0x45e940 */
uint32_t Obj6a5050::fn_45e940(void)
{
    struct Obj6a5050 * self_ = this;
    AM_TRACE(0x45e940);
    return (uint32_t)self_->second_colour_index;
}

/* 0x45e950 */
uint32_t AM_FASTCALL Slot6a5458_SetArray14Entry_45e950(struct Obj6a5050 *arg_1, int32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x45e950);
    arg_1->state_values[arg_2] = arg_3;
    return 0U;
}

/* 0x45e960 */
uint32_t AM_FASTCALL fn_45e960(struct NetConnection *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45e960);
    return (uint32_t)arg_1->field_0x014_by_index[arg_2];
}

/* 0x45e970 */
uint32_t AM_FASTCALL SetImageFromStringOrResource_45e970(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x45e970);
    return SetImageFromStringOrResource((struct Obj6a5050 *)((void *)arg_1), (char *)arg_3, (unsigned int)((void *)arg_2));
}

/* 0x45e980 */
int32_t AM_FASTCALL fn_45e980(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45e980);
    if (arg_2 > 4U) {
        return arg_1;
    }
    switch (arg_2) {
        case 0:
            return arg_1 + 0x1cc;
        case 1:
            return arg_1 + 0x214;
        case 2:
        case 3:
            return arg_1 + 0x25c;
        case 4:
            return arg_1 + 0x2a4;
        default:
            return arg_1;
    }
}

/* 0x45e9d0 */
uint32_t AM_FASTCALL Obj6a5050_SetFieldsFromRecord_45e9d0(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x45e9d0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)arg_1;
    uint16_t *src = (uint16_t *)arg_2;
    obj->x = src[0];
    obj->y = src[1];
    return 0;
}

/* 0x45e9f0 */
int32_t ObjUntyped::Obj6a5050_GetAddrOfField0x40_45e9f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45e9f0);
    return arg_1 + 0x40;
}

/* 0x45ea00 */
uint32_t AM_FASTCALL Obj6a5944Entry_StoreRectInSlot(struct Obj6a5050 *obj, uint32_t kind, struct Box16 *src)
{
    AM_TRACE(0x45ea00);
    struct Box16 *dst;

    switch (kind) {
    case 0:
    case 4:
        dst = &obj->variant0_4_offset;
        break;
    case 1:
        dst = &obj->variant1_offset;
        break;
    case 2:
    case 3:
        dst = &obj->variant23_offset;
        break;
    default:
        dst = src;
        break;
    }

    dst->x = src->x;
    dst->y = src->y;
    dst->width = src->width;
    dst->height = src->height;
    return 0;
}

/* 0x45ea70 */
int32_t Obj6a5050::Obj6a5050_GetStateRectPtr(void)
{
    struct Obj6a5050 * self_ = this;
    AM_TRACE(0x45ea70);
    uint32_t v0 = self_->field_0x004;
    if (v0 > 4) {
        return (int32_t)self_;
    }
    switch (v0) {
    case 0:
        return (int32_t)&self_->variant0_4_offset;
    case 1:
        return (int32_t)&self_->variant1_offset;
    case 2:
    case 3:
        return (int32_t)&self_->variant23_offset;
    case 4:
        return (int32_t)&self_->variant0_4_offset;
    }
    return (int32_t)self_;
}

/* 0x45eac0 */
uint32_t AM_FASTCALL Obj6a5050_SetField038_45eac0(struct Obj6a5050 *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45eac0);
    arg_1->field_0x038 = (int32_t)arg_2;
    return 0;
}

/* 0x45ead0 */
uint32_t Obj6a5050::fn_45ead0(void)
{
    struct Obj6a5050 * arg_1 = this;
    AM_TRACE(0x45ead0);
    return (uint32_t)arg_1->field_0x038;
}

/* 0x45eae0 */
uint32_t AM_FASTCALL Obj_SetField28To34ByIndex_45eae0(void *a1, uint32_t a2, uint32_t a3)
{
    AM_TRACE(0x45eae0);

    if (a2 > 3) {
        return 0;
    }

    switch (a2) {
    case 0:
        ((struct NetConnection *)a1)->field_0x028 = a3;
        break;
    case 1:
        ((struct NetConnection *)a1)->field_0x02c = a3;
        break;
    case 2:
        ((struct NetConnection *)a1)->field_0x030 = a3;
        break;
    case 3:
        ((struct NetConnection *)a1)->field_0x034 = a3;
        break;
    }

    return 0;
}

/* 0x45eb30 */
uint32_t AM_FASTCALL Obj_DispatchEventToHandlerSlot(struct Obj6a5050 *self, uint32_t event)
{
  AM_TRACE(0x45eb30);
  if (event > 4) {
    return 0;
  }
  switch (event) {
  case 0:
    self->flags &= ~0x800u;
    if (self->handler_event0 != 0) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))(uintptr_t)self->handler_event0)(self, 0);
    }
    return 0;
  case 1:
    if (self->handler_event1 != 0) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))(uintptr_t)self->handler_event1)(self, 1);
    }
    return 0;
  case 2:
    if (self->handler_event2 != 0 && (self->flags & 0x800) != 0x800) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))self->handler_event2)(self, 0);
    }
    return 0;
  case 3:
    self->flags &= ~0x800u;
    if (self->handler_event3 != 0) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))(uintptr_t)self->handler_event3)(self, 3);
    }
    return 0;
  case 4:
    self->flags &= ~0x800u;
    return 0;
  default:
    return 0;
  }
}

enum { FLAG_BIT22 = 1 << 22 };

/* 0x45eba0 */
uint32_t AM_FASTCALL SetImageFromStringOrResource(struct Obj6a5050 *obj, char *name, uint32_t index)
{
    AM_TRACE(0x45eba0);

    const char **id = NULL;
    int32_t *id_slot_0 = NULL;
    struct Image *image;
    struct Box16 *bounds;
    char *buffer;
    uint32_t flags;
    int32_t length;

    switch (index) {
    case 0:
        id_slot_0 = &obj->variant0_source;
        image = &obj->variant0_image;
        bounds = &obj->variant0_4_offset;
        buffer = (char *)&obj->variant0_name;
        break;
    case 1:
        id = &obj->variant1_source;
        image = &obj->variant1_image;
        bounds = &obj->variant1_offset;
        buffer = (char *)&obj->variant1_name;
        break;
    case 2:
    case 3:
        id = &obj->variant23_source;
        image = &obj->variant23_image;
        bounds = &obj->variant23_offset;
        buffer = (char *)&obj->variant23_name;
        break;
    case 4:
        id = &obj->image;
        image = &obj->variant4_image;
        bounds = &obj->variant0_4_offset;
        buffer = (char *)&obj->variant4_name;
        break;
    default:
        id = NULL;
        image = (struct Image *)index;
        bounds = NULL;
        buffer = (char *)index;
        break;
    }

    if (buffer != NULL && buffer[0] != 0) {
        ((struct Image *)(image))->Image_Release();
        buffer[0] = 0;
    }

    if (name != NULL) {
        length = (int32_t)strlen(name);
        if (length > 0x40)
            length = 0x40;
        if (length != 0)
            strcpy(buffer, name);
        buffer[length] = 0;
        flags = ((obj->flags & FLAG_BIT22) != FLAG_BIT22) + 0x40;
        if (((struct ObjUntyped *)((uint32_t)name))->IsResourceId() != 0) {
            buffer[length] = 0;
            if (id_slot_0 != NULL)
                *id_slot_0 = (int32_t)(uintptr_t)name;
            else
                *id = name;
            if (Image_Load(image, (const char *)((uint32_t)name), flags) == 0)
                return 1;
            if (Image_GetBounds(image, bounds) != 0)
                return 1;
        } else {
            if (id_slot_0 != NULL)
                *id_slot_0 = 0;
            else
                *id = NULL;
            if (buffer[0] != 0) {
                if (Image_Load(image, (const char *)((uint32_t)buffer), flags) == 0)
                    return 1;
                if (Image_GetBounds(image, bounds) != 0)
                    return 1;
            }
        }
    }

    obj->needs_redraw = 1;
    return 0;
}

/* 0x45ed90 */
uint32_t AM_FASTCALL Obj_IsPointInsideBounds_45ed90(struct Obj6a5050 *obj, const struct tagPOINTS *point)
{
    AM_TRACE(0x45ed90);
    uint32_t state = ((struct Obj6a5050 *)((int32_t)obj))->Obj_GetField4_45e640();
    uint32_t flags = obj->flags;
    const volatile struct Box16 *bounds = NULL;
    struct Box16 translated;

    if (flags & 0x00800000) {
        switch (state) {
        case 0:
        case 4:
            bounds = &obj->variant0_4_offset;
            break;
        case 1:
            bounds = &obj->variant1_offset;
            break;
        case 2:
        case 3:
            bounds = &obj->variant23_offset;
            break;
        }

        translated.x = (int16_t)(obj->x + obj->box_x + bounds->x);
        translated.y = (int16_t)(obj->y + obj->box_y + bounds->y);
        translated.width = bounds->width;
        translated.height = bounds->height;
        bounds = &translated;
    }

    if (flags & 0x08000000) {
        if (flags & 0x00800000) {
            if (obj->left < translated.x)
                translated.x = obj->left;
            if (obj->top < translated.y)
                translated.y = obj->top;
            if (obj->field_0x308 > translated.width)
                translated.width = obj->field_0x308;
            if (obj->height > translated.height)
                translated.height = obj->height;
        } else {
            bounds = &obj->bounds_0x304;
        }
    } else if (flags & (0x80000000u | 0x00080000)) {
        bounds = &obj->bounds_0x304;
    } else if (flags & 0x00008000) {
        bounds = &obj->bounds_0x2fc;
    }

    int16_t left = bounds->x;
    int16_t top = bounds->y;
    int16_t right = (int16_t)(left + bounds->width);
    int16_t bottom = (int16_t)(top + bounds->height);
    int16_t x = point->x;
    int16_t y = point->y;

    return x >= left && x < right && y >= top && y < bottom;
}

/* 0x45ef20 */
uint32_t AM_FASTCALL Obj_IsPointOutsideBounds_45ef20(struct Obj6a5050 *obj, const void *point)
{
    AM_TRACE(0x45ef20);

    uint32_t state;
    const int16_t *ptr;
    int16_t r_left, r_top, r_right, r_bottom;
    int16_t test_left, test_top;
    uint32_t inside;

    state = ((struct Obj6a5050 *)(obj))->Obj_GetField4_45e640();

    if ((int32_t)state > 4) {
        ptr = (const int16_t *)point;
    } else {
        switch (state) {
        case 0:
        case 4:
            ptr = (const short *)(&obj->variant0_4_offset);
            break;
        case 1:
            ptr = (const short *)(&obj->variant1_offset);
            break;
        case 2:
        case 3:
            ptr = (const short *)(&obj->variant23_offset);
            break;
        default:
            ptr = (const int16_t *)point;
            break;
        }
    }

    uint32_t flags = obj->flags;

    if ((flags & 0x8000000u) == 0x8000000u) {
        ptr = (const short *)(&obj->bounds_0x304);
    }
    if ((flags & 0x80000000u) == 0x80000000u) {
        ptr = (const short *)(&obj->bounds_0x304);
    } else if ((flags & 0x80000u) == 0x80000u) {
        ptr = (const short *)(&obj->bounds_0x304);
    } else if ((flags & 0x8000u) == 0x8000u) {
        ptr = (const short *)(&obj->bounds_0x2fc);
    }

    r_left = ptr[0];
    r_top = ptr[1];
    r_right = ptr[2];
    r_bottom = ptr[3];

    test_left = ((const int16_t *)point)[0];
    test_top = ((const int16_t *)point)[1];

    r_left -= 8;
    r_top -= 8;
    r_right += r_left;
    r_bottom += r_top;

    inside = 1;
    if ((int16_t)test_left < (int16_t)r_left) {
        inside = 0;
    } else if ((int16_t)test_left >= (int16_t)r_right) {
        inside = 0;
    } else if ((int16_t)test_top < (int16_t)r_top) {
        inside = 0;
    } else if ((int16_t)test_top >= (int16_t)r_bottom) {
        inside = 0;
    }

    return !inside;
}

/* 0x45f020 */
void Obj6a5050::Obj6a5944Entry_DrawIfDirty_45f020(void)
{
    struct Obj6a5050 * obj = this;
    AM_TRACE(0x45f020);
    struct Rec4c8290 *rec;
    const uint32_t *table = (const uint32_t *)a_4cf8e0;
    RECT rc;

    if (obj->needs_redraw == 0 || (obj->flags & 1) == 1)
        return;

    rec = g_textLabelRecs[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];

    if ((obj->flags & 0x800000) == 0x800000) {
        struct Image *image;
        const struct Box16 *offset;

        switch (obj->field_0x004) {
        case 0:
            image = &obj->variant0_image;
            offset = &obj->variant0_4_offset;
            break;
        case 1:
            image = &obj->variant1_image;
            offset = &obj->variant1_offset;
            break;
        case 2:
        case 3:
            image = &obj->variant23_image;
            offset = &obj->variant23_offset;
            break;
        case 4:
            image = &obj->variant4_image;
            offset = &obj->variant0_4_offset;
            break;
        default:
            image = (struct Image *)rec;
            offset = (const struct Box16 *)rec;
            break;
        }
        rc.left = obj->x + obj->box_x + offset->x;
        rc.top = offset->y + obj->y + obj->box_y;
        rc.right = image->source_rect.right + rc.left;
        rc.bottom = image->source_rect.bottom + rc.top;
        ((struct ObjUntyped *)((uint32_t)&rc))->Gfx_BltSavedRectIfOverlapping();
        if (image != 0)
            Obj413050_BltToPrimary(image, rc.left, rc.top);
    }

    if ((obj->flags & 0x8000000) == 0x8000000) {
        uint32_t first, second;

        if (obj->field_0x044[0] == 0) {
            obj->needs_redraw = 0;
            return;
        }
        rc.left = obj->left;
        rc.top = obj->top;
        rc.right = obj->field_0x308 + obj->left;
        rc.bottom = obj->height + obj->top;
        ((struct ObjUntyped *)((uint32_t)&rc))->Gfx_BltSavedRectIfOverlapping();
        first = table[obj->state_values[obj->field_0x004]];
        second = table[obj->second_colour_index];
        ((struct ObjUntyped *)(1))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();
        if ((obj->flags & 2) == 2) {
            first = table[rec->state4_colour_index];
            second = 0;
        } else if (obj->field_0x004 != 1) {
            second = 0;
        }
        SetTextColours_413e00(first, second);
        Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + rc.left,
                     g_4e2dd8_rect->top + rc.top, obj->field_0x044, obj->field_0x00c, 0);
    } else if ((obj->flags & 0x80000000) == 0x80000000) {
        Gfx_DrawFilledRectWithText(obj, obj->flags & 0x8000000);
    } else if ((obj->flags & 0x80000) == 0x80000) {
        Gfx_DrawFilledRectWithText(obj, obj->flags & 0x80000);
    } else if ((obj->flags & 0x8000) == 0x8000) {
        ((struct Obj6a5050 *)((int32_t)obj))->Obj6a5944Entry_DrawRectColoursAndText();
    }
    obj->needs_redraw = 0;
}

/* 0x45f280 */
void AM_FASTCALL Gfx_DrawFilledRectWithText(struct Obj6a5050 *obj, uint32_t edx)
{
    AM_TRACE(0x45f280);
    struct Rec4c8290 *rec;
    const uint32_t *table = (const uint32_t *)a_4cf8e0;
    uint32_t back, first;
    int32_t width, indent;
    RECT rc;

    (void)edx;
    rec = g_textLabelRecs[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];
    back = table[obj->second_colour_index];
    first = table[obj->state_values[obj->field_0x004]];

    if ((obj->flags & 0x80000) != 0x80000) {
        rc.left = obj->box_x + 22;
        rc.top = obj->top - 2;
        rc.right = obj->box_width + rc.left - 44;
        rc.bottom = rc.top + obj->height + 2;
        ((struct ObjUntyped *)((uint32_t)&rc))->Gfx_BltSavedRectIfOverlapping();
        if (obj->field_0x328 != 0 || (obj->flags & 0x40000000) == 0x40000000)
            DDraw_BltColorFill(&rc, back);
    } else {
        rc.left = obj->box_x;
        rc.top = obj->top - 2;
        rc.right = obj->box_width + rc.left;
        rc.bottom = rc.top + obj->height + 2;
        ((struct ObjUntyped *)((uint32_t)&rc))->Gfx_BltSavedRectIfOverlapping();
        DDraw_BltColorFill(&rc, back);
    }

    width = obj->field_0x308;
    if (obj->field_0x044[0] != 0) {
        if ((obj->flags & 0x4000000) == 0x4000000) {
            int16_t ext[4];

            ext[0] = 0;
            ext[1] = 0;
            if (Gfx_MeasureText(obj->field_0x044, ext, obj->field_0x00c) != 0)
                return;
            width = obj->field_0x308;
            indent = (width - ext[2]) >> 1;
        } else {
            indent = 0;
        }
    } else if ((obj->flags & 0x4000000) == 0x4000000) {
        indent = width >> 1;
    } else {
        indent = 0;
    }

    rc.left = obj->left + indent;
    rc.top = obj->top;
    rc.right = rc.left + width;
    rc.bottom = obj->top + obj->height;
    ((struct ObjUntyped *)(0))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();

    if ((obj->flags & 2) == 2) {
        first = table[rec->state4_colour_index];
        ((struct ObjUntyped *)(1))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();
        back = 0;
    } else if (obj->field_0x004 != 2 && obj->field_0x004 != 3) {
        ((struct ObjUntyped *)(1))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();
        back = 0;
    }
    SetTextColours_413e00(first, back);

    if (obj->field_0x044[0] != 0)
        Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + rc.left,
                     g_4e2dd8_rect->top + rc.top, obj->field_0x044, obj->field_0x00c, 0);
}

/* 0x45f480 */
uint32_t Obj6a5050::Obj6a5944Entry_DrawRectColoursAndText(void)
{
    struct Obj6a5050 * object = this;
    AM_TRACE(0x45f480);
    uint32_t *value_table = (uint32_t *)a_4cf8e0;
    int32_t record_index = (int16_t)(uint16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    uint32_t value_a = value_table[object->second_colour_index];
    uint32_t value_b = value_table[object->state_values[object->field_0x004]];
    struct Rec4c8290 *record = g_textLabelRecs[record_index];
    int32_t rectangle[4];

    rectangle[0] = object->left;
    rectangle[1] = object->top;
    rectangle[2] = object->field_0x308 + object->left;
    rectangle[3] = object->height + object->top;
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)&rectangle[0]))->Gfx_BltSavedRectIfOverlapping();

    ((struct ObjUntyped *)(object->second_colour_index ? 0 : 1))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();

    if ((object->flags & 2) == 2) {
        value_b = value_table[record->state4_colour_index];
        value_a = 0;
    } else if (object->field_0x004 != 1) {
        value_a = 0;
    }
    SetTextColours_413e00(value_b, value_a);

    if (object->field_0x044[0] != 0) {
        Gfx_DrawText(g_primarySurface,
                     (uint32_t)(g_4e2dd8_rect->left + rectangle[0]),
                     (int32_t)(g_4e2ddc + rectangle[1]),
                     object->field_0x044,
                     object->field_0x00c,
                     NULL);
    }
    return 0;
}

/* 0x45f570 */
uint32_t Arr6a5058_DispatchEventToAll(void)
{
    AM_TRACE(0x45f570);
    int32_t count = g_playerListCount;
    int32_t i = 0;

    if (count <= 0) {
        return 0;
    }

    struct Obj6a5050 **ptr = a_6a5058;

    do {
        struct Obj6a5050 *obj = *ptr;
        if (obj != NULL) {
            ((struct Obj6a5050 *)(obj))->Obj_GetField4_45e640();
            Obj_DispatchEventToHandlerSlot(obj, 0);
        }
        i++;
        ptr++;
    } while (i < count);

    return 0;
}

/* 0x45f5b0 */
uint32_t ObjUntyped::Obj_DispatchEventReturnsOne_45f5b0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45f5b0);
    uint32_t v0 = ((struct Obj6a5050 *)(arg_1))->Obj_GetField4_45e640();
    uint32_t v1 = Obj_DispatchEventToHandlerSlot((struct Obj6a5050 *)arg_1, v0);
    if (v1 == 1) {
        return v0;
    }
    return 0;
}

/* 0x45f5d0 */
uint32_t ObjUntyped::fn_45f5d0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45f5d0);
    return ((struct Obj6a5050 *)arg_1)->needs_redraw;
}

/* 0x45f5e0 */
struct Obj6a5050 * ObjUntyped::Arr6a5058_FindFirstAcceptedBy45ed90(void)
{
    const struct tagPOINTS * point = (const struct tagPOINTS *)this;
    AM_TRACE(0x45f5e0);
    int32_t found = 0;
    int32_t i = 0;

    while (i < g_playerListCount) {
        struct Obj6a5050 *obj = a_6a5058[i];
        uint32_t flags = obj->flags;

        if (flags != 0 && (flags & 0xf) == 0 && Obj_IsPointInsideBounds_45ed90(obj, point) != 0) {
            found = 1;
            break;
        }
        i++;
    }

    if (found) {
        return a_6a5058[i];
    }
    return NULL;
}

/* 0x45f650 */
uint32_t Arr6a5058_SetAllStateZero(void)
{
    AM_TRACE(0x45f650);
    int32_t count = g_playerListCount;
    if (count <= 0) {
        return 0;
    }
    struct Obj6a5050 **ptr = (struct Obj6a5050 ** )(g_playerList);
    int32_t i = 0;
    do {
        Obj6a5050_SetState(*ptr, 0);
        ptr++;
        i++;
    } while (i < count);
    return 0;
}

/* 0x45f680 */
uint32_t ObjUntyped::Obj6a5050_SetState0_45f680(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x45f680);
    return Obj6a5050_SetState((struct Obj6a5050 *)(arg_1), 0);
}

/* 0x45f690 */
uint32_t ObjUntyped::Obj6a5470_ResetIfPointOutside_45f690(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45f690);
    struct Obj6a5050 *obj = g_activePlayerEntry;
    if (obj != 0) {
        if (obj != g_6a5050) {
            uint32_t var_ret = Obj_IsPointOutsideBounds_45ef20(obj, (void *)arg_1);
            if (var_ret != 0) {
                Obj6a5050_SetState(obj, 0);
                return 0;
            }
        }
    }
    return 0;
}

/* 0x45f6c0 */
uint32_t ObjUntyped::Arr6a5058_AppendEntry(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45f6c0);
    uint32_t *idx_ptr = (uint32_t *)a_6a5058;
    uint32_t *base_ptr = (uint32_t *)a_6a5058;
    uint32_t idx = g_playerListCount;
    base_ptr[idx] = arg_1;
    g_playerListCount = idx + 1;
    return 0;
}

/* 0x45f6e0 */
uint32_t Obj6a5050::Arr6a5058_RemoveItem(void)
{
    struct Obj6a5050 * object = this;
    AM_TRACE(0x45f6e0);

    int32_t count = g_playerListCount;
    int32_t index = 0;
    struct Obj6a5050 **table = a_6a5058;

    while (index < count && table[index] != object) {
        ++index;
    }

    if (index < count) {
        --count;
        table[index] = NULL;
        for (; index < count; ++index) {
            table[index] = table[index + 1];
        }
        g_playerListCount = count;
        table[count] = NULL;
    }

    return (uint32_t)(uintptr_t)&table[index];
}

/* 0x45f750 */
uint32_t ObjUntyped::Obj_AnyOfBits0x10To0x100Set_45f750(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x45f750);
    uint32_t result = 0;
    uint32_t val = *(uint32_t *)arg_1;
    uint8_t byte_val = (uint8_t)val;

    if (((((byte_val & 0x10) == 0x10) || (byte_val & 0x20) == 0x20) ||
         (byte_val & 0x40) == 0x40) ||
        (((byte_val & 0x80) == 0x80) || ((val & 0x100) == 0x100))) {
        result = 1;
    }

    return result;
}

/* 0x45f7a0 */
uint32_t ObjUntyped::Flags_GetFirstBitIndex_45f7a0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45f7a0);
    uint32_t result = 0xffffffff;
    if ((arg_1 & 0x10) == 0x10) {
        return 0;
    }
    if ((arg_1 & 0x20) == 0x20) {
        return 1;
    }
    if ((arg_1 & 0x40) == 0x40) {
        return 2;
    }
    if ((arg_1 & 0x80) == 0x80) {
        return 3;
    }
    if ((arg_1 & 0x100) == 0x100) {
        result = 4;
    }
    return result;
}

/* 0x45f800 */
uint32_t AM_FASTCALL Obj6a5050_GetOrCreate_45f800(struct Dashboard *a1, void *a2)
{
  AM_TRACE(0x45f800);
  if (((struct ObjUntyped *)(a1))->Obj_AnyOfBits0x10To0x100Set_45f750() != 0) {
    uint32_t idx = ((struct ObjUntyped *)(a1->entries[0]))->Flags_GetFirstBitIndex_45f7a0();
    return ((uint32_t *)a_6a5458)[idx];
  }
  struct Obj6a5050 *esi = (struct Obj6a5050 *)(uintptr_t)Obj6a5050_CreateAndInit_45e140(
      (uint32_t)(uintptr_t)&a1->entries[8], (uint32_t)(uintptr_t)a1->entries[0], a2);
  if (esi == NULL)
    return 0;
  if ((esi->flags & 0x800000) == 0x800000)
    Obj6a5050_SetImageSlotsFromStringFields((uint32_t)(uintptr_t)esi, (int32_t)(uintptr_t)a1);
  if ((esi->flags & 0x8000000) == 0x8000000)
    Obj6a5050_SetArrayRectText_45f9a0((struct Obj6a5050 *)((uint32_t)(uintptr_t)esi), (struct Obj6a5050 *)((int32_t)(uintptr_t)a1));
  uint32_t bits = esi->flags;
  if ((bits & 0x80000000) == 0x80000000 || (bits & 0x80000) == 0x80000 || (bits & 0x8000) == 0x8000)
    Obj6a5050_SetTextRect_45fac0(esi, (struct Rec4c8c20 *)((int32_t)(uintptr_t)a1));
  Obj6a5050_SetField038_45eac0((struct Obj6a5050 *)((int32_t)(uintptr_t)esi), (uint32_t)(uintptr_t)a1->regions);
  Obj_SetField28To34ByIndex_45eae0((void *)((int32_t)(uintptr_t)esi), 2, (uint32_t)a1->region_count);
  return (uint32_t)(uintptr_t)esi;
}

/* 0x45f8d0 */
uint32_t AM_FASTCALL Slot6a5458_CreateAndInit(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x45f8d0);

    struct Obj6a5050 *obj = (struct Obj6a5050 *)arg_1;
    uint32_t result = Obj6a5050_CreateAndInit_45e140((uint32_t)&obj->state_values[3], obj->flags, a_4cf938);
    ((uint32_t *)a_6a5458)[arg_2] = result;

    struct Rec4c8290 *rec = g_textLabelRecs[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];

    Obj6a5050_SetField0x0C_45e6d0((struct Obj6a5050 *)((int32_t)result), obj->field_0x004);
    Obj6a5050_SetField10((struct Obj6a5050 *)result, obj->previous_state);

    Slot6a5458_SetArray14Entry_45e950((struct Obj6a5050 *)result, 0, rec->state0_colour_index);
    Slot6a5458_SetArray14Entry_45e950((struct Obj6a5050 *)result, 1, rec->state1_colour_index);
    Slot6a5458_SetArray14Entry_45e950((struct Obj6a5050 *)result, 2, rec->state23_colour_index);
    Slot6a5458_SetArray14Entry_45e950((struct Obj6a5050 *)result, 3, rec->state23_colour_index);
    Slot6a5458_SetArray14Entry_45e950((struct Obj6a5050 *)result, 4, rec->state4_colour_index);

    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)result), 0, &obj->rect);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)result), 1, &obj->rect);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)result), 2, &obj->rect);

    return SetText_45e6f0((void *)(uintptr_t)result, (char *)(uintptr_t)obj->handler_event0);
}

/* 0x45f9a0 */
uint32_t AM_FASTCALL Obj6a5050_SetArrayRectText_45f9a0(struct Obj6a5050 *arg_1, struct Obj6a5050 *arg_2)
{
    AM_TRACE(0x45f9a0);
    uint32_t eax = Obj6a5944_GetStateIndex();
    if (eax == 5 || eax == 6) {
        eax = 4;
    } else {
        eax = (uint32_t)(int32_t)(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    }

    struct Rec4c8290 *rec = g_textLabelRecs[eax];

    Obj6a5050_SetField0x0C_45e6d0((struct Obj6a5050 *)((int32_t)(uintptr_t)arg_1), arg_2->field_0x004);
    Obj6a5050_SetField10(arg_1, (int32_t)arg_2->previous_state);

    Slot6a5458_SetArray14Entry_45e950(arg_1, 0, (uint32_t)rec->state0_colour_index);
    Slot6a5458_SetArray14Entry_45e950(arg_1, 1, (uint32_t)rec->state1_colour_index);
    Slot6a5458_SetArray14Entry_45e950(arg_1, 2, (uint32_t)rec->state23_colour_index);
    Slot6a5458_SetArray14Entry_45e950(arg_1, 3, (uint32_t)rec->state23_colour_index);
    Slot6a5458_SetArray14Entry_45e950(arg_1, 4, (uint32_t)rec->state4_colour_index);

    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)(uintptr_t)arg_1), 0, &arg_2->rect);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)(uintptr_t)arg_1), 1, &arg_2->rect);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)(uintptr_t)arg_1), 2, &arg_2->rect);

    return SetText_45e6f0((void *)(uintptr_t)arg_1, (char *)(uintptr_t)arg_2->handler_event0);
}

/* 0x45fa70 */
uint32_t AM_FASTCALL Obj6a5050_SetImageSlotsFromStringFields(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45fa70);
    SetImageFromStringOrResource_45e970(arg_1, 0, arg_2 + 0x2c);
    SetImageFromStringOrResource_45e970(arg_1, 1, arg_2 + 0x6d);
    SetImageFromStringOrResource_45e970(arg_1, 2, arg_2 + 0xae);
    return SetImageFromStringOrResource_45e970(arg_1, 4, arg_2 + 0xef);
}

/* 0x45fac0 */
uint32_t AM_FASTCALL Obj6a5050_SetTextRect_45fac0(struct Obj6a5050 *object, struct Rec4c8c20 *record)
{
    AM_TRACE(0x45fac0);

    struct Rec4c8290 *rec = g_textLabelRecs[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];

    Obj6a5050_SetField0x0C_45e6d0((struct Obj6a5050 *)((int32_t)object), record->field_0x004);
    Obj6a5050_SetField10(object, record->field_0x008);
    Slot6a5458_SetArray14Entry_45e950(object, 0, rec->state0_colour_index);
    Slot6a5458_SetArray14Entry_45e950(object, 1, rec->state1_colour_index);
    Slot6a5458_SetArray14Entry_45e950(object, 2, rec->state23_colour_index);
    Slot6a5458_SetArray14Entry_45e950(object, 3, rec->state23_colour_index);
    Slot6a5458_SetArray14Entry_45e950(object, 4, rec->state4_colour_index);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)object), 0, &record->text_rect);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)object), 1, &record->text_rect);
    Obj6a5944Entry_StoreRectInSlot((struct Obj6a5050 *)((int32_t)object), 2, &record->text_rect);
    object->max_text_length = record->field_0x024;
    SetText_45e6f0(object, record->text);

    if ((object->flags & 0x80000) == 0x80000) {
        if (object->max_text_length == 0 || object->max_text_length > 0x80) {
            object->max_text_length = 0x50;
        }
    } else {
        if (object->max_text_length == 0 || object->max_text_length > 0x11) {
            object->max_text_length = 0x11;
        }
    }

    int32_t length = object->max_text_length;
    int16_t text_bounds[4];
    char text[0x84];

    memset(text, 'W', (uint32_t)(length - 1));
    text[length] = 0;
    text_bounds[0] = 0;
    text_bounds[1] = 0;

    int32_t result = Gfx_MeasureText(text, text_bounds, object->field_0x00c);
    if (result != 0) {
        return (uint32_t)result;
    }

    if ((object->flags & 0x4000000) != 0x4000000) {
        int32_t middle = ((object->box_width - object->x) >> 1) + object->x;
        object->left = (int16_t)(middle + object->box_x - (text_bounds[2] >> 1));
    } else {
        object->left = (int16_t)(object->box_x + object->x);
    }
    object->top = (int16_t)(object->y + object->box_y);
    object->field_0x308 = text_bounds[2];
    object->height = text_bounds[3];
    object->handler_event3 = record->field_0x138;

    return (uint16_t)object->top;
}

/* 0x45fc90 */
uint32_t ObjUntyped::Obj6a5050_GetField328_45fc90(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45fc90);
    return ((struct Obj6a5050 *)arg_1)->field_0x328;
}

/* 0x45fca0 */
uint32_t AM_FASTCALL Obj6a5050_TranslatePositionFields(struct Obj6a5050 *obj, const struct Box16 *delta)
{
    AM_TRACE(0x45fca0);
    if ((obj->flags & 0x400) == 0x400) {
        if ((obj->flags & 0x8000) == 0) {
            obj->x = (int16_t)(obj->x + delta->x);
            obj->y = (int16_t)(obj->y + delta->y);
        } else {
            obj->box_x = (int16_t)(obj->box_x + delta->x);
            obj->box_y = (int16_t)(obj->box_y + delta->y);
        }
        obj->left = (int16_t)(obj->left + delta->x);
        obj->top = (int16_t)(obj->top + delta->y);
        obj->variant0_4_offset.x = (int16_t)(obj->variant0_4_offset.x + delta->x);
        obj->variant0_4_offset.y = (int16_t)(obj->variant0_4_offset.y + delta->y);
        obj->variant1_offset.x = (int16_t)(obj->variant1_offset.x + delta->x);
        obj->variant1_offset.y = (int16_t)(obj->variant1_offset.y + delta->y);
        obj->variant23_offset.x = (int16_t)(obj->variant23_offset.x + delta->x);
        obj->variant23_offset.y = (int16_t)(obj->variant23_offset.y + delta->y);
    }
    return 0;
}

/* 0x45fd40 */
uint32_t Forward_Slot6a5458_CreateAndInit_WithEdx0_WithG_4c8c20_45fd40(void)
{
    AM_TRACE(0x45fd40);
    return Slot6a5458_CreateAndInit((int32_t)a_4c8c20, 0);
}

/* 0x45fd50 */
uint32_t Forward_Slot6a5458_CreateAndInit_WithEdx1_WithG_4c8d60_45fd50(void)
{
    AM_TRACE(0x45fd50);
    return Slot6a5458_CreateAndInit((int)(a_4c8d60), 1);
}

/* 0x45fd60 */
uint32_t Slot6a5458_CreateAndInit4c8ea0Idx2_45fd60(void)
{
    AM_TRACE(0x45fd60);
    return Slot6a5458_CreateAndInit((int)(a_4c8ea0), 2);
}

/* 0x45fd70 */
uint32_t InitSlot4_45fd70(void)
{
    AM_TRACE(0x45fd70);
    return Slot6a5458_CreateAndInit((int)(a_4c8fe0), 4);
}
