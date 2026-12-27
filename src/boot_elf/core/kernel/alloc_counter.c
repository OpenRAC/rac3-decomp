#include "common.h"
#include "names/boot_elf.h"
#include "cpu.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern struct TimerSystemState timer_system_state;
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern u64 get_timer_system_time(void);
extern void schedule_timer_interrupt(u64);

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
