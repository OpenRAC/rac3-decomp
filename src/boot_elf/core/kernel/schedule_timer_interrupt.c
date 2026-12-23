#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/schedule_timer_interrupt.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; void *f34; } SemaParamPair;
extern s32 malloc_lock_semaphore[];
extern s32 second_library_lock_semaphore[];
extern u8 D_00150DC0[];
extern u8 D_00150DD0[];
extern s32 create_sema_syscall(void *);
extern u32 syscall_table_search_patches[4];
extern u32 syscall_table_address;
extern void syscall_table_set_syscall(u32, u32);
extern u32 find_address_syscall(u32, u32, void *);
extern u32 *kFindAddress(void);
extern s32 kcopy_words(void);
extern void get_osd_config_param_syscall(s32 *);
extern void set_osd_config_param_syscall(s32 *);
extern char *tlb_syscall3_entry;
extern int exec_args_copy_patch[];
extern void exec_args_set_syscall(int a, int b);
extern void *exec_args_kernel_copy(void *dst, void *src, int n);
extern int libc_strlen();
extern void load_exec_system_call_syscall(char *p, s32 argc, char *s);
extern void reset_tlb();
extern void reset_tlb(s32);
extern void exit_system_call_syscall(s32);
typedef struct { u32 a; u32 v; } AlarmSyscallPatch;
extern void alarm_set_syscall(u32, u32);
extern void alarm_kernel_copy(u32, void *, s32);
extern u32 alarm_get_entry_address(u32);
extern void flush_cache_syscall(s32);
extern AlarmSyscallPatch alarm_syscall_patches[];
extern u8 alarm_kernel_code[];
extern u8 alarm_low_memory_code[];
typedef struct TimerCounterSlot {
    struct TimerCounterSlot *next;
    u8 pad4[0x40 - 4];
} TimerCounterSlot;
typedef struct {
    u64 f0;
    int id;
    int fC;
    int f10;
    TimerCounterSlot *free;
} TimerSystemState;
extern TimerSystemState timer_system_state;
extern TimerCounterSlot timer_counter_pool[];
extern s32 func_0011A264();
extern s32 init_alarm_pool(void);
extern int add_intc_handler_arg_syscall(int cause, void *handler, int next, void *arg);
extern int unmask_interrupt_boot(int cause);
extern void set_timer2_count(int n);
extern void set_timer2_mode(int n);
extern void set_timer2_compare(int n);
extern int timer_interrupt_handler();
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void set_timer2_mode(int);
extern u64 get_timer_system_time(void);
extern void schedule_timer_interrupt(u64);

/* localdecomp:start func_00125328 */
typedef struct ScheduledCounter {
    struct ScheduledCounter *next;
    u8 pad4[0xC];
    u64 f10;
    u64 f18;
    u64 f20;
} ScheduledCounter;
typedef struct {
    u8 pad0[0x18];
    ScheduledCounter *head;
    s32 f1C;
} TimerScheduleState;
extern TimerScheduleState timer_system_state_00125328;

/* Programs timer 2 for the next alarm in the active list, given the current time now. Alarms due
   within 0x7333 ticks of each other share one interrupt, which is set at least 0x7333 ticks
   ahead. Does nothing while an alarm callback is running. */
void schedule_timer_interrupt(u64 now) {
    TimerScheduleState *timers = &timer_system_state_00125328;
    ScheduledCounter *alarm;
    u64 deadline;
    u64 next_deadline;
    u32 mode;
    u32 clock_select;

    alarm = timers->head;
    if (timers->f1C >= 0) {
        return;
    }
    mode = *(volatile u32 *)0x10001010;
    if (alarm == 0) {
        set_timer2_compare(0);
        set_timer2_mode(mode & ~0x800);
        return;
    }
    deadline = alarm->f20 + alarm->f10 - alarm->f18;
    for (alarm = alarm->next; alarm != 0; alarm = alarm->next) {
        next_deadline = alarm->f20 + alarm->f10 - alarm->f18;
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
