#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/ui_types.h"


/* localdecomp:start func_U_003F0D38 */

/* Sets the text box's scroll speed per frame; the value is multiplied by 5/6, the 60 Hz to 50 Hz
   factor. */
void text_box_widget_set_scroll_speed(Owner *owner, f32 value) {
    ((OwnerState *)owner->state)->unk_50 = value;
}
/* localdecomp:end func_U_003F0D38 */
