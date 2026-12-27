#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c3_gui_table_create.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

extern struct Pad *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */

/* localdecomp:start func_L01_0049CA28 */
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
extern void gui_container_set_flags_l01(s32, s32, s32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern void gui_container_add(s32, s32);
extern s32 text_get(s32);

/* Builds or adjusts GUI elements from a table that ends at a zero id. Each entry gives an
   element type (0 existing element, 1 model, 2 sprite, 3 outline, 4 text with drop shadow, 5
   text box), position, size, color and contents, optional alignment and flags, and the container
   to add it to. */
void menu_1c3_gui_table_create(Menu1c3GuiElementSpec *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    Menu1c3GuiElementSpec *entry;

    while (table[i].element_id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            gui_l01_container_create(entry->element_id);
            if (entry->flags & 1) {
                gui_container_set_flags(entry->element_id, 1, 1);
                gui_element_set_position(entry->element_id, entry->x, entry->y);
                gui_element_set_size(entry->element_id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create(entry->element_id, entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(entry->element_id, entry->color, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create(entry->element_id, entry->color, entry->x, entry->y, entry->width, entry->height, entry->unk_28, entry->unk_28);
            break;
        case 4:
            gui_text_create_shadowed(entry->element_id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create(entry->element_id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_element_set_text_scale(entry->element_id, entry->unk_28);
            gui_element_set_shadow_offset(entry->element_id, entry->unk_28 * 0.005f, entry->unk_28 * 0.005f);
            gui_element_set_flags(entry->element_id, 0x40, 1);
            if (entry->flags & 8) gui_container_set_flags_l01(entry->element_id, 1, 1);
            break;
        }
        /* An axis without a bit set keeps the alignment of an earlier entry (3 at the start). */
        if (entry->align_bits != 0) {
            if (entry->align_bits & 1) align_x = 1;
            else if (entry->align_bits & 2) align_x = 2;
            if (entry->align_bits & 8) align_y = 1;
            else if (entry->align_bits & 0x10) align_y = 2;
            gui_element_set_flags_level(entry->element_id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags(entry->element_id, 1, 0);
        if (entry->parent_id != 0) gui_container_add(entry->parent_id, entry->element_id);
        i++;
    }
}
/* localdecomp:end func_L01_0049CA28 */
