#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_timer_system.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int init_timer_system(int);
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00125130 */
extern RemoveTimerAlarmTimerSystemState timer_system_state;
extern struct TimerCounterPool timer_counter_pool[];
extern s32 mem_set();
extern s32 init_alarm_pool(void);
extern int add_intc_handler_arg_syscall(int cause, void *handler, int next, void *arg);
extern int unmask_interrupt_boot(int cause);
extern void set_timer2_count(int n);
extern void set_timer2_mode(int n);
extern void set_timer2_compare(int n);
extern int timer_interrupt_handler();
int DIntr(void);
int EIntr(void);

/* Initializes the timer system: builds the free list of 128 counters and the alarm list, hooks
   the timer 2 interrupt and starts timer 2 with mode as its clock setting. Returns 0, 0x80008001
   if already initialized, or 0x80009021 if the interrupt handler cannot be added. */
int init_timer_system(int mode)
{
    int i;
    int handler_id;
    int interrupts_were_enabled;
    u32 timer_mode;

    if (timer_system_state.handler_id >= 0) {
        return 0x80008001;
    }
    timer_system_state.unk_00 = 0;
    timer_system_state.unk_10 = 0;
    mem_set(timer_counter_pool, 0, 0x2000);
    timer_system_state.free = timer_counter_pool;
    for (i = 0x7F; i >= 0; i--) {
        timer_counter_pool[i].next = &timer_counter_pool[i + 1];
    }
    timer_counter_pool[0x7F].next = 0;
    init_alarm_pool();
    handler_id = add_intc_handler_arg_syscall(0xB, timer_interrupt_handler, 0, 0);
    if (handler_id < 0) {
        return 0x80009021;
    }
    timer_system_state.handler_id = handler_id;
    interrupts_were_enabled = DIntr();
    timer_mode = *(volatile u32 *)0x10001010;
    timer_mode = (timer_mode & ~3) | mode;
    timer_mode |= 0x300;
    if (!(timer_mode & 0x80)) {
        set_timer2_count(0);
        timer_mode |= 0xC80;
        set_timer2_compare(0xFFFF);
    }
    set_timer2_mode(timer_mode);
    unmask_interrupt_boot(0xB);
    if (interrupts_were_enabled) {
        EIntr();
    }
    return 0;
}
/* localdecomp:end func_00125130 */
