#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u64 func_0012DC60(void);
/* --- end of declarations from other files --- */

/* EE timer read and scale, boot_elf 00125820 with the counter relocated. */
ASM_FUNC("asm/mp_core/handwritten", func_0012DC60);
/* localdecomp:start func_0012DCB0 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* func_0012DC60's read with interrupts disabled around it (func_0012CD60 / func_0012CDB0). */
long func_0012DCB0(void) {
    s32 di;
    long count;

    di = func_0012CD60();
    /* FAKEMATCH: asm body: the timer read, func_0012DC60's hand-written body inlined with the result in
     * a register of the compiler's choice: lwu and $8-$10 as there. The compiler never emits lwu for
     * this zero-extending read; plain C gives lw, dsll32 and dsrl32 in other registers (32 diffs). */
    __asm__ volatile(
        ".set noreorder\n"
        "lui $3, 0x1000\n"
        "lui $4, %%hi(D_0019F398)\n"
        "ori $3, $3, 0x1000\n"
        "lwu %0, 0x0($3)\n"
        "lw $8, 0x10($3)\n"
        "ld $10, %%lo(D_0019F398)($4)\n"
        "andi $9, $8, 0x800\n"
        "beqz $9, 1f\n"
        "addiu $9, $0, 0x2\n"
        "lwu %0, 0x0($3)\n"
        "daddiu $10, $10, 0x1\n"
        "1:\n"
        "andi $8, $8, 0x3\n"
        "dsll $10, $10, 16\n"
        "movz $9, $0, $8\n"
        "or %0, %0, $10\n"
        "dsllv $9, $9, $8\n"
        "dsllv %0, %0, $9\n"
        ".set reorder\n"
        : "=r"(count) : : "$3", "$4", "$8", "$9", "$10");
    if (di) {
        func_0012CDB0();
    }
    return count;
}
/* localdecomp:end func_0012DCB0 */
