#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `scene_moby_add_engine_glow`: phase step 0.0802851543f -> 0.0669042915f (60
 * Hz).
 */
/* localdecomp:start func_U_003BDC00 */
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

/*
 * Pulses the color of a scene's ship, moves the glow's position to its engine and queues the draw
 * callback of the glow.
 */
void scene_engine_glow_add_us(struct Moby *p) {
    vu0_q v;
    s32 k;
    s32 m;
    f32 f;
    p->mode_flags |= 0x10;
    moby_pulse_color_us(p, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    k = p->oclass;
    if (k == 10) m = 1; else { s32 e = k ^ 0x259; m = e ? 0 : 8; }
    moby_point_position(p, m, &v);
    f = ((f32 (*)(f32, f32))angle_add)(engine_glow_pulse_phase_us, DEG_TO_RAD(230.0f) * NTSC_FRAME_TIME);
    engine_glow_pulse_phase_us = f;
    f = (fast_sin(f) * 0.5f + 0.5f) * 13.0f;
    *(vu0_q *)engine_glow_position_us = v;
    D_U_001DA334 = 0.04f;
    D_U_001DA338 = 0.07f;
    engine_glow_color_us = (((s32)f + 0x17) << 24) | 0xC0;
    front_draw_callback_add(scene_engine_glow_draw, (s32)p);
}
/* localdecomp:end func_U_003BDC00 */
