#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x42cab0 */
uint32_t AM_FASTCALL Sprite_IsPositionOutOfBounds(struct Sprite *obj, int32_t x, int32_t y)
{
    struct ObjectSpriteImage *img;

    if (obj == NULL) {
        return 0;
    }
    img = obj->current_image;
    if (img == NULL) {
        return 0;
    }

    for (;;) {
        int32_t origin_x = (int16_t)img->pivot_x;
        int32_t dx = x - origin_x;
        if (dx < 0x10) {
            return 0;
        }
        int32_t width = img->width;
        if (dx + width > (int32_t)(int16_t)g_mapRightBound - 0x10) {
            return 0;
        }

        int32_t origin_y = (int16_t)img->pivot_y;
        int32_t dy = y - origin_y;
        if (dy < 0x10) {
            return 0;
        }
        if (dy + width > (int32_t)(int16_t)g_mapBottomBound - 0x10) {
            return 0;
        }

        if ((obj->flags & 0x80000000u) != 0) {
            return 1;
        }
        struct Sprite *next = obj->next;
        if (next == NULL) {
            return 1;
        }

        const struct AnimationFrame *frame = &obj->frames[(int16_t)obj->frame_index];
        x += (int16_t)frame->x_offset;
        y += (int16_t)frame->y_offset;

        obj = next;
        img = obj->current_image;
        if (img == NULL) {
            return 0;
        }
    }
}

/* 0x42cb80 */
uint32_t ObjUntyped::Flag_GetBitIndex(void)
{
    int32_t flag = (int32_t)this;
    if (flag > 8) {
        if (flag > 0x20) {
            if (flag > 0x80) {
                if (flag == 0x100) {
                    return 8;
                }
                if (flag == 0x200) {
                    return 9;
                }
                return 0;
            } else {
                if (flag == 0x80) {
                    return 7;
                }
                if (flag == 0x40) {
                    return 6;
                }
                return 0;
            }
        } else {
            if (flag == 0x20) {
                return 5;
            }
            if (flag == 0x10) {
                return 4;
            }
            return 0;
        }
    } else {
        if (flag == 8) {
            return 3;
        }
        if (flag == 2) {
            return 1;
        }
        if (flag == 4) {
            return 2;
        }
        return 0;
    }
}

/* 0x42cc00 */
int32_t AM_FASTCALL Sprite_CompareDrawOrder(struct Sprite *a1, struct Sprite *a2)
{

    if (a1 == NULL || a2 == NULL) {
        return 0;
    }

    if (g_useSpriteSortPriority != 0) {
        int16_t si = a1->draw_order;
        int16_t ax = a2->draw_order;

        if (si > 0 && ax > 0) {
            int32_t result = ((si <= ax) - 1) & 2;
            result = result - 1;
            return result;
        }
    }

    int16_t ax = a1->y;
    int16_t dx = a2->y;

    if (ax > dx) {
        return 1;
    }

    if (ax < dx) {
        return -1;
    }

    int16_t a1_x = a1->x;
    int32_t result = ((a1_x <= ax) - 1) & 2;
    result = result - 1;
    return result;
}

/* 0x42cc70 */
uint32_t AM_FASTCALL Sprite_InsertSortedLink(int32_t node, void *list_head_ptr)
{

    struct Sprite **head_ptr = (struct Sprite **)list_head_ptr;
    struct Sprite *head = *head_ptr;
    struct Sprite *n = (struct Sprite *)node;
    struct Sprite *cur;
    int32_t cmp;

    if (head == NULL) {
        *head_ptr = n;
        n->current_image = NULL;
        n->draw_or_sound_word = 0;
        return 0;
    }

    cmp = Sprite_CompareDrawOrder((struct Sprite *)(n->flags), (struct Sprite *)(head->flags));
    if (cmp > 0) {
        cur = head;
        while (1) {
            if (cur->draw_or_sound_word == 0) {
                cur->draw_or_sound_word = (int32_t)n;
                n->current_image = (struct ObjectSpriteImage *)((int32_t)cur);
                n->draw_or_sound_word = 0;
                return 0;
            }
            cmp = Sprite_CompareDrawOrder((struct Sprite *)(n->flags), (struct Sprite *)(((struct Sprite *)cur->draw_or_sound_word)->flags));
            if (cmp <= 0) {
                break;
            }
            cur = (struct Sprite *)cur->draw_or_sound_word;
        }
        n->draw_or_sound_word = cur->draw_or_sound_word;
        n->current_image = (struct ObjectSpriteImage *)((int32_t)cur);
        cur->draw_or_sound_word = (int32_t)n;
        ((struct Sprite *)n->draw_or_sound_word)->current_image = (struct ObjectSpriteImage *)((int32_t)n);
        return 0;
    } else {
        n->current_image = NULL;
        n->draw_or_sound_word = (int32_t)head;
        head->current_image = (struct ObjectSpriteImage *)((int32_t)n);
        *head_ptr = n;
        return 0;
    }
}

/* 0x42ccf0 */
uint32_t ObjUntyped::Sprite_LinkCoveredCells(void)
{
    int32_t node = (int32_t)this;

    struct Sprite *obj = (struct Sprite *)(intptr_t)node;
    struct CellGrid *grid;
    int32_t x0, y0, x1, y1;
    int32_t cell, row_step, x, y;
    int32_t used = 0;
    int32_t i;
    uint32_t result;

    switch (obj->grid_type) {
    case 0:
        grid = &g_spriteGrids[0];
        break;
    case 1:
        grid = &g_spriteGrids[1];
        break;
    case 2:
        grid = &g_spriteGrids[2];
        break;
    case 3:
        grid = &g_spriteGrids[3];
        break;
    default:
        grid = NULL;
        break;
    }

    y0 = obj->rect_top >> grid->shift;
    x0 = obj->rect_left >> grid->shift;
    x1 = obj->rect_right >> grid->shift;
    y1 = obj->rect_bottom >> grid->shift;
    cell = (y0 << grid->row_shift) + x0;
    row_step = grid->row_width - x1 + x0 - 1;

    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            obj->cell_nodes[used].cell_index = cell;
            Sprite_InsertSortedLink((int32_t)(intptr_t)&obj->cell_nodes[used], &grid->cell_heads[cell]);
            used++;
            cell++;
        }
        cell += row_step;
    }

    result = (uint32_t)(int32_t)obj->grid_link_count;
    if (used < obj->grid_link_count) {
        for (i = used; i < obj->grid_link_count; i++) {
            obj->cell_nodes[i].cell_index = -1;
            obj->cell_nodes[i].next = NULL;
            obj->cell_nodes[i].previous = NULL;
        }
        result = (uint32_t)i << 4;
    }
    return result;
}

/* 0x42ce30 */
void AM_FASTCALL Sprite_ReorderDrawLink(struct SpriteSortNode *node, struct SpriteSortNode **head)
{
    struct SpriteSortNode *cur;
    struct SpriteSortNode *p;

    if (node->next != NULL &&
        Sprite_CompareDrawOrder(node->object, node->next->object) > 0) {
        cur = node->next;
        for (p = cur->next; p != NULL; p = cur->next) {
            cur = p;
            if (Sprite_CompareDrawOrder(node->object, cur->object) <= 0) {
                if (node->previous == NULL)
                    *head = node->next;
                else
                    node->previous->next = node->next;
                node->next->previous = node->previous;
                node->previous = cur->previous;
                node->next = cur;
                cur->previous->next = node;
                cur->previous = node;
                return;
            }
        }
        if (node->previous == NULL)
            *head = node->next;
        else
            node->previous->next = node->next;
        node->next->previous = node->previous;
        node->previous = cur;
        node->next = NULL;
        cur->next = node;
        return;
    }
    if (node->previous != NULL &&
        Sprite_CompareDrawOrder(node->object, node->previous->object) < 0) {
        cur = node->previous;
        for (p = cur->previous; p != NULL; p = cur->previous) {
            cur = p;
            if (Sprite_CompareDrawOrder(node->object, cur->object) >= 0) {
                node->previous->next = node->next;
                if (node->next != NULL)
                    node->next->previous = node->previous;
                node->previous = cur;
                node->next = cur->next;
                cur->next->previous = node;
                cur->next = node;
                return;
            }
        }
        node->previous->next = node->next;
        if (node->next != NULL)
            node->next->previous = node->previous;
        node->previous = NULL;
        node->next = cur;
        cur->previous = node;
        *head = node;
    }
}

