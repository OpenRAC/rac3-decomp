#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00183F50(f32 *, f32 *, s32);
extern void func_00184078(f32 *, f32 *, s32);
/* --- end of declarations from other files --- */

#include "cpu.h"
#include "structs/mp_voice_vu0.h"

extern s32 D_0024078C;
extern void func_001845F0(s32);

/* localdecomp:start func_00183F50 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 23 diffs:
 * floating-point register choice only: retail loads im[0] into $f3 (ours $f2) and in
 * the loop computes ar - br into $f5, ai + bi into $f0 and ai - bi into $f2 (ours swapped), so the
 * products and stores that follow use other registers and one store moves a slot after neg.s.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (23 diffs) */
extern f32 D_001BCE90[];
extern f32 D_001BD288[];

void func_00183F50(f32 *re, f32 *im, s32 n) {
    f32 *b;
    f32 *c;
    f32 *d;
    f32 *tw;
    f32 r;
    f32 i0;
    s32 i;
    f32 ar, br, ai, bi, c0, s0;
    f32 t1, t2, s1, s2, x, y;

    ar = re[0];
    ai = im[0];
    b = re + n;
    d = im + n;
    c = im + 1;
    re[0] = ar + ai;
    *b = ar - ai;
    re++;
    im[0] = 0;
    b--;
    *d = 0;
    d--;
    if (n == 256) {
        tw = D_001BCE90;
    } else {
        tw = D_001BD288;
    }
    n >>= 1;
    for (i = 1; i < n; i++) {
        ar = *re;
        ai = *c;
        bi = *d;
        br = *b;
        c0 = *tw++;
        t2 = (ai + bi) * 0.5f;
        s0 = *tw++;
        s1 = (ar + br) * 0.5f;
        t1 = (ar - br) * 0.5f;
        s2 = (ai - bi) * 0.5f;
        x = t1 * c0 - t2 * s0;
        y = t2 * c0 + t1 * s0;
        *re++ = s1 + y;
        *b-- = s1 - y;
        *c++ = s2 - x;
        *d-- = -(s2 + x);
    }
    im[i] = -im[i];
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00183F50\n"
    ".ent func_00183F50\n"
    "func_00183F50:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	lwc1 $f4, 0x0($4)\n"
    "	sll $2, $6, 2\n"
    "	lwc1 $f3, 0x0($5)\n"
    "	addu $7, $4, $2\n"
    "	addu $3, $5, $2\n"
    "	addiu $8, $5, 0x4\n"
    "	add.s $f1, $f4, $f3\n"
    "	addiu $2, $0, 0x100\n"
    "	sub.s $f0, $f4, $f3\n"
    "	swc1 $f1, 0x0($4)\n"
    "	swc1 $f0, 0x0($7)\n"
    "	addiu $4, $4, 0x4\n"
    "	sw $0, 0x0($5)\n"
    "	addiu $7, $7, -0x4\n"
    "	sw $0, 0x0($3)\n"
    "	bne $6, $2, .L00183FA0\n"
    "	addiu $3, $3, -0x4\n"
    "	lui $2, %hi(D_001BCE90)\n"
    "	b .L00183FA8\n"
    "	addiu $9, $2, %lo(D_001BCE90)\n"
    ".L00183FA0:\n"
    "	lui $2, %hi(D_001BD288)\n"
    "	addiu $9, $2, %lo(D_001BD288)\n"
    ".L00183FA8:\n"
    "	sra $6, $6, 1\n"
    "	addiu $10, $0, 0x1\n"
    "	slt $2, $10, $6\n"
    "	beqz $2, .L00184064\n"
    "	sll $2, $10, 2\n"
    "	lui $at, (0x3F000000 >> 16)\n"
    "	mtc1 $at, $f8\n"
    "	addiu $10, $6, -0x1\n"
    ".L00183FC8:\n"
    "	lwc1 $f4, 0x0($4)\n"
    "	addiu $10, $10, -0x1\n"
    "	lwc1 $f3, 0x0($8)\n"
    "	lwc1 $f1, 0x0($7)\n"
    "	lwc1 $f2, 0x0($3)\n"
    "	sub.s $f5, $f4, $f1\n"
    "	lwc1 $f7, 0x0($9)\n"
    "	add.s $f0, $f3, $f2\n"
    "	addiu $9, $9, 0x4\n"
    "	lwc1 $f6, 0x0($9)\n"
    "	sub.s $f2, $f3, $f2\n"
    "	mul.s $f5, $f5, $f8\n"
    "	addiu $9, $9, 0x4\n"
    "	mul.s $f0, $f0, $f8\n"
    "	add.s $f1, $f4, $f1\n"
    "	mul.s $f3, $f5, $f7\n"
    "	mul.s $f4, $f0, $f6\n"
    "	mul.s $f5, $f5, $f6\n"
    "	mul.s $f0, $f0, $f7\n"
    "	sub.s $f3, $f3, $f4\n"
    "	mul.s $f1, $f1, $f8\n"
    "	add.s $f0, $f0, $f5\n"
    "	mul.s $f2, $f2, $f8\n"
    "	add.s $f5, $f1, $f0\n"
    "	add.s $f4, $f2, $f3\n"
    "	sub.s $f1, $f1, $f0\n"
    "	sub.s $f2, $f2, $f3\n"
    "	swc1 $f5, 0x0($4)\n"
    "	neg.s $f4, $f4\n"
    "	addiu $4, $4, 0x4\n"
    "	swc1 $f1, 0x0($7)\n"
    "	swc1 $f2, 0x0($8)\n"
    "	addiu $7, $7, -0x4\n"
    "	swc1 $f4, 0x0($3)\n"
    "	addiu $8, $8, 0x4\n"
    "	bnez $10, .L00183FC8\n"
    "	addiu $3, $3, -0x4\n"
    "	daddu $10, $6, $0\n"
    "	sll $2, $10, 2\n"
    ".L00184064:\n"
    "	addu $2, $2, $5\n"
    "	lwc1 $f0, 0x0($2)\n"
    "	neg.s $f0, $f0\n"
    "	jr $31\n"
    "	swc1 $f0, 0x0($2)\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00183F50\n"
);
#endif
/* localdecomp:end func_00183F50 */
/* localdecomp:start func_00184078 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 36 diffs:
 * the loop body's order: retail computes x's two products before y's and stores re[i]
 * first; with the stores through re and im ordered (they may alias), gcc's first scheduling pass
 * puts y first. The code before the loop matches.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (36 diffs) */
