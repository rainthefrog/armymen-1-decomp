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

#include "hybrid/121_child_2.h"

typedef void (AM_FASTCALL *Callback462680)(struct Obj6a5944 **);

struct Rec4d355c {
    Callback462680 field_0x00;
    uint8_t unknown_0x04[8];
    Callback462680 field_0x0c;
    uint8_t unknown_0x10[4];
};

AM_FIELD_AT(struct Rec4d355c, field_0x0c, 0xc);
AM_STATIC_ASSERT(sizeof(struct Rec4d355c) == 0x14, "Rec4d355c stride");

/* 0x462680 */
uint32_t ObjUntyped::Obj6a5944_CallStateHandler(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x462680);
    struct Obj6a5944 *volatile *slot = &g_lobby;
    struct Obj6a5944 *ctx = *slot;
    Callback462680 callback;

    if (ctx != NULL) {
        int32_t previous = ctx->state_index;
        uint32_t address = (uint32_t)(uintptr_t)a_4d355c + (uint32_t)previous * 0x14u;
        callback = AM_AT(struct Rec4d355c, address).field_0x0c;
        if (callback != NULL) {
            callback(&g_lobby);
            ctx = *slot;
        }
        if (ctx != NULL) {
            ctx->previous_state_index = (uint32_t)previous;
            ctx = *slot;
        }
    }

    if (arg_1 != -1) {
        uint32_t address = (uint32_t)(uintptr_t)a_4d355c + (uint32_t)arg_1 * 0x14u;
        callback = AM_AT(struct Rec4d355c, address).field_0x00;
        if (callback != NULL) {
            callback(&g_lobby);
            ctx = *slot;
        }
    }

    if (ctx != NULL) {
        ctx->state_index = arg_1;
    }
    return (uint32_t)(uintptr_t)ctx;
}

/* 0x4626e0 */
uint32_t Obj6a5944_GetStateIndex(void)
{
    AM_TRACE(0x4626e0);
    uint32_t *ecx = (uint32_t *)g_lobby;
    uint32_t eax = 0;
    if (ecx != NULL) {
        eax = ecx[1];
    }
    return eax;
}

/* 0x4626f0 */
struct Obj6a5944 * AM_FASTCALL Obj6a5944_Create(uint32_t pos, uint32_t id)
{
    AM_TRACE(0x4626f0);
    struct Obj6a5944 *ptr;
    uint16_t val = (uint16_t)id;

    ptr = (struct Obj6a5944 *)lib_malloc(0x194);
    if (ptr) {
        memset(ptr, 0, 0x194);
        ptr->field_0x000 = val;
        Obj6a5944_SetPos_462880(ptr, (const struct tagPOINTS *)(uintptr_t)pos);
        ptr->needs_redraw = 1;
        g_lobby = ptr;
    }
    return g_lobby;
}

/* 0x462740 */
int32_t ObjUntyped::Obj462740_ReleaseEntriesAndFree(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x462740);
    int32_t *ebx = (int *)(arg_1);
    if (ebx == 0) {
        return 0;
    }
    int32_t *ptr = ebx + 0x1b;
    int32_t count = *ptr;
    if (count > 0) {
        int32_t *items = ebx + 0x1c;
        int32_t i = 0;
        do {
            int32_t ecx = *items;
            int32_t res = ((struct Obj45cc50 *)((void *)ecx))->Obj45cd10_ReleaseImageAndChildrenThenFree();
            if (res != 0) {
                return res;
            }
            *items = 0;
            i++;
            items++;
        } while (i < count);
    }
    lib_free((void *)ebx);
    return 0;
}

/* 0x462780 */
uint32_t AM_FASTCALL Flags16_OrMaskOrClear_462780(void *arg_1, uint16_t arg_2)
{
    AM_TRACE(0x462780);
    if (arg_1 != NULL) {
        if (arg_2 != 0) {
            *(uint16_t *)arg_1 |= arg_2;
            return 0;
        }
        *(uint16_t *)arg_1 = 0;
        return 0;
    }
    return 1;
}

/* 0x4627a0 */
uint16_t Obj6a5944::fn_4627a0(void)
{
    struct Obj6a5944 * obj = this;
    AM_TRACE(0x4627a0);
    if (obj == NULL)
        return 0;
    return obj->field_0x000;
}

