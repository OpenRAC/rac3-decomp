#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_handlers_add_get_bounds.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 gui_text_set_font(u8 *p, s32 a);
extern s32 gui_text_box_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_text(u8 *p, s32 a);
extern s32 gui_text_box_set_cursor_text_handler(u8 *p, s32 a, s16 b, s16 c, s32 d);
extern s32 gui_text_box_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_set_colour(u8 *p, s32 a);
extern s32 gui_text_box_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_text_box_set_element_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_get_element_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_shadow_offset(u8 *p, f32 a, f32 b);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* declarations of 3EAC98.c's earlier functions */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern s32 gui_text_type_id;
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();

/* localdecomp:start func_003EB700 */
extern u8 gui_handlers_removed_get_bounds;
extern void *gui_handlers_find_get_bounds(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of get-bounds
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_get_bounds_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_bounds(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_get_bounds) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB700 */

/* localdecomp:start func_003EB7D0 */
extern s32 gui_text_type_id;
/* If the element is a text, stores font at +0x58, which its layout uses to pick the font mode
   (probably). Returns 1 if it was, else 0. */
s32 gui_text_set_font(u8 *element, s32 font) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id)) {
        *(s32 *)(element + 0x58) = font;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB7D0 */

/* localdecomp:start func_003EB820 */
typedef struct {
    u8 pad0[4];
    s32 count;
    struct {
        u32 key;
        void *value;
    } entries[3];
} Table_003E5F00;

extern u8 gui_handlers_removed_small_value;
extern void *gui_small_handlers_find_value(void *, u32);

/* Registers handler for an element type in a 3-slot open-addressed hash table of set-font
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_small_handlers_add_value_front(Table_003E5F00 *input_table, u32 input_key, void *input_value) {
    register Table_003E5F00 *table __asm__("$17") = input_table;
    register u32 key __asm__("$16") = input_key;
    register void *value __asm__("$18") = input_value;

    if (table->count < 3 && gui_small_handlers_find_value(table, key) == 0) {
        register s32 iteration __asm__("$8") = 0;
        register s32 divisor __asm__("$6") = 3;
        register s32 parity __asm__("$11") = key & 1;
        register u8 *value_base __asm__("$9") = (u8 *)table + 0xC;
        register void *sentinel __asm__("$12") = &gui_handlers_removed_small_value;
        register u8 *key_base __asm__("$10") = (u8 *)table + 8;
        register s32 offset __asm__("$7") = 0;

        do {
            register s32 slot __asm__("$3") = ((key % divisor) + offset) % divisor;
            register s32 byte_offset __asm__("$2") = slot << 3;
            register void **selected __asm__("$5") = (void **)(value_base + byte_offset);
            register void *current __asm__("$4") = *selected;
            register s32 next_offset __asm__("$3");

            __asm__ volatile("" : "+r"(selected));
            if (current == 0) {
                goto found;
            }
            if (current != sentinel) {
                goto next;
            }
found:
            *selected = value;
            *(u32 *)(key_base + byte_offset) = key;
            table->count++;
            return 1;
next:
            iteration++;
            next_offset = offset + 1;
            offset = parity + next_offset;
        } while (iteration < 3);
    }
    return 0;
}
/* localdecomp:end func_003EB820 */

/* localdecomp:start func_003EB8F8 */
extern s32 gui_text_box_type_id[];
extern void gui_element_set_position_front(void *, f32, f32);
/* If the element is a text box, sets its position to (x, y), in fractions of the parent
   rectangle. Returns 1 if it was, else 0. */
s32 gui_text_box_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        gui_element_set_position_front(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB8F8 */

/* localdecomp:start func_003EB968 */
extern s32 gui_text_box_type_id_g;
extern void gui_element_get_position_front();
/* If the element is a text box, writes its position through the two pointers. Returns 1 if it
   was, else 0. */
s32 gui_text_box_get_position(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB968 */

/* localdecomp:start func_003EB9D0 */
extern s32 gui_text_box_type_id_g;
extern void text_box_widget_set_text();
/* If the element is a text box, gives it a new string (kept, not copied). Returns 1 if it was,
   else 0. */
s32 gui_text_box_set_text(u8 *element, s32 string) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        text_box_widget_set_text(element, string);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB9D0 */

/* localdecomp:start func_003EBA28 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
extern s32 gui_text_box_type_id_003EBA28;
extern void text_box_widget_set_second_text(void *, s32, s16, s16, s32);
/* If the element is a text box, passes the four values on to `text_box_widget_set_second_text`, which stores them at
   +0x14, +0x18, +0x1A and +0x38 of the box's block. Returns 1 if it was, else 0. */
s32 gui_text_box_set_cursor_text_handler(u8 *element, s32 a, s16 b, s16 c, s32 d) {
    if ((*(GuiIsKindVtable **)(element + 8))->isA(element, gui_text_box_type_id_003EBA28)) {
        text_box_widget_set_second_text(element, a, b, c, d);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBA28 */

/* localdecomp:start func_003EBAB8 */
extern u8 gui_handlers_removed_s32_s16_s16_s32;
extern void *gui_handlers_find_s32_s16_s16_s32(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of four-value
   text box handlers. Fails (returns 0) when the table is full or already has the type; returns 1
   once stored. */
s32 gui_handlers_add_s32_s16_s16_s32(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_s32_s16_s16_s32(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_s32_s16_s16_s32) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EBAB8 */

/* localdecomp:start func_003EBB88 */
extern s32 gui_text_box_type_id[];
extern void gui_element_set_size_front(void *, f32, f32);
/* If the element is a text box, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_text_box_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        gui_element_set_size_front(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBB88 */

/* localdecomp:start func_003EBBF8 */
extern s32 gui_text_box_type_id_g;
extern void text_box_widget_set_color(void *, s32);
/* If the element is a text box, sets its color. Returns 1 if it was, else 0. */
s32 gui_text_box_set_colour(u8 *element, s32 color) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        text_box_widget_set_color(element, color);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBBF8 */

/* localdecomp:start func_003EBC50 */
extern s32 gui_text_box_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a text box, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_text_box_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBC50 */

/* localdecomp:start func_003EBCB8 */
extern s32 gui_text_box_type_id_g;
extern s32 gui_element_test_flags();
/* If the element is a text box, writes 1 or 0 to out: whether it has any of the flag bits in
   mask. Returns 1 if it was, else 0. */
s32 gui_text_box_get_flag(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBCB8 */

/* localdecomp:start func_003EBD20 */
extern s32 gui_text_box_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a text box, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 gui_text_box_set_element_alignment(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBD20 */

/* localdecomp:start func_003EBD88 */
extern s32 gui_text_box_type_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a text box, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_text_box_get_element_alignment(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBD88 */

/* localdecomp:start func_003EBDF0 */
extern s32 gui_text_box_type_id[];
/* If the element is a text box, sets how far its drop shadow is offset. Returns 1 if it was,
   else 0. */
s32 gui_text_box_set_shadow_offset(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBDF0 */
