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
#include "event_control.h"

#include "hybrid/105_script.h"

/* 0x451aa0 */
int32_t ObjUntyped::Table699bf8_AppendEntry(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x451aa0);
    int32_t eax = g_namedItemCount;
    if (eax == 0x100) {
        eax = -1;
        return eax;
    }
    ((void **)a_699bf8)[eax] = (void *)arg_1;
    int32_t edx = eax;
    edx <<= 5;
    ((uint8_t *)a_69bbc0)[edx] = 0;
    ((struct Obj4490d0 *)arg_1)->field_0x058 = eax + 1;
    eax = g_namedItemCount;
    eax++;
    g_namedItemCount = eax;
    return eax;
}

/* 0x451ae0 */
int32_t MapObject::Script_ProcessItemScript(void)
{
    struct MapObject * record = this;
    AM_TRACE(0x451ae0);
    struct ScriptToken tokens[16];
    struct ScriptToken *names = (struct ScriptToken *)a_69bbc0;
    int32_t count;
    int32_t i;

    if (record->string == NULL)
        return 0;
    count = Script_Tokenize(record->string, tokens, 16);
    if (count < 0) {
        ShowError(s_4c470c);
        return -1;
    }
    if (count == 0)
        return 0;
    if (count > 2) {
        ShowError(s_4c46e4);
        return -1;
    }
    if (((struct ObjUntyped *)(tokens[0].text))->Script_ClassifyToken() != 3) {
        ShowError(s_4c46a4, tokens[0].text);
        return -1;
    }
    if (count == 2 && ((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() != 1) {
        ShowError(s_4c4680, record->string);
        return -1;
    }
    for (i = 0; i < (int32_t)g_namedItemCount; i++) {
        if (strcmp(tokens[0].text, names[i].text) == 0) {
            ShowError(s_4c461c, tokens[0].text);
            return -1;
        }
    }
    if (g_namedItemCount == 0x100) {
        ShowError(s_4c4654, g_namedItemCount);
        return -1;
    }
    lib_sprintf(names[g_namedItemCount].text, s_4b2840, tokens[0].text);
    ((struct MapObject **)a_699bf8)[g_namedItemCount] = record;
    record->item_number = g_namedItemCount + 1;
    g_namedItemCount++;
    return g_namedItemCount;
}

/* 0x451ca0 */
uint32_t Script_RegisterGameObjects(void)
{
    AM_TRACE(0x451ca0);
    uint32_t *words;
    int32_t i;
    int32_t group;
    int32_t army_idx;
    int32_t item_no;
    int32_t vehicle_no;
    int32_t vehicle_count;
    int32_t result;
    struct Army *army;
    struct ArmyItem *item;

    words = (uint32_t *)a_69bbc0;
    for (i = 0; i < 0x800; i++) {
        words[i] = 0;
    }

    words = (uint32_t *)a_699bf8;
    for (i = 0; i < 0x100; i++) {
        words[i] = 0;
    }

    g_namedItemCount = 0;

    for (item_no = 0; item_no < g_4e30e8_count; item_no++) {
        result = ((struct MapObject *)((int32_t)(uintptr_t)&g_4e30ec_recs[item_no]))->Script_ProcessItemScript();
        if (result < 0) {
            ShowError(s_4c47b8);
        }
    }

    for (group = 0; group < 4; group++) {
        for (army_idx = 0; army_idx < 4; army_idx++) {
            if ((int32_t)(int16_t)((struct ObjUntyped *)((uint32_t)army_idx))->Obj4b4188_GetArray218Entry_418bb0() != group) {
                continue;
            }

            army = Army_Get(army_idx);

            item = army->items_begin;
            while (item < army->items_end) {
                result = ((struct MapObject *)((int32_t)(uintptr_t)item))->Script_ProcessItemScript();
                if (result < 0) {
                    ShowError(s_4c4790);
                }
                item++;
            }

            vehicle_count = (int8_t)army->deploy_count;
            for (vehicle_no = 0; vehicle_no < vehicle_count; vehicle_no++) {
                result = ((struct MapObject *)((int32_t)(uintptr_t)army->vehicles[vehicle_no]))->Script_ProcessItemScript();
                if (result < 0) {
                    ShowError(s_4c4764);
                }
            }

            result = ((struct MapObject *)((int32_t)(uintptr_t)&army->sarge_obj))->Script_ProcessItemScript();
            if (result < 0) {
                ShowError(s_4c473c);
            }
        }
    }

    return 0;
}

/* 0x451dd0 */
int32_t ObjUntyped::Event_ParseName(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x451dd0);
    char *name = (char *)arg_1;
    int len = 0;
    char *p = name;
    while (*p++) len++;
    if (len > 0xf) {
        ShowError((const char *)s_4c47e0, name);
        return -1;
    }

    int idx = 0;
    if (g_namedItemCount > 0) {
        char *table = (char *)a_69bbc0;
        do {
            char *t = table + idx * 0x20;
            char *n = name;
            while (1) {
                char tc = *t;
                char nc = *n;
                if (tc != nc) {
                    break;
                }
                if (tc == '\0') {
                    return idx + 1;
                }
                t++; n++;
                tc = *t;
                nc = *n;
                if (tc != nc) {
                    break;
                }
                if (tc == '\0') {
                    return idx + 1;
                }
                t++; n++;
            }
            idx++;
        } while (idx < g_namedItemCount);
    }

    char buf[64];
    lib_sprintf(buf, (const char *)a_4b2840, name);

    const struct { const char *name; int32_t n; } colours[4] = {
        { s_4b2d4c, 0 }, { s_4b2d40, 2 }, { (const char *)a_4b2d48, 1 }, { s_4b2d38, 3 }
    };
    for (int c = 0; c < 4; c++) {
        const char *cmp = colours[c].name;
        if (c != 0) {
            lib_sprintf(buf, (const char *)a_4b2840, name);
        }
        int cl = 0;
        while (cmp[cl]) cl++;
        buf[cl] = '\0';
        const char *pc = cmp;
        char *pbuf = buf;
        while (*pc && *pc == *pbuf) { pc++; pbuf++; }
        if (*pc == '\0' && *pbuf == '\0') {
            uint32_t slot = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(colours[c].n);
            if (g_armies[slot].active == 0) return 0;
        }
    }

    return -1;
}

/* 0x4520b0 */
uint32_t ObjUntyped::Table699bf4_GetByIndex(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4520b0);
    if (arg_1 > 0 && arg_1 <= (int32_t)g_namedItemCount) {
        return ((uint32_t *)a_699bf4)[arg_1];
    }
    return 0;
}

/* 0x4520d0 */
uint32_t AM_STDCALL Game_SetField7cFromObj4b4188_4520d0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4520d0);
    if (g_game->boot_camp_active != 0) {
        g_505d10 = 2;
        uint32_t ret = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(1);
        g_game->army_slot_index = ret;
        return 0;
    }
    uint32_t tmp = ((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    g_505d10 = (tmp != 0) + 1;
    uint32_t ret = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(0);
    g_game->army_slot_index = ret;
    return 0;
}

/* 0x452130 */
uint32_t AM_STDCALL Game_SetArray218Index_452130(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x452130);
    if (g_game->boot_camp_active != 0) {
        g_505d10 = 2;
        uint32_t tmp = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(0);
        g_game->army_slot_index = tmp;
        return tmp;
    }
    uint32_t tmp2 = ((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    g_505d10 = (tmp2 != 1) + 1;
    uint32_t tmp3 = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(1);
    g_game->army_slot_index = tmp3;
    return tmp3;
}

/* 0x4521a0 */
uint32_t AM_STDCALL Game_SetField7cToArray218Index2_4521a0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4521a0);
    if (g_game->boot_camp_active == 0) {
        uint16_t ax = ((struct ObjUntyped *)(arg_1))->Obj4b4188_GetArray218Entry_418bb0();
        uint32_t edx = (ax != 2) + 1;
        g_505d10 = edx;
        arg_2 = 2;
    } else {
        g_505d10 = 2;
        arg_2 = 0;
    }
    uint32_t eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(arg_2);
    g_game->army_slot_index = eax;
    return eax;
}

/* 0x4521f0 */
uint32_t AM_STDCALL Game_SetField7cToArray218Index3_4521f0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4521f0);
    if (g_game->boot_camp_active == 0) {
        uint16_t ax = ((struct ObjUntyped *)(arg_1))->Obj4b4188_GetArray218Entry_418bb0();
        uint32_t edx = (ax != 3) + 1;
        g_505d10 = edx;
        arg_2 = 3;
    } else {
        g_505d10 = 2;
        arg_2 = 0;
    }
    uint32_t eax = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(arg_2);
    g_game->army_slot_index = eax;
    return 0;
}

/* 0x452240 */
uint32_t ObjUntyped::Table69a540_ContainsString(void)
{
    const char * arg_1 = (const char *)this;
    const char (*entries)[0x24] = (const char (*)[0x24])a_69a540;
    int32_t count = (int32_t)g_69dbc0;
    int32_t i;

    AM_TRACE(0x452240);
    for (i = 0; i < count; i++) {
        const char *a = entries[i];
        const char *b = arg_1;
        while (*a == *b) {
            if (*a == '\0') {
                return 1U;
            }
            a++;
            b++;
        }
    }
    return 0U;
}

static inline
int event_names_equal(const char *left, const char *right)
{
    for (;;) {
        if (left[0] != right[0])
            return 0;
        if (left[0] == '\0')
            return 1;
        if (left[1] != right[1])
            return 0;
        if (left[1] == '\0')
            return 1;
        left += 2;
        right += 2;
    }
}

/* 0x4522b0 */
uint32_t ObjUntyped::ValidateEventName(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4522b0);

    const char *name = (const char *)(arg_1);
    const char *const *reserved;
    struct EventControlEntry *entries = (struct EventControlEntry *)(a_69a540);
    int32_t (*numbers)[sizeof(*entries) / sizeof(int32_t)] = (int32_t (*)[sizeof(*entries) / sizeof(int32_t)])a_69a560;
    volatile uint16_t *uses = (unsigned short *)(a_69a3f8);
    int32_t count;
    int32_t i;
    int32_t number;

    if (strlen(name) > 0x1f) {
        ShowError(s_4c48b8, name, 0x1f);
        return (uint32_t)-2;
    }

    for (reserved = (const char *const *)a_4c3f30; reserved < (const char *const *)a_4c40a4; reserved++) {
        if (event_names_equal(name, *reserved)) {
            ShowError(s_4c4818, name);
            return (uint32_t)-2;
        }
    }

    for (i = 0; i < (int32_t)strlen(name); i++) {
        if (name[i] == '_') {
            ShowError(s_4c486c);
            return (uint32_t)-2;
        }
    }

    count = (int32_t)g_69dbc0;
    for (i = 0; i < count; i++) {
        if (event_names_equal(entries[i].name, name))
            break;
    }

    if (i < count) {
        uses[i]++;
        return (uint32_t)numbers[i][0];
    }

    if (count == 0xa0) {
        ShowError(s_4c4844);
        return (uint32_t)-2;
    }

    lib_sprintf(entries[count].name, s_4b2840, name);
    number = Counter4be610_Next();
    count = (int32_t)g_69dbc0;
    uses[count]++;
    numbers[count][0] = number;
    g_69dbc0 = (uint32_t)count + 1;
    return (uint32_t)number;
}

/* 0x452460 */
int32_t AM_FASTCALL Event_SelectParam_452460(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x452460);
    if (arg_1 == 0) {
        return 0;
    }
    if (arg_1 == -1) {
        if (arg_2 == 0) {
            return 0;
        }
        if (arg_1 == -1) {
            return arg_2;
        }
    }
    return arg_1;
}

