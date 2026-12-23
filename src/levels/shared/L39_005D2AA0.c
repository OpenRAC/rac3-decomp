#include "common.h"

/* localdecomp:start func_L39_005D2AA0 */
#include "vu0.h"
extern s32 D_L39_0024112C;
extern vu0_v4 D_L39_0024DCC0;
extern void func_L39_005FFB48(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CB00(void *);
extern void func_003CD250(s32);

/* Updates a type 99 particle: damps and pulls its velocity, wobbles it every tenth tick, and
   fades it over the last part of its life, in dark or light gray depending on the fade length.
   Frees it when its lifetime ends. */
void func_L39_005D2AA0(u8 *particle) {
    u8 *data = particle + 0x20;
    vu0_v4 wobble;
    f32 phase;
    f32 strength;

    func_L39_005FFB48(particle + 0x10, particle + 0x10);
    func_0038CE20(data, data, 0.9f);
    *(f32 *)(data + 8) -= *(f32 *)(data + 0xC);
    vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
    if (D_L39_0024112C % 10 == 0) {
        phase = func_0038DAB8(*(f32 *)(data + 0x1C), 1.0f);
        *(f32 *)(data + 0x1C) = phase;
        strength = func_0038D0B0(phase) * 0.0075f;
        func_0038CF68(&wobble, &D_L39_0024DCC0, strength);
        vec_add_ab(particle + 0x20, particle + 0x20, &wobble);
    }
    if (*(s16 *)(data + 0x14) >= 160) {
        if (*(s16 *)(particle + 0xA) < *(s16 *)(data + 0x14)) {
            *(u32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(data + 0x14) * 128.0f) << 24) | 0x353535;
        } else {
            *(u32 *)(particle + 4) = 0x9F353535;
        }
    } else {
        if (*(s16 *)(particle + 0xA) < *(s16 *)(data + 0x14)) {
            *(u32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(data + 0x14) * 64.0f) << 24) | 0x909090;
        } else {
            *(u32 *)(particle + 4) = 0x40909090;
        }
    }
    particle[8] += data[0x16];
    if (func_0038CB00(particle + 0xA)) {
        func_003CD250((s32)particle);
    }
}
/* localdecomp:end func_L39_005D2AA0 */
