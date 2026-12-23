#include "common.h"
#include "cpu.h"
#include "structs/mp_kernel_timer.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int timer_init(int);
extern s32 timer_enable(void);
/* --- end of declarations from other files --- */

/* timer_write_register: Write the supplied value to a timer register selected by address. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D4D0);

/* localdecomp:start timer_write_count */
extern void func_0012D4D0(u32, s32);
/* timer_write_count: Set the hardware counter used as the runtime clock to count. */
void timer_write_count(s32 count) {
    func_0012D4D0(0xB0001000, count);
}
/* localdecomp:end timer_write_count */

/* localdecomp:start timer_write_mode */
extern void func_0012D4D0(u32, s32);
/* timer_write_mode: Write mode to the runtime timer's clock and interrupt control register. */
void timer_write_mode(s32 mode) {
    func_0012D4D0(0xB0001010, mode);
}
/* localdecomp:end timer_write_mode */

/* localdecomp:start timer_write_compare */
extern void func_0012D4D0(u32, s32);
/* timer_write_compare: Set the timer compare register to count for the next alarm interrupt. */
void timer_write_compare(s32 count) {
    func_0012D4D0(0xB0001020, count);
}
/* localdecomp:end timer_write_compare */

/* localdecomp:start timer_init */
extern Timer_125130 mp_timer_state;
extern Alarm_125130 mp_timer_pool[];
extern s32 func_0011D534();
extern s32 alarm_init(void);
extern int func_00125F50(int cause, void *handler, int next, void *arg);
extern int func_00126D68(int cause);
extern void timer_write_count(int n);
extern void timer_write_mode(int n);
extern void timer_write_compare(int n);
extern int func_0012D9B8();
int func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* timer_init: Build the timer and alarm free lists, select clockMode and install interrupt
 * 11. Return zero or an error if already initialized or registration fails. */
int timer_init(int clockMode)
{
    int index;
    int handlerId;
    int restoreInterrupts;
    u32 mode;

    if (mp_timer_state.handlerId >= 0) {
        return 0x80008001;
    }
    mp_timer_state.overflows = 0;
    mp_timer_state.allocated = 0;
    func_0011D534(mp_timer_pool, 0, 0x2000);
    mp_timer_state.freeList = mp_timer_pool;
    for (index = 0x7F; index >= 0; index--) {
        mp_timer_pool[index].next = &mp_timer_pool[index + 1];
    }
    mp_timer_pool[0x7F].next = 0;
    alarm_init();
    handlerId = func_00125F50(0xB, func_0012D9B8, 0, 0);
    if (handlerId < 0) {
        return 0x80009021;
    }
    mp_timer_state.handlerId = handlerId;
    restoreInterrupts = func_0012CD60();
    mode = *(volatile u32 *)0x10001010;
    mode = (mode & ~3) | clockMode;
    /* Enable both compare and overflow interrupts. */
    mode |= 0x300;
    if (!(mode & 0x80)) {
        timer_write_count(0);
        mode |= 0xC80;
        timer_write_compare(0xFFFF);
    }
    timer_write_mode(mode);
    func_00126D68(0xB);
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return 0;
}
/* localdecomp:end timer_init */

LINKER_REMNANT("asm/mp_core/remnants", func_0012D6C8);

/* localdecomp:start timer_enable */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void timer_write_mode(int);
extern u64 func_0012DC60(void);
extern void timer_set_next_compare(u64);

/* timer_enable: Start the clock and program the next compare under interrupt exclusion.
 * Return one if already running, zero if just started. */
s32 timer_enable(void) {
    s32 restoreInterrupts = func_0012CD60();
    u32 mode = *(volatile u32 *)0x10001010;

    if (mode & 0x80) {
        if (restoreInterrupts != 0) {
            func_0012CDB0();
        }
        return 1;
    }
    timer_write_mode((int)((mode & 0xFFFFF3FF) | 0x80));
    timer_set_next_compare(func_0012DC60());
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
    return 0;
}
/* localdecomp:end timer_enable */

LINKER_REMNANT("asm/mp_core/remnants", func_0012D760);

/* localdecomp:start timer_set_next_compare */
extern void timer_write_mode(int n);
extern void timer_write_compare(int n);
extern void timer_write_mode(int);
typedef struct TimerEntry_125328 {
    struct TimerEntry_125328 *next;
    u8 pad4[0xC];
    u64 start;
    u64 elapsed;
    u64 interval;
} TimerEntry_125328;
typedef struct {
    u8 pad0[0x18];
    TimerEntry_125328 *head;
    s32 activeId;
} TimerQueue_125328;
extern TimerQueue_125328 mp_timer_state_0012D768;

/* timer_set_next_compare: Choose a compare time from the ordered timers using now as the
 * lower bound. Skip changes while a callback is active. */
