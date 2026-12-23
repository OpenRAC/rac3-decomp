#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_text_set_flags.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
typedef struct { u8 b[16]; } GuiSpriteBoundsCopy;

/* localdecomp:start func_L01_0051A630 */

extern u8 gui_l01_removed_handler_value;
extern void *gui_l01_handlers_find_value(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_value` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_value(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || gui_l01_handlers_find_value(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_value) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A630 */

/* localdecomp:start func_L01_0051A700 */
extern s32 gui_text_set_flags(u8 *p, s32 a, s32 b);
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_text_type_id_l01_0051A700;

/* Sets or clears mask bits in the element's flags word (+0xC) if it is a text element. Returns 1
   then, else 0. */
s32 gui_text_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_l01_0051A700)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A700 */

/* localdecomp:start func_L01_0051A768 */

extern u8 gui_l01_removed_handler_s32x2;
extern void *gui_l01_handlers_find_s32x2(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_s32x2` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_s32x2(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || gui_l01_handlers_find_s32x2(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_s32x2) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A768 */

/* localdecomp:start func_L01_0051A838 */
extern s32 gui_text_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_element_test_flags();
extern s32 gui_text_type_id_l01_0051A838;

/* Writes to is_set whether any of the mask bits are set in the element's flags word (+0xC) if it
   is a text element. Returns 1 then, else 0. */
s32 gui_text_get_flag(u8 *element, s32 mask, u8 *is_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_l01_0051A838)) {
        *is_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A838 */

/* localdecomp:start func_L01_0051A8A0 */

extern u8 gui_l01_removed_handler_get_flag;
extern void *gui_l01_handlers_find_get_flag(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_get_flag` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_get_flag(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || gui_l01_handlers_find_get_flag(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_get_flag) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A8A0 */

/* localdecomp:start func_L01_0051A970 */
extern s32 gui_text_set_alignment(u8 *p, s32 a, s32 b);
extern void gui_element_set_alignment_front();
extern s32 gui_text_type_id_l01_0051A970;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   a text element. Returns 1 then, else 0. */
s32 gui_text_set_alignment(u8 *element, s32 align_x, s32 align_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_l01_0051A970)) {
        gui_element_set_alignment_front(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A970 */

/* localdecomp:start func_L01_0051A9D8 */
extern s32 gui_text_get_alignment(u8 *p, s32 a, s32 b);
extern void gui_element_get_alignment_front();
extern s32 gui_text_type_id_l01_0051A9D8;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is a text
   element. Returns 1 then, else 0. */
s32 gui_text_get_alignment(u8 *element, s32 align_x_out, s32 align_y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_text_type_id_l01_0051A9D8)) {
        gui_element_get_alignment_front(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A9D8 */

/* localdecomp:start func_L01_0051AA40 */

extern u8 gui_l01_removed_handler_alignment;
extern void *gui_l01_handlers_find_alignment(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_alignment` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_alignment(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || gui_l01_handlers_find_alignment(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_alignment) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051AA40 */