/* 0x452480 */
uint32_t AM_FASTCALL Event_DispatchEntryByIndex_452480(struct CompoundEvent *ev, int32_t index, uint32_t arg)
{
    AM_TRACE(0x452480);
    struct ThingToDo *t = &ev->entries[index];
    int32_t a, b;
    struct ObjFlags427b80 *o;

    if (t->field_0x00 != -2 && t->action_code != 0x20) {
        return Event_DispatchOrQueue(t->event_id, (uint32_t)t->field_0x00, arg, t->trigger_delay, 0);
    }
    if (t->message_table_dword != 0) {
        char buf[0x400] = {0};
        lib_sprintf(buf, s_4b2840, t->message_table_dword);
        t = &ev->entries[index];
        int32_t message_op = (int8_t)t->operation;
        switch (message_op) {
        case 1:
            return Obj696eac_AddWrappedText(buf, 0);
        case 2:
            return ((struct ObjUntyped *)(t->message_table_dword))->Event_ShowBriefingAndInstallHandlers_441e70();
        default:
            return (uint32_t)(message_op - 2);
        }
    }

    uint32_t opcode = (uint32_t)t->action_code - 1;
    switch (opcode) {
    case 0:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        if (t->second_item_id == 0) {
            return Army_ItemCellTarget_41d940(a, 1, t->behavior, t->field_0x18, t->field_0x24,
                             (uint32_t)(uintptr_t)&t->map_coordinate, 0, t->field_0x34, t->event_type);
        }
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return Army_ItemCellTarget_41d940(a, 1, t->behavior, t->field_0x18, t->field_0x24, 0, b,
                         t->field_0x34, t->event_type);
    case 1:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        if (t->second_item_id != 0) {
            b = Event_SelectParam_452460(t->second_item_id, arg);
            t = &ev->entries[index];
            return DispatchUnitDeployment(a, (uint32_t)t->field_0x18, 0, b);
        }
        if ((int16_t)t->map_coordinate > 0 && (int16_t)t->map_coordinate_second > 0) {
            return DispatchUnitDeployment(a, (uint32_t)t->field_0x18,
                                          (uint32_t)(uintptr_t)&t->map_coordinate, 0);
        }
        return DispatchUnitDeployment(a, (uint32_t)t->field_0x18, 0, 0);
    case 2:
        return ((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->ObjId_DispatchByKind_41e300();
    case 3:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        b = Event_SelectParam_452460(t->second_item_id, arg);
        return ArmyItem_CopyFieldsFromItemById(a, b);
    case 4:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        return ObjId_HealByPercent(a, t->field_0x24);
    case 5:
        return ((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->ObjId_ClearKindFlag_41e6c0();
    case 6:
        return ((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->Army_SetFlagByIdKind_41e750();
    case 7:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return Event_ArmyItemStoreObjectPosition_41e9c0(a, b, (uint32_t)t->behavior, (uint32_t)t->field_0x18,
                         (uint32_t)t->field_0x34, (uint32_t)t->event_type);
    case 8:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        return Army_CopyObj1eTo1cOrRaise42dOr42fTo3ByEdx_41e250(a, t->field_0x24);
    case 9:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return ObjId_DispatchByTypeField(a, (uint32_t)(uintptr_t)&t->map_coordinate, b);
    case 10:
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return SnapPositionAndQueueEvent_41eac0((uint32_t)(uintptr_t)&t->map_coordinate, b);
    case 11:
        if ((int8_t)t->weapon_count > 0) {
            Army_SetPtrTableEntryField0c_448d30(t->weapon_slot, (int8_t)t->weapon_count);
        }
        return GetArmy0_448da0();
    case 12:
        Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        return Obj696eac_AddWrappedTextForKey((uint32_t)t->field_0x34, 100);
    case 13:
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return Event_PlaySound_41ec70((const uint32_t *)(const void *)&t->map_coordinate, b, t->field_0x24);
    case 14:
        return ((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->Event_ClearPosAndGridMaskOfObjId_41ef00();
    case 15:
        return ((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->ObjId_LookupDispatch_41e530();
    case 16:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return Event_MoveRecToPosition_41ed40(a, (uint32_t *)(void *)&t->map_coordinate, b);
    case 17:
        switch ((uint32_t)t->field_0x24) {
        case 0:
            return KeyBindings_InstallListOnce_46bac0();
        case 1:
            return Viewport_SetCenterClampedFromG6a6590If6a659c_46bb00();
        case 2:
            if (t->second_item_id == 0) {
                Nop_46bb90();
                return 2;
            }
            o = (struct ObjFlags427b80 *)((struct ObjUntyped *)(Event_SelectParam_452460(t->second_item_id, arg)))->ObjId_Lookup();
            if (o == NULL) {
                return 0;
            }
            Nop_46bba0();
            return (uint32_t)(uintptr_t)o;
        case 3:
            if (t->second_item_id == 0) {
                Nop_46bbb0();
                return 3;
            }
            o = (struct ObjFlags427b80 *)((struct ObjUntyped *)(Event_SelectParam_452460(t->second_item_id, arg)))->ObjId_Lookup();
            if (o == NULL) {
                return 0;
            }
            Nop_46bbc0();
            return (uint32_t)(uintptr_t)o;
        default:
            return (uint32_t)t->field_0x24;
        }
    case 18:
        return Army_SetDwordAt4f9194BothWays_41ebf0((uint32_t)t->field_0x24, (uint32_t)(int32_t)(int8_t)t->weapon_count);
    case 19:
        ((struct ObjUntyped *)(1))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
        t = &ev->entries[index];
        if (t->field_0x24 == 0) {
            ((struct ObjUntyped *)(1))->SetG4e2118FromEcx_4036f0();
        } else if (t->field_0x24 == 1) {
            ((struct ObjUntyped *)(0))->SetG4e2118FromEcx_4036f0();
        }
        ((struct ObjUntyped *)(0))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
        return 0;
    case 20:
        return Army_ClearDword_41ec30((uint32_t)t->field_0x24, (uint32_t)(int32_t)(int8_t)t->weapon_count);
    case 21:
        o = (struct ObjFlags427b80 *)((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->ObjId_Lookup();
        if (o == NULL) {
            return 0;
        }
        o->flags_listed_0x10 |= 0x10;
        return ((struct ObjUntyped *)(o))->Obj691960_AddEntryIfAbsent();
    case 22:
        o = (struct ObjFlags427b80 *)((struct ObjUntyped *)(Event_SelectParam_452460(t->item_id, arg)))->ObjId_Lookup();
        if (o == NULL) {
            return 0;
        }
        o->flags_listed_0x10 &= 0xef;
        {
            uint32_t kind = (o->id >> 22) & 0xf;
            if (kind >= 7 && kind <= 9) {
                o->field_0x070 &= 0xf7;
            }
        }
        return (uint32_t)(uintptr_t)o;
    case 23:
        return ArmyItem_Call43b6c0Or43b660_41df50(Event_SelectParam_452460(t->item_id, arg), 1);
    case 24:
        return ArmyItem_Call43b6c0Or43b660_41df50(Event_SelectParam_452460(t->item_id, arg), 0);
    case 25:
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return Army_SnapPosThenConsumeKindCounterAndQueueEvent_41eae0((uint32_t)(uintptr_t)&t->map_coordinate, b, (uint32_t)t->field_0x24);
    case 26:
        return ((struct ObjUntyped *)(0))->Obj4b4188_SetFlagByArrayIndex();
    case 27:
        return ((struct ObjUntyped *)(0))->Array697528_ClearEntryForItem();
    case 28:
        Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        return ((struct ObjUntyped *)(t->field_0x34))->Event_PlaySoundId_4032b0(0x801);
    case 29:
        Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        return ((struct ObjUntyped *)(t->field_0x34))->Rec4d8108_ReleaseByIdIfValid();
    case 30:
        a = Event_SelectParam_452460(t->item_id, arg);
        t = &ev->entries[index];
        b = Event_SelectParam_452460(t->second_item_id, arg);
        t = &ev->entries[index];
        return Army_IncrementDwordArray_41ee50(a, b, t->field_0x24);
    case 31: {
        int32_t count = ev->event_count;
        if (count <= 0) {
            return opcode;
        }
        for (int32_t i = 0; i < count; i++) {
            if (ev->event_types[i] != t->event_id || ev->event_ids[i] != t->field_0x00) {
                continue;
            }
            uint32_t fired = (uint32_t)ev->fired_flags[i];
            if (fired != 0) {
                return fired;
            }
            uint32_t marked = (uint32_t)ev->marked_entries_count + 1;
            ev->marked_entries_count = (int32_t)marked;
            ev->fired_flags[i] = 1;
            return marked;
        }
        return (uint32_t)(uintptr_t)&ev->event_ids[count];
    }
    default:
        return opcode;
    }
}

/* 0x452d40 */
void AM_FASTCALL Event_RunEntriesByMode(struct CompoundEvent *ev, uint32_t arg)
{
    AM_TRACE(0x452d40);
    if (ev->entries == NULL) {
        return;
    }

    switch (ev->event_type) {
    case 0: {
        int32_t i;
        for (i = 0; i < ev->count; i++) {
            Event_DispatchEntryByIndex_452480(ev, i, arg);
        }
        break;
    }
    case 1: {
        int32_t idx = (int32_t)lib_rand() % ev->count;
        Event_DispatchEntryByIndex_452480(ev, idx, arg);
        break;
    }
    case 2: {
        Event_DispatchEntryByIndex_452480(ev, ev->action_index, arg);
        ev->action_index = (int8_t)((ev->action_index + 1) % ev->count);
        break;
    }
    default:
        break;
    }
}

/* 0x452db0 */
uint32_t ObjUntyped::Script_IsBlankOrCR(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x452db0);
    uint8_t cl = (uint8_t)arg_1;
    if (cl == 0x20 || cl == 0x9 || cl == 0xd) {
        return 1;
    }
    return 0;
}

/* 0x452dd0 */
uint32_t ObjUntyped::Script_IsDelimiterChar(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x452dd0);
    uint8_t cl = (uint8_t)arg_1;
    if (cl == 0x29 || cl == 0x28 || cl == 0x2c || cl == 0x3c ||
        cl == 0x3d || cl == 0x3e || cl == 0x7b || cl == 0x7d ||
        cl == 0x26 || cl == 0x2b)
        return 1;
    return 0;
}

/* 0x452e10 */
uint32_t ObjUntyped::Script_LookupKeyword(void)
{
    const char * str = (const char *)this;
    AM_TRACE(0x452e10);

    const char *const *entry = (const char *const *)a_4c3f30;
    const char *const *end = (const char *const *)a_4c40a4;

    for (; entry < end; ++entry) {
        const char *a = str;
        const char *b = *entry;

        while (*a == *b) {
            if (*a == '\0') {
                return 1;
            }
            ++a;
            ++b;
        }
    }

    return 0;
}

/* 0x452e70 */
int32_t AM_FASTCALL Script_Tokenize(char *text, void *tokens, int32_t max)
{
    AM_TRACE(0x452e70);
    struct ScriptToken *token = (struct ScriptToken *)tokens;
    char **messages = (char **)a_699ff8;
    int32_t count = 0;
    int32_t i = 0;

    if (text[0] == '\0')
        return 0;

    do {
        if (count == max) {
            ShowError(s_4c4940, max);
            EdxMinus15FloorZeroPlus1_453110((uint32_t)tokens, count);
            return -1;
        }

        if (text[i] == '"') {
            int32_t start = ++i;
            int32_t len;
            uint32_t size;

            while (text[i] != '\0' && text[i] != '"') {
                i++;
                if (i - start > 0xc0) {
                    ShowError(s_4c491c);
                    return -1;
                }
            }
            if (text[i] == '\0') {
                ShowError(s_4c48f0, text);
                return -1;
            }
            len = i - start;
            size = len + 1;
            messages[g_tokenCount] = (char *)lib_malloc(size);
            messages[g_tokenCount][len] = '\0';
            memcpy(messages[g_tokenCount], &text[start], len);
            lib_sprintf(token->text, (const char *)a_4c49dc, g_tokenCount);
            token++;
            count++;
            g_tokenCount++;
            if (g_tokenCount == 0x100) {
                ShowError(s_4c49b4, g_tokenCount);
                g_tokenCount--;
            }
            i++;
        } else if (text[i] == '\\' || text[i] == '/') {
            while (text[i] != '\0' && text[i] != '\n')
                i++;
        } else if (((struct ObjUntyped *)((uint8_t)text[i]))->Script_IsBlankOrCR() != 0 || text[i] == '\n') {
            while (((struct ObjUntyped *)((uint8_t)text[i]))->Script_IsBlankOrCR() != 0 || text[i] == '\n')
                i++;
        } else if (((struct ObjUntyped *)((uint8_t)text[i]))->Script_IsDelimiterChar() != 0) {
            lib_sprintf(token->text, (const char *)a_4c49b0, (int)(signed char)text[i]);
            token++;
            count++;
            i++;
        } else {
            int32_t j = 0;

            memset(token->text, 0, sizeof(token->text));
            if (((struct ObjUntyped *)((uint8_t)text[i]))->Script_IsBlankOrCR() == 0) {
                do {
                    if (text[i] == '\n' || text[i] == '\0' || ((struct ObjUntyped *)((uint8_t)text[i]))->Script_IsDelimiterChar() != 0)
                        break;
                    if (j < 31)
                        token->text[j] = text[i];
                    else if (j == 31)
                        ShowError(s_4c4964, token->text);
                    j++;
                    i++;
                } while (((struct ObjUntyped *)((uint8_t)text[i]))->Script_IsBlankOrCR() == 0);
            }
            count++;
            token++;
        }
    } while (text[i] != '\0');

    return count;
}

/* 0x453110 */
int32_t AM_FASTCALL EdxMinus15FloorZeroPlus1_453110(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x453110);
    int32_t v = arg_2 - 0xf;
    if (v < 0) {
        v = 0;
    }
    return v + 1;
}

#define WITH_CHAR(ecx, ch) (((ecx) & 0xffffff00u) | (uint8_t)(ch))

#if defined(__GNUC__) && !defined(__clang__)
/* 0x453120 */
__attribute__((optimize("Os")))
#endif
int32_t AM_FASTCALL ParseTokens(const char *src, char *tokens, int32_t max_tokens)
{
    AM_TRACE(0x453120);

    enum { TOKEN_SIZE = 32 };
    int32_t count = 0;
    int32_t index = 0;
    char *slot = tokens;
    uint32_t ecx = (uint32_t)(uintptr_t)src;

    while (src[index] != '\0') {
        if (count == max_tokens) {
            ShowError(s_4c49e0, count);
            EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, count);
            return -1;
        }

        char ch = src[index];
        if (ch == '\\' || ch == '/') {
            do {
                ch = src[index + 1];
                ++index;
            } while (ch != '\0' && ch != '\n');
            ecx = WITH_CHAR(ecx, ch);
            continue;
        }

        ecx = WITH_CHAR(ecx, ch);
        uint32_t blank = ((struct ObjUntyped *)(ecx))->Script_IsBlankOrCR();
        ch = src[index];
        ecx = WITH_CHAR(ecx, ch);
        if (blank != 0) {
            while (((struct ObjUntyped *)(ecx))->Script_IsBlankOrCR() != 0) {
                ch = src[index + 1];
                ++index;
                ecx = WITH_CHAR(ecx, ch);
            }
            continue;
        }

        if (ch == '\n') {
            if (count <= 0 || slot[-TOKEN_SIZE] != '\n') {
                lib_sprintf(slot, (const char *)a_4c4a00);
                slot += TOKEN_SIZE;
                ++count;
            }
            for (;;) {
                ch = src[index];
                ecx = WITH_CHAR(ecx, ch);
                if (ch != '\n' && ((struct ObjUntyped *)(ecx))->Script_IsBlankOrCR() == 0) {
                    break;
                }
                ++index;
            }
            continue;
        }

        if (((struct ObjUntyped *)(ecx))->Script_IsDelimiterChar() != 0) {
            ecx = (uint32_t)(uintptr_t)slot;
            lib_sprintf(slot, (const char *)a_4c49b0, (int)(int8_t)src[index]);
            ++index;
        } else {
            memset(slot, 0, TOKEN_SIZE);
            ecx = (uint8_t)src[index];
            int32_t length = 0;
            while (((struct ObjUntyped *)(ecx))->Script_IsBlankOrCR() == 0) {
                ch = src[index];
                ecx = WITH_CHAR(ecx, ch);
                if (ch == '\n' || ch == '\0' || ((struct ObjUntyped *)(ecx))->Script_IsDelimiterChar() != 0) {
                    break;
                }
                if (length < TOKEN_SIZE - 1) {
                    slot[length] = src[index];
                    ecx = (uint32_t)(uintptr_t)slot;
                } else if (length == TOKEN_SIZE - 1) {
                    ShowError(s_4c4964, slot);
                }
                ch = src[index + 1];
                ++length;
                ++index;
                ecx = WITH_CHAR(ecx, ch);
            }
            ecx = (uint32_t)count + 1;
        }
        ++count;
        slot += TOKEN_SIZE;
    }
    return count;
}

#undef WITH_CHAR

/* 0x4532e0 */
uint32_t ObjUntyped::Script_ClassifyToken(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x4532e0);
    uint32_t length;
    uint32_t index;
    uint32_t dot_count;
    unsigned char c;

    if (arg_1 == NULL)
        return 0;

    c = (unsigned char)arg_1[0];
    if (c == 0)
        return 0;
    if (c == '\n')
        return 1;
    if (c == '$')
        return 6;

    if (((struct ObjUntyped *)(((uint32_t)(uintptr_t)arg_1 & ~0xffu) | c))->Script_IsDelimiterChar() != 0)
        return 2;
    if (((struct ObjUntyped *)(arg_1))->Script_LookupKeyword() != 0)
        return 5;

    if (c != '-') {
        if ((char)c < '0' || (char)c > '9')
            return 3;
    }

    length = 0;
    while (arg_1[length] != '\0')
        ++length;

    dot_count = 0;
    index = 1;
    if (length <= index)
        return 4;

    for (;;) {
        c = (unsigned char)arg_1[index];
        if ((char)c < '0' || (char)c > '9') {
            if (c != '.')
                return 3;
            ++dot_count;
            if (dot_count > 1)
                return 3;
        }

        ++index;
        length = 0;
        while (arg_1[length] != '\0')
            ++length;
        if (index >= length)
            return dot_count != 0 ? 7 : 4;
    }
}

/* 0x4533c0 */
uint32_t ObjUntyped::Script_ParseWeaponType(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4533c0);
    const char *str = (const char *)arg_1;
    const char *target;
    int result;

    target = s_4b3c2c;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 2;
    }

    str = (const char *)arg_1;
    target = s_4c4400;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 3;
    }

    str = (const char *)arg_1;
    target = s_4b3c24;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 4;
    }

    str = (const char *)arg_1;
    target = s_4b3c1c;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 5;
    }

    str = (const char *)arg_1;
    target = s_4b3c04;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 9;
    }

    str = (const char *)arg_1;
    target = s_4c43f4;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 10;
    }

    str = (const char *)arg_1;
    target = s_4b3be8;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 11;
    }

    str = (const char *)arg_1;
    target = s_4b3bdc;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 12;
    }

    str = (const char *)arg_1;
    target = s_4c43e8;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 13;
    }

    str = (const char *)arg_1;
    target = s_4b3bf0;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 20;
    }

    str = (const char *)arg_1;
    target = s_4c43e0;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 14;
    }

    str = (const char *)arg_1;
    target = s_4c43d8;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 15;
    }

    str = (const char *)arg_1;
    target = s_4c43cc;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 16;
    }

    str = (const char *)arg_1;
    target = s_4c43c4;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 17;
    }

    str = (const char *)arg_1;
    target = s_4c43b8;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 18;
    }

    str = (const char *)arg_1;
    target = s_4c43ac;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 19;
    }

    str = (const char *)arg_1;
    target = s_4c43a0;
    result = 0;
    while (1) {
        char c = *str;
        char t = *target;
        if (c != t) {
            result = -1;
            break;
        }
        if (c == 0) {
            result = 0;
            break;
        }
        c = str[1];
        t = target[1];
        if (c != t) {
            result = -1;
            break;
        }
        str += 2;
        target += 2;
        if (c == 0) {
            result = 0;
            break;
        }
    }
    if (result == 0) {
        return 19;
    }

    return 0;
}

/* 0x453820 */
uint32_t ObjUntyped::Script_ParseArmyType(void)
{
    const char * name = (const char *)this;
    AM_TRACE(0x453820);

    if (strcmp(name, s_4c4a40) == 0)
        return 0;
    if (strcmp(name, a_4c4a3c) == 0)
        return 1;
    if (strcmp(name, s_4c4a34) == 0)
        return 2;
    if (strcmp(name, s_4c4a2c) == 0 || strcmp(name, s_4c4a24) == 0)
        return 3;

    ShowError(s_4c4a04, name);
    return UINT32_MAX;
}

/* 0x453980 */
int32_t AM_FASTCALL Pack_HighWordPlus0x80PlusLow_453980(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x453980);
    return (arg_1 << 16) + arg_2 + 0x80;
}

/* 0x453990 */
int32_t AM_FASTCALL Dword_PackEcxHighEdxLow_453990(int32_t high, int32_t low)
{
    AM_TRACE(0x453990);
    return (high << 16) + low;
}

/* 0x4539a0 */
int32_t AM_FASTCALL Obj4b4188_TableEntryPlusIndexTimes256(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4539a0);
    int32_t *ptr = &g_obj_4b4188->field_0x218;
    int32_t val = ptr[arg_2];
    return val + (arg_1 << 8);
}

/* 0x4539c0 */
uint32_t AM_FASTCALL Event_FormatDescription(uint32_t event_type, int32_t event_number, void *output)
{
    AM_TRACE(0x4539c0);

    switch (event_type) {
    case 0:
        return lib_sprintf((char *)(output), s_4c4a60, event_number);
    case 1:
        if (((struct ObjUntyped *)(event_number))->Array6a45d0_GetByIndex() != 0) {
            return lib_sprintf((char *)(output), s_4c4b80, (const char *)(uintptr_t)((struct ObjUntyped *)(event_number))->Array6a45d0_GetByIndex());
        }
        return lib_sprintf((char *)(output), s_4c4b60, event_number);
    case 2:
        if (((struct ObjUntyped *)(event_number))->Array6a45d0_GetByIndex() != 0) {
            return lib_sprintf((char *)(output), s_4c4b58, (const char *)(uintptr_t)((struct ObjUntyped *)(event_number))->Array6a45d0_GetByIndex());
        }
        return lib_sprintf((char *)(output), s_4c4b38, event_number);
    case 3:
    case 4:
    case 5:
    case 6: {
        static const char *const named_formats[] = {s_4c4b2c, s_4c4b04, s_4c4ad8, s_4c4ab0};
        static const char *const unnamed_formats[] = {s_4c4b0c, s_4c4ae4, s_4c4abc, s_4c4a94};
        if (event_number >= 1 && event_number <= (int32_t)g_namedItemCount) {
            const char (*names)[0x20] = (const char (*)[0x20])a_69bba0;
            return lib_sprintf((char *)(output), named_formats[event_type - 3], names[event_number]);
        }
        return lib_sprintf((char *)(output), unnamed_formats[event_type - 3], event_number);
    }
    case 7:
        *(char *)output = '\0';
        return 0;
    case 8: {
        const struct EventControlEntry *entries = (const struct EventControlEntry *)(a_69a540);
        int32_t count = (int32_t)g_69dbc0;
        for (int32_t i = 0; i < count; ++i) {
            if (entries[i].event_number == event_number) {
                return lib_sprintf((char *)(output), entries[i].name);
            }
        }
        return lib_sprintf((char *)(output), s_4c4b88, event_number);
    }
    case 9:
        return lib_sprintf((char *)(output), s_4c4bb4);
    case 10:
        return lib_sprintf((char *)(output), s_4c4ba4);
    case 17:
        return lib_sprintf((char *)(output), s_4c4a7c, event_number);
    default:
        return lib_sprintf((char *)(output), s_4c4a48, (int32_t)event_type, event_number);
    }
}

/* 0x453c80 */
static int str_eq_453c80(const char *a, const char *b)
{
    while (*a == *b) {
        if (*a == '\0') {
            return 1;
        }
        a++;
        b++;
    }
    return 0;
}