extern const f32 D_001BCE90[];
extern const f32 D_001BD288[];

void func_00184078(f32 *re, f32 *im, s32 n) {
    f32 *lr = re;
    f32 *li = im;
    f32 *hr = re + n;
    f32 *hi = im + n;
    const f32 *tw;
    f32 ar;
    f32 ai;
    f32 br;
    f32 bi;
    f32 c;
    f32 s;
    f32 dr;
    f32 si;
    f32 di;
    f32 sr;
    f32 x;
    f32 y;
    s32 i;

    ar = *lr;
    ai = *li;
    br = *hr;
    bi = *hi;
    hr--;
    hi--;
    *lr = (ar + br) - (ai + bi);
    lr++;
    *li = (ar - br) + (ai - bi);
    li++;
    if (n == 256) {
        tw = D_001BCE90;
    } else {
        tw = D_001BD288;
    }
    n >>= 1;
    re[n] += re[n];
    im[n] += im[n];
    for (i = 1; i < n; i++) {
        ar = *lr;
        ai = *li;
        br = *hr;
        bi = *hi;
        c = *tw++;
        s = *tw++;
        dr = ar - br;
        si = ai + bi;
        di = ai - bi;
        x = dr * c + si * s;
        y = si * c - dr * s;
        sr = ar + br;
        *lr++ = sr - y;
        *li++ = di + x;
        *hr-- = sr + y;
        *hi-- = -(di - x);
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00184078\n"
    ".ent func_00184078\n"
    "func_00184078:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	daddu $3, $4, $0\n"
    "	daddu $7, $5, $0\n"
    "	daddu $8, $3, $0\n"
    "	sll $2, $6, 2\n"
    "	addu $10, $7, $2\n"
    "	addu $9, $8, $2\n"
    "	lwc1 $f9, 0x0($8)\n"
    "	addiu $2, $0, 0x100\n"
    "	lwc1 $f7, 0x0($7)\n"
    "	lwc1 $f8, 0x0($9)\n"
    "	lwc1 $f6, 0x0($10)\n"
    "	addiu $9, $9, -0x4\n"
    "	add.s $f1, $f9, $f8\n"
    "	addiu $10, $10, -0x4\n"
    "	add.s $f3, $f7, $f6\n"
    "	sub.s $f0, $f9, $f8\n"
    "	sub.s $f2, $f7, $f6\n"
    "	sub.s $f1, $f1, $f3\n"
    "	add.s $f0, $f0, $f2\n"
    "	swc1 $f1, 0x0($8)\n"
    "	addiu $8, $8, 0x4\n"
    "	swc1 $f0, 0x0($7)\n"
    "	bne $6, $2, .L001840E4\n"
    "	addiu $7, $7, 0x4\n"
    "	lui $2, %hi(D_001BCE90)\n"
    "	b .L001840EC\n"
    "	addiu $11, $2, %lo(D_001BCE90)\n"
    ".L001840E4:\n"
    "	lui $2, %hi(D_001BD288)\n"
    "	addiu $11, $2, %lo(D_001BD288)\n"
    ".L001840EC:\n"
    "	sra $6, $6, 1\n"
    "	addiu $4, $0, 0x1\n"
    "	sll $2, $6, 2\n"
    "	slt $4, $4, $6\n"
    "	addu $3, $2, $3\n"
    "	lwc1 $f0, 0x0($3)\n"
    "	addu $2, $2, $5\n"
    "	add.s $f0, $f0, $f0\n"
    "	swc1 $f0, 0x0($3)\n"
    "	lwc1 $f1, 0x0($2)\n"
    "	add.s $f1, $f1, $f1\n"
    "	beqz $4, .L001841AC\n"
    "	swc1 $f1, 0x0($2)\n"
    "	addiu $4, $6, -0x1\n"
    "	nop\n"
    ".L00184128:\n"
    "	lwc1 $f9, 0x0($8)\n"
    "	addiu $4, $4, -0x1\n"
    "	lwc1 $f7, 0x0($7)\n"
    "	lwc1 $f8, 0x0($9)\n"
    "	lwc1 $f6, 0x0($10)\n"
    "	lwc1 $f5, 0x0($11)\n"
    "	sub.s $f4, $f9, $f8\n"
    "	add.s $f0, $f7, $f6\n"
    "	addiu $11, $11, 0x4\n"
    "	lwc1 $f2, 0x0($11)\n"
    "	sub.s $f6, $f7, $f6\n"
    "	mul.s $f1, $f4, $f5\n"
    "	addiu $11, $11, 0x4\n"
    "	mul.s $f3, $f0, $f2\n"
    "	mul.s $f0, $f0, $f5\n"
    "	mul.s $f4, $f4, $f2\n"
    "	add.s $f1, $f1, $f3\n"
    "	add.s $f2, $f9, $f8\n"
    "	sub.s $f0, $f0, $f4\n"
    "	sub.s $f5, $f6, $f1\n"
    "	add.s $f6, $f6, $f1\n"
    "	sub.s $f3, $f2, $f0\n"
    "	add.s $f2, $f2, $f0\n"
    "	neg.s $f5, $f5\n"
    "	swc1 $f3, 0x0($8)\n"
    "	swc1 $f6, 0x0($7)\n"
    "	addiu $8, $8, 0x4\n"
    "	swc1 $f2, 0x0($9)\n"
    "	addiu $7, $7, 0x4\n"
    "	swc1 $f5, 0x0($10)\n"
    "	addiu $9, $9, -0x4\n"
    "	bnez $4, .L00184128\n"
    "	addiu $10, $10, -0x4\n"
    ".L001841AC:\n"
    "	jr $31\n"
    "	nop\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00184078\n"
);
#endif
/* localdecomp:end func_00184078 */
/* localdecomp:start func_001841B8 */
extern const u8 D_00000000[];
extern const u8 D_00000000_b[];
extern const u8 D_850[];
extern void func_001845C0(void);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);

