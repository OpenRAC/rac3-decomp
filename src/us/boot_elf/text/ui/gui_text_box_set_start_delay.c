#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/ui_types.h"


/* localdecomp:start func_U_003F0D48 */

/* Sets how many frames scrolling text waits before it starts to move. */
void text_box_widget_set_start_delay(Owner *owner, s32 value) {
    ((OwnerState *)owner->state)->unk_4C = value;
}
/* localdecomp:end func_U_003F0D48 */
