#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/038_keyword.h"

/* 0x421a80 */
uint32_t ObjUntyped::Keyword_LAT(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x421a80);

    uint32_t local_value = arg_1;
    uint32_t result = ((struct ObjUntyped *)(&local_value))->Text_ReadIntField();

    if (result != 0) {
        g_4fe730 = (uint16_t)local_value;
        return (result & 0xffff0000u) | (uint16_t)local_value;
    }

    return result;
}

/* 0x421aa0 */
uint32_t ObjUntyped::Keyword_MLA(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x421aa0);

    uint32_t local_value = arg_1;
    uint32_t result = ((struct ObjUntyped *)(&local_value))->Text_ReadIntField();

    if (result != 0)
        g_4fe732 = (uint16_t)local_value;

    return result;
}

/* 0x421ac0 */
uint32_t ObjUntyped::Keyword_VIS_RANGE(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x421ac0);
    uint32_t eax;
    eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax == 0) {
        goto	end;
    }
    if (g_4b432c == (uint32_t)arg_1) {
        g_4b432c = (uint32_t)arg_1;
    }
end:
    return eax;
}

static void read_number_into(uint32_t *dst)
{
    uint32_t v;
    if (((struct ObjUntyped *)(&v))->Text_ReadIntField() != 0)
        *dst = v;
}

/* 0x421af0 */
void Keyword_VEHICLE_DANGER(void)
{
    AM_TRACE(0x421af0);
    read_number_into(&g_4b8994);
}

/* 0x421b10 */
void Keyword_VEHICLE_STANDOFF(void)
{
    AM_TRACE(0x421b10);
    read_number_into(&g_4b8998);
}

/* 0x421b30 */
uint32_t ObjUntyped::Keyword_TROOPER_TURN_RATE(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x421b30);
    uint32_t eax;
    eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax == 0) {
        goto	loc_421b47;
    }
    g_4b899c = arg_1;
loc_421b47:
    return 0;
}

/* 0x421b50 */
uint32_t ObjUntyped::Keyword_TROOPER_POSE_RATE(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x421b50);
    uint32_t eax;
    eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax == 0) {
        goto	loc_421b67;
    }
    g_trooperPoseRate = arg_1;
loc_421b67:
    return 0;
}

/* 0x421b70 */
void Keyword_TROOPER_SLIDE_RATE(void)
{
    AM_TRACE(0x421b70);
    read_number_into(&g_4b89a4);
}

/* 0x421b90 */
void Keyword_DEFENSE_RADIUS(void)
{
    AM_TRACE(0x421b90);
    read_number_into(&g_4b2e14);
}

/* 0x421bb0 */
void Keyword_ATTACK_RADIUS(void)
{
    AM_TRACE(0x421bb0);
    read_number_into(&g_4b2e18);
}

/* 0x421bd0 */
uint32_t ObjUntyped::Keyword_ATTACK_HUNT_RADIUS(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x421bd0);
    uint32_t result;

    result = ((struct ObjUntyped *)((void *)&arg_1))->Text_ReadIntField();

    if (result != 0) {
        result = arg_1;
        g_4b2e1c = result;
    }

    return result;
}

/* 0x421bf0 */
void Keyword_FOLLOW_RADIUS(void)
{
    AM_TRACE(0x421bf0);
    read_number_into(&g_4b2e48);
}

/* 0x421c10 */
void Keyword_FOLLOW_ENGAGED_RADIUS(void)
{
    AM_TRACE(0x421c10);
    read_number_into(&g_4b2e4c);
}

/* 0x421c30 */
void Keyword_PARACOUNT(void)
{
    AM_TRACE(0x421c30);
    read_number_into(&g_paraCount);
}

/* 0x421c50 */
uint32_t ObjUntyped::Keyword_SelectUnitRecord(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x421c50);
    g_4fe5f0 = 0;
    g_4fe5e4 = arg_1 * 0x40 + (uint32_t)a_501144;
    return 0;
}

/* 0x421c70 */
uint32_t ObjUntyped::Keyword_SelectMenRecord(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x421c70);
    g_4fe5f0 = 3;
    g_4fe5e4 = (uint32_t)a_503e14 + arg_1 * 4;
    return 0;
}

/* 0x421c90 */
uint32_t ObjUntyped::Keyword_SelectRecordMode1(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x421c90);
    g_4fe5f0 = 0x1;
    g_4fe5e4 = arg_1 * 0x28 + (uint32_t)a_500cc4;
    return 0;
}

/* 0x421cb0 */
uint32_t ObjUntyped::Keyword_SelectRecordMode2(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x421cb0);
    uint32_t v1 = arg_1 * 3;
    g_4fe5f0 = 2;
    uint32_t v2 = v1 * 8 + (uint32_t)a_502164;
    g_4fe5e4 = v2;
    return v2;
}

/* 0x421cd0 */
uint32_t Keyword_TROOPERS(void)
{
    AM_TRACE(0x421cd0);

    uint32_t *edi = (unsigned int *)(g_4fe5e4);
    uint32_t esi = 0;

    do {
        struct TokenHandlerEntry *rec = (struct TokenHandlerEntry *)Table4b3208_FindEntryByToken();
        if (rec != NULL) {
            uint32_t val = rec->argument;
            if ((int32_t)val >= 0x12c && (int32_t)val <= 0x133) {
                if (esi == 0) {
                    *edi = val + 0xfffffed4;
                } else {
                    *(edi + 1) = val + 0xfffffed4;
                }
            }
        }
        esi++;
    } while (esi < 2);

    return 0;
}

/* 0x421d20 */
uint32_t ObjUntyped::Keyword_CAPACITY(void)
{
    uint8_t arg_1 = (uint8_t)this;
    AM_TRACE(0x421d20);

    uint32_t loc_0;
    uint32_t eax = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();

    if (eax != 0) {
        eax = g_4fe5e4;
        ((uint8_t *)eax)[0x16] = (uint8_t)loc_0;
    }

    return eax;
}

/* 0x421d40 */
uint32_t ObjUntyped::Keyword_TROOPS(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x421d40);
    uint32_t eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax != 0) {
        struct Rec500cc4 *record = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        record->field_0x00a = arg_1;
        eax = g_4fe5e4;
    }
    return eax;
}