/* 0x4627b0 */
uint32_t AM_FASTCALL Flags16_MatchesMask_4627b0(void *arg_1, uint16_t arg_2)
{
    AM_TRACE(0x4627b0);
    uint32_t eax = 0;
    uint16_t dx = arg_2;
    void *ecx = arg_1;

    if (ecx == NULL) {
        return eax;
    }

    if (dx == 0) {
        if (*(uint16_t *)ecx == 0) {
            eax = 1;
        }
    } else {
        if ((*(uint16_t *)ecx & dx) == dx) {
            eax = 1;
        }
    }

    return eax;
}

/* 0x4627f0 */
uint32_t AM_FASTCALL fn_4627f0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4627f0);
    if (arg_1 != 0) {
        struct NetConnection *obj = (struct NetConnection *)arg_1;
        obj->field_0x00c = arg_2;
        return 0;
    }
    return 1;
}

/* 0x462800 */
uint32_t Rec4273e0::fn_462800(void)
{
    struct Rec4273e0 * self = this;
    AM_TRACE(0x462800);
    if (self == 0) {
        return 0;
    }
    return self->field_0x00c;
}

/* 0x462810 */
uint32_t AM_FASTCALL Obj_SetImageNameIfNotNull_462810(struct Obj6a5944 *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x462810);
    if (arg_1 == NULL) {
        return 1;
    }
    return Obj_SetImageNameAndLoad_4628c0(arg_1, (char *)(arg_2 + 0x14));
}

/* 0x462830 */
uint32_t ObjUntyped::fn_462830(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x462830);
    if (arg_1 == 0) {
        return 0;
    }
    return ((struct Game *)arg_1)->rule_file_checksum;
}

/* 0x462840 */
uint32_t AM_FASTCALL Obj6a5944_CopyFields64To6aFromDesc_462840(struct Obj6a5944 *ctx, const struct Rec462e70 *desc)
{
    AM_TRACE(0x462840);
    if (ctx == NULL)
        return 1;
    ctx->left = (int16_t)desc->box[0];
    ctx->top = (int16_t)desc->box[1];
    ctx->width = desc->box[2];
    ctx->height = desc->box[3];
    return 0;
}

/* 0x462870 */
int32_t ObjUntyped::fn_462870(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x462870);
    if (arg_1 == 0) {
        return 0;
    }
    return arg_1 + 100;
}

/* 0x462880 */
uint32_t AM_FASTCALL Obj6a5944_SetPos_462880(struct Obj6a5944 *ctx, const struct tagPOINTS *pos)
{
    AM_TRACE(0x462880);
    if (ctx == NULL)
        return 1;
    if (pos == NULL)
        return 1;
    ctx->x = pos->x;
    ctx->y = pos->y;
    return 0;
}

/* 0x4628b0 */
int32_t ObjUntyped::fn_4628b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4628b0);
    if (arg_1 == 0) {
        return 0;
    }
    return arg_1 + 0x18;
}

/* 0x4628c0 */
uint32_t AM_FASTCALL Obj_SetImageNameAndLoad_4628c0(struct Obj6a5944 *ctx, char *name)
{
    AM_TRACE(0x4628c0);
    uint32_t found;

    if (ctx == NULL)
        return 1;

    if (name == NULL) {
        found = ((struct ObjUntyped *)((uint32_t)(uintptr_t)&ctx->left))->Image6a4df0_GetBoundsOrNull();
        ctx->image_ptr = found;
        if (found == 0)
            return 1;
    } else {
        char *buf = &ctx->image_name[0];

        if (buf != NULL && buf[0] != 0) {
            Image6a4df0_ReleaseAndClearLoaded();
            buf[0] = 0;
        }

        uint32_t len = 0;
        while (name[len] != 0)
            len++;
        int32_t clamped = (int32_t)len;
        if (clamped > 0x40)
            clamped = 0x40;

        if (clamped != 0) {
            uint32_t n = len + 1u;
            uint32_t i;
            for (i = 0; i < (n >> 2); i++) {
                char word[4];
                word[0] = name[4 * i + 0];
                word[1] = name[4 * i + 1];
                word[2] = name[4 * i + 2];
                word[3] = name[4 * i + 3];
                buf[4 * i + 0] = word[0];
                buf[4 * i + 1] = word[1];
                buf[4 * i + 2] = word[2];
                buf[4 * i + 3] = word[3];
            }
            for (i = n & ~3u; i < n; i++)
                buf[i] = name[i];
        }

        buf[clamped] = 0;

        found = Image6a4df0_LoadAndBlt_45c3f0(buf, 1);
        ctx->image_ptr = found;
        if (found != 0) {
            if (Image_GetBounds((const struct Image *)((int32_t)found), (struct Box16 *)(&ctx->left)) != 0)
                return 1;
        }
    }

    ctx->needs_redraw = 1;
    return 0;
}

