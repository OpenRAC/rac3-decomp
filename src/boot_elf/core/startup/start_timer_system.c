#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 start_timer_system(void);
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern void set_timer2_mode(int n);
int DIntr(void);
int EIntr(void);

/* localdecomp:start func_00125290 */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void set_timer2_mode(int);
extern u64 get_timer_system_time(void);
extern void schedule_timer_interrupt(u64);

/* Starts timer 2 and schedules the next alarm interrupt. Returns 1 if the timer was already
   counting, 0 if this call started it. */
s32 start_timer_system(void) {
    s32 interrupts_were_enabled = DIntr();
    u32 timer_mode = *(volatile u32 *)0x10001010;

    if (timer_mode & 0x80) {
        if (interrupts_were_enabled != 0) {
            EIntr();
        }
        return 1;
    }
    set_timer2_mode((int)((timer_mode & 0xFFFFF3FF) | 0x80));
    schedule_timer_interrupt(get_timer_system_time());
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
    return 0;
}
/* localdecomp:end func_00125290 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125320);