/* 0x42cf60 */
uint32_t AM_FASTCALL List_UnlinkNode(int32_t node, void *list_head)
{
    int esi = 0;
    int *ecx = (int *)node;
    int **edx = (int **)list_head;
    int *prev_link_slot = ecx + 1;
    int *next_link_slot = ecx + 2;

    if (*prev_link_slot == esi) {
        *edx = (int *)(*next_link_slot);
        if (*next_link_slot != esi) {
            ((int *)*next_link_slot)[1] = esi;
            *next_link_slot = esi;
            *prev_link_slot = esi;
            return 0;
        }
    } else {
        ((int *)*prev_link_slot)[2] = *next_link_slot;
        if (*next_link_slot != esi) {
            ((int *)*next_link_slot)[1] = *prev_link_slot;
        }
    }
    *next_link_slot = esi;
    *prev_link_slot = esi;
    return 0;
}

/* 0x42cfa0 */
uint32_t AM_FASTCALL Sprite_RelinkMovedCells(void *p, int32_t force)
{
    struct Sprite *obj = (struct Sprite *)(p);
    uint32_t type = (uint32_t)obj->grid_type;
    struct CellGrid *grid = type <= 3 ? &g_spriteGrids[type] : NULL;
    struct ObjectSpriteImage *image;
    RECT r;
    int32_t i;

    if (type == 0) {
        g_useSpriteSortPriority = 1;
    } else {
        g_useSpriteSortPriority = 0;
        if (type == 2)
            g_useSpriteSortPriority = 1;
    }

    if (!(obj->flags & 1)) {
        if (obj->grid_link_count <= 0 || obj->cell_nodes[0].cell_index < 0)
            return 0;
        ((struct ObjUntyped *)((const RECT *)&obj->rect_left))->DamageRect_QueueUncoveredArea();
        for (i = 0; i < obj->grid_link_count; i++) {
            struct GridCellLink *link = &obj->cell_nodes[i];
            if (link->cell_index < 0)
                break;
            List_UnlinkNode((int32_t)(intptr_t)link, &grid->cell_heads[link->cell_index]);
            obj->cell_nodes[i].cell_index = -1;
        }
        return 0;
    }

    if (force == 0
        && (uint16_t)obj->x == (uint16_t)obj->previous_point
        && (uint16_t)obj->y == (uint16_t)((uint32_t)obj->previous_point >> 16)
        && obj->current_image == obj->previous_image)
        return 0;
    if (obj->current_image == NULL)
        return 0;

    ((struct ObjUntyped *)((const RECT *)&obj->rect_left))->DamageRect_QueueUncoveredArea();

    type = (uint32_t)obj->grid_type;
    image = obj->current_image;
    grid = type <= 3 ? &g_spriteGrids[type] : NULL;

    if (!(obj->flags & 0x80000000u) && obj->frames != NULL) {
        image->pivot_x = obj->frames[obj->frame_index].x_pivot;
        image->pivot_y = obj->frames[obj->frame_index].y_pivot;
    }

    int32_t dx = obj->x - image->pivot_x;
    int32_t width = image->width;
    int32_t height = image->height;
    obj->rect_left = dx;
    obj->rect_top = obj->y - obj->height - image->pivot_y;
    dx = obj->rect_left;
    int32_t dy = obj->rect_top;
    obj->rect_right = (int32_t)((uint32_t)width + (uint32_t)dx);
    obj->rect_bottom = (int32_t)((uint32_t)height + (uint32_t)dy);

    int32_t shift = grid->shift & 0x1f;
    int32_t x0 = dx >> shift;
    int32_t x1 = (int32_t)((uint32_t)width + (uint32_t)dx) >> shift;
    int32_t y0 = dy >> shift;
    int32_t y1 = (int32_t)((uint32_t)height + (uint32_t)dy) >> shift;
    if (y0 < 0)
        y0 = 0;
    if (x0 < 0)
        x0 = 0;
    if (y1 >= grid->row_count)
        y1 = grid->row_count - 1;
    if (x1 >= grid->row_width)
        x1 = grid->row_width - 1;

    int32_t cell = (int32_t)(((uint32_t)y0 << (grid->row_shift & 0x1f)) + (uint32_t)x0);
    int32_t skip = (int32_t)((uint32_t)x0 - (uint32_t)x1 + (uint32_t)grid->row_width - 1);
    int32_t used = 0;

    if (y0 <= y1) {
        int32_t rows = (int32_t)((uint32_t)y1 - (uint32_t)y0 + 1);
        do {
            if (x0 <= x1) {
                int32_t cols = (int32_t)((uint32_t)x1 - (uint32_t)x0 + 1);
                i = used;
                used = (int32_t)((uint32_t)used + (uint32_t)cols);
                do {
                    int32_t old = obj->cell_nodes[i].cell_index;
                    if (old >= 0 && old == cell) {
                        Sprite_ReorderDrawLink((struct SpriteSortNode *)&obj->cell_nodes[i], (struct SpriteSortNode **)&grid->cell_heads[cell]);
                    } else {
                        if (old >= 0)
                            List_UnlinkNode((int32_t)(intptr_t)&obj->cell_nodes[i], &grid->cell_heads[old]);
                        obj->cell_nodes[i].cell_index = cell;
                        Sprite_InsertSortedLink((int32_t)(intptr_t)&obj->cell_nodes[i], &grid->cell_heads[cell]);
                    }
                    cell++;
                    i++;
                } while (--cols != 0);
            }
            cell = (int32_t)((uint32_t)cell + (uint32_t)skip);
        } while (--rows != 0);
    }

    for (i = used; i < obj->grid_link_count; i++) {
        struct GridCellLink *link = &obj->cell_nodes[i];
        if (link->cell_index < 0)
            break;
        List_UnlinkNode((int32_t)(intptr_t)link, &grid->cell_heads[link->cell_index]);
        obj->cell_nodes[i].cell_index = -1;
    }

    r.left = obj->rect_left;
    r.top = obj->rect_top;
    r.right = obj->rect_right;
    r.bottom = obj->rect_bottom;
    ((struct ObjUntyped *)(&r))->DamageRect_QueueUncoveredArea();
    return 0;
}

/* 0x42d2e0 */
int32_t AM_FASTCALL Sprite_AllocateCellLinks(int32_t width, int32_t height, struct Sprite *obj, uint32_t grid_type)
{

    struct CellGrid *grid = (grid_type <= 3U) ? (g_spriteGrids + grid_type) : NULL;

    int32_t shift = grid->shift & 0x1F;

    int32_t x = width;
    int32_t y = height;
    if (x > 2)
        x -= 2;
    if (y > 2)
        y -= 2;
    x >>= shift;
    y >>= shift;
    x += 2;
    y += 2;

    int16_t count = (int16_t)(int32_t)((uint32_t)x * (uint32_t)y);
    int32_t size = (int32_t)((uint32_t)(int32_t)count << 4);

    obj->grid_link_count = count;
    obj->cell_nodes = (struct GridCellLink *)lib_malloc((uint32_t)size);

    if (obj->grid_link_count > 0) {
        for (int32_t i = 0; i < (int32_t)obj->grid_link_count; i++) {
            struct GridCellLink *link = obj->cell_nodes + i;
            link->owner = obj;
            link->next = NULL;
            link->previous = NULL;
            link->cell_index = -1;
        }
    }

    g_spriteCellLinkOwnerCount += 1;

    struct ObjectSpriteImage *image = obj->current_image;
    obj->grid_type = (int32_t)grid_type;
    obj->previous_image = NULL;

    if (image == NULL) {
        obj->rect_left = 0;
        obj->rect_top = 0;
        obj->rect_right = 0;
        obj->rect_bottom = 0;
        return size;
    }

    int32_t dx = (int32_t)obj->x - (int32_t)image->pivot_x;
    obj->rect_left = dx;
    int32_t dy = (int32_t)obj->y - (int32_t)image->pivot_y;
    obj->rect_top = dy;
    obj->rect_right = (int32_t)((uint32_t)image->width + (uint32_t)dx);
    obj->rect_bottom = (int32_t)((uint32_t)image->height + (uint32_t)dy);

    if (dx >= 0 && dy >= 0 && (obj->flags & 1) != 0)
        ((struct ObjUntyped *)((int32_t)(intptr_t)obj))->Sprite_LinkCoveredCells();

    return size;
}

/* 0x42d420 */
uint32_t Sprite::FreeCellLinks(void)
{
    struct Sprite * obj = this;
    struct CellGrid *grid;
    int16_t n = obj->grid_link_count;

    if (n == 0)
        return 0;
    grid = (uint32_t)obj->grid_type <= 3 ? &g_spriteGrids[obj->grid_type] : NULL;
    if (n > 0 && obj->cell_nodes[0].cell_index >= 0) {
        for (int i = 0; i < obj->grid_link_count; i++) {
            struct GridCellLink *link = &obj->cell_nodes[i];
            if (link->cell_index < 0)
                break;
            List_UnlinkNode((int32_t)link, &grid->cell_heads[link->cell_index]);
            obj->cell_nodes[i].cell_index = -1;
        }
    }
    lib_free(obj->cell_nodes);
    obj->grid_link_count = 0;
    return --g_spriteCellLinkOwnerCount;
}

