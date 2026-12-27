#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_table_set_alpha.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_004C13B0 */

extern s32 color_modulate(s32, s32);
extern void gui_element_set_colour(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);

/* Fades a GUI element table: each entry with a nonzero type gets its color combined with `alpha`
   (0 to 128), and text elements have flag 0x40 set only while alpha is above 64. */
void gui_table_set_alpha(s32 alpha, GuiTableElement *elements) {
    s32 i;

    for (i = 0; elements[i].element_id != 0; i++) {
        if (elements[i].kind != 0) {
            gui_element_set_colour(elements[i].element_id, color_modulate(elements[i].color, (alpha << 24) + 0x808080));
        }
        if (elements[i].kind == 4) {
            gui_element_set_flags(elements[i].element_id, 64, alpha > 64);
        }
    }
}
/* localdecomp:end func_L01_004C13B0 */
