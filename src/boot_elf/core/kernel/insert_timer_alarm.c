#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/insert_timer_alarm.h"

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

/* localdecomp:start func_001254B8 */
typedef struct LinkedCounterTimes {
    struct LinkedCounterTimes *next;
    struct LinkedCounterTimes *prev;
    u8 pad8[8];
    unsigned long f10;
    unsigned long f18;
    unsigned long f20;
} LinkedCounterTimes;

/* Inserts a counter into the active alarm list, which is kept in order of deadline. Returns the
   address of the timer system state. */
void *insert_timer_alarm(LinkedCounterTimes *counter)
{
    LinkedCounterTimes *after;
    LinkedCounterTimes *before;
    unsigned long deadline;
    void *state;

    before = 0;
    deadline = counter->f20 + counter->f10 - counter->f18;
    {
        u8 *q = (u8 *)&timer_system_state;
        after = *(LinkedCounterTimes **)(q + 0x18);
    }
    for (;;) {
        if (after == 0) {
            break;
        }
        if (deadline < after->f20 + after->f10 - after->f18) {
            break;
        }
        before = after;
        after = before->next;
    }
    counter->prev = before;
    counter->next = after;
    if (after != 0) {
        after->prev = counter;
    }
    state = &timer_system_state;
    if (before != 0) {
        before->next = counter;
    } else {
        {
            u8 *q = (u8 *)&timer_system_state;
            *(LinkedCounterTimes **)(q + 0x18) = counter;
        }
    }
    return state;
}
/* localdecomp:end func_001254B8 */