/* 0x42d4e0 */
uint32_t AM_FASTCALL Sprite_ForceRelinkCells(void *p, uint32_t edx_in)
{
    struct Sprite *obj = (struct Sprite *)(p);
    uint32_t flags = obj->flags;
    uint32_t arg = edx_in;
    if (flags & 0x41000000u) {
        arg = 1;
        if (flags & 0x40000000u)
            obj->flags = flags | 0x01000000u;
        else
            obj->flags = flags & ~0x01000000u;
    }
    Sprite_RelinkMovedCells(obj, (int32_t)arg);
    obj->previous_image = obj->current_image;
    return (uint32_t)(uintptr_t)obj->current_image;
}

/* 0x42d530 */
void AM_FASTCALL Sprite_UpdateGridImage(struct Sprite *obj, int32_t grid_type, struct ObjectSpriteImage *img)
{

    if (img == NULL) {
        return;
    }

    if (obj->grid_type == grid_type) {
        struct CellGrid *grid;
        int32_t shift;
        int32_t width;
        int32_t height;
        int32_t needed;

        switch (grid_type) {
        case 0:
            grid = &g_spriteGrids[0];
            break;
        case 1:
            grid = &g_spriteGrids[1];
            break;
        case 2:
            grid = &g_spriteGrids[2];
            break;
        case 3:
            grid = &g_spriteGrids[3];
            break;
        default:
            grid = NULL;
            break;
        }

        shift = grid->shift;
        width = img->width;
        height = img->height;
        if (width > 2) {
            width -= 2;
        }
        if (height > 2) {
            height -= 2;
        }
        needed = (int32_t)(((uint32_t)(width >> (shift & 0x1f)) + 2U) *
                           ((uint32_t)(height >> (shift & 0x1f)) + 2U));
        if (needed <= (int32_t)obj->grid_link_count) {
            obj->current_image = img;
            Sprite_ForceRelinkCells(obj, 0);
            return;
        }
    }

    Sprite_DeactivateChain(obj, 0);
    Sprite_ForceRelinkCells(obj, 0);
    ((struct Sprite *)(obj))->FreeCellLinks();
    obj->grid_type = grid_type;
    obj->current_image = img;
    Sprite_ActivateChain(obj, 0);
    {
        struct ObjectSpriteImage *cur_img = obj->current_image;
        int32_t cur_type = obj->grid_type;
        Sprite_AllocateCellLinks(cur_img->width, (int32_t)((uint32_t)cur_img->height + 16U),
                     obj, (uint32_t)cur_type);
    }
    Sprite_ForceRelinkCells(obj, 0);
}

