#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/set_counter_handler.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);

/* localdecomp:start func_00125B68 */
int DIntr(void);
int EIntr(void);
extern s32 i_set_counter_handler();

/* Sets a counter's alarm handler with interrupts disabled and returns the result. */
s32 set_counter_handler(s32 id, s32 time, s32 handler, s32 arg) {
    s32 interrupts_were_enabled;
    s32 result;

    interrupts_were_enabled = DIntr();
    result = i_set_counter_handler(id, time, handler, arg);
    if (interrupts_were_enabled) {
        EIntr();
    }
    return result;
}
/* localdecomp:end func_00125B68 */
