#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/container_widget_set_flag.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void container_widget_set_flag(void *p, s32, s32);
extern void container_widget_set_child_area(u8 *, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_outline_type_id;
extern s32 gui_element_test_flags(void *, s32);

/* localdecomp:start func_003EE518 */
/* Sets or clears the bits of mask in the container's own option byte (+0x4C of its block). Bit 0
   makes the draw clip the children. */
void container_widget_set_flag(void *container, s32 mask, s32 set) {
    if (set != 0) {
        *(*(u8 **)((u8 *)container + 0x2C) + 0x4C) |= mask;
    } else {
        *(*(u8 **)((u8 *)container + 0x2C) + 0x4C) &= ~mask;
    }
}
/* localdecomp:end func_003EE518 */

/* localdecomp:start func_003EE548 */
/* Returns 1 if the container's option byte has any of the bits in the mask. */
s32 container_widget_test_flag(void *container, s32 mask) {
    void *block = *(void **)((u8 *)container + 0x2c);
    return (*(u8 *)((u8 *)block + 0x4c) & mask) != 0;
}
/* localdecomp:end func_003EE548 */

typedef struct { u8 b[16]; } GuiContainerBoundsCopy;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } WidgetPlacement;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EE560 */
/* Works out a container's rectangle from its position (a fraction of the parent rectangle), size
   and, when align is set, alignment; with flag 0x40 the rectangle is widened to take in the drop
   shadow. */
void container_widget_get_bounds(WidgetPlacement *element, f32 *parent_rect, f32 *bounds, s32 align)
{
    extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
    extern s32 gui_element_test_flags(void *, s32);
    extern s32 func_0011A264(void *, s32, s32);
    f32 vertical_scale = 2.0f;
    f32 vertical_anchor = 0.0f;
    f32 horizontal_scale = 2.0f;
    f32 horizontal_anchor = 0.0f;
    s32 horizontal, vertical;
    f32 shadow_bounds[4];
    f32 x, y, height, dx, dy;
    if (align) do {
        horizontal = 0;
        vertical = 0;
        gui_element_get_alignment_front(element, &horizontal, &vertical);
        if (horizontal != 3) {
            if (horizontal == 1) {
                horizontal_anchor = 1.0f;
            } else {
                horizontal_scale = 2.0f;
                horizontal_anchor = -1.0f;
            }
        }
        if (vertical != 3) {
            if (vertical == 2) {
                vertical_scale = 2.0f;
                vertical_anchor = -1.0f;
            } else {
                vertical_scale = 2.0f;
                vertical_anchor = 1.0f;
            }
        }
    } while (0);
    x = element->f10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = element->f14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    bounds[0] = x - element->f18 * ((horizontal_anchor + 1.0f) / horizontal_scale);
    height = element->f1C;
    bounds[1] = (y - height / vertical_scale) + (vertical_anchor * height) / vertical_scale;
    bounds[2] = bounds[0] + element->f18;
    bounds[3] = bounds[1] + element->f1C;
    if (gui_element_test_flags(element, 0x40)) {
        dx = element->f20;
        dy = element->f24;
        func_0011A264(shadow_bounds, 0, 16);
        *(GuiContainerBoundsCopy *)shadow_bounds = *(GuiContainerBoundsCopy *)bounds;
        shadow_bounds[0] += dx;
        shadow_bounds[2] += dx;
        shadow_bounds[1] += dy;
        shadow_bounds[3] += dy;
        bounds[0] = shadow_bounds[0] < bounds[0] ? shadow_bounds[0] : bounds[0];
        bounds[2] = bounds[2] < shadow_bounds[2] ? shadow_bounds[2] : bounds[2];
        bounds[3] = bounds[3] < shadow_bounds[3] ? shadow_bounds[3] : bounds[3];
        bounds[1] = shadow_bounds[1] < bounds[1] ? shadow_bounds[1] : bounds[1];
    }
}
/* localdecomp:end func_003EE560 */
TEXT_PADDING(2);

/* localdecomp:start func_003EE7C0 */
/* Sets a container's inner rectangle, as fractions of its parent: left, right, top, bottom. */
void container_widget_set_child_area(u8 *container, f32 left, f32 right, f32 top, f32 bottom) {
    *(f32 *)(*(u8 **)(container + 0x2C) + 0x50) = left;
    *(f32 *)(*(u8 **)(container + 0x2C) + 0x58) = right;
    *(f32 *)(*(u8 **)(container + 0x2C) + 0x54) = top;
    *(f32 *)(*(u8 **)(container + 0x2C) + 0x5C) = bottom;
}
/* localdecomp:end func_003EE7C0 */

