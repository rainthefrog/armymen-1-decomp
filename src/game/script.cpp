#include <windows.h>
#include <math.h>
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
#include "event_control.h"

/* 0x451aa0 */
int32_t ObjUntyped::Script_RegisterUnnamedItem(void)
{
    int32_t item = (int32_t)this;
    int32_t item_index = g_registeredItemCount;
    if (item_index == 0x100) {
        item_index = -1;
        return item_index;
    }
    ((void **)g_registeredItems)[item_index] = (void *)item;
    int32_t name_offset = item_index;
    name_offset <<= 5;
    ((uint8_t *)g_registeredItemNames)[name_offset] = 0;
    ((struct Sarge *)item)->event_id = item_index + 1;
    item_index = g_registeredItemCount;
    item_index++;
    g_registeredItemCount = item_index;
    return item_index;
}

/* 0x451ae0 */
int32_t MapObject::Script_RegisterNamedItem(void)
{
    struct MapObject * item = this;
    struct ScriptToken tokens[16];
    struct ScriptToken *names = (struct ScriptToken *)g_registeredItemNames;
    int32_t token_count;
    int32_t item_index;

    if (item->name == NULL)
        return 0;
    token_count = Script_TokenizeMessages(item->name, tokens, 16);
    if (token_count < 0) {
        Dialog_ShowError(g_unableConvertItemScriptTokensError);
        return -1;
    }
    if (token_count == 0)
        return 0;
    if (token_count > 2) {
        Dialog_ShowError(g_tooManyTokensItemScriptError);
        return -1;
    }
    if (((struct ObjUntyped *)(tokens[0].text))->Token_Classify() != 3) {
        Dialog_ShowError(g_itemNameTokenError, tokens[0].text);
        return -1;
    }
    if (token_count == 2 && ((struct ObjUntyped *)(tokens[1].text))->Token_Classify() != 1) {
        Dialog_ShowError(g_twoNamesFoundItemError, item->name);
        return -1;
    }
    for (item_index = 0; item_index < (int32_t)g_registeredItemCount; item_index++) {
        if (strcmp(tokens[0].text, names[item_index].text) == 0) {
            Dialog_ShowError(g_twoDifferentItemsAppearShareNameError, tokens[0].text);
            return -1;
        }
    }
    if (g_registeredItemCount == 0x100) {
        Dialog_ShowError(g_tooManyDifferentNamedItemsError, g_registeredItemCount);
        return -1;
    }
    lib_sprintf(names[g_registeredItemCount].text, g_stringFormat, tokens[0].text);
    ((struct MapObject **)g_registeredItems)[g_registeredItemCount] = item;
    item->script_item_number = g_registeredItemCount + 1;
    g_registeredItemCount++;
    return g_registeredItemCount;
}

/* 0x451ca0 */
uint32_t Script_RegisterItems(void)
{
    uint32_t *table_words;
    int32_t word_index;
    int32_t army_color;
    int32_t army_index;
    int32_t object_index;
    int32_t vehicle_index;
    int32_t vehicle_count;
    int32_t registration_result;
    struct Army *army;
    struct ArmyItem *item;

    table_words = (uint32_t *)g_registeredItemNames;
    for (word_index = 0; word_index < 0x800; word_index++) {
        table_words[word_index] = 0;
    }

    table_words = (uint32_t *)g_registeredItems;
    for (word_index = 0; word_index < 0x100; word_index++) {
        table_words[word_index] = 0;
    }

    g_registeredItemCount = 0;

    for (object_index = 0; object_index < g_mapObjectCount; object_index++) {
        registration_result = ((struct MapObject *)((int32_t)(uintptr_t)&g_mapObjects[object_index]))->Script_RegisterNamedItem();
        if (registration_result < 0) {
            Dialog_ShowError(g_unableRegisterItemNameError);
        }
    }

    for (army_color = 0; army_color < ARMY_COUNT; army_color++) {
        for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
            if ((int32_t)(int16_t)((struct ObjUntyped *)((uint32_t)army_index))->Army_GetSlotMapping() != army_color) {
                continue;
            }

            army = Army_Get(army_index);

            item = army->items_begin;
            while (item < army->items_end) {
                registration_result = ((struct MapObject *)((int32_t)(uintptr_t)item))->Script_RegisterNamedItem();
                if (registration_result < 0) {
                    Dialog_ShowError(g_unableRegisterUnitNameError);
                }
                item++;
            }

            vehicle_count = (int8_t)army->vehicle_count;
            for (vehicle_index = 0; vehicle_index < vehicle_count; vehicle_index++) {
                registration_result = ((struct MapObject *)((int32_t)(uintptr_t)army->vehicles[vehicle_index]))->Script_RegisterNamedItem();
                if (registration_result < 0) {
                    Dialog_ShowError(g_unableRegisterVehicleNameError);
                }
            }

            registration_result = ((struct MapObject *)((int32_t)(uintptr_t)&army->sarge))->Script_RegisterNamedItem();
            if (registration_result < 0) {
                Dialog_ShowError(g_unableRegisterSargeNameError);
            }
        }
    }

    return 0;
}

/* 0x451dd0 */
int32_t ObjUntyped::Script_FindItemNumber(void)
{
    void * input_name = (void *)this;
    char *item_name = (char *)input_name;
    int name_length = 0;
    char *name_cursor = item_name;
    while (*name_cursor++) name_length++;
    if (name_length > 0xf) {
        Dialog_ShowError((const char *)g_eventNameIsMoreThanCharactersLongError, item_name);
        return -1;
    }

    int item_index = 0;
    if (g_registeredItemCount > 0) {
        char *item_names = (char *)g_registeredItemNames;
        do {
            char *table_cursor = item_names + item_index * 0x20;
            char *input_cursor = item_name;
            while (1) {
                char table_char = *table_cursor;
                char input_char = *input_cursor;
                if (table_char != input_char) {
                    break;
                }
                if (table_char == '\0') {
                    return item_index + 1;
                }
                table_cursor++; input_cursor++;
                table_char = *table_cursor;
                input_char = *input_cursor;
                if (table_char != input_char) {
                    break;
                }
                if (table_char == '\0') {
                    return item_index + 1;
                }
                table_cursor++; input_cursor++;
            }
            item_index++;
        } while (item_index < g_registeredItemCount);
    }

    char prefix_buffer[64];
    lib_sprintf(prefix_buffer, (const char *)g_stringFormatAddress, item_name);

    const struct { const char *item_name; int32_t input_cursor; } colours[4] = {
        { g_greenNamePrefix, 0 }, { g_blueNamePrefix, 2 }, { (const char *)g_tanNamePrefix, 1 }, { g_grayNamePrefix, 3 }
    };
    for (int c = 0; c < 4; c++) {
        const char *army_color = colours[c].item_name;
        if (c != 0) {
            lib_sprintf(prefix_buffer, (const char *)g_stringFormatAddress, item_name);
        }
        int color_length = 0;
        while (army_color[color_length]) color_length++;
        prefix_buffer[color_length] = '\0';
        const char *color_cursor = army_color;
        char *prefix_cursor = prefix_buffer;
        while (*color_cursor && *color_cursor == *prefix_cursor) { color_cursor++; prefix_cursor++; }
        if (*color_cursor == '\0' && *prefix_cursor == '\0') {
            uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(colours[c].input_cursor);
            if (g_armies[army_slot].active == 0) return 0;
        }
    }

    return -1;
}

/* 0x4520b0 */
uint32_t ObjUntyped::Script_GetItemByNumber(void)
{
    int32_t item_number = (int32_t)this;
    if (item_number > 0 && item_number <= (int32_t)g_registeredItemCount) {
        return ((uint32_t *)g_itemNumberTableBase)[item_number];
    }
    return 0;
}

/* 0x4520d0 */
uint32_t AM_STDCALL Game_SelectGreenWinner(uint32_t unused_army_slot, uint32_t unused_winner_color)
{
    if (g_game->boot_camp_active != 0) {
        g_winnerOutcomeCode = 2;
        uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(1);
        g_game->army_slot_index = army_slot;
        return army_slot;
    }
    uint32_t army_color = ((struct ObjUntyped *)(0))->Army_GetSlotMapping();
    g_winnerOutcomeCode = (army_color != 0) + 1;
    uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(0);
    g_game->army_slot_index = army_slot;
    return army_slot;
}

/* 0x452130 */
uint32_t AM_STDCALL Game_SelectTanWinner(uint32_t unused_army_slot, uint32_t unused_winner_color)
{
    if (g_game->boot_camp_active != 0) {
        g_winnerOutcomeCode = 2;
        uint32_t training_army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(0);
        g_game->army_slot_index = training_army_slot;
        return training_army_slot;
    }
    uint32_t army_color = ((struct ObjUntyped *)(0))->Army_GetSlotMapping();
    g_winnerOutcomeCode = (army_color != 1) + 1;
    uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(1);
    g_game->army_slot_index = army_slot;
    return army_slot;
}

/* 0x4521a0 */
uint32_t AM_STDCALL Game_SelectBlueWinner(uint32_t local_army_slot, uint32_t winner_color)
{
    if (g_game->boot_camp_active == 0) {
        uint16_t army_color = ((struct ObjUntyped *)(local_army_slot))->Army_GetSlotMapping();
        uint32_t outcome_code = (army_color != 2) + 1;
        g_winnerOutcomeCode = outcome_code;
        winner_color = 2;
    } else {
        g_winnerOutcomeCode = 2;
        winner_color = 0;
    }
    uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(winner_color);
    g_game->army_slot_index = army_slot;
    return army_slot;
}

/* 0x4521f0 */
uint32_t AM_STDCALL Game_SelectGrayWinner(uint32_t local_army_slot, uint32_t winner_color)
{
    if (g_game->boot_camp_active == 0) {
        uint16_t army_color = ((struct ObjUntyped *)(local_army_slot))->Army_GetSlotMapping();
        uint32_t outcome_code = (army_color != 3) + 1;
        g_winnerOutcomeCode = outcome_code;
        winner_color = 3;
    } else {
        g_winnerOutcomeCode = 2;
        winner_color = 0;
    }
    uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(winner_color);
    g_game->army_slot_index = army_slot;
    return army_slot;
}

