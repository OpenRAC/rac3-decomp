#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/container_widget_set_flag.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void *image_widget_construct();
extern void container_widget_set_flag(void *p, s32, s32);
extern void *frame_widget_construct();
extern void container_widget_set_child_area(u8 *, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3ED988.c's earlier functions */
extern void gui_element_set_position_front(void *, f32, f32);
typedef struct GuiElementVtable { u8 pad[0x14]; s32 (*fn)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; } GuiElement;
extern s32 gui_element_test_flags();
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } GuiElementCenterVtable;
typedef struct { u8 pad[8]; GuiElementCenterVtable *vt; } S_3E86C8;
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 *gui_manager_init();
void **gui_manager_pool(s32 *, s32);
extern s32 gui_element_test_flags(void *p, s32 mask);
extern void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern void gui_element_set_position_front(void *p, f32 x, f32 y);
extern s32 gui_element_is_kind_front(s32 p, s32 k);
extern s32 gui_element_update_if_visible(GuiElement *a, s32 b);
extern void gui_element_center_on_if_visible(S_3E86C8 *a, s32 b);
extern void gui_element_draw_if_visible(void *arg0, s32 arg1);
extern void gui_element_apply_rect_stub(void *a, f32 *b);
extern void gui_set_scissor_front(f32 a, f32 b, f32 c, f32 d);

/* localdecomp:start func_003EE160 */
/* Sets or clears the mask bits in the container widget's own flag byte (in its child block at
   +0x2C). */
void container_widget_set_flag(void *widget, s32 mask, s32 set) {
    if (set != 0) {
        *(*(u8 **)((u8 *)widget + 0x2C) + 0x4C) |= mask;
    } else {
        *(*(u8 **)((u8 *)widget + 0x2C) + 0x4C) &= ~mask;
    }
}
/* localdecomp:end func_003EE160 */

/* localdecomp:start func_003EE190 */
/* Returns whether any of the mask bits are set in the container widget's flag byte. */
s32 container_widget_test_flag(void *widget, s32 mask) {
    void *children = *(void **)((u8 *)widget + 0x2c);
    return (*(u8 *)((u8 *)children + 0x4c) & mask) != 0;
}
/* localdecomp:end func_003EE190 */

typedef struct { u8 b[16]; } B16_3E8C40;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } WidgetPlacement;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EE1A8 */
/* log: from boot_elf's func_003EE560 (its twin), callees renamed, body externs moved to file scope */
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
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
    x = widget->f10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = widget->f14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    bounds[0] = x - widget->f18 * ((horizontal_anchor + 1.0f) / horizontal_scale);
    height = widget->f1C;
    bounds[1] = (y - height / vertical_scale) + (vertical_anchor * height) / vertical_scale;
    bounds[2] = bounds[0] + widget->f18;
    bounds[3] = bounds[1] + widget->f1C;
    if (gui_element_test_flags(widget, 0x40)) {
        dx = widget->f20;
        dy = widget->f24;
        func_0011A264(shadow_bounds, 0, 16);
        *(B16_3E8C40 *)shadow_bounds = *(B16_3E8C40 *)bounds;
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
void container_widget_set_child_area(u8 *widget, f32 left, f32 right, f32 top, f32 bottom) {
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x50) = left;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x58) = right;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x54) = top;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x5C) = bottom;
}
/* localdecomp:end func_003EE408 */

