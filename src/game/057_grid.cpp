#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/057_grid.h"

/* 0x42cab0 */
uint32_t AM_FASTCALL ObjE4_CheckPositionLimits_42cab0(struct ObjE4 *obj, int32_t x, int32_t y)
{
    AM_TRACE(0x42cab0);
    struct ObjE4Image *img;

    if (obj == NULL) {
        return 0;
    }
    img = obj->current_image;
    if (img == NULL) {
        return 0;
    }

    for (;;) {
        int32_t origin_x = (int16_t)img->hotspot_x;
        int32_t dx = x - origin_x;
        if (dx < 0x10) {
            return 0;
        }
        int32_t width = img->image_width;
        if (dx + width > (int32_t)(int16_t)g_4e2fc0 - 0x10) {
            return 0;
        }

        int32_t origin_y = (int16_t)img->hotspot_y;
        int32_t dy = y - origin_y;
        if (dy < 0x10) {
            return 0;
        }
        if (dy + width > (int32_t)(int16_t)g_4e2fc2 - 0x10) {
            return 0;
        }

        if ((obj->flags_linked_0x2 & 0x80000000u) != 0) {
            return 1;
        }
        struct ObjE4 *next = obj->next;
        if (next == NULL) {
            return 1;
        }

        const struct ObjE4Frame *frame = &obj->frame_array[(int16_t)obj->frame_index];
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
uint32_t ObjUntyped::Flag_PowerOfTwoToIndex(void)
{
    int32_t flag = (int32_t)this;
    AM_TRACE(0x42cb80);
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
int32_t AM_FASTCALL ObjList_CompareDrawOrder(struct ObjE4 *a1, struct ObjE4 *a2)
{
    AM_TRACE(0x42cc00);

    if (a1 == NULL || a2 == NULL) {
        return 0;
    }

    if (g_61018c != 0) {
        int16_t si = a1->field_0x03c;
        int16_t ax = a2->field_0x03c;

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

    int16_t field_0x010 = a1->x;
    int32_t result = ((field_0x010 <= ax) - 1) & 2;
    result = result - 1;
    return result;
}

/* 0x42cc70 */
uint32_t AM_FASTCALL ObjList_InsertSortedByDrawOrder(int32_t node, void *list_head_ptr)
{
    AM_TRACE(0x42cc70);

    struct ObjE4 **head_ptr = (struct ObjE4 **)list_head_ptr;
    struct ObjE4 *head = *head_ptr;
    struct ObjE4 *n = (struct ObjE4 *)node;
    struct ObjE4 *cur;
    int32_t cmp;

    if (head == NULL) {
        *head_ptr = n;
        n->current_image = NULL;
        n->field_0x008 = 0;
        return 0;
    }

    cmp = ObjList_CompareDrawOrder((struct ObjE4 *)(n->flags_linked_0x2), (struct ObjE4 *)(head->flags_linked_0x2));
    if (cmp > 0) {
        cur = head;
        while (1) {
            if (cur->field_0x008 == 0) {
                cur->field_0x008 = (int32_t)n;
                n->current_image = (struct ObjE4Image *)((int32_t)cur);
                n->field_0x008 = 0;
                return 0;
            }
            cmp = ObjList_CompareDrawOrder((struct ObjE4 *)(n->flags_linked_0x2), (struct ObjE4 *)(((struct ObjE4 *)cur->field_0x008)->flags_linked_0x2));
            if (cmp <= 0) {
                break;
            }
            cur = (struct ObjE4 *)cur->field_0x008;
        }
        n->field_0x008 = cur->field_0x008;
        n->current_image = (struct ObjE4Image *)((int32_t)cur);
        cur->field_0x008 = (int32_t)n;
        ((struct ObjE4 *)n->field_0x008)->current_image = (struct ObjE4Image *)((int32_t)n);
        return 0;
    } else {
        n->current_image = NULL;
        n->field_0x008 = (int32_t)head;
        head->current_image = (struct ObjE4Image *)((int32_t)n);
        *head_ptr = n;
        return 0;
    }
}

/* 0x42ccf0 */
uint32_t ObjUntyped::Obj_InsertIntoCellsByDrawOrder_42ccf0(void)
{
    int32_t node = (int32_t)this;
    AM_TRACE(0x42ccf0);

    struct ObjE4 *obj = (struct ObjE4 *)(intptr_t)node;
    struct CellGrid *grid;
    int32_t x0, y0, x1, y1;
    int32_t cell, row_step, x, y;
    int32_t used = 0;
    int32_t i;
    uint32_t result;

    switch (obj->grid_type) {
    case 0:
        grid = &g_4e3568_grids[0];
        break;
    case 1:
        grid = &g_4e3568_grids[1];
        break;
    case 2:
        grid = &g_4e3568_grids[2];
        break;
    case 3:
        grid = &g_4e3568_grids[3];
        break;
    default:
        grid = NULL;
        break;
    }

    y0 = obj->field_0x020 >> grid->shift;
    x0 = obj->rect_left >> grid->shift;
    x1 = obj->field_0x024 >> grid->shift;
    y1 = obj->bottom >> grid->shift;
    cell = (y0 << grid->row_shift) + x0;
    row_step = grid->row_width - x1 + x0 - 1;

    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            obj->cell_nodes[used].cell_index = cell;
            ObjList_InsertSortedByDrawOrder((int32_t)(intptr_t)&obj->cell_nodes[used], &grid->cell_list_heads[cell]);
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
            obj->cell_nodes[i].field_0x004 = NULL;
        }
        result = (uint32_t)i << 4;
    }
    return result;
}

/* 0x42ce30 */
void AM_FASTCALL ObjList_ReorderNodeByDrawOrder_42ce30(struct ObjE4SortNode *node, struct ObjE4SortNode **head)
{
    struct ObjE4SortNode *cur;
    struct ObjE4SortNode *p;

    AM_TRACE(0x42ce30);
    if (node->next != NULL &&
        ObjList_CompareDrawOrder(node->object, node->next->object) > 0) {
        cur = node->next;
        for (p = cur->next; p != NULL; p = cur->next) {
            cur = p;
            if (ObjList_CompareDrawOrder(node->object, cur->object) <= 0) {
                if (node->prev_node == NULL)
                    *head = node->next;
                else
                    node->prev_node->next = node->next;
                node->next->prev_node = node->prev_node;
                node->prev_node = cur->prev_node;
                node->next = cur;
                cur->prev_node->next = node;
                cur->prev_node = node;
                return;
            }
        }
        if (node->prev_node == NULL)
            *head = node->next;
        else
            node->prev_node->next = node->next;
        node->next->prev_node = node->prev_node;
        node->prev_node = cur;
        node->next = NULL;
        cur->next = node;
        return;
    }
    if (node->prev_node != NULL &&
        ObjList_CompareDrawOrder(node->object, node->prev_node->object) < 0) {
        cur = node->prev_node;
        for (p = cur->prev_node; p != NULL; p = cur->prev_node) {
            cur = p;
            if (ObjList_CompareDrawOrder(node->object, cur->object) >= 0) {
                node->prev_node->next = node->next;
                if (node->next != NULL)
                    node->next->prev_node = node->prev_node;
                node->prev_node = cur;
                node->next = cur->next;
                cur->next->prev_node = node;
                cur->next = node;
                return;
            }
        }
        node->prev_node->next = node->next;
        if (node->next != NULL)
            node->next->prev_node = node->prev_node;
        node->prev_node = NULL;
        node->next = cur;
        cur->prev_node = node;
        *head = node;
    }
}

/* 0x42cf60 */
uint32_t AM_FASTCALL DList_UnlinkNode(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x42cf60);
    int esi = 0;
    int *ecx = (int *)arg_1;
    int **edx = (int **)arg_2;
    int *field_0x004 = ecx + 1;
    int *field_0x008 = ecx + 2;

    if (*field_0x004 == esi) {
        *edx = (int *)(*field_0x008);
        if (*field_0x008 != esi) {
            ((int *)*field_0x008)[1] = esi;
            *field_0x008 = esi;
            *field_0x004 = esi;
            return 0;
        }
    } else {
        ((int *)*field_0x004)[2] = *field_0x008;
        if (*field_0x008 != esi) {
            ((int *)*field_0x008)[1] = *field_0x004;
        }
    }
    *field_0x008 = esi;
    *field_0x004 = esi;
    return 0;
}

/* 0x42cfa0 */
uint32_t AM_FASTCALL ObjE4_RelinkGridCellsIfMoved_42cfa0(void *p, int32_t force)
{
    AM_TRACE(0x42cfa0);
    struct ObjE4 *obj = (struct ObjE4 *)(p);
    uint32_t type = (uint32_t)obj->grid_type;
    struct CellGrid *grid = type <= 3 ? &g_4e3568_grids[type] : NULL;
    struct ObjE4Image *image;
    RECT r;
    int32_t i;

    if (type == 0) {
        g_61018c = 1;
    } else {
        g_61018c = 0;
        if (type == 2)
            g_61018c = 1;
    }

    if (!(obj->flags_linked_0x2 & 1)) {
        if (obj->grid_link_count <= 0 || obj->cell_nodes[0].cell_index < 0)
            return 0;
        ((struct ObjUntyped *)((const RECT *)&obj->rect_left))->List60da68_IntersectRect_42f350();
        for (i = 0; i < obj->grid_link_count; i++) {
            struct GridCellLink *link = &obj->cell_nodes[i];
            if (link->cell_index < 0)
                break;
            DList_UnlinkNode((int32_t)(intptr_t)link, &grid->cell_list_heads[link->cell_index]);
            obj->cell_nodes[i].cell_index = -1;
        }
        return 0;
    }

    if (force == 0
        && (uint16_t)obj->x == (uint16_t)obj->previous_point
        && (uint16_t)obj->y == (uint16_t)((uint32_t)obj->previous_point >> 16)
        && obj->current_image == obj->image_copy)
        return 0;
    if (obj->current_image == NULL)
        return 0;

    ((struct ObjUntyped *)((const RECT *)&obj->rect_left))->List60da68_IntersectRect_42f350();

    type = (uint32_t)obj->grid_type;
    image = obj->current_image;
    grid = type <= 3 ? &g_4e3568_grids[type] : NULL;

    if (!(obj->flags_linked_0x2 & 0x80000000u) && obj->frame_array != NULL) {
        image->hotspot_x = obj->frame_array[obj->frame_index].x_pivot;
        image->hotspot_y = obj->frame_array[obj->frame_index].y_pivot;
    }

    int32_t dx = obj->x - image->hotspot_x;
    int32_t width = image->image_width;
    int32_t height = image->image_height;
    obj->rect_left = dx;
    obj->field_0x020 = obj->y - obj->height - image->hotspot_y;
    dx = obj->rect_left;
    int32_t dy = obj->field_0x020;
    obj->field_0x024 = (int32_t)((uint32_t)width + (uint32_t)dx);
    obj->bottom = (int32_t)((uint32_t)height + (uint32_t)dy);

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
                        ObjList_ReorderNodeByDrawOrder_42ce30((struct ObjE4SortNode *)&obj->cell_nodes[i], (struct ObjE4SortNode **)&grid->cell_list_heads[cell]);
                    } else {
                        if (old >= 0)
                            DList_UnlinkNode((int32_t)(intptr_t)&obj->cell_nodes[i], &grid->cell_list_heads[old]);
                        obj->cell_nodes[i].cell_index = cell;
                        ObjList_InsertSortedByDrawOrder((int32_t)(intptr_t)&obj->cell_nodes[i], &grid->cell_list_heads[cell]);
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
        DList_UnlinkNode((int32_t)(intptr_t)link, &grid->cell_list_heads[link->cell_index]);
        obj->cell_nodes[i].cell_index = -1;
    }

    r.left = obj->rect_left;
    r.top = obj->field_0x020;
    r.right = obj->field_0x024;
    r.bottom = obj->bottom;
    ((struct ObjUntyped *)(&r))->List60da68_IntersectRect_42f350();
    return 0;
}

