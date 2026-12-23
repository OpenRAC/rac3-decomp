#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_handlers_add_f32x2.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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

/* localdecomp:start func_003EAC98 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern s32 gui_text_type_id[];
/* If the element is a text, sets its position to (x, y), in fractions of the parent rectangle.
   Returns 1 if it was, else 0. */
s32 gui_text_set_position_front(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EAC98 */

/* localdecomp:start func_003EAD00 */
extern u8 gui_handlers_removed_f32x2;
extern void *gui_handlers_find_f32x2(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of two-float
   (position, size, shadow offset) handlers. Fails (returns 0) when the table is full or already
   has the type; returns 1 once stored. */
s32 gui_handlers_add_f32x2(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_f32x2(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_f32x2) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAD00 */

/* localdecomp:start func_003EADD0 */
extern s32 gui_text_type_id_g;
extern void gui_element_get_position_front();
/* If the element is a text, writes its position through the two pointers. Returns 1 if it was,
   else 0. */
s32 gui_text_get_position_front(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EADD0 */

/* localdecomp:start func_003EAE38 */
extern u8 gui_handlers_removed_get_pair;
extern void *gui_handlers_find_get_pair(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of two-output
   (position and similar) handlers. Fails (returns 0) when the table is full or already has the
   type; returns 1 once stored. */
s32 gui_handlers_add_get_pair_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_pair(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_get_pair) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAE38 */

/* localdecomp:start func_003EAF08 */
extern s32 gui_text_type_id_g;
/* If the element is a text, points it at string (the string is kept, not copied). Returns 1 if
   it was, else 0. */
s32 gui_text_set_text(u8 *element, s32 string) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        *(s32 *)(element + 0x3C) = string;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EAF08 */

/* localdecomp:start func_003EAF58 */
extern u8 gui_handlers_removed_set_text;
extern void *gui_handlers_find_set_text(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of set-text
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_set_text_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_set_text(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_set_text) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EAF58 */

/* localdecomp:start func_003EB028 */
extern s32 gui_text_type_id[];
/* If the element is a text, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_text_set_size_front(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB028 */

/* localdecomp:start func_003EB090 */
extern s32 gui_text_type_id_g;
/* If the element is a text, sets its color. Returns 1 if it was, else 0. */
s32 gui_text_set_colour(u8 *element, s32 color) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        *(s32 *)(element + 0x50) = color;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB090 */

/* localdecomp:start func_003EB0E0 */
extern u8 gui_handlers_removed_value;
extern void *gui_handlers_find_value(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of one-value
   (color, image, child) handlers. Fails (returns 0) when the table is full or already has the
   type; returns 1 once stored. */
s32 gui_handlers_add_value_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_value(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_value) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB0E0 */

/* localdecomp:start func_003EB1B0 */
extern s32 gui_text_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a text, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_text_set_flags_front(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB1B0 */

/* localdecomp:start func_003EB218 */
extern u8 gui_handlers_removed_s32x2;
extern void *gui_handlers_find_s32x2(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of two-integer
   (flags, alignment) handlers. Fails (returns 0) when the table is full or already has the type;
   returns 1 once stored. */
s32 gui_handlers_add_s32x2_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_s32x2(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_s32x2) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB218 */

/* localdecomp:start func_003EB2E8 */
extern s32 gui_text_type_id_g;
extern s32 gui_element_test_flags();
/* If the element is a text, writes 1 or 0 to out: whether it has any of the flag bits in mask.
   Returns 1 if it was, else 0. */
s32 gui_text_get_flag_front(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB2E8 */

/* localdecomp:start func_003EB350 */
extern u8 gui_handlers_removed_get_flag;
extern void *gui_handlers_find_get_flag(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of get-flag
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_get_flag_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_flag(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_get_flag) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB350 */

/* localdecomp:start func_003EB420 */
extern s32 gui_text_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a text, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 gui_text_set_alignment_front(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB420 */

/* localdecomp:start func_003EB488 */
extern s32 gui_text_type_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a text, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_text_get_alignment_front(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB488 */

/* localdecomp:start func_003EB4F0 */
extern u8 gui_handlers_removed_get_alignment;
extern void *gui_handlers_find_get_alignment(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of get-alignment
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_get_alignment_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_alignment(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_get_alignment) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB4F0 */

/* localdecomp:start func_003EB5C0 */
extern s32 gui_text_type_id[];
/* If the element is a text, sets how far its drop shadow is offset. Returns 1 if it was, else 0. */
s32 gui_text_set_shadow_offset_front(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB5C0 */
