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

/* 0x4395b0 */
int32_t ObjUntyped::ActionState_Create(void)
{
    int32_t object_id = (int32_t)this;

    int32_t input_object_id = object_id;

    struct ActionState *esi = (struct ActionState *)lib_malloc(0x24);

    int32_t clear_word_count = 9;
    int32_t clear_cursor = (int32_t)esi;
    int32_t eax = 0;
    while (clear_word_count > 0) {
        *(int32_t *)clear_cursor = eax;
        clear_cursor += 4;
        clear_word_count--;
    }

    eax = input_object_id;
    eax >>= 0x10;
    eax &= 0x3f;
    eax--;
    esi->sprite_row = eax;

    esi->requested_action = 0x12;
    esi->action = 0x12;

    esi->direction = 0;
    esi->last_direction = 0;

    esi->sequence_id = 0x16;

    int32_t sprite_address = (int32_t)lib_malloc(0xe4);
    esi->sprite = (struct Sprite *)(sprite_address);

    Sprite_CreateObject(0xff, 0xff, (struct Sprite *)sprite_address, 1);

    int32_t initial_direction = esi->direction;
    int32_t sprite_row_index = esi->sprite_row;
    int16_t initial_sequence_id = esi->sequence_id;
    int32_t sequence_table = (int32_t)g_trooperAnimationTables[sprite_row_index];
    Sprite_InitSequenceAndPosition((struct Sprite *)(int32_t)esi->sprite, 0, 0,
              (int16_t *)sequence_table, initial_sequence_id, initial_direction, 1);

    int32_t linked_unit = ((struct ObjUntyped *)(input_object_id))->Object_ResolveUnitId();

    Sprite_SetLookupId((void *)(int32_t)esi->sprite, linked_unit);

    int32_t army_index = input_object_id;
    army_index >>= OBJID_ARMY_SHIFT;
    army_index &= OBJID_ARMY_MASK;
    army_index--;
    int32_t render_attribute = ((struct ObjUntyped *)(army_index))->Army_GetSlotRemap();

    int32_t sprite_pointer = (int)(esi->sprite);
    ((struct Sprite *)(int32_t)sprite_pointer)->draw_or_sound_word = render_attribute;

    return (int32_t)esi;
}

/* 0x439660 */
uint32_t AM_FASTCALL ActionState_SetSpriteRow(struct ActionState *action_state, int32_t row)
{
    action_state->sprite_row = row;
    return Sprite_SetAnimationTable((int32_t)action_state->sprite, (uint32_t)g_trooperAnimationTables[row]);
}

/* 0x439680 */
void ActionState::Free(void)
{
    struct ActionState * action_state = this;
    if (action_state == NULL)
        return;
    if (action_state->sprite != NULL) {
        ((struct ObjUntyped *)((uint32_t)action_state->sprite))->Sprite_ReleaseChainHead();
        lib_free(action_state->sprite);
        action_state->sprite = NULL;
    }
    lib_free(action_state);
}

/* 0x4396c0 */
uint32_t ActionState::SetSpritePosition(uint32_t packed_point)
{
    struct ActionState * action_state = this;
    return Sprite_SetPositionAndAngle((struct Sprite *)((int32_t)action_state->sprite), packed_point, (uint16_t)(packed_point >> 16), 0xffffffffu);
}