/* 0x42d2e0 */
int32_t AM_FASTCALL CreateObject(int32_t arg_1, int32_t arg_2, struct ObjE4 *obj, uint32_t grid_type)
{
    AM_TRACE(0x42d2e0);

    struct CellGrid *grid = (grid_type <= 3U) ? (g_4e3568_grids + grid_type) : NULL;

    int32_t shift = grid->shift & 0x1F;

    int32_t x = arg_1;
    int32_t y = arg_2;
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
            link->field_0x004 = NULL;
            link->cell_index = -1;
        }
    }

    g_610184 += 1;

    struct ObjE4Image *image = obj->current_image;
    obj->grid_type = (int32_t)grid_type;
    obj->image_copy = NULL;

    if (image == NULL) {
        obj->rect_left = 0;
        obj->field_0x020 = 0;
        obj->field_0x024 = 0;
        obj->bottom = 0;
        return size;
    }

    int32_t dx = (int32_t)obj->x - (int32_t)image->hotspot_x;
    obj->rect_left = dx;
    int32_t dy = (int32_t)obj->y - (int32_t)image->hotspot_y;
    obj->field_0x020 = dy;
    obj->field_0x024 = (int32_t)((uint32_t)image->image_width + (uint32_t)dx);
    obj->bottom = (int32_t)((uint32_t)image->image_height + (uint32_t)dy);

    if (dx >= 0 && dy >= 0 && (obj->flags_linked_0x2 & 1) != 0)
        ((struct ObjUntyped *)((int32_t)(intptr_t)obj))->Obj_InsertIntoCellsByDrawOrder_42ccf0();

    return size;
}

