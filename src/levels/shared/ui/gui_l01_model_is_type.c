#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_model_is_type.h"

/* localdecomp:start func_L01_00521630 */
extern s32 gui_l01_model_type_id_00521630;

extern s32 gui_element_is_kind_front(s32, s32);
/* Type test of the class with type id `gui_l01_model_type_id`: returns 1 for its own id, else asks the
   base element class (`gui_element_is_kind_front`). */
s32 gui_l01_model_is_type(s32 element, s32 type_id) {
    if (type_id != gui_l01_model_type_id_00521630) return gui_element_is_kind_front(element, type_id);
    return 1;
}
/* localdecomp:end func_L01_00521630 */

/* localdecomp:start func_L01_00521660 */
extern s32 gui_l01_model_type_id;
/* Returns the type id `gui_l01_model_type_id`. */
s32 gui_l01_model_get_type(void) {
    return gui_l01_model_type_id;
}
/* localdecomp:end func_L01_00521660 */
