#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/sprite.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 angle_wrap_front(f32);
extern s32 hud_get_texture(s32, s32);
extern s32 hud_get_texture();
void image_widget_set_fade_frames(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags(void *, s32);
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 mem_set(void *, s32, s32);
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);

/* localdecomp:start func_003EF658 */
/* from frontbin's twin (already C) */
void image_widget_center_on(struct GuiElement *element, f32 *rect) {
    /* The position becomes the center of the rectangle. */
    element->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    element->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EF658 */

/* localdecomp:start func_003EF698 */
typedef struct {
    u8 pad0[0x20];
    f32 shadow_dx, shadow_dy;
    u32 shadow_color;
    f32 rotation;
    u8 pad30[8];
    u32 c0, c1, c2, c3;
    u16 tex, frame;
} GuiSpriteDrawView;
/* Returns a sprite color set with all four corners equal to color. */
static __inline__ SpriteVertexColors fill_3EF698(u32 color) {
    return (SpriteVertexColors){ color, color, color, color };
}
/* Draws the texture over a rectangle given in fractions of the screen, passing the routine its
   center and half size in pixels, the corner colors and `angle_wrap_front` of the angle. */
static __inline__ void draw_3EF698(s32 texture, SpriteVertexColors colors, f32 left, f32 top, f32 right, f32 bottom, f32 angle) {
    extern f32 angle_wrap_front(f32);
    extern void hud_draw_sprite_rotated(s32, f32, f32, f32, f32, const SpriteVertexColors *, f32);
    f32 half_width = (right - left) * 0.5f;
    f32 half_height = (bottom - top) * 0.5f;
    hud_draw_sprite_rotated(texture, (f32)(s32)((left + half_width) * gui_screen_width), (f32)(s32)((top + half_height) * gui_screen_height),
                  (f32)(s32)(half_width * gui_screen_width), (f32)(s32)(half_height * gui_screen_height), &colors, angle_wrap_front(angle));
}
/* Same as draw_3EF698, with the corner colors passed by pointer. */
static __inline__ void drawp_3EF698(s32 texture, SpriteVertexColors *colors, f32 left, f32 top, f32 right, f32 bottom, f32 angle) {
    draw_3EF698(texture, (SpriteVertexColors){ colors->unk_00, colors->c1, colors->c2, colors->c3 }, left, top, right, bottom, angle);
}
/* Draws a sprite's image into rect with its four corner colors and rotation, first as a drop
   shadow when flag 0x40 is set. */
void image_widget_draw_sprite(GuiSpriteDrawView *element, f32 *rect) {
    extern s32 hud_get_texture(s32, s32);
    extern s32 gui_element_test_flags(void *, s32);
    s32 tex = hud_get_texture(element->tex, element->frame);
    SpriteVertexColors colors = (SpriteVertexColors){ element->c0, element->c1, element->c2, element->c3 };
    if (gui_element_test_flags(element, 0x40)) {
        SpriteVertexColors shadow_colors = fill_3EF698(element->shadow_color);
        {
            drawp_3EF698(tex, &shadow_colors, rect[0] + element->shadow_dx, rect[1] + element->shadow_dy, rect[2] + element->shadow_dx, rect[3] + element->shadow_dy, element->rotation);
        }
    }
    drawp_3EF698(tex, &colors, rect[0], rect[1], rect[2], rect[3], element->rotation);
}
/* localdecomp:end func_003EF698 */

extern f32 gui_screen_width __attribute__((section(".rodata")));
extern f32 gui_screen_height __attribute__((section(".rodata")));
extern unsigned long texture_queue_upload(s32);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);


/* localdecomp:start func_003EF998 */
/* the same code as frontbin's `image_widget_draw_loaded` */
s32 image_widget_draw_loaded(ImageLoadedWidget *element, f32 *rect) {
    ImageLoaderView *loader = element->loader;
    s32 color;
    /* Draws the streamed picture only once its object is ready (state 2); the shadow goes first
       when flag 0x40 is set. */
    if ((loader->unk_00 ^ 2) == 0) {
        color = element->color;
        if (gui_element_test_flags(element, 0x40)) {
            f32 x1, y1, x0, y0, ox, oy, sc, w, h;
            s32 a, b, shadow_color;
            unsigned long res;
            ImagePicture *picture;
            ox = element->shadow_dx;
            oy = element->shadow_dy;
            shadow_color = element->shadow_color;
            picture = (ImagePicture *)((s32 (*)())((ImageLoaderViewVt4 *)loader->vt4)->unk_18)(loader);
            x0 = rect[0] + ox;
            y0 = rect[1] + oy;
            x1 = rect[2] + ox;
            y1 = rect[3] + oy;
            sc = element->depth;
            a = picture->unk_08;
            b = picture->unk_0C;
            w = x1 - x0;
            h = y1 - y0;
            res = texture_queue_upload((s32)picture);
            fx_screen_rect_textured_rotated((s32)(x0 * gui_screen_width), (s32)(y0 * gui_screen_height), (s32)(w * gui_screen_width), (s32)(h * gui_screen_height), 0, 0, a, b, sc, (unsigned long)(u32)shadow_color, res);
        }
        {
            f32 x1, y1, x0, y0, sc;
            s32 a, b;
            unsigned long res;
            ImagePicture *picture;
            picture = (ImagePicture *)((s32 (*)())((ImageLoaderViewVt4 *)loader->vt4)->unk_18)(loader);
            x0 = rect[0];
            y0 = rect[1];
            x1 = rect[2] - x0;
            y1 = rect[3] - y0;
            sc = element->depth;
            a = picture->unk_08;
            b = picture->unk_0C;
            res = texture_queue_upload((s32)picture);
            fx_screen_rect_textured_rotated((s32)(x0 * gui_screen_width), (s32)(y0 * gui_screen_height), (s32)(x1 * gui_screen_width), (s32)(y1 * gui_screen_height), 0, 0, a, b, sc, (unsigned long)(u32)color, res);
        }
    }
    return 0;
}
/* localdecomp:end func_003EF998 */