/* 0x452240 */
uint32_t ObjUntyped::Event_HasControlName(void)
{
    const char * event_name = (const char *)this;
    const char (*entries)[0x24] = (const char (*)[0x24])g_controlEventNames;
    int32_t event_count = (int32_t)g_controlEventCount;
    int32_t event_index;

    for (event_index = 0; event_index < event_count; event_index++) {
        const char *table_cursor = entries[event_index];
        const char *name_cursor = event_name;
        while (*table_cursor == *name_cursor) {
            if (*table_cursor == '\0') {
                return 1U;
            }
            table_cursor++;
            name_cursor++;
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
uint32_t ObjUntyped::Event_RegisterControlName(void)
{
    void * input_name = (void *)this;

    const char *event_name = (const char *)(input_name);
    const char *const *reserved;
    struct ControlEventName *entries = (struct ControlEventName *)(g_controlEventNames);
    int32_t (*numbers)[sizeof(*entries) / sizeof(int32_t)] = (int32_t (*)[sizeof(*entries) / sizeof(int32_t)])g_controlEventIds;
    volatile uint16_t *use_counts = (unsigned short *)(g_controlEventUseCounts);
    int32_t event_count;
    int32_t name_index;
    int32_t event_id;

    if (strlen(event_name) > 0x1f) {
        Dialog_ShowError(g_eventNameIsMoreThanCharactersLongErrorText, event_name, 0x1f);
        return (uint32_t)-2;
    }

    for (reserved = (const char *const *)g_scriptKeywords; reserved < (const char *const *)g_scriptKeywordsEnd; reserved++) {
        if (event_names_equal(event_name, *reserved)) {
            Dialog_ShowError(g_invalidControlEventNameError, event_name);
            return (uint32_t)-2;
        }
    }

    for (name_index = 0; name_index < (int32_t)strlen(event_name); name_index++) {
        if (event_name[name_index] == '_') {
            Dialog_ShowError(g_underscoreEventNameError);
            return (uint32_t)-2;
        }
    }

    event_count = (int32_t)g_controlEventCount;
    for (name_index = 0; name_index < event_count; name_index++) {
        if (event_names_equal(entries[name_index].name, event_name))
            break;
    }

    if (name_index < event_count) {
        use_counts[name_index]++;
        return (uint32_t)numbers[name_index][0];
    }

    if (event_count == 0xa0) {
        Dialog_ShowError(g_tooManyDifferentNamedEventsError);
        return (uint32_t)-2;
    }

    lib_sprintf(entries[event_count].name, g_stringFormat, event_name);
    event_id = Event_AllocateId();
    event_count = (int32_t)g_controlEventCount;
    use_counts[event_count]++;
    numbers[event_count][0] = event_id;
    g_controlEventCount = (uint32_t)event_count + 1;
    return (uint32_t)event_id;
}

/* 0x452460 */
int32_t AM_FASTCALL Action_ResolveItemId(int32_t item_id, int32_t source_id)
{
    if (item_id == 0) {
        return 0;
    }
    if (item_id == -1) {
        if (source_id == 0) {
            return 0;
        }
        if (item_id == -1) {
            return source_id;
        }
    }
    return item_id;
}

/* 0x452480 */
uint32_t AM_FASTCALL Action_Dispatch(struct CompoundEvent *compound_event, int32_t action_index, uint32_t source_id)
{
    struct ScriptAction *t = &compound_event->actions[action_index];
    int32_t a, b;
    struct StrategicObject *o;

    if (t->trigger_id != -2 && t->action_code != 0x20) {
        return Event_Post(t->trigger_type, (uint32_t)t->trigger_id, source_id, t->trigger_delay, 0);
    }
    if (t->message_table_dword != 0) {
        char message_buffer[0x400] = {0};
        lib_sprintf(message_buffer, g_stringFormat, t->message_table_dword);
        t = &compound_event->actions[action_index];
        int32_t message_op = (int8_t)t->message_operation;
        switch (message_op) {
        case 1:
            return Dashboard_AppendWrappedText(message_buffer, 0);
        case 2:
            return ((struct ObjUntyped *)(t->message_table_dword))->Overlay_ShowBriefing();
        default:
            return (uint32_t)(message_op - 2);
        }
    }

    uint32_t action_opcode = (uint32_t)t->action_code - 1;
    switch (action_opcode) {
    case 0:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        if (t->target_item_id == 0) {
            return Order_SetObjectDestination(a, 1, t->behavior, t->atmode_behavior, t->action_operand,
                             (uint32_t)(uintptr_t)&t->position_x, 0, t->action_reference, t->arrival_event_type);
        }
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Order_SetObjectDestination(a, 1, t->behavior, t->atmode_behavior, t->action_operand, 0, b,
                         t->action_reference, t->arrival_event_type);
    case 1:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        if (t->target_item_id != 0) {
            b = Action_ResolveItemId(t->target_item_id, source_id);
            t = &compound_event->actions[action_index];
            return Deployment_DeployById(a, (uint32_t)t->atmode_behavior, 0, b);
        }
        if ((int16_t)t->position_x > 0 && (int16_t)t->position_y > 0) {
            return Deployment_DeployById(a, (uint32_t)t->atmode_behavior,
                                          (uint32_t)(uintptr_t)&t->position_x, 0);
        }
        return Deployment_DeployById(a, (uint32_t)t->atmode_behavior, 0, 0);
    case 2:
        return ((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->ObjectId_WithdrawObject();
    case 3:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        b = Action_ResolveItemId(t->target_item_id, source_id);
        return ArmyItem_CopyOrderById(a, b);
    case 4:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        return ObjectId_AdjustHitPointsByPercent(a, t->action_operand);
    case 5:
        return ((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->ObjectId_ClearPendingOrder();
    case 6:
        return ((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->ObjectId_SetPendingOrder();
    case 7:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Order_SetItemFollowTarget(a, b, (uint32_t)t->behavior, (uint32_t)t->atmode_behavior,
                         (uint32_t)t->action_reference, (uint32_t)t->arrival_event_type);
    case 8:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        return Army_ReplenishSargeOrLimits(a, t->action_operand);
    case 9:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Deployment_RedeployById(a, (uint32_t)(uintptr_t)&t->position_x, b);
    case 10:
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Event_QueueAtSnappedPosition((uint32_t)(uintptr_t)&t->position_x, b);
    case 11:
        if ((int8_t)t->byte_operand > 0) {
            Sarge_SetWeaponSlotCount(t->weapon_slot, (int8_t)t->byte_operand);
        }
        return Army_GetPrimary();
    case 12:
        Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        return Audio_StartSoundWithText((uint32_t)t->action_reference, 100);
    case 13:
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Event_PlaySoundAtObject((const uint32_t *)(const void *)&t->position_x, b, t->action_operand);
    case 14:
        return ((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->Event_ClearMapObjectPosition();
    case 15:
        return ((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->ObjectId_DispatchResolvedObject();
    case 16:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Event_MoveMapObject(a, (uint32_t *)(void *)&t->position_x, b);
    case 17:
        switch ((uint32_t)t->action_operand) {
        case 0:
            return Input_InstallBindingOverride();
        case 1:
            return Input_RestoreBindingOverride();
        case 2:
            if (t->target_item_id == 0) {
                ViewportKeyBindings_Nop1();
                return 2;
            }
            o = (struct StrategicObject *)((struct ObjUntyped *)(Action_ResolveItemId(t->target_item_id, source_id)))->ObjectId_Find();
            if (o == NULL) {
                return 0;
            }
            ViewportKeyBindings_Nop2();
            return (uint32_t)(uintptr_t)o;
        case 3:
            if (t->target_item_id == 0) {
                ViewportKeyBindings_Nop3();
                return 3;
            }
            o = (struct StrategicObject *)((struct ObjUntyped *)(Action_ResolveItemId(t->target_item_id, source_id)))->ObjectId_Find();
            if (o == NULL) {
                return 0;
            }
            ViewportKeyBindings_Nop4();
            return (uint32_t)(uintptr_t)o;
        default:
            return (uint32_t)t->action_operand;
        }
    case 18:
        return Army_SetMutualAffiliation((uint32_t)t->action_operand, (uint32_t)(int32_t)(int8_t)t->byte_operand);
    case 19:
        ((struct ObjUntyped *)(1))->Audio_SetProgressSoundStopped();
        t = &compound_event->actions[action_index];
        if (t->action_operand == 0) {
            ((struct ObjUntyped *)(1))->Audio_SetSoundTableIndex();
        } else if (t->action_operand == 1) {
            ((struct ObjUntyped *)(0))->Audio_SetSoundTableIndex();
        }
        ((struct ObjUntyped *)(0))->Audio_SetProgressSoundStopped();
        return 0;
    case 20:
        return Army_ClearMutualAffiliation((uint32_t)t->action_operand, (uint32_t)(int32_t)(int8_t)t->byte_operand);
    case 21:
        o = (struct StrategicObject *)((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->ObjectId_Find();
        if (o == NULL) {
            return 0;
        }
        o->strategic_flags |= 0x10;
        return ((struct ObjUntyped *)(o))->MapView_AddObjectMarker();
    case 22:
        o = (struct StrategicObject *)((struct ObjUntyped *)(Action_ResolveItemId(t->item_id, source_id)))->ObjectId_Find();
        if (o == NULL) {
            return 0;
        }
        o->strategic_flags &= 0xef;
        {
            uint32_t object_type = (o->object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
            if (object_type >= 7 && object_type <= 9) {
                o->flags_070 &= 0xf7;
            }
        }
        return (uint32_t)(uintptr_t)o;
    case 23:
        return ArmyItem_UpdateAlertById(Action_ResolveItemId(t->item_id, source_id), 1);
    case 24:
        return ArmyItem_UpdateAlertById(Action_ResolveItemId(t->item_id, source_id), 0);
    case 25:
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Event_ConsumeLimitAndQueueAtPosition((uint32_t)(uintptr_t)&t->position_x, b, (uint32_t)t->action_operand);
    case 26:
        return ((struct ObjUntyped *)(0))->Army_SetSlotFlag();
    case 27:
        return ((struct ObjUntyped *)(0))->Army_ClearSlotFlag();
    case 28:
        Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        return ((struct ObjUntyped *)(t->action_reference))->Audio_PlayNewSoundFlags(0x801);
    case 29:
        Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        return ((struct ObjUntyped *)(t->action_reference))->Audio_ReleaseSoundIfValid();
    case 30:
        a = Action_ResolveItemId(t->item_id, source_id);
        t = &compound_event->actions[action_index];
        b = Action_ResolveItemId(t->target_item_id, source_id);
        t = &compound_event->actions[action_index];
        return Army_UpdateSlotPairCountOrIcons(a, b, t->action_operand);
    case 31: {
        int32_t count = compound_event->participant_count;
        if (count <= 0) {
            return action_opcode;
        }
        for (int32_t i = 0; i < count; i++) {
            if (compound_event->participant_types[i] != t->trigger_type || compound_event->participant_ids[i] != t->trigger_id) {
                continue;
            }
            uint32_t already_matched = (uint32_t)compound_event->match_flags[i];
            if (already_matched != 0) {
                return already_matched;
            }
            uint32_t marked = (uint32_t)compound_event->match_count + 1;
            compound_event->match_count = (int32_t)marked;
            compound_event->match_flags[i] = 1;
            return marked;
        }
        return (uint32_t)(uintptr_t)&compound_event->participant_ids[count];
    }
    default:
        return action_opcode;
    }
}

/* 0x452d40 */
void AM_FASTCALL CompoundEvent_DispatchActions(struct CompoundEvent *compound_event, uint32_t source_id)
{
    if (compound_event->actions == NULL) {
        return;
    }

    switch (compound_event->action_mode) {
    case 0: {
        int32_t i;
        for (i = 0; i < compound_event->action_count; i++) {
            Action_Dispatch(compound_event, i, source_id);
        }
        break;
    }
    case 1: {
        int32_t random_action_index = (int32_t)lib_rand() % compound_event->action_count;
        Action_Dispatch(compound_event, random_action_index, source_id);
        break;
    }
    case 2: {
        Action_Dispatch(compound_event, compound_event->action_index, source_id);
        compound_event->action_index = (int8_t)((compound_event->action_index + 1) % compound_event->action_count);
        break;
    }
    default:
        break;
    }
}

/* 0x452db0 */
uint32_t ObjUntyped::Token_IsInlineWhitespace(void)
{
    uint32_t character_code = (uint32_t)this;
    uint8_t character = (uint8_t)character_code;
    if (character == 0x20 || character == 0x9 || character == 0xd) {
        return 1;
    }
    return 0;
}

/* 0x452dd0 */
uint32_t ObjUntyped::Token_IsDelimiter(void)
{
    uint32_t character_code = (uint32_t)this;
    uint8_t character = (uint8_t)character_code;
    if (character == 0x29 || character == 0x28 || character == 0x2c || character == 0x3c ||
        character == 0x3d || character == 0x3e || character == 0x7b || character == 0x7d ||
        character == 0x26 || character == 0x2b)
        return 1;
    return 0;
}

/* 0x452e10 */
uint32_t ObjUntyped::Token_IsKeyword(void)
{
    const char * token_text = (const char *)this;

    const char *const *entry = (const char *const *)g_scriptKeywords;
    const char *const *end = (const char *const *)g_scriptKeywordsEnd;

    for (; entry < end; ++entry) {
        const char *token_cursor = token_text;
        const char *keyword_cursor = *entry;

        while (*token_cursor == *keyword_cursor) {
            if (*token_cursor == '\0') {
                return 1;
            }
            ++token_cursor;
            ++keyword_cursor;
        }
    }

    return 0;
}

/* 0x452e70 */
int32_t AM_FASTCALL Script_TokenizeMessages(char *script_text, void *token_buffer, int32_t token_limit)
{
    struct ScriptToken *token = (struct ScriptToken *)token_buffer;
    char **message_table = (char **)g_scriptMessages;
    int32_t token_count = 0;
    int32_t text_index = 0;

    if (script_text[0] == '\0')
        return 0;

    do {
        if (token_count == token_limit) {
            Dialog_ShowError(g_scriptTokenLimitError, token_limit);
            Token_ComputeContextStart((uint32_t)token_buffer, token_count);
            return -1;
        }

        if (script_text[text_index] == '"') {
            int32_t message_start = ++text_index;
            int32_t message_length;
            uint32_t allocation_size;

            while (script_text[text_index] != '\0' && script_text[text_index] != '"') {
                text_index++;
                if (text_index - message_start > 0xc0) {
                    Dialog_ShowError(g_overflowStringConstantError);
                    return -1;
                }
            }
            if (script_text[text_index] == '\0') {
                Dialog_ShowError(g_noClosureStringConstantError, script_text);
                return -1;
            }
            message_length = text_index - message_start;
            allocation_size = message_length + 1;
            message_table[g_scriptMessageCount] = (char *)lib_malloc(allocation_size);
            message_table[g_scriptMessageCount][message_length] = '\0';
            memcpy(message_table[g_scriptMessageCount], &script_text[message_start], message_length);
            lib_sprintf(token->text, (const char *)g_messageTokenFormat, g_scriptMessageCount);
            token++;
            token_count++;
            g_scriptMessageCount++;
            if (g_scriptMessageCount == 0x100) {
                Dialog_ShowError(g_tooManyScriptMessagesWarning, g_scriptMessageCount);
                g_scriptMessageCount--;
            }
            text_index++;
        } else if (script_text[text_index] == '\\' || script_text[text_index] == '/') {
            while (script_text[text_index] != '\0' && script_text[text_index] != '\n')
                text_index++;
        } else if (((struct ObjUntyped *)((uint8_t)script_text[text_index]))->Token_IsInlineWhitespace() != 0 || script_text[text_index] == '\n') {
            while (((struct ObjUntyped *)((uint8_t)script_text[text_index]))->Token_IsInlineWhitespace() != 0 || script_text[text_index] == '\n')
                text_index++;
        } else if (((struct ObjUntyped *)((uint8_t)script_text[text_index]))->Token_IsDelimiter() != 0) {
            lib_sprintf(token->text, (const char *)g_characterFormat, (int)(signed char)script_text[text_index]);
            token++;
            token_count++;
            text_index++;
        } else {
            int32_t token_offset = 0;

            memset(token->text, 0, sizeof(token->text));
            if (((struct ObjUntyped *)((uint8_t)script_text[text_index]))->Token_IsInlineWhitespace() == 0) {
                do {
                    if (script_text[text_index] == '\n' || script_text[text_index] == '\0' || ((struct ObjUntyped *)((uint8_t)script_text[text_index]))->Token_IsDelimiter() != 0)
                        break;
                    if (token_offset < 31)
                        token->text[token_offset] = script_text[text_index];
                    else if (token_offset == 31)
                        Dialog_ShowError(g_foundTooLongTokenTruncatingMayResultWarning, token->text);
                    token_offset++;
                    text_index++;
                } while (((struct ObjUntyped *)((uint8_t)script_text[text_index]))->Token_IsInlineWhitespace() == 0);
            }
            token_count++;
            token++;
        }
    } while (script_text[text_index] != '\0');

    return token_count;
}

/* 0x453110 */
int32_t AM_FASTCALL Token_ComputeContextStart(uint32_t unused_ecx, int32_t token_index)
{
    int32_t context_offset = token_index - 0xf;
    if (context_offset < 0) {
        context_offset = 0;
    }
    return context_offset + 1;
}

#define WITH_CHAR(ecx, ch) (((ecx) & 0xffffff00u) | (uint8_t)(ch))

int32_t AM_FASTCALL Script_TokenizeLines(const char *script_text, char *token_buffer, int32_t token_limit)
{

    enum { TOKEN_SIZE = 32 };
    int32_t token_count = 0;
    int32_t text_index = 0;
    char *token_slot = token_buffer;
    uint32_t ecx = (uint32_t)(uintptr_t)script_text;

    while (script_text[text_index] != '\0') {
        if (token_count == token_limit) {
            Dialog_ShowError(g_lineTokenLimitError, token_count);
            Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_count);
            return -1;
        }

        char character = script_text[text_index];
        if (character == '\\' || character == '/') {
            do {
                character = script_text[text_index + 1];
                ++text_index;
            } while (character != '\0' && character != '\n');
            ecx = WITH_CHAR(ecx, character);
            continue;
        }

        ecx = WITH_CHAR(ecx, character);
        uint32_t is_whitespace = ((struct ObjUntyped *)(ecx))->Token_IsInlineWhitespace();
        character = script_text[text_index];
        ecx = WITH_CHAR(ecx, character);
        if (is_whitespace != 0) {
            while (((struct ObjUntyped *)(ecx))->Token_IsInlineWhitespace() != 0) {
                character = script_text[text_index + 1];
                ++text_index;
                ecx = WITH_CHAR(ecx, character);
            }
            continue;
        }

        if (character == '\n') {
            if (token_count <= 0 || token_slot[-TOKEN_SIZE] != '\n') {
                lib_sprintf(token_slot, (const char *)g_lineBreakToken);
                token_slot += TOKEN_SIZE;
                ++token_count;
            }
            for (;;) {
                character = script_text[text_index];
                ecx = WITH_CHAR(ecx, character);
                if (character != '\n' && ((struct ObjUntyped *)(ecx))->Token_IsInlineWhitespace() == 0) {
                    break;
                }
                ++text_index;
            }
            continue;
        }

        if (((struct ObjUntyped *)(ecx))->Token_IsDelimiter() != 0) {
            ecx = (uint32_t)(uintptr_t)token_slot;
            lib_sprintf(token_slot, (const char *)g_characterFormat, (int)(int8_t)script_text[text_index]);
            ++text_index;
        } else {
            memset(token_slot, 0, TOKEN_SIZE);
            ecx = (uint8_t)script_text[text_index];
            int32_t token_length = 0;
            while (((struct ObjUntyped *)(ecx))->Token_IsInlineWhitespace() == 0) {
                character = script_text[text_index];
                ecx = WITH_CHAR(ecx, character);
                if (character == '\n' || character == '\0' || ((struct ObjUntyped *)(ecx))->Token_IsDelimiter() != 0) {
                    break;
                }
                if (token_length < TOKEN_SIZE - 1) {
                    token_slot[token_length] = script_text[text_index];
                    ecx = (uint32_t)(uintptr_t)token_slot;
                } else if (token_length == TOKEN_SIZE - 1) {
                    Dialog_ShowError(g_foundTooLongTokenTruncatingMayResultWarning, token_slot);
                }
                character = script_text[text_index + 1];
                ++token_length;
                ++text_index;
                ecx = WITH_CHAR(ecx, character);
            }
            ecx = (uint32_t)token_count + 1;
        }
        ++token_count;
        token_slot += TOKEN_SIZE;
    }
    return token_count;
}

/* 0x4532e0 */
uint32_t ObjUntyped::Token_Classify(void)
{
    char * token_text = (char *)this;
    uint32_t token_length;
    uint32_t text_index;
    uint32_t decimal_points;
    unsigned char character;

    if (token_text == NULL)
        return 0;

    character = (unsigned char)token_text[0];
    if (character == 0)
        return 0;
    if (character == '\n')
        return 1;
    if (character == '$')
        return 6;

    if (((struct ObjUntyped *)(((uint32_t)(uintptr_t)token_text & ~0xffu) | character))->Token_IsDelimiter() != 0)
        return 2;
    if (((struct ObjUntyped *)(token_text))->Token_IsKeyword() != 0)
        return 5;

    if (character != '-') {
        if ((char)character < '0' || (char)character > '9')
            return 3;
    }

    token_length = 0;
    while (token_text[token_length] != '\0')
        ++token_length;

    decimal_points = 0;
    text_index = 1;
    if (token_length <= text_index)
        return 4;

    for (;;) {
        character = (unsigned char)token_text[text_index];
        if ((char)character < '0' || (char)character > '9') {
            if (character != '.')
                return 3;
            ++decimal_points;
            if (decimal_points > 1)
                return 3;
        }

        ++text_index;
        token_length = 0;
        while (token_text[token_length] != '\0')
            ++token_length;
        if (text_index >= token_length)
            return decimal_points != 0 ? 7 : 4;
    }
}

/* 0x4533c0 */
uint32_t ObjUntyped::Script_ParseWeaponType(void)
{
    void * weapon_name = (void *)this;
    const char *name_cursor = (const char *)weapon_name;
    const char *keyword_cursor;
    int comparison;

    keyword_cursor = g_grenadeWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_GRENADE;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_flamethrowerWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_FLAME_THROWER;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_bazookaWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_BAZOOKA;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_mortarWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_MORTAR;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_rifleWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_RIFLE;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_autorifleWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_AUTO_RIFLE;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_mineWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_MINE;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_explosiveWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_EXPLOSIVE;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_detonatorWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_DETONATOR;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_sweeperWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_MINE_SWEEPER;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_lureWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_LURE;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_flagWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_FLAG;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_greenflagWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_GREEN_FLAG;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_tanflagWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_TAN_FLAG;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_blueflagWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_BLUE_FLAG;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_grayflagWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_GRAY_FLAG;
    }

    name_cursor = (const char *)weapon_name;
    keyword_cursor = g_greyflagWeaponName;
    comparison = 0;
    while (1) {
        char name_char = *name_cursor;
        char keyword_char = *keyword_cursor;
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        if (name_char == 0) {
            comparison = 0;
            break;
        }
        name_char = name_cursor[1];
        keyword_char = keyword_cursor[1];
        if (name_char != keyword_char) {
            comparison = -1;
            break;
        }
        name_cursor += 2;
        keyword_cursor += 2;
        if (name_char == 0) {
            comparison = 0;
            break;
        }
    }
    if (comparison == 0) {
        return WEAPON_GRAY_FLAG;
    }

    return 0;
}

/* 0x453820 */
uint32_t ObjUntyped::Script_ParseArmyColor(void)
{
    const char * army_name = (const char *)this;

    if (strcmp(army_name, g_greenKeyword) == 0)
        return 0;
    if (strcmp(army_name, g_tanKeyword) == 0)
        return 1;
    if (strcmp(army_name, g_blueKeyword) == 0)
        return 2;
    if (strcmp(army_name, g_greyKeyword) == 0 || strcmp(army_name, g_grayKeyword) == 0)
        return 3;

    Dialog_ShowError(g_unknownArmyTypeError, army_name);
    return UINT32_MAX;
}

/* 0x453980 */
int32_t AM_FASTCALL Event_PackItemAndWeapon(int32_t item_number, int32_t weapon_type)
{
    return (item_number << 16) + weapon_type + 0x80;
}

/* 0x453990 */
int32_t AM_FASTCALL Event_PackItemPair(int32_t first_item_number, int32_t second_item_number)
{
    return (first_item_number << 16) + second_item_number;
}

/* 0x4539a0 */
int32_t AM_FASTCALL Event_PackItemAndArmy(int32_t item_number, int32_t army_slot)
{
    int32_t *player_table = &g_netConnection->army_by_slot;
    int32_t player_entry = player_table[army_slot];
    return player_entry + (item_number << 8);
}

/* 0x4539c0 */
uint32_t AM_FASTCALL Event_FormatDescription(uint32_t event_type, int32_t event_number, void *description_buffer)
{

    switch (event_type) {
    case 0:
        return lib_sprintf((char *)(description_buffer), g_tileenteredEventNumFormat, event_number);
    case 1:
        if (((struct ObjUntyped *)(event_number))->Pad_GetName() != 0) {
            return lib_sprintf((char *)(description_buffer), g_onFormat, (const char *)(uintptr_t)((struct ObjUntyped *)(event_number))->Pad_GetName());
        }
        return lib_sprintf((char *)(description_buffer), g_unnamedEventPadactivatedFormat, event_number);
    case 2:
        if (((struct ObjUntyped *)(event_number))->Pad_GetName() != 0) {
            return lib_sprintf((char *)(description_buffer), g_offFormat, (const char *)(uintptr_t)((struct ObjUntyped *)(event_number))->Pad_GetName());
        }
        return lib_sprintf((char *)(description_buffer), g_unnamedEventPaddeactivatedFormat, event_number);
    case 3:
    case 4:
    case 5:
    case 6: {
        static const char *const named_formats[] = {g_killedFormat, g_hitFormat, g_visonFormat, g_visoffFormat};
        static const char *const unnamed_formats[] = {g_unnamedEventItemdestroyedFormat, g_unnamedEventItemdamagedFormat, g_unnamedEventItemvisonFormat, g_unnamedEventItemvisoffFormat};
        if (event_number >= 1 && event_number <= (int32_t)g_registeredItemCount) {
            const char (*names)[0x20] = (const char (*)[0x20])g_itemNameTableBase;
            return lib_sprintf((char *)(description_buffer), named_formats[event_type - 3], names[event_number]);
        }
        return lib_sprintf((char *)(description_buffer), unnamed_formats[event_type - 3], event_number);
    }
    case 7:
        *(char *)description_buffer = '\0';
        return 0;
    case 8: {
        const struct ControlEventName *control_names = (const struct ControlEventName *)(g_controlEventNames);
        int32_t control_count = (int32_t)g_controlEventCount;
        for (int32_t i = 0; i < control_count; ++i) {
            if (control_names[i].event_id == event_number) {
                return lib_sprintf((char *)(description_buffer), control_names[i].name);
            }
        }
        return lib_sprintf((char *)(description_buffer), g_unnamedEventControlFormat, event_number);
    }
    case 9:
        return lib_sprintf((char *)(description_buffer), g_pickupSomethingText);
    case 10:
        return lib_sprintf((char *)(description_buffer), g_dropSomethingText);
    case 17:
        return lib_sprintf((char *)(description_buffer), g_eventKilledsargeFormat, event_number);
    default:
        return lib_sprintf((char *)(description_buffer), g_eventTypeNumFormat, (int32_t)event_type, event_number);
    }
}

/* 0x453c80 */
static int Event_NameEquals(const char *a, const char *b)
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

static int32_t str_len(const char *s)
{
    int32_t n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

/* 0x453c80 */
int32_t AM_FASTCALL Event_ParseName(char *event_name, int32_t *event_type_out, int32_t *event_id_out)
{
    const char *wildcard_name = (const char *)g_eventWildcardName;
    char *name_suffix;
    int32_t resolved_id;

    if (Event_NameEquals(event_name, g_nullKeyword)) {
        *event_type_out = 8;
        *event_id_out = -2;
        return 1;
    }
    if (Event_NameEquals(event_name, wildcard_name)) {
        *event_type_out = 8;
        *event_id_out = -1;
        return 1;
    }

    if (crt_strncmp(event_name, (const char *)g_onEventPrefix, 3) == 0) {
        *event_type_out = 1;
        name_suffix = event_name + 3;
        goto	parse_pad;
    }
    if (crt_strncmp(event_name, g_offEventPrefix, 4) == 0) {
        *event_type_out = 2;
        name_suffix = event_name + 4;
        goto	parse_pad;
    }

    if (crt_strncmp(event_name, (const char *)g_goEventPrefix, 3) == 0) {
        *event_type_out = 11;
        name_suffix = event_name + 3;
        goto	parse_item_ge0;
    }
    if (crt_strncmp(event_name, g_stopEventPrefix, 5) == 0) {
        *event_type_out = 12;
        name_suffix = event_name + 5;
        goto	parse_item_ge0;
    }
    if (crt_strncmp(event_name, g_doneEventPrefix, 5) == 0) {
        *event_type_out = 13;
        name_suffix = event_name + 5;
        goto	parse_item_ge0;
    }

    if (crt_strncmp(event_name, g_hitEventPrefix, 4) == 0) {
        *event_type_out = 4;
        name_suffix = event_name + 4;
        goto	parse_item_gt0;
    }
    if (crt_strncmp(event_name, g_killedEventPrefix, 7) == 0) {
        *event_type_out = 3;
        name_suffix = event_name + 7;
        goto	parse_item_gt0;
    }
    if (crt_strncmp(event_name, g_visoffEventPrefix, 7) == 0) {
        *event_type_out = 6;
        name_suffix = event_name + 7;
        goto	parse_item_gt0;
    }
    if (crt_strncmp(event_name, g_visonEventPrefix, 6) == 0) {
        *event_type_out = 5;
        name_suffix = event_name + 6;
        goto	parse_item_gt0;
    }

    if (crt_strncmp(event_name, g_getEventPrefix, 4) == 0) {
        int32_t name_length;
        name_length = str_len(event_name);
        int32_t separator_index;
        separator_index = 0;
        int32_t name_index;
        *event_type_out = 9;
        for (name_index = 4; name_index < name_length; name_index++) {
            if (event_name[name_index] == '_') {
                separator_index = name_index;
            }
        }
        if (separator_index == 0) {
            Dialog_ShowError(g_getEventMustHaveSecondUnderlineError);
            return -1;
        }
        event_name[separator_index] = '\0';
        resolved_id = ((struct ObjUntyped *)(event_name + 4))->Script_FindItemNumber();
        if (resolved_id > 0) {
            uint32_t weapon_type;
            weapon_type = ((struct ObjUntyped *)(event_name + separator_index + 1))->Script_ParseWeaponType();
            int32_t second_item_number;
            if (weapon_type != 0U) {
                *event_id_out = Event_PackItemAndWeapon(resolved_id, (int32_t)weapon_type);
                event_name[separator_index] = '_';
                return 1;
            }
            second_item_number = ((struct ObjUntyped *)(event_name + separator_index + 1))->Script_FindItemNumber();
            if (second_item_number > 0) {
                *event_id_out = Event_PackItemPair(resolved_id, second_item_number);
                event_name[separator_index] = '_';
                return 1;
            }
            if (second_item_number != 0) {
                Dialog_ShowError(g_unknownItemNameOrTypeGetEventWarning, event_name + separator_index + 1);
            }
            *event_id_out = 0;
            return 1;
        }
        if (resolved_id != 0) {
            Dialog_ShowError(g_unknownItemNameGetEventWarning, event_name + 4);
        }
        *event_type_out = 8;
        *event_id_out = -2;
        return 1;
    }

    if (crt_strncmp(event_name, g_dropEventPrefix, 5) == 0) {
        int32_t name_length;
        name_length = str_len(event_name);
        int32_t separator_index;
        separator_index = 0;
        int32_t name_index;
        *event_type_out = 10;
        for (name_index = 5; name_index < name_length; name_index++) {
            if (event_name[name_index] == '_') {
                separator_index = name_index;
            }
        }
        if (separator_index == 0) {
            Dialog_ShowError(g_dropEventMustHaveSecondUnderlineError);
            return -1;
        }
        event_name[separator_index] = '\0';
        resolved_id = ((struct ObjUntyped *)(event_name + 5))->Script_FindItemNumber();
        if (resolved_id > 0) {
            uint32_t weapon_type;
            weapon_type = ((struct ObjUntyped *)(event_name + separator_index + 1))->Script_ParseWeaponType();
            int32_t second_item_number;
            if (weapon_type != 0U) {
                *event_id_out = Event_PackItemAndWeapon(resolved_id, (int32_t)weapon_type);
                event_name[separator_index] = '_';
                return 1;
            }
            second_item_number = ((struct ObjUntyped *)(event_name + separator_index + 1))->Script_FindItemNumber();
            if (second_item_number > 0) {
                *event_id_out = Event_PackItemPair(resolved_id, second_item_number);
                event_name[separator_index] = '_';
                return 1;
            }
            if (second_item_number != 0) {
                Dialog_ShowError(g_unknownItemNameOrTypeDropEventWarning, event_name + separator_index + 1);
            }
            *event_id_out = 0;
            return 1;
        }
        if (resolved_id != 0) {
            Dialog_ShowError(g_unknownItemNameDropEventWarning, event_name + 4);
        }
        *event_type_out = 8;
        *event_id_out = -2;
        return 1;
    }

    if (crt_strncmp(event_name, g_axedEventPrefix, 5) == 0) {
        int32_t name_length;
        name_length = str_len(event_name);
        int32_t separator_index;
        separator_index = 0;
        int32_t name_index;
        *event_type_out = 17;
        for (name_index = 5; name_index < name_length; name_index++) {
            if (event_name[name_index] == '_') {
                separator_index = name_index;
            }
        }
        if (separator_index == 0) {
            Dialog_ShowError(g_axedEventMustHaveSecondUnderlineError);
            return -1;
        }
        event_name[separator_index] = '\0';
        resolved_id = ((struct ObjUntyped *)(event_name + 5))->Script_FindItemNumber();
        if (resolved_id > 0) {
            int32_t army_color;
            army_color = (int32_t)((struct ObjUntyped *)(event_name + separator_index + 1))->Script_ParseArmyColor();
            if (army_color < 0) {
                Dialog_ShowError(g_unknownArmyNameAxedEventError, event_name + separator_index + 1);
                return -1;
            }
            *event_id_out = Event_PackItemAndArmy(resolved_id, (int32_t)((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(army_color));
            event_name[separator_index] = '_';
            return 1;
        }
        if (resolved_id != 0) {
            Dialog_ShowError(g_unknownItemNameAxedEventWarning, event_name + 4);
        }
        *event_type_out = 8;
        *event_id_out = -2;
        return 1;
    }

    {
        int32_t name_length;
        name_length = str_len(event_name);
        int32_t name_index;
        for (name_index = 0; name_index < name_length; name_index++) {
            if (event_name[name_index] == '_') {
                Dialog_ShowError(g_unexpectedUnderscoreFoundEventNameError, event_name);
                return -1;
            }
        }
    }
    *event_type_out = 8;
    if (Event_NameEquals(event_name, wildcard_name)) {
        *event_id_out = -1;
        return 1;
    }
    resolved_id = (int32_t)((struct ObjUntyped *)(event_name))->Event_RegisterControlName();
    *event_id_out = resolved_id;
    if (resolved_id >= 0) {
        return 1;
    }
    Dialog_ShowError(g_gettingEventNumberFromNameError, event_name);
    return -1;

parse_pad:
    if (Event_NameEquals(name_suffix, wildcard_name)) {
        *event_id_out = -1;
        return 1;
    }
    resolved_id = ((struct ObjUntyped *)(name_suffix))->Pad_FindByName();
    *event_id_out = resolved_id;
    if (resolved_id >= 0) {
        return 1;
    }
    Dialog_ShowError(g_unknownEventItemWarning, event_name);
    *event_type_out = 8;
    *event_id_out = -2;
    return 1;

parse_item_ge0:
    if (Event_NameEquals(name_suffix, wildcard_name)) {
        *event_id_out = -1;
        return 1;
    }
    resolved_id = ((struct ObjUntyped *)(name_suffix))->Script_FindItemNumber();
    *event_id_out = resolved_id;
    if (resolved_id >= 0) {
        return 1;
    }
    Dialog_ShowError(g_unknownEventItemWarning, event_name);
    *event_type_out = 8;
    *event_id_out = -2;
    return 1;

parse_item_gt0:
    if (Event_NameEquals(name_suffix, wildcard_name)) {
        *event_id_out = -1;
        return 1;
    }
    resolved_id = ((struct ObjUntyped *)(name_suffix))->Script_FindItemNumber();
    *event_id_out = resolved_id;
    if (resolved_id > 0) {
        return 1;
    }
    if (resolved_id != 0) {
        Dialog_ShowError(g_unknownEventItemWarning, event_name);
    }
    *event_type_out = 8;
    *event_id_out = -2;
    return 1;
}

/* 0x454540 */
int32_t AM_FASTCALL CompoundEvent_ParseParticipants(int32_t tokens, int32_t token_count, struct CompoundEvent *compound_event)
{

    int32_t event_id = 0;
    int32_t event_type = 0;
    struct CompoundEvent *obj;
    struct ScriptToken *tok;
    int32_t consumed_tokens = 0;

    if (token_count < 1) {
        Dialog_ShowError(g_notEnoughTokensEventListError);
        return -1;
    }

    obj = compound_event;
    tok = (struct ScriptToken *)(uintptr_t)tokens;

    for (;;) {
        if (((struct ObjUntyped *)(tok->text))->Token_Classify() != 3) {
            break;
        }
        if (obj->participant_count == 0x10) {
            Dialog_ShowError(g_tooManyEventsSingleCompoundEventError);
            Token_ComputeContextStart(event_id, consumed_tokens);
            return -1;
        }
        if (Event_ParseName(tok->text, &event_type, &event_id) < 0) {
            Dialog_ShowError(g_notAbleDecipherEventError, (uint32_t)(uintptr_t)tok);
            Token_ComputeContextStart(tokens, consumed_tokens);
            return -1;
        }
        obj->participant_types[obj->participant_count] = event_type;
        obj->participant_ids[obj->participant_count] = event_id;
        obj->participant_count += 1;
        tok++;
        consumed_tokens += 1;
        if (consumed_tokens >= token_count) {
            break;
        }
    }

    return consumed_tokens;
}

/* 0x454640 */
uint32_t AM_FASTCALL Token_Expect(char *token_buffer, int32_t token_count, int32_t *token_index_out, const char *expected_token)
{

    int32_t token_index = *token_index_out;
    if (token_index == token_count) {
        return 0xffffffffu;
    }

    char *actual_token = &token_buffer[token_index * 32];
    if (strcmp(actual_token, expected_token) != 0) {
        Dialog_ShowError(g_wasLookingTokenButFoundTokenError, expected_token, actual_token);
        Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, *token_index_out);
        return 0xffffffffu;
    }

    *token_index_out = token_index + 1;
    return 0;
}

/* 0x4546d0 */
uint32_t AM_FASTCALL Script_ParseItemId(void *tokens, int32_t token_count, void *item_id_out)
{
    uint32_t token_address = (uint32_t)tokens;
    uint32_t available_tokens = (uint32_t)token_count;
    uint32_t eax;
    uint32_t esi;
    uint32_t bl;
    uint32_t cl;
    uint32_t *item_pointer;

    if (available_tokens == 0) {
        return 0xffffffff;
    }

    {
        const char *token_cursor = (const char *)token_address;
        const char *keyword_cursor = (const char *)g_greenKeyword;
        int keyword_match = 1;
        while (1) {
            if (token_cursor[0] != keyword_cursor[0]) { keyword_match = 0; break; }
            if (token_cursor[0] == 0) break;
            if (token_cursor[1] != keyword_cursor[1]) { keyword_match = 0; break; }
            if (token_cursor[1] == 0) break;
            token_cursor += 2;
            keyword_cursor += 2;
        }
        if (keyword_match) {
            *(uint32_t *)item_id_out = 0xfffffffe;
            return 1;
        }
    }

    {
        const char *token_cursor = (const char *)token_address;
        const char *keyword_cursor = (const char *)g_tanKeyword;
        int keyword_match = 1;
        while (1) {
            if (token_cursor[0] != keyword_cursor[0]) { keyword_match = 0; break; }
            if (token_cursor[0] == 0) break;
            if (token_cursor[1] != keyword_cursor[1]) { keyword_match = 0; break; }
            if (token_cursor[1] == 0) break;
            token_cursor += 2;
            keyword_cursor += 2;
        }
        if (keyword_match) {
            *(uint32_t *)item_id_out = 0xfffffffd;
            return 1;
        }
    }

    {
        const char *token_cursor = (const char *)token_address;
        const char *keyword_cursor = (const char *)g_blueKeyword;
        int keyword_match = 1;
        while (1) {
            if (token_cursor[0] != keyword_cursor[0]) { keyword_match = 0; break; }
            if (token_cursor[0] == 0) break;
            if (token_cursor[1] != keyword_cursor[1]) { keyword_match = 0; break; }
            if (token_cursor[1] == 0) break;
            token_cursor += 2;
            keyword_cursor += 2;
        }
        if (keyword_match) {
            *(uint32_t *)item_id_out = 0xfffffffc;
            return 1;
        }
    }

    {
        const char *token_cursor = (const char *)token_address;
        const char *keyword_cursor = (const char *)g_grayKeyword;
        int keyword_match = 1;
        while (1) {
            if (token_cursor[0] != keyword_cursor[0]) { keyword_match = 0; break; }
            if (token_cursor[0] == 0) break;
            if (token_cursor[1] != keyword_cursor[1]) { keyword_match = 0; break; }
            if (token_cursor[1] == 0) break;
            token_cursor += 2;
            keyword_cursor += 2;
        }
        if (keyword_match) {
            *(uint32_t *)item_id_out = 0xfffffffb;
            return 1;
        }
    }

    {
        const char *token_cursor = (const char *)token_address;
        const char *keyword_cursor = (const char *)g_meKeyword;
        int keyword_match = 1;
        while (1) {
            if (token_cursor[0] != keyword_cursor[0]) { keyword_match = 0; break; }
            if (token_cursor[0] == 0) break;
            if (token_cursor[1] != keyword_cursor[1]) { keyword_match = 0; break; }
            if (token_cursor[1] == 0) break;
            token_cursor += 2;
            keyword_cursor += 2;
        }
        if (keyword_match) {
            *(uint32_t *)item_id_out = 0xffffffff;
            return 1;
        }
    }

    {
        uint32_t token_class = ((struct ObjUntyped *)((int32_t)token_address))->Token_Classify();
        if (token_class != 3) {
            return 0xffffffff;
        }

        int32_t item_number = ((struct ObjUntyped *)((void *)token_address))->Script_FindItemNumber();
        if (item_number < 0) {
            Dialog_ShowError((const char *)g_unknownItemNameWarning, (const char *)token_address);
            *(uint32_t *)item_id_out = 0;
            return 1;
        }

        item_pointer = (uint32_t *)((struct ObjUntyped *)(item_number))->Script_GetItemByNumber();
        if (item_pointer != 0) {
            *(uint32_t *)item_id_out = *item_pointer;
            return 1;
        }

        if (item_number == 0) {
            *(uint32_t *)item_id_out = 0;
            return 1;
        }

        Dialog_ShowError((const char *)g_couldNotGetItemNumberError, item_number);
    }

    return 0xffffffff;
}

/* 0x4548f0 */
int32_t AM_FASTCALL Action_ParseLocation(struct ScriptToken *token_buffer, int32_t token_count, struct ScriptAction *action)
{
    int32_t token_index;
    int32_t pad_index;
    int32_t consumed_tokens;

    token_index = 0;
    if (((struct ObjUntyped *)(token_buffer[0].text))->Token_Classify() == 2) {
        if ((int32_t)Token_Expect((char *)((int32_t)token_buffer), token_count, &token_index, g_openParenthesisToken) < 0)
            return -1;
        if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4)
            return -1;
        action->position_x = (uint16_t)((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
        ++token_index;
        if ((int32_t)Token_Expect((char *)((int32_t)token_buffer), token_count, &token_index, g_commaToken) < 0)
            return -1;
        if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4)
            return -1;
        action->position_y = (uint16_t)((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
        ++token_index;
        if ((int32_t)Token_Expect((char *)((int32_t)token_buffer), token_count, &token_index, g_closeParenthesisToken) < 0)
            return -1;
        return token_index;
    }

    pad_index = ((struct ObjUntyped *)(token_buffer[token_index].text))->Pad_FindByName();
    if (pad_index >= 0) {
        if (Map_ReadPadPosition(((struct ObjUntyped *)(pad_index))->Pad_GetMapNumber(), &action->position_x) < 0) {
            Dialog_ShowError(g_getMapPadPositionError);
            return -1;
        }
        return token_index + 1;
    }

    consumed_tokens = (int32_t)Script_ParseItemId(token_buffer[0].text, token_count, &action->target_item_id);
    if (consumed_tokens < 0) {
        Dialog_ShowError(g_couldNotGetUidLocationError);
        return -1;
    }
    return consumed_tokens + token_index;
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
    if (token_equals(text, g_ignoreKeyword))
        return 0;
    if (token_equals(text, g_returnfireKeyword))
        return 1;
    if (token_equals(text, g_nestfireKeyword))
        return 4;
    if (token_equals(text, g_pronefireKeyword))
        return 5;
    if (token_equals(text, g_kneelfireKeyword))
        return 6;
    if (token_equals(text, g_standfireKeyword))
        return 7;
    if (token_equals(text, g_attackKeyword))
        return 3;
    if (token_equals(text, g_defendKeyword))
        return 2;
    if (token_equals(text, g_evadeKeyword))
        return 8;
    return -1;
}

/* 0x454a70 */
int32_t AM_FASTCALL Action_Parse(struct ScriptToken *token_buffer, int32_t token_count, struct ScriptAction *action)
{
    int32_t token_index;
    int32_t parsed, behavior;
    const char *command, *error, *error_token;

    token_index = 0;
    memset(action, 0, sizeof(*action));
    action->trigger_id = -2;
    if (token_count == 0)
        return -1;

    if (token_equals(token_buffer[0].text, g_setsargeweaponKeyword)) {
        token_index = 1;
        if (token_count == 1 || ((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() != 5)
            return -1;
        if (token_equals(token_buffer[token_index].text, g_primaryKeyword))
            action->weapon_slot = 0;
        else if (token_equals(token_buffer[token_index].text, g_secondaryKeyword))
            action->weapon_slot = 1;
        else if (token_equals(token_buffer[token_index].text, g_specialKeyword))
            action->weapon_slot = 2;
        else {
            error = g_unknownSargeWeaponError;
            error_token = token_buffer[token_index].text;
            goto	report_token_error;
        }
        ++token_index;
        if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 5)
            return -1;
        action->weapon_type = ((struct ObjUntyped *)(token_buffer[token_index].text))->Script_ParseWeaponType();
        if (action->weapon_type == 0) {
            error = g_unknownWeaponTypeError;
            error_token = token_buffer[token_index].text;
            goto	report_token_error;
        }
        ++token_index;
        if (((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4) {
            action->byte_operand = 0xff;
            return token_index;
        }
        action->byte_operand = (uint8_t)((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
        return token_index + 1;
    }
    if (token_equals(token_buffer[0].text, g_settriggerKeyword)) {
        action->action_code = 32;
        token_index = 1;
        if (token_count == 1)
            return -1;
        parsed = Event_ParseName(token_buffer[1].text, &action->trigger_type, &action->trigger_id);
        if (parsed >= 0)
            return token_index + parsed;
        goto	bad_event;
    }
    if (token_equals(token_buffer[0].text, g_triggerKeyword)) {
        token_index = 1;
        if (token_count == 1)
            return -1;
        parsed = Event_ParseName(token_buffer[1].text, &action->trigger_type, &action->trigger_id);
        if (parsed >= 0)
            return token_index + parsed;
        goto	bad_event;
    }
    if (token_equals(token_buffer[0].text, g_triggerdelayKeyword)) {
        token_index = 1;
        if (((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() == 4)
            goto	parse_trigger_delay;
        if (((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() == 7)
            goto	parse_trigger_delay;
        error = g_expectedNumberAfterTriggerdelayError;
        goto	report_error;
    }
    if (token_equals(token_buffer[0].text, g_showmessageKeyword)) {
        token_index = 1;
        if (token_count == 1 || ((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() != 6)
            return -1;
        parsed = ((struct ObjUntyped *)((uint32_t)(token_buffer[token_index].text + 1)))->Number_ParseNonnegativeInteger();
        action->message_table_dword = ((uint32_t *)g_scriptMessages)[parsed];
        action->message_operation = 1;
        return token_index + 1;
    }
    if (token_equals(token_buffer[0].text, g_dumpmessageKeyword)) {
        token_index = 1;
        if (token_count == 1 || ((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() != 6)
            return -1;
        parsed = ((struct ObjUntyped *)((uint32_t)(token_buffer[token_index].text + 1)))->Number_ParseNonnegativeInteger();
        action->message_table_dword = ((uint32_t *)g_scriptMessages)[parsed];
        action->message_operation = 0;
        return token_index + 1;
    }
    if (token_equals(token_buffer[0].text, g_audioKeyword)) {
        action->action_code = 20;
        token_index = 1;
        if (token_count == 1 || ((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() != 5)
            return -1;
        if (token_equals(token_buffer[token_index].text, g_highintensityKeyword)) {
            action->action_operand = 0;
            return token_index + 1;
        }
        if (token_equals(token_buffer[token_index].text, g_lowintensityKeyword)) {
            action->action_operand = 1;
            return token_index + 1;
        }
        error = g_didNotFindExpectedAudioSubcommandError;
        goto	report_error;
    }
    if (token_equals(token_buffer[0].text, g_cinemaKeyword)) {
        action->action_code = 18;
        token_index = 1;
        if (token_count == 1 || ((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() != 5)
            return -1;
        if (token_equals(token_buffer[token_index].text, g_enableKeyword)) {
            action->action_operand = 0;
            return token_index + 1;
        }
        if (token_equals(token_buffer[token_index].text, g_disableKeyword)) {
            action->action_operand = 1;
            return token_index + 1;
        }
        if (token_equals(token_buffer[token_index].text, g_scrolltoKeyword)) {
            ++token_index;
            action->action_operand = 2;
            parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
            if (parsed >= 0) {
                action->byte_operand = 100;
                token_index += parsed;
                if (token_index >= token_count)
                    return token_index;
                if (((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4)
                    return token_index;
                parsed = ((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
                action->byte_operand = (uint8_t)parsed;
                return token_index + 1;
            }
            error = g_findingLocationCinemaScrolltoError;
            goto	report_error;
        }
        if (token_equals(token_buffer[token_index].text, g_jumptoKeyword)) {
            ++token_index;
            action->action_operand = 3;
            parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
            if (parsed >= 0)
                return token_index + parsed;
            error = g_findingLocationCinemaJumptoError;
            goto	report_error;
        }
        error = g_didNotFindExpectedCinemaSubcommandError;
        goto	report_error;
    }
    if (token_equals(token_buffer[0].text, g_playstreamKeyword)) {
        action->action_code = 13;
        token_index = 1;
        if (token_count == 1)
            return -1;
        if (((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() == 4)
            action->action_reference = ((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
        else
            action->action_reference = ((struct ObjUntyped *)(token_buffer[token_index].text))->Audio_FindSoundIdByName();
        ++token_index;
        if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 3) {
            action->item_id = 0;
            return token_index;
        }
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitPlayStreamAboutError;
        goto	report_error;
    }
    if (token_equals(token_buffer[0].text, g_playsoundloopKeyword)) {
        action->action_code = 29;
        goto	parse_sound_loop;
    }
    if (token_equals(token_buffer[0].text, g_endsoundloopKeyword)) {
        action->action_code = 30;
        goto	parse_sound_loop;
    }
    if (crt_strncmp(token_buffer[0].text, g_invulnerableKeyword, 12) == 0) {
        action->action_code = 27;
        return 1;
    }
    if (crt_strncmp(token_buffer[0].text, g_vulnerableKeyword, 10) == 0) {
        action->action_code = 28;
        return 1;
    }

    command = token_buffer[token_index].text;
    if (token_equals(command, g_healKeyword)) {
        ++token_index;
        action->action_code = 5;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0) {
            token_index += parsed;
            if (token_index >= token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4) {
                action->action_operand = 100;
                return token_index;
            }
            parsed = ((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
            action->action_operand = parsed;
            return token_index + 1;
        }
        error = g_unableFindUnitHealError;
        goto	report_error;
    }
    if (token_equals(command, g_setusercontrolKeyword)) {
        action->action_code = 6;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitSetUserControlError;
        goto	report_error;
    }
    if (token_equals(command, g_setaicontrolKeyword)) {
        action->action_code = 7;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitSetAiControlError;
        goto	report_error;
    }
    if (token_equals(command, g_mergeunitsKeyword)) {
        ++token_index;
        action->action_code = 4;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0) {
            token_index += parsed;
            parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->target_item_id);
            if (parsed >= 0)
                return token_index + parsed;
            error = g_unableFindSecondUnitMergeError;
            goto	report_error;
        }
        error = g_unableFindFirstUnitMergeError;
        goto	report_error;
    }
    if (token_equals(command, g_deployKeyword)) {
        action->action_code = 2;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed < 0) {
            error = g_unableFindUnitOrderError;
            goto	report_error;
        }
        token_index += parsed;
        if (token_equals(token_buffer[token_index].text, g_atmodeKeyword))
            goto	parse_deploy_mode;
        parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
        if (parsed >= 0) {
            token_index += parsed;
            goto	parse_deploy_mode;
        }
        error = g_findingLocationDeploymentError;
        goto	report_error;
    }
    if (token_equals(command, g_undeployKeyword)) {
        action->action_code = 3;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitOrderError;
        goto	report_error;
    }
    if (token_equals(command, g_rechargeKeyword)) {
        action->action_code = 9;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0) {
            token_index += parsed;
            if (token_equals(token_buffer[token_index].text, g_healthKeyword)) {
                action->action_operand = 1;
                return token_index + 1;
            }
            if (token_equals(token_buffer[token_index].text, g_airstrikeKeyword)) {
                action->action_operand = 2;
                return token_index + 1;
            }
            if (token_equals(token_buffer[token_index].text, g_airreconKeyword)) {
                action->action_operand = 3;
                return token_index + 1;
            }
            error = g_badRechargeLabelError;
            goto	report_error;
        }
        error = g_unableFindUnitOrderError;
        goto	report_error;
    }
    if (token_equals(command, g_showbmpKeyword)) {
        ++token_index;
        if (token_index == token_count)
            return -1;
        if (((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 6)
            return -1;
        parsed = ((struct ObjUntyped *)((uint32_t)(token_buffer[token_index].text + 1)))->Number_ParseNonnegativeInteger();
        action->message_operation = 2;
        action->message_table_dword = ((uint32_t *)g_scriptMessages)[parsed];
        return token_index + 1;
    }
    if (token_equals(command, g_visibleKeyword)) {
        action->action_code = 24;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitOrderError;
        goto	report_error;
    }
    if (token_equals(command, g_invisibleKeyword)) {
        action->action_code = 25;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitOrderError;
        goto	report_error;
    }
    if (token_equals(command, g_nukeKeyword)) {
        action->action_code = 16;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitNukeError;
        goto	report_error;
    }
    if (token_equals(command, g_makestrategicKeyword)) {
        action->action_code = 22;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitMakestrategicError;
        goto	report_error;
    }
    if (token_equals(command, g_makenonstrategicKeyword)) {
        action->action_code = 23;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableFindUnitMakenonstrategicError;
        goto	report_error;
    }
    if (token_equals(command, g_airstrikeKeyword)) {
        ++token_index;
        action->action_code = 11;
        parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_findingLocationAirstrikeError;
        goto	report_error;
    }
    if (token_equals(command, g_airdropKeyword)) {
        ++token_index;
        action->action_code = 26;
        parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
        if (parsed >= 0) {
            token_index += parsed;
            parsed = ((struct ObjUntyped *)(token_buffer[token_index].text))->Script_ParseArmyColor();
            action->action_operand = parsed;
            if (parsed >= 0)
                return token_index + 1;
            error = g_findArmyAirdropCommandError;
            goto	report_error;
        }
        error = g_findingLocationAirdropError;
        goto	report_error;
    }
    if (token_equals(command, g_allyKeyword)) {
        ++token_index;
        action->action_code = 19;
        if (token_index == token_count)
            return -1;
        parsed = ((struct ObjUntyped *)(token_buffer[token_index].text))->Script_ParseArmyColor();
        action->action_operand = parsed;
        if (parsed < 0) {
            error = g_findArmyAllyCommandError;
            goto	report_error;
        }
        ++token_index;
        if (token_index == token_count)
            return -1;
        parsed = ((struct ObjUntyped *)(token_buffer[token_index].text))->Script_ParseArmyColor();
        action->byte_operand = (uint8_t)parsed;
        if ((int8_t)parsed >= 0)
            return token_index + 1;
        error = g_findArmyAllyCommandError;
        goto	report_error;
    }
    if (token_equals(command, g_unallyKeyword)) {
        ++token_index;
        action->action_code = 21;
        if (token_index == token_count)
            return -1;
        parsed = ((struct ObjUntyped *)(token_buffer[token_index].text))->Script_ParseArmyColor();
        action->action_operand = parsed;
        if (parsed < 0) {
            error = g_findArmyUnallyCommandError;
            goto	report_error;
        }
        ++token_index;
        if (token_index == token_count)
            return -1;
        parsed = ((struct ObjUntyped *)(token_buffer[token_index].text))->Script_ParseArmyColor();
        action->byte_operand = (uint8_t)parsed;
        if ((int8_t)parsed >= 0)
            return token_index + 1;
        error = g_findArmyUnallyCommandError;
        goto	report_error;
    }
    if (token_equals(command, g_explodeKeyword)) {
        ++token_index;
        action->action_code = 14;
        parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
        if (parsed >= 0) {
            token_index += parsed;
            if (token_index >= token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4) {
                action->action_operand = -1;
                return token_index;
            }
            goto	parse_optional_number;
        }
        error = g_findingLocationExplosionError;
        goto	report_error;
    }
    if (token_equals(command, g_removeobjectKeyword)) {
        action->action_code = 15;
        ++token_index;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0)
            return token_index + parsed;
        error = g_unableGetObjectFromNameError;
        error_token = token_buffer[token_index].text;
        goto	report_token_error;
    }
    if (token_equals(command, g_placeobjectKeyword)) {
        ++token_index;
        action->action_code = 17;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0) {
            token_index += parsed;
            parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
            if (parsed >= 0)
                return token_index + parsed;
            error = g_findingLocationObjectPlacementError;
            goto	report_error;
        }
        error = g_unableFindObjectPlaceError;
        goto	report_error;
    }
    if (token_equals(command, g_notifyKeyword)) {
        ++token_index;
        action->action_code = 31;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0) {
            token_index += parsed;
            parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->target_item_id);
            if (parsed >= 0) {
                token_index += parsed;
                if (token_index >= token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 4) {
                    action->action_operand = -1;
                    return token_index;
                }
                goto	parse_optional_number;
            }
            error = g_findingLocationObjectPlacementError;
            goto	report_error;
        }
        error = g_unableFindObjectPlaceError;
        goto	report_error;
    }
    if (token_equals(command, g_resurrectKeyword)) {
        ++token_index;
        action->action_code = 10;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed >= 0) {
            token_index += parsed;
            parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
            if (parsed >= 0)
                return token_index + parsed;
            error = g_findingLocationResurrectionError;
            goto	report_error;
        }
        error = g_unableFindItemResurrectError;
        goto	report_error;
    }
    if (token_equals(command, g_orderKeyword)) {
        action->behavior = -1;
        action->atmode_behavior = -1;
        ++token_index;
        action->action_reference = -2;
        parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->item_id);
        if (parsed < 0) {
            error = g_unableFindUnitOrderError;
            goto	report_error;
        }
        token_index += parsed;
        if (token_index == token_count)
            return -1;
        if (((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 5)
            return -1;
        if (token_equals(token_buffer[token_index].text, g_followKeyword)) {
            action->action_code = 8;
            ++token_index;
            parsed = Script_ParseItemId(token_buffer[token_index].text, token_count - token_index, &action->target_item_id);
            if (parsed < 0) {
                error = g_unableFindUnitFollowError;
                goto	report_error;
            }
            token_index += parsed;
            if ((int32_t)Token_Expect((char *)token_buffer, token_count, &token_index, g_inmodeKeyword) < 0)
                return -1;
            if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 5)
                return -1;
            behavior = parse_behavior(token_buffer[token_index].text);
            if (behavior < 0)
                goto	bad_behavior;
            action->behavior = behavior;
            ++token_index;
            if (!token_equals(token_buffer[token_index].text, g_thenKeyword))
                return token_index;
            ++token_index;
            if (token_index == token_count)
                return -1;
            goto	order_tail;
        }
        if (token_equals(token_buffer[token_index].text, g_gotoKeyword)) {
            ++token_index;
            action->action_code = 1;
            action->behavior = 2;
            action->atmode_behavior = 2;
            parsed = Action_ParseLocation(&token_buffer[token_index], token_count - token_index, action);
            if (parsed < 0) {
                error = g_findingGotoLocationError;
                goto	report_error;
            }
            token_index += parsed;
            if (token_index == token_count)
                return -1;
            if (token_equals(token_buffer[token_index].text, g_slowKeyword)) {
                action->action_operand = 1;
                ++token_index;
            }
            if (token_index == token_count)
                return -1;
            if (token_equals(token_buffer[token_index].text, g_inmodeKeyword)) {
                ++token_index;
                if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 5)
                    return -1;
                behavior = parse_behavior(token_buffer[token_index].text);
                if (behavior < 0)
                    goto	bad_behavior;
                action->behavior = behavior;
                ++token_index;
            }
            if ((int32_t)Token_Expect((char *)token_buffer, token_count, &token_index, g_thenKeyword) < 0)
                return -1;
            goto	order_tail;
        }
        error = g_unkownOrderNameError;
        error_token = token_buffer[token_index].text;
        goto	report_token_error;
    }
    Dialog_ShowError(g_unknownActionKeywordError, command);
    return -1;

parse_trigger_delay:
    parsed = ((struct ObjUntyped *)(token_buffer[token_index].text))->Number_ParseTenths();
    action->trigger_delay = parsed;
    if (parsed >= 0) {
        ++token_index;
        if (token_index == token_count)
            return -1;
        parsed = Event_ParseName(token_buffer[token_index].text, &action->trigger_type, &action->trigger_id);
        if (parsed >= 0)
            return token_index + parsed;
        goto	bad_event;
    }
    error = g_negativeTimeSetTriggerdelayError;
    goto	report_error;

parse_sound_loop:
    if (token_count == 1)
        return -1;
    if (((struct ObjUntyped *)(token_buffer[1].text))->Token_Classify() == 4)
        action->action_reference = ((struct ObjUntyped *)((uint32_t)token_buffer[1].text))->Number_ParseNonnegativeInteger();
    else
        action->action_reference = ((struct ObjUntyped *)(token_buffer[1].text))->Audio_FindSoundIdByName();
    action->item_id = 0;
    return 2;

parse_deploy_mode:
    if ((int32_t)Token_Expect((char *)token_buffer, token_count, &token_index, g_atmodeKeyword) < 0)
        return -1;
    if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 5)
        return -1;
    behavior = parse_behavior(token_buffer[token_index].text);
    if (behavior < 0)
        goto	bad_behavior;
    action->atmode_behavior = behavior;
    return token_index + 1;

parse_optional_number:
    action->action_operand = ((struct ObjUntyped *)((uint32_t)token_buffer[token_index].text))->Number_ParseNonnegativeInteger();
    return token_index + 1;

order_tail:
    behavior = -1;
    if (token_equals(token_buffer[token_index].text, g_atmodeKeyword)) {
        ++token_index;
        if (token_index == token_count || ((struct ObjUntyped *)(token_buffer[token_index].text))->Token_Classify() != 5)
            return -1;
        behavior = parse_behavior(token_buffer[token_index].text);
        if (behavior < 0)
            goto	bad_behavior;
        action->atmode_behavior = behavior;
        ++token_index;
    }
    if (token_equals(token_buffer[token_index].text, g_triggerKeyword)) {
        ++token_index;
        if (token_index == token_count)
            return -1;
        parsed = Event_ParseName(token_buffer[token_index].text, &action->arrival_event_type, &action->action_reference);
        if (parsed < 0)
            goto	bad_event;
        return token_index + parsed;
    }
    if (behavior >= 0)
        return token_index;
    error = g_foundNeitherTriggerNorAtmodeAfterThenError;
    goto	report_error;

bad_event:
    error = g_unableInterpretEventNameError;
    error_token = token_buffer[token_index].text;
    goto	report_token_error;

bad_behavior:
    error = g_unkownBehaviorWordError;
    error_token = token_buffer[token_index].text;

report_token_error:
    Dialog_ShowError(error, error_token);
    Token_ComputeContextStart((uint32_t)token_buffer, token_index);
    return -1;

report_error:
    Dialog_ShowError(error);
    Token_ComputeContextStart((uint32_t)token_buffer, token_index);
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
int32_t AM_FASTCALL CompoundEvent_Parse(char *token_buffer, int32_t token_count)
{
    struct ScriptAction things[64];
    struct ScriptToken * toks;
    toks = (struct ScriptToken *)token_buffer;
    int32_t token_index;
    token_index = 0;
    struct CompoundEvent * cevent;
    cevent = NULL;
    int32_t consumed_tokens;
    int32_t num_things;

    if (token_count < 4) {
        Dialog_ShowError(g_notEnoughTokensGenerateCompoundEventError);
        return -1;
    }

    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, (const char *)g_ifKeyword) < 0)
        goto	cleanup_free;

    cevent = (struct CompoundEvent *)(uintptr_t)lib_malloc(sizeof(*cevent));
    memset(cevent, 0, sizeof(*cevent));

    if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() == 5) {
        if (str_eq(toks[token_index].text, g_allofKeyword)) {
            cevent->condition_mode = 0;
            token_index++;
            consumed_tokens = CompoundEvent_ParseParticipants((int32_t)(uintptr_t)&toks[token_index],
                                               token_count - token_index,
                                               cevent);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_getEventsError);
                goto	err_report_and_free;
            }
            token_index += consumed_tokens;
            if (token_index == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 5)
                goto	cleanup_free;
            if (str_eq(toks[token_index].text, g_butnotKeyword)) {
                cevent->condition_mode = 7;
                token_index++;
                if (token_index == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 3)
                    goto	cleanup_free;
                if (cevent->participant_count == 16)
                    goto	err_too_many_butnot;
                if (Event_ParseName(toks[token_index].text,
                                           &cevent->participant_types[cevent->participant_count],
                                           &cevent->participant_ids[cevent->participant_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->participant_count++;
                token_index++;
            }
        } else if (str_eq(toks[token_index].text, g_oneofKeyword)) {
            cevent->condition_mode = 1;
            token_index++;
            consumed_tokens = CompoundEvent_ParseParticipants((int32_t)(uintptr_t)&toks[token_index],
                                               token_count - token_index,
                                               cevent);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_getEventsError);
                goto	err_report_and_free;
            }
            token_index += consumed_tokens;
            if (token_index == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 5)
                goto	cleanup_free;
            if (str_eq(toks[token_index].text, g_butnotKeyword)) {
                cevent->condition_mode = 8;
                token_index++;
                if (token_index == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 3)
                    goto	cleanup_free;
                if (cevent->participant_count == 16)
                    goto	err_too_many_butnot;
                if (Event_ParseName(toks[token_index].text,
                                           &cevent->participant_types[cevent->participant_count],
                                           &cevent->participant_ids[cevent->participant_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->participant_count++;
                token_index++;
                if (!str_eq(toks[token_index].text, g_thenKeyword)) {
                    Dialog_ShowError(g_onlyButnotAllowedThenExpectedError, toks[token_index].text);
                    goto	err_report_and_free;
                }
            }
        } else if (str_eq(toks[token_index].text, g_inorderKeyword)) {
            cevent->condition_mode = 2;
            token_index++;
            consumed_tokens = CompoundEvent_ParseParticipants((int32_t)(uintptr_t)&toks[token_index],
                                               token_count - token_index,
                                               cevent);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_getEventsError);
                goto	err_report_and_free;
            }
            token_index += consumed_tokens;
        } else if (str_eq(toks[token_index].text, g_repeatKeyword)) {
            cevent->condition_mode = 4;
            token_index++;
            if (token_index == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 4)
                goto	cleanup_free;
            cevent->condition_operand = (int16_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)toks[token_index].text))->Number_ParseNonnegativeInteger();
            token_index++;
            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, (const char *)g_ofKeyword) < 0)
                goto	cleanup_free;
            consumed_tokens = CompoundEvent_ParseParticipants((int32_t)(uintptr_t)&toks[token_index],
                                               token_count - token_index,
                                               cevent);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_getEventsError);
                goto	err_report_and_free;
            }
            token_index += consumed_tokens;
        } else if (str_eq(toks[token_index].text, g_timeabsoluteKeyword)) {
            int16_t absolute_ticks;
            cevent->condition_mode = 5;
            token_index++;
            if (token_index == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 4 &&
                ((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 7) {
                Dialog_ShowError(g_expectedNumberAfterTimeabsoluteError);
                goto	err_report_and_free;
            }
            absolute_ticks = (int16_t)((struct ObjUntyped *)(toks[token_index].text))->Number_ParseTenths();
            cevent->condition_operand = absolute_ticks;
            if (absolute_ticks < 0) {
                Dialog_ShowError(g_negativeTimeSetTimeabsoluteError);
                goto	err_report_and_free;
            }
            token_index++;
        }
    } else if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() == 4) {
        cevent->condition_mode = 3;
        cevent->condition_operand = (int16_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)toks[token_index].text))->Number_ParseNonnegativeInteger();
        token_index++;
        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, (const char *)g_ofKeyword) < 0)
            goto	cleanup_free;
        consumed_tokens = CompoundEvent_ParseParticipants((int32_t)(uintptr_t)&toks[token_index],
                                           token_count - token_index,
                                           cevent);
        if (consumed_tokens < 0) {
            Dialog_ShowError(g_getEventsError);
            goto	err_report_and_free;
        }
        token_index += consumed_tokens;
    } else if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() == 3) {
        if (str_eq(toks[token_index + 1].text, g_afterKeyword)) {
            cevent->condition_mode = 6;
            while (token_index < token_count) {
                if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 3)
                    break;
                if (cevent->participant_count == 16) {
                    Dialog_ShowError(g_tooManyEventsError);
                    goto	err_report_and_free;
                }
                if (Event_ParseName(toks[token_index].text,
                                           &cevent->participant_types[cevent->participant_count],
                                           &cevent->participant_ids[cevent->participant_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->participant_count++;
                token_index++;
                if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_afterKeyword) < 0)
                    goto	cleanup_free;
                if (cevent->participant_count == 16) {
                    Dialog_ShowError(g_tooManyEventsError);
                    goto	err_report_and_free;
                }
                if (Event_ParseName(toks[token_index].text,
                                           &cevent->participant_types[cevent->participant_count],
                                           &cevent->participant_ids[cevent->participant_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->participant_count++;
                token_index++;
                if (token_index == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 5)
                    goto	cleanup_free;
                if (str_eq(toks[token_index].text, (const char *)g_andKeyword))
                    token_index++;
            }
        } else {
            cevent->condition_mode = 1;
            consumed_tokens = CompoundEvent_ParseParticipants((int32_t)(uintptr_t)&toks[token_index],
                                               token_count - token_index,
                                               cevent);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_getEventsError);
                goto	err_report_and_free;
            }
            token_index += consumed_tokens;
            if (token_index == token_count)
                goto	cleanup_free;
            if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 5)
                goto	cleanup_free;
            if (str_eq(toks[token_index].text, g_butnotKeyword)) {
                cevent->condition_mode = 8;
                token_index++;
                if (token_index == token_count)
                    goto	cleanup_free;
                if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 3)
                    goto	cleanup_free;
                if (cevent->participant_count == 16)
                    goto	err_too_many_butnot;
                if (Event_ParseName(toks[token_index].text,
                                           &cevent->participant_types[cevent->participant_count],
                                           &cevent->participant_ids[cevent->participant_count]) < 0) {
                    goto	err_bad_event;
                }
                cevent->participant_count++;
                token_index++;
            }
        }
    } else {
        Dialog_ShowError(g_unknownCompoundEventTypeError);
        goto	err_report_and_free;
    }

    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_thenKeyword) < 0)
        goto	cleanup_free;

    if (token_index == token_count)
        goto	cleanup_free;

    if (str_eq(toks[token_index].text, g_randomKeyword)) {
        cevent->action_mode = 1;
        token_index++;
    } else if (str_eq(toks[token_index].text, g_sequentialKeyword)) {
        cevent->action_mode = 2;
        token_index++;
    }

    memset(things, 0, sizeof(things));
    consumed_tokens = Action_Parse(&toks[token_index], token_count - token_index, &things[0]);
    if (consumed_tokens < 0)
        goto	err_report_and_free;

    num_things = 1;
    token_index += consumed_tokens;

    while (token_index < token_count) {
        if (!str_eq(toks[token_index].text, (const char *)g_commaToken))
            break;
        if (num_things == 64) {
            Dialog_ShowError(g_tooManyThingsDoSingleEventLimitError, 64);
            goto	err_report_and_free;
        }
        token_index++;
        consumed_tokens = Action_Parse(&toks[token_index], token_count - token_index, &things[num_things]);
        if (consumed_tokens < 0) {
            Dialog_ShowError(g_generateThingtodoError);
            goto	err_report_and_free;
        }
        token_index += consumed_tokens;
        num_things++;
    }

    cevent->action_count = num_things;
    cevent->actions = (struct ScriptAction *)(uintptr_t)lib_malloc(
        (uint32_t)num_things * (uint32_t)sizeof(struct ScriptAction));
    memcpy(cevent->actions, things, (size_t)num_things * sizeof(struct ScriptAction));

    cevent->next = (struct CompoundEvent *)(uintptr_t)g_compoundEventHead;
    g_compoundEventHead = (uint32_t)(uintptr_t)cevent;
    return token_index;

err_too_many_butnot:
    Dialog_ShowError(g_tooManyEventsAfterButnotError);
    goto	err_report_and_free;

err_bad_event:
    Dialog_ShowError(g_unableInterpretEventError, toks[token_index].text);
    goto	err_report_and_free;

err_report_and_free:
    Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);

cleanup_free:
    lib_free(cevent);
    return -1;
}

/* 0x458070 */
void CompoundEvent_RegisterCallbacks(void)
{

    struct CompoundEvent *rec = (struct CompoundEvent *)(uintptr_t)g_compoundEventHead;
    int32_t participant_index;

    while (rec != NULL) {
        if (rec->condition_mode != 5) {
            for (participant_index = 0; participant_index < rec->participant_count; participant_index++) {
                Event_RegisterCallback(rec->participant_types[participant_index], rec->participant_ids[participant_index], (unsigned int)(Event_Process), (uint32_t)(uintptr_t)rec);
            }
        } else if (g_game->network_role != 2) {
            uint32_t event_id = Event_AllocateId();
            Event_RegisterCallback(8, event_id, (unsigned int)(Event_Process), (uint32_t)(uintptr_t)rec);
            Event_Post(8, event_id, 0, rec->condition_operand, 1);
        }
        rec = rec->next;
    }
}

/* 0x458100 */
void AM_FASTCALL Event_Process(int32_t event_type, int32_t event_id, uint32_t source_id, struct CompoundEvent *compound_event)
{

    char event_description[256];
    int32_t match_index = -1;
    int32_t participant_count;
    int32_t participant_index;

    event_description[0] = 0;
    if (g_targetTraceToggle != 0) {
        Event_FormatDescription(event_type, event_id, event_description);
    }

    participant_count = compound_event->participant_count;
    for (participant_index = 0; participant_index < participant_count; participant_index++) {
        if (compound_event->participant_types[participant_index] == event_type &&
            (compound_event->participant_ids[participant_index] == -1 || compound_event->participant_ids[participant_index] == event_id)) {
            match_index = participant_index;
        }
    }

    if (match_index == -1 && compound_event->condition_mode != 5) {
        return;
    }

    switch (compound_event->condition_mode) {
    case 0:
        if (compound_event->match_flags[match_index] != 0) {
            return;
        }
        compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count + 1);
        compound_event->match_flags[match_index] = 1;
        if (compound_event->match_count != compound_event->participant_count) {
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        memset(compound_event->match_flags, 0, sizeof(compound_event->match_flags));
        compound_event->match_count = 0;
        break;

    case 1:
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        break;

    case 2:
        if (match_index != compound_event->match_count) {
            return;
        }
        compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count + 1);
        if (compound_event->match_count != participant_count) {
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        compound_event->match_count = 0;
        break;

    case 3:
        if (compound_event->match_flags[match_index] != 0) {
            return;
        }
        compound_event->match_flags[match_index] = 1;
        compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count + 1);
        if (compound_event->match_count != compound_event->condition_operand) {
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        break;

    case 4:
        compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count + 1);
        if (compound_event->match_count != compound_event->condition_operand) {
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        break;

    case 5:
        break;

    case 6:
        if (match_index % 2 == 0) {
            if (compound_event->match_flags[match_index / 2] == 0) {
                compound_event->match_flags[match_index / 2] = 1;
                compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count + 1);
            }
            if (compound_event->match_count != compound_event->participant_count / 2) {
                return;
            }
        } else {
            if (compound_event->match_flags[match_index / 2] == 1) {
                compound_event->match_flags[match_index / 2] = 0;
                compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count - 1);
            }
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        break;

    case 7:
        if (match_index == participant_count - 1) {
            compound_event->match_flags[match_index] = 1;
            return;
        }
        if (compound_event->match_flags[match_index] != 0) {
            return;
        }
        compound_event->match_count = (int32_t)((uint32_t)compound_event->match_count + 1);
        compound_event->match_flags[match_index] = 1;
        if (compound_event->match_count != compound_event->participant_count - 1) {
            return;
        }
        if (compound_event->match_flags[compound_event->participant_count - 1] != 0) {
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        compound_event->match_count = 0;
        memset(compound_event->match_flags, 0, sizeof(compound_event->match_flags));
        break;

    case 8:
        if (match_index == participant_count - 1) {
            compound_event->match_flags[match_index] = 1;
            return;
        }
        if (compound_event->match_flags[participant_count - 1] != 0) {
            return;
        }
        if (g_targetTraceToggle != 0) {
            ((struct CompoundEvent *)(compound_event))->FormatParticipants();
        }
        break;

    default:
        return;
    }

    CompoundEvent_DispatchActions(compound_event, source_id);
}

/* 0x4583d0 */
uint32_t CompoundEvent::FormatParticipants(void)
{
    struct CompoundEvent * compound_event = this;
    uint64_t event_description;
    int32_t participant_index;

    for (participant_index = 0; participant_index < compound_event->participant_count; participant_index++) {
        Event_FormatDescription((uint32_t)compound_event->participant_types[participant_index], (int32_t)compound_event->participant_ids[participant_index], &event_description);
    }
    return (uint32_t)compound_event->participant_count;
}

/* 0x458410 */
uint32_t Script_Nop1(void)
{
    return 0;
}

/* 0x458420 */
void CompoundEvent_FreeAll(void)
{
    struct CompoundEvent *rec = (struct CompoundEvent *)(uintptr_t)g_compoundEventHead;
    while (rec != NULL) {
        struct CompoundEvent *next = rec->next;
        if (rec->actions != NULL) {
            lib_free(rec->actions);
        }
        lib_free(rec);
        rec = next;
    }
}

/* 0x458460 */
void ScriptAnimator::Animator_ApplyFrame(void)
{
    struct ScriptAnimator * animator = this;

    struct MapObject *obj = animator->object;
    if (animator->frame_changed == 0 && animator->interpolates == 0) {
        return;
    }

    int32_t frame_idx = animator->frame_index;
    struct ScriptFrame *frames = animator->frames;
    animator->frame_changed = 0;

    struct ScriptFrame *cur_frame = &frames[frame_idx];
    int32_t frame_id = cur_frame->image_index;
    int16_t pos_x;
    int16_t pos_y;

    if (animator->interpolates != 0) {
        uint32_t elapsed_ms = g_game->simulation_time_ms - animator->action_start_ms;
        double interpolation = (double)elapsed_ms * (double)0.014925373f;
        if (interpolation < 0.0f) {
            interpolation = 0.0f;
        }
        if (interpolation > 1.0f) {
            interpolation = 1.0f;
        }

        struct ScriptFrame *next_frame = &frames[animator->next_frame_index];
        int32_t current_offset_x = cur_frame->frame_offset_x;
        int32_t delta_x = (int32_t)next_frame->frame_offset_x - current_offset_x;
        int32_t start_x = (int32_t)animator->base_x + current_offset_x;
        pos_x = (int16_t)(int64_t)((double)delta_x * interpolation + (double)start_x);

        int32_t current_offset_y = cur_frame->frame_offset_y;
        int32_t delta_y = (int32_t)next_frame->frame_offset_y - current_offset_y;
        int32_t start_y = (int32_t)animator->base_y + current_offset_y;
        pos_y = (int16_t)(int64_t)((double)delta_y * interpolation + (double)start_y);
    } else {
        if (cur_frame->relative_position != 0) {
            pos_x = (int16_t)(obj->position_x + cur_frame->frame_offset_x);
            pos_y = (int16_t)(obj->position_y + cur_frame->frame_offset_y);
        } else {
            pos_x = (int16_t)(animator->base_x + cur_frame->frame_offset_x);
            pos_y = (int16_t)(animator->base_y + cur_frame->frame_offset_y);
        }
    }

    struct CellMask buf;

    if (g_useImageCache != 0) {
        if (frame_id >= 0) {
            struct AiKeyEntry *entry = ObjectDefinition_FindByKey(obj->type, obj->subtype, frame_id);
            MapObject_RemoveCellContributions((int32_t)(uintptr_t)obj, &buf);
            uint32_t img = (uint32_t)(uintptr_t)ObjectArchive_AcquireImage((uint32_t)(int32_t)obj->type,
                                     (uint32_t)(int32_t)obj->subtype,
                                     (uint32_t)frame_id);
            if (img != 0) {
                obj->image = (struct ObjectSpriteImage *)(uintptr_t)img;
                obj->animation_frame = (int8_t)frame_id;
            } else {
                char error_buffer[0x64];
                error_buffer[0] = '\0';
                if (obj->name != NULL) {
                    lib_sprintf(error_buffer, g_stringFormat, obj->name);
                }
            }

            if (entry != NULL) {
                obj->cell_increment = entry->cell_increment;
                Sprite_ForceRelinkCells(&obj->embedded_sprite, 0);
                if (entry->cell_update_steps > 0) {
                    MapObject_UpdateCellGrids(obj, &buf, (uint32_t)(int32_t)entry->cell_update_steps);
                } else {
                    MapObject_UpdateCellGrids(obj, NULL, 0);
                }
                obj->hit_points = entry->hit_points;
                obj->relative_height = entry->height;
                obj->cell_trace_value = entry->cell_trace_value;
                obj->hit_threshold = entry->hit_threshold;
                obj->position_x = pos_x;
                obj->position_y = pos_y;
                obj->damage_reduction = entry->damage_reduction;
            } else {
                obj->position_x = pos_x;
                obj->position_y = pos_y;
                Sprite_ForceRelinkCells(&obj->embedded_sprite, 0);
                MapObject_UpdateCellGrids(obj, NULL, 0);
            }
        }
    } else {
        struct ObjectAnimation *group = &g_objectAnimationGroups[obj->type][obj->animation_index];
        if (frame_id >= 0 && frame_id < (int32_t)group->base_image_count) {
            MapObject_RemoveCellContributions((int32_t)(uintptr_t)obj, &buf);
            obj->animation_frame = (int8_t)frame_id;
            obj->image = &group->images[frame_id];
            obj->position_x = pos_x;
            obj->position_y = pos_y;
            Sprite_ForceRelinkCells(&obj->embedded_sprite, 0);
            MapObject_UpdateCellGrids(obj, NULL, 0);
        }
    }

    int32_t cell_y = (int32_t)(int16_t)(pos_y >> 4);
    int32_t cell_x = (int32_t)(int16_t)(pos_x >> 4);
    obj->cell_index = (uint32_t)(cell_y * (int32_t)(uint32_t)g_mapCellWidth + cell_x);
}

/* 0x458700 */
int32_t AM_FASTCALL Animator_FindLastActionAnchor(struct ScriptAnimator *animator, int32_t state_index, int32_t frame_index)
{
    struct AnimatorState *row = &animator->states[state_index];
    int32_t action_index = 0;
    int32_t *values = row->action_anchors;

    if (values != NULL) {
        int32_t count = row->action_count;
        for (int32_t i = 0; i < count; i++) {
            if (values[i] == frame_index)
                action_index = i;
        }
    }
    return action_index;
}

/* 0x458740 */
uint32_t ScriptAnimator::Animator_SelectNextAction(void)
{
    struct ScriptAnimator * animator = this;

    struct AnimatorState *ent = &animator->states[animator->state_index];
    struct FrameAction *act = &ent->actions[animator->action_index];
    uint8_t type = act->action_type;

    if (type <= 3) {
        int32_t advance_in_state = 0;
        switch (type) {
        case 0:
        case 1:
            advance_in_state = 1;
            break;

        case 2:
            animator->next_state_index = act->action_operand;
            animator->next_action_index = Animator_FindLastActionAnchor(animator, act->action_operand, animator->frame_index);
            break;

        case 3: {
            int32_t case_matched = 0;
            if (act->action_operand > 0) {
                int32_t case_index;
                for (case_index = 0; case_index < act->action_operand; case_index++) {
                    struct SwitchCase *sw = &act->switch_nodes[case_index];
                    if (sw->event_type == 0x10 || sw->matched != 0) {
                        animator->next_state_index = sw->target_state_index;
                        animator->next_action_index = Animator_FindLastActionAnchor(animator, sw->target_state_index, animator->frame_index);
                        case_matched = 1;
                        break;
                    }
                }
            }
            if (!case_matched)
                advance_in_state = 1;
            break;
        }
        }

        if (advance_in_state) {
            animator->next_state_index = animator->state_index;
            animator->next_action_index = animator->action_index + 1;
            if (animator->next_action_index == ent->action_count) {
                if (ent->loops == 1)
                    animator->next_action_index = 0;
                else
                    animator->next_action_index = ent->action_count - 1;
            }
        }
    }

    int32_t frame = animator->states[animator->next_state_index].actions[animator->next_action_index].frame_index;
    uint32_t ret;

    animator->next_frame_index = frame;
    if (animator->frame_index == frame) {
        animator->interpolates = 0;
        ret = frame;
        return ret;
    }

    ret = frame * 3;
    if (animator->frames[animator->frame_index].image_index ==
        animator->frames[frame].image_index) {
        animator->interpolates = 1;
    } else {
        animator->interpolates = 0;
    }
    return ret;
}

/* 0x458880 */
uint32_t AM_FASTCALL Animator_EnterAction(struct ScriptAnimator *animator, int32_t table_index, int32_t frame_action_index)
{
    int32_t previous_frame_index = animator->frame_index;
    struct AnimatorState *table = animator->states;
    struct FrameAction *action = &table[table_index].actions[frame_action_index];

    animator->state_index = table_index;
    animator->action_index = frame_action_index;
    animator->frame_index = action->frame_index;

    if (action->action_type == 1) {
        Event_Post(action->event_type, (uint32_t)action->action_operand,
                  animator->object->object_id, 0, 0);
    }

    if (animator->interpolates != 0 || animator->frame_index != previous_frame_index)
        animator->frame_changed = 1;
    else
        animator->frame_changed = 0;

    return ((struct ScriptAnimator *)(animator))->Animator_SelectNextAction();
}

/* 0x4588f0 */
uint32_t ScriptAnimator::Animator_Reset(void)
{
    struct ScriptAnimator * animator = this;
    struct AnimatorState *ent;
    uint32_t initial_action_index;

    animator->state_index = 0;
    initial_action_index = (uint32_t)Animator_FindLastActionAnchor(animator, 0, -1);
    animator->action_index = (int32_t)initial_action_index;
    ent = &animator->states[animator->state_index];
    animator->frame_index = ent->actions[initial_action_index].frame_index;
    ((struct ScriptAnimator *)(animator))->Animator_SelectNextAction();
    animator->frame_changed = 0;
    animator->action_start_ms = g_game->simulation_time_ms;
    return (uint32_t)(uintptr_t)g_game;
}

/* 0x458940 */
void ScriptAnimator::Animator_Update(void)
{
    struct ScriptAnimator * animator = this;

    if (animator->enabled == 0) {
        return;
    }

    animator->object->pickup_flags |= 0x40;

    if (animator->action_start_ms == 0) {
        animator->action_start_ms = g_game->simulation_time_ms - 0x43;
    }

    if ((int32_t)(g_game->simulation_time_ms - animator->action_start_ms) > 0x43) {
        do {
            Animator_EnterAction(animator, animator->next_state_index, animator->next_action_index);
            animator->action_start_ms += 0x43;
        } while ((int32_t)(g_game->simulation_time_ms - animator->action_start_ms) > 0x43);
        ((struct ScriptAnimator *)(animator))->Animator_ApplyFrame();
        return;
    }

    if (animator->interpolates != 0 || animator->frame_changed != 0) {
        ((struct ScriptAnimator *)(animator))->Animator_ApplyFrame();
    }
}

/* 0x4589d0 */
uint32_t AM_FASTCALL Animator_HandleEvent(struct ScriptAnimator *animator, int32_t event_type, int32_t event_id)
{
    uint32_t incoming_eax;

    __asm mov incoming_eax, eax

    if (animator->enabled == 0)
        return incoming_eax & 0xffffff00u;

    const struct AnimatorState *state = &animator->states[animator->state_index];
    int32_t count = state->event_count;
    if (count <= 0)
        return (uint32_t)count;

    int32_t event_index = 0;
    do {
        const struct StateEvent *state_event = &state->events[event_index];
        if (state_event->match_event_type == event_type &&
            (state_event->match_event_id == -1 || state_event->match_event_id == event_id)) {
            if (state_event->posted_event_id >= 0)
                Event_Post(state_event->posted_event_type, state_event->posted_event_id,
                          animator->object->object_id, 0, 0);

            if (state_event->target_state_index >= 0) {
                int32_t result = Animator_FindLastActionAnchor((struct ScriptAnimator *)(uintptr_t)animator,
                                          state_event->target_state_index, animator->frame_index);
                Animator_EnterAction(animator, state_event->target_state_index, result);
                animator->action_start_ms = g_game->simulation_time_ms;
            }
        }
        ++event_index;
    } while (event_index < state->event_count);

    return (uint32_t)event_index;
}

/* 0x458a80 */
void AM_FASTCALL Animator_HandleDamageThresholds(struct ScriptAnimator *animator, int32_t previous_durability, int32_t current_durability)
{

    if (animator->enabled == 0)
        return;

    int32_t trigger_count = animator->damage_trigger_count;
    if (trigger_count <= 0)
        return;

    int32_t trigger_index = 0;
    do {
        if (previous_durability > animator->damage_triggers[trigger_index] && current_durability <= animator->damage_triggers[trigger_index])
            Animator_HandleEvent(animator, 0xf, 0);
        trigger_index++;
    } while (trigger_index < animator->damage_trigger_count);
}

/* 0x458ad0 */
uint32_t AM_FASTCALL Animator_DispatchEventCallback(uint32_t event_type, uint32_t event_id, uint32_t unused_arg_3, uint32_t animator)
{
  return Animator_HandleEvent((struct ScriptAnimator *)(uintptr_t)animator,
      (int32_t)event_type, (int32_t)event_id);
}

/* 0x458af0 */
uint32_t AM_STDCALL SwitchCase_MarkMatched(uint32_t unused_arg_1, struct SwitchCase *switch_case)
{
    (void)unused_arg_1;

    switch_case->matched = 1;
    return (uint32_t)(uintptr_t)switch_case;
}

/* 0x458b00 */
uint32_t Animator_UpdateAll(void)
{
    struct ArmyItem *item = (struct ArmyItem *)(g_animatorHead);
    while (item != NULL) {
        ((struct ScriptAnimator *)(item))->Animator_Update();
        item = (struct ArmyItem *)(item->sighted_before);
    }
    return 0;
}

/* 0x458b20 */
uint32_t ScriptAnimator::Animator_CopyBasePosition(void)
{
    struct ScriptAnimator * animator = this;
    if (animator != NULL) {
        animator->placed_position = animator->object->placed_position;
    }
    return 0;
}

/* 0x458b30 */
void MapObject::Object_ClearPointXLowByte(void)
{
    struct MapObject * object = this;
    if (object != 0) {
        *(uint8_t *)&object->x = 0;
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
int32_t AM_FASTCALL StateName_FindOrAdd(struct StateName *state_names, struct StateNameCount *name_count, const char *state_name)
{

    if (names_equal(state_name, g_conversionFallback))
        return -1;

    int32_t entry_count = name_count->count;
    for (int32_t index = 0; index < entry_count; ++index) {
        if (names_equal(state_names[index].name, state_name))
            return index;
    }

    uint32_t entry_offset = (uint32_t)entry_count * sizeof(*state_names);
    struct StateName *entry = (struct StateName *)((uintptr_t)state_names + entry_offset);
    lib_sprintf(entry->name, g_stringFormatAddress, state_name);

    int32_t state_index = name_count->count;
    name_count->count = (int32_t)((uint32_t)state_index + 1u);
    return state_index;
}

static int Animator_NameEquals(const char *left, const char *right)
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
uint32_t AM_FASTCALL Animator_ParseEventName(char *event_name, int32_t *event_type_out, int32_t *event_id_out, uint32_t item_number)
{

    if (event_name == 0 || *event_name == '\0')
        return (uint32_t)-1;

    if (Animator_NameEquals(event_name, (const char *)g_goKeyword)) {
        *event_type_out = 11;
        *event_id_out = (int32_t)item_number;
        return 1;
    }

    if (Animator_NameEquals(event_name, g_stopKeyword)) {
        *event_type_out = 12;
        *event_id_out = (int32_t)item_number;
        return 1;
    }

    if (Animator_NameEquals(event_name, g_doneKeyword)) {
        *event_type_out = 11;
        *event_id_out = (int32_t)item_number;
        return 1;
    }

    return (uint32_t)Event_ParseName(event_name, event_type_out, event_id_out);
}

#define TOK(idx) (token_buffer + ((uint32_t)(idx) << 5))

/* 0x458d30 */
int32_t AM_FASTCALL Animator_ParseDefinition(char *token_buffer, int32_t token_count, struct MapObject *obj)
{
    struct StateName state_names[128];
    struct ScriptFrame frames[0x400];
    struct AnimatorState states[128];
    struct StateEvent state_events[16];
    struct FrameAction state_frames[0x400];
    int32_t frame_delays[0x400];
    struct SwitchCase switch_nodes[16];
    union {
        char event_description[0x64];
        int32_t damage_triggers[16];
    } scratch;

    struct StateNameCount num_state_names;
    int32_t token_index;
    token_index = 0;
    int32_t frame_count;
    frame_count = 0;
    int32_t num_states_defined;
    num_states_defined = 0;
    int32_t num_damage_triggers;
    num_damage_triggers = 0;
    int32_t last_trigger_action;
    last_trigger_action = -1;
    int32_t has_frame_table;
    has_frame_table = 0;
    struct ScriptAnimator *sobj;

    num_state_names.count = 0;

    if (obj->script_item_number == 0) {
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Script_RegisterUnnamedItem() < 0) {
            Dialog_ShowError(g_unableGetNewItemNumberError);
            return -1;
        }
    }

    memset(state_names, 0, sizeof(state_names));
    memset(frames, 0, sizeof(frames));
    sobj = (struct ScriptAnimator *)(uintptr_t)lib_malloc(sizeof(*sobj));
    memset(sobj, 0, sizeof(*sobj));
    memset(states, 0, sizeof(states));

    sobj->placed_position = obj->placed_position;

    if (token_index == token_count)
        goto	cleanup;

    if (str_eq(TOK(token_index), g_framesKeyword)) {
        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_framesKeyword) < 0)
            goto	cleanup;
        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;

        while (token_index < token_count) {
            if (str_eq(TOK(token_index), (const char *)g_endKeyword))
                break;
            if (token_index == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                goto	cleanup;

            if ((int32_t)lib_atoi((uint32_t)(uintptr_t)TOK(token_index)) != frame_count) {
                Dialog_ShowError(g_framesMustBeListedOrderError);
                Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                goto	cleanup;
            }

            token_index++;
            if (token_index == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                goto	cleanup;

            frames[frame_count].image_index = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(token_index)))->Number_ParseNonnegativeInteger();
            token_index++;
            if (token_index == token_count)
                goto	cleanup;

            if (str_eq(TOK(token_index), (const char *)g_openParenthesisToken)) {
                token_index++;
                if (token_index == token_count)
                    goto	cleanup;
                if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                    goto	cleanup;

                frames[frame_count].frame_offset_x = (int16_t)lib_atoi((uint32_t)(uintptr_t)TOK(token_index));
                token_index++;
                if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_commaToken) < 0)
                    goto	cleanup;
                if (token_index == token_count)
                    goto	cleanup;
                if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                    goto	cleanup;

                frames[frame_count].frame_offset_y = (int16_t)lib_atoi((uint32_t)(uintptr_t)TOK(token_index));
                token_index++;
                if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_closeParenthesisToken) < 0)
                    goto	cleanup;
            }

            if (token_index == token_count)
                goto	cleanup;

            if (str_eq(TOK(token_index), (const char *)g_relativeFrameToken)) {
                token_index++;
                frames[frame_count].relative_position = 1;
            }

            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
                goto	cleanup;

            frame_count++;
        }

        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_endKeyword) < 0)
            goto	cleanup;
        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;
        has_frame_table = 1;
    } else {
        for (int32_t i = 0; i < 0x400; ++i)
            frames[i].image_index = i;
    }

    while (token_index < token_count) {
        if (!str_eq(TOK(token_index), g_stateKeyword))
            break;

        token_index++;
        if (token_index == token_count)
            goto	cleanup;
        if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 3)
            goto	cleanup;

        int32_t state_index;
        state_index = StateName_FindOrAdd(state_names, &num_state_names, TOK(token_index));
        if (state_index < 0) {
            Dialog_ShowError(g_undefinedStateNameError);
            Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
            goto	cleanup;
        }
        if (state_index >= 0x80) {
            Dialog_ShowError(g_tooManyStatesError);
            Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
            goto	cleanup;
        }

        token_index++;
        if (token_index == token_count)
            goto	cleanup;

        if (str_eq(TOK(token_index), g_loopKeyword)) {
            token_index++;
            states[state_index].loops = 1;
        }

        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;

        memset(state_events, 0, sizeof(state_events));
        int32_t num_state_events;
        num_state_events = 0;

        while (token_index < token_count) {
            if (!str_eq(TOK(token_index), g_eventKeyword))
                break;

            if (num_state_events == 0x10) {
                Dialog_ShowError(g_tooManyEventsSingleStateError);
                Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                goto	cleanup;
            }

            token_index++;
            if (token_index == token_count)
                goto	cleanup;

            if (str_eq(TOK(token_index), g_damageKeyword)) {
                token_index++;
                state_events[num_state_events].match_event_type = 0xf;
                state_events[num_state_events].match_event_id = 0;
            } else {
                int32_t consumed_tokens;
                consumed_tokens = (int32_t)Animator_ParseEventName(
                    TOK(token_index),
                    &state_events[num_state_events].match_event_type,
                    &state_events[num_state_events].match_event_id,
                    obj->script_item_number);
                if (consumed_tokens < 0) {
                    Dialog_ShowError(g_findingEventError);
                    Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                    goto	cleanup;
                }
                token_index += consumed_tokens;
            }

            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_openParenthesisToken) < 0)
                goto	cleanup;
            if (token_index == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 3)
                goto	cleanup;

            state_events[num_state_events].target_state_index = StateName_FindOrAdd(state_names, &num_state_names, TOK(token_index));
            token_index++;
            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_commaToken) < 0)
                goto	cleanup;
            if (token_index == token_count)
                goto	cleanup;

            if (str_eq(TOK(token_index), (const char *)g_conversionFallback)) {
                token_index++;
                state_events[num_state_events].posted_event_id = -1;
            } else {
                int32_t consumed_tokens;
                consumed_tokens = (int32_t)Animator_ParseEventName(
                    TOK(token_index),
                    &state_events[num_state_events].posted_event_type,
                    &state_events[num_state_events].posted_event_id,
                    obj->script_item_number);
                if (consumed_tokens < 0) {
                    Dialog_ShowError(g_findingEventError);
                    Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                    goto	cleanup;
                }
                token_index += consumed_tokens;
            }

            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_closeParenthesisToken) < 0)
                goto	cleanup;
            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
                goto	cleanup;

            num_state_events++;
        }

        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_beginKeyword) < 0)
            goto	cleanup;

        memset(state_frames, 0, sizeof(state_frames));
        int32_t num_state_frames;
        num_state_frames = 0;
        int32_t has_action_anchors;
        has_action_anchors = 0;
        for (int32_t i = 0; i < 0x400; ++i)
            frame_delays[i] = -1000;

        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;

        while (token_index < token_count) {
            if (str_eq(TOK(token_index), (const char *)g_endKeyword))
                break;

            if (num_state_frames == 0x400) {
                Dialog_ShowError(g_tooManyFramesError, 0x3ff);
                Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                goto	cleanup;
            }

            if (str_eq(TOK(token_index), (const char *)g_openParenthesisToken)) {
                token_index++;
                has_action_anchors = 1;
                if (token_index == token_count)
                    goto	cleanup;
                if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                    goto	cleanup;

                frame_delays[num_state_frames] = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(token_index)))->Number_ParseNonnegativeInteger();
                token_index++;
                if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_closeParenthesisToken) < 0)
                    goto	cleanup;
            }

            if (token_index == token_count)
                goto	cleanup;
            if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                goto	cleanup;

            int32_t fnum;
            fnum = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(token_index)))->Number_ParseNonnegativeInteger();
            state_frames[num_state_frames].frame_index = fnum;
            if (fnum >= frame_count) {
                if (has_frame_table != 0) {
                    Dialog_ShowError(g_frameNumberTooHighError, fnum);
                    Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                    goto	cleanup;
                }
                frame_count = fnum + 1;
            }

            token_index++;
            if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() == 5) {
                if (str_eq(TOK(token_index), g_gotoKeyword)) {
                    token_index++;
                    state_frames[num_state_frames].action_type = 2;
                    if (token_index == token_count)
                        goto	cleanup;
                    if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 3)
                        goto	cleanup;

                    state_frames[num_state_frames].action_operand = StateName_FindOrAdd(state_names, &num_state_names, TOK(token_index));
                    token_index++;
                } else if (str_eq(TOK(token_index), g_triggerKeyword)) {
                    token_index++;
                    last_trigger_action = num_state_frames;
                    state_frames[num_state_frames].action_type = 1;
                    if (token_index == token_count)
                        goto	cleanup;

                    int32_t consumed_tokens;
                    consumed_tokens = (int32_t)Animator_ParseEventName(
                        TOK(token_index),
                        &state_frames[num_state_frames].event_type,
                        &state_frames[num_state_frames].action_operand,
                        obj->script_item_number);
                    if (consumed_tokens < 0) {
                        Dialog_ShowError(g_animatorTriggerParseError);
                        Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                        goto	cleanup;
                    }
                    token_index += consumed_tokens;
                } else if (str_eq(TOK(token_index), g_switchKeyword)) {
                    memset(switch_nodes, 0, sizeof(switch_nodes));
                    int32_t case_count;
                    case_count = 0;
                    token_index++;
                    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
                        goto	cleanup;
                    if (token_index == token_count)
                        goto	cleanup;
                    if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 3)
                        goto	cleanup;

                    while (!str_eq(TOK(token_index), (const char *)g_endKeyword)) {
                        if (case_count == 0x10) {
                            Dialog_ShowError(g_tooManySwitchNodesError);
                            Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                            goto	cleanup;
                        }
                        if (token_index == token_count)
                            goto	cleanup;

                        if (str_eq(TOK(token_index), g_elseKeyword)) {
                            switch_nodes[case_count].event_type = 0x10;
                            token_index++;
                        } else {
                            int32_t consumed_tokens;
                            consumed_tokens = (int32_t)Animator_ParseEventName(
                                TOK(token_index),
                                &switch_nodes[case_count].event_type,
                                &switch_nodes[case_count].event_id,
                                obj->script_item_number);
                            if (consumed_tokens < 0) {
                                Dialog_ShowError(g_unableGetEventSwitchCommandError);
                                Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                                goto	cleanup;
                            }
                            token_index += consumed_tokens;
                        }

                        if (token_index == token_count)
                            goto	cleanup;
                        if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 3)
                            goto	cleanup;

                        switch_nodes[case_count].target_state_index = StateName_FindOrAdd(state_names, &num_state_names, TOK(token_index));
                        token_index++;
                        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
                            goto	cleanup;

                        case_count++;
                        if (token_index == token_count)
                            goto	cleanup;
                        if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 3)
                            goto	cleanup;
                    }

                    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_endKeyword) < 0)
                        goto	cleanup;

                    state_frames[num_state_frames].action_type = 3;
                    state_frames[num_state_frames].action_operand = case_count;
                    uint32_t case_bytes;
                    case_bytes = (uint32_t)case_count << 4;
                    struct SwitchCase * sw_copy;
                    sw_copy = (struct SwitchCase *)(uintptr_t)lib_malloc(case_bytes);
                    state_frames[num_state_frames].switch_nodes = sw_copy;
                    memcpy(sw_copy, switch_nodes, case_bytes);
                } else {
                    Dialog_ShowError(g_unknownCommandTypeError, TOK(token_index));
                    Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                    goto	cleanup;
                }
            }

            if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
                goto	cleanup;

            num_state_frames++;
        }

        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_endKeyword) < 0)
            goto	cleanup;
        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;

        if (num_state_frames == last_trigger_action + 1) {
            uint32_t evt_type;
            int32_t evt_param;
            if (last_trigger_action >= 0) {
                evt_type = (uint32_t)state_frames[last_trigger_action].event_type;
                evt_param = state_frames[last_trigger_action].action_operand;
            } else {
                evt_param = frames[0x3ff].image_index;
                memcpy(&evt_type, &frames[0x3ff].relative_position, sizeof(evt_type));
            }
            Event_FormatDescription(evt_type, evt_param, scratch.event_description);
        }

        if (num_state_frames < 1) {
            Dialog_ShowError(g_foundStateWithNoFramesError);
            Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
            goto	cleanup;
        }

        states[state_index].action_count = num_state_frames;
        uint32_t action_bytes;
        action_bytes = (uint32_t)num_state_frames * sizeof(struct FrameAction);
        struct FrameAction * actions_copy;
        actions_copy = (struct FrameAction *)(uintptr_t)lib_malloc(action_bytes);
        states[state_index].actions = actions_copy;
        memcpy(actions_copy, state_frames, action_bytes);

        if (has_action_anchors != 0) {
            uint32_t anchor_bytes;
            anchor_bytes = (uint32_t)num_state_frames * sizeof(int32_t);
            int32_t * anchor_copy;
            anchor_copy = (int32_t *)(uintptr_t)lib_malloc(anchor_bytes);
            memcpy(anchor_copy, frame_delays, anchor_bytes);
            states[state_index].action_anchors = anchor_copy;
        }

        if (num_state_events > 0) {
            states[state_index].event_count = num_state_events;
            uint32_t event_bytes;
            event_bytes = (uint32_t)num_state_events * sizeof(struct StateEvent);
            struct StateEvent * events_copy;
            events_copy = (struct StateEvent *)(uintptr_t)lib_malloc(event_bytes);
            states[state_index].events = events_copy;
            memcpy(events_copy, state_events, event_bytes);
        }

        num_states_defined++;
    }

    if (num_states_defined < 1) {
        Dialog_ShowError(g_scriptedObjectHasFewerThanStateError);
        Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
        goto	cleanup;
    }

    if (num_state_names.count != num_states_defined) {
        Dialog_ShowError(g_notAllReferencedStatesWereDefinedError);
        Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
        goto	cleanup;
    }

    if (token_index < token_count && str_eq(TOK(token_index), g_damagetriggersKeyword)) {
        token_index++;
        while (token_index < token_count) {
            if (((struct ObjUntyped *)(TOK(token_index)))->Token_Classify() != 4)
                break;
            if (num_damage_triggers == 0x10) {
                Dialog_ShowError(g_tooManyDamageTriggersError);
                Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
                goto	cleanup;
            }
            int32_t threshold_token_index;
            threshold_token_index = token_index;
            token_index++;
            scratch.damage_triggers[num_damage_triggers++] = ((struct ObjUntyped *)((uint32_t)(uintptr_t)TOK(threshold_token_index)))->Number_ParseNonnegativeInteger();
        }

        sobj->damage_trigger_count = num_damage_triggers;
        uint32_t trigger_bytes;
        trigger_bytes = (uint32_t)num_damage_triggers * sizeof(int32_t);
        int32_t * trigger_copy;
        trigger_copy = (int32_t *)(uintptr_t)lib_malloc(trigger_bytes);
        sobj->damage_triggers = trigger_copy;
        memcpy(trigger_copy, scratch.damage_triggers, trigger_bytes);

        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;
    }

    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_endobjectKeyword) < 0)
        goto	cleanup;

    if (token_index != token_count) {
        if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_lineBreakToken) < 0)
            goto	cleanup;
    }

    sobj->object = obj;
    obj->animator = sobj;

    sobj->state_count = num_states_defined;
    uint32_t state_bytes;
    state_bytes = (uint32_t)num_states_defined * sizeof(struct AnimatorState);
    struct AnimatorState * states_copy;
    states_copy = (struct AnimatorState *)(uintptr_t)lib_malloc(state_bytes);
    sobj->states = states_copy;
    memcpy(states_copy, states, state_bytes);

    sobj->action_array = frame_count;
    uint32_t frame_bytes;
    frame_bytes = (uint32_t)frame_count * sizeof(struct ScriptFrame);
    struct ScriptFrame * frames_copy;
    frames_copy = (struct ScriptFrame *)(uintptr_t)lib_malloc(frame_bytes);
    sobj->frames = frames_copy;
    memcpy(frames_copy, frames, frame_bytes);

    sobj->next = (struct ScriptAnimator *)(uintptr_t)g_animatorHead;
    g_animatorHead = (uint32_t)(uintptr_t)sobj;
    ((struct ScriptAnimator *)(sobj))->Animator_Reset();
    return token_index;

