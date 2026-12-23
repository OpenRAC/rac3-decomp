#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 alarm_init(void);
/* --- end of declarations from other files --- */

/* localdecomp:start alarm_init */
typedef struct AlarmPoolEntry {
    struct AlarmPoolEntry *next;
    s32 id;
    void *handler;
    void *argument;
} AlarmPoolEntry;

/* alarm_init: Link all 64 alarm records into the free list and return zero. */
s32 alarm_init(void) {
    extern AlarmPoolEntry mp_alarm_pool[];
    extern AlarmPoolEntry *mp_alarm_free_list;
    s32 index;
    mp_alarm_free_list = mp_alarm_pool;
    for (index = 63; index >= 0; index--) {
        mp_alarm_pool[index].next = &mp_alarm_pool[index + 1];
    }
    mp_alarm_pool[63].next = 0;
    return 0;
}
/* localdecomp:end alarm_init */

/* localdecomp:start alarm_dispatch */
typedef struct AlarmCallbackEntry {
    struct AlarmCallbackEntry *next;
    volatile int id;
    s32 (*handler)(s32, s32, s32, void *);
    void *argument;
} AlarmCallbackEntry;
extern AlarmCallbackEntry *mp_alarm_free_list;

/* alarm_dispatch: Call the alarm handler with its public ID, both timer words and the saved
 * argument. Return the requested repeat delay or recycle the alarm and return -1 when the
 * handler returns zero. */
s32 alarm_dispatch(s32 timerId, s32 timeLow, s32 timeHigh, AlarmCallbackEntry *alarm)
{
    s32 delay;

    delay = alarm->handler(((s32)alarm << 4) | (timerId & 0xFE) | 1, timeLow, timeHigh, alarm->argument);
    if (delay == 0) {
        alarm->next = mp_alarm_free_list;
        mp_alarm_free_list = alarm;
        alarm->id = 0;
        return -1;
    }
    return delay;
}
/* localdecomp:end alarm_dispatch */
