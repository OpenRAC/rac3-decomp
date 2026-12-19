#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0018BE50(f32 *, f32 *);
extern void func_0018BEE8(const f32 *, f32, f32 *);
extern void func_0018C008(f32 *, s16, s16, f32 *, f32);
/* --- end of declarations from other files --- */

/* Ps2EeAs needs the compiler-reported small-data sizes before first use. */
__asm__(".extern D_002409D8, 24");
__asm__(".extern D_002409F0, 24");
__asm__(".extern D_00240A08, 32");
__asm__(".extern D_00240A28, 32");
__asm__(".extern D_00240A48, 32");
__asm__(".extern D_00240A68, 32");
__asm__(".extern D_00240A88, 32");
__asm__(".extern D_00240AB8, 8");

/* localdecomp:start func_0018BE50 */
void func_0018BE50(f32 *reflection, f32 *coeff)
{
    f32 scratch[13];
    f32 *other = scratch;
    f32 *previous;
    s32 i;
    s32 j;

    coeff[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        f32 k = reflection[i];
        s32 m;

        previous = coeff;
        coeff = other;
        other = previous;
        coeff[i + 1] = -k;
        for (j = 1, m = i; j <= i; j++, m--) {
            coeff[j] = other[j] - k * other[m];
        }
    }
}
/* localdecomp:end func_0018BE50 */

extern const f32 *D_002407A8;

/* localdecomp:start func_0018BEE8 */
void func_0018BEE8(const f32 *coeff, f32 gain, f32 *out)
{
    s32 order = 12;
    s32 i;
    s32 j;
    f32 sum;

    out[0] = gain;
    for (i = 1; i <= order; i++) {
        sum = -(f32)i * coeff[i];
        for (j = 1; j < i; j++) {
            sum -= coeff[j] * out[i - j];
        }
        out[i] = sum;
    }
    for (; i < 44; i++) {
        sum = 0.0f;
        for (j = 1; j <= 12; j++) {
            sum -= coeff[j] * out[i - j];
        }
        out[i] = sum;
    }
    for (i = 1; i < 44; i++) {
        out[i] = D_002407A8[i] * out[i];
    }
}
/* localdecomp:end func_0018BEE8 */

/* localdecomp:start func_0018C008 */
void func_0018C008(f32 *bins, s16 offset, s16 start, f32 *work, f32 scale)
{
    f32 sum = 0.0f;
    f32 shifted = 0.0f;
    f32 correction;
    s32 i;

    if (scale == 1.0f && !offset && !start) {
        return;
    }
    for (i = 0; i < 65; i++) {
        if (i >= start) {
            s32 index = (s32)(i * scale) + offset;
            work[i] = bins[index];
            if (index <= 64) {
                work[i] = bins[index];
            } else {
                work[i] = bins[64];
            }
        } else {
            work[i] = bins[i];
        }
        sum += bins[i];
        shifted += work[i];
    }
    correction = (sum - shifted) / 65.0f;
    for (i = 0; i < 65; i++) {
        bins[i] = work[i] + correction;
    }
}
/* localdecomp:end func_0018C008 */

/* localdecomp:start func_0018C108 */
void func_0018C108(BitStream *stream, u8 *out, s32 width)
{
    s32 mask = (1 << width) - 1;
    u16 *pos = stream->read;
    u8 *bit = stream->readBit;
    s32 shift = *bit;
    u8 *data = stream->bytes + *pos;
    u16 size = stream->size;

    s32 total = shift + width;
    if (total >> 3) {
        s32 rest = 8 - shift;
        *out = *data++ >> shift;
        if (++*pos >= size) {
            *pos = 0;
            data = stream->bytes;
        }
        *out |= (*data & (mask >> rest)) << rest;
        total -= 8;
    } else {
        *out = (*data >> shift) & mask;
        if (total == 8) {
            total = 0;
            if (++*pos >= size) {
                *pos = 0;
            }
        }
    }
    *bit = total;
}
/* localdecomp:end func_0018C108 */

extern s32 D_0024078C;
extern const f32 D_002407B4;
extern f32 *D_002407A4;
extern f32 *D_002407A0;
extern void *func_00184F30(void *, s32, s32);
extern void func_001848F8(f32 *, f32 *, s32);
extern void func_00183EE8(f32 *, f32 *, s32);

