#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003BDCF0 (src/boot_elf/text/3BDCF0.c): phase step 0.0802851543f -> 0.0669042915f (60 Hz) */
/* localdecomp:start func_U_003BDC00 */
typedef int u128_3BDC00 __attribute__((mode(TI)));
extern s32 engine_glow_position_us[2];
extern f32 engine_glow_pulse_phase_us;
extern s32 engine_glow_color_us;
extern f32 D_U_001DA334;
extern f32 D_U_001DA338;
extern void moby_point_position(void *, s32, void *);
extern void angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void front_draw_callback_add(void (*)(), s32);
extern void scene_engine_glow_draw(void);
__asm__(".extern D_U_001DA33C, 4");
__asm__(".extern D_U_001DA330, 4");
extern void moby_pulse_color_us(void *, s32, s32, s32, s32, s32, s32, s32, s32);
void scene_engine_glow_add_us(u8 *p) {
    u128_3BDC00 v;
    s32 k;
    s32 m;
    f32 f;
    *(u16 *)(p + 0x34) |= 0x10;
    moby_pulse_color_us(p, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    k = *(s16 *)(p + 0xAA);
    if (k == 10) m = 1; else { s32 e = k ^ 0x259; m = e ? 0 : 8; }
    moby_point_position(p, m, &v);
    f = ((f32 (*)(f32, f32))angle_add)(engine_glow_pulse_phase_us, 0.0669042915f);
    engine_glow_pulse_phase_us = f;
    f = (fast_sin(f) * 0.5f + 0.5f) * 13.0f;
    *(u128_3BDC00 *)engine_glow_position_us = v;
    D_U_001DA334 = 0.04f;
    D_U_001DA338 = 0.07f;
    engine_glow_color_us = (((s32)f + 0x17) << 24) | 0xC0;
    front_draw_callback_add(scene_engine_glow_draw, (s32)p);
}
/* localdecomp:end func_U_003BDC00 */
