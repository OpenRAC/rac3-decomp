#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);
/* --- end of declarations from other files --- */

/* EE floating-point accumulator conversion, identical to boot_elf 0038CF10. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C40);
/* ADDA.S and MADD.S use the EE accumulator before CVT.W.S in the return delay slot. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C60);
/* EE accumulator conversion with a second scale and CVT.W.S in the return delay slot. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C80);
/* localdecomp:start func_00184CA8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 108 diffs:
 * with the file's line retail saves s0-s5 with `sq` and reads D_002407A4 with lui/lw,
 * not through $gp; under `-mvu0-use-vf0-vf2 -O2 -G8 -mno-check-zero-division @ps2as` (a line the
 * file cannot take, func_00184F08 matches with the current one) it is at 5.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (108 diffs) */
extern f32 *D_002407A4;
extern f32 func_00184C40(f32);
extern void func_00184BE8(f32 *data, s32 count, s32 *index, f32 *value);

void func_00184CA8(f32 *out, f32 *in, f32 gain) {
    f32 buf[5];
    s32 idx;
    f32 val;
    s32 idx2;
    f32 val2;
    f32 p;
    f32 base;
    f32 a;
    f32 b;
    f32 v;
    f32 d;
    f32 cur;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;

    func_00184BE8(out, 0x40, &idx, &val);
    p = 1.0f;
    for (i = 0; i < 11; i++) {
        p *= 1.0f - in[1 + i] * in[1 + i];
    }
    base = gain - func_00184C40(p) * 0.5f;
    a = in[0] * in[0] + 1.0f;
    b = in[0] * -2.0f;
    for (i = 0, j = 0; i < 5; j += 32, i++) {
        buf[i] = base - func_00184C40(a + b * D_002407A4[j]) * 0.5f;
    }
    for (m = 1; m < 0x40; m++) {
        n = m >> 4;
        v = buf[n] + (f32)(m & 0xF) * 0.0625f * (buf[n + 1] - buf[n]);
        cur = out[m];
        d = (cur - v) * 0.5f;
        if (0.2630344033f < d) {
            d = 0.2630344033f;
        }
        d = (-1.0f < d) ? d : -1.0f;
        if (m < 0x10) {
            d *= (f32)m * 0.0625f;
        }
        out[m] = cur + d;
    }
    func_00184BE8(out, 0x40, &idx2, &val2);
    d = val - val2;
    for (m = 0; m < 0x40; m++) {
        out[m] += d;
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00184CA8\n"
    ".ent func_00184CA8\n"
    "func_00184CA8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xC0\n"
    ".word 0x7FB00090 /* sq         $16, 0x90($sp) */\n"
    "	addiu $6, $sp, 0x20\n"
    ".word 0x7FB30060 /* sq         $19, 0x60($sp) */\n"
    "	daddu $16, $5, $0\n"
    "	swc1 $f20, 0xA0($sp)\n"
    "	daddu $19, $4, $0\n"
    ".word 0x7FB10080 /* sq         $17, 0x80($sp) */\n"
    "	mov.s $f20, $f12\n"
    ".word 0x7FB40050 /* sq         $20, 0x50($sp) */\n"
    ".word 0x7FB50040 /* sq         $21, 0x40($sp) */\n"
    "	addiu $5, $0, 0x40\n"
    ".word 0x7FB20070 /* sq         $18, 0x70($sp) */\n"
    "	addiu $7, $sp, 0x24\n"
    "	sd $31, 0x30($sp)\n"
    "	addiu $17, $0, 0xA\n"
    "	swc1 $f23, 0xB8($sp)\n"
    "	swc1 $f22, 0xB0($sp)\n"
    "	jal func_00184BE8\n"
    "	swc1 $f21, 0xA8($sp)\n"
    "	lui $at, (0x3F800000 >> 16)\n"
    "	mtc1 $at, $f12\n"
    "	addiu $20, $sp, 0x28\n"
    "	addiu $21, $sp, 0x2C\n"
    "	addiu $2, $16, 0x4\n"
    "	mov.s $f1, $f12\n"
    ".L00184D10:\n"
    "	lwc1 $f0, 0x0($2)\n"
    "	addiu $17, $17, -0x1\n"
    "	addiu $2, $2, 0x4\n"
    "	mul.s $f0, $f0, $f0\n"
    "	sub.s $f0, $f1, $f0\n"
    "	.word 0x0621FFFA\n" /* bgez $17, .L00184D10 -- raw so ee-as can't pad the short loop */
    "	mul.s $f12, $f12, $f0\n"
    "	jal func_00184C40\n"
    "	daddu $18, $0, $0\n"
    "	lui $at, (0x3F000000 >> 16)\n"
    "	mtc1 $at, $f2\n"
    "	addiu $17, $0, 0x4\n"
    "	lwc1 $f1, 0x0($16)\n"
    "	mul.s $f0, $f0, $f2\n"
    "	lui $at, (0x3F800000 >> 16)\n"
    "	mtc1 $at, $f4\n"
    "	mul.s $f5, $f1, $f1\n"
    "	lui $at, (0xC0000000 >> 16)\n"
    "	mtc1 $at, $f3\n"
    "	daddu $16, $sp, $0\n"
    "	mov.s $f23, $f2\n"
    "	sub.s $f21, $f20, $f0\n"
    "	add.s $f22, $f5, $f4\n"
    "	mul.s $f20, $f1, $f3\n"
    ".L00184D70:\n"
    "	lui $3, %hi(D_2407A4)\n"
    "	lw $3, %lo(D_2407A4)($3)\n"
    "	sll $2, $18, 2\n"
    "	addiu $18, $18, 0x20\n"
    "	addiu $17, $17, -0x1\n"
    "	addu $2, $2, $3\n"
    "	lwc1 $f12, 0x0($2)\n"
    "	mul.s $f12, $f20, $f12\n"
    "	jal func_00184C40\n"
    "	add.s $f12, $f22, $f12\n"
    "	mul.s $f0, $f0, $f23\n"
    "	sub.s $f0, $f21, $f0\n"
    "	swc1 $f0, 0x0($16)\n"
    "	.word 0x0621FFF2\n" /* bgez $17, .L00184D70 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x4\n"
    "	lui $at, (0x3D800000 >> 16)\n"
    "	mtc1 $at, $f5\n"
    "	addiu $6, $0, 0x1\n"
    "	lui $at, (0x3F000000 >> 16)\n"
    "	mtc1 $at, $f7\n"
    "	addiu $7, $19, 0x4\n"
    "	lui $at, (0x3E86AC72 >> 16)\n"
    "	ori $at, $at, (0x3E86AC72 & 0xFFFF)\n"
    "	mtc1 $at, $f6\n"
    "	lui $at, (0xBF800000 >> 16)\n"
    "	mtc1 $at, $f4\n"
    ".L00184DD8:\n"
    "	sra $2, $6, 4\n"
    "	andi $5, $6, 0xF\n"
    "	addiu $3, $2, 0x1\n"
    "	mtc1 $5, $f2\n"
    "	nop\n"
    "	cvt.s.w $f2, $f2\n"
    "	sll $2, $2, 2\n"
    "	sll $3, $3, 2\n"
    "	addu $4, $sp, $2\n"
    "	addu $5, $sp, $3\n"
    "	lwc1 $f1, 0x0($4)\n"
    "	mul.s $f2, $f2, $f5\n"
    "	lwc1 $f0, 0x0($5)\n"
    "	lwc1 $f3, 0x0($7)\n"
    "	sub.s $f0, $f0, $f1\n"
    "	mul.s $f2, $f2, $f0\n"
    "	add.s $f1, $f1, $f2\n"
    "	sub.s $f1, $f3, $f1\n"
    "	mul.s $f1, $f1, $f7\n"
    "	c.lt.s $f6, $f1\n"
    "	nop\n"
    "	bc1f .L00184E40\n"
    "	nop\n"
    "	lui $at, (0x3E86AC72 >> 16)\n"
    "	ori $at, $at, (0x3E86AC72 & 0xFFFF)\n"
    "	mtc1 $at, $f1\n"
    ".L00184E40:\n"
    "	nop\n"
    "	c.lt.s $f4, $f1\n"
    "	nop\n"
    "	bc1f .L00184E58\n"
    "	mov.s $f0, $f4\n"
    "	mov.s $f0, $f1\n"
    ".L00184E58:\n"
    "	slti $2, $6, 0x10\n"
    "	beqz $2, .L00184E78\n"
    "	mov.s $f1, $f0\n"
    "	mtc1 $6, $f0\n"
    "	nop\n"
    "	cvt.s.w $f0, $f0\n"
    "	mul.s $f0, $f0, $f5\n"
    "	mul.s $f1, $f1, $f0\n"
    ".L00184E78:\n"
    "	add.s $f0, $f3, $f1\n"
    "	addiu $6, $6, 0x1\n"
    "	slti $2, $6, 0x40\n"
    "	swc1 $f0, 0x0($7)\n"
    "	bnez $2, .L00184DD8\n"
    "	addiu $7, $7, 0x4\n"
    "	daddu $6, $20, $0\n"
    "	daddu $4, $19, $0\n"
    "	daddu $7, $21, $0\n"
    "	jal func_00184BE8\n"
    "	addiu $5, $0, 0x40\n"
    "	lwc1 $f1, 0x24($sp)\n"
    "	daddu $4, $19, $0\n"
    "	lwc1 $f0, 0x2C($sp)\n"
    "	addiu $6, $0, 0x3F\n"
    "	sub.s $f1, $f1, $f0\n"
    ".L00184EB8:\n"
    "	lwc1 $f0, 0x0($4)\n"
    "	addiu $6, $6, -0x1\n"
    "	add.s $f0, $f0, $f1\n"
    "	swc1 $f0, 0x0($4)\n"
    "	.word 0x04C1FFFB\n" /* bgez $6, .L00184EB8 -- raw so ee-as can't pad the short loop */
    "	addiu $4, $4, 0x4\n"
    ".word 0x7BB00090 /* lq         $16, 0x90($sp) */\n"
    ".word 0x7BB10080 /* lq         $17, 0x80($sp) */\n"
    ".word 0x7BB20070 /* lq         $18, 0x70($sp) */\n"
    ".word 0x7BB30060 /* lq         $19, 0x60($sp) */\n"
    ".word 0x7BB40050 /* lq         $20, 0x50($sp) */\n"
    ".word 0x7BB50040 /* lq         $21, 0x40($sp) */\n"
    "	ld $31, 0x30($sp)\n"
    "	lwc1 $f23, 0xB8($sp)\n"
    "	lwc1 $f22, 0xB0($sp)\n"
    "	lwc1 $f21, 0xA8($sp)\n"
    "	lwc1 $f20, 0xA0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xC0\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00184CA8\n"
);
#endif
/* localdecomp:end func_00184CA8 */
/* localdecomp:start func_00184F08 */
extern char D_2407B8[];
extern s32 func_0011E718(const char *, ...);

/* The unused buffer keeps the original 32-byte frame. */
s32 func_00184F08(s32 failed) {
    char buf[16];

    if (failed != 0) {
        func_0011E718(D_2407B8);
    }
    return 0;
}
/* localdecomp:end func_00184F08 */
ASM_FUNC("asm/mp_core/handwritten", func_00184F30);
ASM_FUNC("asm/mp_core/handwritten", func_00184FF8);
ASM_FUNC("asm/mp_core/handwritten", func_00185108);
LINKER_REMNANT("asm/mp_core/remnants", func_00185178);
ASM_FUNC("asm/mp_core/handwritten", func_00185180);
