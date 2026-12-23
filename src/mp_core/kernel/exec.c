#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0012C850);
/* exec_copy_support: Copy a source block of the specified byte length to the execution
 * support area. */
ASM_FUNC("asm/mp_core/handwritten", func_0012C858);

/* localdecomp:start exec_copy_words */
/* exec_copy_words: Copy whole words from source to destination for the execution support
 * code. Ignore any trailing bytes and return zero. */
s32 exec_copy_words(s32 *destination, s32 *source, u32 bytes) {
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
/* localdecomp:end exec_copy_words */

/* exec_resolve_entry: Return an execution support address by index. Index three supplies the
 * argument area. */
ASM_FUNC("asm/mp_core/handwritten", func_0012C8A0);
/* exec_set_entry: Install a numbered entry with the supplied function address during
 * execution setup. */
ASM_FUNC("asm/mp_core/handwritten", func_0012C8B0);

/* localdecomp:start exec_init_support */
typedef struct {
    s32 number;
    s32 handler;
} ExecSupportEntry;

extern ExecSupportEntry mp_exec_entries[8];
extern s32 mp_exec_arguments;
extern u8 mp_exec_support_block[];
extern s32 func_0012C8A0(s32);
extern void func_0012C8B0(s32, s32);
extern void func_0012C858(u32, void *, s32);
extern void func_001264E0(s32);

/* exec_init_support: Install the execution support block, flush both caches and resolve the
 * remaining entries. Save the shared argument area for program changes. */
void exec_init_support(void) {
    u32 index;

    func_0012C8B0(mp_exec_entries[0].number, mp_exec_entries[0].handler);
    func_0012C858(0x80075000, mp_exec_support_block, 0x330);
    func_001264E0(0);
    func_001264E0(2);
    func_0012C8B0(mp_exec_entries[1].number, mp_exec_entries[1].handler);
    func_0012C8B0(mp_exec_entries[2].number, mp_exec_entries[2].handler);
    for (index = 3; index < 8; index++) {
        func_0012C8B0(mp_exec_entries[index].number, func_0012C8A0(mp_exec_entries[index].number));
    }
    mp_exec_arguments = func_0012C8A0(3);
}
/* localdecomp:end exec_init_support */
