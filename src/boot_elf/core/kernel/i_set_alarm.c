#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/i_set_alarm.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
int DIntr(void);
int EIntr(void);

/* localdecomp:start func_00125D18 */
typedef struct AlarmEntry {
    struct AlarmEntry *next;
    volatile int counter_id;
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
        alarm->counter_id = 0;
        if (interrupts_were_enabled) {
            EIntr();
        }
        return counter_id;
    }
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->counter_id = counter_id;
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
    volatile s32 counter_id;
    s32 handler;
    s32 unk_0C;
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
        alarm->counter_id = 0;
        return counter_id;
    }
    alarm->handler = handler;
    alarm->unk_0C = arg;
    alarm->counter_id = counter_id;
    i_set_counter_handler(counter_id, time, alarm_counter_callback, alarm);
    i_start_counter(counter_id);
    return ((s32)alarm << 4) | (counter_id & 0xFE) | 1;
}
/* localdecomp:end func_00125E48 */
