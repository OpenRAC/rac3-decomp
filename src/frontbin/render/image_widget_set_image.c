#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern f32 func_0038DB48(f32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_00396968(s32, s32);
extern s32 func_00396968();
void func_003EFE98(void *, s32);
extern s32 func_003EDAF8();
extern void func_003EF288();
extern void func_003EF1B8();
extern void func_003EF288(void *, s32, s32, s32, s32);
extern s32 func_003EDAF8(void *, s32);
extern s32 func_003EDAF8(void *p, s32 mask);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EF1B8 */
typedef struct S_003E9C50_obj S_003E9C50_obj;
typedef struct {
    u8 pad0[8];
    void (*f8)(S_003E9C50_obj *, s32);
    void (*fC)(S_003E9C50_obj *);
} S_003E9C50_vt;
struct S_003E9C50_obj { s32 f0; S_003E9C50_vt *vt; };
typedef struct {
    u8 pad0[0xC]; s32 fC; u8 pad10[0x38]; u16 f48; u8 pad4A[4]; s8 f4E; u8 pad4F; S_003E9C50_obj *f50;
} S_003E9C50;

/* Changes the image widget's picture (0 for none; otherwise the loader's picture index plus
   one). With a loader, the new picture is either requested at once or, with widget flag 0x8000,
   the old one is faded out first. */
void func_003EF1B8(S_003E9C50 *widget, s32 image) {
    S_003E9C50_obj *loader;

    if (widget->f48 != image) {
        widget->f48 = image;
        if ((u16)image != 0) {
            loader = widget->f50;
            if (loader != 0) {
                if ((loader->f0 ^ 4) == 0) {
                    loader->vt->fC(loader);
                }
                if (widget->fC & 0x8000) {
                    widget->f4E = 4;
                    return;
                }
                widget->f50->vt->f8(widget->f50, image - 1);
            }
        }
    }
}
/* localdecomp:end func_003EF1B8 */

/* localdecomp:start func_003EF250 */
__asm__(".extern D_001D9760_g, 4");
extern s32 D_001D9760_g;
extern s32 func_003EDBA8(s32, s32);
/* Returns whether the image widget is of type id k: its own id, or one its base class accepts. */
s32 func_003EF250(s32 widget, s32 type_id) {
    if (type_id != D_001D9760_g) return func_003EDBA8(widget, type_id);
    return 1;
}
/* localdecomp:end func_003EF250 */

/* localdecomp:start func_003EF280 */
extern s32 D_001D9760_g;
/* Returns the type id of the image widget. */
s32 func_003EF280(void) {
    return D_001D9760_g;
}
/* localdecomp:end func_003EF280 */

/* localdecomp:start func_003EF288 */
/* Sets the image widget's four corner colors. */
void func_003EF288(void *widget, s32 color0, s32 color1, s32 color2, s32 color3) {
    *(s32 *)((u8 *)widget + 0x38) = color0;
    *(s32 *)((u8 *)widget + 0x3c) = color1;
    *(s32 *)((u8 *)widget + 0x40) = color2;
    *(s32 *)((u8 *)widget + 0x44) = color3;
}
/* localdecomp:end func_003EF288 */

