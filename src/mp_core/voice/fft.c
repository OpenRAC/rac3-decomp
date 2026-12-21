#include "common.h"
#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start voice_prepare_spectrum */
extern void voice_window_fft(f32 *real, f32 *imag, s32 size);

/* voice_prepare_spectrum: Split count alternating samples into real and imag. Wrap the leading
 * pairs to the end of the 256 slots and zero the unused bins. Request a transform of length 1
 * shifted by bits. */
void voice_prepare_spectrum(f32 *samples, s32 count, s32 bits, f32 *real, f32 *imag)
{
    s32 quarter = count >> 2;
    s32 half = count >> 1;
    s32 size = 1 << bits;
    f32 *re = &real[256 - quarter];
    f32 *im = &imag[256 - quarter];
    s32 pair;
    s32 remainingPairs;

    for (pair = 0; pair < quarter; pair++) {
        *re++ = *samples++;
        *im++ = *samples++;
    }
    re = real;
    im = imag;
    remainingPairs = (count - quarter * 2) >> 1;
    for (pair = 0; pair < remainingPairs; pair++) {
        *re++ = *samples++;
        *im++ = *samples++;
    }
    if (count != half * 2) {
        *re++ = *samples;
        *im++ = 0.0f;
        pair++;
    }
    for (; pair < 256 - quarter; pair++) {
        *re++ = 0.0f;
        *im++ = 0.0f;
    }
    voice_window_fft(real, imag, size);
}
/* localdecomp:end voice_prepare_spectrum */

extern void voice_complex_fft_unavailable(f32 *, f32 *, s32);
extern void voice_unpack_real_spectrum(f32 *, f32 *, s32);
extern void voice_pack_real_spectrum(f32 *, f32 *, s32);
extern void voice_complex_fft_unavailable(f32 *, f32 *, s32);

/* localdecomp:start voice_window_fft */
/* voice_window_fft: Run the software transform stub on the packed real and imaginary halves of a
 * length-point window, then unpack the spectrum. */
void voice_window_fft(f32 *real, f32 *imag, s32 length) {
    s32 half = length / 2;

    voice_complex_fft_unavailable(real, imag, half);
    voice_unpack_real_spectrum(real, imag, half);
}
/* localdecomp:end voice_window_fft */

/* localdecomp:start voice_real_fft */
/* voice_real_fft: Run the software transform stub and separate the length-point real spectrum in
 * the real and imag arrays. */
void voice_real_fft(f32 *real, f32 *imag, s32 length) {
    s32 half = length / 2;

    voice_complex_fft_unavailable(real, imag, half);
    voice_unpack_real_spectrum(real, imag, half);
}
/* localdecomp:end voice_real_fft */

/* localdecomp:start voice_inverse_real_fft */
/* voice_inverse_real_fft: Repack a length-point spectrum from real and imag and enter the
 * software transform with swapped arrays. */
void voice_inverse_real_fft(f32 *real, f32 *imag, s32 length) {
    s32 half = length / 2;

    voice_pack_real_spectrum(real, imag, half);
    voice_complex_fft_unavailable(imag, real, half);
}
/* localdecomp:end voice_inverse_real_fft */

#include "assert.h"

/* localdecomp:start voice_complex_fft_unavailable */
/* voice_complex_fft_unavailable: Assert unconditionally if the software path requests a complex
 * transform of count real and imaginary pairs. imag is unused. */
void voice_complex_fft_unavailable(f32 *real, f32 *imag, s32 count) {
    ASSERT(0);
}
/* localdecomp:end voice_complex_fft_unavailable */

#include "cpu.h"
#include "structs/mp_voice_vu0.h"

extern s32 voice_vu_mode;
extern void voice_load_vu_program(s32);

/* localdecomp:start voice_unpack_real_spectrum */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 23 diffs:
 * floating-point register choice only: retail loads im[0] into $f3 (ours $f2) and in
 * the loop computes ar - br into $f5, ai + bi into $f0 and ai - bi into $f2 (ours swapped), so the
 * products and stores that follow use other registers and one store moves a slot after neg.s.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (23 diffs) */
