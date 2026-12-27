#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "names/variants/levels/35_vidcomic_5/gameplay/vidcomic/vidcomic_shooter_set_state.h"
#include "pvars/vidcomic_5.h"
#include "structs/moby.h"
#include "structs/vidcomic_5_records.h"
#include "structs/vector.h"
#include "structs/veldin_records.h"
#include "structs/gameplay_types.h"


/* types of `vidcomic_shooter_attack_aimed`, from upstream's L35_003A29A8.c */
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 kind;
} VidcomicRocketAimEntry;
typedef struct {
    /* 0x000 */ u8 pad[0x100];
    /* 0x100 */ VidcomicRocketAimEntry entries[4];
} VidcomicRocketAimVars;

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern void moby_set_state(struct Moby *moby, s32 a, s32 b);
extern s32 timer_tick(void *);
extern f32 lerp(f32, f32, f32);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void vidcomic_rocket_shooter_flinch(struct Moby *a0);
extern void vidcomic_shooter_wait(struct Moby *a0);
extern void vidcomic_rocket_shooter_pick_attack(struct Moby *);
extern void vidcomic_shooter_walk(struct Moby *a0);
extern void vidcomic_shooter_set_state(struct Moby *a0, s32 a1);
extern void vidcomic_shooter_attack_aimed(struct Moby *self);
extern void vidcomic_shooter_attack_level(struct Moby *obj);
extern void vidcomic_shooter_turn(struct Moby *m);

/* localdecomp:start func_L35_003A4180 */
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern f32 vidcomic_rocket_shooter_flinch_anim_start_frame;
extern s32 vidcomic_rocket_shooter_flinch_anim_blend;
extern f32 vidcomic_rocket_shooter_flinch_anim_speed;
extern s32 vidcomic_rocket_shooter_anim_blend;
extern f32 vidcomic_rocket_shooter_aim_anim_start_frame;
extern f32 vidcomic_rocket_shooter_aim_anim_speed;
__asm__(".extern D_L35_001DEA30, 4");
__asm__(".extern D_L35_001DEA34, 4");
__asm__(".extern D_L35_001DEA20, 4");
__asm__(".extern D_L35_001DE9F0, 4");
__asm__(".extern D_L35_001DEA14, 4");
__asm__(".extern D_L35_001DEA0C, 4");

/* Puts this rocket-firing enemy into a new state and starts that state's animation, setting the
   playback speed where the state needs its own. */
void vidcomic_shooter_set_state(struct Moby *moby, s32 state) {
    moby_set_state(moby, state, -1);
    switch (moby->state) {
    case 1:
        moby_anim_blend(moby, 7, (s32)vidcomic_rocket_shooter_flinch_anim_start_frame, vidcomic_rocket_shooter_flinch_anim_blend);
        moby->anim_speed = vidcomic_rocket_shooter_flinch_anim_speed;
        moby->anim_time = moby->anim_time + moby->anim_step;
        break;
    case 3:
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, vidcomic_rocket_shooter_anim_blend);
        }
        break;
    case 4:
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, vidcomic_rocket_shooter_anim_blend);
        }
        moby->anim_speed = 1.0f;
        break;
    case 5:
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, vidcomic_rocket_shooter_anim_blend);
        }
        moby->anim_speed = 1.0f;
        break;
    case 6:
        if (moby->prev_state != 6) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, (s32)vidcomic_rocket_shooter_aim_anim_start_frame, vidcomic_rocket_shooter_anim_blend);
            }
            moby->anim_speed = vidcomic_rocket_shooter_aim_anim_speed;
        }
        break;
    case 2:
    case 7:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_rocket_shooter_anim_blend);
        }
        moby->anim_speed = 1.0f;
        break;
    case 8:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, vidcomic_rocket_shooter_anim_blend);
        }
        break;
    case 0:
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L35_003A4180 */

