#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L32_003A0BB8 */
__asm__(".extern D_L32_001DE6D4, 4");
__asm__(".extern D_L32_001DE6C8, 4");
extern f32 D_L32_001DE6D4;
extern f32 D_L32_001DE6C8;
void func_L32_003A25B0(void *, f32, f32);
void func_L32_003A2508(void *, s32, f32);
void func_L32_003A14C8(void *, s32);

/* Ring state that holds the six orbiters at full spin and radius. Once an attack is requested
   (pvars +0x228) it switches to ring state 1. */
void func_L32_003A0BB8(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    func_L32_003A25B0(moby, D_L32_001DE6D4, D_L32_001DE6C8);
    func_L32_003A2508(moby, 0, 0.0f);
    if (pvars[0x228] != 0) {
        func_L32_003A14C8(moby, 1);
    }
}
/* localdecomp:end func_L32_003A0BB8 */

/* localdecomp:start func_L32_003A0C18 */
/* func_L32_003A0C18: the file is @ps2as; the gp-relative scalars carry `.extern X, 4` hints (Ps2EeAs
   only uses $gp for a symbol whose size it already knows), D_L32_001E2280/D_L32_001E22A0 are declared
   8 bytes (retail's adjacent lui/addiu `la`), and *(s32 *)(c + 0x68) is read before the null tests. */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_L32_001DE75C, 4");
__asm__(".extern D_L32_001DE734, 4");
__asm__(".extern D_L32_001DE73C_003A0C18, 4");
__asm__(".extern D_L32_001DE738, 4");
__asm__(".extern D_L32_001DE744, 4");
__asm__(".extern D_L32_001DE740_003A0C18, 4");
__asm__(".extern D_L32_001DE74C, 4");
__asm__(".extern D_L32_001DE770, 4");
__asm__(".extern D_L32_001DE754, 4");
__asm__(".extern D_L32_001DE750, 4");
__asm__(".extern D_L32_001DE758, 4");
__asm__(".extern D_L32_001DE774, 4");
__asm__(".extern D_L32_001DE778, 4");
__asm__(".extern D_L32_001DE748, 4");

extern u8 D_L32_001E2280[8];
extern u8 D_L32_001E22A0[8];
extern u8 *D_L32_0021FAF8[];
extern f32 D_L32_001DE75C; extern s32 D_L32_001DE734; extern s32 D_L32_001DE73C_003A0C18; extern s32 D_L32_001DE738;
extern s32 D_L32_001DE744; extern s32 D_L32_001DE740_003A0C18; extern u8 D_L32_001DE74C; extern s32 D_L32_001DE770;
extern f32 D_L32_001DE754; extern f32 D_L32_001DE750; extern f32 D_L32_001DE758; extern f32 D_L32_001DE774;
extern f32 D_L32_001DE778; extern f32 D_L32_001DE748;
void func_L30_0034C958(void *, f32);
s32 func_0038DBD8(f32, s32, s32);
f32 func_003824E0(f32, f32);
f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
f32 func_003C4088(f32, f32, f32);

/* Particle update for one of the ring boss's emitters. On the first frame (params +9 bit 0) it
   places the particle and picks its color; every frame it then raises it from that start point
   by an amount that depends on its age, and shrinks it as it ages. */
void func_L32_003A0C18(u8 *particle, u8 *params) {
    if (params != 0) {
        u8 *owner = *(u8 **)params;
        u8 *emitter = D_L32_001E2280;
        s32 owner_pvars = *(s32 *)(owner + 0x68);
        if (owner != 0 && owner_pvars != 0 && emitter != 0) {
            f32 age_curve, rise;
            if (params[9] & 1) {
                *(u128_t *)(particle + 0x20) = *(u128_t *)D_L32_001E22A0;
                do {
                    func_L30_0034C958(particle + 0x20, D_L32_001DE75C);
                    *(s32 *)(particle + 0xC) = D_L32_001DE734;
                    {
                        u16 h = *(u16 *)(params + 0xA);
                        f32 t = (f32)((h & 0xFF0) >> 4) * 0.00390625f;
                        s32 x, y;
                        if (h & 1) { x = D_L32_001DE73C_003A0C18; y = D_L32_001DE738; }
                        else { x = D_L32_001DE744; y = D_L32_001DE740_003A0C18; }
                        *(s32 *)(particle + 4) = func_0038DBD8(t, x, y);
                    }
                    particle[3] = D_L32_001DE74C;
                } while (0);
                if (func_003824E0(0.0f, 1.0f) < 0.5f) {
                    particle[2] = D_L32_0021FAF8[0][D_L32_001DE770];
                }
            }
            age_curve = func_L03_0034B440(1, 0, 0, (f32)*(s16 *)(particle + 0xA), (f32)(params[8] << 2), 1.0f);
            *(u128_t *)(particle + 0x10) = *(u128_t *)(particle + 0x20);
            rise = func_003C4088(D_L32_001DE754, D_L32_001DE750, (f32)(*(u16 *)(params + 0xA) >> 8) * 0.00390625f);
            rise *= func_003C4088(1.0f, D_L32_001DE758, age_curve);
            {
                f32 g = D_L32_001DE774;
                f32 g2 = D_L32_001DE778;
                f32 r;
                *(f32 *)(particle + 0x18) += rise;
                r = func_003C4088(g, g2, (f32)params[0xA] * 0.00390625f);
                *(f32 *)(particle + 0x2C) = D_L32_001DE748;
                *(f32 *)(particle + 0x1C) = r * (1.0f - age_curve);
            }
        }
    }
}
/* localdecomp:end func_L32_003A0C18 */
