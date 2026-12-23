#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_sprite_set_position.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051B1A0;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051B2D8;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051B8F8;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051B960;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051BA20;

/* localdecomp:start func_L01_0051B480 */
extern s32 gui_l01_textbox_set_scroll(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_type_id_0051B480[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);

/* Stores x and y at +0x3C and +0x40 of the element's block and resets its progress if it is a
   text block element. Returns 1 then, else 0. */
s32 gui_l01_textbox_set_scroll(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B480[0])) {
        text_box_widget_set_scroll_offset(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B480 */

/* localdecomp:start func_L01_0051B4F0 */
extern s32 gui_l01_handlers_add_small_f32x2(void *, s32, void *);

extern s32 gui_l01_removed_handler_small_f32x2;
extern s32 gui_l01_handlers_find_small_f32x2();
/* Adds a handler under a key to the 3-entry table that `gui_l01_handlers_find_small_f32x2` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_small_f32x2(void *table_ptr, s32 key, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (gui_l01_handlers_find_small_f32x2() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&gui_l01_removed_handler_small_f32x2) {
                    table->e[slot].val = (s32)handler;
                    table->e[slot].key = key;
                    table->n++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B4F0 */

/* localdecomp:start func_L01_0051B5C8 */
extern s32 gui_l01_textbox_set_scale(u8 *p, f32 a);
extern s32 gui_textbox_type_id_0051B5C8[];

extern void text_box_widget_set_scale(void *, f32);
/* Stores a value at +0x28 of the element's block and resets its progress if it is a text block
   element. Returns 1 then, else 0. */
s32 gui_l01_textbox_set_scale(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B5C8[0])) {
        text_box_widget_set_scale(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B5C8 */

/* localdecomp:start func_L01_0051B628 */
extern s32 gui_l01_handlers_add_small_f32(void *, s32, void *);

extern s32 gui_l01_removed_handler_small_f32;
extern s32 gui_l01_handlers_find_small_f32();
/* Adds a handler under a key to the 3-entry table that `gui_l01_handlers_find_small_f32` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_small_f32(void *table_ptr, s32 key, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (gui_l01_handlers_find_small_f32() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&gui_l01_removed_handler_small_f32) {
                    table->e[slot].val = (s32)handler;
                    table->e[slot].key = key;
                    table->n++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B628 */

/* localdecomp:start func_L01_0051B700 */
extern s32 gui_l01_textbox_set_line_height(u8 *p, f32 a);
extern s32 gui_textbox_type_id_0051B700[];

extern void text_box_widget_set_line_spacing(void *, f32);
/* Stores a value at +0x44 of the element's block and resets its progress if it is a text block
   element. Returns 1 then, else 0. */
s32 gui_l01_textbox_set_line_height(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B700[0])) {
        text_box_widget_set_line_spacing(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B700 */

/* localdecomp:start func_L01_0051B760 */
extern s32 gui_l01_textbox_set_scroll_alt(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_type_id_0051B760[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);

/* Stores x and y at +0x3C and +0x40 of the element's block and resets its progress if it is a
   text block element. Returns 1 then, else 0. */
s32 gui_l01_textbox_set_scroll_alt(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B760[0])) {
        text_box_widget_set_scroll_offset(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B760 */

/* localdecomp:start func_L01_0051B7D0 */
extern s32 gui_textbox_type_id_0051B7D0;
extern s32 text_box_widget_get_line_spacing(void *, f32 *);

/* Reads the float at +0x44 of the element's block into value_out if it is a text block element.
   Returns 1 then, else 0. */
s32 gui_l01_textbox_get_line_height(u8 *element, f32 *value_out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B7D0)) {
        text_box_widget_get_line_spacing(element, value_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B7D0 */

/* localdecomp:start func_L01_0051B828 */

extern u8 gui_l01_removed_handler_get_value;
extern void *gui_l01_handlers_find_get_value(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_get_value` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_get_value(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || gui_l01_handlers_find_get_value(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_get_value) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B828 */

/* localdecomp:start func_L01_0051B8F8 */
extern void text_box_widget_get_end_position(u8 *, s32, s32);
extern s32 gui_textbox_type_id_0051B8F8;

/* Reads the floats at +0x2C and +0x30 of the element's block into the two outputs if it is a
   text block element. Returns 1 then, else 0. */
s32 gui_l01_textbox_get_end_position(u8 *element, s32 first_out, s32 second_out) {
    if ((*(VT_E_0051B8F8 **)(element + 8))->isA(element, gui_textbox_type_id_0051B8F8)) {
        text_box_widget_get_end_position(element, first_out, second_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B8F8 */

/* localdecomp:start func_L01_0051B960 */
extern s32 gui_textbox_type_id_0051B960;
extern void text_box_widget_set_font(void *, s32);
extern s32 gui_l01_textbox_set_font(u8 *p, s32 x);

/* Stores a byte at +0x58 of the element's block and resets its progress if it is a text block
   element. Returns 1 then, else 0. */
s32 gui_l01_textbox_set_font(u8 *element, s32 value) {
    if ((*(VT_0051B960 **)(element + 8))->isA(element, gui_textbox_type_id_0051B960)) {
        text_box_widget_set_font(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B960 */

/* localdecomp:start func_L01_0051B9B8 */
extern s32 gui_sprite_set_position(u8 *p, f32 a, f32 b);

extern s32 gui_sprite_type_id_l01_0051B9B8[];
/* Sets the element's position (+0x10, +0x14) if it is a sprite element. Returns 1 then, else 0. */
s32 gui_sprite_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_l01_0051B9B8[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B9B8 */

/* localdecomp:start func_L01_0051BA20 */
/* Read through $gp (-0x700($gp)): sized scalar. */
extern s32 gui_sprite_type_id_l01;
extern void gui_element_get_position_front();

/* Reads the element's position into the two outputs if it is a sprite element. Returns 1 then,
   else 0. */
s32 gui_sprite_get_position(u8 *element, s32 x_out, s32 y_out) {
    if ((*(VT_0051BA20 **)(element + 8))->isA(element, gui_sprite_type_id_l01)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BA20 */

/* localdecomp:start func_L01_0051BA88 */
extern s32 gui_sprite_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_type_id_l01_0051BA88[];

/* Sets the element's width and height if it is a sprite element. Returns 1 then, else 0. */
s32 gui_sprite_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_sprite_type_id_l01_0051BA88[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BA88 */