/* localdecomp:start func_003EF2A0 */
/* Moves the image widget's position to the center of rect (left, top, right, bottom). */
void func_003EF2A0(u8 *widget, f32 *rect) {
    *(f32 *)(widget + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(widget + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EF2A0 */

/* localdecomp:start func_003EF2E0 */
#include "structs/sprite.h"
typedef struct {
    u8 pad0[0x20];
    f32 ox, oy;
    u32 bg;
    f32 depth;
    u8 pad30[8];
    u32 c0, c1, c2, c3;
    u16 tex, frame;
} Obj_3EF2E0;
extern f32 D_001D9698;
extern f32 D_001D969C;
/* Returns a sprite color set with all four corners set to c. */
static __inline__ SpriteVertexColors fill_3EF2E0(u32 color) {
    return (SpriteVertexColors){ color, color, color, color };
}
/* Draws texture tex to fill a rectangle given in screen fractions, passing the sprite its center
   and half size in pixels. */
static __inline__ void draw_3EF2E0(s32 tex, SpriteVertexColors colors, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth) {
    extern f32 func_0038DB48(f32);
    extern void func_003972A0(s32, f32, f32, f32, f32, const SpriteVertexColors *, f32);
    f32 half_width = (x1 - x0) * 0.5f;
    f32 half_height = (y1 - y0) * 0.5f;
    func_003972A0(tex, (f32)(s32)((x0 + half_width) * D_001D9698), (f32)(s32)((y0 + half_height) * D_001D969C),
                  (f32)(s32)(half_width * D_001D9698), (f32)(s32)(half_height * D_001D969C), &colors, func_0038DB48(depth));
}
/* Same as draw_3EF2E0, with the colors passed by pointer. */
static __inline__ void drawp_3EF2E0(s32 tex, SpriteVertexColors *colors, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth) {
    draw_3EF2E0(tex, (SpriteVertexColors){ colors->c0, colors->c1, colors->c2, colors->c3 }, x0, y0, x1, y1, depth);
}
/* Draws the image widget's sprite over rectangle r in its corner colors, preceded by an offset
   drop shadow if flag 0x40 is set. */
void func_003EF2E0(Obj_3EF2E0 *widget, f32 *rect) {
    extern s32 func_00396968(s32, s32);
    extern s32 func_003EDAF8(void *, s32);
    s32 tex = func_00396968(widget->tex, widget->frame);
    SpriteVertexColors colors = (SpriteVertexColors){ widget->c0, widget->c1, widget->c2, widget->c3 };
    if (func_003EDAF8(widget, 0x40)) {
        SpriteVertexColors shadow_colors = fill_3EF2E0(widget->bg);
        {
            drawp_3EF2E0(tex, &shadow_colors, rect[0] + widget->ox, rect[1] + widget->oy, rect[2] + widget->ox, rect[3] + widget->oy, widget->depth);
        }
    }
    drawp_3EF2E0(tex, &colors, rect[0], rect[1], rect[2], rect[3], widget->depth);
}
/* localdecomp:end func_003EF2E0 */

typedef struct { s32 f0; s32 *vt4; } OB_3EA078;
typedef struct { u8 p0[8]; s32 f8; s32 fC; } PP_3EA078;
typedef struct { u8 pad0[0x20]; f32 f20, f24; s32 f28; f32 f2C; u8 pad1[0x8]; s32 f38; u8 pad2[0x14]; OB_3EA078 *f50; } O_3EA078;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern unsigned long func_0039ACA8(s32);
extern void func_0038B120(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);
/* localdecomp:start func_003EF5E0 */
extern s32 func_003EDAF8();
extern f32 D_001D9698 __attribute__((section(".rodata")));
extern f32 D_001D969C __attribute__((section(".rodata")));
/* Draws the loader's picture over rectangle r once it is ready (state 2), with a drop shadow if
   flag 0x40 is set. Returns 0. */
s32 func_003EF5E0(O_3EA078 *widget, f32 *rect) {
    OB_3EA078 *loader = widget->f50;
    s32 color;
    if ((loader->f0 ^ 2) == 0) {
        color = widget->f38;
        if (func_003EDAF8(widget, 0x40)) {
            f32 x1, y1, x0, y0, shadow_dx, shadow_dy, depth, w, h;
            s32 a, b, shadow_color;
            unsigned long tex0;
            PP_3EA078 *picture;
            shadow_dx = widget->f20;
            shadow_dy = widget->f24;
            shadow_color = widget->f28;
            picture = (PP_3EA078 *)((s32 (*)())*(s32 *)((u8 *)loader->vt4 + 0x18))(loader);
            x0 = rect[0] + shadow_dx;
            y0 = rect[1] + shadow_dy;
            x1 = rect[2] + shadow_dx;
            y1 = rect[3] + shadow_dy;
            depth = widget->f2C;
            a = picture->f8;
            b = picture->fC;
            w = x1 - x0;
            h = y1 - y0;
            tex0 = func_0039ACA8((s32)picture);
            func_0038B120((s32)(x0 * D_001D9698), (s32)(y0 * D_001D969C), (s32)(w * D_001D9698), (s32)(h * D_001D969C), 0, 0, a, b, depth, (unsigned long)(u32)shadow_color, tex0);
        }
        {
            f32 x1, y1, x0, y0, depth;
            s32 a, b;
            unsigned long tex0;
            PP_3EA078 *picture;
            picture = (PP_3EA078 *)((s32 (*)())*(s32 *)((u8 *)loader->vt4 + 0x18))(loader);
            x0 = rect[0];
            y0 = rect[1];
            x1 = rect[2] - x0;
            y1 = rect[3] - y0;
            depth = widget->f2C;
            a = picture->f8;
            b = picture->fC;
            tex0 = func_0039ACA8((s32)picture);
            func_0038B120((s32)(x0 * D_001D9698), (s32)(y0 * D_001D969C), (s32)(x1 * D_001D9698), (s32)(y1 * D_001D969C), 0, 0, a, b, depth, (unsigned long)(u32)color, tex0);
        }
    }
    return 0;
}
/* localdecomp:end func_003EF5E0 */

/* localdecomp:start func_003EF7F8 */
typedef struct { u32 c0, c1, c2, c3; } Color_003EF7F8;
typedef struct VT_003EF7F8 {
    u8 pad[0x20];
    void (*fill)(void *o, s32 a1, f32 *rect, s32 one);
} VT_003EF7F8;
typedef struct CVT_003EF7F8 {
    u8 pad[8];
    void (*fade)(void *c, s32 v);
} CVT_003EF7F8;
typedef struct { s32 f0; CVT_003EF7F8 *vt4; } Child_003EF7F8;
typedef struct {
    u8 pad0[8];
    VT_003EF7F8 *vt;
    u8 padC[0x14];
    f32 offx, offy;
    u32 background;
    u8 pad2C[0xC];
    u32 col0, col1, col2, col3;
    u16 count;
    u8 pad4A[2];
    u8 max, t, state;
    u8 pad4F;
    Child_003EF7F8 *child;
} Obj_003EF7F8;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern s32 func_003EDAF8(void *, s32);
extern void func_003EDCF0(void *, f32 *);
extern s32 func_003EF5E0();
extern void func_003EF2E0();
extern void func_0038C310(s32, s32, s32, s32, s32, Color_003EF7F8);

/* Returns a four-corner color set with every corner set to c. */
static __inline__ Color_003EF7F8 colors_003EF7F8(u32 color) {
    return (Color_003EF7F8){ color, color, color, color };
}

/* Draws a rectangle given in screen fractions, with one color per corner. */
static __inline__ void fill_003EF7F8(Color_003EF7F8 colors, f32 x0, f32 y0, f32 x1, f32 y1) {
    func_0038C310((s32)(x0 * D_001D9698), (s32)(y0 * D_001D969C),
                  (s32)(x1 * D_001D9698), (s32)(y1 * D_001D969C), 0, colors);
}

/* Draws an image widget: its sprite or loaded picture, or a flat colored rectangle when there is
   no image. With a loader it also runs the cross-fade (fade out, request the new picture, wait,
   fade in) by scaling the alpha of the corner colors, which are restored afterwards. */
void func_003EF7F8(Obj_003EF7F8 *widget, s32 parent_rect)
{
    f32 rect[4];
    s32 invisible = 0;
    u32 color0 = widget->col0, color1 = widget->col1, color2 = widget->col2, color3 = widget->col3;
    u32 alpha0, alpha1, alpha2, alpha3;
    s32 fade_left;

    if (widget->child != 0) {
        alpha0 = color0 >> 24;
        alpha1 = color1 >> 24;
        alpha2 = color2 >> 24;
        alpha3 = color3 >> 24;
        /* Fade states: 0 shown, 4 fading out, 2 request the new picture, 3 waiting for it, 1
           fading in. */
        switch (widget->state) {
        case 0:
            widget->t = 0;
            break;
        case 4:
            widget->t = widget->t + 1;
            if (widget->max < widget->t) {
                widget->t = widget->max;
                widget->state = 2;
            }
            goto fade;
        case 2:
            widget->child->vt4->fade(widget->child, widget->count - 1);
            widget->state = 3;
        case 3:
            widget->t = widget->max;
            if ((widget->child->f0 ^ 2) == 0) {
                widget->state = 1;
            }
            alpha3 = 0;
            alpha2 = 0;
            alpha1 = 0;
            alpha0 = 0;
            break;
        case 1:
            widget->t = widget->t - 1;
            if (widget->t == 0) {
                widget->state = 0;
                widget->t = 0;
            }
        fade:
            fade_left = widget->max - widget->t;
            alpha0 = (u8)((s32)(alpha0 * fade_left) / widget->max);
            alpha1 = (u8)((s32)(alpha1 * fade_left) / widget->max);
            alpha2 = (u8)((s32)(alpha2 * fade_left) / widget->max);
            alpha3 = (u8)((s32)(alpha3 * fade_left) / widget->max);
            break;
        }
        {
        s32 all_clear = alpha0 == 0 && alpha1 == 0 && alpha2 == 0 && alpha3 == 0;
        widget->col0 = (alpha0 << 24) | (color0 & 0xFFFFFF);
        widget->col1 = (alpha1 << 24) | (color1 & 0xFFFFFF);
        widget->col2 = (alpha2 << 24) | (color2 & 0xFFFFFF);
        widget->col3 = (alpha3 << 24) | (color3 & 0xFFFFFF);
        invisible = all_clear;
        }
    }

    widget->vt->fill(widget, parent_rect, rect, 1);
    func_003EDCF0(widget, rect);
    if (!invisible) {
        s32 draw_plain = 1;

        if (widget->count != 0) {
            if (widget->child != 0) {
                draw_plain = func_003EF5E0(widget, rect);
            } else {
                func_003EF2E0(widget, rect);
                draw_plain = 0;
            }
        }
        if (draw_plain != 0) {
            if (func_003EDAF8(widget, 0x40)) {
                fill_003EF7F8(colors_003EF7F8(widget->background), rect[0] + widget->offx, rect[1] + widget->offy,
                              rect[2] + widget->offx, rect[3] + widget->offy);
            }
            fill_003EF7F8((Color_003EF7F8){ widget->col0, widget->col1, widget->col2, widget->col3 },
                          rect[0], rect[1], rect[2], rect[3]);
        }
    }
    if (widget->child != 0) {
        widget->col0 = color0;
        widget->col1 = color1;
        widget->col2 = color2;
        widget->col3 = color3;
    }
}
/* localdecomp:end func_003EF7F8 */

typedef struct { u8 b[16]; } B16_3EA648;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3EA648;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EFBB0 */
/* US draft of func_003EFBB0 (rac3-uya-decomp func_003EA648, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


typedef struct { u8 b[16]; } B16_3EA648_3EFBB0;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3EA648_3EFBB0;
extern s32 func_0011A264(void *, s32, s32);
extern s32 func_003EDAF8(void *, s32);
extern void func_003EDB40(void *, s32 *, s32 *);
/* Computes an image widget's rectangle inside parent_rect from its position, size and alignment,
   growing it to cover the drop shadow if flag 0x40 is set. */
void func_003EFBB0(O_3EA648_3EFBB0 *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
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
        *(B16_3EA648_3EFBB0 *)shadow_bounds = *(B16_3EA648_3EFBB0 *)bounds;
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
/* localdecomp:end func_003EFBB0 */

/* localdecomp:start func_003EFE10 */
/* Updates an image widget: asks the loader for the current picture when the loader is in state 1
   or 8, then calls the widget's callback with arg1. Returns 0. */
s32 func_003EFE10(void *widget, s32 arg) {
    s32 (*callback)(s32);
    s32 loader_state;
    void *loader;

    if ((*(u16 *)((u8 *)(widget) + 0x48)) != 0) {
        loader = (*(void **)((u8 *)(widget) + 0x50));
        if ((loader != 0) && ((loader_state = (*(s32 *)((u8 *)(loader) + 0)), ((loader_state ^ 1) == 0)) || ((loader_state ^ 8) == 0))) {
            (*(s32 (**)(void *, s32))((u8 *)((*(void **)((u8 *)(loader) + 4))) + 8))(loader, (*(u16 *)((u8 *)(widget) + 0x48)) - 1);
        }
    }
    callback = (*(s32 (**)(s32))((u8 *)(widget) + 0x34));
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003EFE10 */

/* localdecomp:start func_003EFE98 */
/* Sets how many frames the image widget's cross-fade takes; 0 is stored as 1. */
void func_003EFE98(void *widget, s32 frames) {
    *((u8 *)widget + 0x4C) = frames;
    if ((u8)frames == 0) {
        *((u8 *)widget + 0x4C) = 1;
    }
}
/* localdecomp:end func_003EFE98 */
