#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/hero_types.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_0064E3B0 */
#include "vu0.h"


extern struct HeroAttackRow hero_attack_table[];
extern s32 non_flat_gravity_mp;
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern void approach_float(void *, f32, f32);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_sub(f32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_along_mp(void *, void *);
extern void hero_set_velocity_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_stop_at_ledge_mp(void *, f32, f32, f32);

/* State handler for a melee attack step: lunges at the target with a speed that depends on the
   distance and the attack's row in the attack table, turns towards the target or stick, and
   moves the hero. */
void hero_state_attack_mp(HeroAttackView *ratchet)
{
    struct HeroAttackRow *attack;
    f32 distance;
    f32 e;
    f32 r;
    f32 reach;
    f32 range;
    f32 hi;
    f32 k;
    f32 angle;
    f32 angle_size;
    s32 turn;

    if (ratchet->anim_changing != 0 || ratchet->anim_frame < (f32)hero_attack_table[ratchet->attack_record].hit_to) {
        ratchet->unk_469 = 2;
    }
    attack = &hero_attack_table[ratchet->attack_record];
    ratchet->target_speed = 0.0f;
    if (ratchet->unk_1064 != 0 && ratchet->state_timer < 3) {
        distance = vec_distance_xy(ratchet->unk_1064 + 0x10, ratchet->unk_A0);
        if (non_flat_gravity_mp != 0) {
            distance = vec_distance(ratchet->unk_1064 + 0x10, ratchet->unk_A0);
        }
        distance = distance - 0.5f;
        if (distance < 0.0f) {
            distance = 0.0f;
        }
        if (attack->step == 0) {
            reach = 0.75f;
            range = 0.800000012f;
            hi = 4.0f;
        } else if (attack->step == 1) {
            reach = 0.600000024f;
            range = 1.70000005f;
            hi = 4.0f;
        } else {
            reach = 1.29999995f;
            range = 1.70000005f;
            hi = 1.89999998f;
        }
        if (fabs_asm(e = distance - reach) < range + 3.0f) {
            r = e / 0.899999976f;
            if (hi < r) {
                r = hi;
            }
            if (1.0f < r) {
                ratchet->attack_speed_scale = r;
            }
        }
    }
    switch (attack->step) {
    case 0:
        if (ratchet->anim_frame < 18.0f) {
            ratchet->target_speed = ratchet->attack_speed_scale * 0.088000007f;
        }
        break;
    case 1:
        if (ratchet->anim_changing != 0 || ratchet->anim_frame < 9.0f) {
            if (8.0f < ratchet->anim_frame) {
                ratchet->target_speed = ratchet->attack_speed_scale * 0.0600000024f;
            } else if (7.0f < ratchet->anim_frame) {
                ratchet->target_speed = ratchet->attack_speed_scale * 0.0900000036f;
            } else {
                ratchet->target_speed = ratchet->attack_speed_scale * 0.114000008f;
            }
        }
        break;
    case 2:
        if (ratchet->anim_changing != 0 || ratchet->anim_frame < 12.0f) {
            ratchet->target_speed = ratchet->attack_speed_scale * 0.0740000084f;
        }
        break;
    }
    approach_float(&ratchet->anim_speed, 1.0f, 0.200000003f);
    if (ratchet->heading_locked != 0 || ratchet->unk_1064 != 0) {
        if (ratchet->gravity_mode != 0) {
            angle = hero_local_heading_mp(ratchet, &ratchet->attack_dir, 0);
        } else {
            angle = angle_sub(ratchet->attack_target_yaw, ratchet->unk_B8);
        }
        angle_size = fabs_asm(angle);
        if (attack->step == 1 && 0.0f < angle) {
            ratchet->anim_speed = 1.0f / (angle_size + 1.0f);
        }
        ratchet->move_yaw = ratchet->attack_target_yaw;
        ratchet->move_dir = ratchet->attack_dir;
        hero_turn_towards_mp(ratchet, 0, 0.0720000044f, 0.288000017f, 0.3385939f);
    } else {
        turn = 1;
        if (attack->step == 1 && ratchet->anim_changing == 0 && 7.0f < ratchet->anim_frame) {
            turn = 0;
        }
        if (turn) {
            hero_auto_aim_mp(ratchet, 5.0f, 0.785398185f, 0.785398185f);
        }
    }
    hero_approach_speed_mp(ratchet, 0.0148000009f, 0.0112000005f);
    if (ratchet->heading_locked != 0) {
        if (ratchet->gravity_mode != 0) {
            hero_set_velocity_along_mp(ratchet, &ratchet->attack_dir);
        } else {
            hero_set_velocity_mp(ratchet, ratchet->attack_target_yaw);
        }
    } else {
        hero_set_velocity_mp(ratchet, 99999.0f);
    }
    if (ratchet->air_frames != 0) {
        hero_apply_gravity_mp(ratchet, ratchet->unk_120, ratchet->unk_160, 0.0100000007f);
    } else {
        hero_apply_gravity_mp(ratchet, ratchet->unk_120, ratchet->unk_120, 0.0216000006f);
    }
    hero_stop_at_ledge_mp(ratchet, 3.70000005f, 0.0f, 0.349999994f);
}
/* localdecomp:end func_L39_0064E3B0 */
