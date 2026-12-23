#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/i_set_alarm.h"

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
int DIntr(void);
int EIntr(void);
extern s32 i_set_counter_handler_00125B68();

/* localdecomp:start func_00125D18 */
typedef struct AlarmEntry {
    struct AlarmEntry *next;
    volatile int id;
    void *handler;
    void *arg;
} AlarmEntry;
extern AlarmEntry *alarm_entry_free_list;
extern int alloc_counter(void);
extern s32 set_counter_handler(int id, int time, void *cb, void *arg);
extern int start_counter(int id);
extern s32 alarm_counter_callback();
int DIntr(void);
int EIntr(void);

/* Sets an alarm that calls handler with arg after time, using a new counter. Returns the alarm
   id, 0x80000016 for a null handler, 0x80008005 when no alarm record is free, or the counter
   allocation error. */
int func_00125D18(int time, void *handler, void *arg)
{
    AlarmEntry *alarm;
    AlarmEntry *free_alarm;
    int interrupts_were_enabled;
    int counter_id;

    if (handler == 0) {
        return 0x80000016;
    }
    interrupts_were_enabled = DIntr();
    free_alarm = alarm_entry_free_list;
    if (free_alarm) {
        alarm_entry_free_list = free_alarm->next;
    }
    alarm = free_alarm;
    if (alarm == 0) {
        if (interrupts_were_enabled) {
            EIntr();
        }
        return 0x80008005;
    }
    counter_id = alloc_counter();
    if (counter_id < 0) {
        alarm->next = alarm_entry_free_list;
        alarm_entry_free_list = alarm;
        alarm->id = 0;
        if (interrupts_were_enabled) {
            EIntr();
        }
        return counter_id;
    }
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->id = counter_id;
    set_counter_handler(counter_id, time, alarm_counter_callback, alarm);
    start_counter(counter_id);
    if (interrupts_were_enabled) {
        EIntr();
    }
    return ((u32)alarm << 4) | (counter_id & 0xFE) | 1;
}
/* localdecomp:end func_00125D18 */

/* localdecomp:start func_00125E48 */
typedef struct Node_125E48 {
    struct Node_125E48 *next;
    volatile s32 id;
    s32 x8;
    s32 xC;
} Node_125E48;

extern Node_125E48 *alarm_entry_free_list_00125E48;
extern s32 i_alloc_counter(void);
extern void i_set_counter_handler(s32, s32, void *, Node_125E48 *);
extern s32 i_start_counter(s32);
extern s32 alarm_counter_callback(void);

/* Pops a record off the free alarm list. Returns 0 when the list is empty. */
static inline Node_125E48 *alloc_125E48(void) {
    Node_125E48 *alarm = alarm_entry_free_list_00125E48;
    if (alarm != 0) {
        alarm_entry_free_list_00125E48 = alarm->next;
    }
    return alarm;
}

/* Pushes an alarm record back onto the free list. */
static inline void free_125E48(Node_125E48 *alarm) {
    alarm->next = alarm_entry_free_list_00125E48;
    alarm_entry_free_list_00125E48 = alarm;
}

/* Sets an alarm that calls a handler with its argument after the given time, for callers that
   already have interrupts disabled. Returns the alarm id, 0x80000016 for a null handler,
   0x80008005 when no alarm record is free, or the counter allocation error. */
s32 i_set_alarm(s32 time, s32 handler, s32 arg) {
    Node_125E48 *alarm;
    s32 counter_id;

    if (handler == 0) {
        return 0x80000016;
    }
    alarm = alloc_125E48();
    if (alarm == 0) {
        return 0x80008005;
    }
    counter_id = i_alloc_counter();
    if (counter_id < 0) {
        free_125E48(alarm);
        alarm->id = 0;
        return counter_id;
    }
    alarm->x8 = handler;
    alarm->xC = arg;
    alarm->id = counter_id;
    i_set_counter_handler(counter_id, time, alarm_counter_callback, alarm);
    i_start_counter(counter_id);
    return ((s32)alarm << 4) | (counter_id & 0xFE) | 1;
}
/* localdecomp:end func_00125E48 */
