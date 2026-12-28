#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_0064BB08 */
#include "vu0.h"


extern struct HeroAttackRow hero_attack_table_l39_us[];
extern s32 non_flat_gravity_mp_us;
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_distance_us(void *, void *);
extern void approach_float_us(void *, f32, f32);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_sub_us(f32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_along_mp(void *, void *);
extern void hero_set_velocity_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_stop_at_ledge_mp(void *, f32, f32, f32);

/* State handler for a melee attack step: lunges at the target with a speed that depends on the
   distance and the attack's row in the attack table, turns towards the target or stick, and moves
   the hero. */
void hero_state_attack_mp_us(HeroAttackView *p)
{
    struct HeroAttackRow *t;
    f32 d;
    f32 e;
    f32 r;
    f32 lo;
    f32 range;
    f32 hi;
    f32 k;
    f32 a;
    f32 b;
    s32 turn;

    if (p->anim_changing != 0 || p->anim_frame < (f32)hero_attack_table_l39_us[p->attack_record].hit_to) {
        p->unk_469 = 2;
    }
    t = &hero_attack_table_l39_us[p->attack_record];
    p->target_speed = 0.0f;
    if (p->unk_1064 != 0 && p->state_timer < 4) {
        d = vec_distance_xy_us(p->unk_1064 + 0x10, p->unk_A0);
        if (non_flat_gravity_mp_us != 0) {
            d = vec_distance_us(p->unk_1064 + 0x10, p->unk_A0);
        }
        d = d - 0.5f;
        if (d < 0.0f) {
            d = 0.0f;
        }
        if (t->step == 0) {
            lo = 0.75f;
            range = 0.800000012f;
            hi = 4.0f;
        } else if (t->step == 1) {
            lo = 0.600000024f;
            range = 1.70000005f;
            hi = 4.0f;
        } else {
            lo = 1.29999995f;
            range = 1.70000005f;
            hi = 1.89999998f;
        }
        if (fabs_asm(e = d - lo) < range + 3.0f) {
            r = e / 0.899999976f;
            if (hi < r) {
                r = hi;
            }
            if (1.0f < r) {
                p->attack_speed_scale = r;
            }
        }
    }
    switch (t->step) {
    case 0:
        if (p->anim_frame < 18.0f) {
            p->target_speed = p->attack_speed_scale * 0.07333333790302277f;
        }
        break;
    case 1:
        if (p->anim_changing != 0 || p->anim_frame < 9.0f) {
            if (8.0f < p->anim_frame) {
                p->target_speed = p->attack_speed_scale * 0.05000000447034836f;
            } else if (7.0f < p->anim_frame) {
                p->target_speed = p->attack_speed_scale * 0.07500000298023224f;
            } else {
                p->target_speed = p->attack_speed_scale * 0.0949999988079071f;
            }
        }
        break;
    case 2:
        if (p->anim_changing != 0 || p->anim_frame < 12.0f) {
            p->target_speed = p->attack_speed_scale * 0.06166667118668556f;
        }
        break;
    }
    approach_float_us(&p->anim_speed, 1.0f, 0.200000003f);
    if (p->heading_locked != 0 || p->unk_1064 != 0) {
        if (p->gravity_mode != 0) {
            a = hero_local_heading_mp(p, &p->attack_dir, 0);
        } else {
            a = angle_sub_us(p->attack_target_yaw, p->unk_B8);
        }
        b = fabs_asm(a);
        if (t->step == 1 && 0.0f < a) {
            p->anim_speed = 1.0f / (b + 1.0f);
        }
        p->move_yaw = p->attack_target_yaw;
        p->move_dir = p->attack_dir;
        hero_turn_towards_mp_us(p, 0, 0.05000000074505806f, 0.20000000298023224f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
    } else {
        turn = 1;
        if (t->step == 1 && p->anim_changing == 0 && 7.0f < p->anim_frame) {
            turn = 0;
        }
        if (turn) {
            hero_auto_aim_mp(p, 5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        }
    }
    hero_approach_speed_mp(p, 0.010277777910232544f, 0.007777777966111898f);
    if (p->heading_locked != 0) {
        if (p->gravity_mode != 0) {
            hero_set_velocity_along_mp(p, &p->attack_dir);
        } else {
            hero_set_velocity_mp(p, p->attack_target_yaw);
        }
    } else {
        hero_set_velocity_mp(p, 99999.0f);
    }
    if (p->air_frames != 0) {
        hero_apply_gravity_mp(p, p->unk_120, p->unk_160, 0.0069444444961845875f);
    } else {
        hero_apply_gravity_mp(p, p->unk_120, p->unk_120, 0.015000000596046448f);
    }
    hero_stop_at_ledge_mp(p, 3.70000005f, 0.0f, 0.349999994f);
}
/* localdecomp:end func_L39_0064BB08 */
