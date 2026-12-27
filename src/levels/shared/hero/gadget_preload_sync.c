#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0042CD88 */
extern void disc_read_update(s32);
extern void gadget_preload(s32, s32);

/* Loads a gadget's data into a buffer slot and waits for the disc before and after. */
void gadget_preload_sync(s32 class_id, s32 slot) {
    disc_read_update(1);
    gadget_preload(class_id, slot);
    disc_read_update(1);
}
/* localdecomp:end func_L01_0042CD88 */

LINKER_REMNANT("asm/levels", func_L01_0042CDD0);
