#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_sprite_set_flags.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"


/* localdecomp:start func_L01_0051BBB8 */
extern s32 gui_sprite_set_flags(struct GuiElement *, s32 a, s32 b);
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_sprite_type_id_l01;

/*
 * Sets or clears mask bits in the element's flags word if it is a sprite element. Returns 1 then,
 * else 0.
 */
s32 gui_sprite_set_flags(struct GuiElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BBB8 */

/* localdecomp:start func_L01_0051BC20 */
extern s32 gui_sprite_get_flag(struct GuiElement *, s32 a, u8 *out);
extern s32 gui_element_test_flags();
extern s32 gui_sprite_type_id_l01_0051BC20;

/*
 * Writes to is_set whether any of the mask bits are set in the element's flags word if it is a
 * sprite element. Returns 1 then, else 0.
 */
s32 gui_sprite_get_flag(struct GuiElement *element, s32 mask, u8 *is_set) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01_0051BC20)) {
        *is_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BC20 */

/* localdecomp:start func_L01_0051BC88 */
extern s32 gui_sprite_set_alignment(struct GuiElement *, s32 a, s32 b);
extern void gui_element_set_alignment_front();
extern s32 gui_sprite_type_id_l01_0051BC88;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   a sprite element. Returns 1 then, else 0. */
s32 gui_sprite_set_alignment(struct GuiElement *element, s32 align_x, s32 align_y) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01_0051BC88)) {
        gui_element_set_alignment_front(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BC88 */

/* localdecomp:start func_L01_0051BCF0 */
extern s32 gui_sprite_get_alignment(struct GuiElement *, s32 a, s32 b);
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_type_id_l01_0051BCF0;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is a sprite
   element. Returns 1 then, else 0. */
s32 gui_sprite_get_alignment(struct GuiElement *element, s32 align_x_out, s32 align_y_out) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01_0051BCF0)) {
        gui_element_get_alignment_front(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BCF0 */
