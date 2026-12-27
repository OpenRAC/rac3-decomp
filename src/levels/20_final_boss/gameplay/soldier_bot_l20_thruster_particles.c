#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "pvars/soldier_bot.h"

/* localdecomp:start func_L20_003FF448 */
#include "vu0.h"

/* follows `moving_platform_move_puffs` (level 5, the same particle loop) */
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 final_boss_camera_position;
__asm__(".extern D_L20_001DF698, 8");
extern u8 soldier_bot_l20_thruster_particle_spec[8];
__asm__(".extern D_L20_001DF6D0, 8");
extern u8 soldier_bot_l20_thruster_offsets[8];
__asm__(".extern D_L20_001DF6B0, 4");
extern s32 soldier_bot_l20_thruster_particle_count;
__asm__(".extern D_L20_001DF6B4, 4");
extern f32 soldier_bot_l20_thruster_position_jitter;
__asm__(".extern D_L20_001DF6B8, 4");
extern f32 soldier_bot_l20_thruster_side_speed_min;
__asm__(".extern D_L20_001DF6BC, 4");
extern f32 soldier_bot_l20_thruster_side_speed_max;
__asm__(".extern D_L20_001DF6C0, 4");
extern f32 soldier_bot_l20_thruster_z_speed_min;
__asm__(".extern D_L20_001DF6C4, 4");
extern f32 soldier_bot_l20_thruster_z_speed_max;
__asm__(".extern D_L20_001DF6C8, 4");
extern f32 soldier_bot_l20_thruster_camera_pull;

/* Spawns bursts of randomly moving particles at two points on joint 2 of the companion moby,
   each pushed a set distance toward the point `final_boss_camera_position` (probably the camera). */
void soldier_bot_l20_thruster_particles(struct Moby *moby) {
    struct SoldierBotVars *pvars = moby->pvar;
    vu0_v4 velocity;
    vu0_v4 position;
    u8 joint_matrix[0x40] __attribute__((aligned(16)));
    vu0_v4 offset;
    vu0_v4 toward;
    s32 i;
    s32 j;

    *(vu0_q *)&velocity = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position(&pvars->torso->bsphere, 2, &position);
        moby_joint_matrix(&pvars->torso->bsphere, 2, joint_matrix);
        vec4_transform(&offset, soldier_bot_l20_thruster_offsets + i * 16, joint_matrix);
        vec_add_ab(&position, &position, &offset);
        vec_sub_ba(&toward, &final_boss_camera_position, &position);
        vec_set_length(&toward, &toward, soldier_bot_l20_thruster_camera_pull);
        vec_add_ab(&position, &position, &toward);
        for (j = 0; j < soldier_bot_l20_thruster_particle_count; j++) {
            vec_jitter(&position, soldier_bot_l20_thruster_position_jitter);
            velocity.x = rand_range(soldier_bot_l20_thruster_side_speed_min, soldier_bot_l20_thruster_side_speed_max) * 0.020000001f;
            velocity.y = rand_range(soldier_bot_l20_thruster_side_speed_min, soldier_bot_l20_thruster_side_speed_max) * 0.020000001f;
            velocity.z = rand_range(soldier_bot_l20_thruster_z_speed_min, soldier_bot_l20_thruster_z_speed_max) * 0.020000001f;
            particle_spawn_type_56(&position, &velocity, soldier_bot_l20_thruster_particle_spec, rand_below(2), rand_below(3) - 1);
        }
    }
}
/* localdecomp:end func_L20_003FF448 */
