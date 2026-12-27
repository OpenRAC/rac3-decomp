#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern int timer_interrupt_handler();
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern u64 get_timer_system_time(void);

/* localdecomp:start func_00125540 */
extern struct TimerActiveList *timer_active_list[];
/* Unlinks a counter from the active alarm list and returns the one that followed it. */
struct TimerActiveList *remove_timer_alarm(struct TimerActiveList *counter) {
    struct TimerActiveList *next = counter->next;
    if (counter->prev != 0) {
        ((struct TimerActiveList *)counter->prev)->next = next;
    } else {
        timer_active_list[0] = next;
    }
    if (next != 0) {
        next->prev = counter->prev;
    }
    counter->prev = 0;
    return next;
}
/* localdecomp:end func_00125540 */

ASM_FUNC("asm/boot_elf/handwritten", func_00125578);

ASM_FUNC("asm/boot_elf/handwritten", func_00125820);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125870);
