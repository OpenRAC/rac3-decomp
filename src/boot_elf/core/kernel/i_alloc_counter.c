#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/i_alloc_counter.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);

/* localdecomp:start func_00125878 */
typedef struct {
    s32 next;
    u8 unk_04[0x4];
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x8];
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
} N_125878;
extern struct TimerSystemState timer_system_state;

/* Takes a counter from the free list and returns its handle, which encodes the counter's address
   and a serial number. Returns 0x80008005 when none is free. The caller must have interrupts
   disabled. */
s32 i_alloc_counter(void) {
    N_125878 *counter;
    s32 used_count; s32 next_free; s32 serial; s32 address_bits; s32 new_used_count;
    counter = (N_125878 *)timer_system_state.unk_14;
    if (counter == 0) {
        return 0x80008005;
    }
    used_count = *(volatile s32 *)&timer_system_state.used_count;
    address_bits = (s32)counter << 4;
    next_free = *(volatile s32 *)&counter->next;
    new_used_count = used_count + 1;
    do {
        *(volatile s32 *)&counter->unk_28 = 0;
        timer_system_state.used_count = new_used_count;
        counter->unk_0C = 0;
        *(s32 *)&timer_system_state.unk_14 = next_free;
        serial = timer_system_state.serial;
        *(unsigned long *)&counter->unk_18 = 0;
        timer_system_state.serial = serial + 1;
        counter->unk_08 = (((*(volatile s32 *)&timer_system_state.serial) << 1) & 0x3FE) | 1;
        return address_bits | *(volatile s32 *)&counter->unk_08;
    } while (0);
}
/* localdecomp:end func_00125878 */
