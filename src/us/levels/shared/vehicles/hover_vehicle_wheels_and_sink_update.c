#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L09_003C8F00 */
#include "vu0.h"


__asm__(".extern D_L09_001DE9E0, 4");
extern f32 hover_vehicle_lean_scale_us;
__asm__(".extern D_L09_001DE9E4, 4");
extern f32 hover_vehicle_pod_tilt_limit_us;
__asm__(".extern D_L09_001DE9E8, 4");
extern f32 hover_vehicle_pod_tilt_scale_us;
__asm__(".extern D_L09_001DE9F0, 4");
extern f32 hover_vehicle_pod_tilt_accel_us;
__asm__(".extern D_L09_001DE9F4, 4");
extern f32 hover_vehicle_pod_tilt_decel_us;
extern f32 D_001A6E40[];
extern void moby_play_sound_us(s32, s32, void *);
extern float rand_range_us(float, float);
extern void vec_scale_us(void *, void *, f32);
extern int rand_int_us(int, int);
extern void hover_vehicle_splash_spawn_us(void *, void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern float angle_add_us(float, float);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void matrix_from_angles_xyz_us(void *, void *);
extern void hover_vehicle_front_pod_pose(void *, s32);
extern void hover_vehicle_sprung_pod_pose_us(void *, s32);
/* Updates the hover vehicle's moving parts each frame: eases the steering and lean angles onto
   their joints and poses the four pods. In state 11 it also tips the vehicle, lowers it and
   throws up splashes, probably as it sinks. */
void hover_vehicle_parts_update_us(struct Moby *m) {
    vu0_v4 v0;
    vu0_v4 v1;
    HoverVehiclePartVars *p = m->pvar;
    HoverVehiclePartMotion *g = p->unk_6D0;

    if (m->class_byte == 11) {
        if (g->f2E8 >= 0xB2) {
            if (g->f2E8 == 0xB4) {
                moby_play_sound_us(10, 0, m);
            }
            vec_scale_us(&v0, &m->matrix[0], rand_range_us(-1.5f, 1.5f));
            vec_scale_us(&v1, &m->matrix[1], rand_range_us(-1.5f, 1.5f));
            vec_add_ba(&v0, &v0, &v1);
            vec_scale_us(&v1, &m->matrix[2], rand_range_us(-1.0f, 0.0f));
            vec_add_ab(&v0, &v0, &v1);
            hover_vehicle_splash_spawn_us(m, &v0, 5, rand_int_us(0x14, 0x23), 2);
        }
        m->rotation.x += 0.003f;
        m->rotation.y += 0.003f;
        m->position.z -= 0.01f;
        g->f310 = 0.0f;
        qzero(&g->f270);
        timer_tick_us(&g->f2E8);
    }
    p->unk_6F4 = g->f310 * hover_vehicle_lean_scale_us;
    p->unk_6F0 = angle_add_us(p->unk_6F0, p->unk_6F4);
    if (m->state == 2) {
        angle_spring((s32)&p->unk_74C, D_001A6E40[0] * hover_vehicle_pod_tilt_scale_us, (s32)&p->unk_750,
                          hover_vehicle_pod_tilt_accel_us * (3.1415927f / 180.0f) * 0.00027777778f, hover_vehicle_pod_tilt_decel_us * (3.1415927f / 180.0f) * 0.00027777778f, 0.0f, 0);
        if (hover_vehicle_pod_tilt_limit_us < p->unk_74C) {
            p->unk_74C = hover_vehicle_pod_tilt_limit_us;
        }
        if (p->unk_74C < -hover_vehicle_pod_tilt_limit_us) {
            p->unk_74C = -hover_vehicle_pod_tilt_limit_us;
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
}
/* localdecomp:end func_L09_003C8F00 */
