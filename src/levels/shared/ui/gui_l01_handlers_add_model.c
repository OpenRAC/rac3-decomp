#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_handlers_add_model.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;

/* localdecomp:start func_L01_0051C7D0 */

extern u8 D_L01_001E2457_0051C7D0;
extern void *func_L01_00519D18_0051C7D0(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519D18 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_model(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519D18_0051C7D0(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E2457_0051C7D0) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051C7D0 */

/* localdecomp:start func_L01_0051C8A0 */
extern s32 gui_l01_model_set_flags(u8 *p, s32 a, s32 b);
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_l01_model_type_id_0051C8A0;

/* Sets or clears mask bits in the element's flags word (+0xC) if it is an element of type
   `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_l01_model_type_id_0051C8A0)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C8A0 */

/* localdecomp:start func_L01_0051C908 */
extern s32 gui_l01_model_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_element_test_flags();
extern s32 gui_l01_model_type_id_0051C908;

/* Writes to is_set whether any of the mask bits are set in the element's flags word (+0xC) if it
   is an element of type `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_get_flag(u8 *element, s32 mask, u8 *is_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_l01_model_type_id_0051C908)) {
        *is_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C908 */

/* localdecomp:start func_L01_0051C970 */
extern s32 gui_l01_model_set_alignment(u8 *p, s32 a, s32 b);
extern void gui_element_set_alignment_front();
extern s32 gui_l01_model_type_id_0051C970;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   an element of type `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_set_alignment(u8 *element, s32 align_x, s32 align_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_l01_model_type_id_0051C970)) {
        gui_element_set_alignment_front(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C970 */

/* localdecomp:start func_L01_0051C9D8 */
extern s32 gui_l01_model_get_alignment(u8 *p, s32 a, s32 b);
extern void gui_element_get_alignment_front();
extern s32 gui_l01_model_type_id_0051C9D8;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is an element
   of type `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_get_alignment(u8 *element, s32 align_x_out, s32 align_y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_l01_model_type_id_0051C9D8)) {
        gui_element_get_alignment_front(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C9D8 */

/* localdecomp:start func_L01_0051CA40 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiModelShadowVtable;

extern s32 gui_l01_model_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_l01_model_type_id_0051CA40[];

/* Sets the element's drop shadow offset (+0x20, +0x24) if it is an element of type
   `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_set_shadow_offset(u8 *element, f32 x, f32 y) {
    if ((*(GuiModelShadowVtable **)(element + 8))->isA(element, gui_l01_model_type_id_0051CA40[0])) {
        *(f32 *)(element + 0x20) = x;
        *(f32 *)(element + 0x24) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051CA40 */
