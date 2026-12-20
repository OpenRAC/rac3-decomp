#include "structs/mp_input.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#if 0 /* declarations and the inline helper of func_00190338's C version below */
extern InputState D_001EB760;
extern char D_001C2688[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern void func_001901A8(Keyboard *keyboard, InputReport *report);
extern s32 func_0018FF80(Keyboard *keyboard, InputReport *report);
extern s32 func_00190098(Keyboard *keyboard, InputReport *report);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00120048(char *, const char *, ...);
extern char *func_001202F4(char *, char *);

static __inline__ void dumpHeld(Keyboard *keyboard)
{
    s32 row;
    s32 bit;
    char line[200];
    char text[100];

    line[0] = 0;
    for (row = 0; row < 32; row++) {
        for (bit = 0; bit < 8; bit++) {
            if ((keyboard->held[row] >> bit) & 1) {
                func_00120048(text, D_001C2688, row * 8 + bit);
                func_001202F4(line, text);
            }
        }
    }
}
#endif
/* localdecomp:start func_00190338 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 1 diff (with the neighbours' @ee296 line, now this file's row): the empty
 * loop over report->count ends in bnel (i++ annulled) where retail has bnez at 001904A4; an asm
 * clobber of $v1 after the loop fixes it but reschedules the calls. Retail's instructions, with
 * symbol names. */
#if 0 /* C version (1 diff) */

s32 func_00190338(InputReport *report)
{
    s32 i;
    s32 n;
    Keyboard *keyboard;

    for (i = 0; i < D_001EB760.keyboardCount; i++) {
        if (D_001EB760.keyboards[i].device.id == report->id) {
            break;
        }
    }
    if (i >= D_001EB760.keyboardCount) {
        return 0x80000000;
    }
    keyboard = &D_001EB760.keyboards[i];
    if (report->error != 0) {
        keyboard->error = report->error;
        return report->error;
    }
    if (report->data[2] == 1) {
        report->count = 0;
        keyboard->error = 0x8000000C;
        return 0x8000000C;
    }
    func_001262A0(D_001EB760.lock);
    func_001901A8(keyboard, report);
    keyboard->leds = report->leds;
    keyboard->modifiers = report->modifiers;
    n = 0;
    for (i = 0; i < 6; i++) {
        if (report->data[i + 2] != 0) {
            report->data[n++] = report->data[i + 2];
        }
    }
    report->count = n;
    for (i = 0; i < report->count; i++) {
    }
    keyboard->error = func_0018FF80(keyboard, report);
    keyboard->error = func_00190098(keyboard, report);
    func_0011D380(keyboard->keys, report->data, report->count);
    keyboard->keyCount = report->count;
    func_00126280(D_001EB760.lock);
    dumpHeld(keyboard);
    return keyboard->error;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00190338\n"
    ".ent func_00190338\n"
    "func_00190338:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x180\n"
    "	daddu $3, $0, $0\n"
    "	sd $16, 0x140($sp)\n"
    "	sd $18, 0x150($sp)\n"
    "	lui $18, %hi(D_1EB760)\n"
    "	sd $17, 0x148($sp)\n"
    "	addiu $6, $18, %lo(D_1EB760)\n"
    "	sd $19, 0x158($sp)\n"
    "	sd $20, 0x160($sp)\n"
    "	sd $21, 0x168($sp)\n"
    "	sd $31, 0x170($sp)\n"
    "	lw $5, 0x40($6)\n"
    "	blez $5, .L001903C8\n"
    "	daddu $16, $4, $0\n"
    "	lh $2, 0x8C($6)\n"
    "	lh $4, 0x6($16)\n"
    "	beql $2, $4, .L001903B8\n"
    "	addiu $4, $18, %lo(D_1EB760)\n"
    "	daddu $7, $5, $0\n"
    "	daddu $5, $4, $0\n"
    "	addiu $4, $6, 0x8C\n"
    "	addiu $3, $3, 0x1\n"
    ".L00190390:\n"
    "	slt $2, $3, $7\n"
    "	beqz $2, .L001903C8\n"
    "	addiu $4, $4, 0x110\n"
    "	lh $2, 0x0($4)\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x5445FFF8\n" /* bnel $2, $5, .L00190390 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    "	addiu $4, $18, %lo(D_1EB760)\n"
    ".L001903B8:\n"
    "	lw $2, 0x40($4)\n"
    "	slt $2, $3, $2\n"
    "	bnel $2, $0, .L001903D0\n"
    "	sll $2, $3, 4\n"
    ".L001903C8:\n"
    "	b .L0019055C\n"
    "	lui $2, (0x80000000 >> 16)\n"
    ".L001903D0:\n"
    "	lw $5, 0xC($16)\n"
    "	addu $2, $2, $3\n"
    "	addiu $3, $4, 0x88\n"
    "	sll $2, $2, 4\n"
    "	beqz $5, .L001903F8\n"
    "	addu $19, $2, $3\n"
    "	sw $5, 0x10($19)\n"
    "	b .L0019055C\n"
    "	lw $2, 0xC($16)\n"
    "	nop\n"
    ".L001903F8:\n"
    "	lbu $3, 0x16($16)\n"
    "	addiu $2, $0, 0x1\n"
    "	bne $3, $2, .L00190420\n"
    "	nop\n"
    "	lui $3, (0x8000000C >> 16)\n"
    "	sw $0, 0x10($16)\n"
    "	ori $3, $3, (0x8000000C & 0xFFFF)\n"
    "	sw $3, 0x10($19)\n"
    "	b .L0019055C\n"
    "	daddu $2, $3, $0\n"
    ".L00190420:\n"
    "	jal func_001262A0\n"
    "	lw $4, 0x2C($4)\n"
    "	daddu $4, $19, $0\n"
    "	jal func_001901A8\n"
    "	daddu $5, $16, $0\n"
    "	lbu $2, 0xA($16)\n"
    "	daddu $6, $0, $0\n"
    "	addiu $5, $16, 0x16\n"
    "	sb $2, 0x20($19)\n"
    "	addiu $4, $16, 0x14\n"
    "	addiu $3, $0, 0x5\n"
    "	lbu $2, 0xB($16)\n"
    "	sb $2, 0x21($19)\n"
    "	lbu $2, 0x0($5)\n"
    ".L00190458:\n"
    "	beqz $2, .L0019046C\n"
    "	addiu $5, $5, 0x1\n"
    "	sb $2, 0x0($4)\n"
    "	addiu $4, $4, 0x1\n"
    "	addiu $6, $6, 0x1\n"
    ".L0019046C:\n"
    "	addiu $3, $3, -0x1\n"
    "	nop\n"
    "	.word 0x0463FFF8\n" /* bgezl $3, .L00190458 -- raw so ee-as can't pad the short loop */
    "	lbu $2, 0x0($5)\n"
    "	sw $6, 0x10($16)\n"
    "	beqz $6, .L001904AC\n"
    "	daddu $3, $0, $0\n"
    "	daddu $4, $6, $0\n"
    "	addiu $3, $3, 0x1\n"
    ".L00190490:\n"
    "	sltu $2, $3, $4\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x1440FFFA\n" /* bnez $2, .L00190490 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    ".L001904AC:\n"
    "	daddu $4, $19, $0\n"
    "	jal func_0018FF80\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $19, $0\n"
    "	sw $2, 0x10($19)\n"
    "	daddu $5, $16, $0\n"
    "	daddu $20, $0, $0\n"
    "	jal func_00190098\n"
    "	lui $21, %hi(D_001C2688)\n"
    "	addiu $4, $19, 0x104\n"
    "	sw $2, 0x10($19)\n"
    "	addiu $5, $16, 0x14\n"
    "	addiu $17, $19, 0xE0\n"
    "	jal func_0011D380\n"
    "	lw $6, 0x10($16)\n"
    "	lw $3, 0x10($16)\n"
    "	addiu $2, $18, %lo(D_1EB760)\n"
    "	sw $3, 0x100($19)\n"
    "	jal func_00126280\n"
    "	lw $4, 0x2C($2)\n"
    "	sb $0, 0x0($sp)\n"
    ".L00190500:\n"
    "	daddu $16, $0, $0\n"
    "	sll $18, $20, 3\n"
    "	lbu $2, 0x0($17)\n"
    "	nop\n"
    ".L00190510:\n"
    "	srav $2, $2, $16\n"
    "	andi $2, $2, 0x1\n"
    "	beqz $2, .L00190538\n"
    "	addiu $4, $sp, 0xD0\n"
    "	addiu $5, $21, %lo(D_001C2688)\n"
    "	jal func_00120048\n"
    "	addu $6, $18, $16\n"
    "	daddu $4, $sp, $0\n"
    "	jal func_001202F4\n"
    "	addiu $5, $sp, 0xD0\n"
    ".L00190538:\n"
    "	addiu $16, $16, 0x1\n"
    "	slti $2, $16, 0x8\n"
    "	.word 0x5440FFF3\n" /* bnel $2, $0, .L00190510 -- raw so ee-as can't pad the short loop */
    "	lbu $2, 0x0($17)\n"
    "	addiu $20, $20, 0x1\n"
    "	slti $2, $20, 0x20\n"
    "	bnez $2, .L00190500\n"
    "	addiu $17, $17, 0x1\n"
    "	lw $2, 0x10($19)\n"
    ".L0019055C:\n"
    "	ld $16, 0x140($sp)\n"
    "	ld $17, 0x148($sp)\n"
    "	ld $18, 0x150($sp)\n"
    "	ld $19, 0x158($sp)\n"
    "	ld $20, 0x160($sp)\n"
    "	ld $21, 0x168($sp)\n"
    "	ld $31, 0x170($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x180\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00190338\n"
);
#endif
/* localdecomp:end func_00190338 */
