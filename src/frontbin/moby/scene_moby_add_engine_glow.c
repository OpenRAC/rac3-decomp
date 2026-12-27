#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/scene_moby_add_engine_glow.h"
#include "structs/moby.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


extern f32 fast_sin(f32);
extern s32 engine_glow_sprite_position[2];
extern f32 engine_glow_pulse_phase;
extern s32 engine_glow_sprite_color;
extern f32 engine_glow_sprite_size;
extern f32 engine_glow_sprite_camera_offset;
extern void moby_point_position(void *, s32, void *);
extern void angle_add(f32, f32);
extern void front_draw_callback_add(void (*)(), s32);
extern void scene_engine_glow_draw(void);
/* localdecomp:start func_003BD938 */
__asm__(".extern D_001DA2BC, 4");
__asm__(".extern D_001DA2B0_003BD938, 4");
extern void moby_pulse_color(void *, s32, s32, s32, s32, s32, s32, s32, s32);
/* Adds the glow effect to a scene moby (probably a ship's engine): pulses its color, finds the
   world position of one of its joints (chosen by class), and queues a glow sprite there whose
   opacity oscillates. */
void scene_moby_add_engine_glow(struct Moby *moby) {
    vu0_q joint_pos;
    s32 class_id;
    s32 joint;
    f32 phase;
    moby->mode_flags |= 0x10;
    moby_pulse_color(moby, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    class_id = moby->oclass;
    if (class_id == 10) joint = 1; else { s32 e = class_id ^ 0x259; joint = e ? 0 : 8; }
    moby_point_position(moby, joint, &joint_pos);
    phase = ((f32 (*)(f32, f32))angle_add)(engine_glow_pulse_phase, 0.0802851543f);
    engine_glow_pulse_phase = phase;
    phase = (fast_sin(phase) * 0.5f + 0.5f) * 13.0f;
    *(vu0_q *)engine_glow_sprite_position = joint_pos;
    engine_glow_sprite_size = 0.04f;
    engine_glow_sprite_camera_offset = 0.07f;
    engine_glow_sprite_color = (((s32)phase + 0x17) << 24) | 0xC0;
    front_draw_callback_add(scene_engine_glow_draw, (s32)moby);
}
/* localdecomp:end func_003BD938 */
