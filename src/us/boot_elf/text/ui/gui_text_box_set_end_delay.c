#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/ui_types.h"


/* localdecomp:start func_U_003F0D58 */

/* Sets how many frames scrolling text rests after it has scrolled past. */
void text_box_widget_set_end_delay(Owner *owner, s32 value) {
    ((OwnerState *)owner->state)->unk_54 = value;
}
/* localdecomp:end func_U_003F0D58 */