/* 0x421d60 */
void ObjUntyped::Keyword_WEAPON(void)
{
    int32_t arg_1 = (int32_t)this;
    uint32_t *rec3;
    struct Rec500cc4 *rec1;
    int32_t count;
    int32_t i;

    AM_TRACE(0x421d60);

    if (g_4fe5f0 == 3) {
        rec3 = (uint32_t *)(uintptr_t)g_4fe5e4;
        count = 1;
        rec1 = (struct Rec500cc4 *)(uintptr_t)arg_1;
    } else if (g_4fe5f0 == 1) {
        rec1 = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec3 = (uint32_t *)(uintptr_t)arg_1;
        count = 2;
    } else {
        rec3 = (uint32_t *)(uintptr_t)arg_1;
        count = arg_1;
        rec1 = (struct Rec500cc4 *)(uintptr_t)arg_1;
    }

    for (i = 0; i < count; i++) {
        struct TokenHandlerEntry *tok_rec = (struct TokenHandlerEntry *)(uintptr_t)Table4b3208_FindEntryByToken();
        if (tok_rec != NULL) {
            int32_t tok = (int32_t)tok_rec->argument;
            if (tok >= 0x1f5 && tok <= 0x3fb) {
                uint32_t weapon_id = (uint32_t)(tok - 500);
                if (g_4fe5f0 == 3) {
                    *rec3 = weapon_id;
                } else if (i == 0) {
                    rec1->weapon_id_first = weapon_id;
                } else {
                    rec1->weapon_id_second = weapon_id;
                }
            }
        }
    }
}

/* 0x421e00 */
uint32_t ObjUntyped::Keyword_TROOP_STRENGTH(void)
{
    uint16_t arg_1 = (uint16_t)this;
    uint32_t loc_0 = arg_1;
    uint32_t result;

    AM_TRACE(0x421e00);
    result = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (result == 0) {
        return result;
    }

    if (g_4fe5f0 == 0) {
        struct AiTrooperData *record = (struct AiTrooperData *)(uintptr_t)g_4fe5e4;
        record->field_0x008 = loc_0;
        return g_4fe5e4;
    }

    if (g_4fe5f0 == 1) {
        struct AiTrooperData *record = (struct AiTrooperData *)(uintptr_t)g_4fe5e4;
        record->field_0x008 = loc_0;
        return g_4fe5e4;
    }

    return g_4fe5f0;
}

/* 0x421e40 */
void ObjUntyped::Keyword_SPEED(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t val;
    struct AiTrooperData *rec0;
    struct Rec500cc4 *rec1;
    int32_t count;
    int32_t i;

    AM_TRACE(0x421e40);

    val = arg_1;
    if (g_4fe5f0 == 0) {
        rec0 = (struct AiTrooperData *)(uintptr_t)g_4fe5e4;
        count = 3;
        rec1 = (struct Rec500cc4 *)(uintptr_t)arg_1;
    } else if (g_4fe5f0 == 1) {
        rec1 = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec0 = (struct AiTrooperData *)(uintptr_t)arg_1;
        count = 2;
    } else {
        rec0 = (struct AiTrooperData *)(uintptr_t)arg_1;
        count = arg_1;
        rec1 = (struct Rec500cc4 *)(uintptr_t)arg_1;
    }

    for (i = 0; i < count; i++) {
        if (((struct ObjUntyped *)(&val))->Text_ReadIntField() != 0) {
            if (g_4fe5f0 == 0) {
                if (i == 0) {
                    rec0->speed_first = (uint16_t)val;
                } else if (i == 1) {
                    rec0->speed_second = (uint16_t)val;
                } else if (i == 2) {
                    rec0->speed_third = (uint16_t)val;
                }
            } else {
                if (i == 0) {
                    rec1->field_0x012 = (uint16_t)val;
                } else if (i == 1) {
                    rec1->field_0x014 = (uint16_t)val;
                }
            }
        }
    }
}

/* 0x421ef0 */
uint32_t ObjUntyped::Keyword_AMMO(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x421ef0);

    struct ObjE4 *edi = (struct ObjE4 *)(intptr_t)g_4fe5e4;
    uint32_t esi = 0;
    uint32_t eax = 0;

    do {
        eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
        if (eax != 0) {
            if (esi == 0) {
                edi->height = arg_1;
            } else {
                edi->previous_height = arg_1;
            }
        }
        esi = esi + 1;
    } while (esi < 2);

    return eax;
}

/* 0x421f30 */
uint32_t ObjUntyped::Keyword_FUEL(void)
{
    uint16_t arg_1 = (uint16_t)this;
    struct Rec421f30 *object = (struct Rec421f30 *)(uintptr_t)g_4fe5e4;
    uint32_t result;
    uint32_t i;

    AM_TRACE(0x421f30);
    for (i = 0; i < 2; i++) {
        result = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
        if (result != 0) {
            if (i == 0) {
                object->fuel = arg_1;
                result = (result & 0xffff0000u) | (uint32_t)arg_1;
            } else {
                object->field_0x01e = arg_1;
            }
        }
    }
    return result;
}

/* 0x421f70 */
uint32_t ObjUntyped::Keyword_RATE_OF_FIRE(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x421f70);
    uint32_t loc_0 = arg_1;
    struct AiTrooperData *rec = (struct AiTrooperData *)(uintptr_t)g_4fe5e4;
    uint32_t esi = 0;
    uint32_t eax = 0;
    do {
        eax = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
        if (eax != 0) {
            if (esi == 0) {
                rec->field_0x000_w = (uint16_t)loc_0;
                eax = (eax & 0xffff0000u) | (uint16_t)loc_0;
            } else {
                rec->rate_of_fire = (uint16_t)loc_0;
            }
        }
        esi++;
    } while (esi < 2);
    return eax;
}

/* 0x421fb0 */
uint32_t Record4fe5e4_SetField4To1_421fb0(void)
{
    AM_TRACE(0x421fb0);
    uint32_t eax = g_4fe5e4;
    ((struct AiTrooperData *)(uintptr_t)eax)->field_0x004 = 1;
    return eax;
}