/* 0x462990 */
uint32_t Obj6a5944_BltAndRedrawChildren(void)
{
    AM_TRACE(0x462990);

    struct Obj6a5944 * ctx;
    ctx = g_lobby;
    if (ctx == NULL) {
        return 0;
    }

    uint32_t loc_0;
    loc_0 = 0;

    ((struct Obj6a5944 *)(ctx))->Obj6a5944_BltImageOrFillRect_462d90();

    uint32_t state;
    state = Obj6a5944_GetStateIndex();
    if (state == 5) {
        uint32_t result;
        result = ((struct ObjUntyped *)((int32_t)ctx))->ClearAndTestField9cPair_467e40();
        if (result != 0) {
            loc_0 = 1;
        }
    } else {
        state = Obj6a5944_GetStateIndex();
        if (state == 6) {
            uint32_t result;
            result = ((struct ObjUntyped *)((int32_t)ctx))->ClearAndTestField9cPair_467e40();
            if (result != 0) {
                loc_0 = 1;
            }
        }
    }

    int32_t count;
    count = ctx->count;
    int32_t i;
    i = 0;
    struct Obj45cc50 ** ptr;
    ptr = ctx->children;
    while (i < count) {
        if (*ptr != NULL) {
            ((struct Obj45cc50 *)(*ptr))->Obj6a5944Entry_RedrawDirtyWithChildren();
        }
        i++;
        ptr++;
    }

    state = Obj6a5944_GetStateIndex();
    if (state == 5) {
        goto	L_check_local0;
    }
    state = Obj6a5944_GetStateIndex();
    if (state == 6) {
        goto	L_check_local0;
    }
    goto	L_post_state;

L_check_local0:
    if (loc_0 != 0) {
        ((struct ObjUntyped *)((uint32_t)ctx))->Obj_DrawTextLinesThenTextBoxes();
    }

L_post_state:
    if (ctx->modal_dialog_active == 0) {
        Init4fe448_RunOnce();
    }

    ctx->needs_redraw = 0;

    if (g_505d04 != 0) {
        struct Game * g;
        g = g_game;
        int32_t second_arg;
        second_arg = (g->net_role == 0) ? 1 : 0;
        SelectTextKey_420ef0(g->field_0x020, second_arg);
    }

    g_505d04 = 0;
    return 0;
}

/* 0x4629a0 */
uint32_t Obj6a5944::Obj6a5944_Redraw_4629a0(void)
{
    struct Obj6a5944 * self = this;
    AM_TRACE(0x4629a0);

    if (!self) {
        return 0;
    }

    ((struct Obj6a5944 *)(self))->Obj6a5944_BltImageOrFillRect_462d90();

    int redraw_text = 0;
    if (Obj6a5944_GetStateIndex() == 5 || Obj6a5944_GetStateIndex() == 6) {
        redraw_text = ((struct ObjUntyped *)((int32_t)(intptr_t)self))->ClearAndTestField9cPair_467e40() != 0;
    }

    for (int32_t i = 0; i < self->count; ++i) {
        struct Obj45cc50 *entry = self->children[i];
        if (entry) {
            ((struct Obj45cc50 *)(entry))->Obj6a5944Entry_RedrawDirtyWithChildren();
        }
    }

    if ((Obj6a5944_GetStateIndex() == 5 || Obj6a5944_GetStateIndex() == 6) &&
        redraw_text) {
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Obj_DrawTextLinesThenTextBoxes();
    }

    if (self->modal_dialog_active == 0) {
        Init4fe448_RunOnce();
    }

    self->needs_redraw = 0;

    if (g_505d04 != 0) {
        struct Game *game = g_game;
        SelectTextKey_420ef0(game->field_0x020, game->net_role == 0);
    }

    g_505d04 = 0;
    return 0;
}