/* 0x42d420 */
uint32_t ObjE4::Obj_ReleaseEntryArrayAndFree_42d420(void)
{
    struct ObjE4 * obj = this;
    struct CellGrid *grid;
    int16_t n = obj->grid_link_count;

    AM_TRACE(0x42d420);
    if (n == 0)
        return 0;
    grid = (uint32_t)obj->grid_type <= 3 ? &g_4e3568_grids[obj->grid_type] : NULL;
    if (n > 0 && obj->cell_nodes[0].cell_index >= 0) {
        for (int i = 0; i < obj->grid_link_count; i++) {
            struct GridCellLink *link = &obj->cell_nodes[i];
            if (link->cell_index < 0)
                break;
            DList_UnlinkNode((int32_t)link, &grid->cell_list_heads[link->cell_index]);
            obj->cell_nodes[i].cell_index = -1;
        }
    }
    lib_free(obj->cell_nodes);
    obj->grid_link_count = 0;
    return --g_610184;
}

/* 0x42d4e0 */
uint32_t AM_FASTCALL ObjE4_ForceRelinkGridCells_42d4e0(void *p, uint32_t edx_in)
{
    AM_TRACE(0x42d4e0);
    struct ObjE4 *obj = (struct ObjE4 *)(p);
    uint32_t flags = obj->flags_linked_0x2;
    uint32_t arg = edx_in;
    if (flags & 0x41000000u) {
        arg = 1;
        if (flags & 0x40000000u)
            obj->flags_linked_0x2 = flags | 0x01000000u;
        else
            obj->flags_linked_0x2 = flags & ~0x01000000u;
    }
    ObjE4_RelinkGridCellsIfMoved_42cfa0(obj, (int32_t)arg);
    obj->image_copy = obj->current_image;
    return (uint32_t)(uintptr_t)obj->current_image;
}

/* 0x42d530 */
void AM_FASTCALL ObjE4_42d530(struct ObjE4 *obj, int32_t grid_type, struct ObjE4Image *img)
{
    AM_TRACE(0x42d530);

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
            grid = &g_4e3568_grids[0];
            break;
        case 1:
            grid = &g_4e3568_grids[1];
            break;
        case 2:
            grid = &g_4e3568_grids[2];
            break;
        case 3:
            grid = &g_4e3568_grids[3];
            break;
        default:
            grid = NULL;
            break;
        }

        shift = grid->shift;
        width = img->image_width;
        height = img->image_height;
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
            ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
            return;
        }
    }

    ObjE4_ClearBit0Chain_4147c0(obj, 0);
    ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
    ((struct ObjE4 *)(obj))->Obj_ReleaseEntryArrayAndFree_42d420();
    obj->grid_type = grid_type;
    obj->current_image = img;
    ObjE4_SetFlag1Chain_414770(obj, 0);
    {
        struct ObjE4Image *cur_img = obj->current_image;
        int32_t cur_type = obj->grid_type;
        CreateObject(cur_img->image_width, (int32_t)((uint32_t)cur_img->image_height + 16U),
                     obj, (uint32_t)cur_type);
    }
    ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
}

/* 0x42d610 */
void Viewport_Update_42d610(void)
{
    AM_TRACE(0x42d610);

    Viewport_Move_40df00();

    if (g_4e30e4 == 1U) {
        ((struct ObjUntyped *)(&g_4e2fd4_viewport))->Viewport_RedrawRect_42e3e0();
    } else {
        Viewport_ScrollRedraw_42e4b0();
    }

    RECT src_rect;
    src_rect.left = 0;
    src_rect.top = 0;
    src_rect.right = g_4e2fd4_viewport.right - g_4e2fd4_viewport.left;
    src_rect.bottom = g_4e2fd4_viewport.bottom - g_4e2fd4_viewport.top;

    IDirectDrawSurface_BltFast(g_backSurface, 0, 0, g_4e2e5c, &src_rect, DDBLTFAST_WAIT);

    g_4e2fe4_viewport = g_4e2fd4_viewport;
    g_4e30e4 = 2U;

    List60da68_Reset();
    UnlockSurface_42ec80();
    DDraw_WithLockedBackSurface_42e460();
    Army0Obj_BlitImage6975ec0Clipped();

    struct ArmyItem *selected = (struct ArmyItem *)(uintptr_t)g_69195c;
    if (selected != NULL && (((selected->unit_type >> 22) & 0xfU) == 2U)) {
        for (int32_t i = 0; i <= selected->last_used_index; i++) {
            ((struct Trooper *)(selected->unit_slots[i]))->RemapOverlayRect_43e1e0();
        }
    }
}

