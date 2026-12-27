#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_state_wind_up.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void moby_set_state(s32, s32, s32);
s32 moby_state_entered(void *);

/* declared by functions of L32_003A44A8.c, which this file was cut from */
extern u8 vidcomic4_boss_phase_used[2];
void vidcomic4_boss_set_state(void *, s32);

/* localdecomp:start func_L32_003A5B20 */
extern f32 vidcomic4_boss_collision_radius;
extern f32 vidcomic4_boss_max_fall_speed;
extern f32 vidcomic4_boss_ground_braking;
extern s32 moby_state_entered(void *);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vidcomic4_boss_set_state(void *, s32);

/* Wind-up states: moves the boss with collision and changes to the given state when the
   animation ends. Entering zeroes its x velocity. */
void vidcomic4_boss_state_wind_up(struct Moby *moby, s32 next_state) {
    struct Vidcomic4BossStateWindUpVars *pvars = moby->pvar;

    if (moby_state_entered(moby) != 0) {
        pvars->velocity = 0;
    }
    pvars->unk_110 = sphere_move_collide(moby, &moby->position, &pvars->velocity, pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius, vidcomic4_boss_max_fall_speed, 0.0f, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    if (moby->anim_flags & 2) {
        vidcomic4_boss_set_state(moby, next_state);
    }
}
/* localdecomp:end func_L32_003A5B20 */

/* localdecomp:start func_L32_003A5BC0 */
extern s32 vidcomic4_boss_phase_start_frames;
extern s32 vidcomic4_boss_leap_flinch_cooldown;
__asm__(".extern D_L32_001DEB30, 2");
extern f32 vidcomic4_boss_orb_spawn_height;
__asm__(".extern D_L32_001DEA58, 4");
__asm__(".extern D_L32_001DE9BC, 4");
__asm__(".extern D_L32_001DEAB0, 4");
extern u8 *homing_orb_spawn(vu0_q *);
extern s32 timer_tick(void *);
extern void vidcomic4_boss_choose_attack(void *arg0);

/* Boss state 1, the start of a new health phase: on entry it marks the phase as used and spawns
   a class 0x1E9B moby above the middle of the arena. When the timer ends it chooses the next
   attack. */
void vidcomic4_boss_state_drop_object(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    vu0_v4 position;
    s32 delay;

    if (moby_state_entered(moby) != 0) {
        delay = vidcomic4_boss_phase_start_frames;
        pvars->cooldown = vidcomic4_boss_leap_flinch_cooldown;
        pvars->timer_A8 = delay;
        vidcomic4_boss_phase_used[pvars->unk_F8 != 1] = 1;
        position = moby->position;
        position.x = (moby->position.x + pvars->unk_17C) * 0.5f;
        position.z = pvars->unk_174 + vidcomic4_boss_orb_spawn_height;
        pvars->unk_168 = homing_orb_spawn((vu0_q *)&position);
    }
    if (timer_tick(&pvars->timer_A8) != 0) {
        vidcomic4_boss_choose_attack(moby);
    }
}
/* localdecomp:end func_L32_003A5BC0 */

/* localdecomp:start func_L32_003A5C78 */
extern f32 vidcomic4_boss_collision_radius_sda, vidcomic4_boss_max_fall_speed_sda, vidcomic4_boss_ground_braking_sda;
__asm__(".extern D_001DE9D4_sda, 4");
__asm__(".extern D_001DEA88_sda, 4");
__asm__(".extern D_001DEA50_sda, 4");

/* Boss state 2: stands and moves with collision until the animation ends, then chooses the next
   attack. */
void vidcomic4_boss_state_stand(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;

    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius_sda, vidcomic4_boss_collision_radius_sda, vidcomic4_boss_max_fall_speed_sda, 0.0f, 0.0f, vidcomic4_boss_ground_braking_sda, 1, 1, 1, 0);
    if (moby->anim_flags & 2) {
        vidcomic4_boss_choose_attack(moby);
    }
}
/* localdecomp:end func_L32_003A5C78 */

/* localdecomp:start func_L32_003A5CF8 */
extern f32 vidcomic4_boss_yaw_facing_pos_x;
extern f32 vidcomic4_boss_defeat_end_frame;
extern f32 vidcomic4_boss_defeat_land_frame;
extern f32 vidcomic4_boss_defeat_rise_frame;
extern f32 vidcomic4_boss_defeat_knockback_speed;
extern f32 vidcomic4_boss_defeat_jump_speed;
extern f32 vidcomic4_boss_defeat_braking;

extern f32 moby_anim_frame_position(struct Moby *);
extern void moby_jump_anim_update(void *, void *, f32, f32, f32, f32, f32, f32, f32);

/* Boss state 3, defeat: on entry it is thrown back in the direction it was hit, jumps in step
   with the animation, and once landed or finished freezes the animation and goes to state 0x42. */
void vidcomic4_boss_state_defeat(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 frame;
    f32 speed;

    frame = moby_anim_frame_position(moby);
    if (moby_state_entered(moby) != 0) {
        speed = vidcomic4_boss_defeat_knockback_speed;
        if (moby->rotation.z == vidcomic4_boss_yaw_facing_pos_x) {
            speed = -speed;
        }
        pvars->z_speed = vidcomic4_boss_defeat_jump_speed;
        pvars->velocity_90 = speed;
    }
    moby_jump_anim_update(moby, &moby->position, vidcomic4_boss_collision_radius, pvars->z_speed, pvars->gravity.z,
                      vidcomic4_boss_defeat_rise_frame, vidcomic4_boss_defeat_land_frame, 0.0f, -1.0f);
    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                                            vidcomic4_boss_max_fall_speed,
                                            (moby->prev_seq != moby->cur_seq || frame < vidcomic4_boss_defeat_land_frame) ? vidcomic4_boss_defeat_knockback_speed : 0.0f, 0.0f, vidcomic4_boss_defeat_braking, 1, 1, 1, 0);
    if ((moby->anim_flags & 2) || vidcomic4_boss_defeat_end_frame <= frame) {
        moby->anim_speed = 0.0f;
        vidcomic4_boss_set_state(moby, 0x42);
    }
}
/* localdecomp:end func_L32_003A5CF8 */