cleanup:
    if (sobj->frames != NULL)
        lib_free(sobj->frames);
    if (sobj->states != NULL)
        lib_free(sobj->states);
    if (sobj->damage_triggers != NULL)
        lib_free(sobj->damage_triggers);

    for (int32_t i = 0; i < num_states_defined; ++i) {
        if (states[i].actions != NULL) {
            int32_t cleanup_action_count;
            cleanup_action_count = states[i].action_count;
            for (int32_t j = 0; j < cleanup_action_count; ++j) {
                if (states[i].actions[j].switch_nodes != NULL)
                    lib_free(states[i].actions[j].switch_nodes);
            }
            lib_free(states[i].actions);
        }
        if (states[i].action_anchors != NULL)
            lib_free(states[i].action_anchors);
        if (states[i].events != NULL)
            lib_free(states[i].events);
    }

    return -1;
}

/* 0x459ff0 */
int32_t AM_FASTCALL Script_ParseObjectDefinition(char *token_buffer, int32_t token_count)
{
  struct ScriptToken *toks = (struct ScriptToken *)token_buffer;
  int32_t token_index = 0;
  int32_t consumed_tokens;

  if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_objectKeyword) < 0 || token_index == token_count)
    return -1;

  if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() == 3) {
    int32_t item_number = ((struct ObjUntyped *)(toks[token_index].text))->Script_FindItemNumber();
    struct MapObject *item;
    if (item_number < 0) {
      Dialog_ShowError(g_unknownOrImproperObjectNameError, toks[token_index].text);
      Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
      return -1;
    }
    token_index++;
    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, (const char *)g_lineBreakToken) < 0)
      return -1;
    item = (struct MapObject *)(uintptr_t)((struct ObjUntyped *)(item_number))->Script_GetItemByNumber();
    if (item == 0) {
      Dialog_ShowError(g_unableGetItemPointerItemError, toks[token_index].text);
      Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
      return -1;
    }
    if ((int32_t)OBJID_TYPE((int32_t)item->object_id) - 1 < 6) {
      Dialog_ShowError(g_attemptedAttachObjectScriptNonObjectError, toks[token_index].text);
      Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
      return -1;
    }
    consumed_tokens = Animator_ParseDefinition(toks[token_index].text, token_count - token_index, item);
    if (consumed_tokens < 0) {
      Dialog_ShowError(g_objectDefinitionError);
      Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
      return -1;
    }
    return consumed_tokens + token_index;
  } else {
    char *class_name;
    int32_t class_subtype;
    int32_t class_index;
    int32_t parsed_token_count = -1;
    const char *const *tab;
    const char *const *end = (const char *const *)g_objectClassNameTableEnd;
    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, g_classKeyword) < 0 || token_index == token_count)
      return -1;
    if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 3)
      return -1;
    class_name = toks[token_index].text;
    token_index++;
    if (token_index == token_count)
      return -1;
    if (((struct ObjUntyped *)(toks[token_index].text))->Token_Classify() != 4)
      return -1;
    class_subtype = ((struct ObjUntyped *)((uint32_t)(uintptr_t)toks[token_index].text))->Number_ParseNonnegativeInteger();
    token_index++;
    if ((int32_t)Token_Expect(token_buffer, token_count, &token_index, (const char *)g_lineBreakToken) < 0)
      return -1;
    class_index = 0;
    for (tab = (const char *const *)g_objectTypeDirectories; tab < end; tab++, class_index++) {
      if (strcmp(class_name, *tab) == 0)
        break;
    }
    if (tab >= end) {
      Dialog_ShowError(g_unableMatchStringWithObjectClassError, class_name);
      return -1;
    }
    if (g_objectGroupCounts[class_index] > 0) {
      int32_t object_index = 0;
      do {
        struct MapObject *rec = &g_objectGroups[class_index][object_index];
        if (rec->subtype == class_subtype) {
          parsed_token_count = Animator_ParseDefinition(toks[token_index].text, token_count - token_index, rec);
          if (parsed_token_count < 0) {
            Dialog_ShowError(g_objectDefinitionError);
            Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
            return -1;
          }
        }
        object_index++;
      } while (object_index < g_objectGroupCounts[class_index]);
    }
    if (parsed_token_count == -1) {
      struct MapObject dummy;
      memset(&dummy, 0, sizeof(dummy));
      parsed_token_count = Animator_ParseDefinition(toks[token_index].text, token_count - token_index, &dummy);
      if (parsed_token_count < 0) {
        Dialog_ShowError(g_unmatchedClassScriptError);
        Token_ComputeContextStart((uint32_t)(uintptr_t)token_buffer, token_index);
        return -1;
      }
    }
    return parsed_token_count + token_index;
  }
}

