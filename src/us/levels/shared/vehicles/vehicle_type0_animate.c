#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `vehicle_type0_animate`. Constants changed from PAL to NTSC-U: 148 -> 178; 150
 * -> 180; 0.0004 -> 0.000277778.
 */
/* localdecomp:start func_L39_005304B8 */
#include "vu0.h"
__asm__(".extern D_L39_0024AD2C, 4");
extern f32 vehicle_type0_part_tilt_per_speed_us;
__asm__(".extern D_L39_0024AD30, 4");
extern f32 vehicle_type0_part_steer_limit_us;
__asm__(".extern D_L39_0024AD34, 4");
extern f32 vehicle_type0_part_steer_gain_us;
__asm__(".extern D_L39_0024AD3C, 4");
extern f32 vehicle_type0_part_steer_spring_gain_us;
__asm__(".extern D_L39_0024AD40, 4");
extern f32 vehicle_type0_part_steer_spring_damping_us;
__asm__(".extern D_L39_0024AC20_005304B8, 8");
extern u8 D_L39_0024AC20_005304B8[] __attribute__((section(".sdata")));
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void hover_vehicle_splash_spawn_us(void *, void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern f32 angle_add_us(f32, f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void matrix_from_angles_xyz_us(void *, void *);
extern void hover_vehicle_front_pod_pose(void *, s32);
extern void hover_vehicle_sprung_pod_pose_us(void *, s32);
extern void vehicle_spawn_damage_effects_us(int a, u8 *b, int c, void *d);


/* Updates a moby while its state byte is 11: after a countdown plays a sound and throws out spark
 * particles, drifts and grows it, then eases its rotation angles with angle_spring. */
void vehicle_type0_animate_us(struct Moby *m) {
    vu0_v4 v0;
    vu0_v4 v1;
    VehicleType0AnimVars *p = m->pvar;
    VehicleType0AnimRecord *g = p->unk_6D0;

    if (m->class_byte == 11) {
        if (g->timer >= 0xB2) {
            if (g->timer == 0xB4) {
                moby_play_sound_mp(10, 0, m);
            }
            vec_scale_us(&v0, &m->matrix[0], rand_range_mp_us(-1.5f, 1.5f));
            vec_scale_us(&v1, &m->matrix[1], rand_range_mp_us(-1.5f, 1.5f));
            vec_add_ba(&v0, &v0, &v1);
            vec_scale_us(&v1, &m->matrix[2], rand_range_mp_us(-1.0f, 0.0f));
            vec_add_ab(&v0, &v0, &v1);
            hover_vehicle_splash_spawn_us(m, &v0, 5, rand_int_mp_us(0x14, 0x23), 2);
        }
        m->rotation.x += 0.003f;
        m->rotation.y += 0.003f;
        m->position.z -= 0.01f;
        g->unk_310 = 0.0f;
        qzero(&g->unk_270);
        timer_tick_us(&g->timer);
    }
    p->unk_6F4 = g->unk_310 * vehicle_type0_part_tilt_per_speed_us;
    p->unk_6F0 = angle_add_us(p->unk_6F0, p->unk_6F4);
    if (g->unk_2D8 != 0) {
        angle_spring((s32)&p->unk_74C, ((VehicleType0AnimRecordUnk2D8 *)g->unk_2D8)->unk_110 * vehicle_type0_part_steer_gain_us, (s32)&p->unk_750,
                          vehicle_type0_part_steer_spring_gain_us * (3.1415927f / 180.0f) * 0.000277777785f, vehicle_type0_part_steer_spring_damping_us * (3.1415927f / 180.0f) * 0.000277777785f, 0.0f, 0);
        if (vehicle_type0_part_steer_limit_us < p->unk_74C) {
            p->unk_74C = vehicle_type0_part_steer_limit_us;
        }
        if (p->unk_74C < -vehicle_type0_part_steer_limit_us) {
            p->unk_74C = -vehicle_type0_part_steer_limit_us;
        }
    }
    qzero(&v0);
    v0.x = p->unk_6F0;
    v0.y = p->unk_74C;
    matrix_from_angles_xyz_us(p->unk_2B0, &v0);
    qzero(&v0);
    v0.x = p->unk_6F0;
    v0.y = -p->unk_74C;
    matrix_from_angles_xyz_us(p->unk_3B0, &v0);
    hover_vehicle_front_pod_pose(p, 0);
    hover_vehicle_front_pod_pose(p, 1);
    hover_vehicle_sprung_pod_pose_us(p, 2);
    hover_vehicle_sprung_pod_pose_us(p, 3);
    vehicle_spawn_damage_effects_us((int)g, (u8 *)m, 5, D_L39_0024AC20_005304B8);
}
/* localdecomp:end func_L39_005304B8 */