/* localdecomp:start func_0018C1E0 */
void func_0018C1E0(f32 stepA, s32 countA, f32 stepB, s32 countB, f32 stepC, s32 countC,
                   s32 length, s16 *output, VoiceSynth *a, VoiceSynth *b, VoiceSynth *c)
{
    f32 *real = (f32 *)0x700037D0;
    f32 *imag = (f32 *)0x70003BE0;
    f32 *phaseA = a->phases;
    f32 *levelA = a->levels;
    f32 *phaseB = b->phases;
    f32 *levelB = b->levels;
    f32 *phaseC = c->phases;
    f32 *levelC = c->levels;
    f32 *history;
    f32 volumeA;
    f32 volumeB;
    f32 volumeC;
    f32 pos = stepA;
    f32 oldWeight;
    f32 newWeight;
    f32 increment;
    f32 *pr;
    f32 *pi;
    f32 sample;
    s32 i;
    s32 j;
    s32 bin;
    s32 angle;
    f32 amplitude;

    volumeA = a->volume * 0.5f;
    history = a->work;
    volumeB = b->volume * 0.5f;
    volumeC = c->volume * 0.5f;
    length >>= 1;
    func_00184F30(real, 0, 257 * sizeof(f32));
    func_00184F30(imag, 0, 257 * sizeof(f32));
    for (i = 0; i < countA; i++) {
        bin = (s32)(pos + 0.5f);
        amplitude = levelA[i] * volumeA;
        angle = (s32)(phaseA[i] * D_002407B4 + 0.5f);
        angle &= 255;

        real[bin] = amplitude * D_002407A4[angle];
        imag[bin] = amplitude * D_002407A0[angle];
        pos += stepA;
    }
    pos = stepB;
    for (i = 0; i < countB; i++) {
        bin = (s32)(pos + 0.5f);
        amplitude = levelB[i] * volumeB;
        angle = (s32)(phaseB[i] * D_002407B4 + 0.5f);
        angle &= 255;

        real[bin] += amplitude * D_002407A4[angle];
        imag[bin] += amplitude * D_002407A0[angle];
        pos += stepB;
    }
    pos = stepC;
    for (i = 0; i < countC; i++) {
        bin = (s32)(pos + 0.5f);
        amplitude = levelC[i] * volumeC;
        angle = (s32)(phaseC[i] * D_002407B4 + 0.5f);
        angle &= 255;

        real[bin] += amplitude * D_002407A4[angle];
        imag[bin] += amplitude * D_002407A0[angle];
        pos += stepC;
    }
    if (D_0024078C > 0) {
        func_001848F8(real, imag, 512);
    } else {
        func_00183EE8(real, imag, 512);
    }

    increment = length > 0 ? 1.0f / length : 0.0f;
    pr = (f32 *)0x70003B30;
    pi = (f32 *)0x70003F40;
    newWeight = 0.0f;
    oldWeight = 1.0f;
    j = 40;
    do {
        sample = *output * oldWeight + *pr++ * newWeight;
        *output = (s16)(sample + 0.5f);
        output++;
        newWeight += increment;
        oldWeight -= increment;
        sample = *output * oldWeight + *pi++ * newWeight;
        *output = (s16)(sample + 0.5f);
        output++;
        newWeight += increment;
        oldWeight -= increment;
    } while (--j > 0);
    pr = (f32 *)0x700037D0;
    pi = (f32 *)0x70003BE0;
    for (j = 0; j < 40; j++) {
        *history++ = *pr++;
        *history++ = *pi++;
    }
}
/* localdecomp:end func_0018C1E0 */

extern const f32 D_001C0730[];
extern const f32 D_001C0760[];
extern const f32 *D_002409D8[6];
extern const f32 *D_002409F0[6];
extern Codebook D_00240A08;
extern Codebook D_00240A28;
extern Codebook D_00240A48;
extern Codebook D_00240A68;
extern Codebook D_00240A88;
extern SimpleBook *D_00240AB8[2];
extern void func_0018C8E8(Codebook **, s32, s32 *, f32 *);

/* localdecomp:start func_0018C698 */
void func_0018C698(s32 *indices, f32 *dst, s32 count, f32 *work, f32 strength)
{
    struct {
        Codebook *books[4];
        s32 base;
    } ctx;
    f32 *values = work + 80;
    f32 *prediction = work + 92;
    const f32 *mean;
    const f32 **matrices;
    s32 i;
    s32 j;
    s32 k;
    s32 *offset;

    if (strength > 0.8f) {
        mean = D_001C0730;
        matrices = D_002409D8;
        ctx.books[0] = &D_00240A08;
    } else {
        ctx.books[0] = &D_00240A28;
        mean = D_001C0760;
        matrices = D_002409F0;
    }
    ctx.books[1] = &D_00240A48;
    ctx.books[2] = &D_00240A68;
    ctx.books[3] = &D_00240A88;
    ctx.base = 0;
    i = 0;
    offset = &ctx.base;
    for (; i < 6; i++) {
        if (i < 4) {
            func_0018C8E8(ctx.books, i, indices + ctx.base, values + ctx.base);
        } else {
            const f32 *pair = D_00240AB8[i - 4]->table + 2 * indices[ctx.base];
            values[ctx.base] = pair[0];
            values[ctx.base + 1] = pair[1];
        }
        for (j = 0; j < 2; j++) {
            const f32 *row = matrices[i] + j * (*offset);
            f32 sum = 0.0f;
            for (k = 0; k < (*offset); k++) {
                sum += row[k] * values[k];
            }
            prediction[j] = sum;
        }
        values[(*offset)++] += prediction[0];
        values[(*offset)++] += prediction[1];
    }
    for (i = 0; i < count; i++) {
        dst[i] = values[i] + mean[i];
    }
}
/* localdecomp:end func_0018C698 */
