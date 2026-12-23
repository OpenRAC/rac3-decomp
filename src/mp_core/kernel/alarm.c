#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start alarm_schedule */
typedef struct AlarmEntry {
    struct AlarmEntry *next;
    volatile int id;
    void *handler;
    void *userData;
} AlarmEntry;
extern AlarmEntry *mp_alarm_free_list;
extern int timer_allocate(void);
extern s32 timer_set_handler(int id, int time, void *cb, void *arg);
extern int timer_start(int id);
extern s32 alarm_dispatch();
int func_0012CD60(void);
int func_0012CDB0(void);

/* alarm_schedule: Schedule callback with argument after delay ticks. Protect both the alarm
 * pool and the timer operations. Return an encoded alarm handle or a negative error. */
int alarm_schedule(int delay, void *callback, void *argument)
{
    AlarmEntry *alarm;
    AlarmEntry *available;
    int restoreInterrupts;
    int timerId;

    if (callback == 0) {
        return 0x80000016;
    }
    restoreInterrupts = func_0012CD60();
    available = mp_alarm_free_list;
    if (available) {
        mp_alarm_free_list = available->next;
    }
    alarm = available;
    if (alarm == 0) {
        if (restoreInterrupts) {
            func_0012CDB0();
        }
        return 0x80008005;
    }
    timerId = timer_allocate();
    if (timerId < 0) {
        alarm->next = mp_alarm_free_list;
        mp_alarm_free_list = alarm;
        alarm->id = 0;
        if (restoreInterrupts) {
            func_0012CDB0();
        }
        return timerId;
    }
    alarm->handler = callback;
    alarm->userData = argument;
    alarm->id = timerId;
    timer_set_handler(timerId, delay, alarm_dispatch, alarm);
    timer_start(timerId);
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return ((u32)alarm << 4) | (timerId & 0xFE) | 1;
}
/* localdecomp:end alarm_schedule */

/* localdecomp:start alarm_schedule_interrupt */
typedef struct AlarmInterruptEntry {
    struct AlarmInterruptEntry *next;
    volatile s32 id;
    s32 handler;
    s32 argument;
} AlarmInterruptEntry;

extern AlarmInterruptEntry *mp_alarm_free_list_0012E3E8;
extern s32 timer_allocate_locked(void);
extern void timer_set_handler_locked(s32, s32, void *, AlarmInterruptEntry *);
extern s32 timer_start_locked(s32);
extern s32 alarm_dispatch(void);

/* alloc_125E48: Take the first free alarm. Return null if the pool is empty. */
static inline AlarmInterruptEntry *alloc_125E48(void) {
    AlarmInterruptEntry *alarm = mp_alarm_free_list_0012E3E8;
    if (alarm != 0) {
        mp_alarm_free_list_0012E3E8 = alarm->next;
    }
    return alarm;
}

/* free_125E48: Return the alarm to the front of the free list. */
static inline void free_125E48(AlarmInterruptEntry *alarm) {
    alarm->next = mp_alarm_free_list_0012E3E8;
    mp_alarm_free_list_0012E3E8 = alarm;
}

/* alarm_schedule_interrupt: Schedule callback with argument after delay ticks from interrupt
 * context. Return an alarm handle or a negative error. RPC retries and the voice timer use
 * this path. */
s32 alarm_schedule_interrupt(s32 delay, s32 callback, s32 argument) {
    AlarmInterruptEntry *alarm;
    s32 timerId;

    if (callback == 0) {
        return 0x80000016;
    }
    alarm = alloc_125E48();
    if (alarm == 0) {
        return 0x80008005;
    }
    timerId = timer_allocate_locked();
    if (timerId < 0) {
        free_125E48(alarm);
        alarm->id = 0;
        return timerId;
    }
    alarm->handler = callback;
    alarm->argument = argument;
    alarm->id = timerId;
    timer_set_handler_locked(timerId, delay, alarm_dispatch, alarm);
    timer_start_locked(timerId);
    /* Keep the low byte of the timer tag and encode the aligned alarm pointer above it. */
    return ((s32)alarm << 4) | (timerId & 0xFE) | 1;
}
/* localdecomp:end alarm_schedule_interrupt */

typedef struct AlarmCancelEntry {
    struct AlarmCancelEntry *next;
    volatile s32 id;
    void *handler;
    void *argument;
} AlarmCancelEntry;
extern AlarmCancelEntry *mp_alarm_free_list_0012E4D8;
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
extern s32 timer_release();

/* localdecomp:start alarm_cancel */
/* alarm_cancel: Check the tag in handle, release the timer and recycle the alarm. Return zero
 * or 0x80008002 for a bad handle. */
s32 alarm_cancel(s32 handle) {
    AlarmCancelEntry *alarm;
    s32 restoreInterrupts;

    alarm = (AlarmCancelEntry *)(((u32)handle >> 8) << 4);
    restoreInterrupts = func_0012CD60();
    if (handle < 0 || ((handle ^ alarm->id) & 0xFF) != 0) {
        if (restoreInterrupts)
            func_0012CDB0();
        return 0x80008002;
    }
    timer_release(alarm->id);
    alarm->next = mp_alarm_free_list_0012E4D8;
    mp_alarm_free_list_0012E4D8 = alarm;
    alarm->id = 0;
    if (restoreInterrupts)
        func_0012CDB0();
    return 0;
}
/* localdecomp:end alarm_cancel */
