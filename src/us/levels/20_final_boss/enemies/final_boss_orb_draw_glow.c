#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L20_003CFBF0 (src/levels/20_final_boss/L20_003CFBF0.c) */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003CE198 */
extern f32 final_boss_walk_accel_state17;
__asm__(".extern D_L20_001DEBD0, 4");
extern s32 orb_glow_color_a_us;
__asm__(".extern D_L20_001DEBC8, 4");
extern s32 orb_glow_color_b_us;
__asm__(".extern D_L20_001DEBCC, 4");
extern f32 orb_glow_pulse_rate_min_us;
__asm__(".extern D_L20_001DEBD4, 4");
extern f32 orb_glow_pulse_rate_max_us;
__asm__(".extern D_L20_001DEBD8, 4");
extern f32 orb_short_beam_width_us;
__asm__(".extern D_L20_001DEBDC, 4");
extern u32 orb_short_beam_color_a_us;
__asm__(".extern D_L20_001DEBE0, 4");
extern u32 orb_short_beam_color_b_us;
__asm__(".extern D_L20_001DEBE4, 4");
extern u8 D_L20_001E2E00_003CE198[];
extern s32 func_003894A0(s32, s32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_003D3FA0(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void func_00389158(void *, void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_0037E250(f32, f32);

void final_boss_orb_draw_glow(u8 *a0) {
    f32 d[4] __attribute__((aligned(16)));
    f32 e[4] __attribute__((aligned(16)));
    f32 g[4] __attribute__((aligned(16)));
    u8 *p;
    s32 col;
    s32 i;
    f32 nb;
    f32 pf;
    p = *(u8 **)(a0 + 0x68);
    col = func_003894A0(orb_glow_color_a_us, orb_glow_color_b_us, func_00388978(final_boss_walk_accel_state17) * 0.5f + 0.5f);
    nb = func_00389380(final_boss_walk_accel_state17, func_0037E250(orb_glow_pulse_rate_min_us, orb_glow_pulse_rate_max_us) * 0.017453292f * 0.0166666675f);
    pf = *(f32 *)p;
    final_boss_walk_accel_state17 = nb;
    func_003D3FA0(a0 + 0x10, 0x43, col, 1, 2.25f, -0.1f, pf);
    func_003D3FA0(a0 + 0x10, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -*(f32 *)(p + 4));
    func_003D3FA0(a0 + 0x10, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -*(f32 *)p);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(d, D_L20_001E2E00_003CE198, a0 + 0x10);
        func_00389158(p + 0xC50 + i * 0x10, p + 0xC50 + i * 0x10, d, *(f32 *)(p + 0xD10 + i * 4));
        *(f32 *)(p + 0x2C) = *(f32 *)(p + 0x2C) + 0.03f;
        if (*(f32 *)(p + 0x2C) > 2.5f) {
            *(f32 *)(p + 0x2C) = 2.5f;
        }
        func_00388830(p + 0xC50 + i * 0x10, p + 0xC50 + i * 0x10, *(f32 *)(p + 0x2C));
        vec_add_ab(e, p + 0xC50 + i * 0x10, a0 + 0x10);
        *(u128_t *)g = *(u128_t *)(a0 + 0x10);
        fx_beam((u128_t *)e, (u128_t *)g, 0x12, 1, orb_short_beam_color_a_us, orb_short_beam_color_a_us, orb_short_beam_color_b_us, orb_short_beam_color_b_us, orb_short_beam_width_us, 3.0f, *(f32 *)(p + 0xD40));
    }
    *(f32 *)(p + 0xD40) = *(f32 *)(p + 0xD40) - func_0037E250(0.025f, 0.035f);
    if (*(f32 *)(p + 0xD40) <= -8.0f) {
        *(f32 *)(p + 0xD40) = *(f32 *)(p + 0xD40) + 8.0f;
    }
}
/* localdecomp:end func_L20_003CE198 */