void timer_set_next_compare(u64 now) {
    TimerQueue_125328 *state = &mp_timer_state_0012D768;
    TimerEntry_125328 *timer;
    u64 deadline;
    u64 candidate;
    u32 mode;
    u32 prescale;

    timer = state->head;
    if (state->activeId >= 0) {
        return;
    }
    mode = *(volatile u32 *)0x10001010;
    if (timer == 0) {
        timer_write_compare(0);
        timer_write_mode(mode & ~0x800);
        return;
    }
    deadline = timer->interval + timer->start - timer->elapsed;
    for (timer = timer->next; timer != 0; timer = timer->next) {
        candidate = timer->interval + timer->start - timer->elapsed;
        /* Group nearby deadlines within 0x7333 ticks, about 200 microseconds. */
        if (candidate < deadline + 0x7333) {
            deadline = candidate;
        } else {
            break;
        }
    }
    /* Convert the common tick scale back to the hardware counter's clock divisor. */
    prescale = mode & 3;
    if ((long)(deadline - now) < 0x7333) {
        timer_write_compare(*(volatile u32 *)0x10001000 + (int)(0x7333UL >> (prescale << 2)));
        timer_write_mode(mode & ~0x800);
        return;
    }
    timer_write_mode(mode & ~0x800);
    timer_write_compare((int)(deadline >> (prescale << 2)));
}
/* localdecomp:end timer_set_next_compare */

/* localdecomp:start timer_insert */
extern Timer_125130 mp_timer_state;
typedef struct TimerEntry_1254B8 {
    struct TimerEntry_1254B8 *next;
    struct TimerEntry_1254B8 *previous;
    u8 pad8[8];
    unsigned long start;
    unsigned long elapsed;
    unsigned long interval;
} TimerEntry_1254B8;

/* timer_insert: Insert timer after existing entries with the same deadline. Return the timer
 * state. Account for elapsed ticks when comparing deadlines. */
void *timer_insert(TimerEntry_1254B8 *timer)
{
    TimerEntry_1254B8 *current;
    TimerEntry_1254B8 *previous;
    unsigned long deadline;
    void *state;

    previous = 0;
    deadline = timer->interval + timer->start - timer->elapsed;
    {
        u8 *base = (u8 *)&mp_timer_state;
        current = *(TimerEntry_1254B8 **)(base + 0x18);
    }
    for (;;) {
        if (current == 0) {
            break;
        }
        if (deadline < current->interval + current->start - current->elapsed) {
            break;
        }
        previous = current;
        current = previous->next;
    }
    timer->previous = previous;
    timer->next = current;
    if (current != 0) {
        current->previous = timer;
    }
    state = &mp_timer_state;
    if (previous != 0) {
        previous->next = timer;
    } else {
        {
            u8 *base = (u8 *)&mp_timer_state;
            *(TimerEntry_1254B8 **)(base + 0x18) = timer;
        }
    }
    return state;
}
/* localdecomp:end timer_insert */

/* localdecomp:start timer_unlink */
typedef struct TimerEntry_125540 { struct TimerEntry_125540 *next; struct TimerEntry_125540 *previous; } TimerEntry_125540;
extern TimerEntry_125540 *mp_timer_queue_head[];
/* timer_unlink: Detach timer from the doubly linked deadline list, updating the head if
 * needed. Return its former successor. */
TimerEntry_125540 *timer_unlink(TimerEntry_125540 *timer) {
    TimerEntry_125540 *next = timer->next;
    if (timer->previous != 0) {
        timer->previous->next = next;
    } else {
        mp_timer_queue_head[0] = next;
    }
    if (next != 0) {
        next->previous = timer->previous;
    }
    timer->previous = 0;
    return next;
}
/* localdecomp:end timer_unlink */

/* timer_interrupt: Handle clock and alarm interrupts. The timer initializer installs this
 * handler on cause 11. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D9B8);

/* EE timer read and scale, boot_elf 00125820 with the counter relocated. */
/* timer_ticks_unlocked: Return the scaled timer count for callers that already exclude
 * interrupts. */
ASM_FUNC("asm/mp_core/handwritten", func_0012DC60);
/* localdecomp:start timer_ticks */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* func_0012DC60's read with interrupts disabled around it (func_0012CD60 / func_0012CDB0). */
/* timer_ticks: Return the extended timer count in 147456000 ticks per second. Disable
 * interrupts while combining the counter with the overflow count and account for a pending
 * wrap. */
