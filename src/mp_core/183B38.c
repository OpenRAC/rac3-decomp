#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00183B38 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 40 diffs:
 * retail's first word, `addiu $sp, $sp, 0x20`, frees a frame nothing allocated (no C
 * function begins that way; it looks like a stray epilogue word, so the body after it may be a
 * hand-edited or relinked copy), and every word after it is shifted. The rest is this struct copy.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (40 diffs) */
typedef struct {
    u8 bytes[0x40];
} Block_183B38;

extern Block_183B38 D_001A3318;

s32 func_00183B38(Block_183B38 *out) {
    if (out == 0) {
        return -1;
    }
    *out = D_001A3318;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00183B38\n"
    ".ent func_00183B38\n"
    "func_00183B38:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, 0x20\n"
    "	beqz $4, .L00183BD4\n"
    "	nop\n"
    "	lui $2, %hi(D_1A3318)\n"
    "	addiu $7, $2, %lo(D_1A3318)\n"
    "	ldl $3, 0x7($7)\n"
    "	ldr $3, 0x0($7)\n"
    "	ldl $5, 0xF($7)\n"
    "	ldr $5, 0x8($7)\n"
    "	ldl $6, 0x17($7)\n"
    "	ldr $6, 0x10($7)\n"
    "	sdl $3, 0x7($4)\n"
    "	sdr $3, 0x0($4)\n"
    "	sdl $5, 0xF($4)\n"
    "	sdr $5, 0x8($4)\n"
    "	sdl $6, 0x17($4)\n"
    "	sdr $6, 0x10($4)\n"
    "	ldl $3, 0x1F($7)\n"
    "	ldr $3, 0x18($7)\n"
    "	ldl $5, 0x27($7)\n"
    "	ldr $5, 0x20($7)\n"
    "	ldl $6, 0x2F($7)\n"
    "	ldr $6, 0x28($7)\n"
    "	sdl $3, 0x1F($4)\n"
    "	sdr $3, 0x18($4)\n"
    "	sdl $5, 0x27($4)\n"
    "	sdr $5, 0x20($4)\n"
    "	sdl $6, 0x2F($4)\n"
    "	sdr $6, 0x28($4)\n"
    "	ldl $3, 0x37($7)\n"
    "	ldr $3, 0x30($7)\n"
    "	ldl $5, 0x3F($7)\n"
    "	ldr $5, 0x38($7)\n"
    "	sdl $3, 0x37($4)\n"
    "	sdr $3, 0x30($4)\n"
    "	sdl $5, 0x3F($4)\n"
    "	sdr $5, 0x38($4)\n"
    "	jr $31\n"
    "	daddu $2, $0, $0\n"
    ".L00183BD4:\n"
    "	jr $31\n"
    "	addiu $2, $0, -0x1\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00183B38\n"
);
#endif
/* localdecomp:end func_00183B38 */

/* localdecomp:start func_00183BDC */
extern s32 D_001A3358;
s32 func_00183BDC(void) {
    return D_001A3358;
}
/* localdecomp:end func_00183BDC */
