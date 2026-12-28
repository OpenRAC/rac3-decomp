#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_head_look` in src/levels/shared/hero/hero_damage_flash.c. Constants
 * changed from PAL to NTSC-U: 23 -> 28; 0.05328 -> 0.037; 0.432 -> 0.3; 0.03024 -> 0.021; 0.3888
 * -> 0.27; 0.02016 -> 0.014.
 */
extern struct Hero hero_us;
extern struct HeroJointSpring hero_joint_springs_us[];
extern void hero_raise_along_up(vu0_q *, vu0_q *, f32);
extern f32 angle_sub_us(f32, f32);
extern int coll_line_us(char *first, char *second, int mode, int flag, int extra);
extern void hero_waist_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);

/* localdecomp:start func_L01_004E2F50 */
/* The pitch's fabs is the game's fabs_asm (include/vu0.h): retail loads the 50 deg limit before
   the abs.s and keeps it out of the delay slot. */
#include "vu0.h"
extern s32 D_L01_001DFBC0_004E2F50; /* the frame counter */
extern LookTargetMoby *target_mobys_us[]; /* what he may look at, to a 0 */
extern struct DamageRecord *moby_damage_record_us(LookTargetMoby *moby);
extern f32 vec_distance_xy_us(void *a, void *b);
extern f32 vec3_scale_in_place_us(f32 x, f32 y);
extern f32 angle_between_us(f32 a, f32 b);
extern void hero_point_local_us(f32 forward, f32 left, f32 up, HeroHeadLookView *out, s32 add_position);
extern void hero_chest_spring_set_gains(f32 a, f32 b);

/*
 * In state types 0, 1, 2, 4 and 7, turns the upper chest and waist to the gun's target (yaw within
 * 59 deg, pitch from 25 deg up to 35 deg down), or the neck to the nearest thing on the look-at
 * list, picked every 7th frame.
 */