static int32_t str_len_453c80(const char *s)
{
    int32_t n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

/* 0x453c80 */
int32_t AM_FASTCALL Event_ParseSpecialName(char *arg_1, int32_t *arg_2, int32_t *arg_3)
{
    const char *wild = (const char *)a_4c4e8c;
    char *tail;
    int32_t val;

    AM_TRACE(0x453c80);
    if (str_eq_453c80(arg_1, s_4c4e90)) {
        *arg_2 = 8;
        *arg_3 = -2;
        return 1;
    }
    if (str_eq_453c80(arg_1, wild)) {
        *arg_2 = 8;
        *arg_3 = -1;
        return 1;
    }

    if (crt_strncmp(arg_1, (const char *)a_4c4e88, 3) == 0) {
        *arg_2 = 1;
        tail = arg_1 + 3;
        goto	parse_pad;
    }
    if (crt_strncmp(arg_1, s_4c4e80, 4) == 0) {
        *arg_2 = 2;
        tail = arg_1 + 4;
        goto	parse_pad;
    }

    if (crt_strncmp(arg_1, (const char *)a_4c4e44, 3) == 0) {
        *arg_2 = 11;
        tail = arg_1 + 3;
        goto	parse_item_ge0;
    }
    if (crt_strncmp(arg_1, s_4c4e3c, 5) == 0) {
        *arg_2 = 12;
        tail = arg_1 + 5;
        goto	parse_item_ge0;
    }
    if (crt_strncmp(arg_1, s_4c4e34, 5) == 0) {
        *arg_2 = 13;
        tail = arg_1 + 5;
        goto	parse_item_ge0;
    }

    if (crt_strncmp(arg_1, s_4c4e2c, 4) == 0) {
        *arg_2 = 4;
        tail = arg_1 + 4;
        goto	parse_item_gt0;
    }
    if (crt_strncmp(arg_1, s_4c4e24, 7) == 0) {
        *arg_2 = 3;
        tail = arg_1 + 7;
        goto	parse_item_gt0;
    }
    if (crt_strncmp(arg_1, s_4c4e1c, 7) == 0) {
        *arg_2 = 6;
        tail = arg_1 + 7;
        goto	parse_item_gt0;
    }
    if (crt_strncmp(arg_1, s_4c4e14, 6) == 0) {
        *arg_2 = 5;
        tail = arg_1 + 6;
        goto	parse_item_gt0;
    }

    if (crt_strncmp(arg_1, s_4c4e0c, 4) == 0) {
        int32_t len;
        len = str_len_453c80(arg_1);
        int32_t pos;
        pos = 0;
        int32_t i;
        *arg_2 = 9;
        for (i = 4; i < len; i++) {
            if (arg_1[i] == '_') {
                pos = i;
            }
        }
        if (pos == 0) {
            ShowError(s_4c4dd8);
            return -1;
        }
        arg_1[pos] = '\0';
        val = ((struct ObjUntyped *)(arg_1 + 4))->Event_ParseName();
        if (val > 0) {
            uint32_t wtype;
            wtype = ((struct ObjUntyped *)(arg_1 + pos + 1))->Script_ParseWeaponType();
            int32_t second;
            if (wtype != 0U) {
                *arg_3 = Pack_HighWordPlus0x80PlusLow_453980(val, (int32_t)wtype);
                arg_1[pos] = '_';
                return 1;
            }
            second = ((struct ObjUntyped *)(arg_1 + pos + 1))->Event_ParseName();
            if (second > 0) {
                *arg_3 = Dword_PackEcxHighEdxLow_453990(val, second);
                arg_1[pos] = '_';
                return 1;
            }
            if (second != 0) {
                ShowError(s_4c4d70, arg_1 + pos + 1);
            }
            *arg_3 = 0;
            return 1;
        }
        if (val != 0) {
            ShowError(s_4c4da8, arg_1 + 4);
        }
        *arg_2 = 8;
        *arg_3 = -2;
        return 1;
    }

    if (crt_strncmp(arg_1, s_4c4d68, 5) == 0) {
        int32_t len;
        len = str_len_453c80(arg_1);
        int32_t pos;
        pos = 0;
        int32_t i;
        *arg_2 = 10;
        for (i = 5; i < len; i++) {
            if (arg_1[i] == '_') {
                pos = i;
            }
        }
        if (pos == 0) {
            ShowError(s_4c4d34);
            return -1;
        }
        arg_1[pos] = '\0';
        val = ((struct ObjUntyped *)(arg_1 + 5))->Event_ParseName();
        if (val > 0) {
            uint32_t wtype;
            wtype = ((struct ObjUntyped *)(arg_1 + pos + 1))->Script_ParseWeaponType();
            int32_t second;
            if (wtype != 0U) {
                *arg_3 = Pack_HighWordPlus0x80PlusLow_453980(val, (int32_t)wtype);
                arg_1[pos] = '_';
                return 1;
            }
            second = ((struct ObjUntyped *)(arg_1 + pos + 1))->Event_ParseName();
            if (second > 0) {
                *arg_3 = Dword_PackEcxHighEdxLow_453990(val, second);
                arg_1[pos] = '_';
                return 1;
            }
            if (second != 0) {
                ShowError(s_4c4ccc, arg_1 + pos + 1);
            }
            *arg_3 = 0;
            return 1;
        }
        if (val != 0) {
            ShowError(s_4c4d04, arg_1 + 4);
        }
        *arg_2 = 8;
        *arg_3 = -2;
        return 1;
    }

    if (crt_strncmp(arg_1, s_4c4cc4, 5) == 0) {
        int32_t len;
        len = str_len_453c80(arg_1);
        int32_t pos;
        pos = 0;
        int32_t i;
        *arg_2 = 17;
        for (i = 5; i < len; i++) {
            if (arg_1[i] == '_') {
                pos = i;
            }
        }
        if (pos == 0) {
            ShowError(s_4c4c90);
            return -1;
        }
        arg_1[pos] = '\0';
        val = ((struct ObjUntyped *)(arg_1 + 5))->Event_ParseName();
        if (val > 0) {
            int32_t army;
            army = (int32_t)((struct ObjUntyped *)(arg_1 + pos + 1))->Script_ParseArmyType();
            if (army < 0) {
                ShowError(s_4c4c30, arg_1 + pos + 1);
                return -1;
            }
            *arg_3 = Obj4b4188_TableEntryPlusIndexTimes256(val, (int32_t)((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(army));
            arg_1[pos] = '_';
            return 1;
        }
        if (val != 0) {
            ShowError(s_4c4c60, arg_1 + 4);
        }
        *arg_2 = 8;
        *arg_3 = -2;
        return 1;
    }

    {
        int32_t len;
        len = str_len_453c80(arg_1);
        int32_t i;
        for (i = 0; i < len; i++) {
            if (arg_1[i] == '_') {
                ShowError(s_4c4bc8, arg_1);
                return -1;
            }
        }
    }
    *arg_2 = 8;
    if (str_eq_453c80(arg_1, wild)) {
        *arg_3 = -1;
        return 1;
    }
    val = (int32_t)((struct ObjUntyped *)(arg_1))->ValidateEventName();
    *arg_3 = val;
    if (val >= 0) {
        return 1;
    }
    ShowError(s_4c4c00, arg_1);
    return -1;

parse_pad:
    if (str_eq_453c80(tail, wild)) {
        *arg_3 = -1;
        return 1;
    }
    val = ((struct ObjUntyped *)(tail))->Table6a45d0_FindIndexByString();
    *arg_3 = val;
    if (val >= 0) {
        return 1;
    }
    ShowError(s_4c4e48, arg_1);
    *arg_2 = 8;
    *arg_3 = -2;
    return 1;

parse_item_ge0:
    if (str_eq_453c80(tail, wild)) {
        *arg_3 = -1;
        return 1;
    }
    val = ((struct ObjUntyped *)(tail))->Event_ParseName();
    *arg_3 = val;
    if (val >= 0) {
        return 1;
    }
    ShowError(s_4c4e48, arg_1);
    *arg_2 = 8;
    *arg_3 = -2;
    return 1;

parse_item_gt0:
    if (str_eq_453c80(tail, wild)) {
        *arg_3 = -1;
        return 1;
    }
    val = ((struct ObjUntyped *)(tail))->Event_ParseName();
    *arg_3 = val;
    if (val > 0) {
        return 1;
    }
    if (val != 0) {
        ShowError(s_4c4e48, arg_1);
    }
    *arg_2 = 8;
    *arg_3 = -2;
    return 1;
}

/* 0x454540 */
int32_t AM_FASTCALL Script_ProcessEventList(int32_t arg_1, int32_t arg_2, struct CompoundEvent *arg_3)
{
    AM_TRACE(0x454540);

    int32_t loc_14 = 0;
    int32_t loc_1c = 0;
    struct CompoundEvent *obj;
    struct ScriptToken *tok;
    int32_t edi = 0;

    if (arg_2 < 1) {
        ShowError(s_4c4efc);
        return -1;
    }

    obj = arg_3;
    tok = (struct ScriptToken *)(uintptr_t)arg_1;

    for (;;) {
        if (((struct ObjUntyped *)(tok->text))->Script_ClassifyToken() != 3) {
            break;
        }
        if (obj->event_count == 0x10) {
            ShowError(s_4c4ec0);
            EdxMinus15FloorZeroPlus1_453110(loc_14, edi);
            return -1;
        }
        if (Event_ParseSpecialName(tok->text, &loc_1c, &loc_14) < 0) {
            ShowError(s_4c4e98, (uint32_t)(uintptr_t)tok);
            EdxMinus15FloorZeroPlus1_453110(arg_1, edi);
            return -1;
        }
        obj->event_types[obj->event_count] = loc_1c;
        obj->event_ids[obj->event_count] = loc_14;
        obj->event_count += 1;
        tok++;
        edi += 1;
        if (edi >= arg_2) {
            break;
        }
    }

    return edi;
}

/* 0x454640 */
uint32_t AM_FASTCALL Script_ExpectToken(char *tokens, int32_t token_count, int32_t *index_ptr, const char *expected)
{
    AM_TRACE(0x454640);

    int32_t idx = *index_ptr;
    if (idx == token_count) {
        return 0xffffffffu;
    }

    char *actual = &tokens[idx * 32];
    if (strcmp(actual, expected) != 0) {
        ShowError(s_4c4f28, expected, actual);
        EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, *index_ptr);
        return 0xffffffffu;
    }

    *index_ptr = idx + 1;
    return 0;
}

/* 0x4546d0 */
uint32_t AM_FASTCALL Script_GetItemByName(void *arg_1, int32_t arg_2, void *arg_3)
{
    AM_TRACE(0x4546d0);
    uint32_t edi = (uint32_t)arg_1;
    uint32_t edx = (uint32_t)arg_2;
    uint32_t eax;
    uint32_t esi;
    uint32_t bl;
    uint32_t cl;
    uint32_t *pu_v4;
    int32_t i_v5;

    if (edx == 0) {
        return 0xffffffff;
    }

    {
        const char *str = (const char *)edi;
        const char *pat = (const char *)s_4c4a40;
        int match = 1;
        while (1) {
            if (str[0] != pat[0]) { match = 0; break; }
            if (str[0] == 0) break;
            if (str[1] != pat[1]) { match = 0; break; }
            if (str[1] == 0) break;
            str += 2;
            pat += 2;
        }
        if (match) {
            *(uint32_t *)arg_3 = 0xfffffffe;
            return 1;
        }
    }

    {
        const char *str = (const char *)edi;
        const char *pat = (const char *)a_4c4a3c;
        int match = 1;
        while (1) {
            if (str[0] != pat[0]) { match = 0; break; }
            if (str[0] == 0) break;
            if (str[1] != pat[1]) { match = 0; break; }
            if (str[1] == 0) break;
            str += 2;
            pat += 2;
        }
        if (match) {
            *(uint32_t *)arg_3 = 0xfffffffd;
            return 1;
        }
    }

    {
        const char *str = (const char *)edi;
        const char *pat = (const char *)s_4c4a34;
        int match = 1;
        while (1) {
            if (str[0] != pat[0]) { match = 0; break; }
            if (str[0] == 0) break;
            if (str[1] != pat[1]) { match = 0; break; }
            if (str[1] == 0) break;
            str += 2;
            pat += 2;
        }
        if (match) {
            *(uint32_t *)arg_3 = 0xfffffffc;
            return 1;
        }
    }

    {
        const char *str = (const char *)edi;
        const char *pat = (const char *)s_4c4a24;
        int match = 1;
        while (1) {
            if (str[0] != pat[0]) { match = 0; break; }
            if (str[0] == 0) break;
            if (str[1] != pat[1]) { match = 0; break; }
            if (str[1] == 0) break;
            str += 2;
            pat += 2;
        }
        if (match) {
            *(uint32_t *)arg_3 = 0xfffffffb;
            return 1;
        }
    }

    {
        const char *str = (const char *)edi;
        const char *pat = (const char *)a_4c4464;
        int match = 1;
        while (1) {
            if (str[0] != pat[0]) { match = 0; break; }
            if (str[0] == 0) break;
            if (str[1] != pat[1]) { match = 0; break; }
            if (str[1] == 0) break;
            str += 2;
            pat += 2;
        }
        if (match) {
            *(uint32_t *)arg_3 = 0xffffffff;
            return 1;
        }
    }

    {
        uint32_t res = ((struct ObjUntyped *)((int32_t)edi))->Script_ClassifyToken();
        if (res != 3) {
            return 0xffffffff;
        }

        int32_t idx = ((struct ObjUntyped *)((void *)edi))->Event_ParseName();
        if (idx < 0) {
            ShowError((const char *)s_4c4f88, (const char *)edi);
            *(uint32_t *)arg_3 = 0;
            return 1;
        }

        pu_v4 = (uint32_t *)((struct ObjUntyped *)(idx))->Table699bf4_GetByIndex();
        if (pu_v4 != 0) {
            *(uint32_t *)arg_3 = *pu_v4;
            return 1;
        }

        if (idx == 0) {
            *(uint32_t *)arg_3 = 0;
            return 1;
        }

        ShowError((const char *)s_4c4f5c, idx);
    }

    return 0xffffffff;
}

/* 0x4548f0 */
int32_t AM_FASTCALL Script_GetMapPadPosition(struct ScriptToken *tokens, int32_t count, struct ThingToDo *out)
{
    int32_t index;
    int32_t pad;
    int32_t consumed;

    AM_TRACE(0x4548f0);
    index = 0;
    if (((struct ObjUntyped *)(tokens[0].text))->Script_ClassifyToken() == 2) {
        if ((int32_t)Script_ExpectToken((char *)((int32_t)tokens), count, &index, a_4c500c) < 0)
            return -1;
        if (index == count || ((struct ObjUntyped *)(tokens[index].text))->Script_ClassifyToken() != 4)
            return -1;
        out->map_coordinate = (uint16_t)((struct ObjUntyped *)((uint32_t)tokens[index].text))->Str_AtoiNonNegative();
        ++index;
        if ((int32_t)Script_ExpectToken((char *)((int32_t)tokens), count, &index, a_4c5008) < 0)
            return -1;
        if (index == count || ((struct ObjUntyped *)(tokens[index].text))->Script_ClassifyToken() != 4)
            return -1;
        out->map_coordinate_second = (uint16_t)((struct ObjUntyped *)((uint32_t)tokens[index].text))->Str_AtoiNonNegative();
        ++index;
        if ((int32_t)Script_ExpectToken((char *)((int32_t)tokens), count, &index, a_4c5004) < 0)
            return -1;
        return index;
    }

    pad = ((struct ObjUntyped *)(tokens[index].text))->Table6a45d0_FindIndexByString();
    if (pad >= 0) {
        if (MapPadPosition_Read_40dc90(((struct ObjUntyped *)(pad))->Pad_GetValueById(), &out->map_coordinate) < 0) {
            ShowError(s_4c4fa8);
            return -1;
        }
        return index + 1;
    }

    consumed = (int32_t)Script_GetItemByName(tokens[0].text, count, &out->second_item_id);
    if (consumed < 0) {
        ShowError(s_4c4fd8);
        return -1;
    }
    return consumed + index;
}

/* 0x454a70 */
static __inline int token_equals(const char *text, const char *keyword)
{
    while (*text == *keyword) {
        if (*keyword == '\0')
            return 1;
        ++text;
        ++keyword;
    }
    return 0;
}

static __inline int32_t parse_behavior(const char *text)
{
    if (token_equals(text, s_4c4500))
        return 0;
    if (token_equals(text, s_4c44f4))
        return 1;
    if (token_equals(text, s_4c44e8))
        return 4;
    if (token_equals(text, s_4c44dc))
        return 5;
    if (token_equals(text, s_4c44d0))
        return 6;
    if (token_equals(text, s_4c44c4))
        return 7;
    if (token_equals(text, s_4c44bc))
        return 3;
    if (token_equals(text, s_4c44b4))
        return 2;
    if (token_equals(text, s_4c44ac))
        return 8;
    return -1;
}

/* 0x454a70 */
int32_t AM_FASTCALL GenerateThingToDoFromTokens(struct ScriptToken *tokens, int32_t count, struct ThingToDo *out)
{
    int32_t cursor;
    int32_t parsed, behavior;
    const char *command, *error, *error_token;

    AM_TRACE(0x454a70);
    cursor = 0;
    memset(out, 0, sizeof(*out));
    out->field_0x00 = -2;
    if (count == 0)
        return -1;

    if (token_equals(tokens[0].text, s_4c442c)) {
        cursor = 1;
        if (count == 1 || ((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() != 5)
            return -1;
        if (token_equals(tokens[cursor].text, s_4c4424))
            out->weapon_slot = 0;
        else if (token_equals(tokens[cursor].text, s_4c4418))
            out->weapon_slot = 1;
        else if (token_equals(tokens[cursor].text, s_4c4410))
            out->weapon_slot = 2;
        else {
            error = s_4c5724;
            error_token = tokens[cursor].text;
            goto	report_token_error;
        }
        ++cursor;
        if (cursor == count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 5)
            return -1;
        out->weapon_type = ((struct ObjUntyped *)(tokens[cursor].text))->Script_ParseWeaponType();
        if (out->weapon_type == 0) {
            error = s_4c5744;
            error_token = tokens[cursor].text;
            goto	report_token_error;
        }
        ++cursor;
        if (((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 4) {
            out->weapon_count = 0xff;
            return cursor;
        }
        out->weapon_count = (uint8_t)((struct ObjUntyped *)((uint32_t)tokens[cursor].text))->Str_AtoiNonNegative();
        return cursor + 1;
    }
    if (token_equals(tokens[0].text, s_4c45b4)) {
        out->action_code = 32;
        cursor = 1;
        if (count == 1)
            return -1;
        parsed = Event_ParseSpecialName(tokens[1].text, &out->event_id, &out->field_0x00);
        if (parsed >= 0)
            return cursor + parsed;
        goto	bad_event;
    }
    if (token_equals(tokens[0].text, s_4c45c0)) {
        cursor = 1;
        if (count == 1)
            return -1;
        parsed = Event_ParseSpecialName(tokens[1].text, &out->event_id, &out->field_0x00);
        if (parsed >= 0)
            return cursor + parsed;
        goto	bad_event;
    }
    if (token_equals(tokens[0].text, s_4c45a4)) {
        cursor = 1;
        if (((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() == 4)
            goto	parse_trigger_delay;
        if (((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() == 7)
            goto	parse_trigger_delay;
        error = s_4c56f4;
        goto	report_error;
    }
    if (token_equals(tokens[0].text, s_4c56b8)) {
        cursor = 1;
        if (count == 1 || ((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() != 6)
            return -1;
        parsed = ((struct ObjUntyped *)((uint32_t)(tokens[cursor].text + 1)))->Str_AtoiNonNegative();
        out->message_table_dword = ((uint32_t *)a_699ff8)[parsed];
        out->operation = 1;
        return cursor + 1;
    }
    if (token_equals(tokens[0].text, s_4c56ac)) {
        cursor = 1;
        if (count == 1 || ((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() != 6)
            return -1;
        parsed = ((struct ObjUntyped *)((uint32_t)(tokens[cursor].text + 1)))->Str_AtoiNonNegative();
        out->message_table_dword = ((uint32_t *)a_699ff8)[parsed];
        out->operation = 0;
        return cursor + 1;
    }
    if (token_equals(tokens[0].text, s_4c42ec)) {
        out->action_code = 20;
        cursor = 1;
        if (count == 1 || ((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() != 5)
            return -1;
        if (token_equals(tokens[cursor].text, s_4c42dc)) {
            out->field_0x24 = 0;
            return cursor + 1;
        }
        if (token_equals(tokens[cursor].text, s_4c42cc)) {
            out->field_0x24 = 1;
            return cursor + 1;
        }
        error = s_4c567c;
        goto	report_error;
    }
    if (token_equals(tokens[0].text, s_4c4318)) {
        out->action_code = 18;
        cursor = 1;
        if (count == 1 || ((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() != 5)
            return -1;
        if (token_equals(tokens[cursor].text, s_4c4310)) {
            out->field_0x24 = 0;
            return cursor + 1;
        }
        if (token_equals(tokens[cursor].text, s_4c4308)) {
            out->field_0x24 = 1;
            return cursor + 1;
        }
        if (token_equals(tokens[cursor].text, s_4c42fc)) {
            ++cursor;
            out->field_0x24 = 2;
            parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
            if (parsed >= 0) {
                out->weapon_count = 100;
                cursor += parsed;
                if (cursor >= count)
                    return cursor;
                if (((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 4)
                    return cursor;
                parsed = ((struct ObjUntyped *)((uint32_t)tokens[cursor].text))->Str_AtoiNonNegative();
                out->weapon_count = (uint8_t)parsed;
                return cursor + 1;
            }
            error = s_4c5644;
            goto	report_error;
        }
        if (token_equals(tokens[cursor].text, s_4c42f4)) {
            ++cursor;
            out->field_0x24 = 3;
            parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
            if (parsed >= 0)
                return cursor + parsed;
            error = s_4c5610;
            goto	report_error;
        }
        error = s_4c55e0;
        goto	report_error;
    }
    if (token_equals(tokens[0].text, s_4c4370)) {
        out->action_code = 13;
        cursor = 1;
        if (count == 1)
            return -1;
        if (((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() == 4)
            out->field_0x34 = ((struct ObjUntyped *)((uint32_t)tokens[cursor].text))->Str_AtoiNonNegative();
        else
            out->field_0x34 = ((struct ObjUntyped *)(tokens[cursor].text))->NameTables_FindIdByName();
        ++cursor;
        if (cursor == count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 3) {
            out->item_id = 0;
            return cursor;
        }
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c55a8;
        goto	report_error;
    }
    if (token_equals(tokens[0].text, s_4c4360)) {
        out->action_code = 29;
        goto	parse_sound_loop;
    }
    if (token_equals(tokens[0].text, s_4c4350)) {
        out->action_code = 30;
        goto	parse_sound_loop;
    }
    if (crt_strncmp(tokens[0].text, s_4c5598, 12) == 0) {
        out->action_code = 27;
        return 1;
    }
    if (crt_strncmp(tokens[0].text, s_4c558c, 10) == 0) {
        out->action_code = 28;
        return 1;
    }

    command = tokens[cursor].text;
    if (token_equals(command, s_4c453c)) {
        ++cursor;
        out->action_code = 5;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0) {
            cursor += parsed;
            if (cursor >= count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 4) {
                out->field_0x24 = 100;
                return cursor;
            }
            parsed = ((struct ObjUntyped *)((uint32_t)tokens[cursor].text))->Str_AtoiNonNegative();
            out->field_0x24 = parsed;
            return cursor + 1;
        }
        error = s_4c5564;
        goto	report_error;
    }
    if (token_equals(command, s_4c451c)) {
        out->action_code = 6;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c552c;
        goto	report_error;
    }
    if (token_equals(command, s_4c452c)) {
        out->action_code = 7;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c54f8;
        goto	report_error;
    }
    if (token_equals(command, s_4c4544)) {
        ++cursor;
        out->action_code = 4;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0) {
            cursor += parsed;
            parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->second_item_id);
            if (parsed >= 0)
                return cursor + parsed;
            error = s_4c5498;
            goto	report_error;
        }
        error = s_4c54c8;
        goto	report_error;
    }
    if (token_equals(command, s_4c458c)) {
        out->action_code = 2;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed < 0) {
            error = s_4c5438;
            goto	report_error;
        }
        cursor += parsed;
        if (token_equals(tokens[cursor].text, s_4c450c))
            goto	parse_deploy_mode;
        parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
        if (parsed >= 0) {
            cursor += parsed;
            goto	parse_deploy_mode;
        }
        error = s_4c5464;
        goto	report_error;
    }
    if (token_equals(command, s_4c4580)) {
        out->action_code = 3;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c5438;
        goto	report_error;
    }
    if (token_equals(command, s_4c4574)) {
        out->action_code = 9;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0) {
            cursor += parsed;
            if (token_equals(tokens[cursor].text, s_4c5430)) {
                out->field_0x24 = 1;
                return cursor + 1;
            }
            if (token_equals(tokens[cursor].text, s_4c4458)) {
                out->field_0x24 = 2;
                return cursor + 1;
            }
            if (token_equals(tokens[cursor].text, s_4c5424)) {
                out->field_0x24 = 3;
                return cursor + 1;
            }
            error = s_4c5408;
            goto	report_error;
        }
        error = s_4c5438;
        goto	report_error;
    }
    if (token_equals(command, s_4c456c)) {
        ++cursor;
        if (cursor == count)
            return -1;
        if (((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 6)
            return -1;
        parsed = ((struct ObjUntyped *)((uint32_t)(tokens[cursor].text + 1)))->Str_AtoiNonNegative();
        out->operation = 2;
        out->message_table_dword = ((uint32_t *)a_699ff8)[parsed];
        return cursor + 1;
    }
    if (token_equals(command, s_4c4564)) {
        out->action_code = 24;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c5438;
        goto	report_error;
    }
    if (token_equals(command, s_4c4558)) {
        out->action_code = 25;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c5438;
        goto	report_error;
    }
    if (token_equals(command, s_4c4550)) {
        out->action_code = 16;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c53e0;
        goto	report_error;
    }
    if (token_equals(command, s_4c42b4)) {
        out->action_code = 22;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c53b0;
        goto	report_error;
    }
    if (token_equals(command, s_4c42a0)) {
        out->action_code = 23;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c537c;
        goto	report_error;
    }
    if (token_equals(command, s_4c4458)) {
        ++cursor;
        out->action_code = 11;
        parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c5348;
        goto	report_error;
    }
    if (token_equals(command, s_4c4450)) {
        ++cursor;
        out->action_code = 26;
        parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
        if (parsed >= 0) {
            cursor += parsed;
            parsed = ((struct ObjUntyped *)(tokens[cursor].text))->Script_ParseArmyType();
            out->field_0x24 = parsed;
            if (parsed >= 0)
                return cursor + 1;
            error = s_4c52dc;
            goto	report_error;
        }
        error = s_4c5318;
        goto	report_error;
    }
    if (token_equals(command, s_4c4448)) {
        ++cursor;
        out->action_code = 19;
        if (cursor == count)
            return -1;
        parsed = ((struct ObjUntyped *)(tokens[cursor].text))->Script_ParseArmyType();
        out->field_0x24 = parsed;
        if (parsed < 0) {
            error = s_4c52a4;
            goto	report_error;
        }
        ++cursor;
        if (cursor == count)
            return -1;
        parsed = ((struct ObjUntyped *)(tokens[cursor].text))->Script_ParseArmyType();
        out->weapon_count = (uint8_t)parsed;
        if ((int8_t)parsed >= 0)
            return cursor + 1;
        error = s_4c52a4;
        goto	report_error;
    }
    if (token_equals(command, s_4c42c4)) {
        ++cursor;
        out->action_code = 21;
        if (cursor == count)
            return -1;
        parsed = ((struct ObjUntyped *)(tokens[cursor].text))->Script_ParseArmyType();
        out->field_0x24 = parsed;
        if (parsed < 0) {
            error = s_4c5268;
            goto	report_error;
        }
        ++cursor;
        if (cursor == count)
            return -1;
        parsed = ((struct ObjUntyped *)(tokens[cursor].text))->Script_ParseArmyType();
        out->weapon_count = (uint8_t)parsed;
        if ((int8_t)parsed >= 0)
            return cursor + 1;
        error = s_4c5268;
        goto	report_error;
    }
    if (token_equals(command, s_4c448c)) {
        ++cursor;
        out->action_code = 14;
        parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
        if (parsed >= 0) {
            cursor += parsed;
            if (cursor >= count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 4) {
                out->field_0x24 = -1;
                return cursor;
            }
            goto	parse_optional_number;
        }
        error = s_4c5234;
        goto	report_error;
    }
    if (token_equals(command, s_4c447c)) {
        out->action_code = 15;
        ++cursor;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0)
            return cursor + parsed;
        error = s_4c5208;
        error_token = tokens[cursor].text;
        goto	report_token_error;
    }
    if (token_equals(command, s_4c4470)) {
        ++cursor;
        out->action_code = 17;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0) {
            cursor += parsed;
            parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
            if (parsed >= 0)
                return cursor + parsed;
            error = s_4c51a4;
            goto	report_error;
        }
        error = s_4c51dc;
        goto	report_error;
    }
    if (token_equals(command, s_4c4468)) {
        ++cursor;
        out->action_code = 31;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0) {
            cursor += parsed;
            parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->second_item_id);
            if (parsed >= 0) {
                cursor += parsed;
                if (cursor >= count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 4) {
                    out->field_0x24 = -1;
                    return cursor;
                }
                goto	parse_optional_number;
            }
            error = s_4c51a4;
            goto	report_error;
        }
        error = s_4c51dc;
        goto	report_error;
    }
    if (token_equals(command, s_4c443c)) {
        ++cursor;
        out->action_code = 10;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed >= 0) {
            cursor += parsed;
            parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
            if (parsed >= 0)
                return cursor + parsed;
            error = s_4c5144;
            goto	report_error;
        }
        error = s_4c5178;
        goto	report_error;
    }
    if (token_equals(command, s_4c459c)) {
        out->behavior = -1;
        out->field_0x18 = -1;
        ++cursor;
        out->field_0x34 = -2;
        parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->item_id);
        if (parsed < 0) {
            error = s_4c5438;
            goto	report_error;
        }
        cursor += parsed;
        if (cursor == count)
            return -1;
        if (((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 5)
            return -1;
        if (token_equals(tokens[cursor].text, s_4c4494)) {
            out->action_code = 8;
            ++cursor;
            parsed = Script_GetItemByName(tokens[cursor].text, count - cursor, &out->second_item_id);
            if (parsed < 0) {
                error = s_4c511c;
                goto	report_error;
            }
            cursor += parsed;
            if ((int32_t)Script_ExpectToken((char *)tokens, count, &cursor, s_4c4514) < 0)
                return -1;
            if (cursor == count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 5)
                return -1;
            behavior = parse_behavior(tokens[cursor].text);
            if (behavior < 0)
                goto	bad_behavior;
            out->behavior = behavior;
            ++cursor;
            if (!token_equals(tokens[cursor].text, s_4c4610))
                return cursor;
            ++cursor;
            if (cursor == count)
                return -1;
            goto	order_tail;
        }
        if (token_equals(tokens[cursor].text, s_4c4594)) {
            ++cursor;
            out->action_code = 1;
            out->behavior = 2;
            out->field_0x18 = 2;
            parsed = Script_GetMapPadPosition(&tokens[cursor], count - cursor, out);
            if (parsed < 0) {
                error = s_4c5094;
                goto	report_error;
            }
            cursor += parsed;
            if (cursor == count)
                return -1;
            if (token_equals(tokens[cursor].text, s_4c508c)) {
                out->field_0x24 = 1;
                ++cursor;
            }
            if (cursor == count)
                return -1;
            if (token_equals(tokens[cursor].text, s_4c4514)) {
                ++cursor;
                if (cursor == count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 5)
                    return -1;
                behavior = parse_behavior(tokens[cursor].text);
                if (behavior < 0)
                    goto	bad_behavior;
                out->behavior = behavior;
                ++cursor;
            }
            if ((int32_t)Script_ExpectToken((char *)tokens, count, &cursor, s_4c4610) < 0)
                return -1;
            goto	order_tail;
        }
        error = s_4c506c;
        error_token = tokens[cursor].text;
        goto	report_token_error;
    }
    ShowError(s_4c5030, command);
    return -1;

parse_trigger_delay:
    parsed = ((struct ObjUntyped *)(tokens[cursor].text))->Str_ParseDecimalTimes10_451a00();
    out->trigger_delay = parsed;
    if (parsed >= 0) {
        ++cursor;
        if (cursor == count)
            return -1;
        parsed = Event_ParseSpecialName(tokens[cursor].text, &out->event_id, &out->field_0x00);
        if (parsed >= 0)
            return cursor + parsed;
        goto	bad_event;
    }
    error = s_4c56c4;
    goto	report_error;

parse_sound_loop:
    if (count == 1)
        return -1;
    if (((struct ObjUntyped *)(tokens[1].text))->Script_ClassifyToken() == 4)
        out->field_0x34 = ((struct ObjUntyped *)((uint32_t)tokens[1].text))->Str_AtoiNonNegative();
    else
        out->field_0x34 = ((struct ObjUntyped *)(tokens[1].text))->NameTables_FindIdByName();
    out->item_id = 0;
    return 2;

parse_deploy_mode:
    if ((int32_t)Script_ExpectToken((char *)tokens, count, &cursor, s_4c450c) < 0)
        return -1;
    if (cursor == count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 5)
        return -1;
    behavior = parse_behavior(tokens[cursor].text);
    if (behavior < 0)
        goto	bad_behavior;
    out->field_0x18 = behavior;
    return cursor + 1;

parse_optional_number:
    out->field_0x24 = ((struct ObjUntyped *)((uint32_t)tokens[cursor].text))->Str_AtoiNonNegative();
    return cursor + 1;

order_tail:
    behavior = -1;
    if (token_equals(tokens[cursor].text, s_4c450c)) {
        ++cursor;
        if (cursor == count || ((struct ObjUntyped *)(tokens[cursor].text))->Script_ClassifyToken() != 5)
            return -1;
        behavior = parse_behavior(tokens[cursor].text);
        if (behavior < 0)
            goto	bad_behavior;
        out->field_0x18 = behavior;
        ++cursor;
    }
    if (token_equals(tokens[cursor].text, s_4c45c0)) {
        ++cursor;
        if (cursor == count)
            return -1;
        parsed = Event_ParseSpecialName(tokens[cursor].text, &out->event_type, &out->field_0x34);
        if (parsed < 0)
            goto	bad_event;
        return cursor + parsed;
    }
    if (behavior >= 0)
        return cursor;
    error = s_4c50bc;
    goto	report_error;

bad_event:
    error = s_4c50f0;
    error_token = tokens[cursor].text;
    goto	report_token_error;

bad_behavior:
    error = s_4c5010;
    error_token = tokens[cursor].text;

report_token_error:
    ShowError(error, error_token);
    EdxMinus15FloorZeroPlus1_453110((uint32_t)tokens, cursor);
    return -1;

report_error:
    ShowError(error);
    EdxMinus15FloorZeroPlus1_453110((uint32_t)tokens, cursor);
    return -1;
}

static int str_eq(const char *a, const char *b)
{
    for (;;) {
        unsigned char c = (unsigned char)*a++;
        if (c != (unsigned char)*b++)
            return 0;
        if (c == '\0')
            return 1;
    }
}

/* 0x457570 */
int32_t AM_FASTCALL Script_ParseCompoundEvent(char *tokens, int32_t token_count)
{
    struct ThingToDo things[64];
    struct ScriptToken * toks;
    toks = (struct ScriptToken *)tokens;
    int32_t tok_idx;
    tok_idx = 0;
    struct CompoundEvent * cevent;
    cevent = NULL;
    int32_t consumed;
    int32_t num_things;

    AM_TRACE(0x457570);

    if (token_count < 4) {
        ShowError(s_4c5924);
        return -1;
    }

    if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, (const char *)a_4c4618) < 0)
        goto	cleanup_free;

    cevent = (struct CompoundEvent *)(uintptr_t)lib_malloc(sizeof(*cevent));
    memset(cevent, 0, sizeof(*cevent));

    if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() == 5) {
        if (str_eq(toks[tok_idx].text, s_4c4600)) {
            cevent->event_kind = 0;
            tok_idx++;
            consumed = Script_ProcessEventList((int32_t)(uintptr_t)&toks[tok_idx],
                                               token_count - tok_idx,
                                               cevent);
            if (consumed < 0) {
                ShowError(s_4c5900);
                goto	err_report_and_free;
            }
            tok_idx += consumed;
            if (tok_idx == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 5)
                goto	cleanup_free;
            if (str_eq(toks[tok_idx].text, s_4c4608)) {
                cevent->event_kind = 7;
                tok_idx++;
                if (tok_idx == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 3)
                    goto	cleanup_free;
                if (cevent->event_count == 16)
                    goto	err_too_many_butnot;
                if (Event_ParseSpecialName(toks[tok_idx].text,
                                           &cevent->event_types[cevent->event_count],
                                           &cevent->event_ids[cevent->event_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->event_count++;
                tok_idx++;
            }
        } else if (str_eq(toks[tok_idx].text, s_4c45f8)) {
            cevent->event_kind = 1;
            tok_idx++;
            consumed = Script_ProcessEventList((int32_t)(uintptr_t)&toks[tok_idx],
                                               token_count - tok_idx,
                                               cevent);
            if (consumed < 0) {
                ShowError(s_4c5900);
                goto	err_report_and_free;
            }
            tok_idx += consumed;
            if (tok_idx == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 5)
                goto	cleanup_free;
            if (str_eq(toks[tok_idx].text, s_4c4608)) {
                cevent->event_kind = 8;
                tok_idx++;
                if (tok_idx == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 3)
                    goto	cleanup_free;
                if (cevent->event_count == 16)
                    goto	err_too_many_butnot;
                if (Event_ParseSpecialName(toks[tok_idx].text,
                                           &cevent->event_types[cevent->event_count],
                                           &cevent->event_ids[cevent->event_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->event_count++;
                tok_idx++;
                if (!str_eq(toks[tok_idx].text, s_4c4610)) {
                    ShowError(s_4c58a4, toks[tok_idx].text);
                    goto	err_report_and_free;
                }
            }
        } else if (str_eq(toks[tok_idx].text, s_4c45f0)) {
            cevent->event_kind = 2;
            tok_idx++;
            consumed = Script_ProcessEventList((int32_t)(uintptr_t)&toks[tok_idx],
                                               token_count - tok_idx,
                                               cevent);
            if (consumed < 0) {
                ShowError(s_4c5900);
                goto	err_report_and_free;
            }
            tok_idx += consumed;
        } else if (str_eq(toks[tok_idx].text, s_4c45e4)) {
            cevent->event_kind = 4;
            tok_idx++;
            if (tok_idx == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 4)
                goto	cleanup_free;
            cevent->repeat_count = (int16_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)toks[tok_idx].text))->Str_AtoiNonNegative();
            tok_idx++;
            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, (const char *)a_4c45ec) < 0)
                goto	cleanup_free;
            consumed = Script_ProcessEventList((int32_t)(uintptr_t)&toks[tok_idx],
                                               token_count - tok_idx,
                                               cevent);
            if (consumed < 0) {
                ShowError(s_4c5900);
                goto	err_report_and_free;
            }
            tok_idx += consumed;
        } else if (str_eq(toks[tok_idx].text, s_4c45d4)) {
            int16_t abs_time;
            cevent->event_kind = 5;
            tok_idx++;
            if (tok_idx == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 4 &&
                ((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 7) {
                ShowError(s_4c5874);
                goto	err_report_and_free;
            }
            abs_time = (int16_t)((struct ObjUntyped *)(toks[tok_idx].text))->Str_ParseDecimalTimes10_451a00();
            cevent->repeat_count = abs_time;
            if (abs_time < 0) {
                ShowError(s_4c5844);
                goto	err_report_and_free;
            }
            tok_idx++;
        }
    } else if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() == 4) {
        cevent->event_kind = 3;
        cevent->repeat_count = (int16_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)toks[tok_idx].text))->Str_AtoiNonNegative();
        tok_idx++;
        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, (const char *)a_4c45ec) < 0)
            goto	cleanup_free;
        consumed = Script_ProcessEventList((int32_t)(uintptr_t)&toks[tok_idx],
                                           token_count - tok_idx,
                                           cevent);
        if (consumed < 0) {
            ShowError(s_4c5900);
            goto	err_report_and_free;
        }
        tok_idx += consumed;
    } else if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() == 3) {
        if (str_eq(toks[tok_idx + 1].text, s_4c45cc)) {
            cevent->event_kind = 6;
            while (tok_idx < token_count) {
                if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 3)
                    break;
                if (cevent->event_count == 16) {
                    ShowError(s_4c5824);
                    goto	err_report_and_free;
                }
                if (Event_ParseSpecialName(toks[tok_idx].text,
                                           &cevent->event_types[cevent->event_count],
                                           &cevent->event_ids[cevent->event_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->event_count++;
                tok_idx++;
                if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, s_4c45cc) < 0)
                    goto	cleanup_free;
                if (cevent->event_count == 16) {
                    ShowError(s_4c5824);
                    goto	err_report_and_free;
                }
                if (Event_ParseSpecialName(toks[tok_idx].text,
                                           &cevent->event_types[cevent->event_count],
                                           &cevent->event_ids[cevent->event_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->event_count++;
                tok_idx++;
                if (tok_idx == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 5)
                    goto	cleanup_free;
                if (str_eq(toks[tok_idx].text, (const char *)a_4c45c8))
                    tok_idx++;
            }
        } else {
            cevent->event_kind = 1;
            consumed = Script_ProcessEventList((int32_t)(uintptr_t)&toks[tok_idx],
                                               token_count - tok_idx,
                                               cevent);
            if (consumed < 0) {
                ShowError(s_4c5900);
                goto	err_report_and_free;
            }
            tok_idx += consumed;
            if (tok_idx == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 5)
                goto	cleanup_free;
            if (str_eq(toks[tok_idx].text, s_4c4608)) {
                cevent->event_kind = 8;
                tok_idx++;
                if (tok_idx == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[tok_idx].text))->Script_ClassifyToken() != 3)
                    goto	cleanup_free;
                if (cevent->event_count == 16)
                    goto	err_too_many_butnot;
                if (Event_ParseSpecialName(toks[tok_idx].text,
                                           &cevent->event_types[cevent->event_count],
                                           &cevent->event_ids[cevent->event_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->event_count++;
                tok_idx++;
            }
        }
    } else {
        ShowError(s_4c5764);
        goto	err_report_and_free;
    }

    if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, s_4c4610) < 0)
        goto	cleanup_free;

    if (tok_idx == token_count)
        goto	cleanup_free;

    if (str_eq(toks[tok_idx].text, s_4c432c)) {
        cevent->event_type = 1;
        tok_idx++;
    } else if (str_eq(toks[tok_idx].text, s_4c4320)) {
        cevent->event_type = 2;
        tok_idx++;
    }

    memset(things, 0, sizeof(things));
    consumed = GenerateThingToDoFromTokens(&toks[tok_idx], token_count - tok_idx, &things[0]);
    if (consumed < 0)
        goto	err_report_and_free;

    num_things = 1;
    tok_idx += consumed;

    while (tok_idx < token_count) {
        if (!str_eq(toks[tok_idx].text, (const char *)a_4c5008))
            break;
        if (num_things == 64) {
            ShowError(s_4c57b4, 64);
            goto	err_report_and_free;
        }
        tok_idx++;
        consumed = GenerateThingToDoFromTokens(&toks[tok_idx], token_count - tok_idx, &things[num_things]);
        if (consumed < 0) {
            ShowError(s_4c5788);
            goto	err_report_and_free;
        }
        tok_idx += consumed;
        num_things++;
    }

    cevent->count = num_things;
    cevent->entries = (struct ThingToDo *)(uintptr_t)lib_malloc(
        (uint32_t)num_things * (uint32_t)sizeof(struct ThingToDo));
    memcpy(cevent->entries, things, (size_t)num_things * sizeof(struct ThingToDo));

    cevent->next = (struct CompoundEvent *)(uintptr_t)g_69dbc8;
    g_69dbc8 = (uint32_t)(uintptr_t)cevent;
    return tok_idx;

err_too_many_butnot:
    ShowError(s_4c57f4);
    goto	err_report_and_free;

err_bad_event:
    ShowError(s_4c58d8, toks[tok_idx].text);
    goto	err_report_and_free;

err_report_and_free:
    EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);

cleanup_free:
    lib_free(cevent);
    return -1;
}

/* 0x458070 */
void EventRecords69dbc8_RegisterParticipants(void)
{
    AM_TRACE(0x458070);

    struct CompoundEvent *rec = (struct CompoundEvent *)(uintptr_t)g_69dbc8;
    int32_t i;

    while (rec != NULL) {
        if (rec->event_kind != 5) {
            for (i = 0; i < rec->event_count; i++) {
                Event_Bucket_AddEntry_44ede0(rec->event_types[i], rec->event_ids[i], (unsigned int)(Event_Process), (uint32_t)(uintptr_t)rec);
            }
        } else if (g_game->net_role != 2) {
            uint32_t id = Counter4be610_Next();
            Event_Bucket_AddEntry_44ede0(8, id, (unsigned int)(Event_Process), (uint32_t)(uintptr_t)rec);
            Event_DispatchOrQueue(8, id, 0, rec->repeat_count, 1);
        }
        rec = rec->next;
    }
}

/* 0x458100 */
void AM_FASTCALL Event_Process(int32_t type, int32_t id, uint32_t arg, struct CompoundEvent *rec)
{
    AM_TRACE(0x458100);

    char description[256];
    int32_t found = -1;
    int32_t participant_count;
    int32_t i;

    description[0] = 0;
    if (g_4fe148 != 0) {
        Event_FormatDescription(type, id, description);
    }

    participant_count = rec->event_count;
    for (i = 0; i < participant_count; i++) {
        if (rec->event_types[i] == type &&
            (rec->event_ids[i] == -1 || rec->event_ids[i] == id)) {
            found = i;
        }
    }

    if (found == -1 && rec->event_kind != 5) {
        return;
    }

    switch (rec->event_kind) {
    case 0:
        if (rec->fired_flags[found] != 0) {
            return;
        }
        rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count + 1);
        rec->fired_flags[found] = 1;
        if (rec->marked_entries_count != rec->event_count) {
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        memset(rec->fired_flags, 0, sizeof(rec->fired_flags));
        rec->marked_entries_count = 0;
        break;

    case 1:
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        break;

    case 2:
        if (found != rec->marked_entries_count) {
            return;
        }
        rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count + 1);
        if (rec->marked_entries_count != participant_count) {
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        rec->marked_entries_count = 0;
        break;

    case 3:
        if (rec->fired_flags[found] != 0) {
            return;
        }
        rec->fired_flags[found] = 1;
        rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count + 1);
        if (rec->marked_entries_count != rec->repeat_count) {
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        break;

    case 4:
        rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count + 1);
        if (rec->marked_entries_count != rec->repeat_count) {
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        break;

    case 5:
        break;

    case 6:
        if (found % 2 == 0) {
            if (rec->fired_flags[found / 2] == 0) {
                rec->fired_flags[found / 2] = 1;
                rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count + 1);
            }
            if (rec->marked_entries_count != rec->event_count / 2) {
                return;
            }
        } else {
            if (rec->fired_flags[found / 2] == 1) {
                rec->fired_flags[found / 2] = 0;
                rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count - 1);
            }
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        break;

    case 7:
        if (found == participant_count - 1) {
            rec->fired_flags[found] = 1;
            return;
        }
        if (rec->fired_flags[found] != 0) {
            return;
        }
        rec->marked_entries_count = (int32_t)((uint32_t)rec->marked_entries_count + 1);
        rec->fired_flags[found] = 1;
        if (rec->marked_entries_count != rec->event_count - 1) {
            return;
        }
        if (rec->fired_flags[rec->event_count - 1] != 0) {
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        rec->marked_entries_count = 0;
        memset(rec->fired_flags, 0, sizeof(rec->fired_flags));
        break;

    case 8:
        if (found == participant_count - 1) {
            rec->fired_flags[found] = 1;
            return;
        }
        if (rec->fired_flags[participant_count - 1] != 0) {
            return;
        }
        if (g_4fe148 != 0) {
            ((struct CompoundEvent *)(rec))->Event_FormatParticipantDescriptions();
        }
        break;

    default:
        return;
    }

    Event_RunEntriesByMode(rec, arg);
}

/* 0x4583d0 */
uint32_t CompoundEvent::Event_FormatParticipantDescriptions(void)
{
    struct CompoundEvent * ev = this;
    AM_TRACE(0x4583d0);
    uint64_t loc_60;
    int32_t i;

    for (i = 0; i < ev->event_count; i++) {
        Event_FormatDescription((uint32_t)ev->event_types[i], (int32_t)ev->event_ids[i], &loc_60);
    }
    return (uint32_t)ev->event_count;
}

/* 0x458410 */
uint32_t Nop_458410(void)
{
    AM_TRACE(0x458410);
    return 0;
}

/* 0x458420 */
void List69dbc8_FreeAll(void)
{
    AM_TRACE(0x458420);
    struct CompoundEvent *rec = (struct CompoundEvent *)(uintptr_t)g_69dbc8;
    while (rec != NULL) {
        struct CompoundEvent *next = rec->next;
        if (rec->entries != NULL) {
            lib_free(rec->entries);
        }
        lib_free(rec);
        rec = next;
    }
}

/* 0x458460 */
void StateAnimator::Obj4589d0_ApplyFrameToObject(void)
{
    struct StateAnimator * self = this;
    AM_TRACE(0x458460);

    struct MapObject *obj = self->field_0x000;
    if (self->dirty_flag == 0 && self->interpolation_flag == 0) {
        return;
    }

    int32_t frame_idx = self->frame_index;
    struct AnimFrameEvent *frames = self->frame_delay_array;
    self->dirty_flag = 0;

    struct AnimFrameEvent *cur_frame = &frames[frame_idx];
    int32_t frame_id = cur_frame->event;
    int16_t pos_x;
    int16_t pos_y;

    if (self->interpolation_flag != 0) {
        uint32_t dt = g_game->time_ms_a - self->time_ms;
        double t = (double)dt * (double)0.014925373f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }

        struct AnimFrameEvent *next_frame = &frames[self->next_frame_index];
        int32_t cur_x = cur_frame->frame_offset_x;
        int32_t dx = (int32_t)next_frame->frame_offset_x - cur_x;
        int32_t x0 = (int32_t)self->base_x + cur_x;
        pos_x = (int16_t)(int64_t)((double)dx * t + (double)x0);

        int32_t cur_y = cur_frame->frame_offset_y;
        int32_t dy = (int32_t)next_frame->frame_offset_y - cur_y;
        int32_t y0 = (int32_t)self->base_y + cur_y;
        pos_y = (int16_t)(int64_t)((double)dy * t + (double)y0);
    } else {
        if (cur_frame->wildcard != 0) {
            pos_x = (int16_t)(obj->field_0x08c + cur_frame->frame_offset_x);
            pos_y = (int16_t)(obj->position_y + cur_frame->frame_offset_y);
        } else {
            pos_x = (int16_t)(self->base_x + cur_frame->frame_offset_x);
            pos_y = (int16_t)(self->base_y + cur_frame->frame_offset_y);
        }
    }

    struct CellMask810 buf;

    if (g_4bcd04 != 0) {
        if (frame_id >= 0) {
            struct AiKeyEntry *entry = Tables4ff2c4_4feaf8_FindRecordByKey(obj->field_0x068, obj->field_0x06a, frame_id);
            ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)(uintptr_t)obj, &buf);
            uint32_t img = (uint32_t)(uintptr_t)Objects_AcquireByKey((uint32_t)(int32_t)obj->field_0x068,
                                     (uint32_t)(int32_t)obj->field_0x06a,
                                     (uint32_t)frame_id);
            if (img != 0) {
                obj->sprite_image = (struct ObjE4Image *)(uintptr_t)img;
                obj->animation_state = (int8_t)frame_id;
            } else {
                char err_buf[0x64];
                err_buf[0] = '\0';
                if (obj->string != NULL) {
                    lib_sprintf(err_buf, s_4b2840, obj->string);
                }
            }

            if (entry != NULL) {
                obj->field_0x06f = entry->cell_4e3554_increment;
                ObjE4_ForceRelinkGridCells_42d4e0(&obj->embedded_sprite, 0);
                if (entry->cell_update_steps > 0) {
                    Rec4e30ec_UpdateCells_40ce70(obj, &buf, (uint32_t)(int32_t)entry->cell_update_steps);
                } else {
                    Rec4e30ec_UpdateCells_40ce70(obj, NULL, 0);
                }
                obj->field_0x01c = entry->field_0x00a;
                obj->field_0x073 = entry->height;
                obj->cell_value_4e3564 = entry->cell_value_4e3564;
                obj->field_0x078 = entry->field_0x00f;
                obj->field_0x08c = pos_x;
                obj->position_y = pos_y;
                obj->damage_reduction = entry->damage_reduction;
            } else {
                obj->field_0x08c = pos_x;
                obj->position_y = pos_y;
                ObjE4_ForceRelinkGridCells_42d4e0(&obj->embedded_sprite, 0);
                Rec4e30ec_UpdateCells_40ce70(obj, NULL, 0);
            }
        }
    } else {
        struct ObjectAnimation *group = &g_4e3124_groups[obj->field_0x068][obj->frame_index];
        if (frame_id >= 0 && frame_id < (int32_t)group->image_count) {
            ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)(uintptr_t)obj, &buf);
            obj->animation_state = (int8_t)frame_id;
            obj->sprite_image = &group->images[frame_id];
            obj->field_0x08c = pos_x;
            obj->position_y = pos_y;
            ObjE4_ForceRelinkGridCells_42d4e0(&obj->embedded_sprite, 0);
            Rec4e30ec_UpdateCells_40ce70(obj, NULL, 0);
        }
    }

    int32_t tile_y = (int32_t)(int16_t)(pos_y >> 4);
    int32_t tile_x = (int32_t)(int16_t)(pos_x >> 4);
    obj->cell = (uint32_t)(tile_y * (int32_t)(uint32_t)g_4e368c + tile_x);
}

/* 0x458700 */
int32_t AM_FASTCALL Rec458700_FindLastIndexOfValue(struct StateAnimator *self, int32_t index, int32_t target)
{
    AM_TRACE(0x458700);
    struct AnimState *row = &self->field_0x038[index];
    int32_t result = 0;
    int32_t *values = row->target_state_index;

    if (values != NULL) {
        int32_t count = row->event_type;
        for (int32_t i = 0; i < count; i++) {
            if (values[i] == target)
                result = i;
        }
    }
    return result;
}

/* 0x458740 */
uint32_t StateAnimator::EventAction_SelectNext_458740(void)
{
    struct StateAnimator * self_ = this;
    AM_TRACE(0x458740);

    struct AnimState *ent = &self_->field_0x038[self_->row_index];
    struct EventAction *act = &ent->actions[self_->step_index];
    uint8_t kind = act->action_kind;

    if (kind <= 3) {
        int32_t sequential = 0;
        switch (kind) {
        case 0:
        case 1:
            sequential = 1;
            break;

        case 2:
            self_->table_index = act->frame_offset_y;
            self_->action_index = Rec458700_FindLastIndexOfValue(self_, act->frame_offset_y, self_->frame_index);
            break;

        case 3: {
            int32_t found = 0;
            if (act->frame_offset_y > 0) {
                int32_t i;
                for (i = 0; i < act->frame_offset_y; i++) {
                    struct EventSwitchNode *sw = &act->switch_nodes[i];
                    if (sw->event_type == 0x10 || sw->transition_index != 0) {
                        self_->table_index = sw->event_number;
                        self_->action_index = Rec458700_FindLastIndexOfValue(self_, sw->event_number, self_->frame_index);
                        found = 1;
                        break;
                    }
                }
            }
            if (!found)
                sequential = 1;
            break;
        }
        }

        if (sequential) {
            self_->table_index = self_->row_index;
            self_->action_index = self_->step_index + 1;
            if (self_->action_index == ent->event_type) {
                if (ent->loops == 1)
                    self_->action_index = 0;
                else
                    self_->action_index = ent->event_type - 1;
            }
        }
    }

    int32_t frame = self_->field_0x038[self_->table_index].actions[self_->action_index].frame_index;
    uint32_t ret;

    self_->next_frame_index = frame;
    if (self_->frame_index == frame) {
        self_->interpolation_flag = 0;
        ret = frame;
        return ret;
    }

    ret = frame * 3;
    if (self_->frame_delay_array[self_->frame_index].event ==
        self_->frame_delay_array[frame].event) {
        self_->interpolation_flag = 1;
    } else {
        self_->interpolation_flag = 0;
    }
    return ret;
}

/* 0x458880 */
uint32_t AM_FASTCALL EventAction_SetFrame_SelectNext_458880(struct StateAnimator *self, int32_t table_index, int32_t action_index)
{
    AM_TRACE(0x458880);
    int32_t previous_frame = self->frame_index;
    struct AnimState *table = self->field_0x038;
    struct EventAction *action = &table[table_index].actions[action_index];

    self->row_index = table_index;
    self->step_index = action_index;
    self->frame_index = action->frame_index;

    if (action->action_kind == 1) {
        Event_DispatchOrQueue(action->field_0x00c, (uint32_t)action->frame_offset_y,
                  self->field_0x000->object_id, 0, 0);
    }

    if (self->interpolation_flag != 0 || self->frame_index != previous_frame)
        self->dirty_flag = 1;
    else
        self->dirty_flag = 0;

    return ((struct StateAnimator *)(self))->EventAction_SelectNext_458740();
}

/* 0x4588f0 */
uint32_t StateAnimator::EventAction_ResetAndSelectNext_4588f0(void)
{
    struct StateAnimator * self_ = this;
    struct AnimState *ent;
    uint32_t action_index;

    AM_TRACE(0x4588f0);
    self_->row_index = 0;
    action_index = (uint32_t)Rec458700_FindLastIndexOfValue(self_, 0, -1);
    self_->step_index = (int32_t)action_index;
    ent = &self_->field_0x038[self_->row_index];
    self_->frame_index = ent->actions[action_index].frame_index;
    ((struct StateAnimator *)(self_))->EventAction_SelectNext_458740();
    self_->dirty_flag = 0;
    self_->time_ms = g_game->time_ms_a;
    return (uint32_t)(uintptr_t)g_game;
}

/* 0x458940 */
void StateAnimator::Obj4589d0_AdvanceFramesEvery67msAndApply_458940(void)
{
    struct StateAnimator * self = this;
    AM_TRACE(0x458940);

    if (self->enabled == 0) {
        return;
    }

    self->field_0x000->field_0x070 |= 0x40;

    if (self->time_ms == 0) {
        self->time_ms = g_game->time_ms_a - 0x43;
    }

    if ((int32_t)(g_game->time_ms_a - self->time_ms) > 0x43) {
        do {
            EventAction_SetFrame_SelectNext_458880(self, self->table_index, self->action_index);
            self->time_ms += 0x43;
        } while ((int32_t)(g_game->time_ms_a - self->time_ms) > 0x43);
        ((struct StateAnimator *)(self))->Obj4589d0_ApplyFrameToObject();
        return;
    }

    if (self->interpolation_flag != 0 || self->dirty_flag != 0) {
        ((struct StateAnimator *)(self))->Obj4589d0_ApplyFrameToObject();
    }
}

/* 0x4589d0 */
uint32_t AM_FASTCALL EventAction_RunMatchingRowEntries_4589d0(struct StateAnimator *self, int32_t event, int32_t qualifier)
{
    uint32_t incoming_eax;

#ifdef _MSC_VER
    __asm mov incoming_eax, eax
#else
    __asm__ volatile("" : "=a"(incoming_eax));
#endif
    AM_TRACE(0x4589d0);

    if (self->enabled == 0)
        return incoming_eax & 0xffffff00u;

    const struct AnimState *row = &self->field_0x038[self->row_index];
    int32_t count = row->event_entry_count;
    if (count <= 0)
        return (uint32_t)count;

    int32_t index = 0;
    do {
        const struct AnimEvent *entry = &row->event_entries[index];
        if (entry->event_id == event &&
            (entry->qualifier == -1 || entry->qualifier == qualifier)) {
            if (entry->event_number >= 0)
                Event_DispatchOrQueue(entry->event_dispatcher, entry->event_number,
                          self->field_0x000->object_id, 0, 0);

            if (entry->field_0x008 >= 0) {
                int32_t result = Rec458700_FindLastIndexOfValue((struct StateAnimator *)(uintptr_t)self,
                                          entry->field_0x008, self->frame_index);
                EventAction_SetFrame_SelectNext_458880(self, entry->field_0x008, result);
                self->time_ms = g_game->time_ms_a;
            }
        }
        ++index;
    } while (index < row->event_entry_count);

    return (uint32_t)index;
}

/* 0x458a80 */
void AM_FASTCALL Obj4589d0_RunActionOnDamageCrossing_458a80(struct StateAnimator *self, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x458a80);

    if (self->enabled == 0)
        return;

    int32_t count = self->damage_trigger_count;
    if (count <= 0)
        return;

    int32_t i = 0;
    do {
        if (arg_2 > self->damage_triggers[i] && arg_3 <= self->damage_triggers[i])
            EventAction_RunMatchingRowEntries_4589d0(self, 0xf, 0);
        i++;
    } while (i < self->damage_trigger_count);
}

/* 0x458ad0 */
uint32_t AM_FASTCALL EventAction_RunMatchingRowEntries_Thunk_458ad0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
  AM_TRACE(0x458ad0);
  return EventAction_RunMatchingRowEntries_4589d0((struct StateAnimator *)(uintptr_t)arg_4,
      (int32_t)arg_1, (int32_t)arg_2);
}

/* 0x458af0 */
uint32_t AM_STDCALL EventSwitchNode_Callback_458af0(uint32_t arg_1, struct EventSwitchNode *arg_2)
{
    (void)arg_1;

    AM_TRACE(0x458af0);
    arg_2->transition_index = 1;
    return (uint32_t)(uintptr_t)arg_2;
}

/* 0x458b00 */
uint32_t List69a53c_ForEachNode(void)
{
    AM_TRACE(0x458b00);
    struct ArmyItem *item = (struct ArmyItem *)(g_generatedEventListHead);
    while (item != NULL) {
        ((struct StateAnimator *)(item))->Obj4589d0_AdvanceFramesEvery67msAndApply_458940();
        item = (struct ArmyItem *)(item->field_0x044);
    }
    return 0;
}

/* 0x458b20 */
uint32_t StateAnimator::Obj_SetField10FromField0Field8c_458b20(void)
{
    struct StateAnimator * self = this;
    AM_TRACE(0x458b20);
    if (self != NULL) {
        self->field_0x010 = self->field_0x000->placed_position;
    }
    return 0;
}

/* 0x458b30 */
void MapObject::Obj_ClearByte4_458b30(void)
{
    struct MapObject * rec = this;
    AM_TRACE(0x458b30);
    if (rec != 0) {
        *(uint8_t *)&rec->point_x = 0;
    }
}

static int names_equal(const char *left, const char *right)
{
    for (;;) {
        char byte = *left++;
        if (byte != *right++)
            return 0;
        if (byte == '\0')
            return 1;
    }
}

/* 0x458b40 */
int32_t AM_FASTCALL EventName_FindOrAdd(struct EventNameEntry *table, struct EventNameCount *count, const char *name)
{
    AM_TRACE(0x458b40);

    if (names_equal(name, a_4b46e8))
        return -1;

    int32_t entries = count->count;
    for (int32_t index = 0; index < entries; ++index) {
        if (names_equal(table[index].name, name))
            return index;
    }

    uint32_t offset = (uint32_t)entries * sizeof(*table);
    struct EventNameEntry *entry = (struct EventNameEntry *)((uintptr_t)table + offset);
    lib_sprintf(entry->name, a_4b2840, name);

    int32_t result = count->count;
    count->count = (int32_t)((uint32_t)result + 1u);
    return result;
}

static int str_eq_458c10(const char *left, const char *right)
{
    while (*left == *right) {
        if (*left == '\0')
            return 1;
        ++left;
        ++right;
    }
    return 0;
}

/* 0x458c10 */
uint32_t AM_FASTCALL Event_ParseGoStopDone(char *arg_1, int32_t *arg_2, int32_t *arg_3, uint32_t arg_4)
{
    AM_TRACE(0x458c10);

    if (arg_1 == 0 || *arg_1 == '\0')
        return (uint32_t)-1;

    if (str_eq_458c10(arg_1, (const char *)a_4c4344)) {
        *arg_2 = 11;
        *arg_3 = (int32_t)arg_4;
        return 1;
    }

    if (str_eq_458c10(arg_1, s_4c433c)) {
        *arg_2 = 12;
        *arg_3 = (int32_t)arg_4;
        return 1;
    }

    if (str_eq_458c10(arg_1, s_4c4334)) {
        *arg_2 = 11;
        *arg_3 = (int32_t)arg_4;
        return 1;
    }

    return (uint32_t)Event_ParseSpecialName(arg_1, arg_2, arg_3);
}

#define TOK(idx) (tokens + ((uint32_t)(idx) << 5))

/* 0x458d30 */
int32_t AM_FASTCALL GenerateEventFromToken(char *tokens, int32_t token_count, struct MapObject *obj)
{
    struct EventNameEntry state_names[128];
    struct AnimFrameEvent frames[0x400];
    struct AnimState states[128];
    struct AnimEvent state_events[16];
    struct EventAction state_frames[0x400];
    int32_t frame_delays[0x400];
    struct EventSwitchNode switch_nodes[16];
    union {
        char description[0x64];
        int32_t damage_triggers[16];
    } scratch;

    struct EventNameCount num_state_names;
    int32_t tok_idx;
    tok_idx = 0;
    int32_t num_frames;
    num_frames = 0;
    int32_t num_states_defined;
    num_states_defined = 0;
    int32_t num_damage_triggers;
    num_damage_triggers = 0;
    int32_t last_trigger_frame;
    last_trigger_frame = -1;
    int32_t has_frames_section;
    has_frames_section = 0;
    struct StateAnimator *sobj;

    AM_TRACE(0x458d30);

    num_state_names.count = 0;

    if (obj->item_number == 0) {
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Table699bf8_AppendEntry() < 0) {
            ShowError(s_4c5c00);
            return -1;
        }
    }

    memset(state_names, 0, sizeof(state_names));
    memset(frames, 0, sizeof(frames));
    sobj = (struct StateAnimator *)(uintptr_t)lib_malloc(sizeof(*sobj));
    memset(sobj, 0, sizeof(*sobj));
    memset(states, 0, sizeof(states));

    sobj->field_0x010 = obj->placed_position;

    if (tok_idx == token_count)
        goto	cleanup;

    if (str_eq(TOK(tok_idx), s_4c5bf8)) {
        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, s_4c5bf8) < 0)
            goto	cleanup;
        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;

        while (tok_idx < token_count) {
            if (str_eq(TOK(tok_idx), (const char *)a_4c5bf4))
                break;
            if (tok_idx == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                goto	cleanup;

            if ((int32_t)lib_atoi((uint32_t)(uintptr_t)TOK(tok_idx)) != num_frames) {
                ShowError(s_4c595c);
                EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                goto	cleanup;
            }

            tok_idx++;
            if (tok_idx == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                goto	cleanup;

            frames[num_frames].event = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(tok_idx)))->Str_AtoiNonNegative();
            tok_idx++;
            if (tok_idx == token_count)
                goto	cleanup;

            if (str_eq(TOK(tok_idx), (const char *)a_4c500c)) {
                tok_idx++;
                if (tok_idx == token_count)
                    goto	cleanup;
                if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                    goto	cleanup;

                frames[num_frames].frame_offset_x = (int16_t)lib_atoi((uint32_t)(uintptr_t)TOK(tok_idx));
                tok_idx++;
                if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5008) < 0)
                    goto	cleanup;
                if (tok_idx == token_count)
                    goto	cleanup;
                if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                    goto	cleanup;

                frames[num_frames].frame_offset_y = (int16_t)lib_atoi((uint32_t)(uintptr_t)TOK(tok_idx));
                tok_idx++;
                if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5004) < 0)
                    goto	cleanup;
            }

            if (tok_idx == token_count)
                goto	cleanup;

            if (str_eq(TOK(tok_idx), (const char *)a_4c5bf0)) {
                tok_idx++;
                frames[num_frames].wildcard = 1;
            }

            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
                goto	cleanup;

            num_frames++;
        }

        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5bf4) < 0)
            goto	cleanup;
        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;
        has_frames_section = 1;
    } else {
        for (int32_t i = 0; i < 0x400; ++i)
            frames[i].event = i;
    }

    while (tok_idx < token_count) {
        if (!str_eq(TOK(tok_idx), s_4c5be8))
            break;

        tok_idx++;
        if (tok_idx == token_count)
            goto	cleanup;
        if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 3)
            goto	cleanup;

        int32_t state_idx;
        state_idx = EventName_FindOrAdd(state_names, &num_state_names, TOK(tok_idx));
        if (state_idx < 0) {
            ShowError(s_4c5ba8);
            EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
            goto	cleanup;
        }
        if (state_idx >= 0x80) {
            ShowError(s_4c5b88);
            EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
            goto	cleanup;
        }

        tok_idx++;
        if (tok_idx == token_count)
            goto	cleanup;

        if (str_eq(TOK(tok_idx), s_4c5be0)) {
            tok_idx++;
            states[state_idx].loops = 1;
        }

        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;

        memset(state_events, 0, sizeof(state_events));
        int32_t num_state_events;
        num_state_events = 0;

        while (tok_idx < token_count) {
            if (!str_eq(TOK(tok_idx), s_4c5bd8))
                break;

            if (num_state_events == 0x10) {
                ShowError(s_4c5b58);
                EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                goto	cleanup;
            }

            tok_idx++;
            if (tok_idx == token_count)
                goto	cleanup;

            if (str_eq(TOK(tok_idx), s_4b3984)) {
                tok_idx++;
                state_events[num_state_events].event_id = 0xf;
                state_events[num_state_events].qualifier = 0;
            } else {
                int32_t consumed;
                consumed = (int32_t)Event_ParseGoStopDone(
                    TOK(tok_idx),
                    &state_events[num_state_events].event_id,
                    &state_events[num_state_events].qualifier,
                    obj->item_number);
                if (consumed < 0) {
                    ShowError(s_4c5b38);
                    EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                    goto	cleanup;
                }
                tok_idx += consumed;
            }

            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c500c) < 0)
                goto	cleanup;
            if (tok_idx == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 3)
                goto	cleanup;

            state_events[num_state_events].field_0x008 = EventName_FindOrAdd(state_names, &num_state_names, TOK(tok_idx));
            tok_idx++;
            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5008) < 0)
                goto	cleanup;
            if (tok_idx == token_count)
                goto	cleanup;

            if (str_eq(TOK(tok_idx), (const char *)a_4b46e8)) {
                tok_idx++;
                state_events[num_state_events].event_number = -1;
            } else {
                int32_t consumed;
                consumed = (int32_t)Event_ParseGoStopDone(
                    TOK(tok_idx),
                    &state_events[num_state_events].event_dispatcher,
                    &state_events[num_state_events].event_number,
                    obj->item_number);
                if (consumed < 0) {
                    ShowError(s_4c5b38);
                    EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                    goto	cleanup;
                }
                tok_idx += consumed;
            }

            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5004) < 0)
                goto	cleanup;
            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
                goto	cleanup;

            num_state_events++;
        }

        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, s_4c5bd0) < 0)
            goto	cleanup;

        memset(state_frames, 0, sizeof(state_frames));
        int32_t num_state_frames;
        num_state_frames = 0;
        int32_t has_delays;
        has_delays = 0;
        for (int32_t i = 0; i < 0x400; ++i)
            frame_delays[i] = -1000;

        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;

        while (tok_idx < token_count) {
            if (str_eq(TOK(tok_idx), (const char *)a_4c5bf4))
                break;

            if (num_state_frames == 0x400) {
                ShowError(s_4c5b18, 0x3ff);
                EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                goto	cleanup;
            }

            if (str_eq(TOK(tok_idx), (const char *)a_4c500c)) {
                tok_idx++;
                has_delays = 1;
                if (tok_idx == token_count)
                    goto	cleanup;
                if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                    goto	cleanup;

                frame_delays[num_state_frames] = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(tok_idx)))->Str_AtoiNonNegative();
                tok_idx++;
                if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5004) < 0)
                    goto	cleanup;
            }

            if (tok_idx == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                goto	cleanup;

            int32_t fnum;
            fnum = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(tok_idx)))->Str_AtoiNonNegative();
            state_frames[num_state_frames].frame_index = fnum;
            if (fnum >= num_frames) {
                if (has_frames_section != 0) {
                    ShowError(s_4c5af4, fnum);
                    EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                    goto	cleanup;
                }
                num_frames = fnum + 1;
            }

            tok_idx++;
            if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() == 5) {
                if (str_eq(TOK(tok_idx), s_4c4594)) {
                    tok_idx++;
                    state_frames[num_state_frames].action_kind = 2;
                    if (tok_idx == token_count)
                        goto	cleanup;
                    if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 3)
                        goto	cleanup;

                    state_frames[num_state_frames].frame_offset_y = EventName_FindOrAdd(state_names, &num_state_names, TOK(tok_idx));
                    tok_idx++;
                } else if (str_eq(TOK(tok_idx), s_4c45c0)) {
                    tok_idx++;
                    last_trigger_frame = num_state_frames;
                    state_frames[num_state_frames].action_kind = 1;
                    if (tok_idx == token_count)
                        goto	cleanup;

                    int32_t consumed;
                    consumed = (int32_t)Event_ParseGoStopDone(
                        TOK(tok_idx),
                        &state_frames[num_state_frames].field_0x00c,
                        &state_frames[num_state_frames].frame_offset_y,
                        obj->item_number);
                    if (consumed < 0) {
                        ShowError(s_4c5ad0);
                        EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                        goto	cleanup;
                    }
                    tok_idx += consumed;
                } else if (str_eq(TOK(tok_idx), s_4c449c)) {
                    memset(switch_nodes, 0, sizeof(switch_nodes));
                    int32_t num_switch_nodes;
                    num_switch_nodes = 0;
                    tok_idx++;
                    if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
                        goto	cleanup;
                    if (tok_idx == token_count)
                        goto	cleanup;
                    if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 3)
                        goto	cleanup;

                    while (!str_eq(TOK(tok_idx), (const char *)a_4c5bf4)) {
                        if (num_switch_nodes == 0x10) {
                            ShowError(s_4c5aac);
                            EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                            goto	cleanup;
                        }
                        if (tok_idx == token_count)
                            goto	cleanup;

                        if (str_eq(TOK(tok_idx), s_4c5bc8)) {
                            switch_nodes[num_switch_nodes].event_type = 0x10;
                            tok_idx++;
                        } else {
                            int32_t consumed;
                            consumed = (int32_t)Event_ParseGoStopDone(
                                TOK(tok_idx),
                                &switch_nodes[num_switch_nodes].event_type,
                                &switch_nodes[num_switch_nodes].wildcard,
                                obj->item_number);
                            if (consumed < 0) {
                                ShowError(s_4c5a78);
                                EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                                goto	cleanup;
                            }
                            tok_idx += consumed;
                        }

                        if (tok_idx == token_count)
                            goto	cleanup;
                        if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 3)
                            goto	cleanup;

                        switch_nodes[num_switch_nodes].event_number = EventName_FindOrAdd(state_names, &num_state_names, TOK(tok_idx));
                        tok_idx++;
                        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
                            goto	cleanup;

                        num_switch_nodes++;
                        if (tok_idx == token_count)
                            goto	cleanup;
                        if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 3)
                            goto	cleanup;
                    }

                    if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5bf4) < 0)
                        goto	cleanup;

                    state_frames[num_state_frames].action_kind = 3;
                    state_frames[num_state_frames].frame_offset_y = num_switch_nodes;
                    uint32_t sw_size;
                    sw_size = (uint32_t)num_switch_nodes << 4;
                    struct EventSwitchNode * sw_copy;
                    sw_copy = (struct EventSwitchNode *)(uintptr_t)lib_malloc(sw_size);
                    state_frames[num_state_frames].switch_nodes = sw_copy;
                    memcpy(sw_copy, switch_nodes, sw_size);
                } else {
                    ShowError(s_4c5a58, TOK(tok_idx));
                    EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                    goto	cleanup;
                }
            }

            if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
                goto	cleanup;

            num_state_frames++;
        }

        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c5bf4) < 0)
            goto	cleanup;
        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;

        if (num_state_frames == last_trigger_frame + 1) {
            uint32_t evt_type;
            int32_t evt_param;
            if (last_trigger_frame >= 0) {
                evt_type = (uint32_t)state_frames[last_trigger_frame].field_0x00c;
                evt_param = state_frames[last_trigger_frame].frame_offset_y;
            } else {
                evt_param = frames[0x3ff].event;
                memcpy(&evt_type, &frames[0x3ff].wildcard, sizeof(evt_type));
            }
            Event_FormatDescription(evt_type, evt_param, scratch.description);
        }

        if (num_state_frames < 1) {
            ShowError(s_4c5a30);
            EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
            goto	cleanup;
        }

        states[state_idx].event_type = num_state_frames;
        uint32_t actions_size;
        actions_size = (uint32_t)num_state_frames * sizeof(struct EventAction);
        struct EventAction * actions_copy;
        actions_copy = (struct EventAction *)(uintptr_t)lib_malloc(actions_size);
        states[state_idx].actions = actions_copy;
        memcpy(actions_copy, state_frames, actions_size);

        if (has_delays != 0) {
            uint32_t delays_size;
            delays_size = (uint32_t)num_state_frames * sizeof(int32_t);
            int32_t * delays_copy;
            delays_copy = (int32_t *)(uintptr_t)lib_malloc(delays_size);
            memcpy(delays_copy, frame_delays, delays_size);
            states[state_idx].target_state_index = delays_copy;
        }

        if (num_state_events > 0) {
            states[state_idx].event_entry_count = num_state_events;
            uint32_t events_size;
            events_size = (uint32_t)num_state_events * sizeof(struct AnimEvent);
            struct AnimEvent * events_copy;
            events_copy = (struct AnimEvent *)(uintptr_t)lib_malloc(events_size);
            states[state_idx].event_entries = events_copy;
            memcpy(events_copy, state_events, events_size);
        }

        num_states_defined++;
    }

    if (num_states_defined < 1) {
        ShowError(s_4c59fc);
        EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
        goto	cleanup;
    }

    if (num_state_names.count != num_states_defined) {
        ShowError(s_4c59cc);
        EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
        goto	cleanup;
    }

    if (tok_idx < token_count && str_eq(TOK(tok_idx), s_4c59bc)) {
        tok_idx++;
        while (tok_idx < token_count) {
            if (((struct ObjUntyped *)(TOK(tok_idx)))->Script_ClassifyToken() != 4)
                break;
            if (num_damage_triggers == 0x10) {
                ShowError(s_4c5994);
                EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, tok_idx);
                goto	cleanup;
            }
            int32_t val_tok;
            val_tok = tok_idx;
            tok_idx++;
            scratch.damage_triggers[num_damage_triggers++] = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(val_tok)))->Str_AtoiNonNegative();
        }

        sobj->damage_trigger_count = num_damage_triggers;
        uint32_t dt_size;
        dt_size = (uint32_t)num_damage_triggers * sizeof(int32_t);
        int32_t * dt_copy;
        dt_copy = (int32_t *)(uintptr_t)lib_malloc(dt_size);
        sobj->damage_triggers = dt_copy;
        memcpy(dt_copy, scratch.damage_triggers, dt_size);

        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;
    }

    if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, s_4c5988) < 0)
        goto	cleanup;

    if (tok_idx != token_count) {
        if ((int32_t)Script_ExpectToken(tokens, token_count, &tok_idx, a_4c4a00) < 0)
            goto	cleanup;
    }

    sobj->field_0x000 = obj;
    obj->field_0x0c4_sobj = sobj;

    sobj->state_count = num_states_defined;
    uint32_t states_size;
    states_size = (uint32_t)num_states_defined * sizeof(struct AnimState);
    struct AnimState * states_copy;
    states_copy = (struct AnimState *)(uintptr_t)lib_malloc(states_size);
    sobj->field_0x038 = states_copy;
    memcpy(states_copy, states, states_size);

    sobj->action_array = num_frames;
    uint32_t frames_size;
    frames_size = (uint32_t)num_frames * sizeof(struct AnimFrameEvent);
    struct AnimFrameEvent * frames_copy;
    frames_copy = (struct AnimFrameEvent *)(uintptr_t)lib_malloc(frames_size);
    sobj->frame_delay_array = frames_copy;
    memcpy(frames_copy, frames, frames_size);

    sobj->next = (struct StateAnimator *)(uintptr_t)g_generatedEventListHead;
    g_generatedEventListHead = (uint32_t)(uintptr_t)sobj;
    ((struct StateAnimator *)(sobj))->EventAction_ResetAndSelectNext_4588f0();
    return tok_idx;

