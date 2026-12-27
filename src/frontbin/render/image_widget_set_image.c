#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/image_widget_set_image.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/sprite.h"
#include "structs/render_types.h"
#include "structs/text_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 angle_wrap_front(f32);
extern s32 hud_get_texture(s32, s32);
extern s32 hud_get_texture();
void image_widget_set_fade_frames(void *, s32);
extern void image_widget_set_image();
/* --- end of declarations from other files --- */

extern s32 gui_element_test_flags(void *, s32);
extern void image_widget_set_colors();

extern void image_widget_set_colors(struct GuiSpriteElement *, s32, s32, s32, s32);

/* localdecomp:start func_003EF1B8 */
typedef struct S_003E9C50_obj S_003E9C50_obj;
struct S_003E9C50_obj {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ TextBoxWidgetUpdateView *vt;
};

/* Changes the image widget's picture (0 for none; otherwise the loader's picture index plus
   one). With a loader, the new picture is either requested at once or, with widget flag 0x8000,
   the old one is faded out first. */
void image_widget_set_image(ImageSetWidget *widget, s32 image) {
    S_003E9C50_obj *loader;

    if (widget->image != image) {
        widget->image = image;
        if ((u16)image != 0) {
            loader = widget->loader;
            if (loader != 0) {
                if ((loader->unk_00 ^ 4) == 0) {
                    loader->vt->unk_0C(loader);
                }
                if (widget->unk_0C & 0x8000) {
                    widget->unk_4E = 4;
                    return;
                }
                widget->loader->vt->unk_08(widget->loader, image - 1);
            }
        }
    }
}
/* localdecomp:end func_003EF1B8 */

/* localdecomp:start func_003EF250 */
__asm__(".extern D_001D9760_g, 4");
extern s32 gui_sprite_class_id;
extern s32 gui_element_is_kind_front(s32, s32);
/* Returns whether the image widget is of type id k: its own id, or one its base class accepts. */
s32 image_widget_is_a(s32 widget, s32 type_id) {
    if (type_id != gui_sprite_class_id) return gui_element_is_kind_front(widget, type_id);
    return 1;
}
/* localdecomp:end func_003EF250 */

/* localdecomp:start func_003EF280 */
/* Returns the type id of the image widget. */
s32 image_widget_get_type(void) {
    return gui_sprite_class_id;
}
/* localdecomp:end func_003EF280 */

/* localdecomp:start func_003EF288 */
/* Sets the image widget's four corner colors. */
void image_widget_set_colors(struct GuiSpriteElement *widget, s32 color0, s32 color1, s32 color2, s32 color3) {
    widget->colours[0] = color0;
    widget->colours[1] = color1;
    widget->colours[2] = color2;
    widget->colours[3] = color3;
}
/* localdecomp:end func_003EF288 */

/* localdecomp:start func_003EF2A0 */
/* Moves the image widget's position to the center of rect (left, top, right, bottom). */
void image_widget_center_on(struct GuiElement *widget, f32 *rect) {
    widget->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    widget->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EF2A0 */

/* localdecomp:start func_003EF2E0 */
typedef struct {
    u8 pad0[0x20];
    f32 ox, oy;
    u32 color;
    f32 depth;
    u8 pad30[8];
    u32 c0, c1, c2, c3;
    u16 tex, frame;
} ImageSpriteWidget;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
/* Returns a sprite color set with all four corners set to c. */
static __inline__ SpriteVertexColors fill_3EF2E0(u32 color) {
    return (SpriteVertexColors){ color, color, color, color };
}
/* Draws texture tex to fill a rectangle given in screen fractions, passing the sprite its center
   and half size in pixels. */
static __inline__ void draw_3EF2E0(s32 tex, SpriteVertexColors colors, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth) {
    extern f32 angle_wrap_front(f32);
    extern void hud_draw_sprite_rotated(s32, f32, f32, f32, f32, const SpriteVertexColors *, f32);
    f32 half_width = (x1 - x0) * 0.5f;
    f32 half_height = (y1 - y0) * 0.5f;
    hud_draw_sprite_rotated(tex, (f32)(s32)((x0 + half_width) * gui_screen_width), (f32)(s32)((y0 + half_height) * gui_screen_height),
                  (f32)(s32)(half_width * gui_screen_width), (f32)(s32)(half_height * gui_screen_height), &colors, angle_wrap_front(depth));
}
/* Same as draw_3EF2E0, with the colors passed by pointer. */
static __inline__ void drawp_3EF2E0(s32 tex, SpriteVertexColors *colors, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth) {
    draw_3EF2E0(tex, (SpriteVertexColors){ colors->unk_00, colors->c1, colors->c2, colors->c3 }, x0, y0, x1, y1, depth);
}
/* Draws the image widget's sprite over rectangle r in its corner colors, preceded by an offset
   drop shadow if flag 0x40 is set. */
void image_widget_draw_sprite(ImageSpriteWidget *widget, f32 *rect) {
    extern s32 hud_get_texture(s32, s32);
    extern s32 gui_element_test_flags(void *, s32);
    s32 tex = hud_get_texture(widget->tex, widget->frame);
    SpriteVertexColors colors = (SpriteVertexColors){ widget->c0, widget->c1, widget->c2, widget->c3 };
    if (gui_element_test_flags(widget, 0x40)) {
        SpriteVertexColors shadow_colors = fill_3EF2E0(widget->color);
        {
            drawp_3EF2E0(tex, &shadow_colors, rect[0] + widget->ox, rect[1] + widget->oy, rect[2] + widget->ox, rect[3] + widget->oy, widget->depth);
        }
    }
    drawp_3EF2E0(tex, &colors, rect[0], rect[1], rect[2], rect[3], widget->depth);
}
/* localdecomp:end func_003EF2E0 */

extern unsigned long texture_queue_upload(s32);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);
/* localdecomp:start func_003EF5E0 */
extern s32 gui_element_test_flags();
extern f32 gui_screen_width __attribute__((section(".rodata")));
extern f32 gui_screen_height __attribute__((section(".rodata")));


