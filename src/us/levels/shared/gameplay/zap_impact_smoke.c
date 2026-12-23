#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003BDFA8 (src/levels/shared/L05_003BD448.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BC008 */
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern vu0_v4 hero_gravity_down_us;
extern vu0_v4 D_L05_001E2700_003BC008;

void zap_impact_smoke(vu0_v4 *pos) {
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 c;
    u8 *r;
    u8 *t;
    s32 i;
    s32 k;
    f32 sz;

    vec_sub_ab(&d, &D_L05_001E2700_003BC008, pos);
    for (i = 0; i < 20; i++) {
        func_003886E8(&a, &hero_gravity_down_us, -(func_0037E250(0.2f, 3.0f) * 0.0166666675f));
        k = (s32)rand_range_signed(1.0f, 2.0f);
        sz = func_0037E250(0.3f, 0.75f) * 210000.0f;
        c.x = pos->x + rand_range_signed(0.0f, 0.2f);
        c.y = pos->y + rand_range_signed(0.0f, 0.2f);
        c.z = pos->z + rand_range_signed(0.0f, 0.2f);
        r = particle_spawn_smoke_us(&c, 0.0f, 1.0f, 1.01f, sz, k, &a, 0x7F202020, 0);
        if (r != 0) {
            *(s16 *)(r + 0xA) = 0x5a;
            t = r + 0x20;
            r[0x3] = 0x44;
            r[0x9] = 0x44;
            *(f32 *)(t + 0x1C) = 5.0f;
            *(s32 *)(t + 0x4) = 3;
            t[0xA] = 0x30;
            t[0xB] = r[0xA];
        }
    }
}
/* localdecomp:end func_L05_003BC008 */