/* localdecomp:start func_003EFBB0 */
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 c1;
    /* 0x08 */ u32 c2;
    /* 0x0C */ u32 c3;
} GuiCornerColorSet;
extern void gui_element_apply_rect_stub(void *, f32 *);
extern s32 image_widget_draw_loaded();
extern void image_widget_draw_sprite();
extern void draw_gradient_rect(s32, s32, s32, s32, s32, GuiCornerColorSet);

/* Returns a color set with all four corners equal to color. */
static __inline__ GuiCornerColorSet colors_003EFBB0(u32 color) {
    return (GuiCornerColorSet){ color, color, color, color };
}

/* Fills a rectangle given in fractions of the screen with the four corner colors. */
static __inline__ void fill_003EFBB0(GuiCornerColorSet colors, f32 left, f32 top, f32 right, f32 bottom) {
    draw_gradient_rect((s32)(left * gui_screen_width), (s32)(top * gui_screen_height),
                  (s32)(right * gui_screen_width), (s32)(bottom * gui_screen_height), 0, colors);
}

/* Draws a sprite element: runs the fade between images (fade out, load, wait, fade in) by
   scaling the corner alphas, draws the picture, or plain colored quads when it has no image,
   then restores the colors. */
void image_widget_draw(struct GuiSpriteElement *element, s32 parent_rect)
{
    f32 bounds[4];
    s32 invisible = 0;
    u32 color0 = element->colours[0], color1 = element->colours[1], color2 = element->colours[2], color3 = element->colours[3];
    u32 alpha0, alpha1, alpha2, alpha3;
    s32 opacity;

    if (element->loader != 0) {
        alpha0 = color0 >> 24;
        alpha1 = color1 >> 24;
        alpha2 = color2 >> 24;
        alpha3 = color3 >> 24;
        /* Fade states: 0 idle, 4 fading the old image out, 2 asking for the new one, 3 waiting
           until it is ready, 1 fading it in. */
        switch (element->fade_state) {
        case 0:
            element->fade_step = 0;
            break;
        case 4:
            element->fade_step = element->fade_step + 1;
            if (element->fade_frames < element->fade_step) {
                element->fade_step = element->fade_frames;
                element->fade_state = 2;
            }
            goto fade;
        case 2:
            element->loader->methods->fade(element->loader, element->image - 1);
            element->fade_state = 3;
        case 3:
            element->fade_step = element->fade_frames;
            if ((element->loader->loader_state ^ 2) == 0) {
                element->fade_state = 1;
            }
            alpha3 = 0;
            alpha2 = 0;
            alpha1 = 0;
            alpha0 = 0;
            break;
        case 1:
            element->fade_step = element->fade_step - 1;
            if (element->fade_step == 0) {
                element->fade_state = 0;
                element->fade_step = 0;
            }
        fade:
            opacity = element->fade_frames - element->fade_step;
            alpha0 = (u8)((s32)(alpha0 * opacity) / element->fade_frames);
            alpha1 = (u8)((s32)(alpha1 * opacity) / element->fade_frames);
            alpha2 = (u8)((s32)(alpha2 * opacity) / element->fade_frames);
            alpha3 = (u8)((s32)(alpha3 * opacity) / element->fade_frames);
            break;
        }
        {
        s32 inv = alpha0 == 0 && alpha1 == 0 && alpha2 == 0 && alpha3 == 0;
        element->colours[0] = (alpha0 << 24) | (color0 & 0xFFFFFF);
        element->colours[1] = (alpha1 << 24) | (color1 & 0xFFFFFF);
        element->colours[2] = (alpha2 << 24) | (color2 & 0xFFFFFF);
        element->colours[3] = (alpha3 << 24) | (color3 & 0xFFFFFF);
        invisible = inv;
        }
    }

    element->methods->get_bounds(element, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(element, bounds);
    if (!invisible) {
        s32 more = 1;

        if (element->image != 0) {
            if (element->loader != 0) {
                more = image_widget_draw_loaded(element, bounds);
            } else {
                image_widget_draw_sprite(element, bounds);
                more = 0;
            }
        }
        if (more != 0) {
            if (gui_element_test_flags(element, 0x40)) {
                fill_003EFBB0(colors_003EFBB0(element->shadow_colour), bounds[0] + element->shadow_x, bounds[1] + element->shadow_y,
                              bounds[2] + element->shadow_x, bounds[3] + element->shadow_y);
            }
            fill_003EFBB0((GuiCornerColorSet){ element->colours[0], element->colours[1], element->colours[2], element->colours[3] },
                          bounds[0], bounds[1], bounds[2], bounds[3]);
        }
    }
    if (element->loader != 0) {
        element->colours[0] = color0;
        element->colours[1] = color1;
        element->colours[2] = color2;
        element->colours[3] = color3;
    }
}
/* localdecomp:end func_003EFBB0 */

/* localdecomp:start func_003EFF68 */
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
typedef struct {
    /* 0x00 */ u8 b[16];
} GuiBoundsCopy;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} GuiSpriteBoundsView;

