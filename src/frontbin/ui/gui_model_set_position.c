#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_model_set_position.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_frame_set_thickness_front(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_model_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_model_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_colour(u8 *p, s32 a);
extern s32 gui_model_set_source();
extern s32 gui_model_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_model_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_model_set_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_model_get_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_model_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_anim_frame(u8 *p, f32 a);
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
extern s32 gui_outline_class_id[];

/* localdecomp:start func_003ECC78 */
extern s32 gui_outline_class_id[];
/* If the element is an outline, sets the thickness of its bars and returns 1; otherwise returns
   0. */
s32 gui_frame_set_thickness_front(u8 *element, f32 bar_width, f32 bar_height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_outline_class_id[0])) {
        *(f32 *)(element + 0x34) = bar_width;
        *(f32 *)(element + 0x38) = bar_height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC78 */

/* localdecomp:start func_003ECCE0 */
extern s32 gui_model_class_id[];
/* If the element is a model, sets its position and returns 1; otherwise returns 0. */
s32 gui_model_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECCE0 */

/* localdecomp:start func_003ECD48 */
extern s32 gui_model_class_id_g;
extern void gui_element_get_position_front();
/* If the element is a model, returns its position and returns 1; otherwise returns 0. */
s32 gui_model_get_position(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD48 */

/* localdecomp:start func_003ECDB0 */
extern s32 gui_model_class_id[];
/* If the element is a model, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_model_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECDB0 */

/* localdecomp:start func_003ECE18 */
extern s32 gui_model_class_id_g;
/* If the element is a model, sets its color and returns 1; otherwise returns 0. */
s32 gui_model_set_colour(u8 *element, s32 colour) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id_g)) {
        *(s32 *)(element + 0x38) = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE18 */

/* localdecomp:start func_003ECE68 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } GuiModelKindVtable;
typedef struct { s32 a, b; GuiModelKindVtable *vt; u8 pad[0x34]; s32 c; s32 d; } GuiModelElementView;
extern s32 gui_model_class_id_003ECE68;
/* If the element is a model, sets its model table and the model's index in it and returns 1;
   otherwise returns 0. */
s32 gui_model_set_source(GuiModelElementView *element, s32 model_table, s32 model_index) {
    if (element->vt->fn(element, gui_model_class_id_003ECE68) != 0) {
        element->d = model_table;
        element->c = model_index;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE68 */

/* localdecomp:start func_003ECEC8 */
extern u8 gui_handlers_removed_model;
extern void *gui_handlers_find_model(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_model_front(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || gui_handlers_find_model(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &gui_handlers_removed_model) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ECEC8 */

/* localdecomp:start func_003ECF98 */
extern s32 gui_model_class_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
/* If the element is a model, sets (b nonzero) or clears the mask a in its flags and returns 1;
   otherwise returns 0. */
s32 gui_model_set_flags(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECF98 */

/* localdecomp:start func_003ED000 */
extern s32 gui_model_class_id_g;
extern s32 gui_element_test_flags();
/* If the element is a model, writes whether any of the given flag bits is set to the output byte
   and returns 1; otherwise returns 0. */
s32 gui_model_get_flag(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED000 */

/* localdecomp:start func_003ED068 */
extern s32 gui_model_class_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
/* If the element is a model, sets its horizontal and vertical alignment and returns 1; otherwise
   returns 0. */
s32 gui_model_set_alignment(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED068 */

/* localdecomp:start func_003ED0D0 */
extern s32 gui_model_class_id_g;
extern void gui_element_get_alignment_front();
/* If the element is a model, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_model_get_alignment(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED0D0 */

/* localdecomp:start func_003ED138 */
extern s32 gui_model_class_id[];
/* If the element is a model, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_model_set_shadow_offset(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED138 */

/* localdecomp:start func_003ED1A0 */
extern s32 gui_model_class_id[];
/* If the element is a model, sets its animation frame and returns 1; otherwise returns 0. */
s32 gui_model_set_anim_frame(u8 *element, f32 frame) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_model_class_id[0])) {
        *(f32 *)(element + 0x3C) = frame;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED1A0 */
