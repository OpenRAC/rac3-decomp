#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_handlers_add_corner_colors.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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

/* declarations of 3EAC98.c's earlier functions */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_type_id[];
extern void image_widget_set_colors();

/* localdecomp:start func_003EC948 */
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern s32 gui_sprite_type_id_003EC948;
/* If the element is a sprite, sets the color of each of its four corners. Returns 1 if it was,
   else 0. */
s32 gui_sprite_set_corner_colors_handler(void *element, s32 color0, s32 color1, s32 color2, s32 color3) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_sprite_type_id_003EC948) != 0) {
        image_widget_set_colors(element, color0, color1, color2, color3);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC948 */

/* localdecomp:start func_003EC9D0 */
extern u8 gui_handlers_removed_corner_colors;
extern void *gui_handlers_find_corner_colors(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of four-color
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_corner_colors_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_corner_colors(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_corner_colors) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC9D0 */

/* localdecomp:start func_003ECAA0 */
extern s32 gui_sprite_type_id[];
/* If the element is a sprite, sets its rotation angle (radians). Returns 1 if it was, else 0. */
s32 gui_sprite_set_rotation(u8 *element, f32 angle) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id[0])) {
        *(f32 *)(element + 0x2C) = angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECAA0 */

/* localdecomp:start func_003ECAF8 */
extern u8 gui_handlers_removed_f32;
extern void *gui_handlers_find_f32(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of one-float
   (rotation, frame) handlers. Fails (returns 0) when the table is full or already has the type;
   returns 1 once stored. */
s32 gui_handlers_add_f32_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_f32(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_f32) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ECAF8 */

/* localdecomp:start func_003ECBC8 */
extern s32 gui_outline_type_id[];
/* If the element is a frame, sets its position to (x, y), in fractions of the parent rectangle.
   Returns 1 if it was, else 0. */
s32 gui_outline_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECBC8 */

/* localdecomp:start func_003ECC30 */
extern s32 gui_outline_type_id_g;
extern void gui_element_get_position_front();
/* If the element is a frame, writes its position through the two pointers. Returns 1 if it was,
   else 0. */
s32 gui_outline_get_position(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC30 */

/* localdecomp:start func_003ECC98 */
extern s32 gui_outline_type_id[];
/* If the element is a frame, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_outline_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC98 */

/* localdecomp:start func_003ECD00 */
extern s32 gui_outline_type_id_g;
/* If the element is a frame, sets its color. Returns 1 if it was, else 0. */
s32 gui_outline_set_color(u8 *element, s32 color) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id_g)) {
        *(s32 *)(element + 0x30) = color;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD00 */

/* localdecomp:start func_003ECD50 */
extern s32 gui_outline_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a frame, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_outline_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD50 */

/* localdecomp:start func_003ECDB8 */
extern s32 gui_outline_type_id_g;
extern s32 gui_element_test_flags();
/* If the element is a frame, writes 1 or 0 to out: whether it has any of the flag bits in mask.
   Returns 1 if it was, else 0. */
s32 gui_outline_get_flag(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECDB8 */

/* localdecomp:start func_003ECE20 */
extern s32 gui_outline_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a frame, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 gui_outline_set_alignment(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE20 */

/* localdecomp:start func_003ECE88 */
extern s32 gui_outline_type_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a frame, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_outline_get_alignment(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE88 */

/* localdecomp:start func_003ECEF0 */
extern s32 gui_outline_type_id[];
/* If the element is a frame, sets how far its drop shadow is offset. Returns 1 if it was, else
   0. */
s32 gui_outline_set_shadow_offset(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_type_id[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECEF0 */