extern const f32 voice_fft_twiddles_256[];
extern const f32 voice_fft_twiddles_short[];

/* voice_unpack_real_spectrum: Split n complex bins in re and im into the spectrum of twice as
 * many real samples. Combine mirrored bins with sine and cosine weights. */
void voice_unpack_real_spectrum(f32 *re, f32 *im, s32 n) {
    f32 *highReal;
    f32 *lowImag;
    f32 *highImag;
    f32 *twiddles;
    f32 realTemp;
    f32 imagTemp;
    s32 bin;
    f32 ar, br, ai, bi, cosine, sine;
    f32 halfRealDiff, halfImagSum, halfRealSum, halfImagDiff, x, y;

    ar = re[0];
    ai = im[0];
    highReal = re + n;
    highImag = im + n;
    lowImag = im + 1;
    /* The packed zero bin holds both DC and Nyquist. */
    re[0] = ar + ai;
    *highReal = ar - ai;
    re++;
    im[0] = 0;
    highReal--;
    *highImag = 0;
    highImag--;
    if (n == 256) {
        twiddles = voice_fft_twiddles_256;
    } else {
        twiddles = voice_fft_twiddles_short;
    }
    n >>= 1;
    for (bin = 1; bin < n; bin++) {
        ar = *re;
        ai = *lowImag;
        bi = *highImag;
        br = *highReal;
        cosine = *twiddles++;
        halfImagSum = (ai + bi) * 0.5f;
        sine = *twiddles++;
        halfRealSum = (ar + br) * 0.5f;
        halfRealDiff = (ar - br) * 0.5f;
        halfImagDiff = (ai - bi) * 0.5f;
        x = halfRealDiff * cosine - halfImagSum * sine;
        y = halfImagSum * cosine + halfRealDiff * sine;
        *re++ = halfRealSum + y;
        *highReal-- = halfRealSum - y;
        *lowImag++ = halfImagDiff - x;
        *highImag-- = -(halfImagDiff + x);
    }
    im[bin] = -im[bin];
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl voice_unpack_real_spectrum\n"
    ".ent voice_unpack_real_spectrum\n"
    "voice_unpack_real_spectrum:\n"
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
    "	lui $2, %hi(voice_fft_twiddles_256)\n"
    "	b .L00183FA8\n"
    "	addiu $9, $2, %lo(voice_fft_twiddles_256)\n"
    ".L00183FA0:\n"
    "	lui $2, %hi(voice_fft_twiddles_short)\n"
    "	addiu $9, $2, %lo(voice_fft_twiddles_short)\n"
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
    ".end voice_unpack_real_spectrum\n"
);
#endif
/* localdecomp:end voice_unpack_real_spectrum */
/* localdecomp:start voice_pack_real_spectrum */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 36 diffs:
 * the loop body's order: retail computes x's two products before y's and stores re[i]
 * first; with the stores through re and im ordered (they may alias), gcc's first scheduling pass
 * puts y first. The code before the loop matches.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (36 diffs) */
extern const f32 voice_fft_twiddles_256[];
extern const f32 voice_fft_twiddles_short[];

/* voice_pack_real_spectrum: Combine conjugate bins in re and im before an inverse transform of n
 * complex pairs. */