cleanup:
    if (sobj->frame_delay_array != NULL)
        lib_free(sobj->frame_delay_array);
    if (sobj->field_0x038 != NULL)
        lib_free(sobj->field_0x038);
    if (sobj->damage_triggers != NULL)
        lib_free(sobj->damage_triggers);

    for (int32_t i = 0; i < num_states_defined; ++i) {
        if (states[i].actions != NULL) {
            int32_t n;
            n = states[i].event_type;
            for (int32_t j = 0; j < n; ++j) {
                if (states[i].actions[j].switch_nodes != NULL)
                    lib_free(states[i].actions[j].switch_nodes);
            }
            lib_free(states[i].actions);
        }
        if (states[i].target_state_index != NULL)
            lib_free(states[i].target_state_index);
        if (states[i].event_entries != NULL)
            lib_free(states[i].event_entries);
    }

    return -1;
}

/* 0x459ff0 */
int32_t AM_FASTCALL SOBJ_GenerateFromTokensInternal(char *tokens, int32_t count)
{
  struct ScriptToken *toks = (struct ScriptToken *)tokens;
  int32_t idx = 0;
  int32_t r;
  AM_TRACE(0x459ff0);

  if ((int32_t)Script_ExpectToken(tokens, count, &idx, s_4c44a4) < 0 || idx == count)
    return -1;

  if (((struct ObjUntyped *)(toks[idx].text))->Script_ClassifyToken() == 3) {
    int32_t name = ((struct ObjUntyped *)(toks[idx].text))->Event_ParseName();
    struct MapObject *item;
    if (name < 0) {
      ShowError(s_4c5d54, toks[idx].text);
      EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, idx);
      return -1;
    }
    idx++;
    if ((int32_t)Script_ExpectToken(tokens, count, &idx, (const char *)a_4c4a00) < 0)
      return -1;
    item = (struct MapObject *)(uintptr_t)((struct ObjUntyped *)(name))->Table699bf4_GetByIndex();
    if (item == 0) {
      ShowError(s_4c5d24, toks[idx].text);
      EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, idx);
      return -1;
    }
    if ((int32_t)(((int32_t)item->object_id >> 22) & 0xf) - 1 < 6) {
      ShowError(s_4c5cdc, toks[idx].text);
      EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, idx);
      return -1;
    }
    r = GenerateEventFromToken(toks[idx].text, count - idx, item);
    if (r < 0) {
      ShowError(s_4c5cb0);
      EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, idx);
      return -1;
    }
    return r + idx;
  } else {
    char *cls;
    int32_t kind;
    int32_t g;
    int32_t found = -1;
    const char *const *tab;
    const char *const *end = (const char *const *)s_4c4158;
    if ((int32_t)Script_ExpectToken(tokens, count, &idx, s_4c4348) < 0 || idx == count)
      return -1;
    if (((struct ObjUntyped *)(toks[idx].text))->Script_ClassifyToken() != 3)
      return -1;
    cls = toks[idx].text;
    idx++;
    if (idx == count)
      return -1;
    if (((struct ObjUntyped *)(toks[idx].text))->Script_ClassifyToken() != 4)
      return -1;
    kind = ((struct ObjUntyped *)((uint32_t)(uintptr_t)toks[idx].text))->Str_AtoiNonNegative();
    idx++;
    if ((int32_t)Script_ExpectToken(tokens, count, &idx, (const char *)a_4c4a00) < 0)
      return -1;
    g = 0;
    for (tab = (const char *const *)a_4c40f0; tab < end; tab++, g++) {
      if (strcmp(cls, *tab) == 0)
        break;
    }
    if (tab >= end) {
      ShowError(s_4c5c78, cls);
      return -1;
    }
    if (g_4e318c_counts[g] > 0) {
      int32_t i = 0;
      do {
        struct MapObject *rec = &g_4e31c0_groups[g][i];
        if (rec->field_0x06a == kind) {
          found = GenerateEventFromToken(toks[idx].text, count - idx, rec);
          if (found < 0) {
            ShowError(s_4c5cb0);
            EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, idx);
            return -1;
          }
        }
        i++;
      } while (i < g_4e318c_counts[g]);
    }
    if (found == -1) {
      struct MapObject dummy;
      memset(&dummy, 0, sizeof(dummy));
      found = GenerateEventFromToken(toks[idx].text, count - idx, &dummy);
      if (found < 0) {
        ShowError(s_4c5c28);
        EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, idx);
        return -1;
      }
    }
    return found + idx;
  }
}

