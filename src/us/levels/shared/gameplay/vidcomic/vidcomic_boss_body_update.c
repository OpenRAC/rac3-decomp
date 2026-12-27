#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "common.h"
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
extern void vec_set_length_us(void *, void *, f32);


/* localdecomp:start func_L31_0034B368 */
#include "vu0.h"

typedef struct {
    f32 pos[4];
    u8 pad10[0x10];
    u8 state;
    u8 pad21[0x3];
    VidcomicBossClass *cls;
    u8 pad28[0x4];
    f32 scale;
    u8 pad30[0x13];
    u8 cur_seq;
    u8 pad44[0x1C];
    u8 flags;
    u8 pad61[0x7];
    struct VidcomicBossVars *vars;
    u8 pad6C[0x3C];
    u8 hit;
    u8 padA9[0x17];
    u8 c0[0x30];
    u8 f0[0x10];
} VidcomicBossMoby;


typedef struct {
    u8 pad0[0x20];
    VidcomicBossMoby *moby;
    u8 pad24[0x8];
    f32 unk_2C;
} VidcomicBossHit;


typedef struct VidcomicBossVars {
    u8 pad0[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[0xE];
    u8 damage;
    u8 pad45[0x2B];
    u8 unk_70[0x7];
    u8 unk_77;
    u8 pad78[0x60];
    s32 unk_D8;
    u8 padDC[0x34];
    u8 unk_110[0xC];
    s32 unk_11C;
    u8 pad120[0x20];
    u8 velocity[0x10];
    struct Moby *moby;
    s32 unk_154;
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

extern VidcomicBossHit *damage_queue_get(void *, s32, s32);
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
void vidcomic_boss_body_update_us(VidcomicBossMoby *m) {
    VidcomicBossVars *v = m->vars;
    VidcomicBossHit *hit;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 dir;
    vu0_v4 pos;
    s32 i;
    u8 st;

    hit = damage_queue_get(m, 0x10000, 0);
    moby_colour_pulse_update_us(m, v->unk_70);
    if (hit != 0) {
        if (0.0f < hit->unk_2C && m->state != 0x42 && hit->moby != 0) {
            s16 c = ((struct Moby *)hit->moby)->oclass;
            if ((c == 0x1363 || c == 0x1EF9 || c == 0x15C6) && v->unk_D8 == 0) {
                v->unk_30 -= hit->unk_2C;
                if (!(v->unk_30 <= 0.0f)) {
                    class_sound_play(2, 0, hit->moby ? (s32)hit->moby : (s32)m, 0x165E);
                    v->unk_77 = 0xFF;
                    func_003BF4F8(m, v->unk_70);
                    v->unk_D8 = D_L31_001DD298_0034B368;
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
    if (st != 0x42 && st != 4 && st != 0xFE && st != 0xFD && v->unk_30 <= 0.0f) {
        if (func_L30_0034C9F8_0034B368(&a, 1.5f) && func_L30_0034C9F8_0034B368(&b, 1.5f)) {
            moby_set_state(m, 4, -1);
        }
    }
    timer_tick_us(&v->unk_D8);
    timer_tick_us(v->unk_110);
    st = m->state;
    if (st != 0x42 && st != 4 && st != 1 && st != 5 && st != 6 && st != 0xFD && st != 0xFE && v->unk_D8 == 0) {
        for (i = 0; i < 0x1F; i++) {
            moby_point_position_us(m, i, &pos);
            vec_sub_ba(&dir, hero_position_us, &pos);
            vec_set_length_us(&dir, &dir, 1.0f);
            vidcomic_ball_damage((s32)m, (u8 *)&dir, 1, -1, (s32)&pos, 0, (f32)v->damage,
                              D_L31_001DD254_0034B368 * m->scale / m->cls->unk_24);
        }
    }
    if (v->moby != 0) {
        if ((u8)(v->moby->state + 3) < 2) {
            v->moby = 0;
        } else {
            vidcomic_move_with_gravity(v->moby, (u8 *)v->moby + 0x10, v->velocity, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
    }
    if (m->flags & 2) {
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
        s32 third = v->unk_34 / 3;
        vidcomic_boss_meter_top_max_us = third;
        vidcomic_boss_meter_middle_max_us = third;
        vidcomic_boss_meter_bottom_max_us = (f32)v->unk_34 - vidcomic_boss_meter_top_max_us - vidcomic_boss_meter_middle_max_us;
        vidcomic_boss_meter_top_value_us = v->unk_30 - vidcomic_boss_meter_top_max_us - vidcomic_boss_meter_bottom_max_us;
        if (vidcomic_boss_meter_top_value_us < 0.0f) {
            vidcomic_boss_meter_top_value_us = 0.0f;
        }
        vidcomic_boss_meter_middle_value_us = v->unk_30 - vidcomic_boss_meter_bottom_max_us;
        if (vidcomic_boss_meter_middle_value_us > vidcomic_boss_meter_middle_max_us) {
            vidcomic_boss_meter_middle_value_us = vidcomic_boss_meter_middle_max_us;
        } else if (vidcomic_boss_meter_middle_value_us < 0.0f) {
            vidcomic_boss_meter_middle_value_us = 0.0f;
        }
        vidcomic_boss_meter_bottom_value_us = v->unk_30;
        if (vidcomic_boss_meter_bottom_value_us > vidcomic_boss_meter_bottom_max_us) {
            vidcomic_boss_meter_bottom_value_us = vidcomic_boss_meter_bottom_max_us;
        } else if (vidcomic_boss_meter_bottom_value_us < 0.0f) {
            vidcomic_boss_meter_bottom_value_us = 0.0f;
        }
    } else if (v->unk_154 == 0) {
        vidcomic_boss_meter_top_max_us = 0.0f;
    }
    m->pos[0] = vidcomic_boss_center_us.x * 1024.0f;
    m->pos[1] = vidcomic_boss_center_us.y * 1024.0f;
    m->pos[2] = vidcomic_boss_center_us.z * 1024.0f;
    m->pos[3] = vidcomic_boss_bound_radius_us * 1024.0f;
    mat3_from_euler_vu0_us(m->c0, m->f0);
    func_L31_0040FFB0(m);
}
/* localdecomp:end func_L31_0034B368 */