/* localdecomp:start func_L35_003A42F8 */
#include "vu0.h"
extern f32 moby_anim_frame_number(struct Moby *);
extern f32 angle_sub(f32, f32);
extern s32 vidcomic_rocket_spawn(f32 *, f32);
extern f32 rand_range(f32, f32);
extern s32 vidcomic_is_facing_hero(struct Moby *, f32, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern f32 vidcomic_rocket_shooter_aim_hold_frame;
extern f32 vidcomic_rocket_shooter_left_yaw;
extern f32 vidcomic_rocket_shooter_right_yaw;
extern f32 vidcomic_rocket_shooter_facing_tolerance;
extern u8 hero_position_short[];

/* Size metadata for the file's single-pass assembler; no instructions. */
__asm__(".extern D_L35_001DEA18, 4");
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DEA08, 4");

/* Aimed attack of the rocket enemy: waits out the pause before a burst, then fires rockets at an
   interval, sweeping or randomizing the aim between the action's two angles. When the burst ends
   it picks the next action and state. */
void vidcomic_shooter_attack_aimed(struct Moby *moby) {
    struct VidcomicShooterAttackAimedVars *pvars = moby->pvar;
    struct VidcomicShooterAttackAimedAction *action;
    f32 lean_angle;
    f32 muzzle_pos[4];
    s32 action_index = pvars->action_index;
    if (action_index < 0 || action_index >= pvars->unk_188) {
        vidcomic_shooter_set_state(moby, 5);
        return;
    }
    action = (u8 *)pvars + 0x100 + action_index * 32;
    if (moby_state_entered(moby))
        pvars->unk_F8 = action->unk_10;
    if (moby_anim_frame_number(moby) > vidcomic_rocket_shooter_aim_hold_frame)
        *(s32 *)&moby->anim_speed = 0;
    /* 0x198 is the pause before the burst, 0x19C the burst length, 0xF8 the gap between shots. */
    if (!timer_tick(&pvars->unk_198)) return;
    if (!timer_tick(&pvars->unk_19C)) {
        f32 left_yaw_error = fabs_asm(angle_sub(vidcomic_rocket_shooter_left_yaw, moby->rotation.z));
        s32 faces_left = left_yaw_error < fabs_asm(angle_sub(vidcomic_rocket_shooter_right_yaw, moby->rotation.z));
        lean_angle = 0.7853981852531433f;
        if (faces_left) lean_angle = 2.356194496154785f;
        /* Action kind 1 sweeps the aim over the burst; kind 0 picks a random angle after each
           shot. */
        if (action->unk_1C == 1) {
            pvars->angle2 = lerp(action->unk_08, action->unk_0C, 1.0f - (f32)pvars->unk_19C / (f32)((action->unk_18 * 5 + 2) / 6));
        }
        pvars->angle = angle_sub(pvars->angle2, lean_angle);
        if (timer_tick(&pvars->unk_F8)) {
            moby_point_position(moby, 0, muzzle_pos);
            muzzle_pos[1] = ((struct VeldinEventsHeroPosition *)hero_position_short)->position_y;
            pvars->unk_F8 = action->unk_10;
            moby_play_sound(0, 0, moby);
            vidcomic_rocket_spawn(muzzle_pos, pvars->angle2);
            if (action->unk_1C == 0)
                pvars->angle2 = rand_range(action->unk_08, action->unk_0C);
        }
    } else {
        pvars->unk_198 = (action->unk_14 * 5 + 2) / 6;
        vidcomic_rocket_shooter_pick_attack(moby);
        if (!vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance)) {
            vidcomic_shooter_set_state(moby, 8);
            return;
        }
        if (pvars->zone != -1 && !point_in_shape_group(hero_position_short, pvars->zone)) {
            vidcomic_shooter_set_state(moby, 2);
            return;
        }
        if (((VidcomicRocketAimVars *)pvars)->entries[pvars->action_index].kind == 2)
            vidcomic_shooter_set_state(moby, 7);
        else
            vidcomic_shooter_set_state(moby, 6);
    }
}
/* localdecomp:end func_L35_003A42F8 */

/* localdecomp:start func_L35_003A45A0 */
#include "vu0.h"
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DE9F0, 4");
extern s32 vidcomic_rocket_shooter_level_fire_anim_blend;
__asm__(".extern D_L35_001DE9F4, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA0C, 4");
extern f32 vidcomic_rocket_shooter_fire_frame;
__asm__(".extern D_L35_001DEA10, 4");
extern f32 D_L35_001DEA40;
__asm__(".extern D_L35_001DEA40, 4");
extern f32 D_L35_001DEA4C;
__asm__(".extern D_L35_001DEA4C, 4");
extern f32 D_L35_001DEA58;
__asm__(".extern D_L35_001DEA58, 4");
extern u8 hero_position[];
extern s32 vidcomic_rocket_shooter_gravity;
__asm__(".extern D_L35_001E1D80, 16");

extern s32 anim_frame_reached(struct Moby *, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);


/* Level-shot attack of the rocket enemy: like the aimed attack, but each rocket flies straight
   left or right, on the firing frame of animation 4. Also keeps the enemy on the ground. */
