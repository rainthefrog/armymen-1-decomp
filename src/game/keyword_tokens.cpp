#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x421a80 */
uint32_t ObjUntyped::Keyword_LAT(void)
{
    uint16_t initial_word = (uint16_t)this;

    uint32_t parsed_integer = initial_word;
    uint32_t parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();

    if (parse_result != 0) {
        g_keywordStorageFirstWord = (uint16_t)parsed_integer;
        return (parse_result & 0xffff0000u) | (uint16_t)parsed_integer;
    }

    return parse_result;
}

/* 0x421aa0 */
uint32_t ObjUntyped::Keyword_MLA(void)
{
    uint16_t initial_word = (uint16_t)this;

    uint32_t parsed_integer = initial_word;
    uint32_t parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();

    if (parse_result != 0)
        g_keywordStorageSecondWord = (uint16_t)parsed_integer;

    return parse_result;
}

/* 0x421ac0 */
uint32_t ObjUntyped::Keyword_VIS_RANGE(void)
{
    int32_t parsed_integer = (int32_t)this;
    uint32_t parse_result;
    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) {
        goto	end;
    }
    if (g_lineStepRadius == (uint32_t)parsed_integer) {
        g_lineStepRadius = (uint32_t)parsed_integer;
    }
end:
    return parse_result;
}

static void read_number_into(uint32_t *dst)
{
    uint32_t v;
    if (((struct ObjUntyped *)(&v))->Text_ReadInteger() != 0)
        *dst = v;
}

/* 0x421af0 */
void Keyword_VEHICLE_DANGER(void)
{
    read_number_into(&g_vehicleDangerRange);
}

/* 0x421b10 */
void Keyword_VEHICLE_STANDOFF(void)
{
    read_number_into(&g_vehicleStandoffRange);
}

/* 0x421b30 */
uint32_t ObjUntyped::Keyword_TROOPER_TURN_RATE(void)
{
    uint32_t parsed_integer = (uint32_t)this;
    uint32_t parse_result;
    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) {
        goto	done;
    }
    g_combatStepLimit = parsed_integer;
done:
    return 0;
}

/* 0x421b50 */
uint32_t ObjUntyped::Keyword_TROOPER_POSE_RATE(void)
{
    uint32_t parsed_integer = (uint32_t)this;
    uint32_t parse_result;
    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) {
        goto	done;
    }
    g_trooperPoseRate = parsed_integer;
done:
    return 0;
}

/* 0x421b70 */
void Keyword_TROOPER_SLIDE_RATE(void)
{
    read_number_into(&g_positionAlignmentShift);
}

/* 0x421b90 */
void Keyword_DEFENSE_RADIUS(void)
{
    read_number_into(&g_combatCellRange);
}

/* 0x421bb0 */
void Keyword_ATTACK_RADIUS(void)
{
    read_number_into(&g_attackRadius);
}

/* 0x421bd0 */
uint32_t ObjUntyped::Keyword_ATTACK_HUNT_RADIUS(void)
{
    uint32_t parsed_integer = (uint32_t)this;
    uint32_t handler_result;

    handler_result = ((struct ObjUntyped *)((void *)&parsed_integer))->Text_ReadInteger();

    if (handler_result != 0) {
        handler_result = parsed_integer;
        g_attackHuntRadius = handler_result;
    }

    return handler_result;
}

/* 0x421bf0 */
void Keyword_FOLLOW_RADIUS(void)
{
    read_number_into(&g_followRadius);
}

/* 0x421c10 */
void Keyword_FOLLOW_ENGAGED_RADIUS(void)
{
    read_number_into(&g_engagedFollowRadius);
}

/* 0x421c30 */
void Keyword_PARACOUNT(void)
{
    read_number_into(&g_paratrooperTrooperCount);
}

/* 0x421c50 */
uint32_t ObjUntyped::Unit_SelectRecord(void)
{
    int32_t record_index = (int32_t)this;
    g_recordMode = 0;
    g_activeRecord = record_index * 0x40 + (uint32_t)g_unitRecords;
    return 0;
}

/* 0x421c70 */
uint32_t ObjUntyped::Weapon_SelectSingleRecord(void)
{
    int32_t record_index = (int32_t)this;
    g_recordMode = 3;
    g_activeRecord = (uint32_t)g_mode3Records + record_index * 4;
    return 0;
}

/* 0x421c90 */
uint32_t ObjUntyped::Keyword_SelectRecordMode1(void)
{
    int32_t record_index = (int32_t)this;
    g_recordMode = 0x1;
    g_activeRecord = record_index * 0x28 + (uint32_t)g_weaponRecords;
    return 0;
}

/* 0x421cb0 */
uint32_t ObjUntyped::Keyword_SelectRecordMode2(void)
{
    int32_t record_index = (int32_t)this;
    uint32_t record_stride_units = record_index * 3;
    g_recordMode = 2;
    uint32_t record_address = record_stride_units * 8 + (uint32_t)g_mode2Records;
    g_activeRecord = record_address;
    return record_address;
}

/* 0x421cd0 */
uint32_t Keyword_TROOPERS(void)
{

    uint32_t *unit_record = (unsigned int *)(g_activeRecord);
    uint32_t trooper_index = 0;

    do {
        struct KeywordEntry *rec = (struct KeywordEntry *)Keywords_FindEntry();
        if (rec != NULL) {
            uint32_t keyword_argument = rec->argument;
            if ((int32_t)keyword_argument >= 0x12c && (int32_t)keyword_argument <= 0x133) {
                if (trooper_index == 0) {
                    *unit_record = keyword_argument + 0xfffffed4;
                } else {
                    *(unit_record + 1) = keyword_argument + 0xfffffed4;
                }
            }
        }
        trooper_index++;
    } while (trooper_index < 2);

    return 0;
}

/* 0x421d20 */
uint32_t ObjUntyped::Keyword_CAPACITY(void)
{
    uint8_t unused_ecx = (uint8_t)this;

    uint32_t parsed_integer;
    uint32_t handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();

    if (handler_result != 0) {
        handler_result = g_activeRecord;
        ((uint8_t *)handler_result)[0x16] = (uint8_t)parsed_integer;
    }

    return handler_result;
}

/* 0x421d40 */
uint32_t ObjUntyped::Keyword_TROOPS(void)
{
    uint16_t parsed_integer = (uint16_t)this;
    uint32_t handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (handler_result != 0) {
        struct WeaponRecord *record = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        record->unused_00a = parsed_integer;
        handler_result = g_activeRecord;
    }
    return handler_result;
}

