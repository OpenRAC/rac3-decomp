#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_create_elements.h"

/* localdecomp:start func_L01_00492D00 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align;
    s32 content;
    f32 thickness;
    s32 flags;
} PauseMenuElementDef;
extern s32 gui_l01_container_create(s32);
extern void gui_container_set_flags(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_element_set_text_scale(s32, f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern void func_L01_00516B90_00492D00(s32, s32, s32);
extern void gui_container_add(s32, s32);
extern s32 text_get(s32);

/* Creates the GUI elements listed in a table ended by a zero id: by type a container (0), model
   (1), sprite (2), outline (3), shadowed text (4) or text box (5). It then applies each entry's
   alignment, hides those with flag 2 and adds each to its parent container. Flag 4 means the
   content is a text number. */
void pause_menu_create_elements(PauseMenuElementDef *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    PauseMenuElementDef *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            gui_l01_container_create(entry->id);
            if (entry->flags & 1) {
                gui_container_set_flags(entry->id, 1, 1);
                gui_element_set_position(entry->id, entry->x, entry->y);
                gui_element_set_size(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create(entry->id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->thickness, entry->thickness);
            break;
        case 4:
            gui_text_create_shadowed(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_element_set_text_scale(entry->id, entry->thickness);
            gui_element_set_shadow_offset(entry->id, entry->thickness * 0.005f, entry->thickness * 0.005f);
            gui_element_set_flags(entry->id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->id, 1, 1);
            break;
        }
        /* The two alignments are not reset between entries, so an axis with no bit set keeps the
           previous value. */
        if (entry->align != 0) {
            if (entry->align & 1) align_x = 1;
            else if (entry->align & 2) align_x = 2;
            if (entry->align & 8) align_y = 1;
            else if (entry->align & 0x10) align_y = 2;
            func_L01_00516B90_00492D00(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags(entry->id, 1, 0);
        if (entry->parent_id != 0) gui_container_add(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_L01_00492D00 */
