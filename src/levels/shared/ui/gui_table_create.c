#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_table_create.h"
/* localdecomp:start func_L01_004C1028 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 color;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align_flags;
    s32 asset;
    f32 extra;
    s32 flags;
} GuiElementSpec;
extern s32 gui_l01_container_create(s32);
extern s32 gui_container_set_flags(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_element_set_text_scale(s32, f32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 func_L01_00518670(s32, s32, s32);
extern s32 gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern s32 gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 text_get(s32);

/* Creates the GUI elements listed in a table ended by id 0. The type picks the element (0
   container, 1 model, 2 sprite, 3 outline, 4 text with shadow, 5 text box); then alignment,
   visibility and the parent container are applied. */
void gui_table_create(GuiElementSpec *elements) {
    s32 i = 0;
    GuiElementSpec *element;

    while (elements[i].id != 0) {
        element = &elements[i];
        switch (element->type) {
        case 0:
            gui_l01_container_create(element->id);
            if (element->flags & 1) {
                gui_container_set_flags(element->id, 1, 1);
                gui_element_set_position(element->id, element->x, element->y);
                gui_element_set_size(element->id, element->width, element->height);
            }
            break;
        case 1:
            gui_model_create(element->id, element->asset, element->color, element->x, element->y, element->width, element->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(element->id, element->color, element->x, element->y, element->width, element->height, element->asset);
            break;
        case 3:
            gui_outline_create(element->id, element->color, element->x, element->y, element->width, element->height, element->extra, element->extra);
            break;
        case 4:
            gui_text_create_shadowed(element->id, (element->flags & 4) ? text_get(element->asset) : element->asset, element->color, element->x, element->y, element->width, element->height, 0.005f, 0.005f);
            gui_element_set_font(element->id, (element->flags & 0x10) ? 1 : 2);
            if (element->extra != 0.0f) {
                gui_text_set_shrink_to_fit(element->id, 1);
                gui_text_set_fit(element->id, element->extra, 0.0f);
            }
            break;
        case 5:
            gui_text_box_create(element->id, (element->flags & 4) ? text_get(element->asset) : element->asset, element->color, element->x, element->y, element->width, element->height, 1.0f);
            gui_element_set_text_scale(element->id, element->extra);
            gui_element_set_shadow_offset(element->id, element->extra * 0.005f, element->extra * 0.005f);
            gui_element_set_flags(element->id, 0x40, 1);
            if (element->flags & 8) func_L01_00518670(element->id, 1, 1);
            gui_element_set_font(element->id, (element->flags & 0x10) ? 1 : 2);
            if (element->flags & 0x60) {
                gui_textbox_set_options(element->id, 1, 1, 1, 0, 0);
                gui_textbox_set_scroll_timing(element->id, 0xF0, 0, 0.0005f);
            }
            break;
        }
        if (element->align_flags != 0) {
            s32 align_x;
            s32 align_y;
            align_x = 3;
            if (element->align_flags & 1) align_x = 1;
            else if (element->align_flags & 2) align_x = 2;
            align_y = 3;
            if (element->align_flags & 8) align_y = 1;
            else if (element->align_flags & 0x10) align_y = 2;
            func_L01_00516B90(element->id, align_x, align_y);
        }
        if (element->flags & 2) gui_element_set_flags(element->id, 1, 0);
        if (element->parent_id != 0) gui_container_add(element->parent_id, element->id);
        i++;
    }
}
/* localdecomp:end func_L01_004C1028 */