/* 0x421d60 */
void ObjUntyped::Keyword_WEAPON(void)
{
    int32_t handler_argument = (int32_t)this;
    uint32_t *single_weapon_record;
    struct WeaponRecord *rec1;
    int32_t weapon_count;
    int32_t weapon_index;

    if (g_recordMode == 3) {
        single_weapon_record = (uint32_t *)(uintptr_t)g_activeRecord;
        weapon_count = 1;
        rec1 = (struct WeaponRecord *)(uintptr_t)handler_argument;
    } else if (g_recordMode == 1) {
        rec1 = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        single_weapon_record = (uint32_t *)(uintptr_t)handler_argument;
        weapon_count = 2;
    } else {
        single_weapon_record = (uint32_t *)(uintptr_t)handler_argument;
        weapon_count = handler_argument;
        rec1 = (struct WeaponRecord *)(uintptr_t)handler_argument;
    }

    for (weapon_index = 0; weapon_index < weapon_count; weapon_index++) {
        struct KeywordEntry *tok_rec = (struct KeywordEntry *)(uintptr_t)Keywords_FindEntry();
        if (tok_rec != NULL) {
            int32_t keyword_argument = (int32_t)tok_rec->argument;
            if (keyword_argument >= 0x1f5 && keyword_argument <= 0x3fb) {
                uint32_t weapon_id = (uint32_t)(keyword_argument - 500);
                if (g_recordMode == 3) {
                    *single_weapon_record = weapon_id;
                } else if (weapon_index == 0) {
                    rec1->first_weapon_id = weapon_id;
                } else {
                    rec1->second_weapon_id = weapon_id;
                }
            }
        }
    }
}

/* 0x421e00 */
uint32_t ObjUntyped::Keyword_TROOP_STRENGTH(void)
{
    uint16_t initial_word = (uint16_t)this;
    uint32_t parsed_integer = initial_word;
    uint32_t parse_result;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) {
        return parse_result;
    }

    if (g_recordMode == 0) {
        struct UnitRecord *record = (struct UnitRecord *)(uintptr_t)g_activeRecord;
        record->unused_008 = parsed_integer;
        return g_activeRecord;
    }

    if (g_recordMode == 1) {
        struct UnitRecord *record = (struct UnitRecord *)(uintptr_t)g_activeRecord;
        record->unused_008 = parsed_integer;
        return g_activeRecord;
    }

    return g_recordMode;
}

