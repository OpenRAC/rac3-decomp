#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern struct TimerSystemState timer_system_state;
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *after;
} InsertTimerAlarmData;


/* localdecomp:start func_001254B8 */

/* Inserts a counter into the active alarm list, which is kept in order of deadline. Returns the
   address of the timer system state. */
void *insert_timer_alarm(LinkedCounterTimes *counter)
{
    LinkedCounterTimes *after;
    LinkedCounterTimes *before;
    unsigned long deadline;
    void *state;

    before = 0;
    deadline = counter->unk_20 + counter->unk_10 - counter->unk_18;
    {
        u8 *q = (u8 *)&timer_system_state;
        after = (((InsertTimerAlarmData *)q)->after);
    }
    for (;;) {
        if (after == 0) {
            break;
        }
        if (deadline < after->unk_20 + after->unk_10 - after->unk_18) {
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
            ((InsertTimerAlarmData *)q)->after = counter;
        }
    }
    return state;
}
/* localdecomp:end func_001254B8 */
