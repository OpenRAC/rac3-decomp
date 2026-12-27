#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_layout_build.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_build_from_table();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5C10 */
/* the copy of `gui_table_create_pause` */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align_bits;
    s32 content;
    f32 unk_28;
    s32 flags;
} GuiLayoutEntry;
extern s32 gui_container_create_by_id(s32) __asm__("func_003E9808");
extern void gui_container_set_flags_by_id(s32, s32, s32) __asm__("func_003E9110");
extern void gui_element_set_position_by_id(s32, f32, f32) __asm__("func_003E7770");
extern void gui_element_set_size_by_id_a003B5C10(s32, f32, f32) __asm__("func_003E85A8");
extern void gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32) __asm__("func_003E92A8");
extern void gui_sprite_create(s32, s32, f32, f32, f32, f32, s32) __asm__("func_003E94F0");
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32) __asm__("func_003E9628");
extern void gui_text_create_shadowed_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32, f32) __asm__("func_003E9470");
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32) __asm__("func_003E9710");
extern void gui_text_box_set_scale_by_id_a003B5C10(s32, f32) __asm__("func_003E7A38");
extern void gui_element_set_shadow_offset_by_id(s32, f32, f32) __asm__("func_003E7948");
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern void gui_text_box_set_alignment_a003B5C10(s32, s32, s32) __asm__("func_003E91F0");
extern void gui_element_set_alignment(s32, s32, s32) __asm__("func_003E7CE0");
extern void gui_container_add(s32, s32) __asm__("func_003E89E8");
extern s32 text_get(s32);

/* Builds GUI elements from a table that ends at a zero id. Each entry gives the element's type,
   position, size, color and contents, optional alignment and flags, and the container to add it
   to. */
void gui_build_from_table(GuiLayoutEntry *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    GuiLayoutEntry *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            gui_container_create_by_id(entry->id);
            if (entry->flags & 1) {
                gui_container_set_flags_by_id(entry->id, 1, 1);
                gui_element_set_position_by_id(entry->id, entry->x, entry->y);
                gui_element_set_size_by_id_a003B5C10(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create(entry->id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->unk_28, entry->unk_28);
            break;
        case 4:
            gui_text_create_shadowed_a003B5C10(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_text_box_set_scale_by_id_a003B5C10(entry->id, entry->unk_28);
            gui_element_set_shadow_offset_by_id(entry->id, entry->unk_28 * 0.005f, entry->unk_28 * 0.005f);
            gui_element_set_flags_by_id(entry->id, 0x40, 1);
            if (entry->flags & 8) gui_text_box_set_alignment_a003B5C10(entry->id, 1, 1);
            break;
        }
        /* An axis without a bit set keeps the alignment of an earlier entry (3 at the start). */
        if (entry->align_bits != 0) {
            if (entry->align_bits & 1) align_x = 1;
            else if (entry->align_bits & 2) align_x = 2;
            if (entry->align_bits & 8) align_y = 1;
            else if (entry->align_bits & 0x10) align_y = 2;
            gui_element_set_alignment(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags_by_id(entry->id, 1, 0);
        if (entry->parent_id != 0) gui_container_add(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_003B5C10 */