long timer_ticks(void) {
    s32 restoreInterrupts;
    long ticks;

    restoreInterrupts = func_0012CD60();
    /* FAKEMATCH: asm body: the timer read, func_0012DC60's hand-written body inlined with the result in
     * a register of the compiler's choice: lwu and $8-$10 as there. The compiler never emits lwu for
     * this zero-extending read; plain C gives lw, dsll32 and dsrl32 in other registers (32 diffs). */
    __asm__ volatile(
        ".set noreorder\n"
        "lui $3, 0x1000\n"
        "lui $4, %%hi(mp_timer_state)\n"
        "ori $3, $3, 0x1000\n"
        "lwu %0, 0x0($3)\n"
        "lw $8, 0x10($3)\n"
        "ld $10, %%lo(mp_timer_state)($4)\n"
        "andi $9, $8, 0x800\n"
        "beqz $9, 1f\n"
        "addiu $9, $0, 0x2\n"
        "lwu %0, 0x0($3)\n"
        "daddiu $10, $10, 0x1\n"
        "1:\n"
        "andi $8, $8, 0x3\n"
        "dsll $10, $10, 16\n"
        "movz $9, $0, $8\n"
        "or %0, %0, $10\n"
        "dsllv $9, $9, $8\n"
        "dsllv %0, %0, $9\n"
        ".set reorder\n"
        : "=r"(ticks) : : "$3", "$4", "$8", "$9", "$10");
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return ticks;
}
/* localdecomp:end timer_ticks */

/* localdecomp:start timer_allocate_locked */
typedef struct {
    u8 pad00[0xC];
    s32 generation;
    s32 allocated;
    s32 freeList;
} TimerState_125878;
typedef struct {
    s32 next;
    u8 pad04[0x4];
    s32 tag;
    s32 flags;
    u8 pad10[0x8];
    s32 elapsedLow;
    s32 elapsedHigh;
    s32 intervalLow;
    s32 intervalHigh;
    s32 handler;
} TimerEntry_125878;
extern TimerState_125878 mp_timer_state_0012DD30;

/* timer_allocate_locked: Take a timer from the free list with interrupts already excluded.
 * Return an encoded ID or 0x80008005 when no slots remain. */
s32 timer_allocate_locked(void) {
    TimerEntry_125878 *timer;
    s32 count; s32 nextFree; s32 generation; s32 addressBits; s32 newCount;
    timer = (TimerEntry_125878 *)mp_timer_state_0012DD30.freeList;
    if (timer == 0) {
        return 0x80008005;
    }
    count = *(volatile s32 *)&mp_timer_state_0012DD30.allocated;
    addressBits = (s32)timer << 4;
    nextFree = *(volatile s32 *)&timer->next;
    newCount = count + 1;
    do {
        *(volatile s32 *)&timer->handler = 0;
        mp_timer_state_0012DD30.allocated = newCount;
        timer->flags = 0;
        mp_timer_state_0012DD30.freeList = nextFree;
        generation = mp_timer_state_0012DD30.generation;
        *(unsigned long *)&timer->elapsedLow = 0;
        mp_timer_state_0012DD30.generation = generation + 1;
        /* Use an odd ten bit generation tag so an old handle need not match a reused slot. */
        timer->tag = (((*(volatile s32 *)&mp_timer_state_0012DD30.generation) << 1) & 0x3FE) | 1;
        return addressBits | *(volatile s32 *)&timer->tag;
    } while (0);
}
/* localdecomp:end timer_allocate_locked */

/* localdecomp:start timer_allocate */
#include "cpu.h"
int func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
/* timer_allocate: Reserve a timer with interrupts disabled and return its ID or a negative
 * allocation error. */
int timer_allocate(void) {
    s32 restoreInterrupts = func_0012CD60();
    s32 timerId = timer_allocate_locked();
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return timerId;
}
/* localdecomp:end timer_allocate */

typedef struct Alarm_12DDE8 {
    struct Alarm_12DDE8 *next;
    u8 pad4[4];
    volatile u32 id;
    u32 flags;
} Alarm_12DDE8;
typedef struct {
    u64 overflows;
    s32 id;
    s32 generation;
    s32 count;
    Alarm_12DDE8 *freeList;
    u8 pad18[4];
    volatile s32 activeId;
} KernelTimerState;
extern KernelTimerState mp_timer_state_0012DDE8;
extern TimerEntry_125540 *timer_unlink(TimerEntry_125540 *);

/* localdecomp:start timer_release_locked */
/* timer_release_locked: Validate timerId, unlink any scheduled timer and recycle its slot.
 * Return zero or an error for a stale ID or an active callback. */
