#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/buffer_pool_size.h"
#include "structs/globals_system.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 buffer_pool_size(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003BB8E8 */
extern s32 buffer_pool_slots[];
extern s32 buffer_pool_slot_flags[];
/* Returns the size of the pool buffer at the given address (0x4F000 or 0x12C00), or -1 if it is
   not one. */
s32 buffer_pool_size(s32 address) {
    s32 i = 0;
    s32 large_size = 0x4F000;
    s32 *q = buffer_pool_slot_flags;
    s32 *p = buffer_pool_slots;
    do {
        i++;
        if (p[0] == address) return (q[0] & 1) ? large_size : 0x12C00;
        q += 2;
        p += 2;
    } while (i < 7);
    return -1;
}
/* localdecomp:end func_003BB8E8 */