void voice_pack_real_spectrum(f32 *re, f32 *im, s32 n) {
    f32 *lowReal = re;
    f32 *lowImag = im;
    f32 *highReal = re + n;
    f32 *highImag = im + n;
    const f32 *twiddles;
    f32 ar;
    f32 ai;
    f32 br;
    f32 bi;
    f32 cosine;
    f32 sine;
    f32 realDiff;
    f32 imagSum;
    f32 imagDiff;
    f32 realSum;
    f32 x;
    f32 y;
    s32 bin;

    ar = *lowReal;
    ai = *lowImag;
    br = *highReal;
    bi = *highImag;
    highReal--;
    highImag--;
    *lowReal = (ar + br) - (ai + bi);
    lowReal++;
    *lowImag = (ar - br) + (ai - bi);
    lowImag++;
    if (n == 256) {
        twiddles = voice_fft_twiddles_256;
    } else {
        twiddles = voice_fft_twiddles_short;
    }
    n >>= 1;
    re[n] += re[n];
    im[n] += im[n];
    for (bin = 1; bin < n; bin++) {
        ar = *lowReal;
        ai = *lowImag;
        br = *highReal;
        bi = *highImag;
        cosine = *twiddles++;
        sine = *twiddles++;
        realDiff = ar - br;
        imagSum = ai + bi;
        imagDiff = ai - bi;
        x = realDiff * cosine + imagSum * sine;
        y = imagSum * cosine - realDiff * sine;
        realSum = ar + br;
        *lowReal++ = realSum - y;
        *lowImag++ = imagDiff + x;
        *highReal-- = realSum + y;
        *highImag-- = -(imagDiff - x);
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl voice_pack_real_spectrum\n"
    ".ent voice_pack_real_spectrum\n"
    "voice_pack_real_spectrum:\n"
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
    "	lui $2, %hi(voice_fft_twiddles_256)\n"
    "	b .L001840EC\n"
    "	addiu $11, $2, %lo(voice_fft_twiddles_256)\n"
    ".L001840E4:\n"
    "	lui $2, %hi(voice_fft_twiddles_short)\n"
    "	addiu $11, $2, %lo(voice_fft_twiddles_short)\n"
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
    ".end voice_pack_real_spectrum\n"
);
#endif
/* localdecomp:end voice_pack_real_spectrum */
/* localdecomp:start voice_vu_complex_fft */
extern const u8 D_00000000[];
extern const u8 D_00000000_b[];
extern const u8 D_850[];
extern void voice_wait_vif(void);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);

/* voice_vu_complex_fft: Transfer count real and imag values to VU0, run the matching transform
 * entry and copy the result back. */
void voice_vu_complex_fft(f32 *real, f32 *imag, s32 count) {
    s32 entry;

    voice_wait_vif();
    /* The real and imaginary arrays occupy consecutive 1 KB regions. */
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
/* localdecomp:end voice_vu_complex_fft */
/* localdecomp:start voice_vu_real_fft */
extern const u8 D_00000000[];
extern const u8 D_00000000_b[];
extern const u8 D_850[];
extern const u8 D_DD8[];
extern const f32 voice_vu_real_coefficients[];
extern const f32 voice_vu_default_coefficients[];
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);

/* voice_vu_real_fft: Transform n packed pairs in re and im on VU0. Run the real spectrum pass and
 * restore the special bins and default table. */
void voice_vu_real_fft(f32 *re, f32 *im, s32 n) {
    s32 entry;
    f32 dcReal, dcImag, midReal, midImag;

    if (n == 256) {
        entry = ((s32)D_00000000_b - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_850 - (s32)D_00000000) >> 3;
    }
    func_00184FF8((void *)0x11004000, re, n * sizeof(f32));
    func_00184FF8((void *)0x11004400, im, n * sizeof(f32));
    runVoiceMicroprogram(entry);
    /* Switch to the real spectrum pass with its own coefficients. */
    entry = ((s32)D_DD8 - (s32)D_00000000) >> 3;
    dcReal = ((f32 *)0x11004000)[0];
    midReal = ((f32 *)0x11004000)[n >> 1];
    dcImag = ((f32 *)0x11004400)[0];
    midImag = ((f32 *)0x11004400)[n >> 1];
    func_00184FF8((void *)0x11004800, voice_vu_real_coefficients, n * sizeof(f32));
    runVoiceMicroprogram(entry);
    func_00185108(re, (void *)0x11004000, n * sizeof(f32));
    func_00185108(im, (void *)0x11004400, n * sizeof(f32));
    func_00184FF8((void *)0x11004800, voice_vu_default_coefficients, 0x400);
    re[0] = dcReal + dcImag;
    re[n] = dcReal - dcImag;
    im[0] = 0;
    im[n] = 0;
    re[n >> 1] = midReal;
    im[n >> 1] = -midImag;
}
/* localdecomp:end voice_vu_real_fft */
/* localdecomp:start voice_set_vu_mode */
/* voice_set_vu_mode: Store mode and load the voice program immediately for mode 2. Return 0 or -1
 * after resetting an invalid mode. */
