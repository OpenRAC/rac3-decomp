#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_text_box_set_font.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_small_handlers_add_set_float(void *, s32, void *);
extern s32 gui_textbox_set_scroll_offset_handler(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_set_text_scale_handler(u8 *p, f32 a);
extern s32 gui_textbox_set_line_spacing_handler(u8 *p, f32 a);
extern s32 gui_textbox_set_scroll_offset_2_handler(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_get_line_spacing_handler(u8 *p, s32 a);
extern s32 gui_textbox_get_end_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_font(u8 *p, s32 a);
extern s32 gui_sprite_set_position_handler(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_get_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_set_size_handler(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_set_colour();
extern s32 gui_sprite_set_sprite();
extern s32 gui_sprite_set_flags_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_get_flag_handler(u8 *p, s32 a, u8 *out);
extern s32 gui_sprite_set_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_get_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_set_shadow_offset_handler(u8 *p, f32 a, f32 b);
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
extern s32 gui_text_box_class_id[];
extern s32 gui_text_box_class_id_g;

/* localdecomp:start func_003EBB78 */
extern s32 gui_text_box_class_id[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
/* If the element is a text box, sets its text scroll offset and restarts the automatic scrolling
   and returns 1; otherwise returns 0. */
s32 gui_textbox_set_scroll_offset_handler(u8 *element, f32 scroll_x, f32 scroll_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id[0])) {
        text_box_widget_set_scroll_offset(element, 1, scroll_x, scroll_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBB78 */

/* localdecomp:start func_003EBBE8 */
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;

extern u8 gui_scroll_table_deleted_slot;
extern void *gui_small_handlers_find_f32x2(void *, u32);

/* Registers a handler for an element type in a 3-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_small_handlers_add_set_scroll_offset(Table_003E6680 *input_table, u32 input_key, void *input_value) {
    register Table_003E6680 *table __asm__("$17") = input_table;
    register u32 key __asm__("$16") = input_key;
    register void *value __asm__("$18") = input_value;

    if (table->count < 3 && gui_small_handlers_find_f32x2(table, key) == 0) {
        register s32 iteration __asm__("$8") = 0;
        register s32 divisor __asm__("$6") = 3;
        register s32 parity __asm__("$11") = key & 1;
        register u8 *value_base __asm__("$9") = (u8 *)table + 0xC;
        register void *sentinel __asm__("$12") = &gui_scroll_table_deleted_slot;
        register u8 *key_base __asm__("$10") = (u8 *)table + 8;
        register s32 offset __asm__("$7") = 0;

        do {
            register s32 slot __asm__("$3") = ((key % divisor) + offset) % divisor;
            register s32 byte_offset __asm__("$2") = slot << 3;
            register void **selected __asm__("$5") = (void **)(value_base + byte_offset);
            register void *current __asm__("$4") = *selected;
            register s32 next_offset __asm__("$3");

            __asm__ volatile("" : "+r"(selected));
            if (current == 0) goto found;
            if (current != sentinel) goto next;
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
/* localdecomp:end func_003EBBE8 */

/* localdecomp:start func_003EBCC0 */
extern s32 gui_text_box_class_id[];
extern void text_box_widget_set_scale(void *, f32);
/* If the element is a text box, stores a float at +0x28 of its text data (probably the text
   scale) and returns 1; otherwise returns 0. */
s32 gui_textbox_set_text_scale_handler(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id[0])) {
        text_box_widget_set_scale(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBCC0 */

/* localdecomp:start func_003EBD20 */
extern s32 D_001DAA0C_003EBD20;
__asm__(".extern D_001DAA0C_003EBD20, 4");
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 gui_small_handlers_find_f32();
/* Registers a handler for an element type in a 3-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_small_handlers_add_set_float(void *table_pointer, s32 type_id, void *handler) {
    T *table = table_pointer;
    if (table->n < 3) {
        if (gui_small_handlers_find_f32() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home_slot = (u32)type_id % 3; s32 odd = type_id & 1;
                s32 slot = (u32)(home_slot + i * (odd + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&D_001DAA0C_003EBD20) {
                    table->e[slot].val = (s32)handler;
                    table->e[slot].key = type_id;
                    table->n++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003EBD20 */

/* localdecomp:start func_003EBDF8 */
extern s32 gui_text_box_class_id[];
extern void text_box_widget_set_line_spacing(void *, f32);
/* If the element is a text box, stores a float at +0x44 of its text data (probably the line
   height, in screen fractions) and returns 1; otherwise returns 0. */
s32 gui_textbox_set_line_spacing_handler(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id[0])) {
        text_box_widget_set_line_spacing(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBDF8 */

/* localdecomp:start func_003EBE58 */
extern s32 gui_text_box_class_id[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
/* If the element is a text box, sets its text scroll offset and restarts the automatic scrolling
   and returns 1; otherwise returns 0. */
s32 gui_textbox_set_scroll_offset_2_handler(u8 *element, f32 scroll_x, f32 scroll_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id[0])) {
        text_box_widget_set_scroll_offset(element, 1, scroll_x, scroll_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBE58 */

/* localdecomp:start func_003EBEC8 */
extern s32 gui_text_box_class_id_g;
extern s32 text_box_widget_get_line_spacing();
/* If the element is a text box, returns the float at +0x44 of its text data through the pointer
   passed and returns 1; otherwise returns 0. */
s32 gui_textbox_get_line_spacing_handler(u8 *element, s32 out_value) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id_g)) {
        text_box_widget_get_line_spacing(element, out_value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBEC8 */

/* localdecomp:start func_003EBF20 */
extern u8 gui_line_spacing_table_deleted_slot;
extern void *gui_handlers_find_get_value(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_get_line_spacing(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_value(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_line_spacing_table_deleted_slot) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EBF20 */

/* localdecomp:start func_003EBFF0 */
extern s32 gui_text_box_class_id_g;
extern s32 text_box_widget_get_end_position();
/* If the element is a text box, returns the floats at +0x2C and +0x30 of its text data (probably
   the size of the drawn text) and returns 1; otherwise returns 0. */
s32 gui_textbox_get_end_position_handler(u8 *element, s32 out_first, s32 out_second) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id_g)) {
        text_box_widget_get_end_position(element, out_first, out_second);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBFF0 */

/* localdecomp:start func_003EC058 */
extern s32 gui_text_box_class_id_g;
extern void text_box_widget_set_font(void *, s32);
/* If the element is a text box, sets its font and restarts its drawing state and returns 1;
   otherwise returns 0. */
s32 gui_text_box_set_font(u8 *element, s32 font) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_class_id_g)) {
        text_box_widget_set_font(element, font);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC058 */

/* localdecomp:start func_003EC0B0 */
extern s32 gui_sprite_class_id[];
/* If the element is a sprite, sets its position and returns 1; otherwise returns 0. */
s32 gui_sprite_set_position_handler(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC0B0 */

/* localdecomp:start func_003EC118 */
extern s32 gui_sprite_class_id_g;
extern void gui_element_get_position_front();
/* If the element is a sprite, returns its position and returns 1; otherwise returns 0. */
s32 gui_sprite_get_position_handler(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC118 */

/* localdecomp:start func_003EC180 */
extern s32 gui_sprite_class_id[];
/* If the element is a sprite, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_sprite_set_size_handler(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC180 */

/* localdecomp:start func_003EC1E8 */
typedef struct GuiSpriteVtable { u8 pad[0x10]; s32 (*fn)(void *, s32); } GuiSpriteVtable;
typedef struct { u8 pad[8]; GuiSpriteVtable *vt; } GuiSpriteElement;
extern s32 gui_sprite_class_id_003EC1E8;
extern void image_widget_set_colors();
/* If the element is a sprite, sets all four corner colors to the same color and returns 1;
   otherwise returns 0. */
s32 gui_sprite_set_colour(GuiSpriteElement *element, s32 colour) {
    if (element->vt->fn(element, gui_sprite_class_id_003EC1E8) != 0) {
        image_widget_set_colors(element, colour, colour, colour, colour);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC1E8 */

/* localdecomp:start func_003EC250 */
typedef struct GuiSpriteImageElement GuiSpriteImageElement;
typedef struct { u8 pad[0x10]; s32 (*fn)(GuiSpriteImageElement *, s32); } V_3E6CE8;
struct GuiSpriteImageElement { u8 pad[8]; V_3E6CE8 *vt; u8 p2[0x4A-0xC]; s16 h4A; };
extern s32 gui_sprite_class_id_003EC250;
extern void image_widget_set_image();
/* If the element is a sprite, sets its sprite and clears the halfword at +0x4A and returns 1;
   otherwise returns 0. */
s32 gui_sprite_set_sprite(GuiSpriteImageElement *element, s32 sprite) {
    s32 result;
    if (!element->vt->fn(element, gui_sprite_class_id_003EC250)) result = 0; else {
        image_widget_set_image(element, sprite);
        element->h4A = 0;
        result = 1;
    }
    return result;
}
/* localdecomp:end func_003EC250 */

/* localdecomp:start func_003EC2B0 */
extern s32 gui_sprite_class_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a sprite, sets (b nonzero) or clears the mask a in its flags and returns 1;
   otherwise returns 0. */
s32 gui_sprite_set_flags_handler(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC2B0 */

/* localdecomp:start func_003EC318 */
extern s32 gui_sprite_class_id_g;
extern s32 gui_element_test_flags();
/* If the element is a sprite, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 gui_sprite_get_flag_handler(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC318 */

/* localdecomp:start func_003EC380 */
extern s32 gui_sprite_class_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a sprite, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_sprite_set_alignment_handler(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC380 */

/* localdecomp:start func_003EC3E8 */
extern s32 gui_sprite_class_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a sprite, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_sprite_get_alignment_handler(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC3E8 */

/* localdecomp:start func_003EC450 */
extern s32 gui_sprite_class_id[];
/* If the element is a sprite, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_sprite_set_shadow_offset_handler(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_class_id[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC450 */