/* 0x42d710 */
uint32_t ObjUntyped::Viewport_BltFastTiles_42d710(void)
{
    const struct tagRECT * bounds = (const struct tagRECT *)this;
    AM_TRACE(0x42d710);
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
    const int32_t index = (int32_t)(((uint32_t)first_row << (g_4e2fa4 & 31)) +
                                    (uint32_t)first_col);
    const int32_t row_skip = (int16_t)g_4e3070 + first_col - last_col - 1;
    const int16_t *tile = g_4e3074 + index;
    const DWORD start_x = (DWORD)left_px - g_viewportRect;
    DWORD y = (DWORD)top_px - g_viewportOriginY;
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
                    g_4e2e5c, x, y, g_tileSurface, &source, DDBLTFAST_WAIT);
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
    IDirectDrawSurface_BltFast(g_4e2e5c, x, y, g_tileSurface, &source, flags);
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
void ObjUntyped::Tiles_DrawVisible(void)
{
    const struct tagRECT * bounds = (const struct tagRECT *)this;
    AM_TRACE(0x42dba0);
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
    const int32_t index = (int32_t)(((uint32_t)first_row << (g_4e2fa4 & 31)) +
                                    (uint32_t)first_col);
    const int32_t jump = first_col - last_col - 1 + (int16_t)g_4e3070;
    const int16_t *base = g_4e3074 + index;
    const int16_t *overlay = g_4e3080 + index;
    const int32_t x = bounds->left - (int32_t)g_viewportRect;
    int32_t y = bounds->top - (int32_t)g_viewportOriginY;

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
uint32_t ObjUntyped::Rects60da6c_RedrawIntersecting(void)
{
    struct tagRECT * rect = (struct tagRECT *)this;
    AM_TRACE(0x42e380);

    uint16_t index = g_60da7e;
    struct Rec42e380 *entries = (struct Rec42e380 *)a_60da6c;

    while (index != 0) {
        struct Rec42e380 *entry = &entries[index];
        struct tagRECT intersection;

        if (Rect_Intersect(&entry->rect, rect, &intersection) != 0) {
            ((struct ObjUntyped *)(&intersection))->Viewport_RedrawRect_42e3e0();
        }
        index = entry->next_index;
    }

    return 0;
}

/* 0x42e3d0 */
uint32_t Nop_42e3d0(void)
{
    AM_TRACE(0x42e3d0);
    return 0;
}

/* 0x42e3e0 */
uint32_t ObjUntyped::Viewport_RedrawRect_42e3e0(void)
{
    struct tagRECT * rect = (struct tagRECT *)this;
    AM_TRACE(0x42e3e0);

    if (rect->top == rect->bottom || rect->left == rect->right) {
        return DDraw_ColorFillBack();
    }

    if ((int32_t)g_mapTileLayerCount > 1) {
        ((struct ObjUntyped *)(rect))->Tiles_DrawVisible();
    } else {
        ((struct ObjUntyped *)(rect))->Viewport_BltFastTiles_42d710();
    }

    g_61018c = 1;
    Grid_DrawObjectsInRectSorted((struct Rec42e950Area *)(rect), &g_4e3568_grids[0]);

    g_61018c = 0;
    Grid_DrawObjectsInRectSorted((struct Rec42e950Area *)(rect), &g_4e3568_grids[1]);

    g_61018c = 1;
    Grid_DrawObjectsInRectSorted((struct Rec42e950Area *)(rect), &g_4e3568_grids[2]);

    return Nop_42e3d0();
}

/* 0x42e460 */
uint32_t DDraw_WithLockedBackSurface_42e460(void)
{
    AM_TRACE(0x42e460);
    if (DDraw_LockBackSurface() != 0) {
        struct { uint32_t a; uint32_t b; uint32_t c; uint32_t d; } args = { g_viewportRect, g_viewportOriginY, g_4e2fdc - 1, g_4e2fe0 - 1 };
        ((struct ObjUntyped *)(&args))->DrawObjectsInRectSorted_42ea80();
        DDraw_UnlockBackBuffer();
    }
    return 0;
}

/* 0x42e4b0 */
void Viewport_ScrollRedraw_42e4b0(void)
{
    AM_TRACE(0x42e4b0);
    RECT *const view = &g_4e2fd4_viewport;
    RECT *const cached = &g_4e2fe4_viewport;
    if (view->top == view->bottom || view->left == view->right) {
        DDraw_ColorFillBack();
        return;
    }

    RECT overlap;
    if (Rect_Intersect(view, cached, &overlap) == 0) {
        ((struct ObjUntyped *)(view))->Viewport_RedrawRect_42e3e0();
        return;
    }

    if (view->left != cached->left || view->top != cached->top) {
        RECT source = {
            overlap.left - cached->left, overlap.top - cached->top,
            overlap.right - cached->left, overlap.bottom - cached->top,
        };
        IDirectDrawSurface *surface = g_4e2e5c;
        surface->lpVtbl->BltFast(surface, overlap.left - view->left, overlap.top - view->top,
                                 surface, &source, DDBLTFAST_WAIT);
    }
    ((struct ObjUntyped *)((uintptr_t)&overlap))->Rects60da6c_RedrawIntersecting();

    RECT strip;
    if (cached->top < view->top) {
        RECT exposed = {view->left, overlap.bottom, view->right, view->bottom};
        strip = exposed;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect_42e3e0();
        strip.top = view->top;
        strip.bottom = overlap.bottom;
    } else if (view->top < cached->top) {
        RECT exposed = {view->left, view->top, view->right, overlap.top};
        strip = exposed;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect_42e3e0();
        strip.top = overlap.top;
        strip.bottom = view->bottom;
    } else {
        strip.top = view->top;
        strip.bottom = view->bottom;
    }

    if (cached->left < view->left) {
        strip.left = overlap.right;
        strip.right = view->right;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect_42e3e0();
    } else if (view->left < cached->left) {
        strip.left = view->left;
        strip.right = overlap.left;
        ((struct ObjUntyped *)(&strip))->Viewport_RedrawRect_42e3e0();
    }
}

/* 0x42e670 */
void AM_FASTCALL ObjList60c2f8_InsertSorted(struct ObjE4 *obj, const struct tagRECT *rect)
{
    AM_TRACE(0x42e670);
    struct ObjE4SortNode *p;
    struct ObjE4SortNode *first;
    struct ObjE4SortNode *node;
    int32_t cmp;

    if (Rect_Intersect((const struct tagRECT *)&obj->rect_left, rect, NULL) == 0)
        return;

    g_60c2f8_nodes[g_61017c].object = obj;
    if (g_61017c == 0) {
        g_60c2f0_cur = &g_60c2f8_nodes[0];
        g_objSortStartIndex = 0;
        g_60c2f8_nodes[0].prev_node = NULL;
        g_60c2f8_nodes[0].next = NULL;
        g_61017c = 1;
        return;
    }

    if (!(obj->flags_linked_0x2 & 0x80000000u)) {
        if (obj->base_obj != NULL) {
            for (p = &g_60c2f8_nodes[g_objSortStartIndex]; p != NULL; p = p->next) {
                if (p->object == obj->base_obj) {
                    g_60c2f0_cur = p;
                    if (p->next == NULL)
                        goto	append_after;
                    goto	insert_after;
                }
            }
        } else if (obj->next != NULL) {
            first = &g_60c2f8_nodes[g_objSortStartIndex];
            for (p = first; p != NULL; p = p->next) {
                if (p->object == obj->next) {
                    if (p == first)
                        goto	insert_front;
                    goto	insert_before;
                }
            }
        }
    }

    cmp = ObjList_CompareDrawOrder(obj, g_60c2f0_cur->object);
    if (cmp == 0) {
        p = g_60c2f0_cur;
        node = &g_60c2f8_nodes[g_61017c];
        node->prev_node = p;
        node->next = p->next;
        p->next = node;
        g_60c2f0_cur = node;
        if (node->next != NULL)
            node->next->prev_node = node;
        g_61017c++;
        return;
    }

    if (cmp < 0) {
        for (;;) {
            p = g_60c2f0_cur;
            if (p->prev_node == NULL)
                goto	insert_front;
            g_60c2f0_cur = p->prev_node;
            cmp = ObjList_CompareDrawOrder(obj, g_60c2f0_cur->object);
            if (cmp >= 0) {
                p = g_60c2f0_cur;
                goto	insert_after;
            }
        }
    }

    for (;;) {
        p = g_60c2f0_cur;
        node = p->next;
        if (node == NULL)
            goto	append_after;
        g_60c2f0_cur = node;
        cmp = ObjList_CompareDrawOrder(obj, g_60c2f0_cur->object);
        if (cmp <= 0) {
            p = g_60c2f0_cur;
            goto	insert_before;
        }
    }

insert_front:
    node = &g_60c2f8_nodes[g_61017c];
    g_60c2f0_cur = node;
    p->prev_node = node;
    node->prev_node = NULL;
    node->next = p;
    g_objSortStartIndex = g_61017c;
    g_61017c++;
    return;

insert_after:
    node = &g_60c2f8_nodes[g_61017c];
    g_60c2f0_cur = node;
    node->prev_node = p;
    node->next = p->next;
    p->next = node;
    node->next->prev_node = node;
    g_61017c++;
    return;

append_after:
    node = &g_60c2f8_nodes[g_61017c];
    g_60c2f0_cur = node;
    p->next = node;
    node->prev_node = p;
    node->next = NULL;
    g_61017c++;
    return;

insert_before:
    node = &g_60c2f8_nodes[g_61017c];
    g_60c2f0_cur = node;
    node->prev_node = p->prev_node;
    node->next = p;
    p->prev_node = node;
    if (node->prev_node != NULL) {
        node->prev_node->next = node;
    } else {
        g_objSortStartIndex = g_61017c;
    }
    g_61017c++;
}

/* 0x42e950 */
uint32_t AM_FASTCALL Grid_DrawObjectsInRectSorted(struct Rec42e950Area *area, struct CellGrid *grid)
{
    uint32_t shift;
    int32_t x_lo, y_lo, x_hi, y_hi;
    uint32_t row_shift;
    int32_t stride;
    int32_t x, y;
    struct GridCellLink **cell;
    struct GridCellLink *link;
    struct ObjE4 *obj;

    AM_TRACE(0x42e950);
    g_61017c = 0;
    g_objSortStartIndex = 0xffffffff;

    shift = grid->shift & 0x1f;
    x_lo = area->left >> shift;
    y_lo = area->top >> shift;
    x_hi = area->right >> shift;
    y_hi = area->bottom >> shift;
    row_shift = grid->row_shift & 0x1f;

    cell = grid->cell_list_heads + (((uint32_t)y_lo << row_shift) + (uint32_t)x_lo);
    stride = grid->row_width - x_hi - 1 + x_lo;

    for (y = y_lo; y <= y_hi; y++) {
        for (x = x_lo; x <= x_hi; x++, cell++) {
            for (link = *cell; link != NULL; link = link->next) {
                obj = link->owner;
                if (obj == NULL)
                    continue;
                if (obj->flags_linked_0x2 & 0x40000000)
                    continue;
                if (((obj->field_0x020 >> shift) < y && y > y_lo) ||
                    ((obj->rect_left >> shift) < x && x > x_lo))
                    continue;
                ObjList60c2f8_InsertSorted(obj, (const struct tagRECT *)((uint32_t)(uintptr_t)area));
            }
        }
        cell += stride;
    }

    if (g_objSortStartIndex != 0xffffffff) {
        struct DrawListNode *entry = (struct DrawListNode *)a_60c2f8 + g_objSortStartIndex;
        do {
            Obj_DrawSpriteByKindClippedToRect((struct Obj42f120 *)(entry->column_start), (const struct tagRECT *)((uint32_t)(uintptr_t)area));
            entry = entry->next;
        } while (entry != NULL);
    }
    return 0;
}

/* 0x42ea80 */
void ObjUntyped::DrawObjectsInRectSorted_42ea80(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x42ea80);
    const RECT *rect = (const struct tagRECT *)(arg_1);
    const struct CellGrid *grid = &g_4e3568_grids[3];
    unsigned shift = (unsigned)grid->shift & 31;

    g_61018c = 0;
    g_61017c = 0;
    g_objSortStartIndex = UINT32_MAX;

    int32_t left = rect->left >> shift;
    int32_t top = rect->top >> shift;
    int32_t right = rect->right >> shift;
    int32_t bottom = rect->bottom >> shift;
    int32_t first_cell = (int32_t)(((uint32_t)top << ((unsigned)grid->row_shift & 31))
                                   + (uint32_t)left);
    struct GridCellLink **cell = grid->cell_list_heads + first_cell;
    int32_t skip = (int32_t)((uint32_t)left - (uint32_t)right
                             + (uint32_t)grid->row_width - 1);

    for (int32_t y = top; y <= bottom; y = (int32_t)((uint32_t)y + 1)) {
        for (int32_t x = left; x <= right; x = (int32_t)((uint32_t)x + 1)) {
            for (struct GridCellLink *link = *cell++; link != NULL; link = link->next) {
                struct ObjE4 *obj = link->owner;

                if (obj == NULL || (obj->flags_linked_0x2 & 0x40000000))
                    continue;
                if ((obj->field_0x020 >> shift) < y && y > top)
                    continue;
                if ((obj->rect_left >> shift) < x && x > left)
                    continue;
                ObjList60c2f8_InsertSorted(obj, (const struct tagRECT *)((uint32_t)(uintptr_t)rect));
                shift = (unsigned)grid->shift & 31;
            }
        }
        cell += skip;
    }

    if (g_objSortStartIndex != UINT32_MAX) {
        for (struct ObjE4SortNode *node = &g_60c2f8_nodes[g_objSortStartIndex];
             node != NULL; node = node->next) {
            Obj_DrawImageClippedToRect((struct Obj42f120 *)node->object, rect);
        }
    }
}

