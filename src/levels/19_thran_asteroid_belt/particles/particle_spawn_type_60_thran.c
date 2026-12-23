#include "common.h"

/* localdecomp:start func_L19_00465AD0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *D_L19_0021F058[];
extern f32 D_L19_001D7EB8;
extern f32 D_L19_001D7EBC;
__asm__(".extern D_L19_001D7EBC, 4");
extern f32 D_L19_001D7EC0;
__asm__(".extern D_L19_001D7EC0, 4");
extern u8 *func_L01_004618E0(s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);

/* Spawns a particle of type 0x60 at position with the given velocity, a random size and roll,
   and a lifetime of life frames scaled by 5/6. Returns the particle, or 0 when none is free. */
u8 *func_L19_00465AD0(void *position, void *velocity, s32 life) {
    u8 *particle = func_L01_004618E0(0x60);
    u8 *data;
    f32 rate_base;
    s32 v;
    if (particle != 0) {
        particle[9] = 0x42;
        particle[3] = 0x44;
        particle[1] = 0;
        data = particle + 0x20;
        particle[2] = *D_L19_0021F058[0];
        *(f32 *)(particle + 0xC) = func_003824E0(D_L19_001D7EB8, D_L19_001D7EBC) * 0.5f * 210000.0f;
        particle[8] = func_00382468(0xFF);
        *(s32 *)(particle + 4) = 0x40808080;
        *(s16 *)(particle + 0xA) = (life * 5 + 2) / 6;
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        *(u128_t *)(particle + 0x20) = *(u128_t *)velocity;
        *(s32 *)(data + 0xC) = 0;
        *(f32 *)(data + 0x18) = *(f32 *)(particle + 0xC) + *(f32 *)(particle + 0xC);
        v = func_00382498(0, 3);
        rate_base = D_L19_001D7EC0;
        *(s32 *)(data + 0x14) = v;
        *(s32 *)(data + 0x10) = ((life / 2) * 5 + 2) / 6;
        *(f32 *)(data + 0x1C) = func_003824E0(rate_base, rate_base + 2.0f) * 0.00040000002f;
    }
    return particle;
}
/* localdecomp:end func_L19_00465AD0 */
