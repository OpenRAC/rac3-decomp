#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/alloc_counter.h"
#include "cpu.h"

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
extern void kFindAddress(void);
extern void kcopy_words(void);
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
typedef struct LinkedCounterTimes {
    struct LinkedCounterTimes *next;
    struct LinkedCounterTimes *prev;
    u8 pad8[8];
    unsigned long f10;
    unsigned long f18;
    unsigned long f20;
} LinkedCounterTimes;
typedef struct N_125540 { struct N_125540 *next; struct N_125540 *prev; } N_125540;
extern N_125540 *timer_active_list[];
typedef struct {
    u8 p0[0xC];
    s32 xC;
    s32 x10;
    s32 x14;
} G_125878;
typedef struct {
    s32 next;
    u8 p4[0x4];
    s32 x8;
    s32 xC;
    u8 p10[0x8];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
} N_125878;
extern G_125878 timer_system_state_125878;

/* localdecomp:start func_001258E8 */
/* Allocates a timer counter with interrupts disabled. Returns its handle or a negative error
   code. */
int alloc_counter(void) {
    s32 interrupts_were_enabled = DIntr();
    s32 handle = i_alloc_counter();
    if (interrupts_were_enabled) {
        EIntr();
    }
    return handle;
}
/* localdecomp:end func_001258E8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125930);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125938);

/* localdecomp:start func_00125940 */
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
} StartableCounter;
typedef struct {
    u8 pad0[0x1C];
    volatile s32 active;
} TimerActiveState;

/* Starts the counter with handle id, arming its alarm if it has a handler. Returns 0, 1 if it
   was already running, 0x80008002 for a bad handle, or 0x80000010 if it is the counter whose
   callback is running. The caller must have interrupts disabled. */
s32 i_start_counter(s32 id) {
    extern void *insert_timer_alarm();
    StartableCounter *counter;
    TimerActiveState *timers;
    u64 now;

    counter = (StartableCounter *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != counter->id) {
        return 0x80008002;
    }
    timers = (TimerActiveState *)&timer_system_state;
    if (timers->active == id) {
        return 0x80000010;
    }
    if (counter->flags & 1) {
        return 1;
    }
    now = get_timer_system_time();
    counter->start = now;
    counter->flags |= 1;
    if (counter->flags & 2) {
        insert_timer_alarm(counter);
        schedule_timer_interrupt(now);
    }
    return 0;
}
/* localdecomp:end func_00125940 */

/* localdecomp:start func_001259F0 */
extern s32 i_start_counter(s32);
/* Starts a counter with interrupts disabled and returns the result of the start. */
int start_counter(int id) {
    s32 interrupts_were_enabled = DIntr();
    s32 result = i_start_counter(id);
    if (interrupts_were_enabled) {
        EIntr();
    }
    return result;
}
/* localdecomp:end func_001259F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125A40);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125A68);

/* localdecomp:start func_00125A70 */
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
    u64 elapsed;
    u64 time;
    s32 handler;
    void *gp;
    s32 arg;
} KernelTimer;
extern void remove_timer_alarm(void *);
extern void *insert_timer_alarm();

/* Sets or clears a counter's alarm: handler is called with arg once the counter reaches time,
   and a null handler removes it. Returns 0, 0x80008002 for a bad handle, or 0x80000010 for the
   counter whose callback is running. The caller must have interrupts disabled. */
s32 i_set_counter_handler(s32 id, u64 time, s32 handler, s32 arg) {
    KernelTimer *counter;
    TimerActiveState *timers;

    counter = (KernelTimer *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != counter->id) {
        return 0x80008002;
    }
    timers = (TimerActiveState *)&timer_system_state;
    if (timers->active == id) {
        return 0x80000010;
    }
    if (counter->flags & 2) {
        remove_timer_alarm(counter);
    }
    counter->handler = handler;
    if (handler == 0) {
        counter->flags &= ~2;
    } else {
        counter->time = time;
        counter->flags |= 2;
        CpuStoreGp(&counter->gp);
        counter->arg = arg;
        if (counter->flags & 1) {
            insert_timer_alarm(counter);
        }
    }
    schedule_timer_interrupt(get_timer_system_time());
    return 0;
}
/* localdecomp:end func_00125A70 */