s32 voice_set_vu_mode(u32 mode) {
    s32 result = 0;

    voice_vu_mode = mode;
    switch (mode) {
    case 2:
        voice_load_vu_program(0);
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        break;
    default:
        voice_vu_mode = 0;
        result = -1;
        break;
    }
    return result;
}
/* localdecomp:end voice_set_vu_mode */
/* localdecomp:start voice_prepare_vu */
/* voice_prepare_vu: Reload the voice program for modes 1 and 3. Return 0 or -1 for an invalid
 * mode. */
s32 voice_prepare_vu(void) {
    s32 result = 0;

    switch (voice_vu_mode) {
    case 1:
    case 3:
        voice_load_vu_program(0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    default:
        voice_vu_mode = 0;
        result = -1;
        break;
    }
    return result;
}
/* localdecomp:end voice_prepare_vu */
/* localdecomp:start voice_submit_vif_chain */
/* voice_submit_vif_chain: Wait for VIF0 DMA to finish and launch the chain at packet using its
 * physical address. */
void voice_submit_vif_chain(u32 *packet) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = (u32)packet & 0x0FFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
}
/* localdecomp:end voice_submit_vif_chain */

#include "cpu.h"

/* localdecomp:start voice_wait_vif */
/* voice_wait_vif: Wait for the VIF0 DMA start bit to clear before accessing voice transform
 * memory. */
void voice_wait_vif(void) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
}
/* localdecomp:end voice_wait_vif */

extern s32 voice_vu_chain_ready;
extern s32 voice_second_vu_chain_ready;
extern u32 voice_vu_full_chain[];
extern u32 voice_vu_code_chain[];
extern u32 voice_second_vu_full_chain[];
extern u32 voice_second_vu_code_chain[];
extern u8 voice_vu_program_start[];
extern u8 voice_second_vu_program_start[];
extern u8 voice_vu_program_end[];
extern u8 voice_vu_default_coefficients_001845F0[];
extern void func_001264E0(s32);
extern void voice_submit_vif_chain(u32 *address);

/* localdecomp:start voice_load_vu_program */
/* voice_load_vu_program: Build the first voice DMA chains once. Send the program alone when
 * codeOnly is set or include the coefficient table. */
void voice_load_vu_program(s32 codeOnly) {
    s32 quadwords;

    if (voice_vu_chain_ready == 0) {
        quadwords = (voice_second_vu_program_start - voice_vu_program_start) >> 4;
        voice_vu_full_chain[1] = (u32)voice_vu_program_start;
        voice_vu_full_chain[0] |= quadwords;
        voice_vu_full_chain[4] |= 0x7E;
        voice_vu_full_chain[5] = (u32)voice_vu_default_coefficients_001845F0;
        voice_vu_full_chain[7] = 0x6C7E0080;
        voice_vu_code_chain[0] |= quadwords;
        voice_vu_code_chain[1] = (u32)voice_vu_program_start;
        func_001264E0(0);
        voice_vu_chain_ready = 1;
    }
    if (codeOnly != 0) {
        voice_submit_vif_chain(voice_vu_code_chain);
    } else {
        voice_submit_vif_chain(voice_vu_full_chain);
    }
}
/* localdecomp:end voice_load_vu_program */
/* localdecomp:start voice_load_second_vu_program */
/* voice_load_second_vu_program: Build the second voice DMA chains once. Send code alone for
 * codeOnly or include the shared coefficients. */
void voice_load_second_vu_program(s32 codeOnly) {
    s32 quadwords;

    if (voice_second_vu_chain_ready == 0) {
        quadwords = (voice_vu_program_end - voice_second_vu_program_start) >> 4;
        voice_second_vu_full_chain[1] = (u32)voice_second_vu_program_start;
        voice_second_vu_full_chain[0] |= quadwords;
        voice_second_vu_full_chain[4] |= 0x7E;
        voice_second_vu_full_chain[5] = (u32)voice_vu_default_coefficients_001845F0;
        voice_second_vu_full_chain[7] = 0x6C7E0080;
        voice_second_vu_code_chain[0] |= quadwords;
        voice_second_vu_code_chain[1] = (u32)voice_second_vu_program_start;
        func_001264E0(0);
        voice_second_vu_chain_ready = 1;
    }
    if (codeOnly != 0) {
        voice_submit_vif_chain(voice_second_vu_code_chain);
    } else {
        voice_submit_vif_chain(voice_second_vu_full_chain);
    }
}
/* localdecomp:end voice_load_second_vu_program */

