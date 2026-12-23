#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_state_wind_up.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void moby_set_state(s32, s32, s32);
s32 moby_state_entered(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *moby_array;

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
void vidcomic4_boss_state_wind_up(u8 *moby, s32 next_state) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x90) = 0;
    }
    *(s32 *)(pvars + 0x110) = sphere_move_collide(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius, vidcomic4_boss_max_fall_speed, 0.0f, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    if (moby[0x60] & 2) {
        vidcomic4_boss_set_state(moby, next_state);
    }
}
/* localdecomp:end func_L32_003A5B20 */

/* localdecomp:start func_L32_003A5BC0 */
extern s32 vidcomic4_boss_phase_start_frames;
extern s32 vidcomic4_boss_leap_flinch_cooldown;
extern u8 vidcomic4_boss_phase_used[2];
__asm__(".extern D_L32_001DEB30, 2");
extern f32 vidcomic4_boss_orb_spawn_height;
__asm__(".extern D_L32_001DEA58, 4");
__asm__(".extern D_L32_001DE9BC, 4");
__asm__(".extern D_L32_001DEAB0, 4");
extern s32 moby_state_entered(void *);
extern u8 *homing_orb_spawn(vu0_q *);
extern s32 timer_tick(void *);
extern void vidcomic4_boss_choose_attack(void *arg0);

/* Boss state 1, the start of a new health phase: on entry it marks the phase as used and spawns
   a class 0x1E9B moby above the middle of the arena. When the timer ends it chooses the next
   attack. */
void vidcomic4_boss_state_drop_object(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    vu0_v4 position;
    s32 delay;

    if (moby_state_entered(moby) != 0) {
        delay = vidcomic4_boss_phase_start_frames;
        *(s32 *)(pvars + 0x128) = vidcomic4_boss_leap_flinch_cooldown;
        *(s32 *)(pvars + 0xA8) = delay;
        vidcomic4_boss_phase_used[*(s32 *)(pvars + 0xF8) != 1] = 1;
        position = *(vu0_v4 *)((u8 *)moby + 0x10);
        position.x = (*(f32 *)((u8 *)moby + 0x10) + *(f32 *)(pvars + 0x17C)) * 0.5f;
        position.z = *(f32 *)(pvars + 0x174) + vidcomic4_boss_orb_spawn_height;
        *(u8 **)(pvars + 0x168) = homing_orb_spawn((vu0_q *)&position);
    }
    if (timer_tick(pvars + 0xA8) != 0) {
        vidcomic4_boss_choose_attack(moby);
    }
}
/* localdecomp:end func_L32_003A5BC0 */

/* localdecomp:start func_L32_003A5C78 */
extern f32 vidcomic4_boss_collision_radius_sda, vidcomic4_boss_max_fall_speed_sda, vidcomic4_boss_ground_braking_sda;
__asm__(".extern D_001DE9D4_sda, 4");
__asm__(".extern D_001DEA88_sda, 4");
__asm__(".extern D_001DEA50_sda, 4");
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vidcomic4_boss_choose_attack(void *arg0);

/* Boss state 2: stands and moves with collision until the animation ends, then chooses the next
   attack. */
void vidcomic4_boss_state_stand(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x110) = sphere_move_collide(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, vidcomic4_boss_collision_radius_sda, vidcomic4_boss_collision_radius_sda, vidcomic4_boss_max_fall_speed_sda, 0.0f, 0.0f, vidcomic4_boss_ground_braking_sda, 1, 1, 1, 0);
    if (moby[0x60] & 2) {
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
extern f32 vidcomic4_boss_collision_radius;
extern f32 vidcomic4_boss_defeat_braking;
extern f32 vidcomic4_boss_max_fall_speed;

extern f32 moby_anim_frame_position(u8 *);
extern void moby_jump_anim_update(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vidcomic4_boss_set_state(void *, s32);

/* Boss state 3, defeat: on entry it is thrown back in the direction it was hit, jumps in step
   with the animation, and once landed or finished freezes the animation and goes to state 0x42. */
void vidcomic4_boss_state_defeat(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    f32 speed;

    frame = moby_anim_frame_position(moby);
    if (moby_state_entered(moby) != 0) {
        speed = vidcomic4_boss_defeat_knockback_speed;
        if (*(f32 *)(moby + 0xF8) == vidcomic4_boss_yaw_facing_pos_x) {
            speed = -speed;
        }
        *(f32 *)(pvars + 0x98) = vidcomic4_boss_defeat_jump_speed;
        *(f32 *)(pvars + 0x90) = speed;
    }
    moby_jump_anim_update(moby, moby + 0x10, vidcomic4_boss_collision_radius, *(f32 *)(pvars + 0x98), *(f32 *)(pvars + 0x148),
                      vidcomic4_boss_defeat_rise_frame, vidcomic4_boss_defeat_land_frame, 0.0f, -1.0f);
    *(s32 *)(pvars + 0x110) = sphere_move_collide(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                                            vidcomic4_boss_max_fall_speed,
                                            (moby[0x42] != moby[0x43] || frame < vidcomic4_boss_defeat_land_frame) ? vidcomic4_boss_defeat_knockback_speed : 0.0f, 0.0f, vidcomic4_boss_defeat_braking, 1, 1, 1, 0);
    if ((moby[0x60] & 2) || vidcomic4_boss_defeat_end_frame <= frame) {
        *(f32 *)(moby + 0x48) = 0.0f;
        vidcomic4_boss_set_state(moby, 0x42);
    }
}
/* localdecomp:end func_L32_003A5CF8 */
