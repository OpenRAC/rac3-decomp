#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_001271D0();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00127068);
LINKER_REMNANT("asm/mp_core/remnants", func_00127100);
ASM_FUNC("asm/mp_core/handwritten", func_00127108);
extern s32 func_00126CF0(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_00126080(s32, s32);
extern s32 func_00126160(s32, ThreadStatus *);

/* localdecomp:start func_001271D0 */
/* Restarts a dormant thread (status 0x10) with a fresh register context: the 0x2A0-byte frame at
 * the top of its stack is cleared but for the four doublewords at 0x1C0-0x1F0, which keep their low
 * word, sign-extended, and the argument goes in the saved $a0 (0x40). Interrupts are off meanwhile
 * (func_0012CD60 / func_0012CDB0); then func_00126080 starts the thread. */
int func_001271D0(s32 id, s32 arg) {
    ThreadStatus status;
    s32 result;
    u8 *ctx;

    if (func_00126CF0() != 0) {
        return -1;
    }
    if (func_0012CD60() == 0) {
        return -1;
    }
    result = func_00126160(id, &status);
    if (result < 0) {
        func_0012CDB0();
        return result;
    }
    if (status.status != 0x10) {
        func_0012CDB0();
        return -1;
    }
    ctx = status.stack + status.field0C - 0x2A0;
    /* FAKEMATCH: asm body: the context reset, one block in retail: the sq $0 stores in address order,
     * then the fix-ups through $8, never scheduled into the code around them. The compiler cannot emit
     * sq $0 from C, and with qzero() for the stores it folds ctx into the first one's address
     * (sq $0, -0x2A0 before the addiu); the fix-ups as C get scheduled among the stores, with the
     * argument stored straight from $s2 (36 words in all). */
    __asm__ volatile(
        "sq $0, 0x0(%0)\n\t"
        "sq $0, 0x10(%0)\n\t"
        "sq $0, 0x20(%0)\n\t"
        "sq $0, 0x30(%0)\n\t"
        "sq $0, 0x40(%0)\n\t"
        "sq $0, 0x50(%0)\n\t"
        "sq $0, 0x60(%0)\n\t"
        "sq $0, 0x70(%0)\n\t"
        "sq $0, 0x80(%0)\n\t"
        "sq $0, 0x90(%0)\n\t"
        "sq $0, 0xA0(%0)\n\t"
        "sq $0, 0xB0(%0)\n\t"
        "sq $0, 0xC0(%0)\n\t"
        "sq $0, 0xD0(%0)\n\t"
        "sq $0, 0xE0(%0)\n\t"
        "sq $0, 0xF0(%0)\n\t"
        "sq $0, 0x100(%0)\n\t"
        "sq $0, 0x110(%0)\n\t"
        "sq $0, 0x120(%0)\n\t"
        "sq $0, 0x130(%0)\n\t"
        "sq $0, 0x140(%0)\n\t"
        "sq $0, 0x150(%0)\n\t"
        "sq $0, 0x160(%0)\n\t"
        "sq $0, 0x170(%0)\n\t"
        "sq $0, 0x180(%0)\n\t"
        "sq $0, 0x190(%0)\n\t"
        "sq $0, 0x1A0(%0)\n\t"
        "sq $0, 0x1B0(%0)\n\t"
        "sq $0, 0x200(%0)\n\t"
        "sq $0, 0x210(%0)\n\t"
        "sq $0, 0x220(%0)\n\t"
        "sq $0, 0x230(%0)\n\t"
        "sq $0, 0x240(%0)\n\t"
        "sq $0, 0x250(%0)\n\t"
        "sq $0, 0x260(%0)\n\t"
        "sq $0, 0x270(%0)\n\t"
        "sll $8, %1, 0\n\t"
        "sd $8, 0x40(%0)\n\t"
        "lw $8, 0x1C0(%0)\n\t"
        "sd $8, 0x1C0(%0)\n\t"
        "sd $0, 0x1C8(%0)\n\t"
        "lw $8, 0x1D0(%0)\n\t"
        "sd $8, 0x1D0(%0)\n\t"
        "sd $0, 0x1D8(%0)\n\t"
        "lw $8, 0x1E0(%0)\n\t"
        "sd $8, 0x1E0(%0)\n\t"
        "sd $0, 0x1E8(%0)\n\t"
        "lw $8, 0x1F0(%0)\n\t"
        "sd $8, 0x1F0(%0)\n\t"
        "sd $0, 0x1F8(%0)"
        : : "r"(ctx), "r"(arg) : "$8", "memory");
    func_0012CDB0();
    return func_00126080(id, arg);
}
/* localdecomp:end func_001271D0 */
