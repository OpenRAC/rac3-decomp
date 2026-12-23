#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_frame_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *image_widget_construct();
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_type_id;
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern s32 func_0011A264(void *, s32, s32);
extern void gui_element_init(void);
extern s32 gui_element_is_kind_front(s32, s32);

/* localdecomp:start func_003EEBF8 */
typedef struct { u32 c0, c1, c2, c3; } GuiCornerColors;     /* one colour per corner */
typedef struct GuiFrameElement GuiFrameElement;
typedef struct { u8 p0[0x20]; void (*rect)(GuiFrameElement *, s32, f32 *, s32); } GuiFrameElementVtable;
struct GuiFrameElement {
    u8 p0[8];
    GuiFrameElementVtable *vt;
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
extern void draw_gradient_rect(s32, s32, s32, s32, unsigned long, GuiCornerColors);

/* Returns a color set with all four corners equal to color. */
static __inline__ GuiCornerColors colors_003EEBF8(u32 color) {
    return (GuiCornerColors){ color, color, color, color };
}

/* Fills a rectangle given in fractions of the screen with the four corner colors. */
static __inline__ void fill_003EEBF8(GuiCornerColors colors, f32 left, f32 top, f32 right, f32 bottom) {
    draw_gradient_rect((s32)(left * gui_screen_width), (s32)(top * gui_screen_height),
                           (s32)(right * gui_screen_width), (s32)(bottom * gui_screen_height), 0, colors);
}

/* Draws a frame element as four bars (left, right, top, bottom) round its rectangle within the
   parent rectangle, each first drawn as a drop shadow when flag 0x40 is set. */
void frame_widget_draw(GuiFrameElement *element, s32 parent_rect) {
    f32 bounds[4];

    element->vt->rect(element, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(element, bounds);
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1] + element->height;
        f32 x1 = x0 + element->width;
        f32 y1 = bounds[3] - element->height;
        clamp_f32_in_place(&y0, bounds[1], element->mid_y);
        clamp_f32_in_place(&x1, bounds[0], element->mid_x);
        clamp_f32_in_place(&y1, element->mid_y, bounds[3]);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_dx;
            f32 dy = element->shadow_dy;
            fill_003EEBF8(colors_003EEBF8(element->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->color, element->color, element->color, element->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[2] - element->width;
        f32 y0 = bounds[1] + element->height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3] - element->height;
        clamp_f32_in_place(&y0, bounds[1], element->mid_y);
        clamp_f32_in_place(&x0, element->mid_x, bounds[2]);
        clamp_f32_in_place(&y1, element->mid_y, bounds[3]);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_dx;
            f32 dy = element->shadow_dy;
            fill_003EEBF8(colors_003EEBF8(element->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->color, element->color, element->color, element->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1];
        f32 x1 = bounds[2];
        f32 y1 = y0 + element->height;
        clamp_f32_in_place(&y1, y0, element->mid_y);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_dx;
            f32 dy = element->shadow_dy;
            fill_003EEBF8(colors_003EEBF8(element->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->color, element->color, element->color, element->color }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[3] - element->height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3];
        clamp_f32_in_place(&y0, element->mid_y, bounds[3]);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_dx;
            f32 dy = element->shadow_dy;
            fill_003EEBF8(colors_003EEBF8(element->shadow_color), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->color, element->color, element->color, element->color }, x0, y0, x1, y1);
    }
}
/* localdecomp:end func_003EEBF8 */

typedef struct { u8 b[16]; } B16_3E98B8;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E98B8;
extern s32 func_0011A264(void *, s32, s32);
/* localdecomp:start func_003EF1D8 */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gui_element_get_alignment_front();
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
typedef struct { u8 b[16]; } WidgetRectCopy;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } GuiTextBoxLayout;
extern s32 gui_element_test_flags();
extern s32 func_0011A264(void *, s32, s32);
extern s32 gui_element_test_flags(void *, s32);
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);

/* Works out a frame's rectangle from its position (a fraction of the parent rectangle), size
   and, when flag is set, alignment; with flag 0x40 the rectangle is widened to take in the drop
   shadow. */