/* 0x45a2d0 */
uint32_t List69a53c_AddEventBucketEntries(void)
{
    AM_TRACE(0x45a2d0);

    struct StateAnimator *obj = (struct StateAnimator *)g_generatedEventListHead;

    while (obj != NULL) {
        obj->enabled = 1;

        for (int32_t i = 0; i < obj->state_count; i++) {
            for (int32_t j = 0; j < obj->field_0x038[i].event_entry_count; j++) {
                struct AnimEvent *e = &obj->field_0x038[i].event_entries[j];

                if (e->event_id != 0xf) {
                    Event_Bucket_AddEntry_44ede0(e->event_id, e->qualifier,
                              (uint32_t)(uintptr_t)EventAction_RunMatchingRowEntries_Thunk_458ad0,
                              (uint32_t)(uintptr_t)obj);
                }
            }

            for (int32_t k = 0; k < obj->field_0x038[i].event_type; k++) {
                struct EventAction *act = &obj->field_0x038[i].actions[k];

                if (act->action_kind == 3 && act->frame_offset_y > 0) {
                    for (int32_t m = 0; m < act->frame_offset_y; m++) {
                        struct EventSwitchNode *sw = &act->switch_nodes[m];

                        if (sw->event_type != 0x10) {
                            Event_Bucket_AddEntry_44ede0(sw->event_type, sw->wildcard,
                                      (uint32_t)(uintptr_t)EventSwitchNode_Callback_458af0,
                                      (uint32_t)(uintptr_t)sw);
                        }
                    }
                }
            }
        }

        obj = obj->next;
    }

    return 0;
}