/* Works out a sprite's rectangle from its position (a fraction of the parent rectangle), size
   and, when flag is set, alignment; with flag 0x40 the rectangle is widened to take in the drop
   shadow. */
void image_widget_get_bounds(GuiSpriteBoundsView *element, f32 *parent_rect, f32 *bounds, s32 align) {
    f32 sy = 2.0f;
    f32 ay = 0.0f;
    f32 sx = 2.0f;
    f32 ax = 0.0f;
    f32 shadow_bounds[4];
    f32 x0, y0, h, dx, dy;
    s32 horizontal, vertical;
    if (align) do {
        horizontal = 0;
        vertical = 0;
        gui_element_get_alignment_front(element, &horizontal, &vertical);
        if (horizontal != 3) {
            if (horizontal == 1) {
                ax = 1.0f;
            } else {
                sx = 2.0f;
                ax = -1.0f;
            }
        }
        if (vertical != 3) {
            if (vertical == 2) {
                sy = 2.0f;
                ay = -1.0f;
            } else {
                sy = 2.0f;
                ay = 1.0f;
            }
        }
    } while (0);
    x0 = element->unk_10;
    x0 = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    y0 = element->unk_14;
    y0 = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    bounds[0] = (x0 - element->unk_18 / sx) + (ax * element->unk_18) / sx;
    h = element->unk_1C;
    bounds[1] = (y0 - h / sy) + (ay * h) / sy;
    bounds[2] = bounds[0] + element->unk_18;
    bounds[3] = bounds[1] + element->unk_1C;
    if (gui_element_test_flags(element, 0x40)) {
        dx = element->unk_20;
        dy = element->unk_24;
        mem_set(shadow_bounds, 0, 0x10);
        *(GuiBoundsCopy *)shadow_bounds = *(GuiBoundsCopy *)bounds;
        shadow_bounds[0] += dx;
        shadow_bounds[2] += dx;
        shadow_bounds[1] += dy;
        shadow_bounds[3] += dy;
        bounds[0] = (shadow_bounds[0] < bounds[0]) ? shadow_bounds[0] : bounds[0];
        bounds[2] = (bounds[2] < shadow_bounds[2]) ? shadow_bounds[2] : bounds[2];
        bounds[3] = (bounds[3] < shadow_bounds[3]) ? shadow_bounds[3] : bounds[3];
        bounds[1] = (shadow_bounds[1] < bounds[1]) ? shadow_bounds[1] : bounds[1];
    }
}
/* localdecomp:end func_003EFF68 */

/* localdecomp:start func_003F01C8 */
/*
 * If the sprite's image object is in state 1 or 8, asks it to load the current image; then calls
 * the callback, if any, with arg. Returns 0.
 */
s32 image_widget_update(struct GuiSpriteElement *element, s32 arg) {
    s32 (*callback_fn)(s32);
    s32 loader_state;
    struct GuiSpriteLoader *loader;

    if ((element->image) != 0) {
        loader = (element->loader);
        if ((loader != 0) && ((loader_state = (loader->loader_state), ((loader_state ^ 1) == 0)) || ((loader_state ^ 8) == 0))) {
            (*(s32 (**)(void *, s32))((u8 *)((loader->methods)) + 8))(loader, (element->image) - 1);
        }
    }
    callback_fn = ((*(s32 (**)(s32))&element->on_update));
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F01C8 */

/* localdecomp:start func_003F0250 */
/* Sets how many frames each half of a sprite's image fade lasts; 0 is stored as 1. */
void image_widget_set_fade_frames(void *element, s32 frames) {
    *((u8 *)element + 0x4C) = frames;
    if ((u8)frames == 0) {
        *((u8 *)element + 0x4C) = 1;
    }
}
/* localdecomp:end func_003F0250 */