/* localdecomp:start func_003EE7E8 */
typedef struct ContainerDrawWidget O_3E8EC8F;
typedef struct { u8 p0[0x20]; void (*f20)(O_3E8EC8F *, s32, f32 *, s32); } WidgetBoundsVtable;
typedef struct { s32 *tbl[1]; } L_3E8EC8;
typedef struct { u8 p0[0x48]; s32 f48; } L2_3E8EC8;
typedef struct ContainerDrawWidget { u8 p0[8]; WidgetBoundsVtable *f8; u8 pC[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *f2C; } ContainerDrawWidget;
extern void gui_element_apply_rect_stub();
extern s32 container_widget_test_flag();
extern void gui_set_scissor_front(f32, f32, f32, f32);
extern void gui_element_draw_if_visible();
/* Draws a container: draws each child within the parent rectangle, scissored to the container's
   own rectangle when option bit 0 is set. */
void container_widget_draw(ContainerDrawWidget *container, s32 parent_rect) {
    f32 bounds[4];
    s32 i;
    container->f8->f20(container, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(container, bounds);
    if (container_widget_test_flag(container, 1)) {
        gui_set_scissor_front(bounds[0], bounds[1], bounds[2], bounds[3]);
    }
    for (i = 0; i < container->f2C->n; i++) {
        gui_element_draw_if_visible(((s32 **)container->f2C)[i], parent_rect);
    }
    if (container_widget_test_flag(container, 1)) {
        gui_set_scissor_front(0.0f, 0.0f, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_003EE7E8 */

/* localdecomp:start func_003EE8D0 */
typedef struct { u8 b[16]; } GuiContainerInnerRect;
typedef struct { u8 p0[8]; s32 (**vt)(); } ContainerLayout;
typedef struct { s32 *e[1]; u8 p0[0x40]; ContainerLayout *f44; s32 n; s32 p1; f32 f50, f54, f58, f5C; } ContainerData;
typedef struct { u8 p0[0x2C]; ContainerData *f2C; } ContainerWidget;
extern s32 gui_element_update_if_visible();
/* Takes the container's inner rectangle of rect and hands it to the object at +0x44 of the child
   block (probably a layout); with no such object, calls each child's vtable +0x14 method with
   rect itself. Returns 1. */
s32 container_widget_update(ContainerWidget *container, f32 *rect) {
    GuiContainerInnerRect inner_rect;
    ContainerData *block;
    f32 dx, dy;
    s32 i;
    block = container->f2C;
    inner_rect = *(GuiContainerInnerRect *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&inner_rect)[0] = dx * block->f50 + rect[0];
    ((f32 *)&inner_rect)[1] = dy * block->f54 + rect[1];
    ((f32 *)&inner_rect)[2] = dx * block->f58 + rect[0];
    ((f32 *)&inner_rect)[3] = dy * block->f5C + rect[1];
    if (block->f44 != 0) {
        ((s32 (*)())(block->f44->vt[0x14 / 4]))(block->f44, &inner_rect, block);
    } else {
        for (i = 0; i < container->f2C->n; i++) {
            gui_element_update_if_visible(((s32 **)container->f2C)[i], rect);
        }
    }
    return 1;
}
/* localdecomp:end func_003EE8D0 */

/* localdecomp:start func_003EE9E8 */
typedef struct { u8 b[16]; } GuiContainerCenterRect;
typedef struct { s32 *e[1]; u8 p0[0x44]; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E90C8;
typedef struct { u8 p0[0x2C]; S_3E90C8 *f2C; } O_3E90C8;
extern void gui_element_center_on_if_visible();
/* Calls every child's vtable +0x18 method with rect. The inner rectangle it also computes is not
   used. */
void container_widget_center_on(O_3E90C8 *container, f32 *rect) {
    GuiContainerCenterRect inner_rect;
    S_3E90C8 *block;
    f32 dx, dy;
    s32 i;
    block = container->f2C;
    inner_rect = *(GuiContainerCenterRect *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&inner_rect)[0] = dx * block->f50 + rect[0];
    ((f32 *)&inner_rect)[1] = dy * block->f54 + rect[1];
    ((f32 *)&inner_rect)[2] = dx * block->f58 + rect[0];
    ((f32 *)&inner_rect)[3] = dy * block->f5C + rect[1];
    for (i = 0; i < container->f2C->n; i++) {
        gui_element_center_on_if_visible(((s32 **)container->f2C)[i], rect);
    }
}
/* localdecomp:end func_003EE9E8 */

/* localdecomp:start func_003EEAD8 */
/* Returns 7, the kind number of the container. */
s32 container_widget_get_type(void) {
    return 7;
}
/* localdecomp:end func_003EEAD8 */

/* localdecomp:start func_003EEAE0 */
/* Returns whether the object is of the given kind: 7 is the container; other numbers go to the
   plain element's test. */
s32 container_widget_is_a(s32 element, s32 kind) {
    if (kind == 7) {
        return 1;
    }
    return gui_element_is_kind_front(element, kind);
}
/* localdecomp:end func_003EEAE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EEB10);