/* Draws the loader's picture over rectangle r once it is ready (state 2), with a drop shadow if
   flag 0x40 is set. Returns 0. */
s32 image_widget_draw_loaded(ImageLoadedWidget *widget, f32 *rect) {
    ImageLoaderView *loader = widget->loader;
    s32 color;
    if ((loader->unk_00 ^ 2) == 0) {
        color = widget->color;
        if (gui_element_test_flags(widget, 0x40)) {
            f32 x1, y1, x0, y0, shadow_dx, shadow_dy, depth, w, h;
            s32 a, b, shadow_color;
            unsigned long tex0;
            ImagePicture *picture;
            shadow_dx = widget->shadow_dx;
            shadow_dy = widget->shadow_dy;
            shadow_color = widget->shadow_color;
            picture = (ImagePicture *)((s32 (*)())((ImageLoaderViewVt4 *)loader->vt4)->unk_18)(loader);
            x0 = rect[0] + shadow_dx;
            y0 = rect[1] + shadow_dy;
            x1 = rect[2] + shadow_dx;
            y1 = rect[3] + shadow_dy;
            depth = widget->depth;
            a = picture->unk_08;
            b = picture->unk_0C;
            w = x1 - x0;
            h = y1 - y0;
            tex0 = texture_queue_upload((s32)picture);
            fx_screen_rect_textured_rotated((s32)(x0 * gui_screen_width), (s32)(y0 * gui_screen_height), (s32)(w * gui_screen_width), (s32)(h * gui_screen_height), 0, 0, a, b, depth, (unsigned long)(u32)shadow_color, tex0);
        }
        {
            f32 x1, y1, x0, y0, depth;
            s32 a, b;
            unsigned long tex0;
            ImagePicture *picture;
            picture = (ImagePicture *)((s32 (*)())((ImageLoaderViewVt4 *)loader->vt4)->unk_18)(loader);
            x0 = rect[0];
            y0 = rect[1];
            x1 = rect[2] - x0;
            y1 = rect[3] - y0;
            depth = widget->depth;
            a = picture->unk_08;
            b = picture->unk_0C;
            tex0 = texture_queue_upload((s32)picture);
            fx_screen_rect_textured_rotated((s32)(x0 * gui_screen_width), (s32)(y0 * gui_screen_height), (s32)(x1 * gui_screen_width), (s32)(y1 * gui_screen_height), 0, 0, a, b, depth, (unsigned long)(u32)color, tex0);
        }
    }
    return 0;
}
/* localdecomp:end func_003EF5E0 */

/* localdecomp:start func_003EF7F8 */
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 c1;
    /* 0x08 */ u32 c2;
    /* 0x0C */ u32 c3;
} ImageCornerColors;
typedef struct ImageWidgetVtable {
    u8 pad[0x20];
    void (*fill)(void *o, s32 a1, f32 *rect, s32 one);
} ImageWidgetVtable;
typedef struct ImageLoaderVtable {
    u8 pad[8];
    void (*fade)(void *c, s32 v);
} ImageLoaderVtable;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ ImageLoaderVtable *vt4;
} ImageLoader;
typedef struct {
    u8 pad0[8];
    ImageWidgetVtable *vt;
    u8 padC[0x14];
    f32 offx, offy;
    u32 background;
    u8 pad2C[0xC];
    u32 col0, col1, col2, col3;
    u16 count;
    u8 pad4A[2];
    u8 max, max2, state;
    u8 pad4F;
    ImageLoader *child;
} ImageWidget;
extern void gui_element_apply_rect_stub(void *, f32 *);
extern s32 image_widget_draw_loaded();
extern void image_widget_draw_sprite();
extern void draw_gradient_rect(s32, s32, s32, s32, s32, ImageCornerColors);

