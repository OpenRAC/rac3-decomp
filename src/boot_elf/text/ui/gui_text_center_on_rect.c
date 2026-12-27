#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_center_on_rect.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/text_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 gui_element_test_flags();
extern s32 gui_element_test_flags(void *, s32);
extern f32 gui_screen_width;
extern f32 gui_screen_height;
void **gui_manager_pool(s32 *, s32);
typedef struct ContainerDrawWidget O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} WidgetBoundsVtable;
typedef struct ContainerDrawWidget { u8 unk_00[8]; WidgetBoundsVtable *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } ContainerDrawWidget;
extern void gui_element_apply_rect_stub();

/* localdecomp:start func_003F03B0 */
/* Moves the element to the center of a rectangle. */
void text_widget_center_on(struct GuiElement *element, f32 *rect) {
    element->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    element->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003F03B0 */

/* localdecomp:start func_003F03F0 */
extern f32 gui_font_center_offset;
extern void font_draw_string(f32, f32, f32, f32, unsigned long, s32, s32, s32, s32, unsigned long, f32, f32);

/* Draws a text element's string centered in its rectangle within the parent rectangle, with its
   drop shadow when flag 0x40 is set. Does nothing without a string. */
void gui_text_draw_front(struct GuiTextElement *element, s32 parent_rect)
{
    f32 bounds[4];
    f32 x, y, shadow_x, zero, shadow_y, scale, adjust;
    s32 has_shadow;
    unsigned long texture, color;
    s32 image;
    f32 z;

    if (element->text) {
        zero = 0.0f;
        shadow_x = zero;
        shadow_y = zero;
        has_shadow = 0;
        element->methods->get_bounds(element, parent_rect, bounds, 1);
        gui_element_apply_rect_stub(element, bounds);
        x = bounds[0] + (bounds[2] - bounds[0]) * 0.5f;
        y = bounds[1] + (bounds[3] - bounds[1]) * 0.5f;
        if (gui_element_test_flags(element, 0x40)) {
            shadow_x = element->shadow_x;
            shadow_y = element->shadow_y;
            has_shadow = 1;
        }
        scale = element->scale_y;
        adjust = gui_font_center_offset * scale;
        color = element->shadow_colour;
        image = element->text;
        z = element->scale_x;
        texture = element->colour;
        if (has_shadow) {
            font_draw_string((f32)(s32)(x * gui_screen_width), (f32)(s32)((y - adjust) * gui_screen_height), z, scale * 1.076923131942749f,
                                   texture, image, -1, 1, has_shadow, color, shadow_x * gui_screen_width, shadow_y * gui_screen_height);
        } else {
            font_draw_string((f32)(s32)(x * gui_screen_width), (f32)(s32)((y - adjust) * gui_screen_height), z, scale * 1.076923131942749f,
                                   texture, image, -1, 1, 0, color, zero, zero);
        }
    }
}
/* localdecomp:end func_003F03F0 */
