#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/schedule_timer_interrupt.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern void set_timer2_mode(int n);
extern void set_timer2_compare(int n);
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void set_timer2_mode(int);
extern void schedule_timer_interrupt(u64);

/* localdecomp:start func_00125328 */
typedef struct ScheduledCounter {
    struct ScheduledCounter *next;
    u8 pad4[0xC];
    u64 unk_10;
    u64 unk_18;
    u64 unk_20;
} ScheduledCounter;
extern struct TimerSystemState timer_system_state;

/* Programs timer 2 for the next alarm in the active list, given the current time now. Alarms due
   within 0x7333 ticks of each other share one interrupt, which is set at least 0x7333 ticks
   ahead. Does nothing while an alarm callback is running. */
void schedule_timer_interrupt(u64 now) {
    struct TimerSystemState *timers = &timer_system_state;
    ScheduledCounter *alarm;
    u64 deadline;
    u64 next_deadline;
    u32 mode;
    u32 clock_select;

    alarm = timers->alarm;
    if (timers->unk_1C >= 0) {
        return;
    }
    mode = *(volatile u32 *)0x10001010;
    if (alarm == 0) {
        set_timer2_compare(0);
        set_timer2_mode(mode & ~0x800);
        return;
    }
    deadline = alarm->unk_20 + alarm->unk_10 - alarm->unk_18;
    for (alarm = alarm->next; alarm != 0; alarm = alarm->next) {
        next_deadline = alarm->unk_20 + alarm->unk_10 - alarm->unk_18;
        if (next_deadline < deadline + 0x7333) {
            deadline = next_deadline;
        } else {
            break;
        }
    }
    clock_select = mode & 3;
    if ((long)(deadline - now) < 0x7333) {
        set_timer2_compare(*(volatile u32 *)0x10001000 + (int)(0x7333UL >> (clock_select << 2)));
        set_timer2_mode(mode & ~0x800);
        return;
    }
    set_timer2_mode(mode & ~0x800);
    set_timer2_compare((int)(deadline >> (clock_select << 2)));
}
/* localdecomp:end func_00125328 */
