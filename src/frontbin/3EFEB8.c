#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void *func_003EFF18();
extern void func_003EFFE8(void *p, f32, f32);
extern void func_003EFFA0(u8 *p, u8, s32);
extern s32 func_003F0BE8(u8 *arg0, s32, s32);
extern void *func_003F0708();
extern void func_003F0980(void *, s32);
extern void func_003F0AC0(u8 *, s32, f32, f32);
extern void func_003F0A70(void *, f32);
extern void func_003F0CD8(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3EE160.c's earlier functions */
extern s32 func_0011A264(void *, s32, s32);
extern s32 func_003EDAF8(void *p, s32 mask);
extern void func_003EDB40(void *p, s32 *a, s32 *b);
extern s32 func_003EDBA8(s32 p, s32 k);
extern void func_003EDCF0(void *a, f32 *b);

/* localdecomp:start func_003EFEB8 */
extern char D_001D9670[];
extern s32 func_003F2380();
/* Destroys an image widget: restores the root vtable and frees it if bit 0 of f is set. */
void func_003EFEB8(u8 *widget, s32 flags) { *(u8 **)(widget + 8) = D_001D9670; if (flags & 1) func_003F2380(widget); }
/* localdecomp:end func_003EFEB8 */

LINKER_REMNANT("asm/remnants", func_003EFEE8);

/* localdecomp:start func_003EFF10 */
/* Returns 2, the type id of the text widget. */
s32 func_003EFF10(void) {
    return 2;
}
/* localdecomp:end func_003EFF10 */

/* localdecomp:start func_003EFF18 */
extern void func_003ED988_003EFF18(void);
extern u8 D_001D9798[];
/* Constructs a text widget over the base widget: no string or callback, gray color, font 2 and
   scale 1. Returns arg0. */
void *func_003EFF18(void *widget) {
    func_003ED988_003EFF18();
    (*(s32 **)((u8 *)widget + 8)) = D_001D9798;
    (*(s32 *)((u8 *)widget + 0x50)) = 0x80808080;
    (*(s8 *)((u8 *)widget + 0x54)) = 0x10;
    (*(s32 *)((u8 *)widget + 0x2C)) = 0;
    (*(s32 *)((u8 *)widget + 0x30)) = 0;
    (*(s32 *)((u8 *)widget + 0x38)) = 0;
    (*(s32 *)((u8 *)widget + 0x3C)) = 0;
    (*(s32 *)((u8 *)widget + 0x40)) = 0;
    (*(s8 *)((u8 *)widget + 0x44)) = 0;
    (*(s32 *)((u8 *)widget + 0x48)) = 0;
    (*(f32 *)((u8 *)widget + 0x4C)) = 1.0f;
    (*(s32 *)((u8 *)widget + 0x34)) = 0;
    (*(f32 *)((u8 *)widget + 0x5C)) = 1.0f;
    (*(f32 *)((u8 *)widget + 0x60)) = 1.0f;
    (*(s32 *)((u8 *)widget + 0x58)) = 2;
    return widget;
}
/* localdecomp:end func_003EFF18 */

/* localdecomp:start func_003EFFA0 */
/* Sets or clears the mask bits in the text widget's own flag byte. */
void func_003EFFA0(u8 *widget, u8 mask, s32 set) {
    if (set != 0) {
        widget[0x44] |= mask;
    } else {
        widget[0x44] &= ~mask;
    }
}
/* localdecomp:end func_003EFFA0 */

/* localdecomp:start func_003EFFD0 */
/* Returns whether any of the mask bits are set in the text widget's flag byte. */
s32 func_003EFFD0(void *widget, s32 mask) {
    s32 mask_byte = mask & 0xff;
    return (*(u8 *)((u8 *)widget + 0x44) & mask_byte) != 0;
}
/* localdecomp:end func_003EFFD0 */

/* localdecomp:start func_003EFFE8 */
/* Sets the text widget's width limit (a screen fraction) and the smallest scale it may be shrunk
   to in order to fit it. */
void func_003EFFE8(void *widget, f32 max_width, f32 min_scale) {
    *(f32 *)((u8 *)widget + 0x48) = max_width;
    *(f32 *)((u8 *)widget + 0x4C) = min_scale;
}
/* localdecomp:end func_003EFFE8 */

/* localdecomp:start func_003EFFF8 */
/* Moves the text widget's position to the center of rect (left, top, right, bottom). */
void func_003EFFF8(u8 *widget, f32 *rect) {
    *(f32 *)(widget + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(widget + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EFFF8 */

/* localdecomp:start func_003F0038 */
typedef struct { u8 pad[0x20]; void (*f20)(void *, s32, f32 *, s32); } V_3F0038;
typedef struct {
    u8 p0[8]; V_3F0038 *vt; u8 pC[0x14]; f32 f20, f24; u32 f28; u8 p2C[0x10]; s32 f3C; u8 p40[0x10]; u32 f50; u8 p54[8]; f32 f5C, f60;
} O_3F0038;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern f32 D_001D96B4;
extern void func_0038E7E8_003F0038(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* Draws a text widget's string centered in its rectangle at the scale the bounds computed, with
   a drop shadow if flag 0x40 is set. Does nothing without a string. */
void func_003F0038(O_3F0038 *widget, s32 parent_rect) {
    f32 bounds[4];
    f32 center_y, center_x, scale_y, half_line;
    f32 shadow_dx, shadow_dy, zero;
    s32 has_shadow;
    unsigned long color, shadow_color; s32 text; f32 scale_x;
    if (widget->f3C == 0) return;
    zero = 0.0f; shadow_dx = 0.0f; has_shadow = 0; shadow_dy = 0.0f;
    widget->vt->f20(widget, parent_rect, bounds, 1);
    func_003EDCF0(widget, bounds);
    center_x = bounds[0] + (bounds[2] - bounds[0]) * 0.5f;
    center_y = bounds[1] + (bounds[3] - bounds[1]) * 0.5f;
    if (func_003EDAF8(widget, 0x40)) {
        shadow_dx = widget->f20;
        has_shadow = 1;
        shadow_dy = widget->f24;
    }
    scale_y = widget->f60;
    half_line = D_001D96B4 * scale_y;
    shadow_color = widget->f28; text = widget->f3C; scale_x = widget->f5C; color = widget->f50;
    if (has_shadow) {
        func_0038E7E8_003F0038(color, text, -1, 1, has_shadow, shadow_color,
            (f32)(s32)(center_x * D_001D9698), (f32)(s32)((center_y - half_line) * D_001D969C),
            scale_x, scale_y * 1.0769231f, shadow_dx * D_001D9698, shadow_dy * D_001D969C);
    } else {
        func_0038E7E8_003F0038(color, text, -1, 1, has_shadow, shadow_color,
            (f32)(s32)(center_x * D_001D9698), (f32)(s32)((center_y - half_line) * D_001D969C),
            scale_x, scale_y * 1.0769231f, zero, zero);
    }
}
/* localdecomp:end func_003F0038 */

typedef struct {
    void *vt0; void *vt4; s32 (**vt)(); u8 pad0[0x4]; f32 f10, f14, f18, f1C, f20, f24; u32 f28; u8 pad2[0xC]; s32 f38; s32 f3C; u32 f40; u32 f44; u8 pad3[0x4]; u32 f4C; u32 f50; u8 pad4[0x8]; f32 f5C; f32 f60;
} O_3EAAD0;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern f32 D_001D96B4;
extern void func_003EDCF0();
extern void func_0038E7E8_003EAAD0(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* localdecomp:start func_003F0210 */
typedef struct { u8 b[16]; } B16_003F0210;
typedef struct {
    u8 pad0[0x10]; f32 f10, f14, f18, f1C, f20, f24; u8 pad28[0x14]; s32 f3C; u8 pad40[8]; f32 f48, f4C; u8 pad50[8]; s32 f58; f32 f5C, f60;
} O_003F0210;
extern f32 D_001D96B0;
extern f32 D_001D9698_003F0210[];
extern void func_0038E150(s32);
extern s32 func_00390D20_003F0210(s32, s32, f32);
extern f32 func_00390BF8(s32, s32, s32, f32);
extern void func_003E72A0(f32 *, f32 *);
__asm__(".extern D_001D9698, 4");
/* Computes a text widget's rectangle from the width of its string and the line height, anchored
   at its position by its alignment bits, and stores the final x and y scale. The scale may be
   shrunk to fit the width limit (widget flag 1) and multiplied by two global factors (flag
   0x2000); the result is then moved into parent_rect and grown to cover a drop shadow. */
void func_003F0210(O_003F0210 *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
    f32 shadow_bounds[4];
    f32 divisor_y;
    f32 anchor_y;
    f32 divisor_x;
    f32 anchor_x;
    f32 text_width;
    f32 fit;
    f32 global_scale_x, global_scale_y;
    f32 half_width, half_height, shadow_dx, shadow_dy;
    f32 x0, y0, x1, y1, nx, ny;
    s32 align_x, align_y;

    switch (widget->f58) {
    case 1:
        func_0038E150(1);
        break;
    case 2:
        func_0038E150(0);
        break;
    case 0:
    default:
        func_0038E150(0);
        break;
    }
    if (widget->f3C) {
        text_width = (f32)func_00390D20_003F0210(widget->f3C, -1, 1.0f) / D_001D9698_003F0210[0];
    } else {
        text_width = 0.0f;
    }
    divisor_y = 2.0f;
    anchor_y = 0.0f;
    divisor_x = divisor_y;
    anchor_x = anchor_y;
    if (use_alignment) {
        align_x = 0;
        align_y = 0;
        func_003EDB40(widget, &align_x, &align_y);
        if (align_x != 3) {
            if (align_x == 1) {
                anchor_x = 1.0f;
            } else {
                divisor_x = -2.0f;
                anchor_x = 1.0f;
            }
        }
        if (align_y != 3) {
            if (align_y == 2) {
                divisor_y = -2.0f;
                anchor_y = 1.0f;
            } else {
                divisor_y = 2.0f;
                anchor_y = 1.0f;
            }
        }
    }
    widget->f5C = widget->f18;
    widget->f60 = widget->f1C;
    if (func_003EFFD0(widget, 1)) {
        if (widget->f3C) {
            fit = func_00390BF8(widget->f3C, -1, (s32)(widget->f48 * D_001D9698), widget->f4C);
        } else {
            fit = 0.0f;
        }
        widget->f5C *= fit;
        widget->f60 *= fit;
    }
    if (func_003EDAF8(widget, 0x2000)) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        func_003E72A0(&global_scale_x, &global_scale_y);
        widget->f5C *= global_scale_x;
        widget->f60 *= global_scale_y;
    }
    half_width = widget->f5C * text_width / divisor_x;
    half_height = widget->f60 * D_001D96B0 / divisor_y;
    bounds[0] = (widget->f10 - half_width) + half_width * anchor_x;
    bounds[1] = (widget->f14 - half_height) + half_height * anchor_y;
    bounds[2] = (widget->f10 + half_width) + half_width * anchor_x;
    bounds[3] = (widget->f14 + half_height) + half_height * anchor_y;
    /* A full-screen parent leaves the rectangle as it is, and also skips the shadow expansion. */
    if (parent_rect[0] == 0.0f && parent_rect[2] == 1.0f && parent_rect[1] == 0.0f && parent_rect[3] == 1.0f) {
        return;
    }
    x0 = bounds[0];
    y0 = bounds[1];
    x1 = bounds[2];
    y1 = bounds[3];
    nx = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    bounds[0] = nx;
    ny = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    bounds[2] = x1 + (nx - x0);
    bounds[1] = ny;
    bounds[3] = y1 + (ny - y0);
    if (func_003EDAF8(widget, 0x40)) {
        shadow_dx = widget->f20;
        shadow_dy = widget->f24;
        func_0011A264(shadow_bounds, 0, 0x10);
        *(B16_003F0210 *)shadow_bounds = *(B16_003F0210 *)bounds;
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
/* localdecomp:end func_003F0210 */

/* localdecomp:start func_003F0658 */
/* Updates a text widget: calls its callback, if it has one, with a. Returns 0. */
s32 func_003F0658(void *widget, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))((u8 *)widget + 0x34);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003F0658 */

/* localdecomp:start func_003F0688 */
/* Returns whether the text widget is of type id k: its own id 2, or one its base class accepts. */
s32 func_003F0688(s32 widget, s32 type_id) {
    if (type_id != 2) {
        return func_003EDBA8(widget, type_id);
    }
    return 1;
}
/* localdecomp:end func_003F0688 */

/* localdecomp:start func_003F06B8 */
extern char D_001D9670[];
extern s32 func_003F2380();
/* Destroys a text widget: restores the root vtable and frees it if bit 0 of f is set. */
void func_003F06B8(u8 *widget, s32 flags) { *(u8 **)(widget + 8) = D_001D9670; if (flags & 1) func_003F2380(widget); }
/* localdecomp:end func_003F06B8 */

LINKER_REMNANT("asm/remnants", func_003F06E8);

/* localdecomp:start func_003F0700 */
/* Returns 3, the type id of the text box widget. */
s32 func_003F0700(void) {
    return 3;
}
/* localdecomp:end func_003F0700 */

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s16 f18, f1A;
    s32 f1C;
    u8 f20;
    s16 f22;
    f32 f24, f28;
    s32 f2C, f30;
    u32 f34, f38;
    s32 f3C, f40, f44;
    u8 p48[2];
    u8 f4A;
    u8 p4B[0x56 - 0x4B];
    s16 f56;
    u8 p58;
    u8 f59, f5A;
} O_3EB180;
typedef struct { u8 p0[8]; void *f8; u8 pC[0x2C - 0xC]; O_3EB180 *f2C; u8 f30; s32 f34; } T_3EB180;
typedef struct { s32 f0; s32 f4; } S_3EB180;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3EB180;
extern u8 D_001D97C8;
extern S_3EB180 D_001DA938_003F0708[];
extern s32 *func_003E6C08();
extern void *func_003ED988_003F0708();
extern void **func_003E6CC0();
/* localdecomp:start func_003F0708 */
extern u8 D_001D97C8_003F0708[];
extern void *__nw(s32, s32) __asm__("func_003F2388");
extern void func_003F0B00(u8 *, f32);
extern void func_003F0B20(T_3EB180 *, s32);
extern void func_003F0B48(u8 *, s32);
extern void func_003F0B70(u8 *, s32, s32);
/* Constructs a text box widget over the base widget and allocates its text settings from the
   second allocator of the GUI, then sets the defaults: gray text, top left alignment, font 2 and
   scroll restart on a new string. Returns p; the settings are left unallocated if there is no
   allocator. */
void *func_003F0708(T_3EB180 *widget) {
    void **allocator;
    O_3EB180 *settings;
    S_3EB180 *gui_ref;
    s32 v;
    func_003ED988_003F0708(widget);
    {
        S_3EB180 *gui;
        widget->f2C = 0;
        widget->f8 = D_001D97C8_003F0708;
        gui = D_001DA938_003F0708;
        v = gui->f4;
        gui_ref = gui;
        if (v == 0) gui_ref = (S_3EB180 *)func_003E6C08(gui_ref);
    }
    allocator = func_003E6CC0(gui_ref, 1);
    widget->f30 = 0;
    widget->f34 = 0;
    if (allocator != 0) {
        v = (s32)*allocator;
        settings = (O_3EB180 *)__nw(0x5C, ((VT_3EB180 *)v)->f8(allocator, 0x5C));
        settings->f34 = 0x80808080;
        settings->f0 = 0;
        settings->f4 = 0;
        settings->f3C = 0;
        settings->f40 = 0;
        settings->f44 = 0;
        widget->f2C = settings;
        settings->f24 = 1.0f;
        settings->fC = 0;
        settings->f10 = 0;
        settings->f14 = 0;
        settings->f18 = 0;
        settings->f1C = 0;
        settings->f20 = 0;
        settings->f22 = 0;
        settings->f2C = 0;
        settings->f30 = 0;
        settings->f8 = 0;
        settings->f38 = 0x80808080;
        settings->f1A = -1;
        settings->f4A = 0x10;
        settings->f28 = 1.0f;
        func_003F0980(widget, 0x80808080);
        func_003F0AC0((u8 *)widget, 1, 0.0f, 0.0f);
        func_003F0BE8((u8 *)widget, 0, 0);
        func_003F0A70(widget, 0.03846f);
        func_003F0CD8(widget, 2);
        func_003F0B00((u8 *)widget, 0.0005f);
        func_003F0B20(widget, 0);
        func_003F0B48((u8 *)widget, 0);
        widget->f2C->f56 = 0;
        widget->f2C->f59 = 0;
        func_003F0B70((u8 *)widget, 4, 0);
        func_003F0B70((u8 *)widget, 8, 0);
        func_003F0B70((u8 *)widget, 0x10, 0);
        func_003F0B70((u8 *)widget, 0x40, 1);
        widget->f2C->f5A = 0;
    }
    return widget;
}
/* localdecomp:end func_003F0708 */

s32 *func_003E6C08(s32 *);
void **func_003E6CC0(s32 *, s32);
void func_003F2380_003F08E0(void *);
extern u8 D_001D9670_003F08E0;
extern u8 D_001D97C8;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003EB358;
extern S_001DA9B8_003EB358 D_001DA938[];
