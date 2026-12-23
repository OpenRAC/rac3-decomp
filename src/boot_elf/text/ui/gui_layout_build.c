#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_layout_build.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gui_build_from_table();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5C10 */
/* the copy of func_L01_00491AF0 */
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
    f32 f28;
    s32 flags;
} GuiLayoutEntry;
extern s32 gui_container_create_by_id_a003B5C10(s32) __asm__("func_003E9808");
extern void gui_container_set_flags_by_id_a003B5C10(s32, s32, s32) __asm__("func_003E9110");
extern void gui_element_set_position_by_id_a003B5C10(s32, f32, f32) __asm__("func_003E7770");
extern void gui_element_set_size_boot_a003B5C10(s32, f32, f32) __asm__("func_003E85A8");
extern void gui_model_create_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32) __asm__("func_003E92A8");
extern void gui_sprite_create_a003B5C10(s32, s32, f32, f32, f32, f32, s32) __asm__("func_003E94F0");
extern void gui_outline_create_a003B5C10(s32, s32, f32, f32, f32, f32, f32, f32) __asm__("func_003E9628");
extern void gui_text_create_shadowed_boot_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32, f32) __asm__("func_003E9470");
extern void gui_text_box_create_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32) __asm__("func_003E9710");
extern void gui_text_box_set_scale_boot_a003B5C10(s32, f32) __asm__("func_003E7A38");
extern void gui_element_set_shadow_offset_by_id_a003B5C10(s32, f32, f32) __asm__("func_003E7948");
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern void gui_text_box_set_alignment_boot_a003B5C10(s32, s32, s32) __asm__("func_003E91F0");
extern void gui_element_set_alignment_a003B5C10(s32, s32, s32) __asm__("func_003E7CE0");
extern void gui_container_add_a003B5C10(s32, s32) __asm__("func_003E89E8");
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
            gui_container_create_by_id_a003B5C10(entry->id);
            if (entry->flags & 1) {
                gui_container_set_flags_by_id_a003B5C10(entry->id, 1, 1);
                gui_element_set_position_by_id_a003B5C10(entry->id, entry->x, entry->y);
                gui_element_set_size_boot_a003B5C10(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create_a003B5C10(entry->id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create_a003B5C10(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create_a003B5C10(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->f28, entry->f28);
            break;
        case 4:
            gui_text_create_shadowed_boot_a003B5C10(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create_a003B5C10(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_text_box_set_scale_boot_a003B5C10(entry->id, entry->f28);
            gui_element_set_shadow_offset_by_id_a003B5C10(entry->id, entry->f28 * 0.005f, entry->f28 * 0.005f);
            gui_element_set_flags_by_id(entry->id, 0x40, 1);
            if (entry->flags & 8) gui_text_box_set_alignment_boot_a003B5C10(entry->id, 1, 1);
            break;
        }
        /* An axis without a bit set keeps the alignment of an earlier entry (3 at the start). */
        if (entry->align_bits != 0) {
            if (entry->align_bits & 1) align_x = 1;
            else if (entry->align_bits & 2) align_x = 2;
            if (entry->align_bits & 8) align_y = 1;
            else if (entry->align_bits & 0x10) align_y = 2;
            gui_element_set_alignment_a003B5C10(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags_by_id(entry->id, 1, 0);
        if (entry->parent_id != 0) gui_container_add_a003B5C10(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_003B5C10 */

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