/* 0x42d610 */
void Viewport_Update(void)
{

    Viewport_ApplyShake();

    if (g_viewportRedrawState == 1U) {
        ((struct ObjUntyped *)(&g_viewportBounds))->Viewport_RedrawRect();
    } else {
        Viewport_ScrollRedraw();
    }

    RECT src_rect;
    src_rect.left = 0;
    src_rect.top = 0;
    src_rect.right = g_viewportBounds.right - g_viewportBounds.left;
    src_rect.bottom = g_viewportBounds.bottom - g_viewportBounds.top;

    IDirectDrawSurface_BltFast(g_backSurface, 0, 0, g_mapDrawSurface, &src_rect, DDBLTFAST_WAIT);

    g_previousViewportRect = g_viewportBounds;
    g_viewportRedrawState = 2U;

    DamageRect_ResetList();
    Surface_UnlockMap();
    Surface_WithLockedMapPixels();
    Sarge_DrawClippedImage();

    struct ArmyItem *selected = (struct ArmyItem *)(uintptr_t)g_selectedItem;
    if (selected != NULL && (((selected->object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK_U) == 2U)) {
        for (int32_t i = 0; i <= selected->last_trooper_index; i++) {
            ((struct Trooper *)(selected->troopers[i]))->Sprite_RemapOverlay();
        }
    }
}

/* 0x42d710 */
uint32_t ObjUntyped::Viewport_BlitTiles(void)
{
    const struct tagRECT * bounds = (const struct tagRECT *)this;
    const int32_t left_px = bounds->left;
    const int32_t top_px = bounds->top;
    const int32_t right_px = bounds->right;
    const int32_t bottom_px = bounds->bottom;
    const int32_t first_col = left_px >> 4;
    const int32_t last_col = right_px >> 4;
    const int32_t first_row = top_px >> 4;
    const int32_t last_row = bottom_px >> 4;
    const int32_t crop_x = left_px & 15;
    const int32_t crop_y = top_px & 15;
    const int32_t first_width =
        (first_col == last_col ? right_px & 15 : 16) - crop_x;
    const int32_t first_height =
        (first_row == last_row ? bottom_px & 15 : 16) - crop_y;
    const int32_t index = (int32_t)(((uint32_t)first_row << (g_mapCellWidthShift & 31)) +
                                    (uint32_t)first_col);
    const int32_t row_skip = (int16_t)g_tileRowStride + first_col - last_col - 1;
    const int16_t *tile = g_baseTileIds + index;
    const DWORD start_x = (DWORD)left_px - g_viewportLeft;
    DWORD y = (DWORD)top_px - g_viewportTop;
    int32_t right_width = 0;

    int32_t row = first_row;
    int first = 1;
    for (;;) {
        const int last = row == last_row;
        const int32_t top_crop = first ? crop_y : 0;
        const int32_t height = first ? first_height :
                               last ? bounds->bottom & 15 : 16;
        DWORD x = start_x;
        uint32_t result = 0;

        int32_t col = first_col;
        int left = 1;
        for (;;) {
            const int right = col == last_col;
            if (first && !left && right)
                right_width = bounds->right & 15;

            const int32_t width = left ? first_width : right ? right_width : 16;
            const int32_t id = *tile++;
            if (id != -1) {
                RECT source;
                source.left = ((id & 0x1f) << 4) + (left ? crop_x : 0);
                const int32_t tile_y = (id >> 1) & ~15;
                source.top = tile_y + top_crop;
                source.right = source.left + width;
                source.bottom = source.top + height;
                result = (uint32_t)IDirectDrawSurface_BltFast(
                    g_mapDrawSurface, x, y, g_tileSurface, &source, DDBLTFAST_WAIT);
            } else {
                result = (uint32_t)id;
            }

            if (right)
                break;
            left = 0;
            x += width;
            ++col;
            if (col > last_col)
                col = last_col;
        }

        if (last) {
            if (first)
                return (uint32_t)first_row;
            if (first_col == last_col)
                return (uint32_t)first_col;
            return result;
        }

        first = 0;
        tile += row_skip;
        y += height;
        ++row;
        if (row > last_row)
            row = last_row;
    }
}

static void draw_tile(int16_t tile, int32_t x, int32_t y, int32_t crop_x,
                      int32_t crop_y, int32_t width, int32_t height, DWORD flags)
{
    if (tile == -1)
        return;
    const int32_t left = ((uint16_t)tile & 31) * 16 + crop_x;
    const int32_t top = (((int32_t)tile >> 1) & ~15) + crop_y;
    RECT source = {left, top, left + width, top + height};
    IDirectDrawSurface_BltFast(g_mapDrawSurface, x, y, g_tileSurface, &source, flags);
}

static void draw_tile_pair(const int16_t **base, const int16_t **overlay,
                           int32_t x, int32_t y, int32_t crop_x, int32_t crop_y,
                           int32_t width, int32_t height)
{
    draw_tile(*(*base)++, x, y, crop_x, crop_y, width, height, DDBLTFAST_WAIT);
    draw_tile(*(*overlay)++, x, y, crop_x, crop_y, width, height,
              DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
}

static void draw_tile_row(const int16_t **base, const int16_t **overlay,
                          int32_t x, int32_t y, int32_t first_col, int32_t last_col,
                          int32_t crop_x, int32_t crop_y, int32_t first_width,
                          int32_t last_width, int32_t height)
{
    draw_tile_pair(base, overlay, x, y, crop_x, crop_y, first_width, height);
    if (first_col == last_col)
        return;
    x += first_width;
    for (int32_t col = first_col + 1; col < last_col; ++col, x += 16)
        draw_tile_pair(base, overlay, x, y, 0, crop_y, 16, height);
    draw_tile_pair(base, overlay, x, y, 0, crop_y, last_width, height);
}

/* 0x42dba0 */
void ObjUntyped::Tiles_DrawLayers(void)
{
    const struct tagRECT * bounds = (const struct tagRECT *)this;
    const int32_t first_col = bounds->left >> 4;
    const int32_t last_col = bounds->right >> 4;
    const int32_t first_row = bounds->top >> 4;
    const int32_t last_row = bounds->bottom >> 4;
    const int32_t crop_x = bounds->left & 15;
    const int32_t crop_y = bounds->top & 15;
    const int32_t last_width = bounds->right & 15;
    const int32_t last_height = bounds->bottom & 15;
    const int32_t first_width = (first_col == last_col ? last_width : 16) - crop_x;
    const int32_t first_height = (first_row == last_row ? last_height : 16) - crop_y;
    const int32_t index = (int32_t)(((uint32_t)first_row << (g_mapCellWidthShift & 31)) +
                                    (uint32_t)first_col);
    const int32_t jump = first_col - last_col - 1 + (int16_t)g_tileRowStride;
    const int16_t *base = g_baseTileIds + index;
    const int16_t *overlay = g_overlayTileIds + index;
    const int32_t x = bounds->left - (int32_t)g_viewportLeft;
    int32_t y = bounds->top - (int32_t)g_viewportTop;

    draw_tile_row(&base, &overlay, x, y, first_col, last_col, crop_x, crop_y,
                  first_width, last_width, first_height);
    if (first_row == last_row)
        return;
    base += jump;
    overlay += jump;
    y += first_height;
    for (int32_t row = first_row + 1; row < last_row; ++row, y += 16) {
        draw_tile_row(&base, &overlay, x, y, first_col, last_col, crop_x, 0,
                      first_width, last_width, 16);
        base += jump;
        overlay += jump;
    }
    draw_tile_row(&base, &overlay, x, y, first_col, last_col, crop_x, 0,
                  first_width, last_width, last_height);
}

/* 0x42e380 */
uint32_t ObjUntyped::Viewport_RedrawIntersectingDamage(void)
{
    struct tagRECT * rect = (struct tagRECT *)this;

    uint16_t index = g_damageRectHeadIndex;
    struct DamageRectEntry *entries = (struct DamageRectEntry *)g_damageRectNodeAddress;

    while (index != 0) {
        struct DamageRectEntry *entry = &entries[index];
        struct tagRECT intersection;

        if (Rect_Intersect(&entry->rect, rect, &intersection) != 0) {
            ((struct ObjUntyped *)(&intersection))->Viewport_RedrawRect();
        }
        index = entry->next_index;
    }

    return 0;
}

/* 0x42e3d0 */
uint32_t Tile_Nop(void)
{
    return 0;
}

/* 0x42e3e0 */
uint32_t ObjUntyped::Viewport_RedrawRect(void)
{
    struct tagRECT * rect = (struct tagRECT *)this;

    if (rect->top == rect->bottom || rect->left == rect->right) {
        return Surface_ClearBack();
    }

    if ((int32_t)g_mapTileLayerCount > 1) {
        ((struct ObjUntyped *)(rect))->Tiles_DrawLayers();
    } else {
        ((struct ObjUntyped *)(rect))->Viewport_BlitTiles();
    }

    g_useSpriteSortPriority = 1;
    Grid_DrawSortedSprites((struct DrawBounds *)(rect), &g_spriteGrids[0]);

    g_useSpriteSortPriority = 0;
    Grid_DrawSortedSprites((struct DrawBounds *)(rect), &g_spriteGrids[1]);

    g_useSpriteSortPriority = 1;
    Grid_DrawSortedSprites((struct DrawBounds *)(rect), &g_spriteGrids[2]);

    return Tile_Nop();
}

/* 0x42e460 */
uint32_t Surface_WithLockedMapPixels(void)
{
    if (Surface_LockBack() != 0) {
        struct { uint32_t a; uint32_t b; uint32_t c; uint32_t d; } args = { g_viewportLeft, g_viewportTop, g_viewportRight - 1, g_viewportBottom - 1 };
        ((struct ObjUntyped *)(&args))->DrawList_DrawSprites();
        Surface_UnlockBack();
    }
    return 0;
}

/* 0x42e4b0 */
void Viewport_ScrollRedraw(void)
{
    RECT *const view = &g_viewportBounds;
    RECT *const cached = &g_previousViewportRect;
    if (view->top == view->bottom || view->left == view->right) {
        Surface_ClearBack();
        return;
    }

    RECT overlap;
    if (Rect_Intersect(view, cached, &overlap) == 0) {
        ((struct ObjUntyped *)(view))->Viewport_RedrawRect();
        return;
    }

    if (view->left != cached->left || view->top != cached->top) {
        RECT source = {
            overlap.left - cached->left, overlap.top - cached->top,
            overlap.right - cached->left, overlap.bottom - cached->top,
        };
        IDirectDrawSurface *surface = g_mapDrawSurface;
        surface->lpVtbl->BltFast(surface, overlap.left - view->left, overlap.top - view->top,
                                 surface, &source, DDBLTFAST_WAIT);
    }
    ((struct ObjUntyped *)((uintptr_t)&overlap))->Viewport_RedrawIntersectingDamage();

    RECT strip;
    if (cached->top < view->top) {
        RECT exposed = {view->left, overlap.bottom, view->right, view->bottom};
        strip = exposed;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect();
        strip.top = view->top;
        strip.bottom = overlap.bottom;
    } else if (view->top < cached->top) {
        RECT exposed = {view->left, view->top, view->right, overlap.top};
        strip = exposed;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect();
        strip.top = overlap.top;
        strip.bottom = view->bottom;
    } else {
        strip.top = view->top;
        strip.bottom = view->bottom;
    }

    if (cached->left < view->left) {
        strip.left = overlap.right;
        strip.right = view->right;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect();
    } else if (view->left < cached->left) {
        strip.left = view->left;
        strip.right = overlap.left;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect();
    }
}

/* 0x42e670 */
void AM_FASTCALL DrawList_InsertSprite(struct Sprite *obj, const struct tagRECT *rect)
{
    struct SpriteSortNode *p;
    struct SpriteSortNode *first;
    struct SpriteSortNode *node;
    int32_t cmp;

    if (Rect_Intersect((const struct tagRECT *)&obj->rect_left, rect, NULL) == 0)
        return;

    g_spriteSortNodes[g_spriteSortCount].object = obj;
    if (g_spriteSortCount == 0) {
        g_spriteSortCursor = &g_spriteSortNodes[0];
        g_spriteSortHeadIndex = 0;
        g_spriteSortNodes[0].previous = NULL;
        g_spriteSortNodes[0].next = NULL;
        g_spriteSortCount = 1;
        return;
    }

    if (!(obj->flags & 0x80000000u)) {
        if (obj->parent != NULL) {
            for (p = &g_spriteSortNodes[g_spriteSortHeadIndex]; p != NULL; p = p->next) {
                if (p->object == obj->parent) {
                    g_spriteSortCursor = p;
                    if (p->next == NULL)
                        goto	append_after;
                    goto	insert_after;
                }
            }
        } else if (obj->next != NULL) {
            first = &g_spriteSortNodes[g_spriteSortHeadIndex];
            for (p = first; p != NULL; p = p->next) {
                if (p->object == obj->next) {
                    if (p == first)
                        goto	insert_front;
                    goto	insert_before;
                }
            }
        }
    }

    cmp = Sprite_CompareDrawOrder(obj, g_spriteSortCursor->object);
    if (cmp == 0) {
        p = g_spriteSortCursor;
        node = &g_spriteSortNodes[g_spriteSortCount];
        node->previous = p;
        node->next = p->next;
        p->next = node;
        g_spriteSortCursor = node;
        if (node->next != NULL)
            node->next->previous = node;
        g_spriteSortCount++;
        return;
    }

    if (cmp < 0) {
        for (;;) {
            p = g_spriteSortCursor;
            if (p->previous == NULL)
                goto	insert_front;
            g_spriteSortCursor = p->previous;
            cmp = Sprite_CompareDrawOrder(obj, g_spriteSortCursor->object);
            if (cmp >= 0) {
                p = g_spriteSortCursor;
                goto	insert_after;
            }
        }
    }

    for (;;) {
        p = g_spriteSortCursor;
        node = p->next;
        if (node == NULL)
            goto	append_after;
        g_spriteSortCursor = node;
        cmp = Sprite_CompareDrawOrder(obj, g_spriteSortCursor->object);
        if (cmp <= 0) {
            p = g_spriteSortCursor;
            goto	insert_before;
        }
    }

insert_front:
    node = &g_spriteSortNodes[g_spriteSortCount];
    g_spriteSortCursor = node;
    p->previous = node;
    node->previous = NULL;
    node->next = p;
    g_spriteSortHeadIndex = g_spriteSortCount;
    g_spriteSortCount++;
    return;

insert_after:
    node = &g_spriteSortNodes[g_spriteSortCount];
    g_spriteSortCursor = node;
    node->previous = p;
    node->next = p->next;
    p->next = node;
    node->next->previous = node;
    g_spriteSortCount++;
    return;

append_after:
    node = &g_spriteSortNodes[g_spriteSortCount];
    g_spriteSortCursor = node;
    p->next = node;
    node->previous = p;
    node->next = NULL;
    g_spriteSortCount++;
    return;

insert_before:
    node = &g_spriteSortNodes[g_spriteSortCount];
    g_spriteSortCursor = node;
    node->previous = p->previous;
    node->next = p;
    p->previous = node;
    if (node->previous != NULL) {
        node->previous->next = node;
    } else {
        g_spriteSortHeadIndex = g_spriteSortCount;
    }
    g_spriteSortCount++;
}

/* 0x42e950 */
uint32_t AM_FASTCALL Grid_DrawSortedSprites(struct DrawBounds *area, struct CellGrid *grid)
{
    uint32_t shift;
    int32_t x_lo, y_lo, x_hi, y_hi;
    uint32_t row_shift;
    int32_t stride;
    int32_t x, y;
    struct GridCellLink **cell;
    struct GridCellLink *link;
    struct Sprite *obj;

    g_spriteSortCount = 0;
    g_spriteSortHeadIndex = 0xffffffff;

    shift = grid->shift & 0x1f;
    x_lo = area->left >> shift;
    y_lo = area->top >> shift;
    x_hi = area->right >> shift;
    y_hi = area->bottom >> shift;
    row_shift = grid->row_shift & 0x1f;

    cell = grid->cell_heads + (((uint32_t)y_lo << row_shift) + (uint32_t)x_lo);
    stride = grid->row_width - x_hi - 1 + x_lo;

    for (y = y_lo; y <= y_hi; y++) {
        for (x = x_lo; x <= x_hi; x++, cell++) {
            for (link = *cell; link != NULL; link = link->next) {
                obj = link->owner;
                if (obj == NULL)
                    continue;
                if (obj->flags & 0x40000000)
                    continue;
                if (((obj->rect_top >> shift) < y && y > y_lo) ||
                    ((obj->rect_left >> shift) < x && x > x_lo))
                    continue;
                DrawList_InsertSprite(obj, (const struct tagRECT *)((uint32_t)(uintptr_t)area));
            }
        }
        cell += stride;
    }

    if (g_spriteSortHeadIndex != 0xffffffff) {
        struct DrawListNode *entry = (struct DrawListNode *)g_spriteSortNodeAddress + g_spriteSortHeadIndex;
        do {
            Sprite_DrawClippedByFormat((struct SpriteDrawEntry *)(entry->column_start), (const struct tagRECT *)((uint32_t)(uintptr_t)area));
            entry = entry->next;
        } while (entry != NULL);
    }
    return 0;
}

/* 0x42ea80 */
void ObjUntyped::DrawList_DrawSprites(void)
{
    void * draw_rect = (void *)this;
    const RECT *rect = (const struct tagRECT *)(draw_rect);
    const struct CellGrid *grid = &g_spriteGrids[3];
    unsigned shift = (unsigned)grid->shift & 31;

    g_useSpriteSortPriority = 0;
    g_spriteSortCount = 0;
    g_spriteSortHeadIndex = UINT32_MAX;

    int32_t left = rect->left >> shift;
    int32_t top = rect->top >> shift;
    int32_t right = rect->right >> shift;
    int32_t bottom = rect->bottom >> shift;
    int32_t first_cell = (int32_t)(((uint32_t)top << ((unsigned)grid->row_shift & 31))
                                   + (uint32_t)left);
    struct GridCellLink **cell = grid->cell_heads + first_cell;
    int32_t skip = (int32_t)((uint32_t)left - (uint32_t)right
                             + (uint32_t)grid->row_width - 1);

    for (int32_t y = top; y <= bottom; y = (int32_t)((uint32_t)y + 1)) {
        for (int32_t x = left; x <= right; x = (int32_t)((uint32_t)x + 1)) {
            for (struct GridCellLink *link = *cell++; link != NULL; link = link->next) {
                struct Sprite *obj = link->owner;

                if (obj == NULL || (obj->flags & 0x40000000))
                    continue;
                if ((obj->rect_top >> shift) < y && y > top)
                    continue;
                if ((obj->rect_left >> shift) < x && x > left)
                    continue;
                DrawList_InsertSprite(obj, (const struct tagRECT *)((uint32_t)(uintptr_t)rect));
                shift = (unsigned)grid->shift & 31;
            }
        }
        cell += skip;
    }

    if (g_spriteSortHeadIndex != UINT32_MAX) {
        for (struct SpriteSortNode *node = &g_spriteSortNodes[g_spriteSortHeadIndex];
             node != NULL; node = node->next) {
            Sprite_DrawClipped((struct SpriteDrawEntry *)node->object, rect);
        }
    }
}

/* 0x42ebc0 */
void Surface_LockMapPixels(void)
{
    DDSURFACEDESC desc;
    int guarded = g_guardSurfaceLock != 0;
    if (guarded && g_clippedBackLocked != 0)
        return;
    desc.dwSize = sizeof desc;
    if (IDirectDrawSurface_Lock(g_mapDrawSurface, NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
        return;
    g_lockedMapPixels = (uint8_t *)desc.lpSurface;
    g_backPitch = desc.lPitch;
    if (guarded)
        g_clippedBackLocked = 1;
}

/* 0x42ec60 */
uint32_t Surface_UnlockMapPixels(void)
{
    uint32_t result = g_guardSurfaceLock;
    if (result == 0) {
        IDirectDrawSurface *surface = g_mapDrawSurface;
        const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
        result = (uint32_t)vtable->Unlock(surface, (LPVOID)(uintptr_t)g_lockedMapPixelAddress);
    }
    return result;
}

/* 0x42ec80 */
uint32_t Surface_UnlockMap(void)
{

    if (g_guardSurfaceLock == 0 || g_clippedBackLocked == 0)
        return 0;

    uint32_t result = (uint32_t)IDirectDrawSurface_Unlock(g_mapDrawSurface, g_lockedMapPixels);
    g_clippedBackLocked = 0;
    return result;
}

/* 0x42ecc0 */
uint32_t AM_FASTCALL Image_DrawByFormat(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip)
{
    uint8_t mode = image->renderer;
    uint8_t *pixels;

    if (mode == 3) {
        Surface_LockMapPixels();
        g_activeRemapTable = image->remap_table;
        Rle_RemapMaskedPixels(x, y, (const unsigned char *)(image->shadow_runs), clip->left, clip->top, clip->right, clip->bottom);
        g_activeRemapTable = (const uint8_t *)(uintptr_t)g_defaultRemapTable;
        return Surface_UnlockMapPixels();
    }

    pixels = image->pixels;
    if (pixels == NULL)
        return mode;

    switch (mode) {
    case 0:
        Surface_LockMapPixels();
        Rle_BlitLongOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        Surface_UnlockMapPixels();
        break;
    case 1:
        Surface_LockMapPixels();
        Rle_BlitShortOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        Surface_UnlockMapPixels();
        break;
    case 2:
        Surface_LockMapPixels();
        if (image->remap_table != NULL)
            Rle_BlitRemappedShortOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom,
                      image->remap_table);
        else
            Rle_BlitShortOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        Surface_UnlockMapPixels();
        break;
    case 4: {
        uint8_t *dest;
        Surface_LockMapPixels();
        dest = g_lockedMapPixels + ((uint32_t)g_backPitch * (uint32_t)y + (uint32_t)x);
        if (image->remap_table != NULL)
            Rle_BlitClippedRemappedRows(dest, g_backPitch, pixels, clip, (const unsigned char *)((intptr_t)image->remap_table));
        else
            Rle_WalkClippedTerminatedRows((char *)dest, g_backPitch, (char *)pixels, clip);
        Surface_UnlockMapPixels();
        break;
    }
    case 5: {
        DWORD trans;
        Surface_UnlockMap();
        trans = (image->flags & 1) ? DDBLTFAST_WAIT : (DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
        IDirectDrawSurface_BltFast(g_mapDrawSurface, x, y, image->source_surface, clip, trans);
        break;
    }
    }

    if (image->shadow_runs == NULL)
        return 0;
    Surface_LockMapPixels();
    Rle_RemapMaskedPixels(x, y, (const unsigned char *)(image->shadow_runs), clip->left, clip->top, clip->right, clip->bottom);
    return Surface_UnlockMapPixels();
}

/* 0x42eef0 */
void AM_FASTCALL Sprite_DrawClippedByFormat(struct SpriteDrawEntry *obj, const struct tagRECT *clip_rect)
{
    RECT inter;
    RECT src_rect;
    struct Image *image;
    int32_t x;
    int32_t y;

    if (Rect_Intersect(&obj->rect, clip_rect, &inter) == 0) {
        return;
    }
    if ((obj->column_start & 1) == 0) {
        return;
    }

    src_rect.left = inter.left - obj->rect.left;
    src_rect.top = inter.top - obj->rect.top;
    src_rect.right = inter.right - obj->rect.left;
    src_rect.bottom = inter.bottom - obj->rect.top;

    if (src_rect.top == src_rect.bottom) {
        return;
    }
    if (src_rect.left == src_rect.right) {
        return;
    }

    x = inter.left - g_viewportBounds.left;
    y = inter.top - g_viewportBounds.top;

    image = obj->image;
    image->remap_table = obj->remap_table;
    Image_DrawByFormat(image, (uint32_t)x, (uint32_t)y, &src_rect);
}

/* 0x42ef80 */
void AM_FASTCALL Image_Draw(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip)
{
    uint8_t mode = image->renderer;

    if (mode == 3) {
        g_activeRemapTable = image->remap_table;
        Rle_RemapMaskedPixels(x, y, (const unsigned char *)(image->shadow_runs), clip->left, clip->top, clip->right, clip->bottom);
        g_activeRemapTable = (const uint8_t *)(uintptr_t)g_defaultRemapTable;
        return;
    }

    uint8_t *pixels = image->pixels;
    if (pixels == NULL)
        return;

    switch (mode) {
    case 0:
        Rle_BlitLongOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        break;
    case 1:
    case 2:
        if (mode == 2 && image->remap_table != NULL) {
            Rle_BlitRemappedShortOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom, image->remap_table);
        } else {
            Rle_BlitShortOffsets(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        }
        break;
    case 4: {
        uint32_t offset = (uint32_t)y * (uint32_t)g_backPitch + (uint32_t)x;
        uint8_t *dest = g_lockedMapPixels + offset;
        if (image->remap_table != NULL) {
            Rle_BlitClippedRemappedRows(dest, g_backPitch, pixels, clip, (const unsigned char *)((intptr_t)image->remap_table));
        } else {
            Rle_WalkClippedTerminatedRows((char *)dest, g_backPitch, (char *)pixels, clip);
        }
        break;
    }
    }
    if (image->shadow_runs != NULL)
        Rle_RemapMaskedPixels(x, y, (const unsigned char *)(image->shadow_runs), clip->left, clip->top, clip->right, clip->bottom);
}

/* 0x42f120 */
void AM_FASTCALL Sprite_DrawClipped(struct SpriteDrawEntry *obj, const struct tagRECT *clip_rect)
{
    RECT inter;
    RECT src_rect;
    struct Image *image;
    int32_t x;
    int32_t y;

    if (Rect_Intersect(&obj->rect, clip_rect, &inter) == 0) {
        return;
    }
    if ((obj->column_start & 1) == 0) {
        return;
    }

    src_rect.left = inter.left - obj->rect.left;
    src_rect.top = inter.top - obj->rect.top;
    src_rect.right = inter.right - obj->rect.left;
    src_rect.bottom = inter.bottom - obj->rect.top;

    x = inter.left - g_viewportBounds.left;
    y = inter.top - g_viewportBounds.top;

    image = obj->image;
    if (src_rect.right < image->source_rect.right) {
        src_rect.right++;
    }
    if (src_rect.bottom < image->source_rect.bottom) {
        src_rect.bottom++;
    }

    if (src_rect.top == src_rect.bottom) {
        return;
    }
    if (src_rect.left == src_rect.right) {
        return;
    }

    image->remap_table = obj->remap_table;
    Image_Draw(image, x, y, &src_rect);
}

/* 0x42f1d0 */
uint32_t AM_FASTCALL Grid_Resize(void *cell_grid, int32_t width, int32_t height, int32_t shift)
{

    int32_t *grid = (int32_t *)cell_grid;

    int32_t row_width = (width << 4) >> shift;
    int32_t col_count = (height << 4) >> shift;

    grid[2] = shift;

    grid[0] = row_width;
    grid[1] = col_count;

    uint32_t pow2_index = ((struct ObjUntyped *)(row_width))->Flag_GetBitIndex();

    grid[3] = pow2_index;

    if (grid[4] != 0) {
        lib_free((void *)grid[4]);
    }

    uint32_t alloc_size = (uint32_t)row_width * (uint32_t)col_count * 4;
    uint32_t new_ptr = lib_malloc(alloc_size);

    grid[4] = new_ptr;

    int32_t total = row_width * col_count;

    uint32_t idx = 0;
    if (total > 0) {
        do {
            idx++;
            ((uint32_t *)new_ptr)[idx - 1] = 0;
        } while (idx < (uint32_t)total);
    }

    return 0;
}

/* 0x42f250 */
uint32_t ObjUntyped::Grid_FreeCells(void)
{
    void * grid = (void *)this;
    uint32_t *esi = (uint32_t *)grid;
    if (esi[4] != 0) {
        uint32_t ecx = esi[0];
        uint32_t eax = 0;
        ecx *= esi[1];
        if ((int32_t)ecx > 0) {
            do {
                eax++;
                ((uint32_t *)esi[4])[eax - 1] = 0;
                ecx = esi[0];
                ecx *= esi[1];
            } while ((int32_t)eax < (int32_t)ecx);
        }
        lib_free((void *)esi[4]);
        esi[4] = 0;
        esi[0] = 0;
        esi[1] = 0;
    }
    return 0;
}

/* 0x42f2a0 */
uint32_t DamageRect_ResetList(void)
{
    g_damageRectHeadIndex = 0;
    g_damageRectResetWord = 0;
    g_damageRectTailIndex = 0;
    return 0;
}

/* 0x42f2c0 */
uint32_t AM_FASTCALL DamageRect_Append(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{

    uint32_t old = g_damageRectTailIndex;
    uint32_t si = (g_damageRectTailIndex & 0xffff) + 1;

    if ((int32_t)si >= 0x1f4) {
        g_viewportRedrawState = 1;
        return old;
    }

    struct DamageRectNode *n = &g_damageRectNodes[si];
    n->visible_draw_flag = a1;
    n->top = a2;
    n->right = a3;
    n->bottom = a4;
    n->previous_index = (uint16_t)old;
    n->next_index = 0;

    g_damageRectNodes[old & 0xffff].next_index = (uint16_t)si;
    g_damageRectTailIndex = (uint16_t)si;
    return old & 0xffff;
}

/* 0x42f350 */
static void DamageRect_UnlinkNode(const struct DamageRectNode *n)
{
    g_damageRectNodes[n->previous_index].next_index = n->next_index;
    if (n->next_index == 0)
        g_damageRectTailIndex = n->previous_index;
    else
        g_damageRectNodes[n->next_index].previous_index = n->previous_index;
}

/* 0x42f350 */
uint32_t ObjUntyped::DamageRect_QueueUncoveredArea(void)
{
    const struct tagRECT * rect = (const struct tagRECT *)this;

    RECT r;
    uint32_t result;
    uint32_t index;

    result = Rect_Intersect(rect, &g_previousViewportRect, &r);
    if (result == 0)
        return result;
    if (g_damageRectTailIndex + 1 >= 500) {
        g_viewportRedrawState = 1;
        return result;
    }

    for (index = g_damageRectNodes[0].next_index; index != 0; ) {
        struct DamageRectNode *n = &g_damageRectNodes[index];

        if (Rect_Intersect(&r, &n->rect, NULL) != 0) {
            uint32_t code = 0;

            if (r.left >= n->rect.left)
                code = r.left == n->rect.left ? 27 : 54;
            if (r.top >= n->rect.top)
                code += r.top == n->rect.top ? 9 : 18;
            if (r.right >= n->rect.right)
                code += r.right == n->rect.right ? 3 : 6;
            if (r.bottom >= n->rect.bottom)
                code += r.bottom == n->rect.bottom ? 1 : 2;

            switch (code) {
            case 0:
                DamageRect_Append(r.right, n->rect.top, n->rect.right, r.bottom);
                n->rect.top = r.bottom;
                break;
            case 1: case 2: case 11: case 29:
                n->rect.left = r.right;
                break;
            case 4: case 5: case 7: case 8: case 13: case 14: case 16: case 17:
            case 31: case 32: case 34: case 35: case 43: case 44:
            case 41:
                DamageRect_UnlinkNode(n);
                break;
            case 30:
                r.bottom = n->rect.bottom;
                DamageRect_UnlinkNode(n);
                break;
            case 9:
                r.right = n->rect.right;
                n->rect.top = r.bottom;
                break;
            case 3: case 6: case 12: case 15: case 33: case 42:
                n->rect.top = r.bottom;
                break;
            case 10:
                r.right = n->rect.right;
                DamageRect_UnlinkNode(n);
                break;
            case 18:
                DamageRect_Append(n->rect.left, r.bottom, n->rect.right, n->rect.bottom);
                r.right = n->rect.right;
                n->rect.bottom = r.top;
                break;
            case 19:
                r.right = n->rect.right;
                n->rect.bottom = r.top;
                break;
            case 20:
                DamageRect_Append(r.right, r.top, n->rect.right, n->rect.bottom);
                n->rect.bottom = r.top;
                break;
            case 21: case 24: case 51:
                DamageRect_Append(n->rect.left, r.bottom, n->rect.right, n->rect.bottom);
                n->rect.bottom = r.top;
                break;
            case 22: case 23: case 25: case 26: case 52: case 53:
                n->rect.bottom = r.top;
                break;
            case 27: case 28: case 54: case 55: case 57: case 58:
                r.bottom = n->rect.top;
                break;
            case 38: case 47: case 65: case 68: case 74: case 77:
                r.top = n->rect.bottom;
                break;
            case 50:
                r.top = n->rect.top;
                DamageRect_UnlinkNode(n);
                break;
            case 56:
                DamageRect_Append(r.right, n->rect.top, n->rect.right, n->rect.bottom);
                n->rect.right = r.left;
                break;
            case 59: case 61: case 62: case 71:
                n->rect.right = r.left;
                break;
            case 60:
                DamageRect_Append(n->rect.left, n->rect.top, r.left, r.bottom);
                n->rect.top = r.bottom;
                break;
            case 69:
                r.left = n->rect.left;
                n->rect.top = r.bottom;
                break;
            case 70:
                r.left = n->rect.left;
                DamageRect_UnlinkNode(n);
                break;
            case 78: case 79:
                r.left = n->rect.right;
                break;
            case 80:
                DamageRect_Append(n->rect.left, r.top, r.left, n->rect.bottom);
                n->rect.bottom = r.top;
                break;
            case 36: case 37: case 39: case 40: case 45: case 46: case 48: case 49:
            case 63: case 64: case 66: case 67: case 72: case 73: case 75: case 76:
                return n->rect.right;
            }
        }
        index = n->next_index;
    }
    return DamageRect_Append(r.left, r.top, r.right, r.bottom);
}

/* 0x42f7d0 */
uint32_t AM_FASTCALL Sprite_HasMaskOverlap(const struct Sprite *obj, const struct tagRECT *rect)
{
    uint8_t masks[64];
    masks[0] = 0x80;
    masks[1] = 0x0;
    masks[2] = 0x0;
    masks[3] = 0x0;
    masks[4] = 0x0;
    masks[5] = 0x0;
    masks[6] = 0x0;
    masks[7] = 0x0;
    masks[8] = 0xc0;
    masks[9] = 0x40;
    masks[10] = 0x0;
    masks[11] = 0x0;
    masks[12] = 0x0;
    masks[13] = 0x0;
    masks[14] = 0x0;
    masks[15] = 0x0;
    masks[16] = 0xe0;
    masks[17] = 0x60;
    masks[18] = 0x20;
    masks[19] = 0x0;
    masks[20] = 0x0;
    masks[21] = 0x0;
    masks[22] = 0x0;
    masks[23] = 0x0;
    masks[24] = 0xf0;
    masks[25] = 0x70;
    masks[26] = 0x30;
    masks[27] = 0x10;
    masks[28] = 0x0;
    masks[29] = 0x0;
    masks[30] = 0x0;
    masks[31] = 0x0;
    masks[32] = 0xf8;
    masks[33] = 0x78;
    masks[34] = 0x38;
    masks[35] = 0x18;
    masks[36] = 0x8;
    masks[37] = 0x0;
    masks[38] = 0x0;
    masks[39] = 0x0;
    masks[40] = 0xfc;
    masks[41] = 0x7c;
    masks[42] = 0x3c;
    masks[43] = 0x1c;
    masks[44] = 0xc;
    masks[45] = 0x4;
    masks[46] = 0x0;
    masks[47] = 0x0;
    masks[48] = 0xfe;
    masks[49] = 0x7e;
    masks[50] = 0x3e;
    masks[51] = 0x1e;
    masks[52] = 0xe;
    masks[53] = 0x6;
    masks[54] = 0x2;
    masks[55] = 0x0;
    masks[56] = 0xff;
    masks[57] = 0x7f;
    masks[58] = 0x3f;
    masks[59] = 0x1f;
    masks[60] = 0xf;
    masks[61] = 0x7;
    masks[62] = 0x3;
    masks[63] = 0x1;
    const struct ObjectSpriteImage *image;
    const uint8_t *bits;
    const uint8_t *p;
    int32_t stride;
    RECT bounds, overlap;
    int32_t left, top, right, bottom;
    int32_t first, last, y;
    uint8_t mask;

    image = obj->current_image;
    if (image == NULL)
        return 0;
    bits = (const uint8_t *)image->pixel_mask;
    if (bits == NULL)
        return 0;
    stride = (int32_t)(((uint32_t)image->width + 31u)) >> 3 & ~3;

    {
        const int32_t *src = &obj->rect_left;
        bounds.left = src[0];
        bounds.top = src[1];
        bounds.right = src[2];
        bounds.bottom = src[3];
    }
    if (Rect_Intersect(&bounds, rect, &overlap) == 0)
        return 0;

    top = (int32_t)((uint32_t)overlap.top - (uint32_t)bounds.top);
    left = (int32_t)((uint32_t)overlap.left - (uint32_t)bounds.left);
    right = (int32_t)((uint32_t)overlap.right - (uint32_t)bounds.left);
    bottom = (int32_t)((uint32_t)overlap.bottom - (uint32_t)bounds.bottom);
    first = left >> 3;
    last = right >> 3;
    p = bits + (uint32_t)((uint32_t)top * (uint32_t)stride + (uint32_t)first);

    if (first == last) {
        mask = masks[right & 7];
        for (y = top; y <= bottom; y++) {
            if (*p & mask)
                return 1;
            p += stride;
        }
    } else {
        mask = masks[0x38 + (left & 7)];
        for (y = top; y <= bottom; y++) {
            const uint8_t *q = p;
            int32_t x;

            if (*q & mask)
                return 1;
            q++;
            for (x = first + 1; x <= last - 1; x++) {
                if (*q != 0)
                    return 1;
                q++;
            }
            if (*q & 0x80)
                return 1;
            p += stride;
        }
    }
    return 0;
}

/* 0x42fa60 */
uint32_t AM_FASTCALL Sprite_TestMaskPoint(struct Sprite *obj, struct tagPOINTS *pt)
{

    struct ObjectSpriteImage *img = obj->current_image;
    if (img == NULL) {
        return 0;
    }

    uint8_t *bits = (uint8_t *)img->pixel_mask;
    if (bits == NULL) {
        return 0;
    }

    uint8_t mask[8] = { 0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };

    int32_t stride = (img->width + 31) >> 3;
    stride = (int32_t)((uint32_t)stride & ~3u);

    int32_t dx = (int32_t)pt->x - obj->rect_left;
    int32_t dy = (int32_t)pt->y - obj->rect_top;

    int32_t row = (int32_t)((uint32_t)dy * (uint32_t)stride);

    uint8_t cl = bits[row + (dx >> 3)];
    uint8_t dl = mask[dx & 7];

    return (uint32_t)cl & (uint32_t)dl;
}

/* 0x42faf0 */
uint32_t AM_FASTCALL Sprite_HitTestPoint(struct Sprite *obj, struct tagPOINTS *pt)
{
    struct ObjectSpriteImage *img = obj->current_image;
    if (img == NULL) {
        return 0;
    }

    if (img->pixel_mask != NULL) {
        if (Rect_ContainsPoint(&obj->rect_left, pt) == 0) {
            return 0;
        }
        return Sprite_TestMaskPoint((struct Sprite *)((int32_t)(uintptr_t)obj), pt);
    }

    uint16_t flags = img->flags;
    if ((flags & 0x0100u) != 0) {
        if (Rect_ContainsPoint(&obj->rect_left, pt) == 0) {
            return 0;
        }
        uint32_t dx = (uint32_t)(int32_t)pt->x - (uint32_t)obj->rect_left;
        uint32_t dy = (uint32_t)(int32_t)pt->y - (uint32_t)obj->rect_top;
        uint8_t fmt = img->rle_format;
        if (fmt == 0) {
            return Rle_TestPointLongOffsets(dx, dy, img->sprite_pixels);
        }
        if (fmt <= 2) {
            return Rle_TestPointShortOffsets(dx, dy, img->sprite_pixels);
        }
        return (uint32_t)Rect_ContainsPoint(&obj->rect_left, pt);
    }

    if ((flags & 0x0020u) != 0) {
        uint32_t origin_x = (uint32_t)((int32_t)obj->x - (int32_t)img->pivot_x);
        uint32_t origin_y = (uint32_t)((int32_t)obj->y - (int32_t)img->pivot_y);
        RECT rect;
        rect.left = (LONG)(origin_x + (uint32_t)img->left);
        rect.top = (LONG)(origin_y + (uint32_t)img->top);
        rect.right = (LONG)(origin_x + (uint32_t)img->right);
        rect.bottom = (LONG)(origin_y + (uint32_t)img->bottom);
        return (uint32_t)Rect_ContainsPoint(&rect, pt);
    }

    if ((flags & 0x0080u) != 0) {
        return (uint32_t)Rect_ContainsPoint(&obj->rect_left, pt);
    }

    return 0;
}

/* 0x42fc20 */
struct GridObject * AM_FASTCALL Grid_CollectCellPointHits(struct tagPOINTS *pt, struct CellGrid *grid, struct GridObject *head)
{

    uint32_t shift = (uint32_t)grid->shift & 0x1fu;
    uint32_t row_shift = (uint32_t)grid->row_shift & 0x1fu;
    int32_t cell_y = (int32_t)((uint32_t)((int32_t)pt->y >> shift) << row_shift);
    int32_t cell_x = (int32_t)pt->x >> shift;
    struct GridCellLink *link = grid->cell_heads[cell_y + cell_x];

    while (link != NULL) {
        struct Sprite *obj = link->owner;
        if ((obj->flags & 1u) != 0) {
            struct GridObject *item = (struct GridObject *)(uintptr_t)obj->message_id;
            if (item != NULL) {
                uint32_t hit;
                if (g_stopAtFirstPointHit != 0) {
                    typedef uint32_t (AM_FASTCALL *rect_hit_fn_t)(void *, void *);
                    hit = ((rect_hit_fn_t)Rect_ContainsPoint)(&obj->rect_left, pt);
                } else {
                    hit = Sprite_HitTestPoint(obj, pt);
                }
                if (hit != 0) {
                    item->next_hit = head;
                    head = item;
                }
            }
        }
        link = link->next;
    }

    return head;
}

/* 0x42fca0 */
int32_t ObjUntyped::Grid_CollectPointHits(void)
{
    int16_t * point = (int16_t *)this;
    int32_t head;

    g_stopAtFirstPointHit = 0;
    head = (int)(Grid_CollectCellPointHits((struct tagPOINTS *)(point), (struct CellGrid *)(g_firstSpriteGrid), 0));
    head = (int)(Grid_CollectCellPointHits((struct tagPOINTS *)(point), (struct CellGrid *)(g_thirdSpriteGrid), (struct GridObject *)(head)));
    return (int)(Grid_CollectCellPointHits((struct tagPOINTS *)(point), (struct CellGrid *)(g_secondSpriteGrid), (struct GridObject *)(head)));
}

/* 0x42fce0 */
uint32_t ObjUntyped::Grid_HasPointHit(void)
{
    uint32_t point = (uint32_t)this;
    uint32_t eax;
    uint32_t esi = point;

    g_stopAtFirstPointHit = 1;

    eax = (unsigned int)(Grid_CollectCellPointHits((struct tagPOINTS *)((void *)esi), (struct CellGrid *)((int32_t)g_firstSpriteGrid), 0));

    eax = (unsigned int)(Grid_CollectCellPointHits((struct tagPOINTS *)((void *)esi), (struct CellGrid *)((int32_t)g_thirdSpriteGrid), (struct GridObject *)(eax)));

    eax = (unsigned int)(Grid_CollectCellPointHits((struct tagPOINTS *)((void *)esi), (struct CellGrid *)((int32_t)g_secondSpriteGrid), (struct GridObject *)(eax)));

    return eax;
}

/* 0x42fd20 */
uint32_t AM_FASTCALL Rect_Intersects(uint32_t a, uint32_t b)
{
    RECT out;
    uint32_t hit;

    hit = Rect_Intersect((const RECT *)a, (const RECT *)b, &out);
    return hit != 0 ? 0x100 : 0;
}

/* 0x42fd40 */
struct GridObject * AM_FASTCALL Grid_CollectRectOverlaps(const struct tagRECT *rect, struct CellGrid *grid, struct GridObject *head)
{
    RECT clip_rect;
    int32_t shift;
    int32_t x_start, y_start, x_end, y_end;
    int32_t row_shift, row_advance;
    uint32_t start_idx;
    struct GridCellLink **cell_ptr;
    int32_t y;

    shift = grid->shift;
    if (Rect_Intersect((const RECT *)g_overlapSearchBounds, rect, &clip_rect) == 0)
        return NULL;

    y_end = (int32_t)clip_rect.bottom >> (shift & 0x1f);
    y_start = (int32_t)clip_rect.top >> (shift & 0x1f);
    x_start = (int32_t)clip_rect.left >> (shift & 0x1f);
    x_end = (int32_t)clip_rect.right >> (shift & 0x1f);

    row_shift = grid->row_shift;
    start_idx = ((uint32_t)y_start << (row_shift & 0x1f)) + (uint32_t)x_start;
    cell_ptr = grid->cell_heads + (int32_t)start_idx;
    row_advance = (int32_t)((uint32_t)x_start + (uint32_t)grid->row_width - (uint32_t)x_end - 1u);

    for (y = y_start; y <= y_end; y++) {
        int32_t x;
        for (x = x_start; x <= x_end; x++) {
            struct GridCellLink *link = *cell_ptr++;
            while (link != NULL) {
                struct Sprite *e4 = link->owner;
                if ((e4->rect_top >> (shift & 0x1f)) >= y || y <= y_start) {
                    int32_t obj_left = e4->rect_left;
                    if ((obj_left >> (shift & 0x1f)) >= x || x <= x_start) {
                        struct ObjectSpriteImage *img = e4->current_image;
                        if (img != NULL) {
                            uint16_t flags = img->flags;
                            int32_t overlap;
                            if ((flags & 0x20) != 0) {
                                RECT obj_rect;
                                obj_rect.left = (int32_t)((uint32_t)img->left + (uint32_t)obj_left);
                                obj_rect.top = (int32_t)((uint32_t)img->top + (uint32_t)e4->rect_top);
                                obj_rect.right = (int32_t)((uint32_t)img->right + (uint32_t)e4->rect_left);
                                obj_rect.bottom = (int32_t)((uint32_t)img->bottom + (uint32_t)e4->rect_top);
                                overlap = (int32_t)Rect_Intersects((uint32_t)(uintptr_t)&obj_rect,
                                                             (uint32_t)(uintptr_t)&clip_rect);
                            } else if (img->pixel_mask != NULL || (flags & 0x80) != 0) {
                                overlap = (int32_t)Rect_Intersects((uint32_t)(uintptr_t)&e4->rect_left,
                                                             (uint32_t)(uintptr_t)&clip_rect);
                            } else {
                                overlap = 0;
                            }
                            if (overlap > 0) {
                                struct GridObject *obj = (struct GridObject *)(uintptr_t)e4->message_id;
                                if (obj != NULL) {
                                    obj->overlap_scale = (int16_t)overlap;
                                    obj->next_hit = head;
                                    head = obj;
                                }
                            }
                        }
                    }
                }
                link = link->next;
            }
        }
        cell_ptr += row_advance;
    }

    return head;
}

/* 0x42ff20 */
uint32_t ObjUntyped::Grid_CollectAllRectOverlaps(void)
{
    uint32_t rect = (uint32_t)this;
    int32_t r1 = (int)(Grid_CollectRectOverlaps((const struct tagRECT *)(rect), (struct CellGrid *)(g_thirdSpriteGrid), 0));
    int32_t r2 = (int)(Grid_CollectRectOverlaps((const struct tagRECT *)(rect), (struct CellGrid *)(g_secondSpriteGrid), (struct GridObject *)(r1)));
    return (uint32_t)Grid_CollectRectOverlaps((const struct tagRECT *)(rect), (struct CellGrid *)(g_firstSpriteGrid), (struct GridObject *)(r2));
}
