#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_audio_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/audio_types.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `lava_stream_update`: 60 Hz values (no (n * 5 + 2) / 6 rescale of the two
 * particle lifetimes, w68 timer 8 for PAL's 7).
 */

/* localdecomp:start func_L01_00304A18 */
#include "vu0.h"


extern struct LavaStreamPoints *lava_stream_points_us;
__asm__(".extern D_L01_001DC604, 4");
extern struct CollResult coll_result_us;
extern u8 *ball_touched_mobys_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern struct Hero hero_us;
extern s32 player_bolts_us[];
extern struct ItemXp item_xp_us;
extern s32 level_current_us;
extern u8 moby_kill_counts_us[];
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_mode_bolt_scale_alt_us;
extern f32 challenge_mode_bolt_scale_by_level_us[];

extern s32 random_next_us(void);
extern s32 func_00382498(s32, s32);
extern f32 rand_range_us(f32, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 moby_is_class_500_to_540_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_release(s32);
extern void projectile_curve_update(s32, void *, void *);
extern void projectile_gravity(void *, void *, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, f32, s32, s16, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void death_list_add(void *, s32, void *);
extern void ice_block_spawn(void *);
extern void damage_record_state_set(void);
extern s32 moby_bolt_pct(u8 *, s32, s32);
extern s32 challenge_mode_active(void);
extern void lava_stream_smoke_spawn(void *, void *, void *);
extern void lava_pool_spawn(s32, f32 *, void *, void *);

/* Returns n scaled by the current level's factor (`challenge_mode_bolt_scale_by_level`, or
   `challenge_mode_bolt_scale_alt` in one case on level 7). */
static __inline__ s32 scale_00304C48(s32 n) {
    return (f32)n * ((level_current_us == 7 && annihilation_alt_scale_flag_us[0]) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[level_current_us]);
}

/* Returns the current weapon-table row number of item w. */
static __inline__ s32 slot_00304C48(s32 w) {
    return item_weapon_rows_us[w];
}

/* Returns the weapon-table row for item w at its current level. */
static __inline__ struct WeaponRow *row_00304C48(s32 w) {
    return weapon_table_l01_us + slot_00304C48(w);
}

/* FAKEMATCH: the -pi/4 lower bound of v30.y read through an inline helper (permuter-found); it moves the
   constant's load in sched1 so that sw $a0,0xe8($sp) issues after the +pi/4 constant, as retail. */
static __inline__ f32 negq_00304C48(void) {
    return -0.7853982f;
}

/* Zeroes the x, y and z of a vector. */
static __inline__ void xyzero_00304C48(vu0_v4 *v) {
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

/* Fills the damage record h for a Lava Gun hit with push d and damage dmg; from level 4 (V5) the
   hit carries different flags. */
static __inline__ void hitdesc_00304C48(void *h, void *self, void *d, f32 dmg) {
    if (row_00304C48(0x11)->level >= 4) {
        damage_info_fill(h, self, 0x11010000, d, dmg);
    } else {
        damage_info_fill(h, self, 0x1110000, d, dmg);
    }
}

/* Moves the Lava Gun's stream points and stops those that meet the world, with a splash. A moby
   that is hit takes damage, as do those near it; from level 4 (V5) a killing hit on a suitable
   enemy freezes it instead, and credits the gun with experience for it. */
void lava_stream_update_us(struct Moby *self) {
    struct LavaVars *s;
    s32 idx;
    s32 i;
    struct LavaStreamPoints *e;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 m40[4];
    struct Moby *t;
    struct DamageRecord *st;
    struct LavaStreamRecord *m;
    s32 n;
    s32 k;
    s32 nx;

    if (lava_stream_points_us == 0) {
        return;
    }
    s = self->pvar;
    idx = s->newest_point;
    for (i = 0; i < s->point_count; i++) {
        e = &lava_stream_points_us[idx];
        if (i != 0) {
            vec_copy_unless_flag(e, e);
        }
        if (e->curve_slot >= 0) {
            projectile_curve_update(e->curve_slot, &e->vel, e);
        }
        vec_add_ab(&v0, e, &e->vel);
        if (e->unk_34 == 0) {
            if (coll_line_us(e, &v0, 0x10, self, 0) != 0) {
                e->pos = *(vu0_q *)&coll_result_us.pos;
                qzero(&e->vel);
                vec_set_length_us(&v10, &coll_result_us.normal, 0.1f);
                vec_add_ba(e, e, &v10);
                e->unk_34 = 1;
                projectile_curve_release(e->curve_slot);
                e->curve_slot = -1;
                e->unk_20 = *(vu0_q *)&v10;
                vec_set_length_us(&v20, &v10, 0.01f);
                v30.x = rand_range_us(-0.7853982f, 0.7853982f);
                v30.y = rand_range_us(negq_00304C48(), 0.7853982f); /* FAKEMATCH: see negq_00304C48 */
                v30.z = rand_range_us(-0.7853982f, 0.7853982f);
                func_0038D328(m40, &v30);
                xyzero_00304C48(&m40[3]);
                vec4_transform_us(&v20, &v20, m40);
                if (row_00304C48(0x11)->level >= 4) {
                    if ((random_next_us() & 1) != 0) {
                        particle_spawn_cold_splash(e, &v20, (func_00382498(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, func_00382498(0x14, 0x50), 0);
                    }
                } else {
                    particle_spawn_spark_us(e, &v20, 0, -1.0f, 0.0f);
                }
                qzero(&v30);
                t = coll_result_us.moby;
                if (t != 0 && t != hero_us.body_moby && ((t->mode_flags & 0x1000) != 0 || (((u8 *)t->pclass))[0x46] == 5)) {
                    st = moby_damage_record_us(t);
                    if (st != 0 && *(f32 *)st <= row_00304C48(0x11)->damage && row_00304C48(0x11)->level >= 4 && moby_is_class_500_to_540_us(coll_result_us.moby) == 0) {
                        if (st->life_state == 3) {
                            LavaDamageRecord hit;
                            damage_info_fill_unpushed(&hit, coll_result_us.moby, 0x10010000, row_00304C48(0x11)->damage);
                            hit.unk_18 = 9;
                            damage_queue(coll_result_us.moby, &hit);
                            nx = idx - 1;
                        } else {
                            s32 bonus;
                            s32 bits;
                            s32 id;
                            s32 reward;
                            m = coll_result_us.moby;
                            class_sound_play(1, 0, self, 0xC59);
                            death_list_add(m, 5, damage_record_state_set);
                            ice_block_spawn(m);
                            bonus = (player_bolts_us[14] + 49) / 50;
                            id = (u16)m->uid;
                            bits = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
                            if (((id & 1) ? bits >> 4 : bits) & 8) {
                                reward = moby_bolt_pct(kill_bolt_pct_table_flagged_us, m->unk_B6, m->uid);
                            } else {
                                reward = moby_bolt_pct(kill_bolt_pct_table_us, m->unk_B6, m->uid);
                            }
                            reward <<= hero_us.bolt_mult_exp;
                            if (challenge_mode_active()) {
                                reward = scale_00304C48(reward);
                            }
                            item_xp_us.unk_44 += reward + bonus;
                            nx = idx - 1;
                        }
                    } else {
                        vu0_v4 dir;
                        LavaDamageRecord hit;
                        vec_sub_ba(&dir, &coll_result_us.moby->position, &self->position);
                        vec_set_length_us(&dir, &dir, 1.0f);
                        /* BUG: hit has no value yet. No effect, its first vector is written below. */
                        vec_set_length_us(&hit, &hit, 1.0f);
                        hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->damage);
                        hit.unk_00 = *(vu0_q *)&dir;
                        ((vu0_v4 *) &hit.unk_00)->w = 5627.925f;
                        hit.unk_20 = 1;
                        hit.unk_18 = 9;
                        hit.unk_19 = 1;
                        hit.oclass = coll_result_us.moby->oclass;
                        damage_queue(coll_result_us.moby, &hit);
                        if (s->sound_cooldown == 0) {
                            if (row_00304C48(0x11)->level >= 4) {
                                s->sound_cooldown = 8;
                                class_sound_play(1, 0, self, 0xC59);
                            } else {
                                s->sound_cooldown = 8;
                                class_sound_play(1, 0, self, 0x5C9);
                            }
                        }
                        n = ball_damage_us(&coll_result_us.moby->position, 0x10, self, 0, 1.5f);
                        if (s->sound_cooldown == 0) {
                            if (row_00304C48(0x11)->level >= 4) {
                                s->sound_cooldown = 8;
                                class_sound_play(1, 0, self, 0xC59);
                            } else {
                                s->sound_cooldown = 8;
                                class_sound_play(1, 0, self, 0x5C9);
                            }
                        }
                        nx = idx - 1;
                        for (k = 0; k < n; k++) {
                            if (ball_touched_mobys_us[k] != (u8 *)hero_us.body_moby) {
                                vec_sub_ab(&dir, ball_touched_mobys_us[k] + 0x10, &self->position);
                                vec_set_length_us(&dir, &dir, 1.0f);
                                /* BUG: hit has no value yet. No effect, its first vector is written below. */
                                vec_set_length_us(&hit, &hit, 1.0f);
                                hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->damage_more[0]);
                                hit.unk_00 = *(vu0_q *)&dir;
                                ((vu0_v4 *) &hit.unk_00)->w = 5627.925f;
                                hit.unk_20 = 1;
                                hit.unk_18 = 9;
                                hit.unk_19 = 1;
                                hit.oclass = ((struct Moby *)ball_touched_mobys_us[k])->oclass;
                                damage_queue(ball_touched_mobys_us[k], &hit);
                                if (s->sound_cooldown == 0) {
                                    if (row_00304C48(0x11)->level >= 4) {
                                        s->sound_cooldown = 8;
                                        class_sound_play(1, 0, self, 0xC59);
                                    } else {
                                        s->sound_cooldown = 8;
                                        class_sound_play(1, 0, self, 0x5C9);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    nx = idx - 1;
                    if (random_next_us() % 11 == 0) {
                        lava_pool_spawn((s32)self, &coll_result_us.pos.x, &v10, &v30);
                    }
                }
            } else {
                projectile_gravity(e, &e->vel, 0.006f);
                nx = idx - 1;
            }
        } else {
            nx = idx - 1;
        }
        vec_add_ab(e, e, &e->vel);
        idx = nx;
        if (nx < 0) idx = 0x22;
        if (random_next_us() % 7 == 0) {
            vec_set_length_us(&v10, &e->vel, 0.05f);
            lava_stream_smoke_spawn(self, e, &e->vel);
        }
        if (random_next_us() % 22 == 0) {
            vec_set_length_us(&v10, &e->vel, 0.05f);
            if (row_00304C48(0x11)->level >= 4) {
                if ((random_next_us() & 1) != 0) {
                    particle_spawn_cold_splash(e, &v10, (func_00382498(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, func_00382498(0x14, 0x50), 0);
                }
            } else {
                particle_spawn_spark_us(e, &v10, 0, -1.0f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_00304A18 */
