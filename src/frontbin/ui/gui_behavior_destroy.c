#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA910 */
extern s32 operator_delete();
extern u8 gui_behavior_vtable[];
/* Base destructor of a GUI behavior: restores the base vtable and frees the object when bit 0 of
   `flags` is set. */
void gui_behavior_destroy(struct GuiBehavior2 *behavior, s32 flags) {
    behavior->unk_04 = gui_behavior_vtable;
    if (flags & 1) operator_delete(behavior);
}
/* localdecomp:end func_003AA910 */
