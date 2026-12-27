#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `homing_rocket_home` in src/levels/shared/weapons/homing_rocket_trail.c: the
 * retarget timer threshold and its random range (0x29, 0x14..0x28 against 0x22, 0x11..0x21).
 */

/* localdecomp:start func_L12_003D38C0 */
#include "vu0.h"
extern struct Hero hero_us;
extern vu0_v4 hero_beam_target_block_us;
extern vu0_v4 hero_lead_velocity_us;
__asm__(".extern D_L12_001DEFB4, 4");
extern f32 homing_rocket_cruise_turn_rate_us;
__asm__(".extern D_L12_001DEFB8, 4");
extern f32 homing_rocket_cruise_step_us;
__asm__(".extern D_L12_001DEFBC, 4");
extern f32 homing_rocket_approach_distance_us;
__asm__(".extern D_L12_001DEFC0, 4");
extern f32 homing_rocket_approach_height_us;
__asm__(".extern D_L12_001DEFC8, 4");
extern f32 homing_rocket_approach_turn_rate_us;
__asm__(".extern D_L12_001DEFCC, 4");
extern f32 homing_rocket_final_distance_us;
__asm__(".extern D_L12_001DEFD4, 4");
extern f32 homing_rocket_vehicle_turn_rate_us;
__asm__(".extern D_L12_001DEFD8, 4");
extern f32 homing_rocket_hover_turn_rate_us;
__asm__(".extern D_L12_001DEFDC, 4");
extern f32 homing_rocket_hover_direct_distance_us;
__asm__(".extern D_L12_001DEFE0, 4");
extern f32 homing_rocket_hover_step_us;
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 rand_int_us(s32, s32);
extern f32 vec_length_xy_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void homing_rocket_turn(void *, void *, void *, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x6D0];
    /* 0x6D0 */ u8 *unk_6D0;
} HomingRocketHomeVars;


/* Picks the point the rocket heads for this frame, leading a moving hero and keeping some height
   while far away, sets its state from the remaining distance and steers it. It drops the target
   if it is gone or, in state 1, already passed. */
void homing_rocket_home_us(struct Moby *o, struct HomingRocketVars *p) {
    vu0_v4 dir;
    vu0_v4 delta;
    vu0_v4 goal;
    vu0_v4 point;
    u8 *e;
    struct Moby *ride;
    struct DamageRecord *info;
    struct HomingRocketHomeTgt *tgt;
    s32 riding1A17;
    s32 riding;
    f32 d;
    f32 len;
    f32 k;

    riding1A17 = 0;
    riding = 0;
    e = (u8 *)p->target;
    if (e == 0) {
        if ((u32)(o->state - 2) >= 2) {
            return;
        }
        goal = p->goal;
    } else {
        struct Hero *h = &hero_us;

        if (e == (u8 *)h->body_moby) {
            if (h->health <= 0) {
                p->target = 0;
                return;
            }
            ride = h->vehicle_moby;
            if (ride != 0) {
                goal = h->body_center;
                if (ride->oclass == 0x1A17) {
                    riding1A17 = 1;
                } else {
                    riding = 1;
                }
            }
            if (riding1A17 == 0 && (riding != 0 || o->state == 3 || o->state == 2)) {
                goal = hero_beam_target_block_us;
            } else {
                if (riding1A17 != 0) {
                    struct Hero *hero = &hero_us;

                    vec_scale_us(&dir, ((HomingRocketHomeVars *)hero->vehicle_moby->pvar)->unk_6D0 + 0xC0, 0.5f);
                } else {
                    dir = hero_lead_velocity_us;
                }
                d = vec_distance_us(&hero_beam_target_block_us, &o->position);
                vec_scale_us(&delta, &dir, d / p->unk_38);
                delta.z = 0.0f;
                vec_add_ab(&goal, &hero_beam_target_block_us, &delta);
                vec_sub_ab(&delta, &goal, &o->position);
                vec_sub_ab(&dir, &hero_beam_target_block_us, &o->position);
                if (vec3_dot_us(&delta, &dir) < 0.3f) {
                    goal = hero_beam_target_block_us;
                }
            }
        } else {
            info = moby_damage_record_us(e);
            if (info != 0 && *(f32 *)info <= 0.0f) {
                p->target = 0;
                return;
            }
            tgt = p->target;
            if (tgt == 0 || tgt->unk_20 == 0xFE || tgt->unk_20 == 0xFD) {
                p->target = 0;
                return;
            }
            goal = tgt->goal;
            if (info != 0) {
                goal.z = goal.z + info->aim_height;
            }
        }
        p->goal = goal;
    }
    vec_sub_ab(&delta, &goal, &o->position);
    if (riding1A17 == 0 && o->state == 1) {
        if (vec3_dot_us(&delta, o->matrix) < 0.0f) {
            p->target = 0;
            if (p->timer_24 >= 0x29) {
                p->timer_24 = rand_int_us(0x14, 0x28);
            }
            return;
        }
    }
    if (riding1A17 != 0) {
        if (vec_length_xy_us(&delta) < homing_rocket_hover_direct_distance_us) {
            point = goal;
        } else {
            vec_set_length_us(&point, &delta, homing_rocket_hover_step_us);
            vec_add_ab(&point, &point, &o->position);
            point.z = goal.z + homing_rocket_hover_step_us;
        }
        k = homing_rocket_hover_turn_rate_us;
    } else if (riding != 0) {
        point = goal;
        k = homing_rocket_vehicle_turn_rate_us;
    } else {
        len = vec_length_xy_us(&delta);
        if (len < homing_rocket_final_distance_us) {
            if (o->state != 3) {
                moby_set_state(o, 3, -1);
            }
            point = goal;
            k = homing_rocket_approach_turn_rate_us;
        } else if (len < homing_rocket_approach_distance_us) {
            if (o->state == 1) {
                o->collision = 0;
                moby_set_state(o, 2, -1);
            }
            vec_set_length_us(&point, &delta, homing_rocket_cruise_step_us);
            vec_add_ab(&point, &point, &o->position);
            point.z = goal.z + homing_rocket_approach_height_us;
            k = homing_rocket_approach_turn_rate_us;
        } else {
            if (homing_rocket_approach_distance_us + 0.25f < len) {
                if (o->state == 2) {
                    moby_set_state(o, 1, -1);
                }
            }
            vec_set_length_us(&point, &delta, homing_rocket_cruise_step_us);
            vec_add_ab(&point, &point, &o->position);
            point.z = goal.z + homing_rocket_cruise_step_us;
            k = homing_rocket_cruise_turn_rate_us;
        }
    }
    homing_rocket_turn(o, p, &point, k);
}
/* localdecomp:end func_L12_003D38C0 */