/* 0x462a70 */
uint32_t Obj6a5944::Obj_CallOn45d100ForEachChild_462a70(void)
{
    struct Obj6a5944 * obj = this;
    uint32_t result = 0;
    int32_t i = 0;

    AM_TRACE(0x462a70);
    if (obj == 0)
        return 0;

    if (Obj6a5944_GetStateIndex() == 5) {
        g_6a5b70 = ((struct NetConnection *)(g_obj_4b4188))->AllValidSlotsHaveFlag2bc_4277d0();
    }

    while (i < obj->count) {
        struct Obj45cc50 *child = obj->children[i];
        if (child != 0)
            result = ((struct Obj45cc50 *)((int32_t)(intptr_t)child))->Obj45d100_CallEachChildUntilNonzero();
        i++;
        if (result != 0)
            break;
    }

    return 0;
}

/* 0x462ac0 */
int32_t Obj6a5944_ForEachChildUntilNonzero(void)
{
    AM_TRACE(0x462ac0);
    int32_t *ecx = (int32_t *)g_lobby;
    if (ecx != 0) {
        int32_t ebx = ecx[0x6c / 4];
        int32_t edi = 0;
        int32_t *esi = ecx + 0x70 / 4;
        do {
            if (edi >= ebx) {
                break;
            }
            int32_t eax = ((struct ObjUntyped *)(*esi))->Obj_ForEachChildUntilNonzero_45d280();
            edi++;
            esi++;
            if (eax == 0) {
                continue;
            }
            return eax;
        } while (1);
    }
    return 0;
}

/* 0x462af0 */
int32_t Obj6a5050::Obj6a5050_ValidateEnteredName(void)
{
    struct Obj6a5050 * next = this;
    AM_TRACE(0x462af0);
    int32_t result = 0;
    uint32_t mode = Obj6a5944_GetStateIndex();
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(uintptr_t)G6a5050_Get_460270();

    if (obj == NULL || mode - 3u > 0x11u)
        return 0;

    switch (mode) {
    case 3:
        if (Obj6a5944_ForEachChildUntilNonzero() != 0) {
            char *text = obj->field_0x044;
            size_t len = 0;
            while (text[len] != '\0')
                len++;
            unsigned char *last = len != 0
                ? (unsigned char *)&text[len - 1]
                : (unsigned char *)&obj->y + 1;
            if (*last == '_') {
                *last = '\0';
                if (len != 0)
                    len--;
            }
            if (len == 0) {
                size_t count = 0;
                while (s_4bd368[count] != '\0')
                    count++;
                for (size_t j = 0; j <= count; j++)
                    text[j] = s_4bd368[j];
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_RestoreDefaultName();
                if (g_6a5050 != NULL)
                    g_6a5050->field_0x004 = 1;
                g_6a5050 = NULL;
                return 1;
            }
            if (crt_strncmp(text, s_4bd368, g_6a5038) == 0) {
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_RestoreDefaultName();
                if (g_6a5050 != NULL)
                    Obj6a5050_SetState(g_6a5050, 1);
                g_6a5050 = NULL;
                return 1;
            }
            if (((struct ObjUntyped *)((uint32_t)(uintptr_t)text))->Table6a63e8_ContainsStringIgnoreCase() != 0) {
                size_t count = 0;
                while (s_4cff80[count] != '\0')
                    count++;
                for (size_t j = 0; j <= count; j++)
                    text[j] = s_4cff80[j];
                obj->needs_redraw = 1;
            } else {
                result = 1;
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_RestoreDefaultName();
            }
        } else if (next != NULL) {
            result = 1;
        }
        if (next != NULL &&
            (next->handler_event2 == a_code_464280 || next->handler_event2 == a_code_463aa0 ||
             next->handler_event2 == a_code_4634b0))
            result = 0;
        if (result == 0 && next != NULL)
            return 0;
        {
            int32_t row = obj->field_0x038;
            ((struct ObjUntyped *)((uint32_t)row))->g_6a6488_Set_46a7d0();
            size_t count = 0;
            while (obj->field_0x044[count] != '\0')
                count++;
            for (size_t j = 0; j <= count; j++)
                g_playerName[j] = obj->field_0x044[j];
            char *name_row = g_playerNames[row];
            count = 0;
            while (g_playerName[count] != '\0')
                count++;
            for (size_t j = 0; j <= count; j++)
                name_row[j] = g_playerName[j];
            UpdatePlayerStats(row, 1, 1);
            if (obj->handler_event3 != 0)
                (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)((uintptr_t)obj->handler_event3), (void (ObjUntyped::**)(void))0))();
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_RestoreDefaultName();
            obj->field_0x334 = obj;
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_StoreNameRowAndUpdateStats();
            Obj6a5944_SetFlagsOnAllGroupsAndItems();
        }
        break;
    case 5:
    case 6:
        if (Obj6a5944_ForEachChildUntilNonzero() != 0) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_EndTextEntry();
            Obj6a5944_SetFlagsOnAllGroupsAndItems();
            result = 1;
        }
        break;
    case 19:
    case 20:
        if (Obj6a5944_ForEachChildUntilNonzero() != 0) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_Clear_4608f0();
            Obj6a5944_SetFlagsOnAllGroupsAndItems();
            result = 1;
        }
        break;
    }
    return result;
}

