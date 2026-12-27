#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void container_widget_set_flag(struct GuiContainerElement *p, s32, s32);
extern void container_widget_set_child_area(struct GuiContainerElement *, f32, f32, f32, f32);

/* declarations of 3EE290.c's earlier functions */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ u8 unk_4C;
} ContainerWidgetSetFlagBlock;


/* localdecomp:start func_003EE518 */
/* Sets or clears the bits of mask in the container's own option byte (+0x4C of its block). Bit 0
   makes the draw clip the children. */
void container_widget_set_flag(struct GuiContainerElement *container, s32 mask, s32 set) {
    if (set != 0) {
        *((u8 *)container->children + 0x4C) |= mask;
    } else {
        *((u8 *)container->children + 0x4C) &= ~mask;
    }
}
/* localdecomp:end func_003EE518 */

/* localdecomp:start func_003EE548 */
/* Returns 1 if the container's option byte has any of the bits in the mask. */
s32 container_widget_test_flag(struct GuiContainerElement *container, s32 mask) {
    ContainerWidgetSetFlagBlock *block = container->children;
    return (block->unk_4C & mask) != 0;
}
/* localdecomp:end func_003EE548 */

typedef struct {
    /* 0x00 */ u8 b[16];
} GuiContainerBoundsCopy;
extern s32 mem_set(void *, s32, s32);
/* localdecomp:start func_003EE560 */
/* Works out a container's rectangle from its position (a fraction of the parent rectangle), size
   and, when align is set, alignment; with flag 0x40 the rectangle is widened to take in the drop
   shadow. */
void container_widget_get_bounds(WidgetPlacement *element, f32 *parent_rect, f32 *bounds, s32 align)
{
    extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
    extern s32 gui_element_test_flags(void *, s32);
    extern s32 mem_set(void *, s32, s32);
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
    x = element->unk_10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = element->unk_14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    /* BUG: the sign of the horizontal anchor is wrong, so 1 puts the right edge at the position and 2 the left one. All other
       widgets, and the vertical direction here, do it the other way round. */
    bounds[0] = x - element->width * ((horizontal_anchor + 1.0f) / horizontal_scale);
    height = element->height;
    bounds[1] = (y - height / vertical_scale) + (vertical_anchor * height) / vertical_scale;
    bounds[2] = bounds[0] + element->width;
    bounds[3] = bounds[1] + element->height;
    if (gui_element_test_flags(element, 0x40)) {
        dx = element->shadow_dx;
        dy = element->shadow_dy;
        mem_set(shadow_bounds, 0, 16);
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
void container_widget_set_child_area(struct GuiContainerElement *container, f32 left, f32 right, f32 top, f32 bottom) {
    ((struct ContainerWidgetSetChildAreaRecord *)container->children)->unk_50 = left;
    ((struct ContainerWidgetSetChildAreaRecord *)container->children)->unk_58 = right;
    ((struct ContainerWidgetSetChildAreaRecord *)container->children)->top = top;
    ((struct ContainerWidgetSetChildAreaRecord *)container->children)->bottom = bottom;
}
/* localdecomp:end func_003EE7C0 */

/* localdecomp:start func_003EE7E8 */
typedef struct ContainerDrawWidget O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} WidgetBoundsVtable;
typedef struct ContainerDrawWidget { u8 unk_00[8]; WidgetBoundsVtable *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } ContainerDrawWidget;
extern void gui_element_apply_rect_stub();
extern s32 container_widget_test_flag();
extern void gui_set_scissor_front(f32, f32, f32, f32);
extern void gui_element_draw_if_visible();
/* Draws a container: draws each child within the parent rectangle, scissored to the container's
   own rectangle when option bit 0 is set. */
void container_widget_draw(ContainerDrawWidget *container, s32 parent_rect) {
    f32 bounds[4];
    s32 i;
    container->unk_08->unk_20(container, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(container, bounds);
    if (container_widget_test_flag(container, 1)) {
        gui_set_scissor_front(bounds[0], bounds[1], bounds[2], bounds[3]);
    }
    for (i = 0; i < container->unk_2C->n; i++) {
        gui_element_draw_if_visible(((s32 **)container->unk_2C)[i], parent_rect);
    }
    if (container_widget_test_flag(container, 1)) {
        gui_set_scissor_front(0.0f, 0.0f, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_003EE7E8 */

/* localdecomp:start func_003EE8D0 */
extern s32 gui_element_update_if_visible();
/*
 * Takes the container's inner rectangle of rect and hands it to the object of the child block
 * (probably a layout); with no such object, calls each child's vtable +0x14 method with rect
 * itself. Returns 1.
 */
s32 container_widget_update(ContainerWidget *container, f32 *rect) {
    GuiContainerBoundsCopy inner_rect;
    ContainerData *block;
    f32 dx, dy;
    s32 i;
    block = container->children;
    inner_rect = *(GuiContainerBoundsCopy *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&inner_rect)[0] = dx * block->unk_50 + rect[0];
    ((f32 *)&inner_rect)[1] = dy * block->unk_54 + rect[1];
    ((f32 *)&inner_rect)[2] = dx * block->unk_58 + rect[0];
    ((f32 *)&inner_rect)[3] = dy * block->unk_5C + rect[1];
    if (block->unk_44 != 0) {
        ((s32 (*)())(block->unk_44->vt[0x14 / 4]))(block->unk_44, &inner_rect, block);
    } else {
        for (i = 0; i < container->children->n; i++) {
            gui_element_update_if_visible(((s32 **)container->children)[i], rect);
        }
    }
    return 1;
}
/* localdecomp:end func_003EE8D0 */

/* localdecomp:start func_003EE9E8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ ContainerWidgetSetFlagView *children;
} O_3E90C8;
extern void gui_element_center_on_if_visible();
/* Calls every child's vtable +0x18 method with rect. The inner rectangle it also computes is not
   used. */
void container_widget_center_on(O_3E90C8 *container, f32 *rect) {
    GuiContainerBoundsCopy inner_rect;
    ContainerWidgetSetFlagView *block;
    f32 dx, dy;
    s32 i;
    block = container->children;
    inner_rect = *(GuiContainerBoundsCopy *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&inner_rect)[0] = dx * block->unk_50 + rect[0];
    ((f32 *)&inner_rect)[1] = dy * block->unk_54 + rect[1];
    ((f32 *)&inner_rect)[2] = dx * block->unk_58 + rect[0];
    ((f32 *)&inner_rect)[3] = dy * block->unk_5C + rect[1];
    for (i = 0; i < container->children->n; i++) {
        gui_element_center_on_if_visible(((s32 **)container->children)[i], rect);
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
