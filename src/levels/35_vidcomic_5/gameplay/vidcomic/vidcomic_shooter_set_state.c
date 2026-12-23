#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "names/variants/levels/35_vidcomic_5/gameplay/vidcomic/vidcomic_shooter_set_state.h"

/* types of `vidcomic_shooter_attack_level`, from upstream's L35_003A29A8.c */
typedef struct { u8 pad[0x1C]; s32 mode; } Row;
typedef struct { u8 pad[0x100]; Row rows[4]; } State;

/* types of `vidcomic_shooter_attack_aimed`, from upstream's L35_003A29A8.c */
typedef struct { u8 pad[0x1C]; s32 kind; } VidcomicRocketAimEntry;
typedef struct { u8 pad[0x100]; VidcomicRocketAimEntry entries[4]; } VidcomicRocketAimVars;

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern void moby_set_state(u8 *moby, s32 a, s32 b);
extern s32 timer_tick(void *);
extern f32 lerp(f32, f32, f32);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void vidcomic_rocket_shooter_flinch(u8 *a0);
extern void vidcomic_shooter_wait(u8 *a0);
extern void vidcomic_rocket_shooter_pick_attack(u8 *);
extern void vidcomic_shooter_walk(u8 *a0);
extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);
extern void vidcomic_shooter_attack_aimed(u8 *self);
extern void vidcomic_shooter_attack_level(u8 *obj);
extern void vidcomic_shooter_turn(u8 *m);

/* localdecomp:start func_L35_003A4180 */
extern void moby_set_state(u8 *moby, s32 a, s32 b);
extern void moby_anim_blend(u8 *, s32, s32, s32);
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
void vidcomic_shooter_set_state(u8 *moby, s32 state) {
    moby_set_state(moby, state, -1);
    switch (moby[0x20]) {
    case 1:
        moby_anim_blend(moby, 7, (s32)vidcomic_rocket_shooter_flinch_anim_start_frame, vidcomic_rocket_shooter_flinch_anim_blend);
        *(f32 *)(moby + 0x48) = vidcomic_rocket_shooter_flinch_anim_speed;
        *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x44) + *(f32 *)(moby + 0x4C);
        break;
    case 3:
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, vidcomic_rocket_shooter_anim_blend);
        }
        break;
    case 4:
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, vidcomic_rocket_shooter_anim_blend);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 5:
        if (moby[0x43] != 6) {
            moby_anim_blend(moby, 6, 0, vidcomic_rocket_shooter_anim_blend);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 6:
        if (moby[0x94] != 6) {
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, (s32)vidcomic_rocket_shooter_aim_anim_start_frame, vidcomic_rocket_shooter_anim_blend);
            }
            *(f32 *)(moby + 0x48) = vidcomic_rocket_shooter_aim_anim_speed;
        }
        break;
    case 2:
    case 7:
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_rocket_shooter_anim_blend);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 8:
        if (moby[0x43] != 1) {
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
extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);
extern s32 moby_state_entered(u8 *);
extern f32 moby_anim_frame_number(u8 *);
extern s32 timer_tick(void *);
extern f32 angle_sub(f32, f32);
extern f32 lerp(f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 vidcomic_rocket_spawn(f32 *, f32);
extern f32 rand_range(f32, f32);
extern void vidcomic_rocket_shooter_pick_attack(u8 *);
extern s32 vidcomic_is_facing_hero(u8 *, f32, f32, f32);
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
void vidcomic_shooter_attack_aimed(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *action;
    f32 lean_angle;
    f32 muzzle_pos[4];
    s32 action_index = *(s32 *)(pvars + 0x180);
    if (action_index < 0 || action_index >= *(s32 *)(pvars + 0x188)) {
        vidcomic_shooter_set_state(moby, 5);
        return;
    }
    action = pvars + 0x100 + action_index * 32;
    if (moby_state_entered(moby))
        *(s32 *)(pvars + 0xF8) = *(s32 *)(action + 0x10);
    if (moby_anim_frame_number(moby) > vidcomic_rocket_shooter_aim_hold_frame)
        *(s32 *)(moby + 0x48) = 0;
    /* 0x198 is the pause before the burst, 0x19C the burst length, 0xF8 the gap between shots. */
    if (!timer_tick(pvars + 0x198)) return;
    if (!timer_tick(pvars + 0x19C)) {
        f32 left_yaw_error = fabs_asm(angle_sub(vidcomic_rocket_shooter_left_yaw, *(f32 *)(moby + 0xF8)));
        s32 faces_left = left_yaw_error < fabs_asm(angle_sub(vidcomic_rocket_shooter_right_yaw, *(f32 *)(moby + 0xF8)));
        lean_angle = 0.7853981852531433f;
        if (faces_left) lean_angle = 2.356194496154785f;
        /* Action kind 1 sweeps the aim over the burst; kind 0 picks a random angle after each
           shot. */
        if (*(s32 *)(action + 0x1C) == 1) {
            *(f32 *)(pvars + 0x190) = lerp(*(f32 *)(action + 8), *(f32 *)(action + 12), 1.0f - (f32)*(s32 *)(pvars + 0x19C) / (f32)((*(s32 *)(action + 0x18) * 5 + 2) / 6));
        }
        *(f32 *)(pvars + 0xB0) = angle_sub(*(f32 *)(pvars + 0x190), lean_angle);
        if (timer_tick(pvars + 0xF8)) {
            moby_point_position(moby, 0, muzzle_pos);
            muzzle_pos[1] = *(f32 *)(hero_position_short + 4);
            *(s32 *)(pvars + 0xF8) = *(s32 *)(action + 0x10);
            moby_play_sound(0, 0, moby);
            vidcomic_rocket_spawn(muzzle_pos, *(f32 *)(pvars + 0x190));
            if (*(s32 *)(action + 0x1C) == 0)
                *(f32 *)(pvars + 0x190) = rand_range(*(f32 *)(action + 8), *(f32 *)(action + 12));
        }
    } else {
        *(s32 *)(pvars + 0x198) = (*(s32 *)(action + 0x14) * 5 + 2) / 6;
        vidcomic_rocket_shooter_pick_attack(moby);
        if (!vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance)) {
            vidcomic_shooter_set_state(moby, 8);
            return;
        }
        if (*(s32 *)(pvars + 0x18C) != -1 && !point_in_shape_group(hero_position_short, *(s32 *)(pvars + 0x18C))) {
            vidcomic_shooter_set_state(moby, 2);
            return;
        }
        if (((VidcomicRocketAimVars *)pvars)->entries[*(s32 *)(pvars + 0x180)].kind == 2)
            vidcomic_shooter_set_state(moby, 7);
        else
            vidcomic_shooter_set_state(moby, 6);
    }
}
/* localdecomp:end func_L35_003A42F8 */