s32 timer_release_locked(s32 timerId) {
    Alarm_12DDE8 *timer;
    KernelTimerState *state;

    /* The low ten bits carry the tag. Each timer occupies 64 bytes. */
    timer = (Alarm_12DDE8 *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = &mp_timer_state_0012DDE8;
    if (state->activeId == timerId) {
        return 0x80000010;
    }
    if (timer->flags & 2) {
        timer_unlink(timer);
    }
    timer->id = 0;
    timer->flags = 0;
    timer->next = state->freeList;
    state->freeList = timer;
    state->count--;
    return 0;
}
/* localdecomp:end timer_release_locked */

extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 timer_release_locked(s32 value);

/* localdecomp:start timer_release */
/* timer_release: Release timerId with interrupts disabled and return the release status. */
s32 timer_release(s32 timerId) {
    s32 restoreInterrupts = func_0012CD60();
    s32 result = timer_release_locked(timerId);

    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return result;
}
/* localdecomp:end timer_release */

typedef struct Alarm_12DEE0 {
    struct Alarm_12DEE0 *next;
    u8 pad4[4];
    volatile u32 id;
    u32 flags;
    u64 start;
} Alarm_12DEE0;
typedef struct {
    u64 overflows;
    s32 id;
    s32 generation;
    s32 count;
    Alarm_12DEE0 *freeList;
    u8 pad18[4];
    volatile s32 activeId;
} Timer_12DEE0;
extern Timer_12DEE0 mp_timer_state_0012DED8;
extern u64 func_0012DC60(void);
extern void *timer_insert();
extern void timer_set_next_compare(u64);

LINKER_REMNANT("asm/mp_core/remnants", func_0012DED8);
/* localdecomp:start timer_start_locked */
/* timer_start_locked: Record the start time for timerId and enqueue it if a handler is
 * present. Return one if running, zero on start or a negative handle error. */
s32 timer_start_locked(s32 timerId) {
    Alarm_12DEE0 *timer;
    Timer_12DEE0 *state;
    u64 now;

    timer = (Alarm_12DEE0 *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = &mp_timer_state_0012DED8;
    if (state->activeId == timerId) {
        return 0x80000010;
    }
    if (timer->flags & 1) {
        return 1;
    }
    now = func_0012DC60();
    timer->start = now;
    timer->flags |= 1;
    /* Bit zero marks a running timer. Bit one marks an installed handler. */
    if (timer->flags & 2) {
        timer_insert(timer);
        timer_set_next_compare(now);
    }
    return 0;
}
/* localdecomp:end timer_start_locked */

/* localdecomp:start timer_start */
#include "cpu.h"
int func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 timer_start_locked(s32);
/* timer_start: Start timerId with interrupts disabled. Return the start status and restore
 * the previous interrupt state. */
int timer_start(int timerId) {
    s32 restoreInterrupts = func_0012CD60();
    s32 result = timer_start_locked(timerId);
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return result;
}
/* localdecomp:end timer_start */

LINKER_REMNANT("asm/mp_core/remnants", func_0012DFE0);

/* localdecomp:start timer_set_handler_locked */
extern Timer_125130 mp_timer_state;
extern u64 func_0012DC60(void);
extern void timer_set_next_compare(u64);
typedef struct {
    u8 pad0[0x1C];
    volatile s32 activeId;
} TimerState_125940;
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
    u64 elapsed;
    u64 time;
    s32 handler;
    void *globalPointer;
    s32 argument;
} KernelTimer;
extern TimerEntry_125540 *timer_unlink(TimerEntry_125540 *);
extern void *timer_insert();

/* timer_set_handler_locked: Replace the callback and argument of timerId and recompute the
 * next deadline using interval ticks. A null callback disarms it. Return zero or a negative
 * handle error. */
s32 timer_set_handler_locked(s32 timerId, u64 interval, s32 callback, s32 argument) {
    KernelTimer *timer;
    TimerState_125940 *state;

    timer = (KernelTimer *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = (TimerState_125940 *)&mp_timer_state;
    if (state->activeId == timerId) {
        return 0x80000010;
    }
    if (timer->flags & 2) {
        timer_unlink(timer);
    }
    timer->handler = callback;
    /* The handler flag is independent of whether the timer is running. */
    if (callback == 0) {
        timer->flags &= ~2;
    } else {
        timer->time = interval;
        timer->flags |= 2;
        CpuStoreGp(&timer->globalPointer);
        timer->argument = argument;
        if (timer->flags & 1) {
            timer_insert(timer);
        }
    }
    timer_set_next_compare(func_0012DC60());
    return 0;
}
/* localdecomp:end timer_set_handler_locked */

/* localdecomp:start timer_set_handler */
int func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 timer_set_handler_locked_0012E108();

/* timer_set_handler: Set the callback, interval in ticks and argument for timerId with
 * interrupts disabled. Return the update status. */
s32 timer_set_handler(s32 timerId, s32 interval, s32 callback, s32 argument) {
    s32 restoreInterrupts;
    s32 result;

    restoreInterrupts = func_0012CD60();
    result = timer_set_handler_locked_0012E108(timerId, interval, callback, argument);
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return result;
}
/* localdecomp:end timer_set_handler */
