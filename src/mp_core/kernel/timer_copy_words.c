#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0012D388);
/* timer_set_syscall: Install the numbered handler during timer support setup. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D390);
/* timer_copy_support: Copy the specified number of bytes from source to the timer support
 * destination. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D3A0);

/* localdecomp:start timer_copy_words */
/* timer_copy_words: Copy the whole words of the timer support block from source to
 * destination. Return zero. */
s32 timer_copy_words(s32 *destination, s32 *source, u32 bytes) {
    u32 index = 0;
    bytes >>= 2;
    if (bytes != 0) {
        do {
            s32 word = source[0];
            index++;
            source++;
            destination[0] = word;
            destination++;
        } while (index < bytes);
    }
    return 0;
}
/* localdecomp:end timer_copy_words */

/* timer_resolve_entry: Return a timer support handler address for its service number. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D3E8);

/* localdecomp:start init_timer_support */
/* libkernl: patch IOP memory from the address/value table when the IOP is not yet up; 2.9-ee-991111 */
typedef struct { u32 number; u32 handler; } ServiceEntry_124FB8;

extern void func_0012D390(u32, u32);
extern void func_0012D3A0(u32, void *, s32);
extern u32 func_0012D3E8(u32);
extern void func_001264E0(s32);
extern ServiceEntry_124FB8 mp_timer_service_entries[];
extern u8 mp_timer_support_block[];
extern u8 mp_timer_support_data[];

/* init_timer_support: Skip installation if timer 3 already has compare interrupts enabled.
 * Otherwise copy both support blocks, flush caches and register their entries. */
void init_timer_support(void) {
    u32 index;

    if (*(volatile u32 *)0x10001810 & 0x100) {
        return;
    }
    func_0012D390(mp_timer_service_entries[0].number, mp_timer_service_entries[0].handler);
    func_0012D3A0(0x80076000, mp_timer_support_block, 0x740);
    func_0012D3A0(0x82000, mp_timer_support_data, 0x28);
    func_001264E0(0);
    func_001264E0(2);
    func_0012D390(mp_timer_service_entries[1].number, mp_timer_service_entries[1].handler);
    for (index = 2; index < 8; index++) {
        func_0012D390(mp_timer_service_entries[index].number, func_0012D3E8(mp_timer_service_entries[index].number));
    }
}
/* localdecomp:end init_timer_support */
TEXT_FILL(1);
