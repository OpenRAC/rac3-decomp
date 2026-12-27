#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_frame_draw.h"
#include "structs/boot_elf_records.h"
#include "structs/frontbin_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/render_types.h"
#include "structs/text_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *image_widget_construct();
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_type_id;
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern s32 mem_set(void *, s32, s32);
extern void gui_element_init(void);
extern s32 gui_element_is_kind_front(s32, s32);

/* localdecomp:start func_003EEBF8 */
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 c1;
    /* 0x08 */ u32 c2;
    /* 0x0C */ u32 c3;
} GuiCornerColors;     /* one colour per corner */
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
void frame_widget_draw(struct GuiFrameElement *element, s32 parent_rect) {
    f32 bounds[4];

    element->methods->get_bounds(element, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(element, bounds);
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1] + element->bar_height;
        f32 x1 = x0 + element->bar_width;
        f32 y1 = bounds[3] - element->bar_height;
        clamp_f32_in_place(&y0, bounds[1], element->y);
        clamp_f32_in_place(&x1, bounds[0], element->x);
        clamp_f32_in_place(&y1, element->y, bounds[3]);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_x;
            f32 dy = element->shadow_y;
            fill_003EEBF8(colors_003EEBF8(element->shadow_colour), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->colour, element->colour, element->colour, element->colour }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[2] - element->bar_width;
        f32 y0 = bounds[1] + element->bar_height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3] - element->bar_height;
        clamp_f32_in_place(&y0, bounds[1], element->y);
        clamp_f32_in_place(&x0, element->x, bounds[2]);
        clamp_f32_in_place(&y1, element->y, bounds[3]);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_x;
            f32 dy = element->shadow_y;
            fill_003EEBF8(colors_003EEBF8(element->shadow_colour), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->colour, element->colour, element->colour, element->colour }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1];
        f32 x1 = bounds[2];
        f32 y1 = y0 + element->bar_height;
        clamp_f32_in_place(&y1, y0, element->y);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_x;
            f32 dy = element->shadow_y;
            fill_003EEBF8(colors_003EEBF8(element->shadow_colour), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->colour, element->colour, element->colour, element->colour }, x0, y0, x1, y1);
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[3] - element->bar_height;
        f32 x1 = bounds[2];
        f32 y1 = bounds[3];
        clamp_f32_in_place(&y0, element->y, bounds[3]);
        if (gui_element_test_flags(element, 0x40)) {
            f32 dx = element->shadow_x;
            f32 dy = element->shadow_y;
            fill_003EEBF8(colors_003EEBF8(element->shadow_colour), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        fill_003EEBF8((GuiCornerColors){ element->colour, element->colour, element->colour, element->colour }, x0, y0, x1, y1);
    }
}
/* localdecomp:end func_003EEBF8 */

/* localdecomp:start func_003EF1D8 */
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);

/* Works out a frame's rectangle from its position (a fraction of the parent rectangle), size
   and, when flag is set, alignment; with flag 0x40 the rectangle is widened to take in the drop
   shadow. */