/* 0x421fc0 */
uint32_t Keyword_GROUND_MISSILE_421fc0(void)
{
    struct Rec4273e0 *object = (struct Rec4273e0 *)(uintptr_t)g_4fe5e4;
    AM_TRACE(0x421fc0);
    object->field_0x004 = 2;
    return (uint32_t)(uintptr_t)object;
}

/* 0x421fd0 */
uint32_t Keyword_CONE_421fd0(void)
{
    AM_TRACE(0x421fd0);
    uint32_t eax = g_4fe5e4;
    ((struct AiTrooperData *)(uintptr_t)eax)->field_0x004 = 3;
    return eax;
}

/* 0x421fe0 */
uint32_t Keyword_AREA_421fe0(void)
{
    AM_TRACE(0x421fe0);
    uint32_t eax = g_4fe5e4;
    ((struct AiTrooperData *)(uintptr_t)eax)->field_0x004 = 4;
    return eax;
}

/* 0x421ff0 */
uint32_t ObjUntyped::Keyword_MINIMUM_RANGE(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x421ff0);

    uint32_t slot = arg_1;
    uint32_t eax = ((struct ObjUntyped *)(&slot))->Text_ReadIntField();
    if (eax != 0) {
        eax = g_4fe5e4;
        ((struct AiTrooperData *)(uintptr_t)eax)->field_0x008 = (uint16_t)slot;
    }
    return eax;
}

/* 0x422010 */
void ObjUntyped::Keyword_MAXIMUM_RANGE(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t val;

    AM_TRACE(0x422010);

    val = arg_1;
    if (((struct ObjUntyped *)(&val))->Text_ReadIntField() != 0) {
        struct Rec500cc4 *rec = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec->field_0x00a = (uint16_t)val;
    }
}

/* 0x422030 */
void ObjUntyped::Keyword_VELOCITY(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t val;

    AM_TRACE(0x422030);

    val = arg_1;
    if (((struct ObjUntyped *)(&val))->Text_ReadIntField() != 0) {
        struct Rec500cc4 *rec = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec->field_0x014 = (uint16_t)val;
    }
}

/* 0x422050 */
void ObjUntyped::Keyword_Z_VELOCITY(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t val;

    AM_TRACE(0x422050);

    val = arg_1;
    if (((struct ObjUntyped *)(&val))->Text_ReadIntField() != 0) {
        struct Rec500cc4 *rec = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec->z_velocity = (uint16_t)val;
    }
}

/* 0x422070 */
uint32_t ObjUntyped::Keyword_COLLISION(void)
{
    uint16_t arg_1 = (uint16_t)this;
    uint32_t eax;
    struct Rec500cc4 *record;

    AM_TRACE(0x422070);
    eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax != 0) {
        record = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        record->collision = arg_1;
    }
    return eax;
}

/* 0x422090 */
void ObjUntyped::Keyword_ARMOR(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t val;

    AM_TRACE(0x422090);

    val = arg_1;
    if (((struct ObjUntyped *)(&val))->Text_ReadIntField() != 0) {
        struct Rec500cc4 *rec = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec->armor = (uint16_t)val;
    }
}

/* 0x4220b0 */
uint32_t ObjUntyped::Keyword_PERCENTAGE_DECREASE_RATE(void)
{
    uint8_t arg_1 = (uint8_t)this;
    AM_TRACE(0x4220b0);
    uint32_t loc_0 = arg_1;
    uint32_t eax = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (eax != 0) {
        eax = g_4fe5e4;
        ((struct Rec500cc4 *)(uintptr_t)eax)->percentage_decrease_rate = (uint8_t)loc_0;
    }
    return eax;
}

/* 0x4220d0 */
uint32_t ObjUntyped::Keyword_DAMAGE(void)
{
    uint16_t arg_1 = (uint16_t)this;
    struct Rec500cc4 *record;
    uint32_t eax;

    AM_TRACE(0x4220d0);

    eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax != 0) {
        eax = g_4fe5e4;
        record = (struct Rec500cc4 *)(uintptr_t)eax;
        record->damage = arg_1;
    }
    return eax;
}

/* 0x4220f0 */
uint32_t ObjUntyped::Keyword_DAMAGE_DECREASE_RATE(void)
{
    uint8_t arg_1 = (uint8_t)this;
    struct Rec500cc4 *record;
    uint32_t eax;

    AM_TRACE(0x4220f0);
    eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
    if (eax != 0) {
        record = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        record->damage_decrease_rate = arg_1;
    }
    return eax;
}

/* 0x422110 */
uint32_t ObjUntyped::Keyword_DRIFT(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x422110);
    uint32_t slot = arg_1;
    uint32_t eax = ((struct ObjUntyped *)(&slot))->Text_ReadIntField();
    struct Rec500cc4 *rec;

    if (eax != 0) {
        eax = g_4fe5e4;
        rec = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
        rec->field_0x00e = (uint16_t)slot;
    }
    return eax;
}

/* 0x422130 */
void ObjUntyped::Keyword_ACCEL(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t val;
    struct Rec500cc4 *rec;
    int32_t i;

    AM_TRACE(0x422130);

    val = arg_1;
    if (g_4fe5f0 == 1) {
        rec = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
    } else {
        rec = (struct Rec500cc4 *)(uintptr_t)val;
    }

    for (i = 0; i < 3; i++) {
        if (((struct ObjUntyped *)(&val))->Text_ReadIntField() != 0) {
            if (i == 0) {
                rec->field_0x00a = (uint16_t)val;
            } else if (i == 1) {
                rec->field_0x00c = (uint16_t)val;
            } else if (i == 2) {
                rec->field_0x00e = (uint16_t)val;
            }
        }
    }
}