/* 0x45a3f0 */
uint32_t ObjUntyped::fn_45a3f0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45a3f0);
    (void)arg_1;

    uint8_t gate = g_4fe148;
    if (gate == 0) {
        return gate;
    }

    uint32_t result = gate;
    const struct StateAnimator *node = (const struct StateAnimator *)(uintptr_t)g_generatedEventListHead;
    for (; node != NULL; node = node->next) {
        for (int32_t count = node->state_count; count > 0; --count) {
        }
        result = (uint32_t)node->damage_trigger_count;
    }
    return result;
}

/* 0x45a430 */
void List69a53c_FreeAll(void)
{
    AM_TRACE(0x45a430);

    struct StateAnimator *obj = (struct StateAnimator *)g_generatedEventListHead;
    if (obj != NULL) {
        do {
            struct StateAnimator *next = obj->next;

            if (obj->damage_triggers != NULL) {
                lib_free(obj->damage_triggers);
            }

            for (int32_t i = 0; i < obj->state_count; i++) {
                struct AnimState *st = &obj->field_0x038[i];

                if (st->actions != NULL) {
                    for (int32_t j = 0; j < st->event_type; j++) {
                        if (st->actions[j].switch_nodes != NULL) {
                            lib_free(st->actions[j].switch_nodes);
                        }
                    }
                    lib_free(st->actions);
                }

                if (st->target_state_index != NULL) {
                    lib_free(st->target_state_index);
                }

                if (st->event_entries != NULL) {
                    lib_free(st->event_entries);
                }
            }

            if (obj->field_0x038 != NULL) {
                lib_free(obj->field_0x038);
            }

            if (obj->frame_delay_array != NULL) {
                lib_free(obj->frame_delay_array);
            }

            obj->field_0x000->object = 0;

            lib_free(obj);

            obj = next;
        } while (obj != NULL);
    }

    g_generatedEventListHead = 0;
}

