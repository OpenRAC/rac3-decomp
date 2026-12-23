#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_textbox_set_size.h"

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

/* localdecomp:start func_L01_0051B008 */

extern u8 gui_l01_removed_handler_s32_s16_s16_s32;
extern void *gui_l01_handlers_find_s32_s16_s16_s32(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_s32_s16_s16_s32` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_s32_s16_s16_s32(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || gui_l01_handlers_find_s32_s16_s16_s32(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_s32_s16_s16_s32) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B008 */

/* localdecomp:start func_L01_0051B0D8 */
extern s32 gui_textbox_set_size(u8 *p, f32 a, f32 b);

extern s32 gui_textbox_type_id_0051B0D8[];
extern void gui_element_set_size_front(void *, f32, f32);
/* Sets the element's width and height if it is a text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B0D8[0])) {
        gui_element_set_size_front(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B0D8 */

/* localdecomp:start func_L01_0051B148 */
extern void text_box_widget_set_color(void *, s32);
extern s32 gui_textbox_type_id_0051B148;

/* Sets the element's color (+0x34 of its block) if it is a text block element. Returns 1 then,
   else 0. */
s32 gui_textbox_set_colour(u8 *element, s32 colour) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B148)) {
        text_box_widget_set_color(element, colour);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B148 */

/* localdecomp:start func_L01_0051B1A0 */
extern s32 gui_textbox_type_id_0051B1A0;
extern void gui_element_set_flags_front(void *, s32, s32);
/* Sets or clears mask bits in the element's flags word (+0xC) if it is a text block element.
   Returns 1 then, else 0. */
s32 gui_l01_textbox_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E_0051B1A0 **)(element + 8))->isA(element, gui_textbox_type_id_0051B1A0)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B1A0 */

/* localdecomp:start func_L01_0051B208 */
extern s32 gui_textbox_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_element_test_flags();
extern s32 gui_textbox_type_id_0051B208;

/* Writes to is_set whether any of the mask bits are set in the element's flags word (+0xC) if it
   is a text block element. Returns 1 then, else 0. */
s32 gui_textbox_get_flag(u8 *element, s32 mask, u8 *is_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B208)) {
        *is_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B208 */

/* localdecomp:start func_L01_0051B270 */
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_textbox_type_id;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   a text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_alignment(u8 *element, s32 align_x, s32 align_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id)) {
        gui_element_set_alignment_front(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B270 */

/* localdecomp:start func_L01_0051B2D8 */
extern s32 gui_textbox_get_alignment(u8 *p, s32 a, s32 b);
extern void gui_element_get_alignment_front();
extern s32 gui_textbox_type_id_0051B2D8;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is a text
   block element. Returns 1 then, else 0. */
s32 gui_textbox_get_alignment(u8 *element, s32 align_x_out, s32 align_y_out) {
    if ((*(VT_0051B2D8 **)(element + 8))->isA(element, gui_textbox_type_id_0051B2D8)) {
        gui_element_get_alignment_front(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B2D8 */

/* localdecomp:start func_L01_0051B340 */
extern s32 gui_textbox_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_type_id_0051B340[];

/* Sets the element's drop shadow offset (+0x20, +0x24) if it is a text block element. Returns 1
   then, else 0. */
s32 gui_textbox_set_shadow_offset(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051B340[0])) {
        *(f32 *)(element + 0x20) = x;
        *(f32 *)(element + 0x24) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B340 */
