#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_text_set_text.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_text_set_position_front(u8 *p, f32 a, f32 b);
extern s32 gui_text_get_position_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_set_text(u8 *p, s32 a);
extern s32 gui_text_set_size_front(u8 *p, f32 a, f32 b);
extern s32 gui_text_set_colour(u8 *p, s32 a);
extern s32 gui_text_set_flags_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_get_flag_front(u8 *p, s32 a, u8 *out);
extern s32 gui_text_set_alignment_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_get_alignment_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_set_shadow_offset_front(u8 *p, f32 a, f32 b);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EA8E0 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern s32 gui_text_class_id[];
/* If the element is a text, sets its position and returns 1; otherwise returns 0. */
s32 gui_text_set_position_front(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EA8E0 */

/* localdecomp:start func_003EA948 */
extern u8 gui_handlers_removed_f32x2;
extern void *gui_handlers_find_f32x2(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_f32x2(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_f32x2(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_f32x2) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EA948 */

/* localdecomp:start func_003EAA18 */
extern s32 gui_text_class_id_g;
extern void gui_element_get_position_front();
/* If the element is a text, returns its position and returns 1; otherwise returns 0. */
s32 gui_text_get_position_front(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EAA18 */

/* localdecomp:start func_003EAA80 */
extern u8 gui_handlers_removed_get_pair;
extern void *gui_handlers_find_get_pair(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_get_pair_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_pair(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_get_pair) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAA80 */

/* localdecomp:start func_003EAB50 */
extern s32 gui_text_class_id_g;
/* If the element is a text, sets the string it shows and returns 1; otherwise returns 0. */
s32 gui_text_set_text(u8 *element, s32 text) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        *(s32 *)(element + 0x3C) = text;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EAB50 */

/* localdecomp:start func_003EABA0 */
extern u8 gui_handlers_removed_set_text;
extern void *gui_handlers_find_set_text(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_set_text_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_set_text(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_set_text) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EABA0 */

/* localdecomp:start func_003EAC70 */
extern s32 gui_text_class_id[];
/* If the element is a text, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_text_set_size_front(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EAC70 */

/* localdecomp:start func_003EACD8 */
extern s32 gui_text_class_id_g;
/* If the element is a text, sets its color and returns 1; otherwise returns 0. */
s32 gui_text_set_colour(u8 *element, s32 colour) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        *(s32 *)(element + 0x50) = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EACD8 */

/* localdecomp:start func_003EAD28 */
extern u8 gui_handlers_removed_value;
extern void *gui_handlers_find_value(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_value_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_value(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_value) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAD28 */

/* localdecomp:start func_003EADF8 */
extern s32 gui_text_class_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a text, sets (b nonzero) or clears the mask a in its flags and returns 1;
   otherwise returns 0. */
s32 gui_text_set_flags_front(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EADF8 */

/* localdecomp:start func_003EAE60 */
extern u8 gui_handlers_removed_s32x2;
extern void *gui_handlers_find_s32x2(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_s32x2_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_s32x2(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_s32x2) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAE60 */

/* localdecomp:start func_003EAF30 */
extern s32 gui_text_class_id_g;
extern s32 gui_element_test_flags();
/* If the element is a text, writes whether any of the given flag bits is set to the output byte
   and returns 1; otherwise returns 0. */
s32 gui_text_get_flag_front(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EAF30 */

/* localdecomp:start func_003EAF98 */
extern u8 gui_handlers_removed_get_flag;
extern void *gui_handlers_find_get_flag(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_get_flag_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_flag(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_get_flag) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAF98 */

/* localdecomp:start func_003EB068 */
extern s32 gui_text_class_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a text, sets its horizontal and vertical alignment and returns 1; otherwise
   returns 0. */
s32 gui_text_set_alignment_front(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB068 */

/* localdecomp:start func_003EB0D0 */
extern s32 gui_text_class_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a text, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_text_get_alignment_front(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB0D0 */

/* localdecomp:start func_003EB138 */
extern u8 gui_handlers_removed_get_alignment;
extern void *gui_handlers_find_get_alignment(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_get_alignment_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_alignment(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_get_alignment) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB138 */

/* localdecomp:start func_003EB208 */
extern s32 gui_text_class_id[];
/* If the element is a text, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_text_set_shadow_offset_front(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_class_id[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB208 */
