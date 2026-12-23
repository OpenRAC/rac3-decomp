#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_callback_tables.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void run_callbacks(s32, s32);
extern void init_callback_tables(void);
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
extern s32 i_set_counter_handler_00125B68();
typedef struct AlarmEntry {
    struct AlarmEntry *next;
    volatile int id;
    void *handler;
    void *arg;
} AlarmEntry;
extern AlarmEntry *alarm_entry_free_list;
extern int alloc_counter(void);
extern s32 set_counter_handler(int id, int time, void *cb, void *arg);
extern void start_counter(int id);
extern void alarm_counter_callback();
int DIntr(void);
int EIntr(void);
typedef struct Node_125E48 {
    struct Node_125E48 *next;
    volatile s32 id;
    s32 x8;
    s32 xC;
} Node_125E48;
extern Node_125E48 *alarm_entry_free_list_00125E48;
extern s32 i_alloc_counter(void);
extern void i_set_counter_handler(s32, s32, void *, Node_125E48 *);
extern void i_start_counter(s32);
extern void alarm_counter_callback(void);

/* localdecomp:start func_00125F38 */
extern s32 extra_callback_table;
extern s32 extra_callback_count;
extern u8 builtin_callback_table[];
/* Clears the registered callback tables: forgets the extra table and its size and zeroes the
   built-in 32 entries. */
void init_callback_tables(void) {
    extra_callback_table = 0;
    extra_callback_count = 0;
    func_0011A264(builtin_callback_table, 0, 0x200);
}
/* localdecomp:end func_00125F38 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125F60);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125F68);

/* localdecomp:start func_00125F70 */
#include "cpu.h"

typedef struct {
    void (*fn)(s32, void *);
    void *arg;
    void *gp;
    u32 unused;
} RegisteredCallback;

/* Calls every registered callback with event and its own argument, under the callback's $gp. A
   nonzero first argument selects the built-in 32-entry table, zero the extra table in
   `extra_callback_table`. */
void run_callbacks(s32 use_builtin, s32 event) {
    RegisteredCallback *table;
    s32 count;
    void *saved_gp;

    if (use_builtin != 0) {
        table = (RegisteredCallback *)builtin_callback_table;
        count = 32;
    } else {
        table = (RegisteredCallback *)extra_callback_table;
        count = extra_callback_count;
    }
    saved_gp = CpuGetGp();
    if (count > 0) {
        RegisteredCallback *slot = table;
        s32 remaining = count;
        do {
            if (slot->fn != 0) {
                CpuSwapGp(slot->gp);
                slot->fn(event, slot->arg);
            }
            slot++;
        } while (--remaining != 0);
    }
    CpuSwapGp(saved_gp);
}
/* localdecomp:end func_00125F70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00126018);