void hero_head_look_us(void) {
    s32 gun;
    s32 i;
    LookTargetMoby *moby;
    LookTargetMoby *best;
    struct DamageRecord *record;
    LookTargetMoby *aim;
    struct DamageRecord *aim_record;
    f32 best_score;
    f32 best_priority;
    f32 distance;
    f32 yaw;
    f32 pitch;
    f32 score;
    f32 turn;
    f32 tilt;
    f32 priority;
    HeroHeadLookView target;
    HeroHeadLookView eye;

    /* a gun target, unless locked on to something */
    gun = (*(struct Hero *)&(*(struct Hero *)&hero_us)).aimed_target != 0 && (*(struct Hero *)&(*(struct Hero *)&hero_us)).lockon_target == 0;
    if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).state_type != 1 && (*(struct Hero *)&(*(struct Hero *)&hero_us)).state_type != 4 &&
        (*(struct Hero *)&(*(struct Hero *)&hero_us)).state_type != 2 && (*(struct Hero *)&(*(struct Hero *)&hero_us)).state_type != 7 &&
        (*(struct Hero *)&(*(struct Hero *)&hero_us)).state_type != 0) {
        (*(struct Hero *)&(*(struct Hero *)&hero_us)).aimed_target = 0;
        (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list = 0;
        return;
    }
    if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).state == 0x2E) {
        return;
    }
    if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).firing != 0) {
        (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list = 0;
    }
    if (!gun) {
        if (((LookTargetMoby *)(*(struct Hero *)&(*(struct Hero *)&hero_us)).body_moby)->sequence == 0x4A) {
            return;
        }
        /* every 7th frame, the best thing to look at */
        if (D_L01_001DFBC0_004E2F50 % 7 == 0) {
            best_score = 100000000.0f;
            best_priority = 0.0f;
            best = 0;
            for (i = 0; (moby = target_mobys_us[i]) != 0; i++) {
                record = moby_damage_record_us(moby);
                if (record == 0) {
                    continue;
                }
                distance = vec_distance_xy_us(&(*(struct Hero *)&(*(struct Hero *)&hero_us)).pos, &moby->pos);
                if (distance > record->look_distance) {
                    continue;
                }
                /* within 90 deg of where he faces */
                yaw = angle_between_us(vec3_scale_in_place_us(moby->pos.v.x - (*(struct Hero *)&(*(struct Hero *)&hero_us)).pos.x,
                                                  moby->pos.v.y - (*(struct Hero *)&(*(struct Hero *)&hero_us)).pos.y),
                                    (*(struct Hero *)&(*(struct Hero *)&hero_us)).rot.z);
                if (yaw > DEG_TO_RAD(90.0f)) {
                    continue;
                }
                /* and 50 deg up or down */
                pitch = vec3_scale_in_place_us(vec_distance_xy_us(&moby->pos, &(*(struct Hero *)&(*(struct Hero *)&hero_us)).pos),
                                      (*(struct Hero *)&(*(struct Hero *)&hero_us)).pos.z - moby->pos.v.z);
                if (fabs_asm(pitch) > DEG_TO_RAD(50.0f)) {
                    continue;
                }
                score = yaw * distance + distance;
                /* the one he looks at already is 1.5 u nearer */
                if (moby == (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                priority = record->look_priority;
                if (priority > best_priority || score < best_score) {
                    if (best_priority < priority) {
                        best_priority = priority;
                    }
                    best_score = score;
                    best = moby;
                }
            }
            (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list = best;
        }
        /* within 50 u, and nothing between */
        if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list != 0 &&
            vec_distance_xy_us(&(*(struct Hero *)&(*(struct Hero *)&hero_us)).pos, &((LookTargetMoby *)(*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list)->pos) < 50.0f) {
            hero_point_local_us(0.0f, 0.0f, 1.20000005f, &target, 1);
            eye = ((LookTargetMoby *)(*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list)->pos;
            hero_raise_along_up(&eye.height, &eye.height, 0.5f);
            if (coll_line_us((char *)&target, (char *)&eye, 2, 0, 0) != 0) {
                (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list = 0;
            }
        }
    }
    if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list != 0 || gun) {
        aim = (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_at_list;
        if (gun) {
            aim = (*(struct Hero *)&(*(struct Hero *)&hero_us)).aimed_target;
        }
        target = aim->pos;
        /* raised by its damage record's height */
        aim_record = moby_damage_record_us(aim);
        if (aim_record != 0) {
            if (gun) {
                target.v.z += aim_record->aim_height;
            } else {
                target.v.z += aim_record->look_height * 0.125f;
            }
        }
        if (gun) {
            hero_point_local_us(0.5f, 0.0f, 0.550000012f, &eye, 1);
        } else {
            hero_point_local_us(0.300000012f, 0.0f, 0.850000024f, &eye, 1);
        }
        turn = angle_sub_us(vec3_scale_in_place_us(target.v.x - eye.v.x, target.v.y - eye.v.y), (*(struct Hero *)&(*(struct Hero *)&hero_us)).rot.z);
        tilt = vec3_scale_in_place_us(vec_distance_xy_us(&target, &eye), eye.v.z - target.v.z);
        if (turn > DEG_TO_RAD(59.0f)) {
            turn = DEG_TO_RAD(59.0f); /* 59 deg */
        } else if (turn < -DEG_TO_RAD(59.0f)) {
            turn = -DEG_TO_RAD(59.0f);
        }
        if (tilt > DEG_TO_RAD(35.0f)) {
            tilt = DEG_TO_RAD(35.0f); /* 35 deg down */
        }
        if (tilt < -DEG_TO_RAD(25.0f)) {
            tilt = -DEG_TO_RAD(25.0f); /* 25 deg up */
        }
        if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).invulnerable_frames >= 28) {
            if (turn > DEG_TO_RAD(17.0f)) {
                turn = DEG_TO_RAD(17.0f); /* 17 deg */
            } else if (turn < -DEG_TO_RAD(17.0f)) {
                turn = -DEG_TO_RAD(17.0f);
            }
            tilt = 0.0f;
        }
        if (gun) {
            hero_chest_spring_set_gains(0.0370000005f, 0.300000012f);
            (*(HeroHeadLookSprings *)hero_joint_springs_us).chest.target_z = turn;
            hero_waist_spring_set_gains(0.0370000005f, 0.300000012f);
            (*(HeroHeadLookSprings *)hero_joint_springs_us).waist.target_y = tilt;
        } else {
            hero_neck_spring_set_gains(0.0209999997f, 0.270000011f);
            (*(HeroHeadLookSprings *)hero_joint_springs_us).neck.target_y = tilt;
            (*(HeroHeadLookSprings *)hero_joint_springs_us).neck.target_z = turn * 0.75f;
            hero_chest_spring_set_gains(0.0140000004f, 0.300000012f);
            (*(HeroHeadLookSprings *)hero_joint_springs_us).chest.target_z = (*(HeroHeadLookSprings *)hero_joint_springs_us).neck.target_z * 0.25f;
        }
    }
    (*(struct Hero *)&(*(struct Hero *)&hero_us)).aimed_target = 0;
}
/* localdecomp:end func_L01_004E2F50 */
