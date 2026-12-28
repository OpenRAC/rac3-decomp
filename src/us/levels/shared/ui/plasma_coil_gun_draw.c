#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_ui.h"
extern struct PlasmaCoilArcOscillators plasma_coil_arc_oscillators_us[4];
extern f32 plasma_coil_idle_charge_us;
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(f32 *, f32 *, f32);
extern void plasma_coil_gun_draw_us(struct PlasmaCoilRecord *);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);


/* localdecomp:start func_L01_00315FA8 */
extern vu0_v4 plasma_coil_glow_offsets_us[];
extern vu0_v4 plasma_coil_arc_center_us __attribute__((section(".sdata")));
extern f32 plasma_coil_glow_angle_a_us;
__asm__(".extern D_L01_001DC7FC, 4");
extern f32 D_L01_001DC800_00315FA8;
__asm__(".extern D_L01_001DC800_00315FA8, 4");
__asm__(".extern D_L01_001DC7E4, 4");
typedef struct {
    u8 pad0[0x10];
    f32 charge;
} Vars;
extern void random_point_near_us(s32, unsigned long);
extern void func_L01_00445208_00315FA8(void *, void *, s32 *, f32, f32, f32);
extern s32 random_next_us(void);
extern f32 angle_add_us(f32, f32);
extern void moby_pose_chain_us(struct PlasmaCoilRecord *, s32, s32 *, void *);
void wobble_oscillators_update(s32 a0, f32 *e, s32 n);
void plasma_coil_arc_draw(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void plasma_coil_arc_plane_normal(struct PlasmaCoilRecord *object, vu0_v4 *center, f32 *out, f32 scale);
void plasma_coil_glow(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void moby_joint_offset_position(struct PlasmaCoilRecord *obj, s32 a1, f32 *out, void *offs);
void plasma_coil_sparkles_us(vu0_v4 *position, s32 count, f32 scale);

/* Draws the Plasma Coil gun's effects each frame it is out: glows at five points of the gun, arcs
   from them to a central point and out from it, occasional sparkles. Glow size and arc reach grow
   with the weapon's charge. */
void plasma_coil_gun_draw_us(struct PlasmaCoilRecord *obj) {
    extern void vec4_transform_us(void *, void *, void *);
    extern void vec3_cross_us(void *, void *, void *);
    Vars *vars;
    vu0_v4 q[5];
    vu0_v4 o[5];
    vu0_v4 mat[4];
    vu0_v4 vE0, vF0, v100, v110;
    s32 a120;
    s32 a124;
    s32 i;

#ifdef VERSION_ASIA
    if (obj == 0 || obj->unk_20[0] >= 0xFD || obj->unk_68 == 0) return;
#endif
    random_point_near_us(0x47, 0x53001);
    vars = obj->unk_68;
    wobble_oscillators_update((s32)obj, (f32 *)plasma_coil_arc_oscillators_us, 4);
    a120 = 0;
    moby_pose_chain_us(obj, 1, &a120, &mat[0]);
    mat[3].w = 1.0f;
    mat[3].x = 0.0f;
    mat[3].y = 0.0f;
    mat[3].z = 0.0f;
    plasma_coil_glow_offsets_us[1].x = -fast_cos_us(D_L01_001DC800_00315FA8) * 0.01510000042617321f;
    plasma_coil_glow_offsets_us[1].z = fast_cos_us(plasma_coil_glow_angle_a_us) * 0.01489999983459711f;
    plasma_coil_glow_offsets_us[1].y = -(fast_sin_us(plasma_coil_glow_angle_a_us) * 0.014999999664723873f + 0.4000000059604645f);
    plasma_coil_glow_angle_a_us = angle_add_us(plasma_coil_glow_angle_a_us, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    D_L01_001DC800_00315FA8 = angle_add_us(D_L01_001DC800_00315FA8, DEG_TO_RAD(1420.0f) * NTSC_FRAME_TIME);
    for (i = 0; i < 5; i++) {
        vec4_transform_us(&o[i], &plasma_coil_glow_offsets_us[i], &mat[0]);
    }
    moby_joint_offset_position(obj, 0, (f32 *)&q[0], &o[0]);
    plasma_coil_glow((s32)obj, (s32)&q[0], 0x7F7F2020, 0x40, 0.10999999940395355f);
    plasma_coil_glow((s32)obj, (s32)&q[0], 0x7FFF4040, 0x78, 0.05000000074505806f);
    moby_joint_offset_position(obj, 0, (f32 *)&q[1], &o[1]);
    if (plasma_coil_arc_center_us.w == -1.0f) {
        plasma_coil_arc_center_us = q[1];
        plasma_coil_arc_center_us.w = 0.0f;
    } else {
        a124 = 0;
        func_L01_00445208_00315FA8(&plasma_coil_arc_center_us, &q[1], &a124, 0.25f, 0.200000018f, 0.5f);
    }
    plasma_coil_glow((s32)obj, (s32)&plasma_coil_arc_center_us, 0x7F00397F, 0x40, vars->charge * 2.0f * 0.08249999582767487f);
    plasma_coil_glow((s32)obj, (s32)&plasma_coil_arc_center_us, 0x7F0072FF, 0x78, vars->charge * 2.0f * 0.03750000149011612f);
    moby_joint_offset_position(obj, 1, (f32 *)&q[2], &o[2]);
    plasma_coil_glow((s32)obj, (s32)&q[2], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&q[2], 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_joint_offset_position(obj, 2, (f32 *)&q[3], &o[3]);
    plasma_coil_glow((s32)obj, (s32)&q[3], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&q[3], 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_joint_offset_position(obj, 3, (f32 *)&q[4], &o[4]);
    plasma_coil_glow((s32)obj, (s32)&q[4], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&q[4], 0x7FFF4040, 0x78, 0.02500000037252903f);
    plasma_coil_arc_draw((s32)obj, &q[0], &plasma_coil_arc_center_us, (u8 *)&plasma_coil_arc_oscillators_us[0]);
    plasma_coil_arc_plane_normal(obj, &plasma_coil_arc_center_us, (f32 *)&vE0, vars->charge * 0.3499999940395355f);

    vec_sub_ba(&vF0, &plasma_coil_arc_center_us, &q[2]);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    vec3_cross_us(&vF0, &vF0, &vE0);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    vec3_cross_us(&vF0, &vF0, &vE0);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, vars->charge * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &plasma_coil_arc_center_us);
    plasma_coil_arc_draw((s32)obj, &q[2], &v100, (u8 *)&plasma_coil_arc_oscillators_us[1]);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (random_next_us() % 11 == 0 && vars->charge > plasma_coil_idle_charge_us) {
        plasma_coil_sparkles_us(&v100, 1, 0.0f);
    }

    vec_sub_ba(&vF0, &plasma_coil_arc_center_us, &q[3]);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    vec3_cross_us(&vF0, &vF0, &vE0);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    vec3_cross_us(&vF0, &vF0, &vE0);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, vars->charge * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &plasma_coil_arc_center_us);
    plasma_coil_arc_draw((s32)obj, &q[3], &v100, (u8 *)&plasma_coil_arc_oscillators_us[2]);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (random_next_us() % 11 == 0 && vars->charge > plasma_coil_idle_charge_us) {
        plasma_coil_sparkles_us(&v100, 1, 0.0f);
    }

    vec_sub_ba(&vF0, &plasma_coil_arc_center_us, &q[4]);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    vec3_cross_us(&vF0, &vF0, &vE0);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    vec3_cross_us(&vF0, &vF0, &vE0);
    vec_set_length_us((f32 *)&vF0, (f32 *)&vF0, vars->charge * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &plasma_coil_arc_center_us);
    plasma_coil_arc_draw((s32)obj, &q[4], &v100, (u8 *)&plasma_coil_arc_oscillators_us[3]);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (random_next_us() % 11 == 0 && vars->charge > plasma_coil_idle_charge_us) {
        plasma_coil_sparkles_us(&v100, 1, 0.0f);
    }

    moby_point_position_us(obj, 1, &v110);
    plasma_coil_arc_draw((s32)obj, &v110, &q[2], (u8 *)&plasma_coil_arc_oscillators_us[3]);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_point_position_us(obj, 2, &v110);
    plasma_coil_arc_draw((s32)obj, &v110, &q[3], (u8 *)&plasma_coil_arc_oscillators_us[2]);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_point_position_us(obj, 3, &v110);
    plasma_coil_arc_draw((s32)obj, &v110, &q[4], (u8 *)&plasma_coil_arc_oscillators_us[1]);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (random_next_us() % 11 == 0) {
        plasma_coil_sparkles_us(&q[1 + random_next_us() % 4], 1, 0.0010000000474974513f);
    }
    random_point_near_us(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00315FA8 */
