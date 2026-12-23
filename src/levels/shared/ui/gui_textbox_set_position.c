#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_textbox_set_position.h"

typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;

/* localdecomp:start func_L01_0051AD70 */
extern s32 gui_l01_handlers_add_small_value(void *, s32, void *);

extern s32 gui_l01_removed_handler_small_value;
extern s32 gui_l01_handlers_find_small_value();
/* Adds a handler under a key to the 3-entry table that `gui_l01_handlers_find_small_value` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_small_value(void *table_ptr, s32 key, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (gui_l01_handlers_find_small_value() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&gui_l01_removed_handler_small_value) {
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
/* localdecomp:end func_L01_0051AD70 */

/* localdecomp:start func_L01_0051AE48 */
extern s32 gui_textbox_set_position(u8 *p, f32 a, f32 b);

extern s32 gui_textbox_type_id_0051AE48[];
extern void gui_element_set_position_front(void *, f32, f32);
/* Sets the element's position (+0x10, +0x14) if it is a text block element. Returns 1 then, else
   0. */
s32 gui_textbox_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id_0051AE48[0])) {
        gui_element_set_position_front(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AE48 */

/* localdecomp:start func_L01_0051AEB8 */
extern s32 gui_textbox_get_position(u8 *p, s32 a, s32 b);
extern void gui_element_get_position_front();
extern s32 gui_textbox_type_id;

/* Reads the element's position into the two outputs if it is a text block element. Returns 1
   then, else 0. */
s32 gui_textbox_get_position(u8 *element, s32 x_out, s32 y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AEB8 */

/* localdecomp:start func_L01_0051AF20 */
extern s32 gui_textbox_set_text(u8 *p, s32 a);
extern s32 gui_textbox_type_id;

extern void text_box_widget_set_text(void *, s32);
/* Sets the element's string (kept by pointer), restarting the block if it needs to if it is a
   text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_text(u8 *element, s32 text) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_textbox_type_id)) {
        text_box_widget_set_text(element, text);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AF20 */