/* Returns a four-corner color set with every corner set to c. */
static __inline__ ImageCornerColors colors_003EF7F8(u32 color) {
    return (ImageCornerColors){ color, color, color, color };
}

/* Draws a rectangle given in screen fractions, with one color per corner. */
static __inline__ void fill_003EF7F8(ImageCornerColors colors, f32 x0, f32 y0, f32 x1, f32 y1) {
    draw_gradient_rect((s32)(x0 * gui_screen_width), (s32)(y0 * gui_screen_height),
                  (s32)(x1 * gui_screen_width), (s32)(y1 * gui_screen_height), 0, colors);
}

/* Draws an image widget: its sprite or loaded picture, or a flat colored rectangle when there is
   no image. With a loader it also runs the cross-fade (fade out, request the new picture, wait,
   fade in) by scaling the alpha of the corner colors, which are restored afterwards. */
void image_widget_draw(ImageWidget *widget, s32 parent_rect)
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
            widget->max2 = 0;
            break;
        case 4:
            widget->max2 = widget->max2 + 1;
            if (widget->max < widget->max2) {
                widget->max2 = widget->max;
                widget->state = 2;
            }
            goto fade;
        case 2:
            widget->child->vt4->fade(widget->child, widget->count - 1);
            widget->state = 3;
        case 3:
            widget->max2 = widget->max;
            if ((widget->child->unk_00 ^ 2) == 0) {
                widget->state = 1;
            }
            alpha3 = 0;
            alpha2 = 0;
            alpha1 = 0;
            alpha0 = 0;
            break;
        case 1:
            widget->max2 = widget->max2 - 1;
            if (widget->max2 == 0) {
                widget->state = 0;
                widget->max2 = 0;
            }
        fade:
            fade_left = widget->max - widget->max2;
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
    gui_element_apply_rect_stub(widget, rect);
    if (!invisible) {
        s32 draw_plain = 1;

        if (widget->count != 0) {
            if (widget->child != 0) {
                draw_plain = image_widget_draw_loaded(widget, rect);
            } else {
                image_widget_draw_sprite(widget, rect);
                draw_plain = 0;
            }
        }
        if (draw_plain != 0) {
            if (gui_element_test_flags(widget, 0x40)) {
                fill_003EF7F8(colors_003EF7F8(widget->background), rect[0] + widget->offx, rect[1] + widget->offy,
                              rect[2] + widget->offx, rect[3] + widget->offy);
            }
            fill_003EF7F8((ImageCornerColors){ widget->col0, widget->col1, widget->col2, widget->col3 },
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

extern s32 mem_set(void *, s32, s32);
/* localdecomp:start func_003EFBB0 */
/* Not carried: flags: the US matched it with `@ps2as` (a single-function override). */


typedef struct {
    /* 0x00 */ u8 b[16];
} ImageRectCopy;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_dx;
    /* 0x24 */ f32 shadow_dy;
} ImageWidgetPlacement;
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
/* Computes an image widget's rectangle inside parent_rect from its position, size and alignment,
   growing it to cover the drop shadow if flag 0x40 is set. */
void image_widget_get_bounds(ImageWidgetPlacement *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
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
    bounds[0] = (x - widget->unk_18 / divisor_x) + (anchor_x * widget->unk_18) / divisor_x;
    height = widget->height;
    bounds[1] = (y - height / divisor_y) + (anchor_y * height) / divisor_y;
    bounds[2] = bounds[0] + widget->unk_18;
    bounds[3] = bounds[1] + widget->height;
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->shadow_dx;
        shadow_dy = widget->shadow_dy;
        mem_set(shadow_bounds, 0, 0x10);
        *(ImageRectCopy *)shadow_bounds = *(ImageRectCopy *)bounds;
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
s32 image_widget_update(struct GuiSpriteElement *widget, s32 arg) {
    s32 (*callback)(s32);
    s32 loader_state;
    struct GuiSpriteLoader *loader;

    if ((widget->image) != 0) {
        loader = (widget->loader);
        if ((loader != 0) && ((loader_state = (loader->loader_state), ((loader_state ^ 1) == 0)) || ((loader_state ^ 8) == 0))) {
            (*(s32 (**)(void *, s32))((u8 *)((loader->methods)) + 8))(loader, (widget->image) - 1);
        }
    }
    callback = ((*(s32 (**)(s32))&widget->on_update));
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003EFE10 */

/* localdecomp:start func_003EFE98 */
/* Sets how many frames the image widget's cross-fade takes; 0 is stored as 1. */
void image_widget_set_fade_frames(void *widget, s32 frames) {
    *((u8 *)widget + 0x4C) = frames;
    if ((u8)frames == 0) {
        *((u8 *)widget + 0x4C) = 1;
    }
}
/* localdecomp:end func_003EFE98 */
