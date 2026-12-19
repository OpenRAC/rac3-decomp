#include "structs/mp_voice_encoder.h"
#include "structs/mp_voice_vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const f32 D_002407B4;
extern const f32 *D_0024079C;
extern const u8 D_00000000[];
extern const u8 D_000007B0[];
extern void *func_00184F30(void *, s32, s32);
extern void func_0018BE50(f32 *, f32 *);
extern void func_0018BEE8(const f32 *, f32, f32 *);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);
extern void func_00183F50(f32 *, f32 *, s32);
extern void func_00184CA8(f32 *, f32 *, f32);
extern void func_0018C008(f32 *, s16, s16, f32 *, f32);

/* localdecomp:start func_0018BC50 */
void func_0018BC50(f32 gain, f32 *src, f32 *work, f32 scale, s16 offset, s16 start,
                   s32 reserved0, s32 reserved1)
{
    f32 *levels;
    f32 *phases;
    f32 *reflection;
    f32 *coeff;
    f32 *real = (f32 *)0x700037D0;
    f32 *imag = (f32 *)0x700038E0;
    s32 i;

    func_00184F30(work, 0, 0x90C);
    levels = work + 514;
    phases = work + 579;
    reflection = work;
    i = 12;
    do {
        u8 index = (u8)(*src++ * D_002407B4 + 0.5f);
        *reflection++ = D_0024079C[index];
    } while (--i);
    reflection = work;
    coeff = reflection + 56;
    func_0018BE50(reflection, coeff);
    work = reflection + 12;
    func_0018BEE8(coeff, gain, work);
    func_00184FF8((void *)0x11004000, work, 44 * sizeof(f32));
    runVoiceMicroprogram(((s32)D_000007B0 - (s32)D_00000000) >> 3);
    func_00185108(real, (void *)0x11004000, 256);
    func_00185108(imag, (void *)0x11004400, 256);
    func_00183F50(real, imag, 64);
    func_00184CA8(real, reflection, gain);
    func_0018C008(real, offset, start, reflection, scale);
    func_00184FF8(levels, real, 65 * sizeof(f32));
    func_00184FF8(phases, imag, 65 * sizeof(f32));
}
/* localdecomp:end func_0018BC50 */
