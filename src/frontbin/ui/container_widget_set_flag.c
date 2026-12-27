#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/container_widget_set_flag.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *image_widget_construct();
extern void *frame_widget_construct();
/* --- end of declarations from other files --- */

extern void container_widget_set_flag(struct GuiSpriteElement *p, s32, s32);
extern void container_widget_set_child_area(struct GuiContainerElement *, f32, f32, f32, f32);

/* declarations of 3ED988.c's earlier functions */
extern s32 gui_element_test_flags();
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern f32 gui_screen_width;
extern f32 gui_screen_height;
void **gui_manager_pool(s32 *, s32);
extern s32 gui_element_test_flags(void *p, s32 mask);
extern void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern s32 gui_element_is_kind_front(s32 p, s32 k);
extern s32 gui_element_update_if_visible(struct GuiElement *a, s32 b);
extern void gui_element_center_on_if_visible(struct GuiElement *a, s32 b);
extern void gui_element_draw_if_visible(void *arg0, s32 arg1);
extern void gui_element_apply_rect_stub(void *a, f32 *b);
extern void gui_set_scissor_front(f32 a, f32 b, f32 c, f32 d);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ u8 unk_4C;
} ContainerWidgetSetFlagChildren;


/* localdecomp:start func_003EE160 */
/* Sets or clears the mask bits in the container widget's own flag byte (in its child block). */
void container_widget_set_flag(struct GuiSpriteElement *widget, s32 mask, s32 set) {
    if (set != 0) {
        *((u8 *)widget->children + 0x4C) |= mask;
    } else {
        *((u8 *)widget->children + 0x4C) &= ~mask;
    }
}
/* localdecomp:end func_003EE160 */

/* localdecomp:start func_003EE190 */
/* Returns whether any of the mask bits are set in the container widget's flag byte. */
s32 container_widget_test_flag(struct GuiSpriteElement *widget, s32 mask) {
    ContainerWidgetSetFlagChildren *children = (void *)widget->children;
    return (children->unk_4C & mask) != 0;
}
/* localdecomp:end func_003EE190 */

extern s32 mem_set(void *, s32, s32);
/* localdecomp:start func_003EE1A8 */
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
/* Computes a container widget's rectangle (left, top, right, bottom) inside parent_rect: the
   position is a fraction of the parent, the size is taken as is. With use_alignment set the
   widget's alignment bits say which edge the position refers to, else it is the center; with a
   drop shadow (flag 0x40) the rectangle grows to cover the shadow. */