/* 0x421e40 */
void ObjUntyped::Keyword_SPEED(void)
{
    int32_t handler_argument = (int32_t)this;
    int32_t parsed_integer;
    struct UnitRecord *rec0;
    struct WeaponRecord *rec1;
    int32_t field_count;
    int32_t field_index;

    parsed_integer = handler_argument;
    if (g_recordMode == 0) {
        rec0 = (struct UnitRecord *)(uintptr_t)g_activeRecord;
        field_count = 3;
        rec1 = (struct WeaponRecord *)(uintptr_t)handler_argument;
    } else if (g_recordMode == 1) {
        rec1 = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        rec0 = (struct UnitRecord *)(uintptr_t)handler_argument;
        field_count = 2;
    } else {
        rec0 = (struct UnitRecord *)(uintptr_t)handler_argument;
        field_count = handler_argument;
        rec1 = (struct WeaponRecord *)(uintptr_t)handler_argument;
    }

    for (field_index = 0; field_index < field_count; field_index++) {
        if (((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger() != 0) {
            if (g_recordMode == 0) {
                if (field_index == 0) {
                    rec0->speed_first = (uint16_t)parsed_integer;
                } else if (field_index == 1) {
                    rec0->speed_second = (uint16_t)parsed_integer;
                } else if (field_index == 2) {
                    rec0->speed_third = (uint16_t)parsed_integer;
                }
            } else {
                if (field_index == 0) {
                    rec1->speed_or_target = (uint16_t)parsed_integer;
                } else if (field_index == 1) {
                    rec1->unused_014 = (uint16_t)parsed_integer;
                }
            }
        }
    }
}

/* 0x421ef0 */
uint32_t ObjUntyped::Keyword_AMMO(void)
{
    uint16_t parsed_integer = (uint16_t)this;

    struct Sprite *edi = (struct Sprite *)(intptr_t)g_activeRecord;
    uint32_t field_index = 0;
    uint32_t parse_result = 0;

    do {
        parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (parse_result != 0) {
            if (field_index == 0) {
                edi->height = parsed_integer;
            } else {
                edi->previous_height = parsed_integer;
            }
        }
        field_index = field_index + 1;
    } while (field_index < 2);

    return parse_result;
}

/* 0x421f30 */
uint32_t ObjUntyped::Keyword_FUEL(void)
{
    uint16_t parsed_integer = (uint16_t)this;
    struct WordPairRecord *object = (struct WordPairRecord *)(uintptr_t)g_activeRecord;
    uint32_t handler_result;
    uint32_t field_index;

    for (field_index = 0; field_index < 2; field_index++) {
        handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (handler_result != 0) {
            if (field_index == 0) {
                object->fuel = parsed_integer;
                handler_result = (handler_result & 0xffff0000u) | (uint32_t)parsed_integer;
            } else {
                object->unused_01e = parsed_integer;
            }
        }
    }
    return handler_result;
}

/* 0x421f70 */
uint32_t ObjUntyped::Keyword_RATE_OF_FIRE(void)
{
    uint16_t initial_word = (uint16_t)this;
    uint32_t parsed_integer = initial_word;
    struct UnitRecord *rec = (struct UnitRecord *)(uintptr_t)g_activeRecord;
    uint32_t field_index = 0;
    uint32_t handler_result = 0;
    do {
        handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (handler_result != 0) {
            if (field_index == 0) {
                rec->unused_000 = (uint16_t)parsed_integer;
                handler_result = (handler_result & 0xffff0000u) | (uint16_t)parsed_integer;
            } else {
                rec->rate_of_fire = (uint16_t)parsed_integer;
            }
        }
        field_index++;
    } while (field_index < 2);
    return handler_result;
}

/* 0x421fb0 */
uint32_t Weapon_SetModeOne(void)
{
    uint32_t record_address = g_activeRecord;
    ((struct UnitRecord *)(uintptr_t)record_address)->alternate_type = 1;
    return record_address;
}

/* 0x421fc0 */
uint32_t Keyword_GROUND_MISSILE(void)
{
    struct NodeReference *object = (struct NodeReference *)(uintptr_t)g_activeRecord;
    object->node_move_argument = 2;
    return (uint32_t)(uintptr_t)object;
}

/* 0x421fd0 */
uint32_t Keyword_CONE(void)
{
    uint32_t record_address = g_activeRecord;
    ((struct UnitRecord *)(uintptr_t)record_address)->alternate_type = 3;
    return record_address;
}

/* 0x421fe0 */
uint32_t Keyword_AREA(void)
{
    uint32_t record_address = g_activeRecord;
    ((struct UnitRecord *)(uintptr_t)record_address)->alternate_type = 4;
    return record_address;
}

/* 0x421ff0 */
uint32_t ObjUntyped::Keyword_MINIMUM_RANGE(void)
{
    uint16_t initial_word = (uint16_t)this;

    uint32_t parsed_integer = initial_word;
    uint32_t handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (handler_result != 0) {
        handler_result = g_activeRecord;
        ((struct UnitRecord *)(uintptr_t)handler_result)->unused_008 = (uint16_t)parsed_integer;
    }
    return handler_result;
}

/* 0x422010 */
void ObjUntyped::Keyword_MAXIMUM_RANGE(void)
{
    int32_t initial_integer = (int32_t)this;
    int32_t parsed_integer;

    parsed_integer = initial_integer;
    if (((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger() != 0) {
        struct WeaponRecord *rec = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        rec->unused_00a = (uint16_t)parsed_integer;
    }
}

/* 0x422030 */
void ObjUntyped::Keyword_VELOCITY(void)
{
    int32_t initial_integer = (int32_t)this;
    int32_t parsed_integer;

    parsed_integer = initial_integer;
    if (((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger() != 0) {
        struct WeaponRecord *rec = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        rec->unused_014 = (uint16_t)parsed_integer;
    }
}

/* 0x422050 */
void ObjUntyped::Keyword_Z_VELOCITY(void)
{
    int32_t initial_integer = (int32_t)this;
    int32_t parsed_integer;

    parsed_integer = initial_integer;
    if (((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger() != 0) {
        struct WeaponRecord *rec = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        rec->z_velocity = (uint16_t)parsed_integer;
    }
}

/* 0x422070 */
uint32_t ObjUntyped::Keyword_COLLISION(void)
{
    uint16_t parsed_integer = (uint16_t)this;
    uint32_t parse_result;
    struct WeaponRecord *record;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result != 0) {
        record = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        record->collision = parsed_integer;
    }
    return parse_result;
}

/* 0x422090 */
void ObjUntyped::Keyword_ARMOR(void)
{
    int32_t initial_integer = (int32_t)this;
    int32_t parsed_integer;

    parsed_integer = initial_integer;
    if (((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger() != 0) {
        struct WeaponRecord *rec = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        rec->armor = (uint16_t)parsed_integer;
    }
}

/* 0x4220b0 */
uint32_t ObjUntyped::Keyword_PERCENTAGE_DECREASE_RATE(void)
{
    uint8_t initial_byte = (uint8_t)this;
    uint32_t parsed_integer = initial_byte;
    uint32_t handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (handler_result != 0) {
        handler_result = g_activeRecord;
        ((struct WeaponRecord *)(uintptr_t)handler_result)->percentage_decrease_rate = (uint8_t)parsed_integer;
    }
    return handler_result;
}

/* 0x4220d0 */
uint32_t ObjUntyped::Keyword_DAMAGE(void)
{
    uint16_t parsed_integer = (uint16_t)this;
    struct WeaponRecord *record;
    uint32_t handler_result;

    handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (handler_result != 0) {
        handler_result = g_activeRecord;
        record = (struct WeaponRecord *)(uintptr_t)handler_result;
        record->damage = parsed_integer;
    }
    return handler_result;
}

/* 0x4220f0 */
uint32_t ObjUntyped::Keyword_DAMAGE_DECREASE_RATE(void)
{
    uint8_t parsed_integer = (uint8_t)this;
    struct WeaponRecord *record;
    uint32_t parse_result;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result != 0) {
        record = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        record->damage_decrease_rate = parsed_integer;
    }
    return parse_result;
}

/* 0x422110 */
uint32_t ObjUntyped::Keyword_DRIFT(void)
{
    uint16_t initial_word = (uint16_t)this;
    uint32_t parsed_integer = initial_word;
    uint32_t handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    struct WeaponRecord *rec;

    if (handler_result != 0) {
        handler_result = g_activeRecord;
        rec = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
        rec->unused_00e = (uint16_t)parsed_integer;
    }
    return handler_result;
}

/* 0x422130 */
void ObjUntyped::Keyword_ACCEL(void)
{
    int32_t handler_argument = (int32_t)this;
    int32_t parsed_integer;
    struct WeaponRecord *rec;
    int32_t field_index;

    parsed_integer = handler_argument;
    if (g_recordMode == 1) {
        rec = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
    } else {
        rec = (struct WeaponRecord *)(uintptr_t)parsed_integer;
    }

    for (field_index = 0; field_index < 3; field_index++) {
        if (((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger() != 0) {
            if (field_index == 0) {
                rec->unused_00a = (uint16_t)parsed_integer;
            } else if (field_index == 1) {
                rec->acceleration_or_target = (uint16_t)parsed_integer;
            } else if (field_index == 2) {
                rec->unused_00e = (uint16_t)parsed_integer;
            }
        }
    }
}

/* 0x422190 */
uint32_t Keyword_TARGET(void)
{

    struct WeaponRecord *record = (struct WeaponRecord *)(uintptr_t)g_activeRecord;
    uint32_t first_integer;
    uint32_t second_integer;
    uint32_t handler_result = ((struct ObjUntyped *)(&first_integer))->Text_ReadInteger();

    if (handler_result == 0) {
        return handler_result;
    }

    handler_result = ((struct ObjUntyped *)(&second_integer))->Text_ReadInteger();
    if (handler_result == 0) {
        return handler_result;
    }

    if (g_recordMode == 0) {
        record->speed_or_target = (uint16_t)first_integer;
        record->unused_014 = (uint16_t)second_integer;
        return g_recordMode;
    }

    if (g_recordMode == 1) {
        record->target_first = (uint16_t)first_integer;
        record->target_second = (uint16_t)second_integer;
        return (uint16_t)second_integer;
    }

    handler_result = g_recordMode - 4;
    if (handler_result == 0) {
        record->unused_00a = (uint16_t)first_integer;
        record->acceleration_or_target = (uint16_t)second_integer;
        return (uint16_t)first_integer;
    }

    return handler_result;
}

/* 0x422210 */
uint32_t ObjUntyped::Keyword_T_0_to_T_15(void)
{
    int32_t record_index = (int32_t)this;
    struct IntegerRecord *record = &g_integerRecords[(uint32_t)record_index];
    uint32_t field_index = 0;
    uint32_t handler_result = 0;
    uint32_t parsed_integer = (uint32_t)record_index;

    g_recordMode = 5;
    g_activeRecord = (uint32_t)(uintptr_t)record;

    while ((int32_t)field_index <= 3) {
        handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (handler_result != 0) {
            switch (field_index) {
            case 0:
                record->first_integer = (uint16_t)parsed_integer;
                handler_result = (handler_result & 0xffff0000U) | record->first_integer;
                break;
            case 1:
                record->unused_002 = (uint16_t)parsed_integer;
                break;
            case 2:
                record->unused_004 = (uint16_t)parsed_integer;
                break;
            case 3:
                record->fourth_integer = (uint16_t)parsed_integer;
                handler_result = (handler_result & 0xffff0000U) | record->fourth_integer;
                break;
            }
        }
        ++field_index;
    }
    return handler_result;
}

/* 0x422230 */
uint32_t ObjUntyped::Keyword_ROCK_to_SITEMS(void)
{
    int16_t keyword_argument = (int16_t)this;
    uint32_t parsed_integer;
    uint32_t stage_ordinal;
    uint32_t parse_result;
    struct AiKeyEntry *entry;
    struct AiKeyEntry *table;
    uint32_t definition_count;
    uint32_t definition_index;

    g_recordMode = 6;
    g_categoryKey = (uint16_t)((int32_t)keyword_argument - 801);
    g_activeRecord = (uint32_t)(uintptr_t)g_defaultDefinitions;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) {
        return parse_result;
    }
    if (parsed_integer != 0) {
        return ((struct ObjUntyped *)((int32_t)parsed_integer))->ObjectDefinition_ReadVariant();
    }

    parse_result = ((struct ObjUntyped *)(&stage_ordinal))->Text_ReadInteger();
    if (parse_result == 0) {
        return parse_result;
    }

    table = (struct AiKeyEntry *)g_defaultDefinitions;
    entry = NULL;
    definition_count = g_defaultDefinitionCount;
    if ((int32_t)definition_count > 0) {
        for (definition_index = 0; definition_index < definition_count; ++definition_index) {
            if ((uint16_t)table[definition_index].category_key == g_categoryKey &&
                (uint16_t)table[definition_index].stage_index == (uint16_t)stage_ordinal - 1U) {
                entry = &table[definition_index];
                break;
            }
        }
    }

    if (entry == NULL) {
        if ((int32_t)definition_count >= 100) {
            return (uint32_t)(uintptr_t)((uint8_t *)g_defaultDefinitionsStageIndex + definition_count * 0x14);
        }

        entry = &table[definition_count];
        g_defaultDefinitionCount = definition_count + 1;
        entry->category_key = g_categoryKey;
        entry->stage_index = (uint16_t)((uint16_t)stage_ordinal - 1U);
    }

    entry->variant_key = 0;
    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result != 0) {
        entry->defined_flag = 1;
        parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (parse_result != 0) {
            entry->layer = (uint16_t)parsed_integer;
            parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
            if (parse_result != 0) {
                entry->hit_points = (uint16_t)parsed_integer;
                parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
                if (parse_result != 0) {
                    entry->height = (uint8_t)parsed_integer;
                    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
                    if (parse_result != 0) {
                        entry->cell_increment = (uint8_t)parsed_integer;
                        parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
                        if (parse_result != 0) {
                            entry->cell_trace_value = (uint8_t)parsed_integer;
                            parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
                            if (parse_result != 0) {
                                entry->hit_threshold = (uint8_t)parsed_integer;
                                parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
                                if (parse_result != 0) {
                                    entry->damage_reduction = (uint8_t)parsed_integer;
                                    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
                                    if (parse_result != 0) {
                                        entry->cell_update_steps = (uint16_t)parsed_integer;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return parse_result;
}

/* 0x4222d0 */
uint32_t ObjUntyped::ObjectDefinition_ReadVariant(void)
{
    int32_t variant_key = (int32_t)this;

    int32_t stage_ordinal;

    uint32_t parse_result;
    parse_result = ((struct ObjUntyped *)(&stage_ordinal))->Text_ReadInteger();
    if (parse_result == 0) {
        goto	end;
    }

    int32_t idx;
    idx = stage_ordinal - 1;
    int32_t definition_count;
    definition_count = (int32_t)g_variantDefinitionCount;
    uint16_t category_key;
    category_key = g_categoryKey;
    struct AiKeyEntry * entry;
    entry = NULL;

    if (definition_count > 0) {
        struct AiKeyEntry * tbl;
        tbl = (struct AiKeyEntry *)g_firstVariantKeyAddress;
        int32_t definition_index;

        for (definition_index = 0; definition_index < definition_count; definition_index++) {
            if ((tbl[definition_index].category_key == category_key) &&
                (tbl[definition_index].variant_key == (int16_t)variant_key) &&
                (tbl[definition_index].stage_index == (int16_t)idx)) {
                entry = &tbl[definition_index];
                break;
            }
        }
    }

    if (entry == NULL) {
        if (definition_count >= 0x400) {
            goto	end;
        }
        struct AiKeyEntry * tbl;
        tbl = (struct AiKeyEntry *)g_variantDefinitionsAddress;
        entry = &tbl[(size_t)definition_count];
        g_variantDefinitionCount = (uint32_t)definition_count + 1;
        entry->category_key = category_key;
        entry->variant_key = (uint16_t)variant_key;
        entry->stage_index = (uint16_t)idx;
    }

    int32_t parsed_integer;

    parsed_integer = variant_key;
    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->defined_flag = (uint16_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->layer = (uint16_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->hit_points = (uint16_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->height = (uint8_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->cell_increment = (uint8_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->cell_trace_value = (uint8_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->hit_threshold = (uint8_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->damage_reduction = (uint8_t)parsed_integer;

    parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (parse_result == 0) goto	end;
    entry->cell_update_steps = (uint16_t)parsed_integer;

end:
    return parse_result;
}

/* 0x4225d0 */
uint32_t ObjUntyped::Keyword_UNIT_POWER(void)
{
    uint16_t parsed_integer = (uint16_t)this;
    uint32_t field_address = (uint32_t)g_templateType0UnitPower;
    uint32_t parse_result;
    do {
        parse_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (parse_result != 0) {
            *(uint16_t *)field_address = parsed_integer;
        }
        field_address += 0x40;
    } while (field_address <= (uint32_t)g_templateType0UnitPowerLast);
    return parse_result;
}

/* 0x422600 */
void Keyword_UNIT(void)
{
    struct KeywordEntry *rec;
    int32_t keyword_argument;

    rec = (struct KeywordEntry *)(uintptr_t)Keywords_FindEntry();
    if (rec != NULL) {
        keyword_argument = (int32_t)rec->argument;
        if (keyword_argument >= 0xc8 && keyword_argument <= 0xcf) {
            struct UnitRecord *table = (struct UnitRecord *)g_unitRecords;
            g_recordMode = 0;
            g_activeRecord = (uint32_t)(uintptr_t)&table[keyword_argument];
        }
    }
}

/* 0x422640 */
uint32_t ObjUntyped::Unit_ReadName(void)
{
    char * fallback_destination = (char *)this;
    uint32_t name_address = g_activeRecord + 0x18U;
    char *name_destination = (char *)(uintptr_t)name_address;

    if (g_recordMode != 0)
        name_destination = fallback_destination;
    g_activeRecord = name_address;

    int32_t quoted_length = (int32_t)Text_ReadQuotedToken(name_destination, 0x1fU);
    if (quoted_length > 0)
        return (uint32_t)quoted_length;

    uint32_t default_length = 0;
    do {
        name_destination[default_length] = g_missingUnitName[default_length];
        ++default_length;
    } while (g_missingUnitName[default_length - 1U] != '\0');
    return default_length;
}

/* 0x4226a0 */
uint32_t Keyword_COMPOSITION(void)
{
    uint32_t null_address = 0;
    struct Sprite *target;
    volatile uint8_t *member_flags;
    char composition_token[0x78];
    uint32_t token_result;

    if (g_recordMode != 0)
        target = (struct Sprite *)(uintptr_t)null_address;
    else
        target = (struct Sprite *)(uintptr_t)g_activeRecord;

    target->rect_top = 0;
    target->rect_right = 0;
    member_flags = (volatile uint8_t *)&target->rect_top;

    token_result = (uint32_t)((struct ObjUntyped *)(&composition_token))->Text_ReadToken();
    if (token_result == 1) {
        for (uint32_t i = 0; i < 8; ++i) {
            if (composition_token[0] == 'S' || composition_token[0] == 's')
                member_flags[i] = 0;
            else if (composition_token[0] == 'R' || composition_token[0] == 'r')
                member_flags[i] = 1;

            token_result = (uint32_t)((struct ObjUntyped *)(&composition_token))->Text_ReadToken();
            if (token_result != 1)
                break;
        }
    }
    return token_result;
}

/* 0x422720 */
uint32_t ObjUntyped::Keyword_BASEDOOR(void)
{
    int32_t initial_integer = (int32_t)this;
    uint32_t parsed_integer = (uint32_t)initial_integer;
    uint32_t handler_result;
    struct ActionStep *record;
    int32_t field_index;

    handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
    if (handler_result == 0) {
        return handler_result;
    }
    handler_result = parsed_integer;
    if ((int32_t)handler_result >= 0x20) {
        return handler_result;
    }

    record = (struct ActionStep *)((uint8_t *)g_actionSteps + handler_result * 6U);
    for (field_index = 0; field_index <= 3; ++field_index) {
        handler_result = ((struct ObjUntyped *)(&parsed_integer))->Text_ReadInteger();
        if (handler_result == 0) {
            continue;
        }
        if (field_index == 0) {
            record->sequence_id = (int16_t)(uint16_t)parsed_integer;
            handler_result = (uint16_t)parsed_integer;
        } else if (field_index == 1) {
            record->step_flag = (int16_t)(uint16_t)parsed_integer;
            handler_result = 0;
        } else if (field_index == 2) {
            record->callback_sequence_id = (int16_t)(uint16_t)parsed_integer;
            handler_result = 0;
        } else {
            handler_result = 1;
        }
    }
    return handler_result;
}

/* 0x422790 */
uint32_t ObjUntyped::Keyword_CAMPAIGN(void)
{
    uint16_t unused_ecx = (uint16_t)this;
    struct AiDefaultRecord *esi;
    uint32_t key = 0;
    uint32_t campaign_index;
    int32_t token_result;

    (void)unused_ecx;

    esi = (struct AiDefaultRecord *)(uintptr_t)lib_malloc(0x1094);
    memset(esi, 0, 0x1094);

    if (((struct ObjUntyped *)(&key))->Text_ReadInteger() == 0) {
        lib_free(esi);
        return 0;
    }

    esi->campaign_id = (uint16_t)key;

    campaign_index = g_campaignCount;
    g_activeCampaign = (uint32_t)(uintptr_t)esi;
    g_recordMode = 7;
    g_campaignRecords[campaign_index] = esi;
    g_campaignCount = campaign_index + 1;
    g_activeRecord = (uint32_t)(uintptr_t)esi;

    token_result = ((struct ObjUntyped *)(esi->loading_image_path))->Text_ReadToken();
    if (token_result != 0) {
        token_result = ((struct ObjUntyped *)(esi->image_name))->Text_ReadToken();
    }
    return (uint32_t)token_result;
}

/* 0x422820 */
uint32_t ObjUntyped::Keyword_SCENARIO(void)
{
    uint16_t initial_word = (uint16_t)this;
    struct AiDefaultRecord *obj = (struct AiDefaultRecord *)(uintptr_t)g_activeCampaign;
    struct AiDefaultSubRecord *sub = &obj->scenarios[obj->scenario_count];
    uint32_t scenario_value = initial_word;
    uint32_t handler_result = ((struct ObjUntyped *)(&scenario_value))->Text_ReadInteger();
    if (handler_result != 0) {
        sub->scenario_id = (uint16_t)scenario_value;
        int32_t count = obj->scenario_count + 1;
        obj->scenario_count = count;
        g_activeScenarioCount = (uint32_t)count;
        g_recordMode = 8;
        g_activeRecord = (uint32_t)(uintptr_t)sub;
        handler_result = (uint32_t)count;
    }
    return handler_result;
}

/* 0x422880 */
uint32_t ObjUntyped::Mission_ReadRecord(void)
{
    uint16_t initial_word = (uint16_t)this;

    struct AiDefaultRecord *obj = (struct AiDefaultRecord *)g_activeCampaign;
    int32_t idx = obj->scenario_count;
    struct AiDefaultSubRecord *sub = &obj->scenarios[idx - 1];
    int32_t mission_index = sub->mission_count;
    struct AiDefaultLeafRecord *leaf = &sub->missions[mission_index];

    uint32_t mission_value = initial_word;
    uint32_t handler_result = ((struct ObjUntyped *)(&mission_value))->Text_ReadInteger();
    if (handler_result != 0) {
        leaf->mission_id = (uint16_t)mission_value;
        sub->mission_count++;
        handler_result = (uint32_t)((struct ObjUntyped *)(&leaf->map_basename[0x21]))->Text_ReadToken();
        g_recordMode = 9;
        g_activeRecord = (uint32_t)leaf;
    } else {
        handler_result = 0;
    }
    return handler_result;
}

struct TextRecord422900 {
    uint8_t unknown_0x000[0x006];
    char text[0x21];
};

/* 0x422900 */
uint32_t Keywords_ReadQuotedField(void)
{

    char *text_destination = NULL;
    if (g_recordMode == 7U) {
        struct AiDefaultLeafRecord *leaf =
            (struct AiDefaultLeafRecord *)(uintptr_t)g_activeRecord;
        text_destination = (char *)&leaf->sound_ids[0];
    } else if (g_recordMode == 8U) {
        struct TextRecord422900 *record =
            (struct TextRecord422900 *)(uintptr_t)g_activeRecord;
        text_destination = record->text;
    } else if (g_recordMode == 9U) {
        struct AiDefaultRecord *record = (struct AiDefaultRecord *)(uintptr_t)g_activeRecord;
        text_destination = (char *)&record->campaign_name[0x18];
    }
    return Text_ReadQuotedToken(text_destination, 0x40U);
}

/* 0x422940 */
uint32_t Keywords_ReadRecordInteger(void)
{
    uint32_t mode_difference;
    mode_difference = g_recordMode;
    int integer_destination;
    integer_destination = 0;
    mode_difference -= 7;
    if (mode_difference == 0) {
        integer_destination = g_activeRecord;
    } else {
        mode_difference--;
        if (mode_difference == 0) {
            integer_destination = g_activeRecord;
        } else {
            mode_difference--;
            if (mode_difference != 0) {
                goto	skip_call;
            }
            integer_destination = g_activeRecord;
        }
    }
skip_call:
    return ((struct ObjUntyped *)((void *)integer_destination))->Text_ReadInteger();
}

/* 0x422960 */
uint32_t Keyword_MESSAGE(void)
{
    struct Sprite *object;
    char sound_name[0x44];
    int32_t handler_result;
    int32_t sound_index;

    handler_result = (int32_t)g_recordMode;
    if (handler_result != 9) {
        return (uint32_t)handler_result;
    }

    object = (struct Sprite *)(uintptr_t)g_activeRecord;
    object->message_id = -1;
    object->packed_point = (uint32_t)-1;
    object->previous_point = -1;
    object->fourth_message_sound = -1;

    handler_result = ((struct ObjUntyped *)(sound_name))->Text_ReadToken();
    if (handler_result != 1) {
        return (uint32_t)handler_result;
    }

    object->message_id = ((struct ObjUntyped *)(sound_name))->Audio_FindSoundIdByName();
    handler_result = ((struct ObjUntyped *)(sound_name))->Text_ReadToken();
    if (handler_result == 0) {
        return 0;
    }

    object->packed_point = (uint32_t)((struct ObjUntyped *)(sound_name))->Audio_FindSoundIdByName();
    sound_index = 2;
    while (sound_index < 4) {
        handler_result = ((struct ObjUntyped *)(sound_name))->Text_ReadToken();
        if (handler_result == 0) {
            return 0;
        }
        if (sound_index == 2) {
            handler_result = ((struct ObjUntyped *)(sound_name))->Audio_FindSoundIdByName();
            object->previous_point = handler_result;
        } else {
            handler_result = ((struct ObjUntyped *)(sound_name))->Audio_FindSoundIdByName();
            object->fourth_message_sound = handler_result;
        }
        sound_index++;
    }

    return (uint32_t)handler_result;
}

/* 0x4229e0 */
void Mission_ReadToken(void)
{

    if (g_recordMode != 9U) {
        return;
    }

    struct Sprite *object = (struct Sprite *)(uintptr_t)g_activeRecord;
    ((struct ObjUntyped *)(&object->mission_token_buffer[0x27]))->Text_ReadToken();
}

/* 0x422a00 */
void Mission_ReadAdditionalToken(void)
{

    if (g_recordMode == 9U) {
        struct AiDefaultLeafRecord *leaf = (struct AiDefaultLeafRecord *)(uintptr_t)g_activeRecord;
        ((struct ObjUntyped *)(&leaf->map_basename[0x42]))->Text_ReadToken();
    }
}

/* 0x422a20 */
uint32_t Keyword_MUSIC(void)
{
    char music_name[0x34];
    uint32_t record_mode = g_recordMode;
    int32_t music_count = 0;
    int32_t *first_music_slot = NULL;
    int32_t *second_music_slot = NULL;
    int32_t music_index;
    uint32_t handler_result = record_mode - 9;

    if (record_mode == 7) {
        struct AiDefaultRecord *rec = (struct AiDefaultRecord *)(uintptr_t)g_activeRecord;
        music_count = 1;
        first_music_slot = &rec->music_id;
    } else if (record_mode == 9) {
        struct AiDefaultLeafRecord *leaf = (struct AiDefaultLeafRecord *)(uintptr_t)g_activeRecord;
        music_count = 2;
        first_music_slot = &leaf->sound_table[0];
        second_music_slot = &leaf->sound_table[1];
    }

    for (music_index = 0; music_index < music_count; music_index++) {
        int32_t *music_slot = (music_index == 0) ? first_music_slot : second_music_slot;
        handler_result = ((struct ObjUntyped *)(music_name))->Text_ReadToken();
        if (handler_result != 0) {
            handler_result = ((struct ObjUntyped *)(&music_name))->Audio_FindSoundIdByName();
            *music_slot = (int32_t)handler_result;
        }
    }
    return handler_result;
}

/* 0x422aa0 */
void Keyword_AVI(void)
{

    if (g_recordMode != 8) {
        return;
    }

    uint32_t record_address = g_activeRecord;
    uint32_t token_index = 0;

    do {
        uint32_t token_destination;
        if (token_index == 0) {
            token_destination = record_address + 0x47;
        } else {
            token_destination = token_index + record_address + (token_index << 5) + 0x47;
        }
        ((struct ObjUntyped *)((char *)token_destination))->Text_ReadToken();
        token_index++;
    } while (token_index < 4);
}

/* 0x422ae0 */
uint32_t ObjUntyped::Keyword_KEY(void)
{
    uint16_t initial_word = (uint16_t)this;
    uint32_t record_address = g_activeRecord;
    uint32_t record_key = initial_word;
    uint32_t handler_result = ((struct ObjUntyped *)(&record_key))->Text_ReadInteger();
    if (handler_result != 0) {
        ((struct UnitRecord *)(uintptr_t)record_address)->key = (uint16_t)record_key;
        handler_result = (handler_result & 0xffff0000u) | (uint16_t)record_key;
    }
    return handler_result;
}

struct KeywordTableEntry {
    const char *name;
    uint32_t argument;
    uint32_t callback;
};

/* 0x422b10 */
uint32_t Keywords_FindEntry(void)
{

    char keyword_token[132];
    const struct KeywordTableEntry *keyword_entry = (const struct KeywordTableEntry *)(g_keywordTable);
    g_textCursor = ((struct ObjUntyped *)((char *)(uintptr_t)g_textCursor))->Text_SkipLeadingSeparators();
    const char *text_cursor = (const char *)(uintptr_t)g_textCursor;
    if (*text_cursor == '\n' || *text_cursor == '\0' || ((struct ObjUntyped *)(keyword_token))->Text_ReadToken() != 1)
        return 0;

    if (keyword_token[0] == '#')
        return (uint32_t)(uintptr_t)keyword_entry;

    for (;; ++keyword_entry) {
        if (strcmp(keyword_entry->name, keyword_token) == 0)
            return (uint32_t)(uintptr_t)keyword_entry;
        if (strcmp(keyword_entry->name, g_keywordTableEnd) == 0)
            return 0;
    }
}

/* 0x422c50 */
int32_t ObjUntyped::Text_ReadToken(void)
{
    char * token_destination = (char *)this;
    g_textCursor = ((struct ObjUntyped *)((char *)g_textCursor))->Text_SkipLeadingSeparators();
    char *token_source = (char *)lib_strtok((void *)g_textCursor, (void *)g_tokenSeparators);
    if (token_source == NULL) {
        token_destination[0] = 0;
        return 0;
    }
    strcpy(token_destination, token_source);
    g_textCursor = g_textCursor + (uint32_t)strlen(token_source) + 1;
    return 1;
}

/* 0x422cd0 */
uint32_t ObjUntyped::Text_ReadInteger(void)
{
    void * integer_destination = (void *)this;
    g_textCursor = ((struct ObjUntyped *)((char *)g_textCursor))->Text_SkipLeadingSeparators();
    *(uint32_t *)integer_destination = 0;
    char *integer_token = (char *)lib_strtok((void *)g_textCursor, (void *)g_tokenSeparators);
    if (!integer_token) {
        return 0;
    }
    uint8_t first_character = (uint8_t)*integer_token;
    uint32_t character_index = (uint32_t)(int8_t)first_character + 0xffffffd5;
    if (character_index > 0xe) {
        return 0;
    }
    if ((first_character >= '0' && first_character <= '9') || first_character == '+' || first_character == '-') {
        int scan_result = lib_sscanf(integer_token, (const char *)g_integerFormat, integer_destination);
        if (scan_result != -1) {
            uint32_t token_length = 0;
            while (integer_token[token_length] != '\0') {
                token_length++;
            }
            g_textCursor += token_length + 1;
            return 1;
        }
    }
    return 0;
}

/* 0x422d80 */
uint32_t AM_FASTCALL Text_ReadQuotedToken(char *text_destination, uint32_t buffer_capacity)
{

    g_textCursor = ((struct ObjUntyped *)((char *)(uintptr_t)g_textCursor))->Text_SkipLeadingSeparators();
    text_destination[0] = '\0';
    char *text_cursor = (char *)(uintptr_t)g_textCursor;
    if (*text_cursor != '"')
        return UINT32_MAX;

    ++text_cursor;
    g_textCursor = (uint32_t)(uintptr_t)text_cursor;
    char *quoted_token = (char *)(uintptr_t)lib_strtok(text_cursor, g_quoteSeparators);
    if (quoted_token == NULL)
        return UINT32_MAX;

    uint32_t copy_length = 0;
    while (quoted_token[copy_length] != '\0')
        ++copy_length;

    uint32_t copy_limit = buffer_capacity - 1;
    if ((int32_t)copy_length > (int32_t)copy_limit)
        copy_length = copy_limit;

    lib_crt_strncpy(text_destination, quoted_token, copy_length);
    text_destination[(int32_t)copy_length] = '\0';
    g_textCursor += copy_length + 1;
    return copy_length;
}

/* 0x422e00 */
uint32_t Keywords_ReadLine(void)
{

    memset(g_lineBuffer, 0, 0xff);
    g_lineIndex += 1;

    if (g_inputResource == 0) {
        if (lib_fgets((char *)g_lineBuffer, 0xff,
                      (void *)(uintptr_t)g_inputFile) == 0)
            return 0;

        g_textCursor = (uint32_t)(uintptr_t)g_lineBuffer;
        return 1;
    }

    uint8_t *line_destination = (uint8_t *)g_lineBuffer;
    uint8_t *resource_source = (uint8_t *)(uintptr_t)g_resourceSource;
    for (;;) {
        *line_destination++ = *resource_source++;
    }
    return 0;
}

/* 0x422e70 */
uint32_t Text_ForceNewline(void)
{
    uint8_t *text_cursor = (uint8_t *)g_textCursor;
    uint8_t cursor_character = *text_cursor;
    if (cursor_character == 0) {
        return 0;
    }
    if (cursor_character == 0xa) {
        return 0;
    }
    *text_cursor = 0xa;
    return 0;
}

/* 0x422e90 */
uint32_t Campaign_FindMissionText(void)
{
    int32_t campaign_count;
    campaign_count = g_campaignCount;
    struct AiDefaultRecord ** table_ptr;
    table_ptr = g_campaignRecords;
    int32_t campaign_index;
    campaign_index = 0;

    if (campaign_count <= 0) {
        return 0;
    }

    do {
        struct AiDefaultRecord * rec;
        rec = *table_ptr;
        int32_t scenario_limit;
        scenario_limit = rec->scenarios[0].scenario_id;
        struct AiDefaultSubRecord * sub_ptr;
        sub_ptr = &rec->scenarios[0];
        int32_t scenario_index;
        scenario_index = 0;

        if (scenario_limit <= 0) {
            goto	next_table;
        }

        do {
            int32_t mission_limit;
            mission_limit = sub_ptr->scenario_id;
            struct AiDefaultLeafRecord * leaf_ptr;
            leaf_ptr = &sub_ptr->missions[0];
            int32_t mission_index;
            mission_index = 0;

            if (mission_limit <= 0) {
                goto	next_sub;
            }

            do {
                ((struct ObjUntyped *)((int32_t)leaf_ptr))->Voice_FindText();
                mission_index++;
                leaf_ptr = &sub_ptr->missions[mission_index];
            } while (mission_index < mission_limit);

        next_sub:
            scenario_index++;
            sub_ptr = &rec->scenarios[scenario_index];
        } while (scenario_index < scenario_limit);

    next_table:
        campaign_index++;
        table_ptr++;
    } while (campaign_index < campaign_count);

    return 0;
}

/* 0x422f30 */
int32_t Campaign_FindScenarioEnd(void)
{

    int32_t scenario_end = (int32_t)g_campaignCount;
    if (scenario_end <= 0) {
        return scenario_end;
    }

    struct AiDefaultRecord **edx = g_campaignRecords;
    int32_t campaigns_remaining = scenario_end;
    do {
        struct AiDefaultRecord *record = *edx;
        scenario_end = (int32_t)(uintptr_t)record;
        int32_t scenarios_remaining = record->scenario_count;
        if (scenarios_remaining > 0) {
            scenario_end += 0x1a0;
            do {
                scenario_end += 0x3f0;
                scenarios_remaining--;
            } while (scenarios_remaining != 0);
        }
        edx++;
        campaigns_remaining--;
    } while (campaigns_remaining != 0);

    return scenario_end;
}

/* 0x422f70 */
uint32_t Keywords_Nop(void)
{
    return 0;
}

/* 0x422f80 */
uint32_t ObjUntyped::Text_IsDigitOrSign(void)
{
    char * text_cursor = (char *)this;
    uint32_t matches;
    matches = 0;
    uint8_t character;
    character = (uint8_t)text_cursor[0];

    if (character < 0x30) {
        goto	check_plus;
    }
    if (character > 0x39) {
        goto	check_plus;
    }
    goto	set_one;

check_plus:
    if (character != 0x2b) {
        goto	check_minus;
    }
    goto	set_one;

check_minus:
    if (character != 0x2d) {
        goto	done;
    }

set_one:
    matches = 1;

done:
    return matches;
}

/* 0x422fa0 */
uint32_t ObjUntyped::Text_IsSeparatorOrEnd(void)
{
    char * text_cursor = (char *)this;
    uint32_t character = (uint8_t)*text_cursor;
    uint32_t matches = 0;
    if (character == 0x20) {
        matches = 1;
    } else if (character == 0x9) {
        matches = 1;
    } else if (character == 0x3b) {
        matches = 1;
    } else if (character == 0xa) {
        matches = 1;
    } else if (character != 0) {
    } else {
        matches = 1;
    }
    return matches;
}

/* 0x422fd0 */
uint32_t ObjUntyped::Text_SkipLeadingSeparators(void)
{
    char * text_start = (char *)this;
    char * scan_start;
    scan_start = text_start;
    char * nul_cursor;
    nul_cursor = text_start;
    int scan_length;
    scan_length = -1;
    int eax;
    eax = 0;

    while (1) {
        char character;
        character = *(char *)nul_cursor;
        if (character == 0) break;
        nul_cursor++;
        scan_length--;
        if (scan_length == 0) break;
    }
    scan_length = ~scan_length;

    int text_cursor;
    text_cursor = (int)scan_start;
    scan_length--;
    while (1) {
        char character;
        character = *(char *)text_cursor;
        if (character == 0x20) goto	skip_leading;
        if (character == 0x9) goto	skip_leading;
        if (character == 0x3b) {
            int final_character_address;
            final_character_address = scan_length + (int)scan_start - 1;
            if (text_cursor == final_character_address) goto	done;
            goto	skip_leading;
        }
        goto	done;

    skip_leading:
        text_cursor++;
    }

done:
    return (uint32_t)text_cursor;
}

/* 0x423000 */
uint32_t ObjUntyped::Text_FindSeparatorOrEnd(void)
{
    char * text_start = (char *)this;

    char * scan_start;
    scan_start = text_start;
    char * nul_cursor;
    nul_cursor = scan_start;
    int32_t text_length;
    text_length = -1;
    uint8_t character;
    char *text_cursor;

    do {
        character = (uint8_t)nul_cursor[0];
        nul_cursor++;
        text_length--;
        if (character == 0)
            break;
    } while (text_length != 0);

    text_length = ~text_length - 1;
    character = (uint8_t)scan_start[0];
    text_cursor = scan_start;

    if (character == 0x20 || character == 0x09 || character == 0x0a || character == 0 || character == 0x3b)
        goto	done;

    char * final_character_address;
    final_character_address = (char *)((intptr_t)scan_start + text_length - 1);
    if (text_cursor == final_character_address)
        goto	done;

    for (;;) {
        character = (uint8_t)text_cursor[1];
        text_cursor++;
        if (character == 0x20 || character == 0x09 || character == 0x0a || character == 0 || character == 0x3b)
            goto	done;
        if (text_cursor == final_character_address)
            goto	done;
    }

done:
    return (uint32_t)(uintptr_t)text_cursor;
}