/* 0x45a550 */
uint32_t ObjUntyped::Script_ParseSOBJList(void)
{
    uint32_t src = (uint32_t)this;
  struct ScriptToken *toks;
  int32_t tokens_read;
  int32_t edi = 0;
  AM_TRACE(0x45a550);

  toks = (struct ScriptToken *)(uintptr_t)lib_malloc(0x100000);
  tokens_read = ParseTokens((const char *)(uintptr_t)src, (char *)toks, 0x8000);
  if (tokens_read <= 0) {
    lib_free(toks);
    return 0;
  }

  for (;;) {
    const unsigned char *a = (const unsigned char *)toks[edi].text;
    const unsigned char *b = (const unsigned char *)s_4c44a4;
    int32_t i = 0;
    int32_t cmp = 0;
    int32_t result;

    for (;;) {
      if (a[i] != b[i]) {
        cmp = (a[i] < b[i]) ? -1 : 1;
        break;
      }
      if (a[i] == 0) {
        cmp = 0;
        break;
      }
      i++;
    }

    if (cmp != 0) {
      ShowError(s_4c5d80, toks[edi].text);
      EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)toks, edi);
      lib_free(toks);
      return (uint32_t)-1;
    }

    result = SOBJ_GenerateFromTokensInternal(toks[edi].text, tokens_read - edi);
    if (result < 0) {
      ShowError(s_4c5da0);
      EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)toks, edi);
      lib_free(toks);
      return (uint32_t)-1;
    }
    edi += result;
    if (edi >= tokens_read) {
      lib_free(toks);
      return 0;
    }
  }
}

/* 0x45a640 */
int32_t AM_FASTCALL Script_ParsePadsAndEvents(char *text)
{
    AM_TRACE(0x45a640);
    char tokens[0x1000][32];
    int32_t count;
    count = Script_Tokenize(text, tokens, 0x1000);
    if (count <= 0) {
        return 0;
    }

    int32_t i;
    i = 0;
    while (i < count) {
        if (strcmp(tokens[i], (const char *)a_4c4508) == 0) {
            int32_t consumed;
            consumed = Script_ParsePad(tokens[i], count - i);
            if (consumed < 0) {
                ShowError(s_4c5df8);
                goto	parse_error;
            }
            i += consumed;
        } else if (strcmp(tokens[i], (const char *)a_4c4618) == 0) {
            int32_t consumed;
            consumed = Script_ParseCompoundEvent(tokens[i], count - i);
            if (consumed < 0) {
                ShowError(s_4c5dc8);
                goto	parse_error;
            }
            i += consumed;
        } else {
            ShowError(s_4c5d80, tokens[i]);
            goto	parse_error;
        }
    }

    return 0;

parse_error:
    EdxMinus15FloorZeroPlus1_453110((uint32_t)(uintptr_t)tokens, i);
    return -1;
}

/* 0x45a770 */
uint32_t AM_STDCALL Nop_Ret8_45a770(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45a770);
    return 0x8;
}

/* 0x45a780 */
uint32_t AM_STDCALL Nop_Ret8_45a780(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45a780);
    return 0x8;
}

/* 0x45a790 */
uint32_t ObjUntyped::Game_InitScriptEvents_45a790(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45a790);
    int32_t section;
    int32_t result;

    State69dbcc_FreeAllListsAndBuffers();
    Block699a40_Clear();
    Table699278_InitSequentialIds();
    Array6a45d0_ResetAllTables();

    memset(a_69a540, 0, 0x5a0 * 4);
    memset(a_69a3f8, 0, 0x50 * 4);
    memset(a_699ff8, 0, 0x100 * 4);

    g_69dbc0 = 0;
    g_tokenCount = 0;
    g_69dbc8 = 0;
    g_generatedEventListHead = 0;

    section = ((struct ObjUntyped *)(arg_1))->JoinTextFiles_FreePrevious_40dab0();
    if (section != 0) {
        result = (int32_t)Script_ParsePadsAndEvents((char *)section);
        if (result < 0)
            return (uint32_t)result;
    }

    if (g_game->net_role == 0) {
        section = ((struct ObjUntyped *)(arg_1))->ObjHeader_LoadAndFreeReplaced();
        if (section != 0) {
            result = (int32_t)((struct ObjUntyped *)((uint32_t)section))->Script_ParseSOBJList();
            if (result < 0)
                return (uint32_t)result;
        }
    }

    if (g_4fe148 != 0) {
        Nop_45ba70();
        Nop_458410();
    }

    Event_Bucket_AddEntry_44ede0(1, -1, (uint32_t)Nop_Ret8_45a770, 0);
    Event_Bucket_AddEntry_44ede0(2, -1, (uint32_t)Nop_Ret8_45a780, 0);
    Event_Bucket_AddEntry_44ede0(8, (int32_t)((struct ObjUntyped *)((void *)s_4b4178))->ValidateEventName(), (uint32_t)Game_SetField7cFromObj4b4188_4520d0, 0);
    Event_Bucket_AddEntry_44ede0(8, (int32_t)((struct ObjUntyped *)((void *)s_4b4170))->ValidateEventName(), (uint32_t)Game_SetArray218Index_452130, 0);
    Event_Bucket_AddEntry_44ede0(8, (int32_t)((struct ObjUntyped *)((void *)s_4b4164))->ValidateEventName(), (uint32_t)Game_SetField7cToArray218Index2_4521a0, 0);
    Event_Bucket_AddEntry_44ede0(8, (int32_t)((struct ObjUntyped *)((void *)s_4b4158))->ValidateEventName(), (uint32_t)Game_SetField7cToArray218Index3_4521f0, 0);

    g_scriptEventsInitialized = 1;

    Clear_g_699a3c_g_699a8c_44ecf0();
    RegisterParticipants_AddEntries_44f120();
    ((struct ObjUntyped *)(0))->Array697528_ClearEntryForItem();
    ((struct ObjUntyped *)(1))->Array697528_ClearEntryForItem();
    ((struct ObjUntyped *)(2))->Array697528_ClearEntryForItem();
    ((struct ObjUntyped *)(3))->Array697528_ClearEntryForItem();
    result = (int32_t)Army_ClearHeadDwordsAt4f9194();

    g_cheatParalysis = 0;
    g_4f73d0 = 0;
    g_invulnerable = 0;
    g_6975d0 = 0;
    g_flipAllahMode = 0;
    g_4e2e80 = 0;
    g_6101a8 = 0;
    g_4e3abc = 0;
    g_4e2e74 = 0;

    return (uint32_t)result;
}

/* 0x45a950 */
uint32_t State69dbcc_FreeAllListsAndBuffers(void)
{
    AM_TRACE(0x45a950);

    if (g_scriptEventsInitialized == 0) {
        return 0;
    }

    Lists699a40_FreeAll();
    Nop_44ed00();
    Buf6a45d0_FreeAllAndClear();
    List69dbc8_FreeAll();
    List69a53c_FreeAll();

    uint32_t *slot = (uint32_t *)a_699ff8;
    int32_t i = 0;
    while (i < (int32_t)g_tokenCount) {
        if (*slot != 0) {
            lib_free((void *)(uintptr_t)*slot);
            *slot = 0;
        }
        i++;
        slot++;
    }

    g_scriptEventsInitialized = 0;
    return g_scriptEventsInitialized;
}

/* 0x45a9c0 */
uint32_t ObjUntyped::Obj4b4188_GetSlotStatusById(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x45a9c0);
    uint32_t result = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(arg_1);
    if (result != 0) {
        result = ((struct NetConnection *)(g_obj_4b4188))->NetConnection_GetSlotStatus_427410(result);
    } else {
        result = 1;
    }
    return result;
}

/* 0x45a9f0 */
uint32_t Obj4b4188_DispatchNotPlayingAndLeftEarlyEvents(void)
{
    AM_TRACE(0x45a9f0);
    {
        uint32_t esi = ((struct ObjUntyped *)(0))->Obj4b4188_GetSlotStatusById();
        if (!esi) {
            if (((struct ObjUntyped *)((void *)s_4abdfc))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, esi, esi, 8, 1);
            }
        }
        if ((int32_t)esi < 0) {
            if (((struct ObjUntyped *)((void *)s_4c5e50))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, 0, 0, 8, 1);
            }
        }
    }
    {
        uint32_t esi = ((struct ObjUntyped *)(1))->Obj4b4188_GetSlotStatusById();
        if (!esi) {
            if (((struct ObjUntyped *)((void *)s_4abdec))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, esi, esi, 8, 1);
            }
        }
        if ((int32_t)esi < 0) {
            if (((struct ObjUntyped *)((void *)s_4c5e40))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, 0, 0, 8, 1);
            }
        }
    }
    {
        uint32_t esi = ((struct ObjUntyped *)(2))->Obj4b4188_GetSlotStatusById();
        if (!esi) {
            if (((struct ObjUntyped *)((void *)s_4abddc))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, esi, esi, 8, 1);
            }
        }
        if ((int32_t)esi < 0) {
            if (((struct ObjUntyped *)((void *)s_4c5e30))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, 0, 0, 8, 1);
            }
        }
    }
    {
        uint32_t esi = ((struct ObjUntyped *)(3))->Obj4b4188_GetSlotStatusById();
        if (!esi) {
            if (((struct ObjUntyped *)((void *)s_4abdcc))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, esi, esi, 8, 1);
            }
        }
        if ((int32_t)esi < 0) {
            if (((struct ObjUntyped *)((void *)s_4c5e20))->ValidateEventName() > 0) {
                Event_DispatchOrQueue(0, 0, 0, 8, 1);
            }
        }
    }
    return 0;
}

