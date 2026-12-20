#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00149DD8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 98 diffs: (94 with @ee296 @newas -O2 -G0, its neighbours' line).
 * Retail keeps exchange in $s4 and computes exchange + 4 and exchange + 0x14 into one register
 * before each record read, copying it to another after the call (one register more than this C,
 * which computes both pointers at entry).
 * Retail's instructions, with symbol names. */
#if 0 /* C version (98 diffs) */
typedef struct {
    u8 bytes[16];
} Key_149DD8;

typedef struct {
    s32 field00;
    Key_149DD8 send;
    Key_149DD8 recv;
} Exchange_149DD8;

typedef struct {
    u32 length;
    void *control;
} RingConfig_149DD8;

extern u8 D_001CCCC0[];
extern u8 D_001CCD00[];
extern void *D_001A1B28;
extern void *D_001A1B2C;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00147E50(RingConfig_149DD8 *, void **);
extern s32 func_00147FA0(void *, Key_149DD8 *);
extern s32 func_00147FC8(void *, Key_149DD8 *);
extern s32 func_00148508(void *, s32, void *, s32, s32);

s32 func_00149DD8(void *handle, Exchange_149DD8 *exchange) {
    Key_149DD8 key;
    RingConfig_149DD8 config;
    Key_149DD8 *send;
    Key_149DD8 *recv;

    send = &exchange->send;
    recv = &exchange->recv;
    func_0011D534(D_001CCCC0, 0, 0x20);
    func_0011D534(D_001CCD00, 0, 0x20);
    config.length = 0x2000;
    config.control = D_001CCCC0;
    if (func_00147E50(&config, &D_001A1B28) != 0)
        return -0x21F;
    config.length = 0x2000;
    config.control = D_001CCD00;
    if (func_00147E50(&config, &D_001A1B2C) != 0)
        return -0x21F;
    if (func_00147FA0(D_001A1B28, &key) != 0)
        return -0x21C;
    *send = key;
    if (func_00147FA0(D_001A1B2C, &key) != 0)
        return -0x21C;
    *recv = key;
    if (func_00148508(handle, 0x37, exchange, 0x24, 0x24) < 0)
        return -0x21E;
    if (func_00147FC8(D_001A1B28, send) != 0)
        return -0x21C;
    if (func_00147FC8(D_001A1B2C, recv) != 0)
        return -0x21C;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00149DD8\n"
    ".ent func_00149DD8\n"
    "func_00149DD8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	addiu $6, $0, 0x20\n"
    "	sd $16, 0x20($sp)\n"
    "	lui $16, %hi(D_1CCCC0)\n"
    "	addiu $16, $16, %lo(D_1CCCC0)\n"
    "	sd $17, 0x28($sp)\n"
    "	sd $fp, 0x60($sp)\n"
    "	daddu $fp, $4, $0\n"
    "	daddu $17, $5, $0\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $16, $0\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	daddu $20, $17, $0\n"
    "	sd $21, 0x48($sp)\n"
    "	sd $22, 0x50($sp)\n"
    "	sd $23, 0x58($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $31, 0x68($sp)\n"
    "	jal func_0011D534\n"
    "	addiu $23, $0, 0x2000\n"
    "	lui $3, %hi(D_1CCD00)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $22, $3, %lo(D_1CCD00)\n"
    "	addiu $6, $0, 0x20\n"
    "	jal func_0011D534\n"
    "	daddu $4, $22, $0\n"
    "	lui $3, %hi(D_1A1B28)\n"
    "	addiu $21, $3, %lo(D_1A1B28)\n"
    "	addiu $18, $sp, 0x10\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $21, $0\n"
    "	sw $16, 0x14($sp)\n"
    "	jal func_00147E50\n"
    "	sw $23, 0x10($sp)\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21F\n"
    "	lui $2, %hi(D_1A1B2C)\n"
    "	daddu $4, $18, $0\n"
    "	addiu $19, $2, %lo(D_1A1B2C)\n"
    "	sw $23, 0x10($sp)\n"
    "	daddu $5, $19, $0\n"
    "	jal func_00147E50\n"
    "	sw $22, 0x14($sp)\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21F\n"
    "	lw $4, 0x0($21)\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_00147FA0\n"
    "	addiu $17, $17, 0x4\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21C\n"
    "	daddu $18, $17, $0\n"
    "	addiu $17, $20, 0x14\n"
    "	ldl $2, 0x7($sp)\n"
    "	ldr $2, 0x0($sp)\n"
    "	ldl $3, 0xF($sp)\n"
    "	ldr $3, 0x8($sp)\n"
    "	sdl $2, 0x7($18)\n"
    "	sdr $2, 0x0($18)\n"
    "	sdl $3, 0xF($18)\n"
    "	sdr $3, 0x8($18)\n"
    "	daddu $5, $sp, $0\n"
    "	jal func_00147FA0\n"
    "	lw $4, 0x0($19)\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21C\n"
    "	daddu $16, $17, $0\n"
    "	daddu $4, $fp, $0\n"
    "	ldl $6, 0x7($sp)\n"
    "	ldr $6, 0x0($sp)\n"
    "	ldl $2, 0xF($sp)\n"
    "	ldr $2, 0x8($sp)\n"
    "	sdl $6, 0x7($16)\n"
    "	sdr $6, 0x0($16)\n"
    "	sdl $2, 0xF($16)\n"
    "	addiu $7, $0, 0x24\n"
    "	addiu $8, $0, 0x24\n"
    "	sdr $2, 0x8($16)\n"
    "	daddu $6, $20, $0\n"
    "	jal func_00148508\n"
    "	addiu $5, $0, 0x37\n"
    "	bgezl $2, .L00149F30\n"
    "	lw $4, 0x0($21)\n"
    "	b .L00149F58\n"
    "	addiu $2, $0, -0x21E\n"
    ".L00149F30:\n"
    "	jal func_00147FC8\n"
    "	daddu $5, $18, $0\n"
    "	bnez $2, .L00149F58\n"
    "	addiu $2, $0, -0x21C\n"
    "	lw $4, 0x0($19)\n"
    "	jal func_00147FC8\n"
    "	daddu $5, $16, $0\n"
    "	addiu $3, $0, -0x21C\n"
    "	movz $3, $0, $2\n"
    "	daddu $2, $3, $0\n"
    ".L00149F58:\n"
    "	ld $16, 0x20($sp)\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $21, 0x48($sp)\n"
    "	ld $22, 0x50($sp)\n"
    "	ld $23, 0x58($sp)\n"
    "	ld $fp, 0x60($sp)\n"
    "	ld $31, 0x68($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00149DD8\n"
);
#endif
/* localdecomp:end func_00149DD8 */
