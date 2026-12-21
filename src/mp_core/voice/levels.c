#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);
/* --- end of declarations from other files --- */

/* EE floating-point accumulator conversion, identical to boot_elf 0038CF10. */
/* voice_log_level: Estimate a logarithmic level from a positive energy. The voice gain
 * calculation halves the returned value. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C40);
/* ADDA.S and MADD.S use the EE accumulator before CVT.W.S in the return delay slot. */
/* voice_expand_level: Convert a log level back to a linear spectral amplitude for synthesis. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C60);
/* EE accumulator conversion with a second scale and CVT.W.S in the return delay slot. */
/* voice_expand_pitch: Expand the scaled pitch code to the period used by the decoder. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C80);
/* localdecomp:start voice_adjust_spectrum */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 108 diffs:
 * with the file's line retail saves s0-s5 with `sq` and reads D_002407A4 with lui/lw,
 * not through $gp; under `-mvu0-use-vf0-vf2 -O2 -G8 -mno-check-zero-division @ps2as` (a line the
 * file cannot take, func_00184F08 matches with the current one) it is at 5.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (108 diffs) */
extern f32 *voice_cosine_table;
extern f32 func_00184C40(f32);
extern void voice_find_peak(f32 *data, s32 count, s32 *index, f32 *value);

/* voice_adjust_spectrum: Shape the 64 bins in out using the reflection coefficients and gain.
 * Restore the original peak after limiting corrections. */
void voice_adjust_spectrum(f32 *out, f32 *reflection, f32 gain) {
    f32 envelope[5];
    s32 oldPeakBin;
    f32 oldPeak;
    s32 newPeakBin;
    f32 newPeak;
    f32 residual;
    f32 base;
    f32 constantTerm;
    f32 cosineTerm;
    f32 target;
    f32 adjustment;
    f32 level;
    s32 i;
    s32 angle;
    s32 unusedIndex;
    s32 bin;
    s32 segment;

    voice_find_peak(out, 0x40, &oldPeakBin, &oldPeak);
    residual = 1.0f;
    for (i = 0; i < 11; i++) {
        residual *= 1.0f - reflection[1 + i] * reflection[1 + i];
    }
    base = gain - func_00184C40(residual) * 0.5f;
    constantTerm = reflection[0] * reflection[0] + 1.0f;
    cosineTerm = reflection[0] * -2.0f;
    for (i = 0, angle = 0; i < 5; angle += 32, i++) {
        envelope[i] = base - func_00184C40(constantTerm + cosineTerm * voice_cosine_table[angle]) * 0.5f;
    }
    for (bin = 1; bin < 0x40; bin++) {
        /* Interpolate between adjacent envelope points across 16 bins. */
        segment = bin >> 4;
        target = envelope[segment] + (f32)(bin & 0xF) * 0.0625f * (envelope[segment + 1] - envelope[segment]);
        level = out[bin];
        adjustment = (level - target) * 0.5f;
        if (0.2630344033f < adjustment) {
            adjustment = 0.2630344033f;
        }
        adjustment = (-1.0f < adjustment) ? adjustment : -1.0f;
        if (bin < 0x10) {
            adjustment *= (f32)bin * 0.0625f;
        }
        out[bin] = level + adjustment;
    }
    voice_find_peak(out, 0x40, &newPeakBin, &newPeak);
    adjustment = oldPeak - newPeak;
    for (bin = 0; bin < 0x40; bin++) {
        out[bin] += adjustment;
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl voice_adjust_spectrum\n"
    ".ent voice_adjust_spectrum\n"
    "voice_adjust_spectrum:\n"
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
    "	jal voice_find_peak\n"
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
    "	lui $3, %hi(voice_cosine_table_short)\n"
    "	lw $3, %lo(voice_cosine_table_short)($3)\n"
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
    "	jal voice_find_peak\n"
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
    ".end voice_adjust_spectrum\n"
);
#endif
/* localdecomp:end voice_adjust_spectrum */
/* localdecomp:start voice_report_failure */
extern char voice_failure_text[];
extern s32 func_0011E718(const char *, ...);

/* The unused buffer keeps the original 32-byte frame. */
/* voice_report_failure: Print the codec diagnostic if failed is set and return 0. */
s32 voice_report_failure(s32 failed) {
    char unusedBuffer[16];

    if (failed != 0) {
        func_0011E718(voice_failure_text);
    }
    return 0;
}
/* localdecomp:end voice_report_failure */
/* voice_fill_bytes: Fill a destination with a byte value over the supplied size. Voice setup uses
 * a zero fill and ignores the result. */
ASM_FUNC("asm/mp_core/handwritten", func_00184F30);
/* voice_copy_bytes: Copy the specified byte count from source to destination for voice state or
 * VU0 input. The callers ignore the result. */
ASM_FUNC("asm/mp_core/handwritten", func_00184FF8);
/* voice_copy_from_workspace: Copy the requested byte count from VU0 output back to the supplied
 * array. */
ASM_FUNC("asm/mp_core/handwritten", func_00185108);
LINKER_REMNANT("asm/mp_core/remnants", func_00185178);
/* voice_fill_phases: Fill the phase array from the start pointer up to the end pointer using the
 * voice state and the supplied scale of one full turn. */
ASM_FUNC("asm/mp_core/handwritten", func_00185180);
