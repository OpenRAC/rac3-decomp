#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_sprite_set_rotation.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_sprite_set_corner_colors_handler(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_sprite_set_rotation(u8 *p, f32 a);
extern s32 gui_outline_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_outline_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_outline_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_outline_set_color(u8 *p, s32 a);
extern s32 gui_outline_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_outline_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_outline_set_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_outline_get_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_outline_set_shadow_offset(u8 *p, f32 a, f32 b);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* declarations of 3EA8E0.c's earlier functions */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_class_id[];
extern void image_widget_set_colors();

/* localdecomp:start func_003EC590 */
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern s32 gui_sprite_class_id_003EC590;
/* If the element is a sprite, sets its four corner colors and returns 1; otherwise returns 0. */
s32 gui_sprite_set_corner_colors_handler(void *element, s32 colour0, s32 colour1, s32 colour2, s32 colour3) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_sprite_class_id_003EC590) != 0) {
        image_widget_set_colors(element, colour0, colour1, colour2, colour3);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC590 */

/* localdecomp:start func_003EC618 */
extern u8 gui_handlers_removed_corner_colors;
extern void *gui_handlers_find_corner_colors(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_corner_colors_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_corner_colors(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_corner_colors) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC618 */

/* localdecomp:start func_003EC6E8 */
extern s32 gui_sprite_class_id[];
/* If the element is a sprite, stores its rotation angle at +0x2C and returns 1; otherwise
   returns 0. */
s32 gui_sprite_set_rotation(u8 *element, f32 angle) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id[0])) {
        *(f32 *)(element + 0x2C) = angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC6E8 */

/* localdecomp:start func_003EC740 */
extern u8 gui_handlers_removed_f32;
extern void *gui_handlers_find_f32(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_f32_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_f32(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_f32) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC740 */

/* localdecomp:start func_003EC810 */
extern s32 gui_outline_class_id[];
/* If the element is an outline, sets its position and returns 1; otherwise returns 0. */
s32 gui_outline_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC810 */

/* localdecomp:start func_003EC878 */
extern s32 gui_outline_class_id_g;
extern void gui_element_get_position_front();
/* If the element is an outline, returns its position and returns 1; otherwise returns 0. */
s32 gui_outline_get_position(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC878 */

/* localdecomp:start func_003EC8E0 */
extern s32 gui_outline_class_id[];
/* If the element is an outline, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_outline_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC8E0 */

/* localdecomp:start func_003EC948 */
extern s32 gui_outline_class_id_g;
/* If the element is an outline, sets its color and returns 1; otherwise returns 0. */
s32 gui_outline_set_color(u8 *element, s32 colour) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id_g)) {
        *(s32 *)(element + 0x30) = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC948 */

/* localdecomp:start func_003EC998 */
extern s32 gui_outline_class_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is an outline, sets (b nonzero) or clears the mask a in its flags and returns
   1; otherwise returns 0. */
s32 gui_outline_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC998 */

/* localdecomp:start func_003ECA00 */
extern s32 gui_outline_class_id_g;
extern s32 gui_element_test_flags();
/* If the element is an outline, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 gui_outline_get_flag(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECA00 */

/* localdecomp:start func_003ECA68 */
extern s32 gui_outline_class_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is an outline, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_outline_set_alignment(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECA68 */

/* localdecomp:start func_003ECAD0 */
extern s32 gui_outline_class_id_g;
extern void gui_element_get_alignment_front();
/* If the element is an outline, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_outline_get_alignment(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECAD0 */

/* localdecomp:start func_003ECB38 */
extern s32 gui_outline_class_id[];
/* If the element is an outline, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_outline_set_shadow_offset(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECB38 */
