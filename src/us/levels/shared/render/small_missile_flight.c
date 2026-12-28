#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `small_missile_flight` in src/levels/shared/render/shield_shell_draw.c: age
 * 0x33 -> 0x3D and 0xD -> 0x10, 0.02 -> 1/60, accel no longer scaled by 1.44, steering 0.036/0.24
 * -> 0.03/0.2.
 */
#include "vu0.h"
#include "structs/render_types.h"

extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *out, void *in, f32 s);

/* localdecomp:start func_L01_00343330 */
typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 trail[4];      /* 0x10..0x4F: position history, newest first */
    u8 *target;           /* 0x50 */
    s32 state;           /* 0x54 */
    f32 wander_a;         /* 0x58 */
    f32 wander_b;         /* 0x5C */
    f32 speed;            /* 0x60 */
    f32 phase64;          /* 0x64 */
    f32 max_speed;        /* 0x68 */
    s16 light;            /* 0x6C (low half: puff counter) and 0x6E (light handle) */
    s16 light_h;
    f32 accel;            /* 0x70 */
    f32 dmg;           /* 0x74 */
    u8 rgba[4];           /* 0x78 */
    u8 search;            /* 0x7C */
    u8 trail_timer;       /* 0x7D */
    u16 life;             /* 0x7E */
    u8 weave;             /* 0x80 */
    u8 unk_81;            /* 0x81 */
    u8 pad82[2];
    f32 weave_phase;      /* 0x84 */
    f32 weave_rate;       /* 0x88 */
} SmallMissileVars;
extern s32 level_custom_gravity_us;
extern s32 gravity_cylinder_mode;
extern vu0_q hero_position_us;
extern s32 carry_platform_us;
extern u8 *coll_hit_moby_us[];
extern u8 coll_resolved_position_us[];
extern s32 hero_moby[];
extern s16 hero_on_gravity_boots_us[];
extern SmallMissileSmokePair D_L01_001DD320_00343330 __attribute__((section(".data")));
extern struct Hero hero_us;
extern u8 *ball_touched_mobys_us[];
extern s32 random_next_us(void);
extern void ReleaseDeadOrExpiredSlots(s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 timer_tick_us(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void carry_vector_if_platform(void *, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, s32);
extern s32 target_claimed_free(s32, struct Moby *);
extern void target_claim(s32, struct Moby *, s32);
extern s32 coll_sphere_push(f32, void *, s32, struct Moby *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern void weapon_shock_mod_us(u8 *, s32, u8 *);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void moby_level_up(void *, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void missile_spring_turn(void *, void *, void *, void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern s32 hero_ground_carry_check(void);
extern u8 *particle_spawn_rising_smoke_us(struct Moby *, u8 *, s32, s32, s32, f32);
extern void projectile_curve_release(s32);
extern void target_claims_release(s32);
extern void projectile_curve_update(s32, void *, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void small_missile_draw_callback(char *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} SmallMissileFlightData;


/* Updates a small missile: on the first step it sets up its basis and position history;
   afterwards it looks for a target, weaves, moves, times out or leaves the map, hits what is in
   its way, steers toward the target with a wandering aim point, and leaves puffs behind. */
void small_missile_flight_us(struct Moby *self) {
    SmallMissileVars *v = self->pvar;
    vu0_v4 oldpos;
    vu0_v4 vA0 = { 0.0f, 0.0f, 1.0f, 0.0f };
    vu0_v4 vB0 = { -0.3f };
    vu0_v4 tmpC0;
    ShieldShellDrawInfo info;
    s32 tmp110, tmp114, tmp118;
    s32 k, hit, flag;
    f32 d, len, travelled;

    vB0.w = 1.0f;
    ReleaseDeadOrExpiredSlots((s32)self);
    self->state_time += 1;
    switch (self->state) {
    case 0: {
        s32 r;
        self->state = 1;
        r = random_next_us();
        v->phase64 = 0.0f;
        v->light = r % 2;
        vec_set_length_us(self->matrix, v, 1.0f);
        vec3_cross_us(&self->matrix[1], self->matrix, &vA0);
        vec_set_length_us(&self->matrix[1], &self->matrix[1], 1.0f);
        vec3_cross_us(&self->matrix[2], &self->matrix[1], self->matrix);
        vec_rotate_by_matrix_us(&vB0, &vB0, self->matrix);
        vec_copy_unless_flag(&self->position, &self->position);
        carry_vector_if_platform(v, v);
        vec_add_ab(&vB0, &vB0, &self->position);
        vec_set_length_us(&tmpC0, &vB0, 0.01f);
        v->trail[0] = vB0;
        for (k = 1; k < 4; k++) {
            vec_add_ab(&v->trail[k], &v->trail[k - 1], &tmpC0);
        }
        v->trail_timer = 2;
    }
    case 1:
    /* 343D7C: per-frame update */
    v->phase64 = v->phase64 - 0.1f;
    if (v->phase64 <= -8.0f) {
        v->phase64 = v->phase64 + 8.0f;
    }
    if (v->target != 0) {
        if (v->search == 0) {
            if ((s8)v->target[0x20] < 0 || ((struct Moby *)v->target)->collision == 0 || v->target == self) {
                v->target = 0;
            }
            if (v->target == 0) {
                s32 cnt, i;
                if (v->weave != 0 && self->state_time >= 0x3D) {
                    cnt = ball_damage_us(&self->position, 0, 30.0f, self, 0);
                } else {
                    cnt = ball_damage_us(&self->position, 0, 15.0f, self, 0);
                }
                for (i = 0; i < cnt; i++) {
                    struct Moby *obj = ball_touched_mobys_us[i];
                    s16 cls;
                    if (!(obj->mode_flags & 0x1000)) {
                        continue;
                    }
                    cls = obj->oclass;
                    if (cls == 0xA7E || cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                        continue;
                    }
                    if (obj == hero_us.body_moby) {
                        continue;
                    }
                    if (obj->pclass->kind != 5) {
                        continue;
                    }
                    if (target_claimed_free((s32)((HeroPlayerMobyView *)(&hero_us))->player, obj) != 0) {
                        target_claim((s32)((HeroPlayerMobyView *)(&hero_us))->player, obj, 0xC8);
                        v->target = obj;
                        break;
                    }
                }
            }
        }
    }
    oldpos = self->position;
    vec_set_length_us(self->matrix, v, 1.0f);
    vec3_cross_us(&self->matrix[1], self->matrix, &vA0);
    vec_set_length_us(&self->matrix[1], &self->matrix[1], 1.0f);
    vec3_cross_us(&self->matrix[2], &self->matrix[1], self->matrix);
    if (v->weave != 0) {
        f32 k1 = DEG_TO_RAD(1.0f);
        len = vec_length_us(v);
        info.v.a = self->matrix[0];
        v->weave_phase = angle_add_us(v->weave_phase, v->weave_rate * k1);
        vec_rotate_axis_us(v, &info.v.a, &self->matrix[1], v->weave_phase * k1);
        vec_rotate_axis_us(v, v, &self->matrix[2], v->weave_phase * k1);
        vec_set_length_us(v, v, len);
    }
    vec_add_ba(&self->position, &self->position, v);
    tmp110 = v->life;
    if (timer_tick_us(&tmp110) != 0) {
        self->state = 2;
        self->mode_flags |= 0x41;
    }
    v->life = tmp110;
    if (self->position.x < 2.0f || self->position.x > 1021.0f
        || self->position.y < 2.0f || self->position.y > 1021.0f
        || self->position.z < 2.0f || self->position.z > 1021.0f) {
        self->state = 2;
        self->position = oldpos;
        self->mode_flags |= 0x41;
    }
    vB0.x = -0.3f; vB0.y = 0.0f; vB0.z = 0.0f; vB0.w = 1.0f;
    vec_rotate_by_matrix_us(&vB0, &vB0, self->matrix);
    vec_add_ab(&vB0, &vB0, &self->position);
    vec_copy_unless_flag(&vB0, &vB0);
    self->matrix[1].y *= 0.5f;
    self->matrix[2].z *= 0.5f;
    hit = 0;
    if (v->weave != 0) {
        if (self->state_time >= 0x10) {
            if (coll_sphere_push(0.25f, &self->position, 0x10, self) != 0) {
                hit = 1;
            } else {
                hit = coll_line_us(&oldpos, &self->position, 0x10, self, 0) != 0;
            }
            if (hit && coll_hit_moby_us[0] != 0) {
                u16 hc = ((struct Moby *)coll_hit_moby_us[0])->oclass;
                s16 cls;
                /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
                if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                    hit = 0;
                }
            }
        }
    } else {
        if (coll_sphere_push(0.25f, &self->position, 0x10, self) != 0) {
            hit = 1;
        } else {
            hit = coll_line_us(&oldpos, &self->position, 0x10, self, 0) != 0;
        }
        if (hit && coll_hit_moby_us[0] != 0) {
            u16 hc = ((struct Moby *)coll_hit_moby_us[0])->oclass;
            s16 cls;
            /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
            if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                hit = 0;
            }
        }
    }
    if (hit) {
        s32 cnt, i;
        cnt = ball_damage_us(&self->position, 0, 1.0f, self, 0);
        for (i = 0; i < cnt; i++) {
            u16 fl = ((struct Moby *)ball_touched_mobys_us[i])->mode_flags;
            s16 cls;
            f32 dmg;
            if (!(fl & 0x1000)) {
                if (!(fl & 0x4000)) {
                    continue;
                }
                cls = ((struct Moby *)ball_touched_mobys_us[i])->oclass;
                if (cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                    continue;
                }
            }
            dmg = v->dmg;
            if (v->weave != 0) {
                damage_info_fill(&info.h.hit, (void *)self->parent, 0x110000, v, dmg);
            } else if (v->unk_81 != 0) {
                damage_info_fill(&info.h.hit, (void *)self->parent, 0x110000, v, dmg);
            } else {
                damage_info_fill(&info.h.hit, self, 0x110000, v, dmg);
            }
            info.h.hit.unk_18 = 5;
            info.h.hit.unk_19 = 3;
            info.h.hit.oclass = (u16)self->oclass;
            damage_queue(ball_touched_mobys_us[i], &info.h.hit);
            if (v->weave == 0) {
                weapon_shock_mod_us(ball_touched_mobys_us[i], 0xA2, (u8 *)self->parent);
            }
        }
        if (v->weave != 0) {
            moby_play_sound_us(0, 0, self);
            explosion_spawn_us(coll_resolved_position_us, 0, 1, 1, 1, 1, 1, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else {
            small_blast_spawn_us(self, coll_resolved_position_us, 0, 1.0f, 13.0f);
        }
        self->state = 2;
        self->mode_flags |= 0x41;
    }
    /* 3444C0: speed and steering */
    {
        f32 s;
        if (v->max_speed < v->speed) {
            s = v->max_speed * NTSC_FRAME_TIME;
        } else {
            s = v->speed * NTSC_FRAME_TIME;
        }
        vec_set_length_us(v, v, s);
    }
    v->speed = v->speed + v->accel;
    if (v->target != 0) {
        struct DamageRecord *r = moby_damage_record_us(v->target);
        moby_gravity_up(v->target, &info.v.a, 1);
        /* FAKEMATCH: extra temporary; the snapshot of `level_custom_gravity_us` only changes gcse's table size */
        flag = level_custom_gravity_us;
        if (r != 0 && flag == 0) {
            vec_scale_us(&info.v.aim, v->target + 0xE0, ((SmallMissileFlightData *)r)->unk_10);
            vec_add_ab(&info.v.aim, &info.v.aim, v->target + 0x10);
        } else if (flag != 0) {
            moby_level_up(self, &info.v.dir);
            vec_set_length_us(&info.v.dir, &info.v.dir, 1.0f);
            vec_add_ab(&info.v.aim, &info.v.dir, v->target + 0x10);
        } else {
            info.v.aim = ((struct Moby *)v->target)->position;
        }
        d = vec_distance_us(&self->position, &info.v.aim);
        if (v->rgba[3] != 0) {
            if (d < 1.5f) {
                d = 0.0f;
            }
        } else if (d < 0.25f) {
            d = 0.0f;
        }
        if (level_custom_gravity_us == 0 && gravity_cylinder_mode == 0 && hero_on_gravity_boots_us[0] == 0) {
            info.v.aim.y += fast_sin_us(v->wander_b) * (d * 0.749f > 0.749f ? 0.749f : d * 0.749f);
            info.v.aim.x -= fast_cos_us(v->wander_b) * (d * 0.751f > 0.751f ? 0.751f : d * 0.751f);
            info.v.aim.z += (fast_sin_us(v->wander_a) + 1.0f) * (d * 0.5f > 0.5f ? 0.5f : d * 0.5f);
        }
        if (v->rgba[3] != 0) {
            missile_spring_turn(&self->position, v, &info.v.aim, &v->state, &info.v.a, 0, 0.03f, 0.2f, 0.0f, 1.0f);
        } else {
            missile_spring_turn(&self->position, v, &info.v.aim, &v->state, &info.v.a, 0, 0.03f, 0.2f, 0.0f, 0.25f);
        }
    }
    travelled = vec_distance_us(&self->position, &oldpos);
    info.v.a.w = -1.0f;
    tmp114 = v->rgba[2];
    if (timer_tick_us(&tmp114) != 0 || v->rgba[2] == 0) {
        info.t.pair = D_L01_001DD320_00343330;
        if (!(v->weave != 0 && vec_distance_squared(&self->position, &hero_position_us) > 900.0f) && hero_ground_carry_check() == 0) {
            particle_spawn_rising_smoke_us(self, (u8 *)&info.v.a, info.t.pair.v[v->light % 2], v->rgba[0], v->rgba[1], travelled * 0.5f);
        }
        v->light = v->light + 1;
    }
    v->rgba[2] = (u8)tmp114;
    v->wander_b = angle_add_us(v->wander_b, rand_range_us(0.01f, 0.1f));
    v->wander_a = angle_sub_us(v->wander_a, rand_range_us(0.025f, 0.25f));
    tmp118 = v->trail_timer;
    if (carry_platform_us != 0) {
        for (k = 3; k > 0; k--) {
            vu0_v4 *p = &v->trail[k];
            p[0] = p[-1];
            vec_copy_unless_flag(p, p);
        }
        v->trail[0] = vB0;
    } else if (timer_tick_us(&tmp118) != 0) {
        for (k = 3; k > 0; k--) {
            v->trail[k] = v->trail[k - 1];
        }
        v->trail[0] = vB0;
        tmp118 = 2;
    }
    v->trail_timer = (u8)tmp118;
    break;
    case 2:
        projectile_curve_release(v->light_h);
        target_claims_release(hero_moby[0]);
        moby_remove_us((void *)self);
        return;
    }
    if (self != 0 && self->state != 0xFE && self->state != 0xFD) {
        vec_copy_unless_flag(&self->position, &self->position);
        carry_vector_if_platform(v, v);
        projectile_curve_update(v->light_h, v, 0);
    }
    draw_callback_add((void (*)(void *))small_missile_draw_callback, self);
    /* FAKEMATCH: 25 empty asm statements only raise gcse's insn count (expression hash table 451 -> 463 buckets),
       so PRE makes &vB0's reaching register first and its spill slot is 0x11C as retail */
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
}
/* localdecomp:end func_L01_00343330 */