void func_001841B8(f32 *real, f32 *imag, s32 count) {
    s32 entry;

    func_001845C0();
    func_00184FF8((void *)0x11004000, real, count * sizeof(f32));
    func_00184FF8((void *)0x11004400, imag, count * sizeof(f32));
    if (count == 256) {
        entry = ((s32)D_00000000_b - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_850 - (s32)D_00000000) >> 3;
    }
    runVoiceMicroprogram(entry);
    func_00185108(real, (void *)0x11004000, count * sizeof(f32));
    func_00185108(imag, (void *)0x11004400, count * sizeof(f32));
}
/* localdecomp:end func_001841B8 */
/* localdecomp:start func_001842A0 */
extern const u8 D_00000000[];
extern const u8 D_00000000_b[];
extern const u8 D_850[];
extern const u8 D_DD8[];
extern const f32 D_001BD380[];
extern const f32 D_001BD780[];
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);

void func_001842A0(f32 *re, f32 *im, s32 n) {
    s32 entry;
    f32 r0, i0, rh, ih;

    if (n == 256) {
        entry = ((s32)D_00000000_b - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_850 - (s32)D_00000000) >> 3;
    }
    func_00184FF8((void *)0x11004000, re, n * sizeof(f32));
    func_00184FF8((void *)0x11004400, im, n * sizeof(f32));
    runVoiceMicroprogram(entry);
    entry = ((s32)D_DD8 - (s32)D_00000000) >> 3;
    r0 = ((f32 *)0x11004000)[0];
    rh = ((f32 *)0x11004000)[n >> 1];
    i0 = ((f32 *)0x11004400)[0];
    ih = ((f32 *)0x11004400)[n >> 1];
    func_00184FF8((void *)0x11004800, D_001BD380, n * sizeof(f32));
    runVoiceMicroprogram(entry);
    func_00185108(re, (void *)0x11004000, n * sizeof(f32));
    func_00185108(im, (void *)0x11004400, n * sizeof(f32));
    func_00184FF8((void *)0x11004800, D_001BD780, 0x400);
    re[0] = r0 + i0;
    re[n] = r0 - i0;
    im[0] = 0;
    im[n] = 0;
    re[n >> 1] = rh;
    im[n >> 1] = -ih;
}
/* localdecomp:end func_001842A0 */
/* localdecomp:start func_00184488 */
s32 func_00184488(u32 mode) {
    s32 result = 0;

    D_0024078C = mode;
    switch (mode) {
    case 2:
        func_001845F0(0);
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        break;
    default:
        D_0024078C = 0;
        result = -1;
        break;
    }
    return result;
}
/* localdecomp:end func_00184488 */
/* localdecomp:start func_001844F0 */
s32 func_001844F0(void) {
    s32 result = 0;

    switch (D_0024078C) {
    case 1:
    case 3:
        func_001845F0(0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    default:
        D_0024078C = 0;
        result = -1;
        break;
    }
    return result;
}
/* localdecomp:end func_001844F0 */
/* localdecomp:start func_00184558 */
void func_00184558(u32 *packet) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = (u32)packet & 0x0FFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
}
/* localdecomp:end func_00184558 */