void vidcomic_shooter_attack_level(struct Moby *moby) {
    struct VidcomicShooterAttackVars2 *pvars = moby->pvar;
    struct VidcomicShooterAttackLevelAction *action;
    s32 faces_left = 1;
    f32 left_yaw_error, right_yaw_error;
    f32 muzzle_pos[4];

    left_yaw_error = fabs_asm(angle_sub(vidcomic_rocket_shooter_left_yaw, moby->rotation.z));
    right_yaw_error = fabs_asm(angle_sub(vidcomic_rocket_shooter_right_yaw, moby->rotation.z));
    faces_left = left_yaw_error < right_yaw_error;
    if (moby_state_entered(moby)) {
        pvars->timer_F8 = 0;
    }
    if (pvars->row_index < 0 || pvars->row_index >= pvars->unk_188) {
        vidcomic_shooter_set_state(moby, 5);
        return;
    }
    action = (u8 *)&pvars->unk_FC[4] + pvars->row_index * 32;
    if (timer_tick(&pvars->timer_198) && !timer_tick((u8 *)pvars + 0x19C)) {
        if (timer_tick(&pvars->timer_F8)) {
            f32 anim_frame = moby_anim_frame_number(moby);
            pvars->timer_F8 = action->unk_10;
            if ((*(long *)&moby->prev_key & 0xFFFF0000) == 0x4040000 && anim_frame < vidcomic_rocket_shooter_fire_frame) {
                moby_point_position(moby, 0, muzzle_pos);
                muzzle_pos[1] = ((struct VeldinEventsHeroPosition *)hero_position)->position_y;
                moby_play_sound(0, 0, moby);
                vidcomic_rocket_spawn(muzzle_pos, faces_left ? 3.14159274f : 0.0f);
            }
            moby_anim_blend(moby, 4, 0, vidcomic_rocket_shooter_level_fire_anim_blend);
            moby->anim_speed = vidcomic_rocket_shooter_aim_anim_speed;
        }
        if ((*(long *)&moby->prev_key & 0xFFFF0000) == 0x4040000) {
            if (anim_frame_reached(moby, vidcomic_rocket_shooter_fire_frame)) {
                moby_point_position(moby, 0, muzzle_pos);
                muzzle_pos[1] = ((struct VeldinEventsHeroPosition *)hero_position)->position_y;
                moby_play_sound(0, 0, moby);
                vidcomic_rocket_spawn(muzzle_pos, faces_left ? 3.14159274f : 0.0f);
            }
        }
    } else if (pvars->timer_198 == 0) {
        *(s32 *)&pvars->timer_198 = (action->unk_14 * 5 + 2) / 6;
        vidcomic_rocket_shooter_pick_attack(moby);
        if (!vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance)) {
            vidcomic_shooter_set_state(moby, 8);
        } else if (pvars->zone != -1 && !point_in_shape_group(hero_position, pvars->zone)) {
            vidcomic_shooter_set_state(moby, 2);
        } else if (((VidcomicShooterAttackAimedState *)pvars)->rows[pvars->row_index].mode == 2) {
            vidcomic_shooter_set_state(moby, 7);
        } else {
            vidcomic_shooter_set_state(moby, 6);
        }
    }
    if (moby->anim_flags & 2) {
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_rocket_shooter_anim_blend);
        }
        moby->anim_speed = vidcomic_rocket_shooter_aim_anim_speed;
    }
    sphere_move_collide(moby, &moby->position, pvars->velocity, &vidcomic_rocket_shooter_gravity, D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C, 0.0f, 0.0f,
                      D_L35_001DEA58, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A45A0 */

/* localdecomp:start func_L35_003A48F0 */
#include "vu0.h"
extern f32 vec_distance(void *, void *);
extern f32 vidcomic_rocket_shooter_post_reach;
extern f32 vidcomic_rocket_shooter_flinch_end_frame;
extern f32 D_L35_001DEA28_003A48F0;
extern f32 D_L35_001DEA4C_003A48F0;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA24, 4");
__asm__(".extern D_L35_001DEA28_003A48F0, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA4C_003A48F0, 4");

/* VidcomicShooterAttackAimedState 1 of the rocket enemy: falls under gravity and, once the animation has played far
   enough, goes to wait, walk or turn depending on whether it is at its post and facing the right
   way. */
void vidcomic_rocket_shooter_flinch(struct Moby *moby) {
    struct VidcomicL35Vars *pvars = moby->pvar;
    f32 anim_frame;

    if (moby_state_entered(moby) != 0) {
        sphere_move_collide(moby, &moby->position, &pvars->velocity, (&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A48F0,
                          0.0f, 0.0f, D_L35_001DEA28_003A48F0, 1, 1, 1, 0);
    }
    sphere_move_collide(moby, &moby->position, &pvars->velocity, (&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A48F0,
                      0.0f, 0.0f, D_L35_001DEA28_003A48F0, 1, 1, 1, 0);
    anim_frame = moby_anim_frame_number(moby);
    if (!(moby->anim_flags & 2) && !(vidcomic_rocket_shooter_flinch_end_frame < anim_frame)) {
        return;
    }
    if (vec_distance(&pvars->motion, &moby->position) < vidcomic_rocket_shooter_post_reach) {
        if (vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance) != 0) {
            vidcomic_shooter_set_state(moby, 2);
        } else {
            vidcomic_shooter_set_state(moby, 8);
        }
    } else {
        if (fabs_asm(angle_sub(moby->position.x < pvars->motion.x ? vidcomic_rocket_shooter_right_yaw : vidcomic_rocket_shooter_left_yaw,
                                   moby->rotation.z)) <= vidcomic_rocket_shooter_facing_tolerance) {
            vidcomic_shooter_set_state(moby, 3);
        } else {
            vidcomic_shooter_set_state(moby, 8);
        }
    }
}
/* localdecomp:end func_L35_003A48F0 */

/* localdecomp:start func_L35_003A4A88 */
extern s32 vidcomic_point_in_view(void *, f32);
extern f32 D_L35_001DEA50_003A4A88;
extern f32 D_L35_001DEA4C_003A4A88;
extern f32 D_L35_001DEA58_003A4A88;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA50_003A4A88, 4");
__asm__(".extern D_L35_001DE9F0, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA4C_003A4A88, 4");
__asm__(".extern D_L35_001DEA58_003A4A88, 4");

/* Waiting state of the rocket enemy: turns when the hero is on its other side, and starts an
   attack once the pause is over, the enemy is in view and the hero is inside its attack area.
   Also plays a flinch after a hit (probably). */
void vidcomic_shooter_wait(struct Moby *moby) {
    struct VidcomicL35Vars *pvars = moby->pvar;

    moby_state_entered(moby);
    if (vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance) == 0) {
        vidcomic_shooter_set_state(moby, 8);
        return;
    }
    if (timer_tick(&pvars->timer_198) != 0 && vidcomic_point_in_view(&moby->position, D_L35_001DEA50_003A4A88) != 0) {
        if (pvars->zone == -1 || point_in_shape_group(&hero_position, pvars->zone) != 0) {
            vidcomic_shooter_set_state(moby, 4);
            return;
        }
    }
    if (pvars->unk_194 != 0) {
        pvars->unk_194 = 0;
        if (moby->cur_seq != 8) {
            moby_anim_blend(moby, 8, 0, vidcomic_rocket_shooter_anim_blend);
        }
    }
    if ((moby->anim_flags & 2) && moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, vidcomic_rocket_shooter_anim_blend);
    }
    sphere_move_collide(moby, &moby->position, &pvars->velocity, (&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A4A88,
                      0.0f, 0.0f, D_L35_001DEA58_003A4A88, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A4A88 */

/* localdecomp:start func_L35_003A4BD8 */
#include "vu0.h"
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern f32 vec_length(void *);
extern f32 vidcomic_rocket_shooter_walk_acceleration;
extern f32 D_L35_001DEA48_003A4BD8;
extern f32 D_L35_001DEA58_003A4BD8;
extern f32 D_L35_001DEA4C_003A4BD8;
extern f32 vidcomic_rocket_shooter_walk_anim_scale;
__asm__(".extern D_L35_001DEA44, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA48_003A4BD8, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA58_003A4BD8, 4");
__asm__(".extern D_L35_001DEA4C_003A4BD8, 4");
__asm__(".extern D_L35_001DEA3C, 4");

/* Walking state of the rocket enemy: steers toward its post along x, scales the walk animation
   with its speed, and returns to waiting on arrival. */
void vidcomic_shooter_walk(struct Moby *moby) {
    struct VidcomicL35Vars *pvars = moby->pvar;
    u8 *velocity;
    f32 anim_speed;

    moby_state_entered(moby);
    velocity = &pvars->velocity;
    vidcomic_steer_towards_x(moby, velocity, pvars->motion.x, vidcomic_rocket_shooter_post_reach, D_L35_001DEA48_003A4BD8, vidcomic_rocket_shooter_walk_acceleration, vidcomic_rocket_shooter_walk_acceleration);
    sphere_move_collide(moby, &moby->position, velocity, (&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A4BD8,
                      D_L35_001DEA48_003A4BD8, 0.0f, D_L35_001DEA58_003A4BD8, 1, 1, 1, 0);
    anim_speed = vidcomic_rocket_shooter_walk_anim_scale * vec_length(velocity) / D_L35_001DEA48_003A4BD8;
    moby->anim_speed = anim_speed;
    if (5.0f < anim_speed) {
        moby->anim_speed = 5.0f;
    } else if (anim_speed < 0.5f) {
        moby->anim_speed = 0.5f;
    }
    if (fabs_asm(pvars->motion.x - moby->position.x) < vidcomic_rocket_shooter_post_reach) {
        vidcomic_shooter_set_state(moby, 2);
    }
}
/* localdecomp:end func_L35_003A4BD8 */

/* localdecomp:start func_L35_003A4D00 */
#include "vu0.h"
extern f32 D_L35_001DEA48_003A4D00;
extern f32 vidcomic_rocket_shooter_turn_acceleration;
extern f32 vidcomic_rocket_shooter_turn_anim_speed;
extern f32 vidcomic_rocket_shooter_turn_max_speed;
extern f32 vidcomic_rocket_shooter_turn_anim_full_angle;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA3C, 4");
__asm__(".extern D_L35_001DEA48_003A4D00, 4");
__asm__(".extern D_L35_001DEA5C, 4");
__asm__(".extern D_L35_001DEA60, 4");
__asm__(".extern D_L35_001DEA64, 4");
__asm__(".extern D_L35_001DEA68, 4");

extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);

/* Turning state of the rocket enemy: rotates its yaw toward left or right (facing the hero when
   it is at its post, the post otherwise), then goes on to wait or walk. */
void vidcomic_shooter_turn(struct Moby *moby) {
    struct VidcomicL35Vars *pvars = moby->pvar;
    s32 at_post = 1;
    f32 target_yaw;
    f32 yaw_left;
    union {
        vu0_q q;
        Vec4f v;
    } face_point;

    if (!(fabs_asm(pvars->motion.x - moby->position.x) < vidcomic_rocket_shooter_post_reach)) {
        at_post = 0;
    }
    if (moby_state_entered(moby)) {
        pvars->velocity = 0;
        pvars->rate = 0;
    }
    if (at_post == 0) {
        face_point.q = *(vu0_q *)&pvars->motion;
    } else {
        face_point.q = (*(vu0_q *)&hero_position);
    }
    if (moby->position.x < face_point.v.x) {
        target_yaw = vidcomic_rocket_shooter_right_yaw;
    } else {
        target_yaw = vidcomic_rocket_shooter_left_yaw;
    }
    yaw_left = angle_sub(target_yaw, moby->rotation.z);
    if (fabs_asm(yaw_left) <= vidcomic_rocket_shooter_facing_tolerance) {
        if (at_post) {
            vidcomic_shooter_set_state(moby, 2);
        } else {
            vidcomic_shooter_set_state(moby, 3);
        }
        return;
    }
    angle_approach(&moby->rotation.z, &pvars->rate, target_yaw == vidcomic_rocket_shooter_left_yaw ? -1 : 1, target_yaw, vidcomic_rocket_shooter_turn_acceleration, vidcomic_rocket_shooter_turn_acceleration, vidcomic_rocket_shooter_turn_max_speed);
    if (vidcomic_rocket_shooter_turn_anim_full_angle < yaw_left) {
        yaw_left = vidcomic_rocket_shooter_turn_anim_full_angle;
    } else if (yaw_left < -vidcomic_rocket_shooter_turn_anim_full_angle) {
        yaw_left = -vidcomic_rocket_shooter_turn_anim_full_angle;
    }
    moby->anim_speed = lerp(vidcomic_rocket_shooter_walk_anim_scale * vec_length(&pvars->velocity) / D_L35_001DEA48_003A4D00, vidcomic_rocket_shooter_turn_anim_speed, fabs_asm(yaw_left) / vidcomic_rocket_shooter_turn_anim_full_angle);
    fast_cos(angle_wrap_front(yaw_left));
}
/* localdecomp:end func_L35_003A4D00 */