/* 0x462d90 */
int16_t * Obj6a5944::Obj6a5944_BltImageOrFillRect_462d90(void)
{
    struct Obj6a5944 * self = this;
    AM_TRACE(0x462d90);

    if (self == NULL) {
        return NULL;
    }

    uint16_t flags = self->field_0x000;
    int16_t *rect_fields = &self->left;

    if ((flags & 1) == 1) {
        if (self->needs_redraw != 0) {
            RECT rect;
            rect.left = (int32_t)self->left;
            rect.top = (int32_t)self->top;
            rect.right = (int32_t)(int16_t)self->width + rect.left;
            rect.bottom = (int32_t)(int16_t)self->height + rect.top;
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)&rect))->Gfx_BltSavedRectIfOverlapping();
            Obj413050_BltToPrimary((struct Image *)(uintptr_t)self->image_ptr, rect.left, rect.top);
        }
        return rect_fields;
    }

    if (self->needs_redraw != 0 && (flags & 4) != 4 && self->fill_colour_index != 0) {
        RECT rect;
        rect.left = (int32_t)self->left;
        rect.top = (int32_t)self->top;
        rect.right = (int32_t)(int16_t)self->width + rect.left;
        rect.bottom = (int32_t)(int16_t)self->height + rect.top;
        uint32_t color_idx = self->fill_colour_index;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)&rect))->Gfx_BltSavedRectIfOverlapping();
        uint32_t color = ((const uint32_t *)a_4cf8e0)[color_idx];
        DDraw_BltColorFill(&rect, color);
    }

    return rect_fields;
}

/* 0x462e60 */
uint32_t Obj6a5944::fn_462e60(void)
{
    struct Obj6a5944 * context = this;
    AM_TRACE(0x462e60);
    if (context == NULL)
        return 0;
    return context->needs_redraw;
}

/* 0x462e70 */
void AM_FASTCALL Obj6a5944_CreateChildrenFromDescriptor(struct Obj6a5944 *context, const struct Rec462e70 *desc)
{
    AM_TRACE(0x462e70);
    uint16_t flags = context->field_0x000;
    if (flags & 1)
        Obj_SetImageNameIfNotNull_462810(context, (uintptr_t)desc);
    else if (flags & 2)
        Obj6a5944_CopyFields64To6aFromDesc_462840((struct Obj6a5944 *)((intptr_t)context), (const struct Rec462e70 *)((intptr_t)desc));

    for (int32_t i = 0; i < desc->count; ++i) {
        uint16_t coords[4] = {
            context->x + context->left,
            context->y + context->top,
            context->width,
            context->height,
        };
        const struct Rec45d8f0 *entry = desc->children[i];
        struct Obj45cc50 *group = Obj45cc50_Create_45cc50((uintptr_t)entry->child_descriptor,
                                            entry->field_0x000, coords);
        Obj45cc50_AddChildren_45d8f0(group, (struct Rec45d000 *)((intptr_t)entry));
        Obj6a5944_AddChild_462f30(context, (intptr_t)group);
    }
    context->needs_redraw = 1;
}

/* 0x462f30 */
uint32_t AM_FASTCALL Obj6a5944_AddChild_462f30(struct Obj6a5944 *arg_1, int32_t arg_2)
{
    AM_TRACE(0x462f30);
    if (!arg_1) {
        return 1;
    }
    if (!arg_2) {
        return 1;
    }
    arg_1->children[arg_1->count] = (struct Obj45cc50 *)arg_2;
    arg_1->count = arg_1->count + 1;
    arg_1->needs_redraw = 1;
    ((struct Obj45cc50 *)arg_2)->needs_redraw = 1;
    return 0;
}
