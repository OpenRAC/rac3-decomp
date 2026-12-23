#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void *func_003EF110();
extern void func_003EE160(void *p, s32, s32);
extern void *func_003EE760();
extern void func_003EE408(u8 *, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3ED988.c's earlier functions */
extern void func_003EDB68(void *, f32, f32);
typedef struct V_3E8670 { u8 pad[0x14]; s32 (*fn)(void *, s32); } V_3E8670;
typedef struct { u8 pad[8]; V_3E8670 *vt; } O_3E8670;
extern s32 func_003EDAF8();
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;
typedef struct { u8 pad[8]; V_3E86C8 *vt; } S_3E86C8;
extern s32 func_003EDAF8(void *, s32);
extern char D_001D9670[];
extern f32 D_001D9698;
extern f32 D_001D969C;
extern s32 *func_003E6C08();
void **func_003E6CC0(s32 *, s32);
extern s32 func_003EDAF8(void *p, s32 mask);
extern void func_003EDB40(void *p, s32 *a, s32 *b);
extern void func_003EDB68(void *p, f32 x, f32 y);
extern s32 func_003EDBA8(s32 p, s32 k);
extern s32 func_003EDBD8(O_3E8670 *a, s32 b);
extern void func_003EDC30(S_3E86C8 *a, s32 b);
extern void func_003EDC80(void *arg0, s32 arg1);
extern void func_003EDCF0(void *a, f32 *b);
extern void func_003EDD40(f32 a, f32 b, f32 c, f32 d);

/* localdecomp:start func_003EE160 */
/* Sets or clears the mask bits in the container widget's own flag byte (in its child block at
   +0x2C). */
void func_003EE160(void *widget, s32 mask, s32 set) {
    if (set != 0) {
        *(*(u8 **)((u8 *)widget + 0x2C) + 0x4C) |= mask;
    } else {
        *(*(u8 **)((u8 *)widget + 0x2C) + 0x4C) &= ~mask;
    }
}
/* localdecomp:end func_003EE160 */

/* localdecomp:start func_003EE190 */
/* Returns whether any of the mask bits are set in the container widget's flag byte. */
s32 func_003EE190(void *widget, s32 mask) {
    void *children = *(void **)((u8 *)widget + 0x2c);
    return (*(u8 *)((u8 *)children + 0x4c) & mask) != 0;
}
/* localdecomp:end func_003EE190 */

typedef struct { u8 b[16]; } B16_3E8C40;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E8C40;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EE1A8 */
/* log: from boot_elf's func_003EE560 (its twin), callees renamed, body externs moved to file scope */
extern void func_003EDB40(void *, s32 *, s32 *);
extern s32 func_003EDAF8(void *, s32);
/* Computes a container widget's rectangle (left, top, right, bottom) inside parent_rect: the
   position is a fraction of the parent, the size is taken as is. With use_alignment set the
   widget's alignment bits say which edge the position refers to, else it is the center; with a
   drop shadow (flag 0x40) the rectangle grows to cover the shadow. */
void func_003EE1A8(O_3E8C40 *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment)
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
        func_003EDB40(widget, &horizontal, &vertical);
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
    if (func_003EDAF8(widget, 0x40)) {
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
void func_003EE408(u8 *widget, f32 left, f32 right, f32 top, f32 bottom) {
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x50) = left;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x58) = right;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x54) = top;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x5C) = bottom;
}
/* localdecomp:end func_003EE408 */

typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct { u8 p0[0x20]; void (*f20)(O_3E8EC8F *, s32, f32 *, s32); } V_3E8EC8;
typedef struct { s32 *tbl[1]; } L_3E8EC8;
typedef struct { u8 p0[0x48]; s32 f48; } L2_3E8EC8;
typedef struct O_3E8EC8 { u8 p0[8]; V_3E8EC8 *f8; u8 pC[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *f2C; } O_3E8EC8;
extern void func_003EDCF0();
extern void func_003EDD40(f32, f32, f32, f32);
/* localdecomp:start func_003EE430 */
extern s32 func_003EE190();
/* Draws a container widget: every child in turn. With container flag 1 set, drawing is scissored
   to the container's rectangle and the full screen is restored afterwards. */
void func_003EE430(O_3E8EC8 *widget, s32 parent_rect) {
    f32 bounds[4];
    s32 i;
    widget->f8->f20(widget, parent_rect, bounds, 1);
    func_003EDCF0(widget, bounds);
    if (func_003EE190(widget, 1)) {
        func_003EDD40(bounds[0], bounds[1], bounds[2], bounds[3]);
    }
    for (i = 0; i < widget->f2C->n; i++) {
        func_003EDC80(((s32 **)widget->f2C)[i], parent_rect);
    }
    if (func_003EE190(widget, 1)) {
        func_003EDD40(0.0f, 0.0f, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_003EE430 */

/* localdecomp:start func_003EE518 */
typedef struct { u8 b[16]; } B16_3E8FB0;
typedef struct { u8 p0[8]; s32 (**vt)(); } C_3E8FB0;
typedef struct { s32 *e[1]; u8 p0[0x40]; C_3E8FB0 *f44; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E8FB0;
typedef struct { u8 p0[0x2C]; S_3E8FB0 *f2C; } O_3E8FB0;
extern s32 func_003EDBD8();
/* Updates a container widget. It works out the child area inside rect and passes it to the
   layout object if there is one; otherwise each child is updated with rect itself. Returns 1. */
s32 func_003EE518(O_3E8FB0 *widget, f32 *rect) {
    B16_3E8FB0 child_rect;
    S_3E8FB0 *children;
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
            func_003EDBD8(((s32 **)widget->f2C)[i], rect);
        }
    }
    return 1;
}
/* localdecomp:end func_003EE518 */

/* localdecomp:start func_003EE630 */
typedef struct { u8 b[16]; } B16_3E90C8;
typedef struct { s32 *e[1]; u8 p0[0x44]; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E90C8;
typedef struct { u8 p0[0x2C]; S_3E90C8 *f2C; } O_3E90C8;
extern void func_003EDC30();
/* Passes rect on to each child of a container through the child's second per-frame method
   (vtable +0x18). A child area is computed but not used. */
void func_003EE630(O_3E90C8 *widget, f32 *rect) {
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
        func_003EDC30(((s32 **)widget->f2C)[i], rect);
    }
}
/* localdecomp:end func_003EE630 */

/* localdecomp:start func_003EE720 */
/* Returns 7, the type id of the container widget. */
s32 func_003EE720(void) {
    return 7;
}
/* localdecomp:end func_003EE720 */

/* localdecomp:start func_003EE728 */
/* Returns whether the container widget is of type id k: its own id 7, or one its base class
   accepts. */
s32 func_003EE728(s32 widget, s32 type_id) {
    if (type_id == 7) {
        return 1;
    }
    return func_003EDBA8(widget, type_id);
}
/* localdecomp:end func_003EE728 */

LINKER_REMNANT("asm/remnants", func_003EE758);

/* localdecomp:start func_003EE760 */
extern void func_003ED988(void);
extern unsigned char D_001D9738[];

/* Constructs a frame widget (a rectangular border) over the base widget: blue color, size 0.5 by
   0.5, bars 0.01 thick and no update callback. Returns object. */
void *func_003EE760(unsigned char *widget) {
    /* FAKEMATCH: register pins; plain C leaves the vtable in $v0 and the result move after its store (every plain wording tried gave 4-6 differences) */
    register float half __asm__("$f0");
    register float small __asm__("$f1");
    register void *vtable __asm__("$4");
    register void *result __asm__("$2");
    register int color __asm__("$3");

    func_003ED988();
    half = 0.5f;
    vtable = D_001D9738;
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
extern s32 D_001D9730_g;
extern s32 func_003EDBA8(s32, s32);
/* Returns whether the frame widget is of type id k: its own id, or one its base class accepts. */
s32 func_003EE7C8(s32 widget, s32 type_id) {
    if (type_id != D_001D9730_g) return func_003EDBA8(widget, type_id);
    return 1;
}
/* localdecomp:end func_003EE7C8 */

/* localdecomp:start func_003EE7F8 */
extern s32 D_001D9730_g;
/* Returns the type id of the frame widget. */
s32 func_003EE7F8(void) { return D_001D9730_g; }
/* localdecomp:end func_003EE7F8 */

/* localdecomp:start func_003EE800 */
/* Moves the frame widget's position to the center of rect (left, top, right, bottom). */
void func_003EE800(u8 *widget, f32 *rect) {
    *(f32 *)(widget + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(widget + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EE800 */

/* localdecomp:start func_003EE840 */
typedef struct { u32 c0, c1, c2, c3; } Colors_003EE840;     /* one colour per corner */
typedef struct O_003EE840 O_003EE840;
typedef struct { u8 p0[0x20]; void (*rect)(O_003EE840 *, s32, f32 *, s32); } V_003EE840;
struct O_003EE840 {
    u8 p0[8];
    V_003EE840 *vt;
    u8 pC[4];
    f32 mid_x, mid_y;               /* 0x10: the bars stop at the centre */
    u8 p18[8];
    f32 shadow_dx, shadow_dy;       /* 0x20 */
    u32 shadow_color;               /* 0x28 */
    u8 p2C[4];
    u32 color;                      /* 0x30 */
    f32 width, height;              /* 0x34: the bars' thickness */
};
extern void func_003EDCF0(void *, f32 *);
extern void func_003E58C0(f32 *p, f32 lo, f32 hi);
extern f32 D_001D9698 __attribute__((section(".rodata")));
extern f32 D_001D969C __attribute__((section(".rodata")));
/* func_0038C310 with its last parameter as the by-value colours it is (EABI passes them by reference) */
extern void func_0038C310_003EE840(s32, s32, s32, s32, unsigned long, Colors_003EE840);

/* Returns a four-corner color set with every corner set to c. */
static __inline__ Colors_003EE840 colors_003EE840(u32 color) {
    return (Colors_003EE840){ color, color, color, color };
}

/* Draws a rectangle given in screen fractions, with one color per corner. */
static __inline__ void fill_003EE840(Colors_003EE840 colors, f32 x0, f32 y0, f32 x1, f32 y1) {
    func_0038C310_003EE840((s32)(x0 * D_001D9698), (s32)(y0 * D_001D969C),
                           (s32)(x1 * D_001D9698), (s32)(y1 * D_001D969C), 0, colors);
}

/* Draws a frame widget as four bars (left, right, top, bottom) along the edges of its rectangle.
   No bar reaches past the widget's position, and with flag 0x40 each bar first gets a drop
   shadow. */
void func_003EE840(O_003EE840 *widget, s32 parent_rect) {
    f32 bounds[4];

    widget->vt->rect(widget, parent_rect, bounds, 1);
    func_003EDCF0(widget, bounds);
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1] + widget->height;
        f32 x1 = x0 + widget->width;
        f32 y1 = bounds[3] - widget->height;
        func_003E58C0(&y0, bounds[1], widget->mid_y);
        func_003E58C0(&x1, bounds[0], widget->mid_x);
        func_003E58C0(&y1, widget->mid_y, bounds[3]);
        if (func_003EDAF8(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((Colors_003EE840){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[2] - widget->width;
        f32 y0 = bounds[1] + widget->height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3] - widget->height;
        func_003E58C0(&y0, bounds[1], widget->mid_y);
        func_003E58C0(&x0, widget->mid_x, bounds[2]);
        func_003E58C0(&y1, widget->mid_y, bounds[3]);
        if (func_003EDAF8(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((Colors_003EE840){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1];
        f32 x1 = bounds[2];
        f32 y1 = y0 + widget->height;
        func_003E58C0(&y1, y0, widget->mid_y);
        if (func_003EDAF8(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((Colors_003EE840){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[3] - widget->height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3];
        func_003E58C0(&y0, widget->mid_y, bounds[3]);
        if (func_003EDAF8(widget, 0x40)) {
            f32 dx = widget->shadow_dx;
            f32 dy = widget->shadow_dy;
            fill_003EE840(colors_003EE840(widget->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EE840((Colors_003EE840){ widget->color, widget->color, widget->color, widget->color }, x0, y0, x1, y1);
    }
}
/* localdecomp:end func_003EE840 */

typedef struct { u8 b[16]; } B16_3E98B8;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E98B8;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EEE20 */
/* US draft of func_003EEE20 (rac3-uya-decomp func_003E98B8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


typedef struct { u8 b[16]; } B16_3E98B8_3EEE20;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E98B8_3EEE20;
extern s32 func_0011A264(void *, s32, s32);
/* Computes a frame widget's rectangle inside parent_rect from its position, size and alignment,
   growing it to cover the drop shadow if flag 0x40 is set. */
void func_003EEE20(O_3E98B8_3EEE20 *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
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
        func_003EDB40(widget, &align_x, &align_y);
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
    if (func_003EDAF8(widget, 0x40)) {
        shadow_dx = widget->f20;
        shadow_dy = widget->f24;
        func_0011A264(shadow_bounds, 0, 0x10);
        *(B16_3E98B8_3EEE20 *)shadow_bounds = *(B16_3E98B8_3EEE20 *)bounds;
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
s32 func_003EF080(void *widget, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))((u8 *)widget + 0x2C);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003EF080 */

LINKER_REMNANT("asm/remnants", func_003EF0B0);

/* localdecomp:start func_003EF0B8 */
extern char D_001D9670[];
extern s32 func_003F2380();
/* Destroys a frame widget: restores the root vtable and frees it if bit 0 of f is set. */
void func_003EF0B8(u8 *widget, s32 flags) {
    *(void **)(widget + 8) = D_001D9670;
    if (flags & 1) func_003F2380(widget);
}
/* localdecomp:end func_003EF0B8 */

LINKER_REMNANT("asm/remnants", func_003EF0E8);

/* localdecomp:start func_003EF110 */
extern void func_003EF1B8();
extern void func_003EF288(void *, s32, s32, s32, s32);
extern void func_003ED988_003EF110(void);
extern u8 D_001D9768[];
/* Constructs an image widget over the base widget: no image or loader, white corner colors in
   one set and blue in the one set by the color setter, size 0.5 by 0.5 and a fade of 10 frames.
   Returns arg0. */
void *func_003EF110(void *widget)
{
  void **widget_ref;
  func_003ED988_003EF110();
  *((s32 *) (((u8 *) widget) + 0x2C)) = 0;
  *((s32 **) (((u8 *) widget) + 8)) = D_001D9768;
  *((s32 *) (((u8 *) widget) + 0x30)) = 0;
  *((s32 *) (((u8 *) widget) + 0x38)) = 0x80808080;
  *((s32 *) (((u8 *) widget) + 0x3C)) = 0x80808080;
  *((s32 *) (((u8 *) widget) + 0x40)) = 0x80808080;
  *((s32 *) (((u8 *) widget) + 0x44)) = 0x80808080;
  func_003EF288(widget, 0x80F00000, 0x80F00000, 0x80F00000, 0x80F00000);
  *((s32 *) (((u8 *) widget) + 0x50)) = 0;
  *((f32 *) (((u8 *) widget) + 0x18)) = 0.5f;
  *((f32 *) (((u8 *) widget) + 0x1C)) = 0.5f;
  func_003EF1B8(widget, 0);
  widget_ref = &widget;
  *((s8 *) (((u8 *) (*widget_ref)) + 0x4C)) = 0xA;
  *((s16 *) (((u8 *) (*widget_ref)) + 0x4A)) = 0;
  *((s32 *) (((u8 *) (*widget_ref)) + 0x34)) = 0;
  *((s8 *) (((u8 *) (*widget_ref)) + 0x4E)) = 0;
  *((s8 *) (((u8 *) (*widget_ref)) + 0x4D)) = 0;
  return *widget_ref;
}
/* localdecomp:end func_003EF110 */