void frame_widget_get_bounds(GuiTextBoxLayout *element, f32 *parent_rect, f32 *bounds, s32 align) {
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
    x0 = element->f10;
    x0 = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    y0 = element->f14;
    y0 = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    bounds[0] = (x0 - element->f18 / sx) + (ax * element->f18) / sx;
    h = element->f1C;
    bounds[1] = (y0 - h / sy) + (ay * h) / sy;
    bounds[2] = bounds[0] + element->f18;
    bounds[3] = bounds[1] + element->f1C;
    if (gui_element_test_flags(element, 0x40)) {
        dx = element->f20;
        dy = element->f24;
        func_0011A264(shadow_bounds, 0, 0x10);
        *(WidgetRectCopy *)shadow_bounds = *(WidgetRectCopy *)bounds;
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
/* localdecomp:end func_003EF1D8 */

/* localdecomp:start func_003EF438 */
/* Calls the callback stored at +0x2C, if there is one, with arg. Returns 0. */
s32 frame_widget_update(void *element, s32 arg) {
    void (*callback_fn)(s32) = *(void (**)(s32))((u8 *)element + 0x2C);
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003EF438 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EF468);

/* localdecomp:start func_003EF470 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destructor of a frame: puts back the root object's vtable and frees the memory when bit 0 of
   the flags argument is set. */
void frame_widget_destroy(u8 *element, s32 destroy_flags) {
    *(void **)(element + 8) = gui_object_vtable;
    if (destroy_flags & 1) operator_delete(element);
}
/* localdecomp:end func_003EF470 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EF4A0);

/* localdecomp:start func_003EF4C8 */
extern void image_widget_set_image();
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern void gui_element_init(void);
extern u8 gui_sprite_vtable[];
/* Constructs a sprite element: a base element of half the parent's size with no image, color
   0x80F00000 on all four corners and a 10-frame fade. Returns it. */
void *image_widget_construct(void *element)
{
  void **new_var;
  gui_element_init();
  *((s32 *) (((u8 *) element) + 0x2C)) = 0;
  *((s32 **) (((u8 *) element) + 8)) = gui_sprite_vtable;
  *((s32 *) (((u8 *) element) + 0x30)) = 0;
  *((s32 *) (((u8 *) element) + 0x38)) = 0x80808080;
  *((s32 *) (((u8 *) element) + 0x3C)) = 0x80808080;
  *((s32 *) (((u8 *) element) + 0x40)) = 0x80808080;
  *((s32 *) (((u8 *) element) + 0x44)) = 0x80808080;
  image_widget_set_colors(element, 0x80F00000, 0x80F00000, 0x80F00000, 0x80F00000);
  *((s32 *) (((u8 *) element) + 0x50)) = 0;
  *((f32 *) (((u8 *) element) + 0x18)) = 0.5f;
  *((f32 *) (((u8 *) element) + 0x1C)) = 0.5f;
  image_widget_set_image(element, 0);
  new_var = &element;
  *((s8 *) (((u8 *) (*new_var)) + 0x4C)) = 0xA;
  *((s16 *) (((u8 *) (*new_var)) + 0x4A)) = 0;
  *((s32 *) (((u8 *) (*new_var)) + 0x34)) = 0;
  *((s8 *) (((u8 *) (*new_var)) + 0x4E)) = 0;
  *((s8 *) (((u8 *) (*new_var)) + 0x4D)) = 0;
  return *new_var;
}
/* localdecomp:end func_003EF4C8 */

/* localdecomp:start func_003EF570 */
typedef struct S_003E9C50_obj S_003E9C50_obj;
typedef struct {
    u8 pad0[8];
    void (*f8)(S_003E9C50_obj *, s32);
    void (*fC)(S_003E9C50_obj *);
} S_003E9C50_vt;
struct S_003E9C50_obj { s32 f0; S_003E9C50_vt *vt; };
typedef struct {
    u8 pad0[0xC]; s32 fC; u8 pad10[0x38]; u16 f48; u8 pad4A[4]; s8 f4E; u8 pad4F; S_003E9C50_obj *f50;
} ImageSetWidget;

/* Changes a sprite's image key. If it has a streamed image object, either starts a fade to the
   new image (flag 0x8000) or asks the object for image key - 1 at once. */
void image_widget_set_image(ImageSetWidget *element, s32 image) {
    S_003E9C50_obj *loader;

    if (element->f48 != image) {
        element->f48 = image;
        if ((u16)image != 0) {
            loader = element->f50;
            if (loader != 0) {
                if ((loader->f0 ^ 4) == 0) {
                    loader->vt->fC(loader);
                }
                if (element->fC & 0x8000) {
                    element->f4E = 4;
                    return;
                }
                element->f50->vt->f8(element->f50, image - 1);
            }
        }
    }
}
/* localdecomp:end func_003EF570 */

/* localdecomp:start func_003EF608 */
extern s32 gui_sprite_type_id;
extern s32 gui_element_is_kind_front(s32, s32);
/* Returns whether the element is a sprite for type_id (`gui_sprite_type_id`), falling back on the plain
   element's test. */
s32 image_widget_is_a(s32 element, s32 type_id) {
    if (type_id != gui_sprite_type_id) return gui_element_is_kind_front(element, type_id);
    return 1;
}
/* localdecomp:end func_003EF608 */

/* localdecomp:start func_003EF638 */
extern s32 gui_sprite_type_id;
/* Returns the sprite element's type id. */
s32 image_widget_get_type(void) {
    return gui_sprite_type_id;
}
/* localdecomp:end func_003EF638 */

/* localdecomp:start func_003EF640 */
/* Sets the colors of a sprite's four corners. */
void image_widget_set_colors(void *element, s32 color0, s32 color1, s32 color2, s32 color3) {
    *(s32 *)((u8 *)element + 0x38) = color0;
    *(s32 *)((u8 *)element + 0x3c) = color1;
    *(s32 *)((u8 *)element + 0x40) = color2;
    *(s32 *)((u8 *)element + 0x44) = color3;
}
/* localdecomp:end func_003EF640 */
