#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_build_from_table.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_get();
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern void gui_build_from_table();
extern s32 gui_element_set_alignment(s32, s32, s32);

typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fC; f32 f10; f32 f14; f32 f18; f32 f1C;
    u32 f20; s32 f24; f32 f28; u32 f2C;
} E_3B02A0;
extern void gui_container_create_by_id();
extern s32 gui_container_set_flags_by_id(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_set_scale_by_id(s32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_text_box_set_alignment(s32, s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
/* localdecomp:start func_003B5858 */
typedef struct {
    s32 element_id; s32 parent_id; s32 kind; s32 color; f32 x; f32 y; f32 width; f32 height;
    u32 align_flags; s32 f24; f32 f28; u32 flags;
} GuiElementDef;
extern void gui_container_create_by_id();
extern s32 gui_container_set_flags_by_id(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_set_scale_by_id(s32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_text_box_set_alignment(s32, s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 text_get();
/* Creates the GUI elements described by a table that ends with a zero id. Each row gives the
   kind of element, its place, size and color, its alignment and the container it goes in. */
void gui_build_from_table(GuiElementDef *table) {
    s32 i;
    s32 h_align = 3;
    s32 v_align = 3;
    for (i = 0; table[i].element_id != 0; i++) {
        GuiElementDef *e = &table[i];
        u32 f;
        /* Kinds: 0 an existing element, 1 a model, 2 a sprite, 3 `gui_outline_create`'s element, 4 and
           5 text; flag 4 means the value at +0x24 is a text id. */
        switch (e->kind) {
        case 0:
            ((s32 (*)())gui_container_create_by_id)(e->element_id);
            if (e->flags & 1) {
                gui_container_set_flags_by_id(e->element_id, 1, 1);
                gui_element_set_position_by_id(e->element_id, e->x, e->y);
                gui_element_set_size_by_id(e->element_id, e->width, e->height);
            }
            break;
        case 1:
            gui_model_create(e->element_id, e->f24, e->color, e->x, e->y, e->width, e->height, 0.0f);
            break;
        case 2:
            ((s32 (*)(s32, s32, f32, f32, f32, f32, s32))gui_sprite_create)(e->element_id, e->color, e->x, e->y, e->width, e->height, e->f24);
            break;
        case 3:
            gui_outline_create(e->element_id, e->color, e->x, e->y, e->width, e->height, e->f28, e->f28);
            break;
        case 4: {
            s32 id;
            if (e->flags & 4) id = text_get(e->f24);
            else id = e->f24;
            gui_text_create_shadowed(e->element_id, id, e->color, e->x, e->y, e->width, e->height, 0.005f, 0.005f);
            break;
        }
        case 5: {
            s32 id;
            if (e->flags & 4) id = text_get(e->f24);
            else id = e->f24;
            gui_text_box_create(e->element_id, id, e->color, e->x, e->y, e->width, e->height, 1.0f);
            gui_text_box_set_scale_by_id(e->element_id, e->f28);
            gui_element_set_shadow_offset_by_id(e->element_id, e->f28 * 0.005f, e->f28 * 0.005f);
            gui_element_set_flags_by_id(e->element_id, 0x40, 1);
            if (e->flags & 8) gui_text_box_set_alignment(e->element_id, 1, 1);
            break;
        }
        }
        f = e->align_flags;
        if (f != 0) {
            if (f & 1) h_align = 1;
            else if (f & 2) h_align = 2;
            if (f & 8) v_align = 1;
            else if (f & 0x10) v_align = 2;
            gui_element_set_alignment(e->element_id, h_align, v_align);
        }
        if (e->flags & 2) gui_element_set_flags_by_id(e->element_id, 1, 0);
        if (e->parent_id) gui_container_add(e->parent_id, e->element_id);
    }
}
/* localdecomp:end func_003B5858 */
