#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_sprite_set_position.h"
#include "structs/shared_ui_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"


/* localdecomp:start func_L01_0051B480 */
extern s32 gui_l01_textbox_set_scroll(struct GuiElement *, f32 a, f32 b);
extern s32 gui_textbox_type_id_0051B480[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);

/*
 * Stores x and y of the element's block and resets its progress if it is a text block element.
 * Returns 1 then, else 0.
 */
s32 gui_l01_textbox_set_scroll(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B480[0])) {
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
    GuiSmallHandlerAddresses *table = table_ptr;
    if (table->count < 3) {
        if (gui_l01_handlers_find_small_f32x2() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->slots[slot].handler == 0 || table->slots[slot].handler == (s32)&gui_l01_removed_handler_small_f32x2) {
                    table->slots[slot].handler = (s32)handler;
                    table->slots[slot].key = key;
                    table->count++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B4F0 */

/* localdecomp:start func_L01_0051B5C8 */
extern s32 gui_l01_textbox_set_scale(struct GuiElement *, f32 a);
extern s32 gui_textbox_type_id_0051B5C8[];

extern void text_box_widget_set_scale(void *, f32);
/*
 * Stores a value of the element's block and resets its progress if it is a text block element.
 * Returns 1 then, else 0.
 */
s32 gui_l01_textbox_set_scale(struct GuiElement *element, f32 value) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B5C8[0])) {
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
    GuiSmallHandlerAddresses *table = table_ptr;
    if (table->count < 3) {
        if (gui_l01_handlers_find_small_f32() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->slots[slot].handler == 0 || table->slots[slot].handler == (s32)&gui_l01_removed_handler_small_f32) {
                    table->slots[slot].handler = (s32)handler;
                    table->slots[slot].key = key;
                    table->count++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B628 */

/* localdecomp:start func_L01_0051B700 */
extern s32 gui_l01_textbox_set_line_height(struct GuiElement *, f32 a);
extern s32 gui_textbox_type_id_0051B700[];

extern void text_box_widget_set_line_spacing(void *, f32);
/*
 * Stores a value of the element's block and resets its progress if it is a text block element.
 * Returns 1 then, else 0.
 */
s32 gui_l01_textbox_set_line_height(struct GuiElement *element, f32 value) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B700[0])) {
        text_box_widget_set_line_spacing(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B700 */

/* localdecomp:start func_L01_0051B760 */
extern s32 gui_l01_textbox_set_scroll_alt(struct GuiElement *, f32 a, f32 b);
extern s32 gui_textbox_type_id_0051B760[];

/*
 * Stores x and y of the element's block and resets its progress if it is a text block element.
 * Returns 1 then, else 0.
 */
s32 gui_l01_textbox_set_scroll_alt(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B760[0])) {
        text_box_widget_set_scroll_offset(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B760 */

/* localdecomp:start func_L01_0051B7D0 */
extern s32 gui_textbox_type_id_0051B7D0;
extern s32 text_box_widget_get_line_spacing(void *, f32 *);

/*
 * Reads the float of the element's block into value_out if it is a text block element. Returns 1
 * then, else 0.
 */
s32 gui_l01_textbox_get_line_height(struct GuiElement *element, f32 *value_out) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B7D0)) {
        text_box_widget_get_line_spacing(element, value_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B7D0 */

/* localdecomp:start func_L01_0051B828 */

extern u8 gui_l01_removed_handler_get_value;
extern void *gui_l01_handlers_find_get_value(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_get_value` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_get_value(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_get_value(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_get_value) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B828 */

/* localdecomp:start func_L01_0051B8F8 */
extern void text_box_widget_get_end_position(u8 *, s32, s32);
extern s32 gui_textbox_type_id_0051B8F8;

/*
 * Reads the floats of the element's block into the two outputs if it is a text block element.
 * Returns 1 then, else 0.
 */
s32 gui_l01_textbox_get_end_position(struct GuiElement *element, s32 first_out, s32 second_out) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B8F8)) {
        text_box_widget_get_end_position(element, first_out, second_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B8F8 */

/* localdecomp:start func_L01_0051B960 */
extern s32 gui_textbox_type_id_0051B960;
extern void text_box_widget_set_font(void *, s32);
extern s32 gui_l01_textbox_set_font(struct GuiElement *, s32 x);

/*
 * Stores a byte of the element's block and resets its progress if it is a text block element.
 * Returns 1 then, else 0.
 */
s32 gui_l01_textbox_set_font(struct GuiElement *element, s32 value) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B960)) {
        text_box_widget_set_font(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B960 */

/* localdecomp:start func_L01_0051B9B8 */
extern s32 gui_sprite_set_position(struct GuiElement *p, f32 a, f32 b);

extern s32 gui_sprite_type_id_l01_0051B9B8[];
/* Sets the element's position if it is a sprite element. Returns 1 then, else 0. */
s32 gui_sprite_set_position(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01_0051B9B8[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B9B8 */

/* localdecomp:start func_L01_0051BA20 */
extern s32 gui_sprite_type_id_l01;
extern void gui_element_get_position_front();

/*
 * Reads the element's position into the two outputs if it is a sprite element. Returns 1 then,
 * else 0. Read through $gp (-0x700($gp)): sized scalar.
 */
s32 gui_sprite_get_position(struct GuiElement *element, s32 x_out, s32 y_out) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BA20 */

/* localdecomp:start func_L01_0051BA88 */
extern s32 gui_sprite_set_size(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_sprite_type_id_l01_0051BA88[];

/* Sets the element's width and height if it is a sprite element. Returns 1 then, else 0. */
s32 gui_sprite_set_size(struct GuiElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01_0051BA88[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BA88 */