extern void voice_vu_real_fft(f32 *, f32 *, s32);

/* localdecomp:start voice_vu_window_fft */
/* voice_vu_window_fft: Center count samples from src in the real and imag workspace and use VU0
 * for the transform of length two to the power supplied. */
void voice_vu_window_fft(f32 *src, s32 count, s32 power, f32 *real, f32 *imag) {
    s32 pair;
    f32 *realWrite;
    f32 *imagWrite;
    s32 quarter = count >> 2;
    s32 half = count >> 1;
    s32 size = (s32)(1U << power);

    realWrite = real + (256 - quarter);
    imagWrite = imag + (256 - quarter);
    for (pair = 0; pair < quarter; pair++) {
        *realWrite++ = *src++;
        *imagWrite++ = *src++;
    }
    realWrite = real;
    imagWrite = imag;
    for (pair = 0; pair < ((count - quarter * 2) >> 1); pair++) {
        *realWrite++ = *src++;
        *imagWrite++ = *src++;
    }
    if (count != half * 2) {
        *realWrite++ = *src;
        *imagWrite++ = 0.0f;
        pair++;
    }
    for (; pair < 256 - quarter; pair++) {
        *realWrite++ = 0.0f;
        *imagWrite++ = 0.0f;
    }
    voice_vu_real_fft(real, imag, size / 2);
}
/* localdecomp:end voice_vu_window_fft */

extern void voice_vu_complex_fft(f32 *, f32 *, s32);
extern void voice_unpack_real_spectrum(f32 *, f32 *, s32);
extern void voice_pack_real_spectrum(f32 *, f32 *, s32);
extern void voice_vu_complex_fft(f32 *, f32 *, s32);

/* localdecomp:start voice_vu_forward_fft */
/* voice_vu_forward_fft: Transform the packed real and imag arrays on VU0 and unpack the
 * length-point real spectrum. */
void voice_vu_forward_fft(f32 *real, f32 *imag, s32 length) {
    s32 half = length / 2;

    voice_vu_complex_fft(real, imag, half);
    voice_unpack_real_spectrum(real, imag, half);
}
/* localdecomp:end voice_vu_forward_fft */

/* localdecomp:start voice_vu_inverse_fft */
/* voice_vu_inverse_fft: Pack the length-point real spectrum and transform the swapped imag and
 * real arrays on VU0. */
void voice_vu_inverse_fft(f32 *real, f32 *imag, s32 length) {
    s32 half = length / 2;

    voice_pack_real_spectrum(real, imag, half);
    voice_vu_complex_fft(imag, real, half);
}
/* localdecomp:end voice_vu_inverse_fft */

extern s32 voice_set_vu_mode(u32);

/* localdecomp:start voice_select_vu_mode */
/* voice_select_vu_mode: Set the codec processing mode. Return 0 or translate an invalid mode to
 * 0x1815. */
s32 voice_select_vu_mode(s32 codec) {
    return voice_set_vu_mode(codec) ? 0x1815 : 0;
}
/* localdecomp:end voice_select_vu_mode */

#include "assert.h"

/* localdecomp:start voice_begin_mode_three */
/* voice_begin_mode_three: Assert at the mode 3 entry hook for handle. The fallback return is 0. */
s32 voice_begin_mode_three(void *handle) {
    ASSERT(0);
    return 0;
}
/* localdecomp:end voice_begin_mode_three */

/* localdecomp:start voice_end_mode_three */
/* voice_end_mode_three: Assert at the mode 3 exit hook for handle. The fallback return is 0. */
s32 voice_end_mode_three(void *handle) {
    ASSERT(0);
    return 0;
}
/* localdecomp:end voice_end_mode_three */