typedef struct ContainerDrawWidget O_3E8EC8F;
typedef struct { u8 p0[0x20]; void (*f20)(O_3E8EC8F *, s32, f32 *, s32); } WidgetBoundsVtable;
typedef struct { s32 *tbl[1]; } L_3E8EC8;
typedef struct { u8 p0[0x48]; s32 f48; } L2_3E8EC8;
typedef struct ContainerDrawWidget { u8 p0[8]; WidgetBoundsVtable *f8; u8 pC[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *f2C; } ContainerDrawWidget;
extern void gui_element_apply_rect_stub();
extern void gui_set_scissor_front(f32, f32, f32, f32);
/* localdecomp:start func_003EE430 */
extern s32 container_widget_test_flag();
/* Draws a container widget: every child in turn. With container flag 1 set, drawing is scissored
   to the container's rectangle and the full screen is restored afterwards. */
void container_widget_draw(ContainerDrawWidget *widget, s32 parent_rect) {
    f32 bounds[4];
    s32 i;
    widget->f8->f20(widget, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(widget, bounds);
    if (container_widget_test_flag(widget, 1)) {
        gui_set_scissor_front(bounds[0], bounds[1], bounds[2], bounds[3]);
    }
    for (i = 0; i < widget->f2C->n; i++) {
        gui_element_draw_if_visible(((s32 **)widget->f2C)[i], parent_rect);
    }
    if (container_widget_test_flag(widget, 1)) {
        gui_set_scissor_front(0.0f, 0.0f, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_003EE430 */

/* localdecomp:start func_003EE518 */
typedef struct { u8 b[16]; } B16_3E8FB0;
typedef struct { u8 p0[8]; s32 (**vt)(); } ContainerLayout;
typedef struct { s32 *e[1]; u8 p0[0x40]; ContainerLayout *f44; s32 n; s32 p1; f32 f50, f54, f58, f5C; } ContainerData;
typedef struct { u8 p0[0x2C]; ContainerData *f2C; } ContainerWidget;
extern s32 gui_element_update_if_visible();
/* Updates a container widget. It works out the child area inside rect and passes it to the
   layout object if there is one; otherwise each child is updated with rect itself. Returns 1. */
s32 container_widget_update(ContainerWidget *widget, f32 *rect) {
    B16_3E8FB0 child_rect;
    ContainerData *children;
    f32 dx, dy;
    s32 i;
    children = widget->f2C;
    child_rect = *(B16_3E8FB0 *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&child_rect)[0] = dx * children->f50 + rect[0];
    ((f32 *)&child_rect)[1] = dy * children->f54 + rect[1];
    ((f32 *)&child_rect)[2] = dx * children->f58 + rect[0];
    ((f32 *)&child_rect)[3] = dy * children->f5C + rect[1];
    if (children->f44 != 0) {
        ((s32 (*)())(children->f44->vt[0x14 / 4]))(children->f44, &child_rect, children);
    } else {
        for (i = 0; i < widget->f2C->n; i++) {
            gui_element_update_if_visible(((s32 **)widget->f2C)[i], rect);
        }
    }
    return 1;
}
/* localdecomp:end func_003EE518 */

/* localdecomp:start func_003EE630 */
typedef struct { u8 b[16]; } B16_3E90C8;
typedef struct { s32 *e[1]; u8 p0[0x44]; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E90C8;
typedef struct { u8 p0[0x2C]; S_3E90C8 *f2C; } O_3E90C8;
extern void gui_element_center_on_if_visible();
/* Passes rect on to each child of a container through the child's second per-frame method
   (vtable +0x18). A child area is computed but not used. */
void container_widget_center_on(O_3E90C8 *widget, f32 *rect) {
    B16_3E90C8 child_rect;
    S_3E90C8 *children;
    f32 dx, dy;
    s32 i;
    children = widget->f2C;
    child_rect = *(B16_3E90C8 *)rect;
    dx = rect[2] - rect[0];
    dy = rect[3] - rect[1];
    ((f32 *)&child_rect)[0] = dx * children->f50 + rect[0];
    ((f32 *)&child_rect)[1] = dy * children->f54 + rect[1];
    ((f32 *)&child_rect)[2] = dx * children->f58 + rect[0];
    ((f32 *)&child_rect)[3] = dy * children->f5C + rect[1];
    for (i = 0; i < widget->f2C->n; i++) {
        gui_element_center_on_if_visible(((s32 **)widget->f2C)[i], rect);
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
void *frame_widget_construct(unsigned char *widget) {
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
    *(void **)(widget + 8) = vtable;
    *(int *)(widget + 0x30) = color;
    *(float *)(widget + 0x18) = half;
    *(float *)(widget + 0x34) = small;
    *(float *)(widget + 0x1C) = half;
    *(float *)(widget + 0x38) = small;
    *(int *)(widget + 0x2C) = 0;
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
extern s32 gui_outline_class_id;
/* Returns the type id of the frame widget. */
s32 frame_widget_get_type(void) { return gui_outline_class_id; }
/* localdecomp:end func_003EE7F8 */

/* localdecomp:start func_003EE800 */
/* Moves the frame widget's position to the center of rect (left, top, right, bottom). */
void frame_widget_center_on(u8 *widget, f32 *rect) {
    *(f32 *)(widget + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(widget + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EE800 */

/* localdecomp:start func_003EE840 */
typedef struct { u32 c0, c1, c2, c3; } FrameCornerColors;     /* one colour per corner */
typedef struct FrameWidget FrameWidget;
typedef struct { u8 p0[0x20]; void (*rect)(FrameWidget *, s32, f32 *, s32); } FrameWidgetVtable;
struct FrameWidget {
    u8 p0[8];
    FrameWidgetVtable *vt;
    u8 pC[4];
    f32 mid_x, mid_y;               /* 0x10: the bars stop at the centre */
    u8 p18[8];
    f32 shadow_dx, shadow_dy;       /* 0x20 */
    u32 shadow_color;               /* 0x28 */
    u8 p2C[4];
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

typedef struct { u8 b[16]; } B16_3E98B8;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E98B8;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EEE20 */
/* US draft of `frame_widget_get_bounds` (rac3-uya-decomp func_003E98B8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


typedef struct { u8 b[16]; } WidgetRectCopy;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } GuiTextBoxLayout;
extern s32 func_0011A264(void *, s32, s32);
/* Computes a frame widget's rectangle inside parent_rect from its position, size and alignment,
   growing it to cover the drop shadow if flag 0x40 is set. */
void frame_widget_get_bounds(GuiTextBoxLayout *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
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
    x = widget->f10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = widget->f14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    bounds[0] = (x - widget->f18 / divisor_x) + (anchor_x * widget->f18) / divisor_x;
    height = widget->f1C;
    bounds[1] = (y - height / divisor_y) + (anchor_y * height) / divisor_y;
    bounds[2] = bounds[0] + widget->f18;
    bounds[3] = bounds[1] + widget->f1C;
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->f20;
        shadow_dy = widget->f24;
        func_0011A264(shadow_bounds, 0, 0x10);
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
    void (*callback)(s32) = *(void (**)(s32))((u8 *)widget + 0x2C);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003EF080 */

LINKER_REMNANT("asm/remnants", func_003EF0B0);

/* localdecomp:start func_003EF0B8 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destroys a frame widget: restores the root vtable and frees it if bit 0 of f is set. */
void frame_widget_destroy(u8 *widget, s32 flags) {
    *(void **)(widget + 8) = gui_object_vtable;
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
void *image_widget_construct(void *widget)
{
  void **widget_ref;
  gui_element_init_003EF110();
  *((s32 *) (((u8 *) widget) + 0x2C)) = 0;
  *((s32 **) (((u8 *) widget) + 8)) = image_widget_vtable;
  *((s32 *) (((u8 *) widget) + 0x30)) = 0;
  *((s32 *) (((u8 *) widget) + 0x38)) = 0x80808080;
  *((s32 *) (((u8 *) widget) + 0x3C)) = 0x80808080;
  *((s32 *) (((u8 *) widget) + 0x40)) = 0x80808080;
  *((s32 *) (((u8 *) widget) + 0x44)) = 0x80808080;
  image_widget_set_colors(widget, 0x80F00000, 0x80F00000, 0x80F00000, 0x80F00000);
  *((s32 *) (((u8 *) widget) + 0x50)) = 0;
  *((f32 *) (((u8 *) widget) + 0x18)) = 0.5f;
  *((f32 *) (((u8 *) widget) + 0x1C)) = 0.5f;
  image_widget_set_image(widget, 0);
  widget_ref = &widget;
  *((s8 *) (((u8 *) (*widget_ref)) + 0x4C)) = 0xA;
  *((s16 *) (((u8 *) (*widget_ref)) + 0x4A)) = 0;
  *((s32 *) (((u8 *) (*widget_ref)) + 0x34)) = 0;
  *((s8 *) (((u8 *) (*widget_ref)) + 0x4E)) = 0;
  *((s8 *) (((u8 *) (*widget_ref)) + 0x4D)) = 0;
  return *widget_ref;
}
/* localdecomp:end func_003EF110 */
