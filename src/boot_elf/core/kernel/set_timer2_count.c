#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00125100 */
extern void write_timer_register_synced(u32, s32);
/* Writes value to timer 2's count register (0x10001000, addressed as 0xB0001000). */
void set_timer2_count(s32 value) {
    write_timer_register_synced(0xB0001000, value);
}
/* localdecomp:end func_00125100 */

/* localdecomp:start func_00125110 */
/* Writes value to timer 2's mode register (0x10001010, addressed as 0xB0001010). */
void set_timer2_mode(s32 value) {
    write_timer_register_synced(0xB0001010, value);
}
/* localdecomp:end func_00125110 */

/* localdecomp:start func_00125120 */
/* Writes value to timer 2's compare register (0x10001020, addressed as 0xB0001020). */
void set_timer2_compare(s32 value) {
    write_timer_register_synced(0xB0001020, value);
}
/* localdecomp:end func_00125120 */