void frame_widget_get_bounds(struct GuiTextBoxElement *element, f32 *parent_rect, f32 *bounds, s32 align) {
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
    x0 = element->x;
    x0 = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    y0 = element->y;
    y0 = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    bounds[0] = (x0 - element->width / sx) + (ax * element->width) / sx;
    h = element->height;
    bounds[1] = (y0 - h / sy) + (ay * h) / sy;
    bounds[2] = bounds[0] + element->width;
    bounds[3] = bounds[1] + element->height;
    if (gui_element_test_flags(element, 0x40)) {
        dx = element->shadow_x;
        dy = element->shadow_y;
        mem_set(shadow_bounds, 0, 0x10);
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
/* Calls the callback stored, if there is one, with arg. Returns 0. */
s32 frame_widget_update(void *element, s32 arg) {
    void (*callback_fn)(s32) = (void (*)(s32)) ((struct GuiFrameElement *) element)->children;
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003EF438 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EF468);

/* localdecomp:start func_003EF470 */
extern s32 operator_delete();
/* Destructor of a frame: puts back the root object's vtable and frees the memory when bit 0 of
   the flags argument is set. */
void frame_widget_destroy(struct BarWidgetDestroyRecord *element, s32 destroy_flags) {
    element->block_8 = gui_object_vtable;
    if (destroy_flags & 1) operator_delete(element);
}
/* localdecomp:end func_003EF470 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EF4A0);

/* localdecomp:start func_003EF4C8 */
extern void image_widget_set_image();
extern void image_widget_set_colors(struct GuiSpriteElement *, s32, s32, s32, s32);
extern u8 gui_sprite_vtable[];
/* Constructs a sprite element: a base element of half the parent's size with no image, color
   0x80F00000 on all four corners and a 10-frame fade. Returns it. */
void *image_widget_construct(struct GuiSpriteElement *element)
{
  void **new_var;
  gui_element_init();
  element->children = 0;
  element->methods = gui_sprite_vtable;
  element->unk_30 = 0;
  element->colours[0] = 0x80808080;
  element->colours[1] = 0x80808080;
  element->colours[2] = 0x80808080;
  element->colours[3] = 0x80808080;
  image_widget_set_colors(element, 0x80F00000, 0x80F00000, 0x80F00000, 0x80F00000);
  element->loader = 0;
  element->width = 0.5f;
  element->height = 0.5f;
  image_widget_set_image(element, 0);
  new_var = &element;
  ((struct GuiSpriteElement *) (*new_var))->fade_frames = 0xA;
  ((struct GuiSpriteElement *) (*new_var))->unk_4A = 0;
  ((struct GuiSpriteElement *) (*new_var))->on_update = 0;
  ((struct GuiSpriteElement *) (*new_var))->fade_state = 0;
  ((struct GuiSpriteElement *) (*new_var))->fade_step = 0;
  return *new_var;
}
/* localdecomp:end func_003EF4C8 */

/* localdecomp:start func_003EF570 */
typedef struct S_003E9C50_obj S_003E9C50_obj;
struct S_003E9C50_obj {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ TextBoxWidgetUpdateView *vt;
};

/* Changes a sprite's image key. If it has a streamed image object, either starts a fade to the
   new image (flag 0x8000) or asks the object for image key - 1 at once. */
void image_widget_set_image(ImageSetWidget *element, s32 image) {
    S_003E9C50_obj *loader;

    if (element->image != image) {
        element->image = image;
        if ((u16)image != 0) {
            loader = element->loader;
            if (loader != 0) {
                if ((loader->unk_00 ^ 4) == 0) {
                    loader->vt->unk_0C(loader);
                }
                if (element->unk_0C & 0x8000) {
                    element->unk_4E = 4;
                    return;
                }
                element->loader->vt->unk_08(element->loader, image - 1);
            }
        }
    }
}
/* localdecomp:end func_003EF570 */

/* localdecomp:start func_003EF608 */
/* Returns whether the element is a sprite for type_id (`gui_sprite_type_id`), falling back on the plain
   element's test. */
s32 image_widget_is_a(s32 element, s32 type_id) {
    if (type_id != gui_sprite_type_id) return gui_element_is_kind_front(element, type_id);
    return 1;
}
/* localdecomp:end func_003EF608 */

/* localdecomp:start func_003EF638 */
/* Returns the sprite element's type id. */
s32 image_widget_get_type(void) {
    return gui_sprite_type_id;
}
/* localdecomp:end func_003EF638 */

/* localdecomp:start func_003EF640 */
/* Sets the colors of a sprite's four corners. */
void image_widget_set_colors(struct GuiSpriteElement *element, s32 color0, s32 color1, s32 color2, s32 color3) {
    element->colours[0] = color0;
    element->colours[1] = color1;
    element->colours[2] = color2;
    element->colours[3] = color3;
}
/* localdecomp:end func_003EF640 */
