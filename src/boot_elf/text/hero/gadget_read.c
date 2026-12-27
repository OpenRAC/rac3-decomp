#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/gadget_read.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"
#include "structs/hero_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void gadget_read_done();
extern s32 disc_read_start_callback();

/* localdecomp:start func_0039AC98 */
extern GadgetDiscToc disc_toc;
extern struct GadgetBufferArea gadget_buffer_area;
__asm__(".extern D_001D6000_0039AC98, 4");
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern void gadget_sounds_read();
/* Starts reading a gadget into buffer for a slot, its sound data first unless skip_sounds is
   set. Returns the read call's result, or 0 when the gadget has no data or another read is
   pending. */
s32 gadget_read(s32 gadget_index, s32 slot, s32 buffer, s32 skip_sounds) {
    s32 pending;
    if (disc_toc.el[gadget_index].count != 0) {
        pending = D_001D6000_0039AC98;
        if (pending == -1) {
            *(volatile s32 *)&D_001D6000_0039AC98 = gadget_index;
            *(volatile s32 *)&D_001D6004_0039AC98 = slot;
            *(volatile s32 *)&D_001D6008_0039AC98 = buffer;
            if (slot >= 0) {
                gadget_buffer_area.arr[slot] = pending;
            }
            if (disc_toc.el[gadget_index].sound_bank != 0 && skip_sounds == 0) {
                return disc_read_start_callback(buffer, disc_toc.el[gadget_index].unk_0C + disc_toc.unk_458C, disc_toc.el[gadget_index].sound_bank, gadget_sounds_read, &D_001D6000_0039AC98);
            }
            return disc_read_start_callback(buffer, disc_toc.el[gadget_index].sector + disc_toc.unk_458C, disc_toc.el[gadget_index].count, gadget_read_done, &D_001D6000_0039AC98);
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039AC98 */
