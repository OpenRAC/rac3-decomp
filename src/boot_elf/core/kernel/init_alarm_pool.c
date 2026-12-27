#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_alarm_pool.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern s32 init_alarm_pool(void);
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
int DIntr(void);
int EIntr(void);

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
