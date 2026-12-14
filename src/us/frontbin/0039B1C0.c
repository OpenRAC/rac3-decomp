#include "common.h"

/* localdecomp:start func_U_0039B1C0 */
/* FAKEMATCH: asm body: whole function. The original is hand-written assembly: PAL has it as
 * ASM_FUNC func_003A0138 (frontbin, after two fill words). A 32-byte SPR-DMA leaf that holds $at as the MMIO base (0x1000D400) across four
 * stores, outside the compiler's register set, so no C form exists. NTSC-U's own copy: it follows a
 * linker remnant (addiu $sp, $sp, 0xB0) that tools/inventory.py's US_EXTRA cuts it from. */
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_U_0039B1C0\n"
    ".ent func_U_0039B1C0\n"
    "func_U_0039B1C0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	lui $at, 0x1000\n"
    "	ori $at, $at, 0xD400\n"
    "	sw $6, 0x80($at)\n"
    "	sw $5, 0x20($at)\n"
    "	sw $4, 0x10($at)\n"
    "	ori $2, $0, 0x100\n"
    "	jr $31\n"
    "	sw $2, 0x0($at)\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_U_0039B1C0\n"
);
/* localdecomp:end func_U_0039B1C0 */