/* 0x42ebc0 */
void Gfx_LockSurface4e2e5c(void)
{
    AM_TRACE(0x42ebc0);
    DDSURFACEDESC desc;
    int guarded = g_4e2dc4 != 0;
    if (guarded && g_surfaceLocked != 0)
        return;
    desc.dwSize = sizeof desc;
    if (IDirectDrawSurface_Lock(g_4e2e5c, NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
        return;
    g_backPixels = (uint8_t *)desc.lpSurface;
    g_backPitch = desc.lPitch;
    if (guarded)
        g_surfaceLocked = 1;
}

/* 0x42ec60 */
uint32_t Gfx_UnlockSurface4e2e5c(void)
{
    AM_TRACE(0x42ec60);
    uint32_t result = g_4e2dc4;
    if (result == 0) {
        IDirectDrawSurface *surface = g_4e2e5c;
        const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
        result = (uint32_t)vtable->Unlock(surface, (LPVOID)(uintptr_t)g_4e2444);
    }
    return result;
}

/* 0x42ec80 */
uint32_t UnlockSurface_42ec80(void)
{
    AM_TRACE(0x42ec80);

    if (g_4e2dc4 == 0 || g_surfaceLocked == 0)
        return 0;

    uint32_t result = (uint32_t)IDirectDrawSurface_Unlock(g_4e2e5c, g_backPixels);
    g_surfaceLocked = 0;
    return result;
}

/* 0x42ecc0 */
uint32_t AM_FASTCALL Gfx_DrawSpriteByKind(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip)
{
    AM_TRACE(0x42ecc0);
    uint8_t mode = image->renderer_selector;
    uint8_t *pixels;

    if (mode == 3) {
        Gfx_LockSurface4e2e5c();
        g_4e2440_table = image->remap_table;
        RemapBackBufferPixels(x, y, (const unsigned char *)(image->field_0x030), clip->left, clip->top, clip->right, clip->bottom);
        g_4e2440_table = (const uint8_t *)(uintptr_t)g_defaultRemapTable;
        return Gfx_UnlockSurface4e2e5c();
    }

    pixels = image->pixels;
    if (pixels == NULL)
        return mode;

    switch (mode) {
    case 0:
        Gfx_LockSurface4e2e5c();
        Gfx_DrawRleSprite(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        Gfx_UnlockSurface4e2e5c();
        break;
    case 1:
        Gfx_LockSurface4e2e5c();
        Gfx_BlitRleRowsToScreenBuffer(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        Gfx_UnlockSurface4e2e5c();
        break;
    case 2:
        Gfx_LockSurface4e2e5c();
        if (image->remap_table != NULL)
            Gfx_DrawRleSpriteRemap(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom,
                      image->remap_table);
        else
            Gfx_BlitRleRowsToScreenBuffer(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        Gfx_UnlockSurface4e2e5c();
        break;
    case 4: {
        uint8_t *dest;
        Gfx_LockSurface4e2e5c();
        dest = g_backPixels + ((uint32_t)g_backPitch * (uint32_t)y + (uint32_t)x);
        if (image->remap_table != NULL)
            WriteTable_406e40(dest, g_backPitch, pixels, clip, (const unsigned char *)((intptr_t)image->remap_table));
        else
            Image_BlitTransparentRunRowsClipped_406cb0((char *)dest, g_backPitch, (char *)pixels, clip);
        Gfx_UnlockSurface4e2e5c();
        break;
    }
    case 5: {
        DWORD trans;
        UnlockSurface_42ec80();
        trans = (image->flags & 1) ? DDBLTFAST_WAIT : (DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
        IDirectDrawSurface_BltFast(g_4e2e5c, x, y, image->source_surface, clip, trans);
        break;
    }
    }

    if (image->field_0x030 == NULL)
        return 0;
    Gfx_LockSurface4e2e5c();
    RemapBackBufferPixels(x, y, (const unsigned char *)(image->field_0x030), clip->left, clip->top, clip->right, clip->bottom);
    return Gfx_UnlockSurface4e2e5c();
}

/* 0x42eef0 */
void AM_FASTCALL Obj_DrawSpriteByKindClippedToRect(struct Obj42f120 *obj, const struct tagRECT *clip_rect)
{
    AM_TRACE(0x42eef0);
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

    x = inter.left - g_4e2fd4_viewport.left;
    y = inter.top - g_4e2fd4_viewport.top;

    image = obj->image;
    image->remap_table = obj->field_0x008;
    Gfx_DrawSpriteByKind(image, (uint32_t)x, (uint32_t)y, &src_rect);
}

/* 0x42ef80 */
void AM_FASTCALL Image_Draw(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip)
{
    AM_TRACE(0x42ef80);
    uint8_t mode = image->renderer_selector;

    if (mode == 3) {
        g_4e2440_table = image->remap_table;
        RemapBackBufferPixels(x, y, (const unsigned char *)(image->field_0x030), clip->left, clip->top, clip->right, clip->bottom);
        g_4e2440_table = (const uint8_t *)(uintptr_t)g_defaultRemapTable;
        return;
    }

    uint8_t *pixels = image->pixels;
    if (pixels == NULL)
        return;

    switch (mode) {
    case 0:
        Gfx_DrawRleSprite(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        break;
    case 1:
    case 2:
        if (mode == 2 && image->remap_table != NULL) {
            Gfx_DrawRleSpriteRemap(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom, image->remap_table);
        } else {
            Gfx_BlitRleRowsToScreenBuffer(x, y, pixels, clip->left, clip->top, clip->right, clip->bottom);
        }
        break;
    case 4: {
        uint32_t offset = (uint32_t)y * (uint32_t)g_backPitch + (uint32_t)x;
        uint8_t *dest = g_backPixels + offset;
        if (image->remap_table != NULL) {
            WriteTable_406e40(dest, g_backPitch, pixels, clip, (const unsigned char *)((intptr_t)image->remap_table));
        } else {
            Image_BlitTransparentRunRowsClipped_406cb0((char *)dest, g_backPitch, (char *)pixels, clip);
        }
        break;
    }
    }
    if (image->field_0x030 != NULL)
        RemapBackBufferPixels(x, y, (const unsigned char *)(image->field_0x030), clip->left, clip->top, clip->right, clip->bottom);
}

/* 0x42f120 */
void AM_FASTCALL Obj_DrawImageClippedToRect(struct Obj42f120 *obj, const struct tagRECT *clip_rect)
{
    AM_TRACE(0x42f120);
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

    x = inter.left - g_4e2fd4_viewport.left;
    y = inter.top - g_4e2fd4_viewport.top;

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

    image->remap_table = obj->field_0x008;
    Image_Draw(image, x, y, &src_rect);
}

/* 0x42f1d0 */
uint32_t AM_FASTCALL Grid_ResizeAndClearCells(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4)
{
    AM_TRACE(0x42f1d0);

    int32_t *grid = (int32_t *)arg_1;

    int32_t row_width = (arg_2 << 4) >> arg_4;
    int32_t col_count = (arg_3 << 4) >> arg_4;

    grid[2] = arg_4;

    grid[0] = row_width;
    grid[1] = col_count;

    uint32_t pow2_index = ((struct ObjUntyped *)(row_width))->Flag_PowerOfTwoToIndex();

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
uint32_t ObjUntyped::Array2d_ZeroEntriesFreeAndReset(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x42f250);
    uint32_t *esi = (uint32_t *)arg_1;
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
uint32_t List60da68_Reset(void)
{
    AM_TRACE(0x42f2a0);
    g_60da7e = 0;
    g_60da7c = 0;
    g_60da68 = 0;
    return 0;
}

/* 0x42f2c0 */
uint32_t AM_FASTCALL List60da68_AppendRecord(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    AM_TRACE(0x42f2c0);

    uint32_t old = g_60da68;
    uint32_t si = (g_60da68 & 0xffff) + 1;

    if ((int32_t)si >= 0x1f4) {
        g_4e30e4 = 1;
        return old;
    }

    struct DamageRectNode *n = &g_60da6c_nodes[si];
    n->visible_draw_flag = a1;
    n->top = a2;
    n->right = a3;
    n->bottom = a4;
    n->previous_tail_index = (uint16_t)old;
    n->next_index = 0;

    g_60da6c_nodes[old & 0xffff].next_index = (uint16_t)si;
    g_60da68 = (uint16_t)si;
    return old & 0xffff;
}

/* 0x42f350 */
static void unlink_42f350(const struct DamageRectNode *n)
{
    g_60da6c_nodes[n->previous_tail_index].next_index = n->next_index;
    if (n->next_index == 0)
        g_60da68 = n->previous_tail_index;
    else
        g_60da6c_nodes[n->next_index].previous_tail_index = n->previous_tail_index;
}

/* 0x42f350 */
uint32_t ObjUntyped::List60da68_IntersectRect_42f350(void)
{
    const struct tagRECT * rect = (const struct tagRECT *)this;
    AM_TRACE(0x42f350);

    RECT r;
    uint32_t result;
    uint32_t index;

    result = Rect_Intersect(rect, &g_4e2fe4_viewport, &r);
    if (result == 0)
        return result;
    if (g_60da68 + 1 >= 500) {
        g_4e30e4 = 1;
        return result;
    }

    for (index = g_60da6c_nodes[0].next_index; index != 0; ) {
        struct DamageRectNode *n = &g_60da6c_nodes[index];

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
                List60da68_AppendRecord(r.right, n->rect.top, n->rect.right, r.bottom);
                n->rect.top = r.bottom;
                break;
            case 1: case 2: case 11: case 29:
                n->rect.left = r.right;
                break;
            case 4: case 5: case 7: case 8: case 13: case 14: case 16: case 17:
            case 31: case 32: case 34: case 35: case 43: case 44:
            case 41:
                unlink_42f350(n);
                break;
            case 30:
                r.bottom = n->rect.bottom;
                unlink_42f350(n);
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
                unlink_42f350(n);
                break;
            case 18:
                List60da68_AppendRecord(n->rect.left, r.bottom, n->rect.right, n->rect.bottom);
                r.right = n->rect.right;
                n->rect.bottom = r.top;
                break;
            case 19:
                r.right = n->rect.right;
                n->rect.bottom = r.top;
                break;
            case 20:
                List60da68_AppendRecord(r.right, r.top, n->rect.right, n->rect.bottom);
                n->rect.bottom = r.top;
                break;
            case 21: case 24: case 51:
                List60da68_AppendRecord(n->rect.left, r.bottom, n->rect.right, n->rect.bottom);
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
                unlink_42f350(n);
                break;
            case 56:
                List60da68_AppendRecord(r.right, n->rect.top, n->rect.right, n->rect.bottom);
                n->rect.right = r.left;
                break;
            case 59: case 61: case 62: case 71:
                n->rect.right = r.left;
                break;
            case 60:
                List60da68_AppendRecord(n->rect.left, n->rect.top, r.left, r.bottom);
                n->rect.top = r.bottom;
                break;
            case 69:
                r.left = n->rect.left;
                n->rect.top = r.bottom;
                break;
            case 70:
                r.left = n->rect.left;
                unlink_42f350(n);
                break;
            case 78: case 79:
                r.left = n->rect.right;
                break;
            case 80:
                List60da68_AppendRecord(n->rect.left, r.top, r.left, n->rect.bottom);
                n->rect.bottom = r.top;
                break;
            case 36: case 37: case 39: case 40: case 45: case 46: case 48: case 49:
            case 63: case 64: case 66: case 67: case 72: case 73: case 75: case 76:
                return n->rect.right;
            }
        }
        index = n->next_index;
    }
    return List60da68_AppendRecord(r.left, r.top, r.right, r.bottom);
}

/* 0x42f7d0 */
uint32_t AM_FASTCALL BitImage_AnySetBitInClippedRect_42f7d0(const struct ObjE4 *obj, const struct tagRECT *rect)
{
    AM_TRACE(0x42f7d0);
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
    const struct ObjE4Image *image;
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
    bits = (const uint8_t *)image->mask;
    if (bits == NULL)
        return 0;
    stride = (int32_t)(((uint32_t)image->image_width + 31u)) >> 3 & ~3;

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
uint32_t AM_FASTCALL Mask_TestBitAtPoint(struct ObjE4 *obj, struct tagPOINTS *pt)
{
    AM_TRACE(0x42fa60);

    struct ObjE4Image *img = obj->current_image;
    if (img == NULL) {
        return 0;
    }

    uint8_t *bits = (uint8_t *)img->mask;
    if (bits == NULL) {
        return 0;
    }

    uint8_t mask[8] = { 0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };

    int32_t stride = (img->image_width + 31) >> 3;
    stride = (int32_t)((uint32_t)stride & ~3u);

    int32_t dx = (int32_t)pt->x - obj->rect_left;
    int32_t dy = (int32_t)pt->y - obj->field_0x020;

    int32_t row = (int32_t)((uint32_t)dy * (uint32_t)stride);

    uint8_t cl = bits[row + (dx >> 3)];
    uint8_t dl = mask[dx & 7];

    return (uint32_t)cl & (uint32_t)dl;
}

/* 0x42faf0 */
uint32_t AM_FASTCALL Grid_ObjectHitTestPoint(struct ObjE4 *obj, struct tagPOINTS *pt)
{
    AM_TRACE(0x42faf0);
    struct ObjE4Image *img = obj->current_image;
    if (img == NULL) {
        return 0;
    }

    if (img->mask != NULL) {
        if (Rect_ContainsPoint16(&obj->rect_left, pt) == 0) {
            return 0;
        }
        return Mask_TestBitAtPoint((struct ObjE4 *)((int32_t)(uintptr_t)obj), pt);
    }

    uint16_t flags = img->flag_bits;
    if ((flags & 0x0100u) != 0) {
        if (Rect_ContainsPoint16(&obj->rect_left, pt) == 0) {
            return 0;
        }
        uint32_t dx = (uint32_t)(int32_t)pt->x - (uint32_t)obj->rect_left;
        uint32_t dy = (uint32_t)(int32_t)pt->y - (uint32_t)obj->field_0x020;
        uint8_t fmt = img->rle_format_selector;
        if (fmt == 0) {
            return PointHitTest_403fd0(dx, dy, img->sprite_data);
        }
        if (fmt <= 2) {
            return Rle_HitTestPoint(dx, dy, img->sprite_data);
        }
        return (uint32_t)Rect_ContainsPoint16(&obj->rect_left, pt);
    }

    if ((flags & 0x0020u) != 0) {
        uint32_t origin_x = (uint32_t)((int32_t)obj->x - (int32_t)img->hotspot_x);
        uint32_t origin_y = (uint32_t)((int32_t)obj->y - (int32_t)img->hotspot_y);
        RECT rect;
        rect.left = (LONG)(origin_x + (uint32_t)img->left);
        rect.top = (LONG)(origin_y + (uint32_t)img->top);
        rect.right = (LONG)(origin_x + (uint32_t)img->right);
        rect.bottom = (LONG)(origin_y + (uint32_t)img->bottom);
        return (uint32_t)Rect_ContainsPoint16(&rect, pt);
    }

    if ((flags & 0x0080u) != 0) {
        return (uint32_t)Rect_ContainsPoint16(&obj->rect_left, pt);
    }

    return 0;
}

/* 0x42fc20 */
struct Obj42ff20 * AM_FASTCALL Grid_ChainHitsInCellAtPoint(struct tagPOINTS *pt, struct CellGrid *grid, struct Obj42ff20 *head)
{
    AM_TRACE(0x42fc20);

    uint32_t shift = (uint32_t)grid->shift & 0x1fu;
    uint32_t row_shift = (uint32_t)grid->row_shift & 0x1fu;
    int32_t cell_y = (int32_t)((uint32_t)((int32_t)pt->y >> shift) << row_shift);
    int32_t cell_x = (int32_t)pt->x >> shift;
    struct GridCellLink *link = grid->cell_list_heads[cell_y + cell_x];

    while (link != NULL) {
        struct ObjE4 *obj = link->owner;
        if ((obj->flags_linked_0x2 & 1u) != 0) {
            struct Obj42ff20 *item = (struct Obj42ff20 *)(uintptr_t)obj->field_0x00c;
            if (item != NULL) {
                uint32_t hit;
                if (g_610188 != 0) {
                    typedef uint32_t (AM_FASTCALL *rect_hit_fn_t)(void *, void *);
                    hit = ((rect_hit_fn_t)Rect_ContainsPoint16)(&obj->rect_left, pt);
                } else {
                    hit = Grid_ObjectHitTestPoint(obj, pt);
                }
                if (hit != 0) {
                    item->field_0x060 = head;
                    head = item;
                }
            }
        }
        link = link->next;
    }

    return head;
}

/* 0x42fca0 */
int32_t ObjUntyped::Grid_CollectHitsAtPoint(void)
{
    int16_t * point = (int16_t *)this;
    int32_t head;

    AM_TRACE(0x42fca0);
    g_610188 = 0;
    head = (int)(Grid_ChainHitsInCellAtPoint((struct tagPOINTS *)(point), (struct CellGrid *)(a_4e3568), 0));
    head = (int)(Grid_ChainHitsInCellAtPoint((struct tagPOINTS *)(point), (struct CellGrid *)(a_4e3590), (struct Obj42ff20 *)(head)));
    return (int)(Grid_ChainHitsInCellAtPoint((struct tagPOINTS *)(point), (struct CellGrid *)(a_4e357c), (struct Obj42ff20 *)(head)));
}

/* 0x42fce0 */
uint32_t ObjUntyped::Grid_ChainHitsAtPoint_42fce0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42fce0);
    uint32_t eax;
    uint32_t esi = arg_1;

    g_610188 = 1;

    eax = (unsigned int)(Grid_ChainHitsInCellAtPoint((struct tagPOINTS *)((void *)esi), (struct CellGrid *)((int32_t)a_4e3568), 0));

    eax = (unsigned int)(Grid_ChainHitsInCellAtPoint((struct tagPOINTS *)((void *)esi), (struct CellGrid *)((int32_t)a_4e3590), (struct Obj42ff20 *)(eax)));

    Grid_ChainHitsInCellAtPoint((struct tagPOINTS *)((void *)esi), (struct CellGrid *)((int32_t)a_4e357c), (struct Obj42ff20 *)(eax));

    return eax;
}

/* 0x42fd20 */
uint32_t AM_FASTCALL Rect_Intersects_42fd20(uint32_t a, uint32_t b)
{
    AM_TRACE(0x42fd20);
    RECT out;
    uint32_t hit;

    hit = Rect_Intersect((const RECT *)a, (const RECT *)b, &out);
    return hit != 0 ? 0x100 : 0;
}

/* 0x42fd40 */
struct Obj42ff20 * AM_FASTCALL Grid_FindOverlapsInRect_42fd40(const struct tagRECT *rect, struct CellGrid *grid, struct Obj42ff20 *head)
{
    RECT clip_rect;
    int32_t shift;
    int32_t x_start, y_start, x_end, y_end;
    int32_t row_shift, row_advance;
    uint32_t start_idx;
    struct GridCellLink **cell_ptr;
    int32_t y;

    AM_TRACE(0x42fd40);
    shift = grid->shift;
    if (Rect_Intersect((const RECT *)a_4e2fc4, rect, &clip_rect) == 0)
        return NULL;

    y_end = (int32_t)clip_rect.bottom >> (shift & 0x1f);
    y_start = (int32_t)clip_rect.top >> (shift & 0x1f);
    x_start = (int32_t)clip_rect.left >> (shift & 0x1f);
    x_end = (int32_t)clip_rect.right >> (shift & 0x1f);

    row_shift = grid->row_shift;
    start_idx = ((uint32_t)y_start << (row_shift & 0x1f)) + (uint32_t)x_start;
    cell_ptr = grid->cell_list_heads + (int32_t)start_idx;
    row_advance = (int32_t)((uint32_t)x_start + (uint32_t)grid->row_width - (uint32_t)x_end - 1u);

    for (y = y_start; y <= y_end; y++) {
        int32_t x;
        for (x = x_start; x <= x_end; x++) {
            struct GridCellLink *link = *cell_ptr++;
            while (link != NULL) {
                struct ObjE4 *e4 = link->owner;
                if ((e4->field_0x020 >> (shift & 0x1f)) >= y || y <= y_start) {
                    int32_t obj_left = e4->rect_left;
                    if ((obj_left >> (shift & 0x1f)) >= x || x <= x_start) {
                        struct ObjE4Image *img = e4->current_image;
                        if (img != NULL) {
                            uint16_t flags = img->flag_bits;
                            int32_t overlap;
                            if ((flags & 0x20) != 0) {
                                RECT obj_rect;
                                obj_rect.left = (int32_t)((uint32_t)img->left + (uint32_t)obj_left);
                                obj_rect.top = (int32_t)((uint32_t)img->top + (uint32_t)e4->field_0x020);
                                obj_rect.right = (int32_t)((uint32_t)img->right + (uint32_t)e4->rect_left);
                                obj_rect.bottom = (int32_t)((uint32_t)img->bottom + (uint32_t)e4->field_0x020);
                                overlap = (int32_t)Rect_Intersects_42fd20((uint32_t)(uintptr_t)&obj_rect,
                                                             (uint32_t)(uintptr_t)&clip_rect);
                            } else if (img->mask != NULL || (flags & 0x80) != 0) {
                                overlap = (int32_t)Rect_Intersects_42fd20((uint32_t)(uintptr_t)&e4->rect_left,
                                                             (uint32_t)(uintptr_t)&clip_rect);
                            } else {
                                overlap = 0;
                            }
                            if (overlap > 0) {
                                struct Obj42ff20 *obj = (struct Obj42ff20 *)(uintptr_t)e4->field_0x00c;
                                if (obj != NULL) {
                                    obj->overlap_scale = (int16_t)overlap;
                                    obj->field_0x060 = head;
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
uint32_t ObjUntyped::Grids_FindOverlapsInRectAllThree_42ff20(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42ff20);
    int32_t r1 = (int)(Grid_FindOverlapsInRect_42fd40((const struct tagRECT *)(arg_1), (struct CellGrid *)(a_4e3590), 0));
    int32_t r2 = (int)(Grid_FindOverlapsInRect_42fd40((const struct tagRECT *)(arg_1), (struct CellGrid *)(a_4e357c), (struct Obj42ff20 *)(r1)));
    return (uint32_t)Grid_FindOverlapsInRect_42fd40((const struct tagRECT *)(arg_1), (struct CellGrid *)(a_4e3568), (struct Obj42ff20 *)(r2));
}
