#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_alarm_pool.h"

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
int DIntr(void);
int EIntr(void);
extern s32 i_set_counter_handler();

/* localdecomp:start func_00125BE8 */
/* TimerUSec2BusClock, also present in rac5-sm-decomp. The EE bus clock is 147456000 Hz. */
u64 timer_usec_to_bus_clock(u32 seconds, u32 microseconds) {
    return (u64)seconds * 147456000u + (u64)microseconds * 147456000u / 1000000u;
}
/* localdecomp:end func_00125BE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125C58);

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00125C60);

/* localdecomp:start func_00125C68 */
typedef struct Alarm_125C68 {
    struct Alarm_125C68 *next;
    s32 id;
    void *handler;
    void *arg;
} Alarm_125C68;

/* Builds the free list of 64 alarm records. Returns 0. */
s32 init_alarm_pool(void) {
    extern Alarm_125C68 alarm_entry_pool[];
    extern Alarm_125C68 *alarm_entry_free_list;
    s32 i;
    alarm_entry_free_list = alarm_entry_pool;
    for (i = 63; i >= 0; i--) {
        alarm_entry_pool[i].next = &alarm_entry_pool[i + 1];
    }
    alarm_entry_pool[63].next = 0;
    return 0;
}
/* localdecomp:end func_00125C68 */

/* localdecomp:start func_00125CB8 */
typedef struct AlarmCallbackEntry {
    struct AlarmCallbackEntry *next;
    volatile int id;
    s32 (*handler)(s32, s32, s32, void *);
    void *arg;
} AlarmCallbackEntry;
extern AlarmCallbackEntry *alarm_entry_free_list;

/* Counter callback behind every alarm: calls the alarm's handler with the alarm id and its
   argument. If the handler returns 0, frees the alarm record and returns -1; otherwise passes
   the returned value back. */
s32 alarm_counter_callback(s32 counter_id, s32 b, s32 c, AlarmCallbackEntry *alarm)
{
    s32 result;

    result = alarm->handler(((s32)alarm << 4) | (counter_id & 0xFE) | 1, b, c, alarm->arg);
    if (result == 0) {
        alarm->next = alarm_entry_free_list;
        alarm_entry_free_list = alarm;
        alarm->id = 0;
        return -1;
    }
    return result;
}
/* localdecomp:end func_00125CB8 */
