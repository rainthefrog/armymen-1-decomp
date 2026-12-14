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

/* 0x427ab0 */
uint32_t AM_FASTCALL ObjectId_Pack(int32_t army_index, int32_t kind_index, int32_t type_index, int32_t object_index)
{

    uint32_t packed_id;

    packed_id = ((uint32_t)object_index + 1) & 0xffff;
    packed_id |= (((uint32_t)army_index + 1) << OBJID_ARMY_SHIFT) & OBJID_ARMY_BITS;
    packed_id |= (((uint32_t)kind_index + 1) << OBJID_TYPE_SHIFT) & OBJID_TYPE_BITS;
    packed_id |= (((uint32_t)type_index + 1) << OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_BITS;

    return packed_id;
}

/* 0x427af0 */
uint32_t AM_FASTCALL ObjectId_Unpack(uint32_t object_id, uint32_t *army_index_out, uint32_t *kind_index_out, uint32_t *type_index_out, uint32_t *object_index_out)
{
    *army_index_out = OBJID_ARMY_PLUS1((int32_t)object_id) - 1;
    *kind_index_out = OBJID_TYPE((int32_t)object_id) - 1;
    *type_index_out = OBJID_SUBTYPE((int32_t)object_id) - 1;
    *object_index_out = (object_id & 0xffff) - 1;
    return (uint32_t)type_index_out;
}

/* 0x427b30 */
int32_t ObjUntyped::ObjectId_GetTypeIndex(void)
{
    int32_t object_id = (int32_t)this;
    return (object_id >> OBJID_TYPE_SHIFT & OBJID_TYPE_MASK_U) - 1;
}

/* 0x427b40 */
uint32_t ObjUntyped::Object_GetCellNodeLinkedRecord(void)
{
    int32_t object_address = (int32_t)this;
    return ((struct ObjUntyped *)(*(int32_t **)(object_address + 0x2c)))->Obj_GetField0cOfPtr10_OrZero();
}

/* 0x427b50 */
uint32_t ObjUntyped::Object_GetWeaponRange(void)
{
    void * object = (void *)this;
    int32_t object_id = *(int32_t *)object;
    int32_t v1 = object_id >> OBJID_TYPE_SHIFT;
    int32_t object_type = v1 & OBJID_TYPE_MASK;
    if (object_type == OBJ_TYPE_UNIT) {
        return ((struct ArmyItem *)((struct ArmyItem *)object))->GetMaxWeaponRange();
    }
    struct Game *g = (struct Game *)object;
    int32_t weapon_address = g->state_context;
    if (weapon_address == 0) {
        return 0;
    }
    int32_t weapon_type = *(int32_t *)weapon_address;
    return ((struct ObjUntyped *)(weapon_type))->Weapon_GetMaxRange();
}

/* 0x427b80 */
void * ObjUntyped::ObjectId_Find(void)
{
    int32_t object_id = (int32_t)this;
    int army_index = (int)OBJID_ARMY_PLUS1(object_id) - 1;
    if (army_index != -1 && g_armies[army_index].active == 0)
        return 0;
    switch (OBJID_TYPE(object_id)) {
    case OBJ_TYPE_UNIT: return (void *)((struct ObjUntyped *)(object_id))->Army_FindItemById();
    case OBJ_TYPE_VEHICLE: return ((struct ObjUntyped *)(object_id))->Army_GetItemById();
    case OBJ_TYPE_TROOPER: return (void *)((struct ObjUntyped *)(object_id))->ArmyItem_FindTrooperById();
    case OBJ_TYPE_SARGE: return ((struct ObjUntyped *)(object_id))->Army_GetSargeByObjectId();
    case OBJ_TYPE_7: case OBJ_TYPE_8: case OBJ_TYPE_9: return (void *)((struct ObjUntyped *)(object_id))->Map_FindObjectById();
    case OBJ_TYPE_10: return (void *)((struct ObjUntyped *)(object_id))->MaskedObjects_FindById();
    default: return NULL;
    }
}

/* 0x427c20 */
int32_t AM_FASTCALL ObjectId_GetPositionAddress(uint32_t object_id, int32_t position_selector)
{
    int32_t position_address;
    int32_t edi;
    edi = position_selector;
    void *object;

    position_address = 0;
    object = ((struct ObjUntyped *)(object_id))->ObjectId_Find();
    if (object == 0) {
        goto	use_missing_object_offset;
    }
    if (edi == 0) {
        goto	use_missing_object_offset;
    }
    position_address = (int32_t)object + 0x10;
    goto	done;
use_missing_object_offset:
    position_address = (int32_t)object + 4;
done:
    return position_address;
}

/* 0x427c40 */
int32_t AM_FASTCALL ObjectId_GetLinkedPositionAddress(uint32_t object_id, int32_t position_selector)
{

    struct Sarge *obj = (struct Sarge *)((struct ObjUntyped *)((int32_t)object_id))->ObjectId_Find();
    if (obj == NULL) {
        return 0;
    }

    uint32_t linked_object_address = ((struct ObjUntyped *)((int32_t)(uintptr_t)obj->cell_node))->Obj_GetField0cOfPtr10_OrZero();
    if (linked_object_address == 0) {
        return 0;
    }

    return (int32_t)(linked_object_address + (position_selector != 0 ? 0x10u : 0x4u));
}

/* 0x427c70 */
int32_t AM_FASTCALL ObjectId_ComparePositionDistances(uint32_t first_object_id, uint32_t second_object_id, int32_t position_selector)
{

    int32_t first_position = ObjectId_GetPositionAddress(first_object_id, 0);
    int32_t second_position = ObjectId_GetPositionAddress(second_object_id, 0);
    int32_t first_comparison_position = first_position;
    int32_t second_comparison_position;
    int32_t initial_distance;

    if (position_selector == 0)
        first_comparison_position = ObjectId_GetPositionAddress(first_object_id, 1);
    second_comparison_position = ObjectId_GetPositionAddress(second_object_id, 1);

    initial_distance = Math_ApproximatePointDistance((void *)first_position, (void *)second_position);
    return initial_distance - Math_ApproximatePointDistance((void *)first_comparison_position, (void *)second_comparison_position);
}

/* 0x427ce0 */
uint32_t ObjectId_ReturnZero(void)
{
    return 0;
}

/* 0x427cf0 */
int32_t ObjUntyped::ObjectId_CountArmyItemsAndVehicles(void)
{
    uint32_t object_id = (uint32_t)this;
    int32_t army_index = (int32_t)object_id;
    army_index >>= OBJID_ARMY_SHIFT;
    army_index &= OBJID_ARMY_MASK;
    army_index--;
    struct Army *army = Army_Get(army_index);
    int32_t roster_count = (int32_t)(uint8_t)army->vehicle_count + army->item_count;
    return roster_count;
}

/* 0x427d10 */
int32_t ObjUntyped::ObjectId_GetFirstVehicleNumber(void)
{
    uint32_t object_id = (uint32_t)this;
    int32_t army_index = (int32_t)object_id;
    army_index >>= OBJID_ARMY_SHIFT;
    army_index &= OBJID_ARMY_MASK;
    army_index--;
    struct Army *army = Army_Get(army_index);
    return army->item_count + 1;
}

/* 0x427d20 */
int32_t Sprite::GetSignedSpriteWord(void)
{
    struct Sprite * sprite = this;
    return sprite->signed_sprite_word;
}

/* 0x427d30 */
int32_t ObjUntyped::Vehicle_GetRequestedSpeed(void)
{
    int32_t vehicle_address = (int32_t)this;
    return (int16_t)(*(struct GameWnd *)vehicle_address).requested_speed;
}
