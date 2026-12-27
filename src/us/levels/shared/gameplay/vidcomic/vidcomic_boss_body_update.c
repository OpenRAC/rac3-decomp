#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/shared_effects_records.h"
#include "common.h"
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
extern void vec_set_length_us(void *, void *, f32);


/* localdecomp:start func_L31_0034B368 */
#include "vu0.h"





typedef struct VidcomicBossVars {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage_record;
    /* 0x070 */ u8  pulse[0x7];
    /* 0x077 */ u8  unk_77;
    /* 0x078 */ u8  pad78[0x60];
    /* 0x0D8 */ s32  hit_cooldown;
    /* 0x0DC */ u8  padDC[0x34];
    /* 0x110 */ u8  unk_110[0xC];
    /* 0x11C */ s32  unk_11C;
    /* 0x120 */ u8  pad120[0x20];
    /* 0x140 */ u8  velocity[0x10];
    /* 0x150 */ struct Moby * moby;
    /* 0x154 */ s32  unk_154;
} VidcomicBossVars;


extern u8 hero_position_us[];
extern s32 D_L31_001DD1F0_0034B368;
__asm__(".extern D_L31_001DD1F0_0034B368, 4");
extern f32 D_L31_001DD254_0034B368;
__asm__(".extern D_L31_001DD254_0034B368, 4");
extern s32 D_L31_001DD298_0034B368;
__asm__(".extern D_L31_001DD298_0034B368, 4");
extern f32 vidcomic_boss_bound_radius_us;
__asm__(".extern D_L31_001DD2DC, 4");
extern vu0_v4 vidcomic_boss_center_us __attribute__((section(".sdata")));
extern f32 vidcomic_boss_meter_top_value_us;
extern f32 vidcomic_boss_meter_top_max_us;
extern f32 vidcomic_boss_meter_middle_value_us;
extern f32 vidcomic_boss_meter_middle_max_us;
extern f32 vidcomic_boss_meter_bottom_value_us;
extern f32 vidcomic_boss_meter_bottom_max_us;

extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update_us(void *, void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void func_003BF4F8(void *, void *);
extern void moby_empty_update_15(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern int func_L30_0034C9F8_0034B368(void *, float);
extern f32 vec_distance_us(void *, void *);
extern s32 timer_tick_us(void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void func_L31_0040FFB0(void *);
extern s32 moby_set_state(void *, s32, s32);

/* Per-frame upkeep of the boss's body: takes damage from hits, plays a sound when the head leaves
   view near the hero, switches to the dying state once health is gone and both ends are in view,
   makes every joint damaging, updates the animation and health meter, and sets the bounding
   sphere around the body. */
void vidcomic_boss_body_update_us(struct Moby *m) {
    VidcomicBossVars *v = m->pvar;
    struct MobyHit *hit;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 dir;
    vu0_v4 pos;
    s32 i;
    u8 st;

    hit = damage_queue_get(m, 0x10000, 0);
    moby_colour_pulse_update_us(m, v->pulse);
    if (hit != 0) {
        if (0.0f < hit->damage && m->state != 0x42 && hit->attacker != 0) {
            s16 c = hit->attacker->oclass;
            if ((c == 0x1363 || c == 0x1EF9 || c == 0x15C6) && v->hit_cooldown == 0) {
                v->damage_record.health -= hit->damage;
                if (!(v->damage_record.health <= 0.0f)) {
                    class_sound_play(2, 0, hit->attacker ? (s32)hit->attacker : (s32)m, 0x165E);
                    v->unk_77 = 0xFF;
                    func_003BF4F8(m, v->pulse);
                    v->hit_cooldown = D_L31_001DD298_0034B368;
                    moby_empty_update_15(m, hit);
                    if (m->cur_seq != 1) {
                        moby_anim_blend_us(m, 1, 0, (D_L31_001DD1F0_0034B368));
                    }
                }
            }
        }
        m->hit = 0xFF;
    }
    moby_point_position_us(m, 0, &a);
    if (func_L30_0034C9F8_0034B368(&a, 1.5f)) {
        v->unk_11C = 1;
    } else {
        if (v->unk_11C != 0) {
            struct HeroPositionRecord *hero = hero_position_us;
            if (vec_distance_us(&a, hero) < 30.0f) {
                class_sound_play(6, 0, hero->owner, 0x165E);
            }
        }
        v->unk_11C = 0;
    }
    moby_point_position_us(m, 0x1E, &b);
    st = m->state;
    if (st != 0x42 && st != 4 && st != 0xFE && st != 0xFD && v->damage_record.health <= 0.0f) {
        if (func_L30_0034C9F8_0034B368(&a, 1.5f) && func_L30_0034C9F8_0034B368(&b, 1.5f)) {
            moby_set_state(m, 4, -1);
        }
    }
    timer_tick_us(&v->hit_cooldown);
    timer_tick_us(v->unk_110);
    st = m->state;
    if (st != 0x42 && st != 4 && st != 1 && st != 5 && st != 6 && st != 0xFD && st != 0xFE && v->hit_cooldown == 0) {
        for (i = 0; i < 0x1F; i++) {
            moby_point_position_us(m, i, &pos);
            vec_sub_ba(&dir, hero_position_us, &pos);
            vec_set_length_us(&dir, &dir, 1.0f);
            vidcomic_ball_damage((s32)m, (u8 *)&dir, 1, -1, (s32)&pos, 0, (f32)v->damage_record.damage,
                              D_L31_001DD254_0034B368 * m->scale / m->pclass->scale);
        }
    }
    if (v->moby != 0) {
        if ((u8)(v->moby->state + 3) < 2) {
            v->moby = 0;
        } else {
            vidcomic_move_with_gravity(v->moby, (u8 *)v->moby + 0x10, v->velocity, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
    }
    if (m->anim_flags & 2) {
        st = m->state;
        if (st == 4 || st == 0x42) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, (D_L31_001DD1F0_0034B368));
            }
        } else if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, (D_L31_001DD1F0_0034B368));
        }
    }
    if (v->unk_154 == 0 && (st = m->state) != 0x42 && st != 4 && st != 0 && st != 5 && st != 6) {
        s32 third = v->damage_record.max_health / 3;
        vidcomic_boss_meter_top_max_us = third;
        vidcomic_boss_meter_middle_max_us = third;
        vidcomic_boss_meter_bottom_max_us = (f32)v->damage_record.max_health - vidcomic_boss_meter_top_max_us - vidcomic_boss_meter_middle_max_us;
        vidcomic_boss_meter_top_value_us = v->damage_record.health - vidcomic_boss_meter_top_max_us - vidcomic_boss_meter_bottom_max_us;
        if (vidcomic_boss_meter_top_value_us < 0.0f) {
            vidcomic_boss_meter_top_value_us = 0.0f;
        }
        vidcomic_boss_meter_middle_value_us = v->damage_record.health - vidcomic_boss_meter_bottom_max_us;
        if (vidcomic_boss_meter_middle_value_us > vidcomic_boss_meter_middle_max_us) {
            vidcomic_boss_meter_middle_value_us = vidcomic_boss_meter_middle_max_us;
        } else if (vidcomic_boss_meter_middle_value_us < 0.0f) {
            vidcomic_boss_meter_middle_value_us = 0.0f;
        }
        vidcomic_boss_meter_bottom_value_us = v->damage_record.health;
        if (vidcomic_boss_meter_bottom_value_us > vidcomic_boss_meter_bottom_max_us) {
            vidcomic_boss_meter_bottom_value_us = vidcomic_boss_meter_bottom_max_us;
        } else if (vidcomic_boss_meter_bottom_value_us < 0.0f) {
            vidcomic_boss_meter_bottom_value_us = 0.0f;
        }
    } else if (v->unk_154 == 0) {
        vidcomic_boss_meter_top_max_us = 0.0f;
    }
    m->bsphere.x = vidcomic_boss_center_us.x * 1024.0f;
    m->bsphere.y = vidcomic_boss_center_us.y * 1024.0f;
    m->bsphere.z = vidcomic_boss_center_us.z * 1024.0f;
    m->bsphere.w = vidcomic_boss_bound_radius_us * 1024.0f;
    mat3_from_euler_vu0_us(&m->matrix[0], &m->rotation);
    func_L31_0040FFB0(m);
}
/* localdecomp:end func_L31_0034B368 */