/* localdecomp:start func_L35_003A45A0 */
/* PAL port of the NTSC-U match src/us/levels/func_L35_003A2CA0.c */
#include "vu0.h"
extern f32 vidcomic_rocket_shooter_left_yaw;
__asm__(".extern D_L35_001DE9E8, 4");
extern f32 vidcomic_rocket_shooter_right_yaw;
__asm__(".extern D_L35_001DE9EC, 4");
extern s32 vidcomic_rocket_shooter_anim_blend;
__asm__(".extern D_L35_001DE9F0, 4");
extern s32 vidcomic_rocket_shooter_level_fire_anim_blend;
__asm__(".extern D_L35_001DE9F4, 4");
extern f32 vidcomic_rocket_shooter_facing_tolerance;
__asm__(".extern D_L35_001DEA08, 4");
extern f32 vidcomic_rocket_shooter_aim_anim_speed;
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

extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);
extern s32 moby_state_entered(u8 *);
extern f32 moby_anim_frame_number(u8 *);
extern s32 timer_tick(void *);
extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 vidcomic_rocket_spawn(f32 *, f32);
extern void vidcomic_rocket_shooter_pick_attack(u8 *);
extern s32 vidcomic_is_facing_hero(u8 *, f32, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern s32 anim_frame_reached(u8 *, f32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);


/* Level-shot attack of the rocket enemy: like the aimed attack, but each rocket flies straight
   left or right, on the firing frame of animation 4. Also keeps the enemy on the ground. */
void vidcomic_shooter_attack_level(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *action;
    s32 faces_left = 1;
    f32 left_yaw_error, right_yaw_error;
    f32 muzzle_pos[4];

    left_yaw_error = fabs_asm(angle_sub(vidcomic_rocket_shooter_left_yaw, *(f32 *)(moby + 0xF8)));
    right_yaw_error = fabs_asm(angle_sub(vidcomic_rocket_shooter_right_yaw, *(f32 *)(moby + 0xF8)));
    faces_left = left_yaw_error < right_yaw_error;
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0xF8) = 0;
    }
    if (*(s32 *)(pvars + 0x180) < 0 || *(s32 *)(pvars + 0x180) >= *(s32 *)(pvars + 0x188)) {
        vidcomic_shooter_set_state(moby, 5);
        return;
    }
    action = pvars + 0x100 + *(s32 *)(pvars + 0x180) * 32;
    if (timer_tick(pvars + 0x198) && !timer_tick(pvars + 0x19C)) {
        if (timer_tick(pvars + 0xF8)) {
            f32 anim_frame = moby_anim_frame_number(moby);
            *(s32 *)(pvars + 0xF8) = *(s32 *)(action + 0x10);
            if ((*(long *)(moby + 0x40) & 0xFFFF0000) == 0x4040000 && anim_frame < vidcomic_rocket_shooter_fire_frame) {
                moby_point_position(moby, 0, muzzle_pos);
                muzzle_pos[1] = *(f32 *)(hero_position + 4);
                moby_play_sound(0, 0, moby);
                vidcomic_rocket_spawn(muzzle_pos, faces_left ? 3.14159274f : 0.0f);
            }
            moby_anim_blend(moby, 4, 0, vidcomic_rocket_shooter_level_fire_anim_blend);
            *(f32 *)(moby + 0x48) = vidcomic_rocket_shooter_aim_anim_speed;
        }
        if ((*(long *)(moby + 0x40) & 0xFFFF0000) == 0x4040000) {
            if (anim_frame_reached(moby, vidcomic_rocket_shooter_fire_frame)) {
                moby_point_position(moby, 0, muzzle_pos);
                muzzle_pos[1] = *(f32 *)(hero_position + 4);
                moby_play_sound(0, 0, moby);
                vidcomic_rocket_spawn(muzzle_pos, faces_left ? 3.14159274f : 0.0f);
            }
        }
    } else if (*(long *)(pvars + 0x198) == 0) {
        *(s32 *)(pvars + 0x198) = (*(s32 *)(action + 0x14) * 5 + 2) / 6;
        vidcomic_rocket_shooter_pick_attack(moby);
        if (!vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance)) {
            vidcomic_shooter_set_state(moby, 8);
        } else if (*(s32 *)(pvars + 0x18C) != -1 && !point_in_shape_group(hero_position, *(s32 *)(pvars + 0x18C))) {
            vidcomic_shooter_set_state(moby, 2);
        } else if (((State *)pvars)->rows[*(s32 *)(pvars + 0x180)].mode == 2) {
            vidcomic_shooter_set_state(moby, 7);
        } else {
            vidcomic_shooter_set_state(moby, 6);
        }
    }
    if (moby[0x60] & 2) {
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_rocket_shooter_anim_blend);
        }
        *(f32 *)(moby + 0x48) = vidcomic_rocket_shooter_aim_anim_speed;
    }
    sphere_move_collide(moby, moby + 0x10, pvars + 0xE0, &vidcomic_rocket_shooter_gravity, D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C, 0.0f, 0.0f,
                      D_L35_001DEA58, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A45A0 */

/* localdecomp:start func_L35_003A48F0 */
#include "vu0.h"
extern s32 moby_state_entered(u8 *);
extern s32 vidcomic_is_facing_hero(u8 *, f32, f32, f32);
extern f32 moby_anim_frame_number(u8 *);
extern f32 vec_distance(void *, void *);
extern f32 angle_sub(f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);
extern f32 vidcomic_rocket_shooter_left_yaw;
extern f32 vidcomic_rocket_shooter_right_yaw;
extern f32 vidcomic_rocket_shooter_post_reach;
extern f32 vidcomic_rocket_shooter_facing_tolerance;
extern f32 vidcomic_rocket_shooter_flinch_end_frame;
extern f32 D_L35_001DEA28_003A48F0;
extern f32 D_L35_001DEA40;
extern f32 D_L35_001DEA4C_003A48F0;
__asm__(".extern D_L35_001DE9E8, 4");
__asm__(".extern D_L35_001DE9EC, 4");
__asm__(".extern D_L35_001DE9F8, 4");
__asm__(".extern D_L35_001DEA08, 4");
__asm__(".extern D_L35_001DEA24, 4");
__asm__(".extern D_L35_001DEA28_003A48F0, 4");
__asm__(".extern D_L35_001DEA40, 4");
__asm__(".extern D_L35_001DEA4C_003A48F0, 4");

/* State 1 of the rocket enemy: falls under gravity and, once the animation has played far
   enough, goes to wait, walk or turn depending on whether it is at its post and facing the right
   way. */
void vidcomic_rocket_shooter_flinch(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 anim_frame;

    if (moby_state_entered(moby) != 0) {
        sphere_move_collide(moby, moby + 0x10, pvars + 0xE0, ((u8 *)&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A48F0,
                          0.0f, 0.0f, D_L35_001DEA28_003A48F0, 1, 1, 1, 0);
    }
    sphere_move_collide(moby, moby + 0x10, pvars + 0xE0, ((u8 *)&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A48F0,
                      0.0f, 0.0f, D_L35_001DEA28_003A48F0, 1, 1, 1, 0);
    anim_frame = moby_anim_frame_number(moby);
    if (!(moby[0x60] & 2) && !(vidcomic_rocket_shooter_flinch_end_frame < anim_frame)) {
        return;
    }
    if (vec_distance(pvars + 0xD0, moby + 0x10) < vidcomic_rocket_shooter_post_reach) {
        if (vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance) != 0) {
            vidcomic_shooter_set_state(moby, 2);
        } else {
            vidcomic_shooter_set_state(moby, 8);
        }
    } else {
        if (fabs_asm(angle_sub(*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xD0) ? vidcomic_rocket_shooter_right_yaw : vidcomic_rocket_shooter_left_yaw,
                                   *(f32 *)(moby + 0xF8))) <= vidcomic_rocket_shooter_facing_tolerance) {
            vidcomic_shooter_set_state(moby, 3);
        } else {
            vidcomic_shooter_set_state(moby, 8);
        }
    }
}
/* localdecomp:end func_L35_003A48F0 */

/* localdecomp:start func_L35_003A4A88 */
extern s32 moby_state_entered(u8 *);
extern s32 vidcomic_is_facing_hero(u8 *, f32, f32, f32);
extern s32 timer_tick(void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern s32 point_in_shape_group(void *, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);
typedef int Q_003A4A88 __attribute__((mode(TI)));
extern f32 vidcomic_rocket_shooter_left_yaw;
extern f32 vidcomic_rocket_shooter_right_yaw;
extern f32 vidcomic_rocket_shooter_facing_tolerance;
extern f32 D_L35_001DEA50_003A4A88;
extern s32 vidcomic_rocket_shooter_anim_blend;
extern f32 D_L35_001DEA40;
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
void vidcomic_shooter_wait(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    moby_state_entered(moby);
    if (vidcomic_is_facing_hero(moby, vidcomic_rocket_shooter_left_yaw, vidcomic_rocket_shooter_right_yaw, vidcomic_rocket_shooter_facing_tolerance) == 0) {
        vidcomic_shooter_set_state(moby, 8);
        return;
    }
    if (timer_tick(pvars + 0x198) != 0 && vidcomic_point_in_view(moby + 0x10, D_L35_001DEA50_003A4A88) != 0) {
        if (*(s32 *)(pvars + 0x18C) == -1 || point_in_shape_group(&hero_position, *(s32 *)(pvars + 0x18C)) != 0) {
            vidcomic_shooter_set_state(moby, 4);
            return;
        }
    }
    if (*(s32 *)(pvars + 0x194) != 0) {
        *(s32 *)(pvars + 0x194) = 0;
        if (moby[0x43] != 8) {
            moby_anim_blend(moby, 8, 0, vidcomic_rocket_shooter_anim_blend);
        }
    }
    if ((moby[0x60] & 2) && moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, vidcomic_rocket_shooter_anim_blend);
    }
    sphere_move_collide(moby, moby + 0x10, pvars + 0xE0, ((u8 *)&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A4A88,
                      0.0f, 0.0f, D_L35_001DEA58_003A4A88, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A4A88 */

/* localdecomp:start func_L35_003A4BD8 */
/* log: first draft 10 diff (la split); `vidcomic_rocket_shooter_gravity` as .sdata + .extern 16 -> MATCH with divs row 2. */
#include "vu0.h"
extern s32 moby_state_entered(u8 *);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);
extern f32 vidcomic_rocket_shooter_walk_acceleration;
extern f32 vidcomic_rocket_shooter_post_reach;
extern f32 D_L35_001DEA48_003A4BD8;
extern f32 D_L35_001DEA40;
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
void vidcomic_shooter_walk(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *velocity;
    f32 anim_speed;

    moby_state_entered(moby);
    velocity = pvars + 0xE0;
    vidcomic_steer_towards_x(moby, velocity, *(f32 *)(pvars + 0xD0), vidcomic_rocket_shooter_post_reach, D_L35_001DEA48_003A4BD8, vidcomic_rocket_shooter_walk_acceleration, vidcomic_rocket_shooter_walk_acceleration);
    sphere_move_collide(moby, moby + 0x10, velocity, ((u8 *)&vidcomic_rocket_shooter_gravity), D_L35_001DEA40, D_L35_001DEA40, D_L35_001DEA4C_003A4BD8,
                      D_L35_001DEA48_003A4BD8, 0.0f, D_L35_001DEA58_003A4BD8, 1, 1, 1, 0);
    anim_speed = vidcomic_rocket_shooter_walk_anim_scale * vec_length(velocity) / D_L35_001DEA48_003A4BD8;
    *(f32 *)(moby + 0x48) = anim_speed;
    if (5.0f < anim_speed) {
        *(f32 *)(moby + 0x48) = 5.0f;
    } else if (anim_speed < 0.5f) {
        *(f32 *)(moby + 0x48) = 0.5f;
    }
    if (fabs_asm(*(f32 *)(pvars + 0xD0) - *(f32 *)(moby + 0x10)) < vidcomic_rocket_shooter_post_reach) {
        vidcomic_shooter_set_state(moby, 2);
    }
}
/* localdecomp:end func_L35_003A4BD8 */

/* localdecomp:start func_L35_003A4D00 */
#include "vu0.h"
typedef int Q_003A4D00 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} VidcomicRocketFacePoint;
extern f32 vidcomic_rocket_shooter_left_yaw;
extern f32 vidcomic_rocket_shooter_right_yaw;
extern f32 vidcomic_rocket_shooter_post_reach;
extern f32 vidcomic_rocket_shooter_facing_tolerance;
extern f32 vidcomic_rocket_shooter_walk_anim_scale;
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

extern s32 moby_state_entered(u8 *);
extern f32 angle_sub(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_length(void *);
extern f32 lerp(f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern void vidcomic_shooter_set_state(u8 *a0, s32 a1);

/* Turning state of the rocket enemy: rotates its yaw toward left or right (facing the hero when
   it is at its post, the post otherwise), then goes on to wait or walk. */
void vidcomic_shooter_turn(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 at_post = 1;
    f32 target_yaw;
    f32 yaw_left;
    union {
        Q_003A4D00 q;
        VidcomicRocketFacePoint v;
    } face_point;

    if (!(fabs_asm(*(f32 *)(pvars + 0xD0) - *(f32 *)(moby + 0x10)) < vidcomic_rocket_shooter_post_reach)) {
        at_post = 0;
    }
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0xE0) = 0;
        *(s32 *)(pvars + 0x1A0) = 0;
    }
    if (at_post == 0) {
        face_point.q = *(Q_003A4D00 *)(pvars + 0xD0);
    } else {
        face_point.q = (*(Q_003A4D00 *)&hero_position);
    }
    if (*(f32 *)(moby + 0x10) < face_point.v.x) {
        target_yaw = vidcomic_rocket_shooter_right_yaw;
    } else {
        target_yaw = vidcomic_rocket_shooter_left_yaw;
    }
    yaw_left = angle_sub(target_yaw, *(f32 *)(moby + 0xF8));
    if (fabs_asm(yaw_left) <= vidcomic_rocket_shooter_facing_tolerance) {
        if (at_post) {
            vidcomic_shooter_set_state(moby, 2);
        } else {
            vidcomic_shooter_set_state(moby, 3);
        }
        return;
    }
    angle_approach(moby + 0xF8, pvars + 0x1A0, target_yaw == vidcomic_rocket_shooter_left_yaw ? -1 : 1, target_yaw, vidcomic_rocket_shooter_turn_acceleration, vidcomic_rocket_shooter_turn_acceleration, vidcomic_rocket_shooter_turn_max_speed);
    if (vidcomic_rocket_shooter_turn_anim_full_angle < yaw_left) {
        yaw_left = vidcomic_rocket_shooter_turn_anim_full_angle;
    } else if (yaw_left < -vidcomic_rocket_shooter_turn_anim_full_angle) {
        yaw_left = -vidcomic_rocket_shooter_turn_anim_full_angle;
    }
    *(f32 *)(moby + 0x48) = lerp(vidcomic_rocket_shooter_walk_anim_scale * vec_length(pvars + 0xE0) / D_L35_001DEA48_003A4D00, vidcomic_rocket_shooter_turn_anim_speed, fabs_asm(yaw_left) / vidcomic_rocket_shooter_turn_anim_full_angle);
    fast_cos(angle_wrap_front(yaw_left));
}
/* localdecomp:end func_L35_003A4D00 */