/* 0x422190 */
uint32_t Keyword_TARGET(void)
{
    AM_TRACE(0x422190);

    struct Rec500cc4 *record = (struct Rec500cc4 *)(uintptr_t)g_4fe5e4;
    uint32_t loc_4;
    uint32_t loc_0;
    uint32_t result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();

    if (result == 0) {
        return result;
    }

    result = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (result == 0) {
        return result;
    }

    if (g_4fe5f0 == 0) {
        record->field_0x012 = (uint16_t)loc_4;
        record->field_0x014 = (uint16_t)loc_0;
        return g_4fe5f0;
    }

    if (g_4fe5f0 == 1) {
        record->target_first = (uint16_t)loc_4;
        record->target_second = (uint16_t)loc_0;
        return (uint16_t)loc_0;
    }

    result = g_4fe5f0 - 4;
    if (result == 0) {
        record->field_0x00a = (uint16_t)loc_4;
        record->field_0x00c = (uint16_t)loc_0;
        return (uint16_t)loc_4;
    }

    return result;
}

/* 0x422210 */
uint32_t ObjUntyped::Keyword_T_0_to_T_15(void)
{
    int32_t self_ = (int32_t)this;
    struct Rec4fd414 *record = &a_4fd414[(uint32_t)self_];
    uint32_t var2 = 0;
    uint32_t var3 = 0;
    uint32_t loc_0 = (uint32_t)self_;

    AM_TRACE(0x422210);

    g_4fe5f0 = 5;
    g_4fe5e4 = (uint32_t)(uintptr_t)record;

    while ((int32_t)var2 <= 3) {
        var3 = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
        if (var3 != 0) {
            switch (var2) {
            case 0:
                record->field_0x000 = (uint16_t)loc_0;
                var3 = (var3 & 0xffff0000U) | record->field_0x000;
                break;
            case 1:
                record->field_0x002 = (uint16_t)loc_0;
                break;
            case 2:
                record->field_0x004 = (uint16_t)loc_0;
                break;
            case 3:
                record->field_0x006 = (uint16_t)loc_0;
                var3 = (var3 & 0xffff0000U) | record->field_0x006;
                break;
            }
        }
        ++var2;
    }
    return var3;
}

