#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_sprite_is_type.h"

/* localdecomp:start func_L01_0051EB58 */
extern s32 gui_sprite_type_id_l01_0051EB58;

extern s32 gui_element_is_kind_front(s32, s32);
/* Type test of the class with type id `gui_sprite_type_id_l01`: returns 1 for its own id, else asks the
   base element class (`gui_element_is_kind_front`). */
s32 gui_sprite_is_type(s32 element, s32 type_id) {
    if (type_id != gui_sprite_type_id_l01_0051EB58) return gui_element_is_kind_front(element, type_id);
    return 1;
}
/* localdecomp:end func_L01_0051EB58 */

/* localdecomp:start func_L01_0051EB88 */
extern s32 gui_sprite_type_id_l01_0051EB88;
/* Returns the sprite element type id (`gui_sprite_type_id_l01`). */
s32 gui_sprite_get_type(void) {
    return gui_sprite_type_id_l01_0051EB88;
}
/* localdecomp:end func_L01_0051EB88 */