/* 0x45a2d0 */
uint32_t Animator_RegisterCallbacks(void)
{

    struct ScriptAnimator *obj = (struct ScriptAnimator *)g_animatorHead;

    while (obj != NULL) {
        obj->enabled = 1;

        for (int32_t i = 0; i < obj->state_count; i++) {
            for (int32_t j = 0; j < obj->states[i].event_count; j++) {
                struct StateEvent *e = &obj->states[i].events[j];

                if (e->match_event_type != 0xf) {
                    Event_RegisterCallback(e->match_event_type, e->match_event_id,
                              (uint32_t)(uintptr_t)Animator_DispatchEventCallback,
                              (uint32_t)(uintptr_t)obj);
                }
            }

            for (int32_t k = 0; k < obj->states[i].action_count; k++) {
                struct FrameAction *act = &obj->states[i].actions[k];

                if (act->action_type == 3 && act->action_operand > 0) {
                    for (int32_t m = 0; m < act->action_operand; m++) {
                        struct SwitchCase *sw = &act->switch_nodes[m];

                        if (sw->event_type != 0x10) {
                            Event_RegisterCallback(sw->event_type, sw->event_id,
                                      (uint32_t)(uintptr_t)SwitchCase_MarkMatched,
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
uint32_t ObjUntyped::Animator_GetLastDamageTriggerCount(void)
{
    uint32_t unused_ecx = (uint32_t)this;
    (void)unused_ecx;

    uint8_t trace_enabled = g_targetTraceToggle;
    if (trace_enabled == 0) {
        return trace_enabled;
    }

    uint32_t result = trace_enabled;
    const struct ScriptAnimator *animator = (const struct ScriptAnimator *)(uintptr_t)g_animatorHead;
    for (; animator != NULL; animator = animator->next) {
        for (int32_t count = animator->state_count; count > 0; --count) {
        }
        result = (uint32_t)animator->damage_trigger_count;
    }
    return result;
}

/* 0x45a430 */
void Animator_FreeAll(void)
{

    struct ScriptAnimator *obj = (struct ScriptAnimator *)g_animatorHead;
    if (obj != NULL) {
        do {
            struct ScriptAnimator *next = obj->next;

            if (obj->damage_triggers != NULL) {
                lib_free(obj->damage_triggers);
            }

            for (int32_t i = 0; i < obj->state_count; i++) {
                struct AnimatorState *st = &obj->states[i];

                if (st->actions != NULL) {
                    for (int32_t j = 0; j < st->action_count; j++) {
                        if (st->actions[j].switch_nodes != NULL) {
                            lib_free(st->actions[j].switch_nodes);
                        }
                    }
                    lib_free(st->actions);
                }

                if (st->action_anchors != NULL) {
                    lib_free(st->action_anchors);
                }

                if (st->events != NULL) {
                    lib_free(st->events);
                }
            }

            if (obj->states != NULL) {
                lib_free(obj->states);
            }

            if (obj->frames != NULL) {
                lib_free(obj->frames);
            }

            obj->object->object = 0;

            lib_free(obj);

            obj = next;
        } while (obj != NULL);
    }

    g_animatorHead = 0;
}

/* 0x45a550 */
uint32_t ObjUntyped::Script_ParseObjectDefinitions(void)
{
    uint32_t script_text = (uint32_t)this;
  struct ScriptToken *toks;
  int32_t token_count;
  int32_t token_index = 0;

  toks = (struct ScriptToken *)(uintptr_t)lib_malloc(0x100000);
  token_count = Script_TokenizeLines((const char *)(uintptr_t)script_text, (char *)toks, 0x8000);
  if (token_count <= 0) {
    lib_free(toks);
    return 0;
  }

  for (;;) {
    const unsigned char *token_text = (const unsigned char *)toks[token_index].text;
    const unsigned char *object_keyword = (const unsigned char *)g_objectKeyword;
    int32_t char_index = 0;
    int32_t comparison = 0;
    int32_t consumed_tokens;

    for (;;) {
      if (token_text[char_index] != object_keyword[char_index]) {
        comparison = (token_text[char_index] < object_keyword[char_index]) ? -1 : 1;
        break;
      }
      if (token_text[char_index] == 0) {
        comparison = 0;
        break;
      }
      char_index++;
    }

    if (comparison != 0) {
      Dialog_ShowError(g_unknownInitalWordError, toks[token_index].text);
      Token_ComputeContextStart((uint32_t)(uintptr_t)toks, token_index);
      lib_free(toks);
      return (uint32_t)-1;
    }

    consumed_tokens = Script_ParseObjectDefinition(toks[token_index].text, token_count - token_index);
    if (consumed_tokens < 0) {
      Dialog_ShowError(g_objectDefinitionReadError);
      Token_ComputeContextStart((uint32_t)(uintptr_t)toks, token_index);
      lib_free(toks);
      return (uint32_t)-1;
    }
    token_index += consumed_tokens;
    if (token_index >= token_count) {
      lib_free(toks);
      return 0;
    }
  }
}

/* 0x45a640 */
int32_t AM_FASTCALL Script_ParsePadsAndEvents(char *script_text)
{
    char tokens[0x1000][32];
    int32_t token_count;
    token_count = Script_TokenizeMessages(script_text, tokens, 0x1000);
    if (token_count <= 0) {
        return 0;
    }

    int32_t token_index;
    token_index = 0;
    while (token_index < token_count) {
        if (strcmp(tokens[token_index], (const char *)g_padKeyword) == 0) {
            int32_t consumed_tokens;
            consumed_tokens = Pad_Parse(tokens[token_index], token_count - token_index);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_readPadError);
                goto	parse_error;
            }
            token_index += consumed_tokens;
        } else if (strcmp(tokens[token_index], (const char *)g_ifKeyword) == 0) {
            int32_t consumed_tokens;
            consumed_tokens = CompoundEvent_Parse(tokens[token_index], token_count - token_index);
            if (consumed_tokens < 0) {
                Dialog_ShowError(g_readCompoundEventError);
                goto	parse_error;
            }
            token_index += consumed_tokens;
        } else {
            Dialog_ShowError(g_unknownInitalWordError, tokens[token_index]);
            goto	parse_error;
        }
    }

    return 0;

parse_error:
    Token_ComputeContextStart((uint32_t)(uintptr_t)tokens, token_index);
    return -1;
}

/* 0x45a770 */
uint32_t AM_STDCALL Script_NopEventCallbackType1(uint32_t unused_arg_1, uint32_t unused_arg_2)
{
    return 0x8;
}

/* 0x45a780 */
uint32_t AM_STDCALL Script_NopEventCallbackType2(uint32_t unused_arg_1, uint32_t unused_arg_2)
{
    return 0x8;
}

/* 0x45a790 */
uint32_t ObjUntyped::Script_Init(void)
{
    uint32_t script_source = (uint32_t)this;
    int32_t section_text;
    int32_t section_result;

    Script_Free();
    Event_ResetCallbackBuckets();
    Timer_InitSlotPool();
    Pad_ResetTables();

    memset(g_controlEventNames, 0, 0x5a0 * 4);
    memset(g_controlEventUseCounts, 0, 0x50 * 4);
    memset(g_scriptMessages, 0, 0x100 * 4);

    g_controlEventCount = 0;
    g_scriptMessageCount = 0;
    g_compoundEventHead = 0;
    g_animatorHead = 0;

    section_text = ((struct ObjUntyped *)(script_source))->Map_ReplaceScriptText();
    if (section_text != 0) {
        section_result = (int32_t)Script_ParsePadsAndEvents((char *)section_text);
        if (section_result < 0)
            return (uint32_t)section_result;
    }

    if (g_game->network_role == 0) {
        section_text = ((struct ObjUntyped *)(script_source))->Map_ReplaceObjectScriptText();
        if (section_text != 0) {
            section_result = (int32_t)((struct ObjUntyped *)((uint32_t)section_text))->Script_ParseObjectDefinitions();
            if (section_result < 0)
                return (uint32_t)section_result;
        }
    }

    if (g_targetTraceToggle != 0) {
        Script_Nop4();
        Script_Nop1();
    }

    Event_RegisterCallback(1, -1, (uint32_t)Script_NopEventCallbackType1, 0);
    Event_RegisterCallback(2, -1, (uint32_t)Script_NopEventCallbackType2, 0);
    Event_RegisterCallback(8, (int32_t)((struct ObjUntyped *)((void *)g_greenwinsEventName))->Event_RegisterControlName(), (uint32_t)Game_SelectGreenWinner, 0);
    Event_RegisterCallback(8, (int32_t)((struct ObjUntyped *)((void *)g_tanwinsEventName))->Event_RegisterControlName(), (uint32_t)Game_SelectTanWinner, 0);
    Event_RegisterCallback(8, (int32_t)((struct ObjUntyped *)((void *)g_bluewinsEventName))->Event_RegisterControlName(), (uint32_t)Game_SelectBlueWinner, 0);
    Event_RegisterCallback(8, (int32_t)((struct ObjUntyped *)((void *)g_graywinsEventName))->Event_RegisterControlName(), (uint32_t)Game_SelectGrayWinner, 0);

    g_scriptEventsInitialized = 1;

    Timer_ResetClock();
    Script_RegisterEventCallbacks();
    ((struct ObjUntyped *)(0))->Army_ClearSlotFlag();
    ((struct ObjUntyped *)(1))->Army_ClearSlotFlag();
    ((struct ObjUntyped *)(2))->Army_ClearSlotFlag();
    ((struct ObjUntyped *)(3))->Army_ClearSlotFlag();
    section_result = (int32_t)Armies_ClearAffiliations();

    g_cheatParalysis = 0;
    g_movementOverride = 0;
    g_invulnerability = 0;
    g_suppressPrimarySargeSighting = 0;
    g_allahMode = 0;
    g_cheatPairMode = 0;
    g_scriptResetFlag = 0;
    g_cheatFlag = 0;
    g_waypointMode = 0;

    return (uint32_t)section_result;
}

/* 0x45a950 */
uint32_t Script_Free(void)
{

    if (g_scriptEventsInitialized == 0) {
        return 0;
    }

    Event_FreeQueuesAndCallbacks();
    EventTimers_Nop();
    Pad_FreeNames();
    CompoundEvent_FreeAll();
    Animator_FreeAll();

    uint32_t *message_slot = (uint32_t *)g_scriptMessages;
    int32_t message_index = 0;
    while (message_index < (int32_t)g_scriptMessageCount) {
        if (*message_slot != 0) {
            lib_free((void *)(uintptr_t)*message_slot);
            *message_slot = 0;
        }
        message_index++;
        message_slot++;
    }

    g_scriptEventsInitialized = 0;
    return g_scriptEventsInitialized;
}

/* 0x45a9c0 */
uint32_t ObjUntyped::Net_GetArmySlotStatus(void)
{
    uint32_t army_color = (uint32_t)this;
    uint32_t slot_status = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(army_color);
    if (slot_status != 0) {
        slot_status = ((struct NetConnection *)(g_netConnection))->Net_GetSlotOccupancy(slot_status);
    } else {
        slot_status = 1;
    }
    return slot_status;
}

/* 0x45a9f0 */
uint32_t Net_PostArmyStatusEvents(void)
{
    {
        uint32_t slot_status = ((struct ObjUntyped *)(0))->Net_GetArmySlotStatus();
        if (!slot_status) {
            if (((struct ObjUntyped *)((void *)g_greenNotPlayingEvent))->Event_RegisterControlName() > 0) {
                Event_Post(0, slot_status, slot_status, 8, 1);
            }
        }
        if ((int32_t)slot_status < 0) {
            if (((struct ObjUntyped *)((void *)g_greenleftearlyEventName))->Event_RegisterControlName() > 0) {
                Event_Post(0, 0, 0, 8, 1);
            }
        }
    }
    {
        uint32_t slot_status = ((struct ObjUntyped *)(1))->Net_GetArmySlotStatus();
        if (!slot_status) {
            if (((struct ObjUntyped *)((void *)g_tanNotPlayingEvent))->Event_RegisterControlName() > 0) {
                Event_Post(0, slot_status, slot_status, 8, 1);
            }
        }
        if ((int32_t)slot_status < 0) {
            if (((struct ObjUntyped *)((void *)g_tanleftearlyEventName))->Event_RegisterControlName() > 0) {
                Event_Post(0, 0, 0, 8, 1);
            }
        }
    }
    {
        uint32_t slot_status = ((struct ObjUntyped *)(2))->Net_GetArmySlotStatus();
        if (!slot_status) {
            if (((struct ObjUntyped *)((void *)g_blueNotPlayingEvent))->Event_RegisterControlName() > 0) {
                Event_Post(0, slot_status, slot_status, 8, 1);
            }
        }
        if ((int32_t)slot_status < 0) {
            if (((struct ObjUntyped *)((void *)g_blueleftearlyEventName))->Event_RegisterControlName() > 0) {
                Event_Post(0, 0, 0, 8, 1);
            }
        }
    }
    {
        uint32_t slot_status = ((struct ObjUntyped *)(3))->Net_GetArmySlotStatus();
        if (!slot_status) {
            if (((struct ObjUntyped *)((void *)g_grayNotPlayingEvent))->Event_RegisterControlName() > 0) {
                Event_Post(0, slot_status, slot_status, 8, 1);
            }
        }
        if ((int32_t)slot_status < 0) {
            if (((struct ObjUntyped *)((void *)g_grayleftearlyEventName))->Event_RegisterControlName() > 0) {
                Event_Post(0, 0, 0, 8, 1);
            }
        }
    }
    return 0;
}

/* 0x45ab40 */
uint32_t Event_PostStartup(void)
{
    if (g_game->network_role != 0) {
        Net_PostArmyStatusEvents();
    }

    uint32_t startup_event_id = ((struct ObjUntyped *)((void *)g_startupEventName))->Event_RegisterControlName();
    if ((int32_t)startup_event_id > 0) {
        Event_Post(8, startup_event_id, 0, 0, 1);
    }

    return Armies_DispatchInactiveObjectEvents();
}

/* 0x45ab80 */
static uint32_t object_type_index(const struct Sarge *obj)      { return OBJID_TYPE(obj->object_id) - 1; }
static uint32_t object_subtype_index(const struct Sarge *obj)   { return OBJID_SUBTYPE(obj->object_id) - 1; }
static uint16_t object_army_color(const struct Sarge *obj)
{
    return (uint16_t)((struct ObjUntyped *)(OBJID_ARMY_PLUS1(obj->object_id) - 1))->Army_GetSlotMapping();
}

/* 0x45ab80 */
uint32_t AM_FASTCALL Pad_MatchesFilter(uint32_t pad_filter, void *occupant)
{
    const struct Sarge *object = (const struct Sarge *)occupant;
    uint32_t type;

    if (pad_filter & 0x80000000)
        return ((uint32_t)object->event_id | 0x80000000u) == pad_filter;
    if ((pad_filter & 0x1) && object_type_index(object) != OBJ_TYPE_SARGE - 1) return 0;
    if ((pad_filter & 0x2) && object_type_index(object) != OBJ_TYPE_UNIT - 1) return 0;
    if (pad_filter & 0x4) {
        type = object_type_index(object);
        if (type != OBJ_TYPE_SARGE - 1 && type != OBJ_TYPE_UNIT - 1) return 0;
    }
    if (pad_filter & 0x8) {
        if (object_type_index(object) != 2) return 0;
        if (object_subtype_index(object) != 1) return 0;
    }
    if (pad_filter & 0x10) {
        if (object_type_index(object) != 2) return 0;
        if (object_subtype_index(object) != 2) return 0;
    }
    if (pad_filter & 0x20) {
        if (object_type_index(object) != 2) return 0;
        if (object_subtype_index(object) != 3) return 0;
    }
    if (pad_filter & 0x40) {
        if (object_type_index(object) != 2) return 0;
        if (object_subtype_index(object) != 4) return 0;
    }
    if ((pad_filter & 0x80) && object_type_index(object) != 2) return 0;
    if (pad_filter & 0x100) {
        if (object_type_index(object) != 2) return 0;
        type = object_subtype_index(object);
        if (type != 1 && type != 2 && type != 3) return 0;
    }
    if (pad_filter & 0x200) {
        type = object_type_index(object);
        if (type != OBJ_TYPE_VEHICLE - 1 && type != OBJ_TYPE_SARGE - 1) return 0;
    }
    if ((pad_filter & 0x400) && object_army_color(object) != 0) return 0;
    if ((pad_filter & 0x800) && object_army_color(object) != 1) return 0;
    if ((pad_filter & 0x1000) && object_army_color(object) != 3) return 0;
    if ((pad_filter & 0x2000) && object_army_color(object) != 2) return 0;
    if (pad_filter & 0x4000) {
        type = object_type_index(object);
        if (type == OBJ_TYPE_UNIT - 1) return (uint32_t)(int32_t)(int8_t)object->heading;
        if (type == OBJ_TYPE_SARGE - 1) return (uint32_t)(int32_t)(int8_t)object->alternate_action_mode;
        return 0;
    }
    return 1;
}

/* 0x45adc0 */
uint32_t AM_FASTCALL Relation_Test(int32_t required_count, int32_t relation, int32_t occupant_count)
{
    switch (relation) {
    case 0: return (uint32_t)(required_count == occupant_count);
    case 1: return (uint32_t)(occupant_count < required_count);
    case 2: return (uint32_t)(occupant_count > required_count);
    default: return 0;
    }
}

/* 0x45ae00 */
uint32_t AM_FASTCALL Pad_DispatchPendingExit(uint32_t delay_ticks, int32_t event_id, uint32_t event_type, int32_t pad)
{
    if (((struct NetConnection *)pad)->receive_ring_index == event_id) {
        Event_Post(event_type, 0, 0, delay_ticks, 0);
    }
    return 0;
}

/* 0x45ae30 */
uint32_t AM_FASTCALL Pad_DispatchPendingEnter(uint32_t unused_ecx, int32_t event_id, uint32_t event_type, int32_t pad)
{
    if (((struct NetConnection *)pad)->send_ring_index == event_id) {
        Event_Post(event_type, 0, 0, 0, 0);
    }
    return 0;
}

/* 0x45ae60 */
uint32_t AM_FASTCALL Pad_UpdateCondition(struct ScriptPad *pad, void *occupant)
{

    const volatile uint32_t *source_id_pointer = (volatile const unsigned int *)(occupant);
    uint32_t object_id = source_id_pointer != NULL ? *source_id_pointer : 0;
    uint32_t condition = Relation_Test(pad->required_count, (int8_t)pad->relation_code,
                                   pad->occupant_count);
    uint8_t was_met = pad->condition_met;
    uint32_t result = (condition & 0xffffff00u) | was_met;

    if (condition != 0) {
        if (was_met != 0) {
            return result;
        }

        pad->condition_met = 1;
        pad->pending_exit_id = 0;
        if (pad->enter_delay != 0) {
            if (g_eventHostState != 2) {
                return result;
            }

            int32_t pending_event_id = Event_AllocateId();
            pad->pending_enter_id = pending_event_id;
            Event_RegisterCallback(8, pending_event_id, (uint32_t)(uintptr_t)Pad_DispatchPendingEnter, (uint32_t)(uintptr_t)pad);
            return Event_Post(8, pad->pending_enter_id, object_id, pad->enter_delay, 1);
        }

        result = g_game->network_role;
        if (result == 0 || ((*source_id_pointer >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK) == OBJ_TYPE_SARGE) {
            return Event_Post(1, pad->pad_index, object_id, 0, 0);
        }
        return result;
    }

    if (was_met == 0) {
        return result;
    }

    pad->condition_met = 0;
    pad->pending_enter_id = 0;
    if (pad->exit_delay != 0) {
        if (g_eventHostState != 2) {
            return result;
        }

        int32_t pending_event_id = Event_AllocateId();
        pad->pending_exit_id = pending_event_id;
        Event_RegisterCallback(8, pending_event_id, (uint32_t)(uintptr_t)Pad_DispatchPendingExit, (uint32_t)(uintptr_t)pad);
        return Event_Post(8, pad->pending_exit_id, object_id, pad->exit_delay, 1);
    }

    result = g_game->network_role;
    if (result == 0 || ((*source_id_pointer >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK) == OBJ_TYPE_SARGE) {
        return Event_Post(2, pad->pad_index, object_id, 0, 0);
    }
    return result;
}

/* 0x45afb0 */
void AM_FASTCALL PadList_HandleEnter(void *occupant, struct PadList *pad_list)
{

    if (pad_list->pad_count <= 0) {
        return;
    }

    int32_t list_index = 0;
    do {
        int16_t idx = pad_list->pad_indices[list_index];
        struct ScriptPad *pad = &g_scriptPads[idx];

        if (pad->has_count_condition == 0) {
            if (Pad_MatchesFilter(pad->filter_flag, occupant) != 0) {
                Event_Post(1, (uint32_t)(int32_t)pad->pad_index, *(uint32_t *)occupant, 0, 0);
            }
        } else if (pad->has_count_condition == 1) {
            if (Pad_MatchesFilter(pad->filter_flag, occupant) != 0) {
                pad->occupant_count++;
                Pad_UpdateCondition(pad, occupant);
            }
        }

        list_index++;
    } while (list_index < (int32_t)pad_list->pad_count);
}

/* 0x45b040 */
uint32_t AM_FASTCALL PadList_HandleExit(uint32_t occupant, void *pad_list)
{
    struct PadList *list;
    int32_t list_index;
    struct ScriptPad *rec;
    int32_t remaining_occupants;

    list = (struct PadList *)pad_list;
    if (list->pad_count <= 0) {
        return 0;
    }
    for (list_index = 0; list_index < (int32_t)list->pad_count; list_index++) {
        rec = &g_scriptPads[list->pad_indices[list_index]];
        if (rec->has_count_condition == 1 && Pad_MatchesFilter(rec->filter_flag, (void *)occupant) != 0) {
            remaining_occupants = (int32_t)(rec->occupant_count - 1);
            rec->occupant_count = (uint32_t)remaining_occupants;
            if (remaining_occupants >= 0) {
                Pad_UpdateCondition(rec, (void *)occupant);
            } else {
                rec->occupant_count = 0;
            }
        }
    }
    return 0;
}

/* 0x45b0b0 */
uint32_t ObjUntyped::Pad_UpdateObjectMembership(void)
{
    int32_t object = (int32_t)this;
    struct Sarge *obj = (struct Sarge *)(uintptr_t)object;
    struct MapPadList *entries = (struct MapPadList *)(g_mapPadLists);
    int32_t current_cell = obj->cell;
    int32_t cell_b = obj->previous_cell;
    uint8_t current_pad = 0;
    uint8_t previous_pad = 0;
    uint32_t membership_changed = 0;

    if (current_cell == cell_b)
        return 0;

    if (g_cellPadMasks != 0) {
        const uint8_t *pad_layer = (const uint8_t *)g_cellPadMasks;
        uint8_t current_pad_mask = current_cell != 0 ? pad_layer[current_cell] : 0;
        uint8_t previous_pad_mask = cell_b != 0 ? pad_layer[cell_b] : 0;

        if (current_pad_mask != previous_pad_mask) {
            uint8_t entered_pad_mask = (uint8_t)(current_pad_mask & ~previous_pad_mask);
            uint8_t exited_pad_mask = (uint8_t)(previous_pad_mask & ~current_pad_mask);
            int32_t pad_bit_index;

            for (pad_bit_index = 0; pad_bit_index < 8; pad_bit_index++) {
                if (entered_pad_mask & (1 << pad_bit_index))
                    PadList_HandleEnter(obj, (struct PadList *)(&entries[pad_bit_index]));
                else if (exited_pad_mask & (1 << pad_bit_index))
                    PadList_HandleExit((uint32_t)(uintptr_t)obj, &entries[pad_bit_index]);
            }
            membership_changed = 1;
        }
    }

    if (g_cellPadNumbers != 0) {
        const uint8_t *pad_layer = (const uint8_t *)g_cellPadNumbers;

        if (obj->cell != 0)
            current_pad = pad_layer[obj->cell];
        if (obj->previous_cell != 0)
            previous_pad = pad_layer[obj->previous_cell];

        if (current_pad != previous_pad) {
            if (current_pad != 0)
                PadList_HandleEnter(obj, (struct PadList *)(&entries[current_pad]));
            if (previous_pad != 0)
                PadList_HandleExit((uint32_t)(uintptr_t)obj, &entries[previous_pad]);
            membership_changed = 1;
        }
    }

    return membership_changed;
}

/* 0x45b1f0 */
uint32_t ObjUntyped::Pad_GetName(void)
{
    int32_t pad_index = (int32_t)this;
    if (pad_index >= 0 && pad_index < (int32_t)g_scriptPadCount) {
        return ((uint32_t *)g_scriptPadNames)[pad_index];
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
int32_t AM_FASTCALL Pad_Parse(void *token_buffer, int32_t token_count)
{
    char (*token)[0x20] = (char (*)[0x20])token_buffer;
    char **pad_names = (char ** )(g_scriptPadNames);
    struct MapPadList *map_entries = (struct MapPadList *)(g_mapPadLists);
    struct ScriptPad *pad;
    struct MapPadList *entry;
    uint32_t pad_index;
    const char *name_end;
    uint32_t name_capacity;
    char *pad_name;
    int32_t map_number;
    int32_t token_index;

    if (token_count < 4 || !pad_token_equals(token[0], (const char *)g_padKeyword))
        return -1;
    if (((struct ObjUntyped *)(token[1]))->Token_Classify() != 3)
        return -1;

    g_scriptPads[g_scriptPadCount].pad_index = (int16_t)g_scriptPadCount;
    name_end = token[1];
    while (*name_end != '\0')
        ++name_end;
    name_capacity = (uint32_t)(name_end - token[1]) + 2;
    pad_name = (char *)(uintptr_t)lib_malloc(name_capacity);
    pad_names[g_scriptPadCount] = pad_name;
    lib_sprintf(pad_name, g_stringFormat, token[1]);
    g_scriptPads[g_scriptPadCount].has_count_condition = 0;

    if (((struct ObjUntyped *)(token[2]))->Token_Classify() != 4)
        return -1;
    map_number = ((struct ObjUntyped *)((uint32_t)(uintptr_t)token[2]))->Number_ParseNonnegativeInteger();
    if (map_number < 0 || map_number > 0x100)
        return -1;

    pad_index = g_scriptPadCount;
    entry = &map_entries[map_number];
    entry->pad_indices[entry->pad_count] = (int16_t)pad_index;
    entry->pad_count = (int8_t)(entry->pad_count + 1);
    g_scriptPads[pad_index].map_pad_number = (int16_t)map_number;

    for (token_index = 3; token_index < token_count; ++token_index) {
        uint32_t existing_filter;
        uint32_t filter_bit;

        if (((struct ObjUntyped *)(token[token_index]))->Token_Classify() != 3)
            break;
        pad = &g_scriptPads[g_scriptPadCount];
        existing_filter = pad->filter_flag;
        if (existing_filter & 0x80000000u)
            break;

        if (pad_token_equals(token[token_index], g_everythingKeyword))
            continue;

        if (pad_token_equals(token[token_index], g_sargeKeyword))
            filter_bit = 0x0001;
        else if (pad_token_equals(token[token_index], g_unitKeyword))
            filter_bit = 0x0002;
        else if (pad_token_equals(token[token_index], g_armymanKeyword))
            filter_bit = 0x0004;
        else if (pad_token_equals(token[token_index], g_jeepKeyword))
            filter_bit = 0x0008;
        else if (pad_token_equals(token[token_index], g_tankKeyword))
            filter_bit = 0x0010;
        else if (pad_token_equals(token[token_index], g_halftrackKeyword))
            filter_bit = 0x0020;
        else if (pad_token_equals(token[token_index], g_convoyKeyword))
            filter_bit = 0x0040;
        else if (pad_token_equals(token[token_index], g_vehicleKeyword))
            filter_bit = 0x0080;
        else if (pad_token_equals(token[token_index], g_groundvehicleKeyword))
            filter_bit = 0x0100;
        else if (pad_token_equals(token[token_index], g_commanderKeyword))
            filter_bit = 0x0200;
        else if (pad_token_equals(token[token_index], g_greenKeyword))
            filter_bit = 0x0400;
        else if (pad_token_equals(token[token_index], (const char *)g_tanKeyword))
            filter_bit = 0x0800;
        else if (pad_token_equals(token[token_index], g_greyKeyword) ||
                 pad_token_equals(token[token_index], g_grayKeyword))
            filter_bit = 0x1000;
        else if (pad_token_equals(token[token_index], g_blueKeyword))
            filter_bit = 0x2000;
        else if (pad_token_equals(token[token_index], (const char *)g_npcPadFilter))
            filter_bit = 0x4000;
        else {
            uint32_t item_number = (uint32_t)((struct ObjUntyped *)(token[token_index]))->Script_FindItemNumber();
            g_scriptPads[g_scriptPadCount].filter_flag = item_number | 0x80000000u;
            continue;
        }
        pad->filter_flag = existing_filter | filter_bit;
    }

    if (token_index == token_count || ((struct ObjUntyped *)(token[token_index]))->Token_Classify() != 2) {
        ++g_scriptPadCount;
        return token_index;
    }

    if (token[token_index][0] != '<' && token[token_index][0] != '=' && token[token_index][0] != '>')
        return -1;
    if (token_index == token_count - 1 || ((struct ObjUntyped *)(token[token_index + 1]))->Token_Classify() != 4)
        return -1;

    pad = &g_scriptPads[g_scriptPadCount];
    pad->has_count_condition = 1;
    pad->required_count = (int16_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)token[token_index + 1]))->Number_ParseNonnegativeInteger();
    switch (token[token_index][0]) {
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

    token_index += 2;
    if (token_index != token_count) {
        if (((struct ObjUntyped *)(token[token_index]))->Token_Classify() == 3 &&
            pad_token_equals(token[token_index], g_delayKeyword)) {
            int16_t delay_ticks;

            if (token_count <= token_index + 2)
                return -1;
            if (((struct ObjUntyped *)(token[token_index + 1]))->Token_Classify() != 4 &&
                ((struct ObjUntyped *)(token[token_index + 1]))->Token_Classify() != 7)
                return -1;
            delay_ticks = (int16_t)((struct ObjUntyped *)(token[token_index + 1]))->Number_ParseTenths();
            g_scriptPads[g_scriptPadCount].enter_delay = delay_ticks;
            if (delay_ticks < 0)
                return -1;

            if (((struct ObjUntyped *)(token[token_index + 2]))->Token_Classify() != 4 &&
                ((struct ObjUntyped *)(token[token_index + 2]))->Token_Classify() != 7)
                return -1;
            delay_ticks = (int16_t)((struct ObjUntyped *)(token[token_index + 2]))->Number_ParseTenths();
            g_scriptPads[g_scriptPadCount].exit_delay = delay_ticks;
            if (delay_ticks < 0)
                return -1;
            token_index += 3;
        }
        pad = &g_scriptPads[g_scriptPadCount];
    }

    Pad_UpdateCondition(pad, NULL);
    ++g_scriptPadCount;
    return token_index;
}

/* 0x45ba70 */
uint32_t Script_Nop4(void)
{
    return 0;
}

/* 0x45ba80 */
uint32_t Pad_ResetTables(void)
{

    memset(g_scriptPads, 0, 0x4800);

    memset(g_mapPadLists, 0, 0x2200);

    memset(g_scriptPadNames, 0, 0x800);

    g_scriptPadCount = 0;

    return 0;
}

/* 0x45bab0 */
uint32_t Pad_FreeNames(void)
{

    int32_t pad_count = (int32_t)g_scriptPadCount;
    uint32_t *pad_names = (uint32_t *)g_scriptPadNames;

    for (int32_t i = 0; i < pad_count; i++) {
        uint32_t pad_name = pad_names[i];
        if (pad_name != 0) {
            lib_free((void *)(uintptr_t)pad_name);
            pad_names[i] = 0;
        }
    }

    g_scriptPadCount = 0;
    memset(g_mapPadLists, 0, 0x2200);
    return 0;
}

/* 0x45bb00 */
int32_t ObjUntyped::Pad_FindByName(void)
{
    const char * pad_name = (const char *)this;

    const char *const *pad_names = (const char *const *)g_scriptPadNames;
    int32_t i;

    for (i = 0; i < (int32_t)g_scriptPadCount; ++i) {
        if (strcmp(pad_name, pad_names[i]) == 0) {
            return g_scriptPads[i].pad_index;
        }
    }

    return -1;
}

/* 0x45bb80 */
int32_t ObjUntyped::Pad_GetMapNumber(void)
{
    int32_t pad_index = (int32_t)this;

    int32_t list_index = 0;
    int32_t pad_count = (int32_t)g_scriptPadCount;

    if (pad_count <= 0) {
        return -1;
    }

    while (g_scriptPads[list_index].pad_index != pad_index) {
        ++list_index;
        if (list_index >= pad_count) {
            return -1;
        }
    }

    return g_scriptPads[list_index].map_pad_number;
}