/* 0x422230 */
uint32_t ObjUntyped::Keyword_ROCK_to_SITEMS(void)
{
    int16_t arg_1 = (int16_t)this;
    uint32_t loc_4;
    uint32_t loc_0;
    uint32_t result;
    struct AiKeyEntry *entry;
    struct AiKeyEntry *table;
    uint32_t count;
    uint32_t i;

    AM_TRACE(0x422230);

    g_4fe5f0 = 6;
    g_4fe5e0 = (uint16_t)((int32_t)arg_1 - 801);
    g_4fe5e4 = (uint32_t)(uintptr_t)a_4feaf4;

    result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
    if (result == 0) {
        return result;
    }
    if (loc_4 != 0) {
        return ((struct ObjUntyped *)((int32_t)loc_4))->Table4ff2c4_FindOrAddAndReadRecord();
    }

    result = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (result == 0) {
        return result;
    }

    table = (struct AiKeyEntry *)a_4feaf4;
    entry = NULL;
    count = g_rockToSitemCount;
    if ((int32_t)count > 0) {
        for (i = 0; i < count; ++i) {
            if ((uint16_t)table[i].field_0x000 == g_4fe5e0 &&
                (uint16_t)table[i].field_0x004 == (uint16_t)loc_0 - 1U) {
                entry = &table[i];
                break;
            }
        }
    }

    if (entry == NULL) {
        if ((int32_t)count >= 100) {
            return (uint32_t)(uintptr_t)((uint8_t *)a_4feaf8 + count * 0x14);
        }

        entry = &table[count];
        g_rockToSitemCount = count + 1;
        entry->field_0x000 = g_4fe5e0;
        entry->field_0x004 = (uint16_t)((uint16_t)loc_0 - 1U);
    }

    entry->field_0x002 = 0;
    result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
    if (result != 0) {
        entry->field_0x006 = 1;
        result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
        if (result != 0) {
            entry->layer = (uint16_t)loc_4;
            result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
            if (result != 0) {
                entry->field_0x00a = (uint16_t)loc_4;
                result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
                if (result != 0) {
                    entry->height = (uint8_t)loc_4;
                    result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
                    if (result != 0) {
                        entry->cell_4e3554_increment = (uint8_t)loc_4;
                        result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
                        if (result != 0) {
                            entry->cell_value_4e3564 = (uint8_t)loc_4;
                            result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
                            if (result != 0) {
                                entry->field_0x00f = (uint8_t)loc_4;
                                result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
                                if (result != 0) {
                                    entry->damage_reduction = (uint8_t)loc_4;
                                    result = ((struct ObjUntyped *)(&loc_4))->Text_ReadIntField();
                                    if (result != 0) {
                                        entry->cell_update_steps = (uint16_t)loc_4;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}

/* 0x4222d0 */
uint32_t ObjUntyped::Table4ff2c4_FindOrAddAndReadRecord(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4222d0);

    int32_t local_var;

    uint32_t eax;
    eax = ((struct ObjUntyped *)(&local_var))->Text_ReadIntField();
    if (eax == 0) {
        goto	end;
    }

    int32_t idx;
    idx = local_var - 1;
    int32_t count;
    count = (int32_t)g_4fe708;
    uint16_t word_4fe5e0;
    word_4fe5e0 = g_4fe5e0;
    struct AiKeyEntry * entry;
    entry = NULL;

    if (count > 0) {
        struct AiKeyEntry * tbl;
        tbl = (struct AiKeyEntry *)a_4ff2c6;
        int32_t i;

        for (i = 0; i < count; i++) {
            if ((tbl[i].field_0x000 == word_4fe5e0) &&
                (tbl[i].field_0x002 == (int16_t)arg_1) &&
                (tbl[i].field_0x004 == (int16_t)idx)) {
                entry = &tbl[i];
                break;
            }
        }
    }

    if (entry == NULL) {
        if (count >= 0x400) {
            goto	end;
        }
        struct AiKeyEntry * tbl;
        tbl = (struct AiKeyEntry *)a_4ff2c4;
        entry = &tbl[(size_t)count];
        g_4fe708 = (uint32_t)count + 1;
        entry->field_0x000 = word_4fe5e0;
        entry->field_0x002 = (uint16_t)arg_1;
        entry->field_0x004 = (uint16_t)idx;
    }

    int32_t saved_param_slot;

    saved_param_slot = arg_1;
    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->field_0x006 = (uint16_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->layer = (uint16_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->field_0x00a = (uint16_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->height = (uint8_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->cell_4e3554_increment = (uint8_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->cell_value_4e3564 = (uint8_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->field_0x00f = (uint8_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->damage_reduction = (uint8_t)saved_param_slot;

    eax = ((struct ObjUntyped *)(&saved_param_slot))->Text_ReadIntField();
    if (eax == 0) goto	end;
    entry->cell_update_steps = (uint16_t)saved_param_slot;

end:
    return eax;
}

/* 0x4225d0 */
uint32_t ObjUntyped::Keyword_UNIT_POWER(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x4225d0);
    uint32_t esi = (uint32_t)a_50435a;
    uint32_t eax;
    do {
        eax = ((struct ObjUntyped *)(&arg_1))->Text_ReadIntField();
        if (eax != 0) {
            *(uint16_t *)esi = arg_1;
        }
        esi += 0x40;
    } while (esi <= (uint32_t)a_50451a);
    return eax;
}

/* 0x422600 */
void Keyword_UNIT(void)
{
    struct TokenHandlerEntry *rec;
    int32_t idx;

    AM_TRACE(0x422600);

    rec = (struct TokenHandlerEntry *)(uintptr_t)Table4b3208_FindEntryByToken();
    if (rec != NULL) {
        idx = (int32_t)rec->argument;
        if (idx >= 0xc8 && idx <= 0xcf) {
            struct AiTrooperData *table = (struct AiTrooperData *)a_501144;
            g_4fe5f0 = 0;
            g_4fe5e4 = (uint32_t)(uintptr_t)&table[idx];
        }
    }
}

/* 0x422640 */
uint32_t ObjUntyped::Script_ReadQuotedNameOrNoUnit_422640(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x422640);
    uint32_t next_ptr = g_4fe5e4 + 0x18U;
    char *destination = (char *)(uintptr_t)next_ptr;

    if (g_4fe5f0 != 0)
        destination = arg_1;
    g_4fe5e4 = next_ptr;

    int32_t result = (int32_t)Text_ReadQuotedString_422d80(destination, 0x1fU);
    if (result > 0)
        return (uint32_t)result;

    uint32_t length = 0;
    do {
        destination[length] = s_4b3e50[length];
        ++length;
    } while (s_4b3e50[length - 1U] != '\0');
    return length;
}

/* 0x4226a0 */
uint32_t Keyword_COMPOSITION(void)
{
    AM_TRACE(0x4226a0);
    uint32_t loc_84 = 0;
    struct ObjE4 *target;
    volatile uint8_t *composition;
    char token[0x78];
    uint32_t result;

    if (g_4fe5f0 != 0)
        target = (struct ObjE4 *)(uintptr_t)loc_84;
    else
        target = (struct ObjE4 *)(uintptr_t)g_4fe5e4;

    target->field_0x020 = 0;
    target->field_0x024 = 0;
    composition = (volatile uint8_t *)&target->field_0x020;

    result = (uint32_t)((struct ObjUntyped *)(&token))->Text_ReadNextToken();
    if (result == 1) {
        for (uint32_t i = 0; i < 8; ++i) {
            if (token[0] == 'S' || token[0] == 's')
                composition[i] = 0;
            else if (token[0] == 'R' || token[0] == 'r')
                composition[i] = 1;

            result = (uint32_t)((struct ObjUntyped *)(&token))->Text_ReadNextToken();
            if (result != 1)
                break;
        }
    }
    return result;
}

/* 0x422720 */
uint32_t ObjUntyped::Keyword_BASEDOOR(void)
{
    int32_t arg_1 = (int32_t)this;
    uint32_t loc_0 = (uint32_t)arg_1;
    uint32_t eax;
    struct ActionStep *record;
    int32_t esi;

    AM_TRACE(0x422720);
    eax = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (eax == 0) {
        return eax;
    }
    eax = loc_0;
    if ((int32_t)eax >= 0x20) {
        return eax;
    }

    record = (struct ActionStep *)((uint8_t *)a_4fe934 + eax * 6U);
    for (esi = 0; esi <= 3; ++esi) {
        eax = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
        if (eax == 0) {
            continue;
        }
        if (esi == 0) {
            record->frame = (int16_t)(uint16_t)loc_0;
            eax = (uint16_t)loc_0;
        } else if (esi == 1) {
            record->field_0x002 = (int16_t)(uint16_t)loc_0;
            eax = 0;
        } else if (esi == 2) {
            record->callback_sequence_id = (int16_t)(uint16_t)loc_0;
            eax = 0;
        } else {
            eax = 1;
        }
    }
    return eax;
}

/* 0x422790 */
uint32_t ObjUntyped::Keyword_CAMPAIGN(void)
{
    uint16_t arg_1 = (uint16_t)this;
    struct AiDefaultRecord *esi;
    uint32_t key = 0;
    uint32_t idx;
    int32_t ret;

    AM_TRACE(0x422790);
    (void)arg_1;

    esi = (struct AiDefaultRecord *)(uintptr_t)lib_malloc(0x1094);
    memset(esi, 0, 0x1094);

    if (((struct ObjUntyped *)(&key))->Text_ReadIntField() == 0) {
        lib_free(esi);
        return 0;
    }

    esi->record_id = (uint16_t)key;

    idx = g_campaignCount;
    g_4fe710 = (uint32_t)(uintptr_t)esi;
    g_4fe5f0 = 7;
    g_4fe4c0_table[idx] = esi;
    g_campaignCount = idx + 1;
    g_4fe5e4 = (uint32_t)(uintptr_t)esi;

    ret = ((struct ObjUntyped *)(esi->text_buffer))->Text_ReadNextToken();
    if (ret != 0) {
        ret = ((struct ObjUntyped *)(esi->image_name))->Text_ReadNextToken();
    }
    return (uint32_t)ret;
}

/* 0x422820 */
uint32_t ObjUntyped::Keyword_SCENARIO(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x422820);
    struct AiDefaultRecord *obj = (struct AiDefaultRecord *)(uintptr_t)g_4fe710;
    struct AiDefaultSubRecord *sub = &obj->sub_entries[obj->field_0x0d0];
    uint32_t loc_0 = arg_1;
    uint32_t ret = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (ret != 0) {
        sub->key = (uint16_t)loc_0;
        int32_t count = obj->field_0x0d0 + 1;
        obj->field_0x0d0 = count;
        g_4fe718 = (uint32_t)count;
        g_4fe5f0 = 8;
        g_4fe5e4 = (uint32_t)(uintptr_t)sub;
        ret = (uint32_t)count;
    }
    return ret;
}

/* 0x422880 */
uint32_t ObjUntyped::Text_ReadIntFieldAndStoreWord8_422880(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x422880);

    struct AiDefaultRecord *obj = (struct AiDefaultRecord *)g_4fe710;
    int32_t idx = obj->field_0x0d0;
    struct AiDefaultSubRecord *sub = &obj->sub_entries[idx - 1];
    int32_t tmp = sub->leaf_index_upper_bound;
    struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[tmp];

    uint32_t loc_0 = arg_1;
    uint32_t ret = ((struct ObjUntyped *)(&loc_0))->Text_ReadIntField();
    if (ret != 0) {
        leaf->key = (uint16_t)loc_0;
        sub->leaf_index_upper_bound++;
        ret = (uint32_t)((struct ObjUntyped *)(&leaf->mission_string[0x21]))->Text_ReadNextToken();
        g_4fe5f0 = 9;
        g_4fe5e4 = (uint32_t)leaf;
    } else {
        ret = 0;
    }
    return ret;
}

struct TextRecord422900 {
    uint8_t unknown_0x000[0x006];
    char field_0x006[0x21];
};

/* 0x422900 */
uint32_t Text_ReadQuotedField(void)
{
    AM_TRACE(0x422900);

    char *text = NULL;
    if (g_4fe5f0 == 7U) {
        struct AiDefaultLeafRecord *leaf =
            (struct AiDefaultLeafRecord *)(uintptr_t)g_4fe5e4;
        text = (char *)&leaf->sound_ids[0];
    } else if (g_4fe5f0 == 8U) {
        struct TextRecord422900 *record =
            (struct TextRecord422900 *)(uintptr_t)g_4fe5e4;
        text = record->field_0x006;
    } else if (g_4fe5f0 == 9U) {
        struct AiDefaultRecord *record = (struct AiDefaultRecord *)(uintptr_t)g_4fe5e4;
        text = (char *)&record->unknown_0x00c[0x18];
    }
    return Text_ReadQuotedString_422d80(text, 0x40U);
}

/* 0x422940 */
uint32_t Text_ReadIntFieldIntoCurrent(void)
{
    AM_TRACE(0x422940);
    uint32_t eax;
    eax = g_4fe5f0;
    int ecx;
    ecx = 0;
    eax -= 7;
    if (eax == 0) {
        ecx = g_4fe5e4;
    } else {
        eax--;
        if (eax == 0) {
            ecx = g_4fe5e4;
        } else {
            eax--;
            if (eax != 0) {
                goto	skip_call;
            }
            ecx = g_4fe5e4;
        }
    }
skip_call:
    return ((struct ObjUntyped *)((void *)ecx))->Text_ReadIntField();
}

/* 0x422960 */
uint32_t Keyword_MESSAGE(void)
{
    struct ObjE4 *object;
    char loc_40[0x44];
    int32_t result;
    int32_t slot;

    AM_TRACE(0x422960);
    result = (int32_t)g_4fe5f0;
    if (result != 9) {
        return (uint32_t)result;
    }

    object = (struct ObjE4 *)(uintptr_t)g_4fe5e4;
    object->field_0x00c = -1;
    object->packed_point = (uint32_t)-1;
    object->previous_point = -1;
    object->field_0x018_dword = -1;

    result = ((struct ObjUntyped *)(loc_40))->Text_ReadNextToken();
    if (result != 1) {
        return (uint32_t)result;
    }

    object->field_0x00c = ((struct ObjUntyped *)(loc_40))->NameTables_FindIdByName();
    result = ((struct ObjUntyped *)(loc_40))->Text_ReadNextToken();
    if (result == 0) {
        return 0;
    }

    object->packed_point = (uint32_t)((struct ObjUntyped *)(loc_40))->NameTables_FindIdByName();
    slot = 2;
    while (slot < 4) {
        result = ((struct ObjUntyped *)(loc_40))->Text_ReadNextToken();
        if (result == 0) {
            return 0;
        }
        if (slot == 2) {
            result = ((struct ObjUntyped *)(loc_40))->NameTables_FindIdByName();
            object->previous_point = result;
        } else {
            result = ((struct ObjUntyped *)(loc_40))->NameTables_FindIdByName();
            object->field_0x018_dword = result;
        }
        slot++;
    }

    return (uint32_t)result;
}

/* 0x4229e0 */
void Token_MapFile_CopyArg_4229e0(void)
{
    AM_TRACE(0x4229e0);

    if (g_4fe5f0 != 9U) {
        return;
    }

    struct ObjE4 *object = (struct ObjE4 *)(uintptr_t)g_4fe5e4;
    ((struct ObjUntyped *)(&object->unknown_0x03e[0x27]))->Text_ReadNextToken();
}

/* 0x422a00 */
void ObjE4_ReadToken_422a00(void)
{
    AM_TRACE(0x422a00);

    if (g_4fe5f0 == 9U) {
        struct AiDefaultLeafRecord *leaf = (struct AiDefaultLeafRecord *)(uintptr_t)g_4fe5e4;
        ((struct ObjUntyped *)(&leaf->mission_string[0x42]))->Text_ReadNextToken();
    }
}

/* 0x422a20 */
uint32_t Keyword_MUSIC(void)
{
    AM_TRACE(0x422a20);
    char token[0x34];
    uint32_t state = g_4fe5f0;
    int32_t count = 0;
    int32_t *first = NULL;
    int32_t *second = NULL;
    int32_t i;
    uint32_t ret = state - 9;

    if (state == 7) {
        struct AiDefaultRecord *rec = (struct AiDefaultRecord *)(uintptr_t)g_4fe5e4;
        count = 1;
        first = &rec->sound_id;
    } else if (state == 9) {
        struct AiDefaultLeafRecord *leaf = (struct AiDefaultLeafRecord *)(uintptr_t)g_4fe5e4;
        count = 2;
        first = &leaf->sound_table[0];
        second = &leaf->sound_table[1];
    }

    for (i = 0; i < count; i++) {
        int32_t *slot = (i == 0) ? first : second;
        ret = ((struct ObjUntyped *)(token))->Text_ReadNextToken();
        if (ret != 0) {
            ret = ((struct ObjUntyped *)(&token))->NameTables_FindIdByName();
            *slot = (int32_t)ret;
        }
    }
    return ret;
}

/* 0x422aa0 */
void Keyword_AVI(void)
{
    AM_TRACE(0x422aa0);

    if (g_4fe5f0 != 8) {
        return;
    }

    uint32_t edi = g_4fe5e4;
    uint32_t esi = 0;

    do {
        uint32_t ecx;
        if (esi == 0) {
            ecx = edi + 0x47;
        } else {
            ecx = esi + edi + (esi << 5) + 0x47;
        }
        ((struct ObjUntyped *)((char *)ecx))->Text_ReadNextToken();
        esi++;
    } while (esi < 4);
}

/* 0x422ae0 */
uint32_t ObjUntyped::Keyword_KEY(void)
{
    uint16_t arg_1 = (uint16_t)this;
    AM_TRACE(0x422ae0);
    uint32_t esi = g_4fe5e4;
    uint32_t val = arg_1;
    uint32_t eax = ((struct ObjUntyped *)(&val))->Text_ReadIntField();
    if (eax != 0) {
        ((struct AiTrooperData *)(uintptr_t)esi)->key = (uint16_t)val;
        eax = (eax & 0xffff0000u) | (uint16_t)val;
    }
    return eax;
}

struct CommandEntry422b10 {
    const char *name;
    uint32_t field_0x04;
    uint32_t field_0x08;
};

/* 0x422b10 */
uint32_t Table4b3208_FindEntryByToken(void)
{
    AM_TRACE(0x422b10);

    char token[132];
    const struct CommandEntry422b10 *entry = (const struct CommandEntry422b10 *)(a_4b3208);
    g_4fe5fc = ((struct ObjUntyped *)((char *)(uintptr_t)g_4fe5fc))->Text_SkipLeadingBlanksAndSemicolons();
    const char *cursor = (const char *)(uintptr_t)g_4fe5fc;
    if (*cursor == '\n' || *cursor == '\0' || ((struct ObjUntyped *)(token))->Text_ReadNextToken() != 1)
        return 0;

    if (token[0] == '#')
        return (uint32_t)(uintptr_t)entry;

    for (;; ++entry) {
        if (strcmp(entry->name, token) == 0)
            return (uint32_t)(uintptr_t)entry;
        if (strcmp(entry->name, a_4b3898) == 0)
            return 0;
    }
}

/* 0x422c50 */
int32_t ObjUntyped::Text_ReadNextToken(void)
{
    char * dst = (char *)this;
    AM_TRACE(0x422c50);
    g_4fe5fc = ((struct ObjUntyped *)((char *)g_4fe5fc))->Text_SkipLeadingBlanksAndSemicolons();
    char *tok = (char *)lib_strtok((void *)g_4fe5fc, (void *)s_4b3e58);
    if (tok == NULL) {
        dst[0] = 0;
        return 0;
    }
    strcpy(dst, tok);
    g_4fe5fc = g_4fe5fc + (uint32_t)strlen(tok) + 1;
    return 1;
}

/* 0x422cd0 */
uint32_t ObjUntyped::Text_ReadIntField(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x422cd0);
    g_4fe5fc = ((struct ObjUntyped *)((char *)g_4fe5fc))->Text_SkipLeadingBlanksAndSemicolons();
    *(uint32_t *)arg_1 = 0;
    char *token = (char *)lib_strtok((void *)g_4fe5fc, (void *)s_4b3e58);
    if (!token) {
        return 0;
    }
    uint8_t c = (uint8_t)*token;
    uint32_t idx = (uint32_t)(int8_t)c + 0xffffffd5;
    if (idx > 0xe) {
        return 0;
    }
    if ((c >= '0' && c <= '9') || c == '+' || c == '-') {
        int parsed = lib_sscanf(token, (const char *)a_4b3e60, arg_1);
        if (parsed != -1) {
            uint32_t len = 0;
            while (token[len] != '\0') {
                len++;
            }
            g_4fe5fc += len + 1;
            return 1;
        }
    }
    return 0;
}

/* 0x422d80 */
uint32_t AM_FASTCALL Text_ReadQuotedString_422d80(char *out_buf, uint32_t max_len)
{
    AM_TRACE(0x422d80);

    g_4fe5fc = ((struct ObjUntyped *)((char *)(uintptr_t)g_4fe5fc))->Text_SkipLeadingBlanksAndSemicolons();
    out_buf[0] = '\0';
    char *cursor = (char *)(uintptr_t)g_4fe5fc;
    if (*cursor != '"')
        return UINT32_MAX;

    ++cursor;
    g_4fe5fc = (uint32_t)(uintptr_t)cursor;
    char *token = (char *)(uintptr_t)lib_strtok(cursor, a_4b3e64);
    if (token == NULL)
        return UINT32_MAX;

    uint32_t length = 0;
    while (token[length] != '\0')
        ++length;

    uint32_t limit = max_len - 1;
    if ((int32_t)length > (int32_t)limit)
        length = limit;

    lib_crt_strncpy(out_buf, token, length);
    out_buf[(int32_t)length] = '\0';
    g_4fe5fc += length + 1;
    return length;
}

/* 0x422e00 */
uint32_t Ai_ReadNextLine(void)
{
    AM_TRACE(0x422e00);

    memset(a_4fe608, 0, 0xff);
    g_aiLineIndex += 1;

    if (g_4fe4d0 == 0) {
        if (lib_fgets((char *)a_4fe608, 0xff,
                      (void *)(uintptr_t)g_4fe5f8) == 0)
            return 0;

        g_4fe5fc = (uint32_t)(uintptr_t)a_4fe608;
        return 1;
    }

    uint8_t *dst = (uint8_t *)a_4fe608;
    uint8_t *src = (uint8_t *)(uintptr_t)g_aiResourceData;
    for (;;) {
        *dst++ = *src++;
    }
    return 0;
}

/* 0x422e70 */
uint32_t Text_ForceNewlineAtCursor(void)
{
    AM_TRACE(0x422e70);
    uint8_t *ptr = (uint8_t *)g_4fe5fc;
    uint8_t val = *ptr;
    if (val == 0) {
        return 0;
    }
    if (val == 0xa) {
        return 0;
    }
    *ptr = 0xa;
    return 0;
}

/* 0x422e90 */
uint32_t Rec4fe4c0_CallTable6a5bb8LookupPerEntryCount_422e90(void)
{
    AM_TRACE(0x422e90);
    int32_t count;
    count = g_campaignCount;
    struct AiDefaultRecord ** table_ptr;
    table_ptr = g_4fe4c0_table;
    int32_t i;
    i = 0;

    if (count <= 0) {
        return 0;
    }

    do {
        struct AiDefaultRecord * rec;
        rec = *table_ptr;
        int32_t sub_count;
        sub_count = rec->sub_entries[0].key;
        struct AiDefaultSubRecord * sub_ptr;
        sub_ptr = &rec->sub_entries[0];
        int32_t j;
        j = 0;

        if (sub_count <= 0) {
            goto	next_table;
        }

        do {
            int32_t leaf_count;
            leaf_count = sub_ptr->key;
            struct AiDefaultLeafRecord * leaf_ptr;
            leaf_ptr = &sub_ptr->leaf_entries[0];
            int32_t k;
            k = 0;

            if (leaf_count <= 0) {
                goto	next_sub;
            }

            do {
                ((struct ObjUntyped *)((int32_t)leaf_ptr))->Table6a5bb8_LookupValueByKey();
                k++;
                leaf_ptr = &sub_ptr->leaf_entries[k];
            } while (k < leaf_count);

        next_sub:
            j++;
            sub_ptr = &rec->sub_entries[j];
        } while (j < sub_count);

    next_table:
        i++;
        table_ptr++;
    } while (i < count);

    return 0;
}

/* 0x422f30 */
int32_t fn_422f30(void)
{
    AM_TRACE(0x422f30);

    int32_t eax = (int32_t)g_campaignCount;
    if (eax <= 0) {
        return eax;
    }

    struct AiDefaultRecord **edx = g_4fe4c0_table;
    int32_t esi = eax;
    do {
        struct AiDefaultRecord *record = *edx;
        eax = (int32_t)(uintptr_t)record;
        int32_t ecx = record->field_0x0d0;
        if (ecx > 0) {
            eax += 0x1a0;
            do {
                eax += 0x3f0;
                ecx--;
            } while (ecx != 0);
        }
        edx++;
        esi--;
    } while (esi != 0);

    return eax;
}

/* 0x422f70 */
uint32_t Nop_422f70(void)
{
    AM_TRACE(0x422f70);
    return 0;
}

/* 0x422f80 */
uint32_t ObjUntyped::Char_IsDigitOrSign(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x422f80);
    uint32_t eax;
    eax = 0;
    uint8_t cl;
    cl = (uint8_t)arg_1[0];

    if (cl < 0x30) {
        goto	check_plus;
    }
    if (cl > 0x39) {
        goto	check_plus;
    }
    goto	set_one;

check_plus:
    if (cl != 0x2b) {
        goto	check_minus;
    }
    goto	set_one;

check_minus:
    if (cl != 0x2d) {
        goto	done;
    }

set_one:
    eax = 1;

done:
    return eax;
}

/* 0x422fa0 */
uint32_t ObjUntyped::Text_IsSeparatorOrNul(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x422fa0);
    uint32_t cl = (uint8_t)*arg_1;
    uint32_t eax = 0;
    if (cl == 0x20) {
        eax = 1;
    } else if (cl == 0x9) {
        eax = 1;
    } else if (cl == 0x3b) {
        eax = 1;
    } else if (cl == 0xa) {
        eax = 1;
    } else if (cl != 0) {
    } else {
        eax = 1;
    }
    return eax;
}

/* 0x422fd0 */
uint32_t ObjUntyped::Text_SkipLeadingBlanksAndSemicolons(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x422fd0);
    char * esi;
    esi = arg_1;
    char * edi;
    edi = arg_1;
    int ecx;
    ecx = -1;
    int eax;
    eax = 0;

    while (1) {
        char al;
        al = *(char *)edi;
        if (al == 0) break;
        edi++;
        ecx--;
        if (ecx == 0) break;
    }
    ecx = ~ecx;

    int edx;
    edx = (int)esi;
    ecx--;
    while (1) {
        char al;
        al = *(char *)edx;
        if (al == 0x20) goto	skip_leading;
        if (al == 0x9) goto	skip_leading;
        if (al == 0x3b) {
            int eax_calc;
            eax_calc = ecx + (int)esi - 1;
            if (edx == eax_calc) goto	done;
            goto	skip_leading;
        }
        goto	done;

    skip_leading:
        edx++;
    }

done:
    return (uint32_t)edx;
}

/* 0x423000 */
uint32_t ObjUntyped::Text_FindNextSeparator(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x423000);

    char * esi;
    esi = arg_1;
    char * edi;
    edi = esi;
    int32_t ecx;
    ecx = -1;
    uint8_t al;
    char *edx;

    do {
        al = (uint8_t)edi[0];
        edi++;
        ecx--;
        if (al == 0)
            break;
    } while (ecx != 0);

    ecx = ~ecx - 1;
    al = (uint8_t)esi[0];
    edx = esi;

    if (al == 0x20 || al == 0x09 || al == 0x0a || al == 0 || al == 0x3b)
        goto	done;

    char * limit;
    limit = (char *)((intptr_t)esi + ecx - 1);
    if (edx == limit)
        goto	done;

    for (;;) {
        al = (uint8_t)edx[1];
        edx++;
        if (al == 0x20 || al == 0x09 || al == 0x0a || al == 0 || al == 0x3b)
            goto	done;
        if (edx == limit)
            goto	done;
    }

done:
    return (uint32_t)(uintptr_t)edx;
}
