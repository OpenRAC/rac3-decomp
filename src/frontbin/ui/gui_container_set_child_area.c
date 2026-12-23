#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_container_set_child_area.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_container_set_child_area(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 gui_container_add_child();
extern s32 gui_container_release_children_handler();
extern s32 gui_container_set_flags_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_get_flag_handler(u8 *p, s32 a, u8 *out);
extern s32 gui_container_set_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_get_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_set_shadow_offset_handler(u8 *p, f32 a, f32 b);
extern s32 gui_container_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_container_get_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_set_size_handler(u8 *p, f32 a, f32 b);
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
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);

/* localdecomp:start func_003ED2D0 */
extern void container_widget_set_child_area(u8 *, f32, f32, f32, f32);
extern s32 gui_container_class_id[];
/* If the element is a container, sets the part of its rectangle the children are laid out in
   (left, right, top and bottom as fractions) and returns 1; otherwise returns 0. */
s32 gui_container_set_child_area(void *element, f32 left, f32 right, f32 top, f32 bottom) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_container_class_id[0]) != 0) {
        container_widget_set_child_area((u8 *)element, left, right, top, bottom);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED2D0 */

/* localdecomp:start func_003ED360 */
extern u8 gui_child_area_table_deleted_slot;
extern void *gui_handlers_find_child_area(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_set_child_area(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_child_area(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_child_area_table_deleted_slot) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED360 */

/* localdecomp:start func_003ED430 */
typedef struct GuiContainerElement GuiContainerElement;
typedef struct { u8 pad[0x10]; s32 (*f10)(GuiContainerElement *, s32); } GuiContainerVtable;
struct GuiContainerElement { u8 pad[8]; GuiContainerVtable *vt; };
extern s32 gui_container_class_id_003ED430;
extern s32 gui_container_add_element_by_id_front(GuiContainerElement *a, s32 b);
/* If the element is a container, adds the element with the given id to its children and returns
   1 when that worked; otherwise returns 0. */
s32 gui_container_add_child(GuiContainerElement *element, s32 child_id) {
    if (element->vt->f10(element, gui_container_class_id_003ED430)) return gui_container_add_element_by_id_front(element, child_id);
    return 0;
}
/* localdecomp:end func_003ED430 */

/* localdecomp:start func_003ED488 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } V_3E7F20;
typedef struct { s32 a, b; V_3E7F20 *vt; } S_3E7F20;
extern void *gui_container_class_id_003ED488[];
extern void gui_container_release_children();
/* If the element is a container, releases all its children and returns 1; otherwise returns 0. */
s32 gui_container_release_children_handler(S_3E7F20 *element) {
    if (element->vt->fn(element, gui_container_class_id_003ED488[0]) == 0) return 0;
    gui_container_release_children(element);
    return 1;
}
/* localdecomp:end func_003ED488 */

/* localdecomp:start func_003ED4D8 */
extern u8 gui_release_table_deleted_slot;
extern void *gui_handlers_find_no_args(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_release_children(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_no_args(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_release_table_deleted_slot) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED4D8 */

/* localdecomp:start func_003ED5A8 */
extern s32 gui_container_class_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a container, sets (b nonzero) or clears the mask a in its flags and returns
   1; otherwise returns 0. */
s32 gui_container_set_flags_handler(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED5A8 */

/* localdecomp:start func_003ED610 */
extern s32 gui_container_class_id_g;
extern s32 gui_element_test_flags();
/* If the element is a container, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 gui_container_get_flag_handler(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED610 */

/* localdecomp:start func_003ED678 */
extern s32 gui_container_class_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a container, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_container_set_alignment_handler(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED678 */

/* localdecomp:start func_003ED6E0 */
extern s32 gui_container_class_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a container, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_container_get_alignment_handler(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED6E0 */

/* localdecomp:start func_003ED748 */
extern s32 gui_container_class_id[];
/* If the element is a container, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_container_set_shadow_offset_handler(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED748 */

/* localdecomp:start func_003ED7B0 */
extern s32 gui_container_class_id[];
extern void gui_element_set_position_front(void *, f32, f32);
/* If the element is a container, sets its position and returns 1; otherwise returns 0. */
s32 gui_container_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id[0])) {
        gui_element_set_position_front(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED7B0 */

/* localdecomp:start func_003ED820 */
extern s32 gui_container_class_id_g;
extern void gui_element_get_position_front();
/* If the element is a container, returns its position and returns 1; otherwise returns 0. */
s32 gui_container_get_position_handler(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED820 */

/* localdecomp:start func_003ED888 */
extern s32 gui_container_class_id[];
extern void gui_element_set_size_front(void *, f32, f32);
/* If the element is a container, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_container_set_size_handler(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_class_id[0])) {
        gui_element_set_size_front(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED888 */

LINKER_REMNANT("asm/remnants", func_003ED8F8);
