#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EEBB8 */
/* from frontbin twin `frame_widget_center_on` */
void frame_widget_center_on(struct GuiElement *p, f32 *a) {
    p->x = a[0] + (a[2] - a[0]) * 0.5f;
    p->y = a[1] + (a[3] - a[1]) * 0.5f;
}
/* localdecomp:end func_003EEBB8 */
