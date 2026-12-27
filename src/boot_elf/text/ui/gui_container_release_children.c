#include "common.h"
#include "names/boot_elf.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_container_release_children();
/* --- end of declarations from other files --- */

/* declarations of 3EAB38.c's earlier functions (tools/port_from_us.py) */
extern s32 gui_object_release();

/* localdecomp:start func_003EE290 */
/* Releases the reference to each of a container's children and clears their slots. The child
   count is left as it is. */
void gui_container_release_children(GuiContainerDestroyView *container) {
    s32 i;
    for (i = 0; i < container->unk_2C->unk_48; i++) {
        s32 *slot = (s32 *)((u8 *)(i << 2) + (s32)container->unk_2C);
        if (*slot != 0) {
            gui_object_release(*slot);
        }
        *slot = 0;
    }
}
/* localdecomp:end func_003EE290 */
