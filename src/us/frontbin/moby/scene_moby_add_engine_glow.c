#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `scene_moby_add_engine_glow`: angle step 0.0802851543 -> 0.0669042915 (PAL's
 * step / 1.2).
 */
/* localdecomp:start func_U_003B8440 */
extern s32 D_U_001DA320[2];
extern f32 D_U_001DA33C;
extern s32 D_U_001DA330;
extern f32 D_U_001DA334;
extern f32 D_U_001DA338;
extern void moby_point_position(void *, s32, void *);
extern void angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void front_draw_callback_add(void (*)(), s32);
extern void scene_engine_glow_draw(void);
extern void front_moby_pulse_color_us(void *, s32, s32, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_U_001DA33C, 4");
__asm__(".extern D_U_001DA330, 4");
/* Adds the glow effect to a scene moby (probably a ship's engine): pulses its color, finds the
   world position of one of its joints (chosen by class), and queues a glow sprite there whose
   opacity oscillates. */
void scene_moby_add_engine_glow_us(struct Moby *p) {
    vu0_q v;
    s32 k;
    s32 m;
    f32 f;
    p->mode_flags |= 0x10;
    front_moby_pulse_color_us(p, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    k = p->oclass;
    if (k == 10) m = 1; else { s32 e = k ^ 0x259; m = e ? 0 : 8; }
    moby_point_position(p, m, &v);
    f = ((f32 (*)(f32, f32))angle_add)(D_U_001DA33C, DEG_TO_RAD(230.0f) * NTSC_FRAME_TIME);
    D_U_001DA33C = f;
    f = (fast_sin(f) * 0.5f + 0.5f) * 13.0f;
    *(vu0_q *)D_U_001DA320 = v;
    D_U_001DA334 = 0.04f;
    D_U_001DA338 = 0.07f;
    D_U_001DA330 = (((s32)f + 0x17) << 24) | 0xC0;
    front_draw_callback_add(scene_engine_glow_draw, (s32)p);
}
/* localdecomp:end func_U_003B8440 */
