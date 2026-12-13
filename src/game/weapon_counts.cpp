#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x4466b0 */
uint32_t AM_FASTCALL Vehicle_SetWeaponCount(int32_t vehicle, uint32_t weapon_count)
{
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)vehicle;
    struct Weapon *sub = obj->weapon;
    if (sub != NULL)
        sub->use_count = (int16_t)weapon_count;
    return (uint32_t)(uintptr_t)sub;
}

/* 0x4466c0 */
int32_t ObjUntyped::Vehicle_GetWeaponCount(void)
{
    int32_t vehicle = (int32_t)this;
    if (vehicle != 0) {
        int32_t *weapon = *(int32_t **)(vehicle + 0x20);
        if (weapon != 0) {
            return (int16_t)weapon[3];
        }
    }
    return 0;
}

/* 0x4466e0 */
int32_t Sarge::Sarge_GetCurrentWeaponMapObjectCount(void)
{
    struct Sarge * sarge = this;
    if (sarge != NULL) {
        struct Weapon *weapon = (struct Weapon *)sarge->current_weapon;
        if (weapon != NULL) {
            return (int32_t)weapon->map_object_count;
        }
    }
    return 0;
}

/* 0x446700 */
uint32_t AM_FASTCALL Sprite_SetCurrentImage(int32_t sprite, uint32_t image)
{
    struct Sprite *obj = (struct Sprite *)sprite;
    obj->current_image = (struct ObjectSpriteImage *)image;
    return 0;
}
