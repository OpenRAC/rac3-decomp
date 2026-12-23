#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_textbox_set_scroll.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EBF30 */
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
/* If the element is a text box, sets the offset its text is drawn at (the scroll position) and
   restarts its scrolling. Returns 1 if it was, else 0. */
s32 gui_textbox_set_scroll_offset_handler(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        text_box_widget_set_scroll_offset(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBF30 */

/* localdecomp:start func_003EBFA0 */
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;

extern u8 gui_handlers_removed_small_f32x2;
extern void *gui_small_handlers_find_f32x2(void *, u32);

/* Registers handler for an element type in a 3-slot open-addressed hash table of two-float
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_small_handlers_add_set_scroll_offset(Table_003E6680 *input_table, u32 input_key, void *input_value) {
    register Table_003E6680 *table __asm__("$17") = input_table;
    register u32 key __asm__("$16") = input_key;
    register void *value __asm__("$18") = input_value;

    if (table->count < 3 && gui_small_handlers_find_f32x2(table, key) == 0) {
        register s32 iteration __asm__("$8") = 0;
        register s32 divisor __asm__("$6") = 3;
        register s32 parity __asm__("$11") = key & 1;
        register u8 *value_base __asm__("$9") = (u8 *)table + 0xC;
        register void *sentinel __asm__("$12") = &gui_handlers_removed_small_f32x2;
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
/* localdecomp:end func_003EBFA0 */

/* localdecomp:start func_003EC078 */
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_scale(void *, f32);
/* If the element is a text box, sets the value at +0x28 of its block, which the draw passes to
   the text routine (probably the text scale; it starts at 1). Returns 1 if it was, else 0. */
s32 gui_textbox_set_text_scale_handler(u8 *element, f32 scale) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        text_box_widget_set_scale(element, scale);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC078 */

/* localdecomp:start func_003EC0D8 */
extern s32 gui_handlers_removed_small_f32;
__asm__(".extern D_001DAA0C_003EC0D8, 4");
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 gui_small_handlers_find_f32();
/* Registers handler for an element type in a 3-slot open-addressed hash table of one-float
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_small_handlers_add_set_float(void *table_ptr, s32 type_id, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (gui_small_handlers_find_f32() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 start = (u32)type_id % 3; s32 odd = type_id & 1;
                s32 slot = (u32)(start + i * (odd + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&gui_handlers_removed_small_f32) {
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
/* localdecomp:end func_003EC0D8 */

/* localdecomp:start func_003EC1B0 */
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_line_spacing(void *, f32);
/* If the element is a text box, sets its line height as a fraction of the screen height
   (probably; it starts at 0.03846, 16 of 416 pixels). Returns 1 if it was, else 0. */
s32 gui_textbox_set_line_spacing_handler(u8 *element, f32 line_height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        text_box_widget_set_line_spacing(element, line_height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC1B0 */

/* localdecomp:start func_003EC210 */
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
/* If the element is a text box, sets the offset its text is drawn at (the scroll position) and
   restarts its scrolling. Returns 1 if it was, else 0. The same code as `gui_textbox_set_scroll_offset_handler`,
   registered in a second handler table. */
s32 gui_textbox_set_scroll_offset_2_handler(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id[0])) {
        text_box_widget_set_scroll_offset(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC210 */

/* localdecomp:start func_003EC280 */
extern s32 gui_text_box_type_id_g;
extern s32 text_box_widget_get_line_spacing();
/* If the element is a text box, writes its line height (the value `gui_textbox_set_line_spacing_handler` sets) through
   the pointer. Returns 1 if it was, else 0. */
s32 gui_textbox_get_line_spacing_handler(u8 *element, s32 out_line_height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        text_box_widget_get_line_spacing(element, out_line_height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC280 */

/* localdecomp:start func_003EC2D8 */
extern u8 gui_handlers_removed_get_value;
extern void *gui_handlers_find_get_value(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of one-output
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_get_line_spacing(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_get_value(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_get_value) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC2D8 */

/* localdecomp:start func_003EC3A8 */
extern s32 gui_text_box_type_id_g;
extern s32 text_box_widget_get_end_position();
/* If the element is a text box, writes the pair at +0x2C and +0x30 of its block through the
   pointers; the draw fills that pair in with a position it gets back from the text routine.
   Returns 1 if it was, else 0. */
s32 gui_textbox_get_end_position_handler(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        text_box_widget_get_end_position(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC3A8 */

/* localdecomp:start func_003EC410 */
extern s32 gui_text_box_type_id_g;
extern void text_box_widget_set_font(void *, s32);
/* If the element is a text box, sets the byte at +0x58 of its block, which picks the font mode
   it draws with (probably). Returns 1 if it was, else 0. */
s32 gui_text_box_set_font(u8 *element, s32 font) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_box_type_id_g)) {
        text_box_widget_set_font(element, font);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC410 */

/* localdecomp:start func_003EC468 */
extern s32 gui_sprite_type_id[];
/* If the element is a sprite, sets its position to (x, y), in fractions of the parent rectangle.
   Returns 1 if it was, else 0. */
s32 gui_sprite_set_position_handler(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC468 */

/* localdecomp:start func_003EC4D0 */
extern s32 gui_sprite_type_id_g;
extern void gui_element_get_position_front();
/* If the element is a sprite, writes its position through the two pointers. Returns 1 if it was,
   else 0. */
s32 gui_sprite_get_position_handler(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC4D0 */

/* localdecomp:start func_003EC538 */
extern s32 gui_sprite_type_id[];
/* If the element is a sprite, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_sprite_set_size_handler(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC538 */

/* localdecomp:start func_003EC5A0 */
typedef struct GuiSpriteVtable { u8 pad[0x10]; s32 (*fn)(void *, s32); } GuiSpriteVtable;
typedef struct { u8 pad[8]; GuiSpriteVtable *vt; } GuiSpriteElement;
extern s32 gui_sprite_type_id_003EC5A0;
extern void image_widget_set_colors();
/* If the element is a sprite, gives all four of its corners the same color. Returns 1 if it was,
   else 0. */
s32 gui_sprite_set_colour(GuiSpriteElement *element, s32 color) {
    if (element->vt->fn(element, gui_sprite_type_id_003EC5A0) != 0) {
        image_widget_set_colors(element, color, color, color, color);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC5A0 */

/* localdecomp:start func_003EC608 */
typedef struct GuiSpriteImageElement GuiSpriteImageElement;
typedef struct { u8 pad[0x10]; s32 (*fn)(GuiSpriteImageElement *, s32); } GuiSpriteImageKindVtable;
struct GuiSpriteImageElement { u8 pad[8]; GuiSpriteImageKindVtable *vt; u8 p2[0x4A-0xC]; s16 h4A; };
extern s32 gui_sprite_type_id_003EC608;
extern void image_widget_set_image();
/* If the element is a sprite, changes its image key and clears the value at +0x4A. Returns 1 if
   it was, else 0. */
s32 gui_sprite_set_sprite(GuiSpriteImageElement *element, s32 image) {
    s32 handled;
    if (!element->vt->fn(element, gui_sprite_type_id_003EC608)) handled = 0; else {
        image_widget_set_image(element, image);
        element->h4A = 0;
        handled = 1;
    }
    return handled;
}
/* localdecomp:end func_003EC608 */

/* localdecomp:start func_003EC668 */
extern s32 gui_sprite_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a sprite, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_sprite_set_flags_handler(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC668 */

/* localdecomp:start func_003EC6D0 */
extern s32 gui_sprite_type_id_g;
extern s32 gui_element_test_flags();
/* If the element is a sprite, writes 1 or 0 to out: whether it has any of the flag bits in mask.
   Returns 1 if it was, else 0. */
s32 gui_sprite_get_flag_handler(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC6D0 */

/* localdecomp:start func_003EC738 */
extern s32 gui_sprite_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a sprite, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 gui_sprite_set_alignment_handler(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC738 */

/* localdecomp:start func_003EC7A0 */
extern s32 gui_sprite_type_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a sprite, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_sprite_get_alignment_handler(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC7A0 */

/* localdecomp:start func_003EC808 */
extern s32 gui_sprite_type_id[];
/* If the element is a sprite, sets how far its drop shadow is offset. Returns 1 if it was, else
   0. */
s32 gui_sprite_set_shadow_offset_handler(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC808 */
