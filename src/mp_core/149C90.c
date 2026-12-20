#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00149C90(void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00149C90 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 49 diffs: (with @ee296 @newas -O2 -G0, the profile of the code; the
 * file's row is the SN default). Retail keeps the record pointer in $a1 through each iteration;
 * here gcse copies it into $a0 at the null test and the stores reload it, and the out-of-range
 * branch becomes a beql. The function returns the ring call's result, so this C also needs the
 * callers' externs (149F88.c, 149840.c, 161108.c) changed from void to s32.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (49 diffs) */
typedef struct {
    u32 type;
} RingRecord_149C90;

typedef struct {
    u32 type;
    u8 pad04[0x14];
    void *record;
    void *wrap;
    s32 length;
    s32 wrapLength;
} PendingRecord_149C90;

typedef struct {
    u32 type;
    u8 pad04[0x10];
    void *record;
    void *wrap;
    s32 length;
    s32 wrapLength;
} StateRecord_149C90;

extern void *D_001A1B28;
extern void *D_001A1B2C;
extern void func_001481C8(void *);
extern s32 func_001483A0(void *, void *, void *, void *, void *);
extern s32 func_00148460(void *, void *, s32);
extern s32 func_0014A1E8();
extern s32 func_0014A230();
extern s32 func_0014A280();
extern s32 func_0014A338();

s32 func_00149C90(void *arg) {
    RingRecord_149C90 *data;
    s32 length;
    void *wrap;
    s32 wrapLength;
    s32 result;

    data = 0;
    wrap = 0;
    length = 0;
    wrapLength = 0;
    func_001481C8(D_001A1B2C);
    for (;;) {
        result = func_001483A0(D_001A1B28, &data, &length, &wrap, &wrapLength);
        if (data == 0 || length <= 0) {
            return result;
        }
        switch (data->type) {
        case 0:
            break;
        case 1:
            func_0014A1E8(data);
            break;
        case 3:
            func_0014A230(data);
            break;
        case 6:
        case 7:
        case 8:
            ((PendingRecord_149C90 *)data)->record = data;
            ((PendingRecord_149C90 *)data)->wrap = wrap;
            ((PendingRecord_149C90 *)data)->length = length;
            ((PendingRecord_149C90 *)data)->wrapLength = wrapLength;
            func_0014A280(data);
            continue;
        case 13:
            ((StateRecord_149C90 *)data)->record = data;
            ((StateRecord_149C90 *)data)->wrap = wrap;
            ((StateRecord_149C90 *)data)->length = length;
            ((StateRecord_149C90 *)data)->wrapLength = wrapLength;
            func_0014A338(data);
            continue;
        }
        func_00148460(D_001A1B28, data, (s32)wrap);
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00149C90\n"
    ".ent func_00149C90\n"
    "func_00149C90:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	lui $2, %hi(D_1A1B2C)\n"
    "	addiu $sp, $sp, -0x20\n"
    "	lw $4, %lo(D_1A1B2C)($2)\n"
    "	sd $16, 0x10($sp)\n"
    "	lui $16, %hi(D_1A1B28)\n"
    "	sd $31, 0x18($sp)\n"
    "	sw $0, 0x0($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	sw $0, 0x4($sp)\n"
    "	jal func_001481C8\n"
    "	sw $0, 0xC($sp)\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    ".L00149CC0:\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $sp, 0x4\n"
    "	addiu $7, $sp, 0x8\n"
    "	jal func_001483A0\n"
    "	addiu $8, $sp, 0xC\n"
    "	lw $5, 0x0($sp)\n"
    "	beqz $5, .L00149DC0\n"
    "	daddu $3, $2, $0\n"
    "	lw $2, 0x4($sp)\n"
    "	blezl $2, .L00149DC4\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x0($5)\n"
    "	sltiu $2, $3, 0xE\n"
    "	beqz $2, .L00149DAC\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001B6B50)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001B6B50)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	nop\n"
    "	jal func_0014A1E8\n"
    "	daddu $4, $5, $0\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    "	b .L00149DAC\n"
    "	lw $5, 0x0($sp)\n"
    "	nop\n"
    "	jal func_0014A230\n"
    "	daddu $4, $5, $0\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    "	b .L00149DAC\n"
    "	lw $5, 0x0($sp)\n"
    "	nop\n"
    "	sw $5, 0x18($5)\n"
    "	lw $2, 0x8($sp)\n"
    "	sw $2, 0x1C($5)\n"
    "	lw $3, 0x4($sp)\n"
    "	sw $3, 0x20($5)\n"
    "	lw $2, 0xC($sp)\n"
    "	sw $2, 0x24($5)\n"
    "	jal func_0014A280\n"
    "	lw $4, 0x0($sp)\n"
    "	b .L00149CC0\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    "	nop\n"
    "	sw $5, 0x14($5)\n"
    "	lw $2, 0x8($sp)\n"
    "	sw $2, 0x18($5)\n"
    "	lw $3, 0x4($sp)\n"
    "	sw $3, 0x1C($5)\n"
    "	lw $2, 0xC($sp)\n"
    "	sw $2, 0x20($5)\n"
    "	jal func_0014A338\n"
    "	lw $4, 0x0($sp)\n"
    "	b .L00149CC0\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    "	nop\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    ".L00149DAC:\n"
    "	jal func_00148460\n"
    "	lw $6, 0x8($sp)\n"
    "	b .L00149CC0\n"
    "	lw $4, %lo(D_1A1B28)($16)\n"
    "	nop\n"
    ".L00149DC0:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00149DC4:\n"
    "	daddu $2, $3, $0\n"
    "	ld $31, 0x18($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x20\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00149C90\n"
);
#endif
/* localdecomp:end func_00149C90 */
