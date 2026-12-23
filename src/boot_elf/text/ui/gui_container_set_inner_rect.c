#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_container_set_inner_rect.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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

/* declarations of 3EAC98.c's earlier functions */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);

/* localdecomp:start func_003ED688 */
extern void container_widget_set_child_area(u8 *, f32, f32, f32, f32);
extern s32 gui_container_type_id[];
/* If the element is a container, sets the part of its rectangle that it lays its contents out in
   and clips to, as fractions: left, right, top, bottom. Returns 1 if it was, else 0. */
s32 gui_container_set_child_area(void *element, f32 left, f32 right, f32 top, f32 bottom) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_container_type_id[0]) != 0) {
        container_widget_set_child_area((u8 *)element, left, right, top, bottom);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED688 */

/* localdecomp:start func_003ED718 */
extern u8 gui_handlers_removed_f32x4;
extern void *gui_handlers_find_child_area(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of four-float
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_set_child_area(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_child_area(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_f32x4) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED718 */

/* localdecomp:start func_003ED7E8 */
typedef struct GuiContainerElement GuiContainerElement;
typedef struct { u8 pad[0x10]; s32 (*f10)(GuiContainerElement *, s32); } GuiContainerVtable;
struct GuiContainerElement { u8 pad[8]; GuiContainerVtable *vt; };
extern s32 gui_container_type_id_003ED7E8;
extern s32 gui_container_add_element_by_id_front(GuiContainerElement *a, s32 b);
/* If the element is a container, adds the element with id child_id to it and returns the result
   of that; 0 if it is not a container. */
s32 gui_container_add_child(GuiContainerElement *element, s32 child_id) {
    if (element->vt->f10(element, gui_container_type_id_003ED7E8)) return gui_container_add_element_by_id_front(element, child_id);
    return 0;
}
/* localdecomp:end func_003ED7E8 */

/* localdecomp:start func_003ED840 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } GuiContainerKindVtable;
typedef struct { s32 a, b; GuiContainerKindVtable *vt; } GuiContainerKindView;
extern void *gui_container_type_id_003ED840[];
extern void gui_container_release_children();
/* If the element is a container, releases all its children. Returns 1 if it was, else 0. */
s32 gui_container_release_children_handler(GuiContainerKindView *element) {
    if (element->vt->fn(element, gui_container_type_id_003ED840[0]) == 0) return 0;
    gui_container_release_children(element);
    return 1;
}
/* localdecomp:end func_003ED840 */

/* localdecomp:start func_003ED890 */
extern u8 gui_handlers_removed_no_args;
extern void *gui_handlers_find_no_args(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of no-argument
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_release_children(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_no_args(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &gui_handlers_removed_no_args) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED890 */

/* localdecomp:start func_003ED960 */
extern s32 gui_container_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a container, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_container_set_flags_handler(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED960 */

/* localdecomp:start func_003ED9C8 */
extern s32 gui_container_type_id_g;
extern s32 gui_element_test_flags();
/* If the element is a container, writes 1 or 0 to out: whether it has any of the flag bits in
   mask. Returns 1 if it was, else 0. */
s32 gui_container_get_flag_handler(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED9C8 */

/* localdecomp:start func_003EDA30 */
extern s32 gui_container_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a container, sets its horizontal and vertical alignment. Returns 1 if it
   was, else 0. */
s32 gui_container_set_alignment_handler(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDA30 */

/* localdecomp:start func_003EDA98 */
extern s32 gui_container_type_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a container, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_container_get_alignment_handler(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDA98 */

/* localdecomp:start func_003EDB00 */
extern s32 gui_container_type_id[];
/* If the element is a container, sets how far its drop shadow is offset. Returns 1 if it was,
   else 0. */
s32 gui_container_set_shadow_offset_handler(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDB00 */

/* localdecomp:start func_003EDB68 */
extern s32 gui_container_type_id[];
extern void gui_element_set_position_front(void *, f32, f32);
/* If the element is a container, sets its position to (x, y), in fractions of the parent
   rectangle. Returns 1 if it was, else 0. */
s32 gui_container_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id[0])) {
        gui_element_set_position_front(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDB68 */

/* localdecomp:start func_003EDBD8 */
extern s32 gui_container_type_id_g;
extern void gui_element_get_position_front();
/* If the element is a container, writes its position through the two pointers. Returns 1 if it
   was, else 0. */
s32 gui_container_get_position_handler(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDBD8 */

/* localdecomp:start func_003EDC40 */
extern s32 gui_container_type_id[];
extern void gui_element_set_size_front(void *, f32, f32);
/* If the element is a container, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_container_set_size_handler(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_container_type_id[0])) {
        gui_element_set_size_front(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDC40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EDCB0);
