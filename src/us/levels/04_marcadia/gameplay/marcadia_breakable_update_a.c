#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003EBDB8 (src/levels/04_marcadia/L04_003EBDB8.c) */
#include "vu0.h"

/* localdecomp:start func_L04_003E9C70 */
typedef int u128_t_3EBDB8 __attribute__((mode(TI)));
extern u8 D_L04_001D66B0_003E9C70[8];
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_003BD360(void *);

/* When `damage_queue_get` reports a hit, plays a sound, bursts func_L01_0044ED60 (probably
 * crate_debris_spawn) pieces and an effect particle burst, drops bolts via func_L01_0044EBF8
 * (probably bolts_drop_level) and removes the moby (a breakable crate). */
void marcadia_breakable_update_a_us(u8 *a0) {
    vu0_v4 b;
    vu0_v4 a;
    f32 t;
    u8 *e;

    if (damage_queue_get(a0, -1, 0) != 0) {
        func_0039FE80(0, 0, a0);
        func_L01_0044ED60(a0, 0x7FF, D_L04_001D66B0_003E9C70, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        e = moby_spawn_at_moby(a0, 0x1CC9, 0);
        if (e != 0) {
            *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
        }
        t = *(f32 *)(a0 + 0x2C) / 0.14969000f;
        *(u128_t_3EBDB8 *)&a = 0;
        a.z = t + t;
        b = a;
        *(u128_t_3EBDB8 *)&a = 0;
        a.z = -0.116666675f;
        moby_particle_spray_us(a0, &b, 0.1f, &a, 0x50, 3, 0.15f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&b, &b, a0 + 0x10);
        func_L01_0032FE90(&b, 0, 0, 0, 0, 2, 5, 0, t, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_0044EBF8(a0, 1, 0.0f);
        func_003BD360(a0);
    }
}
/* localdecomp:end func_L04_003E9C70 */
