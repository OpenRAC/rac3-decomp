#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"

/* NTSC-U version of `soldier_bot_l20_thruster_particles`: 1/60 for 0.02, data +0x40. */
/* localdecomp:start func_L20_003FD138 */
#include "vu0.h"

/* follows `moving_platform_move_puffs` (level 5, the same particle loop) */
extern void moby_point_position_us(void *, s32, void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 final_boss_camera_position_us;
__asm__(".extern D_L20_001DF6D8, 8");
extern u8 soldier_bot_l20_thruster_particle_spec_us[8];
__asm__(".extern D_L20_001DF710, 8");
extern u8 soldier_bot_l20_thruster_offsets_us[8];
__asm__(".extern D_L20_001DF6F0, 4");
extern s32 soldier_bot_l20_thruster_particle_count_us;
__asm__(".extern D_L20_001DF6F4, 4");
extern f32 soldier_bot_l20_thruster_position_jitter_us;
__asm__(".extern D_L20_001DF6F8, 4");
extern f32 soldier_bot_l20_thruster_side_speed_min_us;
__asm__(".extern D_L20_001DF6FC, 4");
extern f32 soldier_bot_l20_thruster_side_speed_max_us;
__asm__(".extern D_L20_001DF700, 4");
extern f32 soldier_bot_l20_thruster_z_speed_min_us;
__asm__(".extern D_L20_001DF704, 4");
extern f32 soldier_bot_l20_thruster_z_speed_max_us;
__asm__(".extern D_L20_001DF708, 4");
extern f32 soldier_bot_l20_thruster_camera_pull_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x3EC];
    /* 0x3EC */ void *unk_3EC;
} SoldierBotL20ThrusterParticlesData;


/* Spawns bursts of randomly moving particles at two points on joint 2 of the companion moby, each
   pushed a set distance toward the point `final_boss_camera_position` (probably the camera). */
void soldier_bot_l20_thruster_particles_us(struct Moby *a0) {
    SoldierBotL20ThrusterParticlesData *s = a0->pvar;
    vu0_v4 r;
    vu0_v4 p;
    u8 m[0x40] __attribute__((aligned(16)));
    vu0_v4 o;
    vu0_v4 d;
    s32 i;
    s32 j;

    *(vu0_q *)&r = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position_us(s->unk_3EC, 2, &p);
        moby_joint_matrix_us(s->unk_3EC, 2, m);
        vec4_transform_us(&o, soldier_bot_l20_thruster_offsets_us + i * 16, m);
        vec_add_ab(&p, &p, &o);
        vec_sub_ba(&d, &final_boss_camera_position_us, &p);
        vec_set_length_us(&d, &d, soldier_bot_l20_thruster_camera_pull_us);
        vec_add_ab(&p, &p, &d);
        for (j = 0; j < soldier_bot_l20_thruster_particle_count_us; j++) {
            vec_jitter_us(&p, soldier_bot_l20_thruster_position_jitter_us);
            r.x = rand_range_us(soldier_bot_l20_thruster_side_speed_min_us, soldier_bot_l20_thruster_side_speed_max_us) * 0.016666668f;
            r.y = rand_range_us(soldier_bot_l20_thruster_side_speed_min_us, soldier_bot_l20_thruster_side_speed_max_us) * 0.016666668f;
            r.z = rand_range_us(soldier_bot_l20_thruster_z_speed_min_us, soldier_bot_l20_thruster_z_speed_max_us) * 0.016666668f;
            particle_spawn_type_56(&p, &r, soldier_bot_l20_thruster_particle_spec_us, rand_below_us(2), rand_below_us(3) - 1);
        }
    }
}
/* localdecomp:end func_L20_003FD138 */