/* 0x45ab40 */
uint32_t Event_DispatchStartupEvent(void)
{
    AM_TRACE(0x45ab40);
    if (g_game->net_role != 0) {
        Obj4b4188_DispatchNotPlayingAndLeftEarlyEvents();
    }

    uint32_t startup = ((struct ObjUntyped *)((void *)s_4c5e60))->ValidateEventName();
    if ((int32_t)startup > 0) {
        Event_DispatchOrQueue(8, startup, 0, 0, 1);
    }

    return Obj_DispatchType3ForAllArmyItemsAndRecs();
}

/* 0x45ab80 */
static uint32_t kind_45ab80(const struct Obj4490d0 *obj)      { return ((obj->field_0x000 >> 22) & 0xf) - 1; }
static uint32_t subkind_45ab80(const struct Obj4490d0 *obj)   { return ((obj->field_0x000 >> 16) & 0x3f) - 1; }
static uint16_t entry_45ab80(const struct Obj4490d0 *obj)
{
    return (uint16_t)((struct ObjUntyped *)(((obj->field_0x000 >> 26) & 7) - 1))->Obj4b4188_GetArray218Entry_418bb0();
}

/* 0x45ab80 */
uint32_t AM_FASTCALL ScriptPad_Test_45ab80(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x45ab80);
    const struct Obj4490d0 *obj = (const struct Obj4490d0 *)arg_2;
    uint32_t k;

    if (arg_1 & 0x80000000)
        return ((uint32_t)obj->field_0x058 | 0x80000000u) == arg_1;
    if ((arg_1 & 0x1) && kind_45ab80(obj) != 5) return 0;
    if ((arg_1 & 0x2) && kind_45ab80(obj) != 1) return 0;
    if (arg_1 & 0x4) {
        k = kind_45ab80(obj);
        if (k != 5 && k != 1) return 0;
    }
    if (arg_1 & 0x8) {
        if (kind_45ab80(obj) != 2) return 0;
        if (subkind_45ab80(obj) != 1) return 0;
    }
    if (arg_1 & 0x10) {
        if (kind_45ab80(obj) != 2) return 0;
        if (subkind_45ab80(obj) != 2) return 0;
    }
    if (arg_1 & 0x20) {
        if (kind_45ab80(obj) != 2) return 0;
        if (subkind_45ab80(obj) != 3) return 0;
    }
    if (arg_1 & 0x40) {
        if (kind_45ab80(obj) != 2) return 0;
        if (subkind_45ab80(obj) != 4) return 0;
    }
    if ((arg_1 & 0x80) && kind_45ab80(obj) != 2) return 0;
    if (arg_1 & 0x100) {
        if (kind_45ab80(obj) != 2) return 0;
        k = subkind_45ab80(obj);
        if (k != 1 && k != 2 && k != 3) return 0;
    }
    if (arg_1 & 0x200) {
        k = kind_45ab80(obj);
        if (k != 2 && k != 5) return 0;
    }
    if ((arg_1 & 0x400) && entry_45ab80(obj) != 0) return 0;
    if ((arg_1 & 0x800) && entry_45ab80(obj) != 1) return 0;
    if ((arg_1 & 0x1000) && entry_45ab80(obj) != 3) return 0;
    if ((arg_1 & 0x2000) && entry_45ab80(obj) != 2) return 0;
    if (arg_1 & 0x4000) {
        k = kind_45ab80(obj);
        if (k == 1) return (uint32_t)(int32_t)(int8_t)obj->heading;
        if (k == 5) return (uint32_t)(int32_t)(int8_t)obj->field_0x26c;
        return 0;
    }
    return 1;
}

/* 0x45adc0 */
uint32_t AM_FASTCALL Compare_EvalRelationByCode(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x45adc0);
    switch (arg_2) {
    case 0: return (uint32_t)(arg_1 == arg_3);
    case 1: return (uint32_t)(arg_3 < arg_1);
    case 2: return (uint32_t)(arg_3 > arg_1);
    default: return 0;
    }
}

/* 0x45ae00 */
uint32_t AM_FASTCALL Event_DispatchType2_IfRecordField18Matches(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4)
{
    AM_TRACE(0x45ae00);
    if (((struct NetConnection *)arg_4)->field_0x018 == arg_2) {
        Event_DispatchOrQueue(arg_3, 0, 0, arg_1, 0);
    }
    return 0;
}

/* 0x45ae30 */
uint32_t AM_FASTCALL Event_DispatchType1_IfRecordField14Matches(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4)
{
    AM_TRACE(0x45ae30);
    if (((struct NetConnection *)arg_4)->field_0x014 == arg_2) {
        Event_DispatchOrQueue(arg_3, 0, 0, 0, 0);
    }
    return 0;
}

/* 0x45ae60 */
uint32_t AM_FASTCALL ScriptPad_45ae60(struct ScriptPad *pad, void *source)
{
    AM_TRACE(0x45ae60);

    const volatile uint32_t *source_id = (volatile const unsigned int *)(source);
    uint32_t id = source_id != NULL ? *source_id : 0;
    uint32_t condition = Compare_EvalRelationByCode(pad->required_count, (int8_t)pad->relation_code,
                                   pad->occupant_count);
    uint8_t previous = pad->condition_met;
    uint32_t result = (condition & 0xffffff00u) | previous;

    if (condition != 0) {
        if (previous != 0) {
            return result;
        }

        pad->condition_met = 1;
        pad->dispatch_arg = 0;
        if (pad->enter_delay_x10 != 0) {
            if (g_699a94 != 2) {
                return result;
            }

            int32_t event = Counter4be610_Next();
            pad->enter_event_id = event;
            Event_Bucket_AddEntry_44ede0(8, event, (uint32_t)(uintptr_t)Event_DispatchType1_IfRecordField14Matches, (uint32_t)(uintptr_t)pad);
            return Event_DispatchOrQueue(8, pad->enter_event_id, id, pad->enter_delay_x10, 1);
        }

        result = g_game->net_role;
        if (result == 0 || ((*source_id >> 22) & 0xf) == 6) {
            return Event_DispatchOrQueue(1, pad->record_index, id, 0, 0);
        }
        return result;
    }

    if (previous == 0) {
        return result;
    }

    pad->condition_met = 0;
    pad->enter_event_id = 0;
    if (pad->event_number != 0) {
        if (g_699a94 != 2) {
            return result;
        }

        int32_t event = Counter4be610_Next();
        pad->dispatch_arg = event;
        Event_Bucket_AddEntry_44ede0(8, event, (uint32_t)(uintptr_t)Event_DispatchType2_IfRecordField18Matches, (uint32_t)(uintptr_t)pad);
        return Event_DispatchOrQueue(8, pad->dispatch_arg, id, pad->event_number, 1);
    }

    result = g_game->net_role;
    if (result == 0 || ((*source_id >> 22) & 0xf) == 6) {
        return Event_DispatchOrQueue(2, pad->record_index, id, 0, 0);
    }
    return result;
}

/* 0x45afb0 */
void AM_FASTCALL ScriptPadList_DispatchEnterEvents_45afb0(void *source, struct ScriptPadList *pad_list)
{
    AM_TRACE(0x45afb0);

    if (pad_list->count <= 0) {
        return;
    }

    int32_t i = 0;
    do {
        int16_t idx = pad_list->indices[i];
        struct ScriptPad *pad = &g_script_pads[idx];

        if (pad->has_count_condition == 0) {
            if (ScriptPad_Test_45ab80(pad->filter_flag, source) != 0) {
                Event_DispatchOrQueue(1, (uint32_t)(int32_t)pad->record_index, *(uint32_t *)source, 0, 0);
            }
        } else if (pad->has_count_condition == 1) {
            if (ScriptPad_Test_45ab80(pad->filter_flag, source) != 0) {
                pad->occupant_count++;
                ScriptPad_45ae60(pad, source);
            }
        }

        i++;
    } while (i < (int32_t)pad_list->count);
}

/* 0x45b040 */
uint32_t AM_FASTCALL ScriptPadList_Decrement_45b040(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x45b040);
    struct ScriptPadList *list;
    int32_t i;
    struct ScriptPad *rec;
    int32_t left;

    list = (struct ScriptPadList *)arg_2;
    if (list->count <= 0) {
        return 0;
    }
    for (i = 0; i < (int32_t)list->count; i++) {
        rec = &g_script_pads[list->indices[i]];
        if (rec->has_count_condition == 1 && ScriptPad_Test_45ab80(rec->filter_flag, (void *)arg_1) != 0) {
            left = (int32_t)(rec->occupant_count - 1);
            rec->occupant_count = (uint32_t)left;
            if (left >= 0) {
                ScriptPad_45ae60(rec, (void *)arg_1);
            } else {
                rec->occupant_count = 0;
            }
        }
    }
    return 0;
}

/* 0x45b0b0 */
uint32_t ObjUntyped::Obj_UpdateScriptPadsOnCellChange_45b0b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45b0b0);
    struct Obj4490d0 *obj = (struct Obj4490d0 *)(uintptr_t)arg_1;
    struct ScriptPadMapEntry *entries = (struct ScriptPadMapEntry *)(a_6a23d0);
    int32_t cell_a = obj->field_0x00c;
    int32_t cell_b = obj->field_0x018;
    uint8_t value_a = 0;
    uint8_t value_b = 0;
    uint32_t result = 0;

    if (cell_a == cell_b)
        return 0;

    if (g_4e354c != 0) {
        const uint8_t *layer = (const uint8_t *)g_4e354c;
        uint8_t mask_a = cell_a != 0 ? layer[cell_a] : 0;
        uint8_t mask_b = cell_b != 0 ? layer[cell_b] : 0;

        if (mask_a != mask_b) {
            uint8_t only_a = (uint8_t)(mask_a & ~mask_b);
            uint8_t only_b = (uint8_t)(mask_b & ~mask_a);
            int32_t i;

            for (i = 0; i < 8; i++) {
                if (only_a & (1 << i))
                    ScriptPadList_DispatchEnterEvents_45afb0(obj, (struct ScriptPadList *)(&entries[i]));
                else if (only_b & (1 << i))
                    ScriptPadList_Decrement_45b040((uint32_t)(uintptr_t)obj, &entries[i]);
            }
            result = 1;
        }
    }

    if (g_4e3550 != 0) {
        const uint8_t *layer = (const uint8_t *)g_4e3550;

        if (obj->field_0x00c != 0)
            value_a = layer[obj->field_0x00c];
        if (obj->field_0x018 != 0)
            value_b = layer[obj->field_0x018];

        if (value_a != value_b) {
            if (value_a != 0)
                ScriptPadList_DispatchEnterEvents_45afb0(obj, (struct ScriptPadList *)(&entries[value_a]));
            if (value_b != 0)
                ScriptPadList_Decrement_45b040((uint32_t)(uintptr_t)obj, &entries[value_b]);
            result = 1;
        }
    }

    return result;
}

/* 0x45b1f0 */
uint32_t ObjUntyped::Array6a45d0_GetByIndex(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45b1f0);
    if (arg_1 >= 0 && arg_1 < (int32_t)g_scriptPadCount) {
        return ((uint32_t *)a_6a45d0)[arg_1];
    }
    return 0;
}

static __inline int pad_token_equals(const char *token, const char *keyword)
{
    for (;;) {
        if (token[0] != keyword[0])
            return 0;
        if (token[0] == '\0')
            return 1;
        if (token[1] != keyword[1])
            return 0;
        if (token[1] == '\0')
            return 1;
        token += 2;
        keyword += 2;
    }
}

/* 0x45b210 */
int32_t AM_FASTCALL Script_ParsePad(void *tokens, int32_t count)
{
    AM_TRACE(0x45b210);
    char (*token)[0x20] = (char (*)[0x20])tokens;
    char **pad_names = (char ** )(a_6a45d0);
    struct ScriptPadMapEntry *map_entries = (struct ScriptPadMapEntry *)(a_6a23d0);
    struct ScriptPad *pad;
    struct ScriptPadMapEntry *entry;
    uint32_t pad_index;
    const char *name_end;
    uint32_t name_capacity;
    char *name;
    int32_t map_number;
    int32_t i;

    if (count < 4 || !pad_token_equals(token[0], (const char *)a_4c4508))
        return -1;
    if (((struct ObjUntyped *)(token[1]))->Script_ClassifyToken() != 3)
        return -1;

    g_script_pads[g_scriptPadCount].record_index = (int16_t)g_scriptPadCount;
    name_end = token[1];
    while (*name_end != '\0')
        ++name_end;
    name_capacity = (uint32_t)(name_end - token[1]) + 2;
    name = (char *)(uintptr_t)lib_malloc(name_capacity);
    pad_names[g_scriptPadCount] = name;
    lib_sprintf(name, s_4b2840, token[1]);
    g_script_pads[g_scriptPadCount].has_count_condition = 0;

    if (((struct ObjUntyped *)(token[2]))->Script_ClassifyToken() != 4)
        return -1;
    map_number = ((struct ObjUntyped *)((uint32_t)(uintptr_t)token[2]))->Str_AtoiNonNegative();
    if (map_number < 0 || map_number > 0x100)
        return -1;

    pad_index = g_scriptPadCount;
    entry = &map_entries[map_number];
    entry->script_pad_indices[entry->entries] = (int16_t)pad_index;
    entry->entries = (int8_t)(entry->entries + 1);
    g_script_pads[pad_index].pad_indices = (int16_t)map_number;

    for (i = 3; i < count; ++i) {
        uint32_t flags;
        uint32_t filter;

        if (((struct ObjUntyped *)(token[i]))->Script_ClassifyToken() != 3)
            break;
        pad = &g_script_pads[g_scriptPadCount];
        flags = pad->filter_flag;
        if (flags & 0x80000000u)
            break;

        if (pad_token_equals(token[i], s_4c5eac))
            continue;

        if (pad_token_equals(token[i], s_4b3c80))
            filter = 0x0001;
        else if (pad_token_equals(token[i], s_4b391c))
            filter = 0x0002;
        else if (pad_token_equals(token[i], s_4c5ea4))
            filter = 0x0004;
        else if (pad_token_equals(token[i], s_4b3ca4))
            filter = 0x0008;
        else if (pad_token_equals(token[i], s_4b3c9c))
            filter = 0x0010;
        else if (pad_token_equals(token[i], s_4c5e98))
            filter = 0x0020;
        else if (pad_token_equals(token[i], s_4b3c88))
            filter = 0x0040;
        else if (pad_token_equals(token[i], s_4c5e90))
            filter = 0x0080;
        else if (pad_token_equals(token[i], s_4c5e80))
            filter = 0x0100;
        else if (pad_token_equals(token[i], s_4c5e74))
            filter = 0x0200;
        else if (pad_token_equals(token[i], s_4c4a40))
            filter = 0x0400;
        else if (pad_token_equals(token[i], (const char *)a_4c4a3c))
            filter = 0x0800;
        else if (pad_token_equals(token[i], s_4c4a2c) ||
                 pad_token_equals(token[i], s_4c4a24))
            filter = 0x1000;
        else if (pad_token_equals(token[i], s_4c4a34))
            filter = 0x2000;
        else if (pad_token_equals(token[i], (const char *)a_4c5e70))
            filter = 0x4000;
        else {
            uint32_t event = (uint32_t)((struct ObjUntyped *)(token[i]))->Event_ParseName();
            g_script_pads[g_scriptPadCount].filter_flag = event | 0x80000000u;
            continue;
        }
        pad->filter_flag = flags | filter;
    }

    if (i == count || ((struct ObjUntyped *)(token[i]))->Script_ClassifyToken() != 2) {
        ++g_scriptPadCount;
        return i;
    }

    if (token[i][0] != '<' && token[i][0] != '=' && token[i][0] != '>')
        return -1;
    if (i == count - 1 || ((struct ObjUntyped *)(token[i + 1]))->Script_ClassifyToken() != 4)
        return -1;

    pad = &g_script_pads[g_scriptPadCount];
    pad->has_count_condition = 1;
    pad->required_count = (int16_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)token[i + 1]))->Str_AtoiNonNegative();
    switch (token[i][0]) {
    case '<':
        pad->relation_code = 1;
        break;
    case '=':
        pad->relation_code = 0;
        break;
    case '>':
        pad->relation_code = 2;
        break;
    }

    i += 2;
    if (i != count) {
        if (((struct ObjUntyped *)(token[i]))->Script_ClassifyToken() == 3 &&
            pad_token_equals(token[i], s_4c5e68)) {
            int16_t delay;

            if (count <= i + 2)
                return -1;
            if (((struct ObjUntyped *)(token[i + 1]))->Script_ClassifyToken() != 4 &&
                ((struct ObjUntyped *)(token[i + 1]))->Script_ClassifyToken() != 7)
                return -1;
            delay = (int16_t)((struct ObjUntyped *)(token[i + 1]))->Str_ParseDecimalTimes10_451a00();
            g_script_pads[g_scriptPadCount].enter_delay_x10 = delay;
            if (delay < 0)
                return -1;

            if (((struct ObjUntyped *)(token[i + 2]))->Script_ClassifyToken() != 4 &&
                ((struct ObjUntyped *)(token[i + 2]))->Script_ClassifyToken() != 7)
                return -1;
            delay = (int16_t)((struct ObjUntyped *)(token[i + 2]))->Str_ParseDecimalTimes10_451a00();
            g_script_pads[g_scriptPadCount].event_number = delay;
            if (delay < 0)
                return -1;
            i += 3;
        }
        pad = &g_script_pads[g_scriptPadCount];
    }

    ScriptPad_45ae60(pad, NULL);
    ++g_scriptPadCount;
    return i;
}

/* 0x45ba70 */
uint32_t Nop_45ba70(void)
{
    AM_TRACE(0x45ba70);
    return 0;
}

/* 0x45ba80 */
uint32_t Array6a45d0_ResetAllTables(void)
{
    AM_TRACE(0x45ba80);

    memset(g_script_pads, 0, 0x4800);

    memset(a_6a23d0, 0, 0x2200);

    memset(a_6a45d0, 0, 0x800);

    g_scriptPadCount = 0;

    return 0;
}

/* 0x45bab0 */
uint32_t Buf6a45d0_FreeAllAndClear(void)
{
    AM_TRACE(0x45bab0);

    int32_t count = (int32_t)g_scriptPadCount;
    uint32_t *slots = (uint32_t *)a_6a45d0;

    for (int32_t i = 0; i < count; i++) {
        uint32_t value = slots[i];
        if (value != 0) {
            lib_free((void *)(uintptr_t)value);
            slots[i] = 0;
        }
    }

    g_scriptPadCount = 0;
    memset(a_6a23d0, 0, 0x2200);
    return 0;
}

/* 0x45bb00 */
int32_t ObjUntyped::Table6a45d0_FindIndexByString(void)
{
    const char * arg_1 = (const char *)this;
    AM_TRACE(0x45bb00);

    const char *const *pad_names = (const char *const *)a_6a45d0;
    int32_t i;

    for (i = 0; i < (int32_t)g_scriptPadCount; ++i) {
        if (strcmp(arg_1, pad_names[i]) == 0) {
            return g_script_pads[i].record_index;
        }
    }

    return -1;
}

/* 0x45bb80 */
int32_t ObjUntyped::Pad_GetValueById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x45bb80);

    int32_t index = 0;
    int32_t count = (int32_t)g_scriptPadCount;

    if (count <= 0) {
        return -1;
    }

    while (g_script_pads[index].record_index != arg_1) {
        ++index;
        if (index >= count) {
            return -1;
        }
    }

    return g_script_pads[index].pad_indices;
}