void container_widget_get_bounds(WidgetPlacement *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment)
{
    f32 vertical_scale = 2.0f;
    f32 vertical_anchor = 0.0f;
    f32 horizontal_scale = 2.0f;
    f32 horizontal_anchor = 0.0f;
    s32 horizontal, vertical;
    f32 shadow_bounds[4];
    f32 x, y, height, dx, dy;
    if (use_alignment) do {
        horizontal = 0;
        vertical = 0;
        gui_element_get_alignment_front(widget, &horizontal, &vertical);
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
    x = widget->unk_10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = widget->unk_14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    /* BUG: the sign of the horizontal anchor is wrong, so 1 puts the right edge at the position and 2 the left one. All other
       widgets, and the vertical direction here, do it the other way round. */
    bounds[0] = x - widget->width * ((horizontal_anchor + 1.0f) / horizontal_scale);
    height = widget->height;
    bounds[1] = (y - height / vertical_scale) + (vertical_anchor * height) / vertical_scale;
    bounds[2] = bounds[0] + widget->width;
    bounds[3] = bounds[1] + widget->height;
    if (gui_element_test_flags(widget, 0x40)) {
        dx = widget->shadow_dx;
        dy = widget->shadow_dy;
        mem_set(shadow_bounds, 0, 16);
        *(WidgetRectCopy *)shadow_bounds = *(WidgetRectCopy *)bounds;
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
/* localdecomp:end func_003EE1A8 */
TEXT_PADDING(2);

/* localdecomp:start func_003EE408 */
/* Sets the part of the container that its children are laid out in, as fractions of the
   container's rectangle. */
void container_widget_set_child_area(struct GuiContainerElement *widget, f32 left, f32 right, f32 top, f32 bottom) {
    ((struct ContainerWidgetSetChildAreaRecord *)widget->children)->unk_50 = left;
    ((struct ContainerWidgetSetChildAreaRecord *)widget->children)->unk_58 = right;
    ((struct ContainerWidgetSetChildAreaRecord *)widget->children)->top = top;
    ((struct ContainerWidgetSetChildAreaRecord *)widget->children)->bottom = bottom;
}
/* localdecomp:end func_003EE408 */

typedef struct ContainerDrawWidget O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} WidgetBoundsVtable;
typedef struct ContainerDrawWidget { u8 unk_00[8]; WidgetBoundsVtable *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } ContainerDrawWidget;
extern void gui_element_apply_rect_stub();
extern void gui_set_scissor_front(f32, f32, f32, f32);
/* localdecomp:start func_003EE430 */
extern s32 container_widget_test_flag();
/* Draws a container widget: every child in turn. With container flag 1 set, drawing is scissored
   to the container's rectangle and the full screen is restored afterwards. */
void container_widget_draw(ContainerDrawWidget *widget, s32 parent_rect) {
    f32 bounds[4];
    s32 i;
    widget->unk_08->unk_20(widget, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(widget, bounds);
    if (container_widget_test_flag(widget, 1)) {
        gui_set_scissor_front(bounds[0], bounds[1], bounds[2], bounds[3]);
    }
    for (i = 0; i < widget->unk_2C->n; i++) {
        gui_element_draw_if_visible(((s32 **)widget->unk_2C)[i], parent_rect);
    }
    if (container_widget_test_flag(widget, 1)) {
        gui_set_scissor_front(0.0f, 0.0f, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_003EE430 */

/* localdecomp:start func_003EE518 */
extern s32 gui_element_update_if_visible();
/* Updates a container widget. It works out the child area inside rect and passes it to the
   layout object if there is one; otherwise each child is updated with rect itself. Returns 1. */
s32 container_widget_update(ContainerWidget *widget, f32 *rect) {
    WidgetRectCopy child_rect;
    ContainerData *children;
    f32 dx, dy;
    s32 i;
    children = widget->children;
    child_rect = *(WidgetRectCopy *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&child_rect)[0] = dx * children->unk_50 + rect[0];
    ((f32 *)&child_rect)[1] = dy * children->unk_54 + rect[1];
    ((f32 *)&child_rect)[2] = dx * children->unk_58 + rect[0];
    ((f32 *)&child_rect)[3] = dy * children->unk_5C + rect[1];
    if (children->unk_44 != 0) {
        ((s32 (*)())(children->unk_44->vt[0x14 / 4]))(children->unk_44, &child_rect, children);
    } else {
        for (i = 0; i < widget->children->n; i++) {
            gui_element_update_if_visible(((s32 **)widget->children)[i], rect);
        }
    }
    return 1;
}
/* localdecomp:end func_003EE518 */

/* localdecomp:start func_003EE630 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ ContainerWidgetSetFlagView *children;
} O_3E90C8;
extern void gui_element_center_on_if_visible();
/* Passes rect on to each child of a container through the child's second per-frame method
   (vtable +0x18). A child area is computed but not used. */
void container_widget_center_on(O_3E90C8 *widget, f32 *rect) {
    WidgetRectCopy child_rect;
    ContainerWidgetSetFlagView *children;
    f32 dx, dy;
    s32 i;
    children = widget->children;
    child_rect = *(WidgetRectCopy *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&child_rect)[0] = dx * children->unk_50 + rect[0];
    ((f32 *)&child_rect)[1] = dy * children->unk_54 + rect[1];
    ((f32 *)&child_rect)[2] = dx * children->unk_58 + rect[0];
    ((f32 *)&child_rect)[3] = dy * children->unk_5C + rect[1];
    for (i = 0; i < widget->children->n; i++) {
        gui_element_center_on_if_visible(((s32 **)widget->children)[i], rect);
    }
}
/* localdecomp:end func_003EE630 */

/* localdecomp:start func_003EE720 */
/* Returns 7, the type id of the container widget. */
s32 container_widget_get_type(void) {
    return 7;
}
/* localdecomp:end func_003EE720 */

/* localdecomp:start func_003EE728 */
/* Returns whether the container widget is of type id k: its own id 7, or one its base class
   accepts. */
s32 container_widget_is_a(s32 widget, s32 type_id) {
    if (type_id == 7) {
        return 1;
    }
    return gui_element_is_kind_front(widget, type_id);
}
/* localdecomp:end func_003EE728 */

LINKER_REMNANT("asm/remnants", func_003EE758);

/* localdecomp:start func_003EE760 */
extern void gui_element_init(void);
extern unsigned char frame_widget_vtable[];

/* Constructs a frame widget (a rectangular border) over the base widget: blue color, size 0.5 by
   0.5, bars 0.01 thick and no update callback. Returns object. */
void *frame_widget_construct(struct GuiFrameElement *widget) {
    /* FAKEMATCH: register pins; plain C leaves the vtable in $v0 and the result move after its store (every plain wording tried gave 4-6 differences) */
    register float half __asm__("$f0");
    register float small __asm__("$f1");
    register void *vtable __asm__("$4");
    register void *result __asm__("$2");
    register int color __asm__("$3");

    gui_element_init();
    half = 0.5f;
    vtable = frame_widget_vtable;
    small = 0.01f;
    color = 0x80F00000;
    result = widget;
    /* FAKEMATCH: empty asm barrier; keeps the result move before the vtable store */
    __asm__ volatile("" : "+r"(result));
    widget->methods = vtable;
    widget->colour = color;
    widget->width = half;
    widget->bar_width = small;
    widget->height = half;
    widget->bar_height = small;
    widget->children = 0;
    /* FAKEMATCH: empty asm barrier; keeps object live in $s0 to the end */
    __asm__ volatile("" : "+r"(widget));
    return result;
}
/* localdecomp:end func_003EE760 */

/* localdecomp:start func_003EE7C8 */
__asm__(".extern D_001D9730_g, 4");
extern s32 gui_outline_class_id;
extern s32 gui_element_is_kind_front(s32, s32);
/* Returns whether the frame widget is of type id k: its own id, or one its base class accepts. */
s32 frame_widget_is_a(s32 widget, s32 type_id) {
    if (type_id != gui_outline_class_id) return gui_element_is_kind_front(widget, type_id);
    return 1;
}
/* localdecomp:end func_003EE7C8 */

/* localdecomp:start func_003EE7F8 */
/* Returns the type id of the frame widget. */
s32 frame_widget_get_type(void) { return gui_outline_class_id; }
/* localdecomp:end func_003EE7F8 */

/* localdecomp:start func_003EE800 */
/* Moves the frame widget's position to the center of rect (left, top, right, bottom). */
void frame_widget_center_on(struct GuiElement *widget, f32 *rect) {
    widget->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    widget->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EE800 */

/* localdecomp:start func_003EE840 */
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 c1;
    /* 0x08 */ u32 c2;
    /* 0x0C */ u32 c3;
} FrameCornerColors;     /* one colour per corner */
typedef struct FrameWidget FrameWidget;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*rect)(FrameWidget *, s32, f32 *, s32);
} FrameWidgetVtable;
struct FrameWidget {
    u8 unk_00[8];
    FrameWidgetVtable *vt;
    u8 unk_0C[4];
    f32 mid_x, mid_y;               /* 0x10: the bars stop at the centre */
    u8 unk_18[8];
    f32 shadow_dx, shadow_dy;       /* 0x20 */
    u32 shadow_color;               /* 0x28 */
    u8 unk_2C[4];
    u32 color;                      /* 0x30 */
    f32 width, height;              /* 0x34: the bars' thickness */
};
extern void gui_element_apply_rect_stub(void *, f32 *);
extern void clamp_f32_in_place(f32 *p, f32 lo, f32 hi);
extern f32 gui_screen_width __attribute__((section(".rodata")));
extern f32 gui_screen_height __attribute__((section(".rodata")));
/* `draw_gradient_rect` with its last parameter as the by-value colours it is (EABI passes them by reference) */
extern void draw_gradient_rect(s32, s32, s32, s32, unsigned long, FrameCornerColors);

/* Returns a four-corner color set with every corner set to c. */
static __inline__ FrameCornerColors colors_003EE840(u32 color) {
    return (FrameCornerColors){ color, color, color, color };
}

/* Draws a rectangle given in screen fractions, with one color per corner. */
static __inline__ void fill_003EE840(FrameCornerColors colors, f32 x0, f32 y0, f32 x1, f32 y1) {
    draw_gradient_rect((s32)(x0 * gui_screen_width), (s32)(y0 * gui_screen_height),
                           (s32)(x1 * gui_screen_width), (s32)(y1 * gui_screen_height), 0, colors);
}

/* Draws a frame widget as four bars (left, right, top, bottom) along the edges of its rectangle.
   No bar reaches past the widget's position, and with flag 0x40 each bar first gets a drop
   shadow. */
void frame_widget_draw(FrameWidget *widget, s32 parent_rect) {
    f32 bounds[4];

    widget->vt->rect(widget, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(widget, bounds);
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1] + widget->height;
        f32 x1 = x0 + widget->width;
        f32 y1 = bounds[3] - widget->height;
        clamp_f32_in_place(&y0, bounds[1], widget->mid_y);
        clamp_f32_in_place(&x1, bounds[0], widget->mid_x);
        clamp_f32_in_place(&y1, widget->mid_y, bounds[3]);
        if (gui_element_test_flags(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((FrameCornerColors){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[2] - widget->width;
        f32 y0 = bounds[1] + widget->height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3] - widget->height;
        clamp_f32_in_place(&y0, bounds[1], widget->mid_y);
        clamp_f32_in_place(&x0, widget->mid_x, bounds[2]);
        clamp_f32_in_place(&y1, widget->mid_y, bounds[3]);
        if (gui_element_test_flags(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((FrameCornerColors){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1];
        f32 x1 = bounds[2];
        f32 y1 = y0 + widget->height;
        clamp_f32_in_place(&y1, y0, widget->mid_y);
        if (gui_element_test_flags(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((FrameCornerColors){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[3] - widget->height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3];
        clamp_f32_in_place(&y0, widget->mid_y, bounds[3]);
        if (gui_element_test_flags(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((FrameCornerColors){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
}
/* localdecomp:end func_003EE840 */

/* localdecomp:start func_003EEE20 */
/* Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


/* Computes a frame widget's rectangle inside parent_rect from its position, size and alignment,
   growing it to cover the drop shadow if flag 0x40 is set. */
void frame_widget_get_bounds(WidgetPlacement *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
    f32 divisor_y = 2.0f;
    f32 anchor_y = 0.0f;
    f32 divisor_x = 2.0f;
    f32 anchor_x = 0.0f;
    f32 shadow_bounds[4];
    f32 x, y, height, shadow_dx, shadow_dy;
    s32 align_x, align_y;
    if (use_alignment) do {
        align_x = 0;
        align_y = 0;
        gui_element_get_alignment_front(widget, &align_x, &align_y);
        if (align_x != 3) {
            if (align_x == 1) {
                anchor_x = 1.0f;
            } else {
                divisor_x = 2.0f;
                anchor_x = -1.0f;
            }
        }
        if (align_y != 3) {
            if (align_y == 2) {
                divisor_y = 2.0f;
                anchor_y = -1.0f;
            } else {
                divisor_y = 2.0f;
                anchor_y = 1.0f;
            }
        }
    } while (0);
    x = widget->unk_10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = widget->unk_14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    bounds[0] = (x - widget->width / divisor_x) + (anchor_x * widget->width) / divisor_x;
    height = widget->height;
    bounds[1] = (y - height / divisor_y) + (anchor_y * height) / divisor_y;
    bounds[2] = bounds[0] + widget->width;
    bounds[3] = bounds[1] + widget->height;
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->shadow_dx;
        shadow_dy = widget->shadow_dy;
        mem_set(shadow_bounds, 0, 0x10);
        *(WidgetRectCopy *)shadow_bounds = *(WidgetRectCopy *)bounds;
        shadow_bounds[0] += shadow_dx;
        shadow_bounds[2] += shadow_dx;
        shadow_bounds[1] += shadow_dy;
        shadow_bounds[3] += shadow_dy;
        bounds[0] = (shadow_bounds[0] < bounds[0]) ? shadow_bounds[0] : bounds[0];
        bounds[2] = (bounds[2] < shadow_bounds[2]) ? shadow_bounds[2] : bounds[2];
        bounds[3] = (bounds[3] < shadow_bounds[3]) ? shadow_bounds[3] : bounds[3];
        bounds[1] = (shadow_bounds[1] < bounds[1]) ? shadow_bounds[1] : bounds[1];
    }
}
/* localdecomp:end func_003EEE20 */

/* localdecomp:start func_003EF080 */
/* Updates a frame widget: calls its callback, if it has one, with a. Returns 0. */
s32 frame_widget_update(void *widget, s32 arg) {
    void (*callback)(s32) = (void (*)(s32)) ((struct GuiFrameElement *) widget)->children;
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003EF080 */

LINKER_REMNANT("asm/remnants", func_003EF0B0);

/* localdecomp:start func_003EF0B8 */
extern s32 operator_delete();
/* Destroys a frame widget: restores the root vtable and frees it if bit 0 of f is set. */
void frame_widget_destroy(struct BarWidgetDestroyRecord *widget, s32 flags) {
    widget->block_8 = gui_object_vtable;
    if (flags & 1) operator_delete(widget);
}
/* localdecomp:end func_003EF0B8 */

LINKER_REMNANT("asm/remnants", func_003EF0E8);

/* localdecomp:start func_003EF110 */
extern void image_widget_set_image();
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern void gui_element_init_003EF110(void);
extern u8 image_widget_vtable[];
/* Constructs an image widget over the base widget: no image or loader, white corner colors in
   one set and blue in the one set by the color setter, size 0.5 by 0.5 and a fade of 10 frames.
   Returns arg0. */
void *image_widget_construct(struct GuiSpriteElement *widget)
{
  void **widget_ref;
  gui_element_init_003EF110();
  widget->children = 0;
  widget->methods = image_widget_vtable;
  widget->unk_30 = 0;
  widget->colours[0] = 0x80808080;
  widget->colours[1] = 0x80808080;
  widget->colours[2] = 0x80808080;
  widget->colours[3] = 0x80808080;
  image_widget_set_colors(widget, 0x80F00000, 0x80F00000, 0x80F00000, 0x80F00000);
  widget->loader = 0;
  widget->width = 0.5f;
  widget->height = 0.5f;
  image_widget_set_image(widget, 0);
  widget_ref = &widget;
  ((struct GuiSpriteElement *) (*widget_ref))->fade_frames = 0xA;
  ((struct GuiSpriteElement *) (*widget_ref))->unk_4A = 0;
  ((struct GuiSpriteElement *) (*widget_ref))->on_update = 0;
  ((struct GuiSpriteElement *) (*widget_ref))->fade_state = 0;
  ((struct GuiSpriteElement *) (*widget_ref))->fade_step = 0;
  return *widget_ref;
}
/* localdecomp:end func_003EF110 */
