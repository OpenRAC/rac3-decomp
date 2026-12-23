#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_timer_system.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int init_timer_system(int);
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

/* localdecomp:start func_00125130 */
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

/* Initializes the timer system: builds the free list of 128 counters and the alarm list, hooks
   the timer 2 interrupt and starts timer 2 with mode as its clock setting. Returns 0, 0x80008001
   if already initialized, or 0x80009021 if the interrupt handler cannot be added. */
int init_timer_system(int mode)
{
    int i;
    int handler_id;
    int interrupts_were_enabled;
    u32 timer_mode;

    if (timer_system_state.id >= 0) {
        return 0x80008001;
    }
    timer_system_state.f0 = 0;
    timer_system_state.f10 = 0;
    func_0011A264(timer_counter_pool, 0, 0x2000);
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
    timer_system_state.id = handler_id;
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
