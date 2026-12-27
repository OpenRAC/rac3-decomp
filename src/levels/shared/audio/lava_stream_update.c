#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "pvars/shared_audio.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/audio_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00304C48 */
#include "vu0.h"


extern struct LavaStreamPoints *lava_stream_points;
__asm__(".extern D_L01_001DC5C4, 4");
extern struct CollResult coll_result;
extern u8 *ball_touched_mobys[];
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern struct Hero hero;
extern s32 player_bolts[];
extern struct ItemXp item_xp;
extern s32 level_current;
extern u8 moby_kill_counts[];
extern u8 kill_bolt_pct_table_flagged[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table[] __attribute__((section(".sdata")));
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_mode_bolt_scale_alt;
extern f32 challenge_mode_bolt_scale_by_level[];

extern s32 random_next(void);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 moby_is_class_500_to_540(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_release(s32);
extern void projectile_curve_update(s32, void *, void *);
extern void projectile_gravity(void *, void *, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, f32, s32, s16, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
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

/* Returns n scaled by the current level's factor (`challenge_mode_bolt_scale_by_level`, or `challenge_mode_bolt_scale_alt` in one case
   on level 7). */
static __inline__ s32 scale_00304C48(s32 amount) {
    return (f32)amount * ((level_current == 7 && annihilation_alt_scale_flag[0]) ? challenge_mode_bolt_scale_alt : challenge_mode_bolt_scale_by_level[level_current]);
}

/* Returns the current weapon-table row number of item w. */
static __inline__ s32 slot_00304C48(s32 item) {
    return item_weapon_rows[item];
}

/* Returns the weapon-table row for item w at its current level. */
static __inline__ struct WeaponRow *row_00304C48(s32 item) {
    return weapon_table_l01 + slot_00304C48(item);
}

/* FAKEMATCH: the -pi/4 lower bound of v30.y read through an inline helper (permuter-found); it moves the
   constant's load in sched1 so that sw $a0,0xe8($sp) issues after the +pi/4 constant, as retail. */
static __inline__ f32 negq_00304C48(void) {
    return -0.7853982f;
}

/* Zeroes the x, y and z of a vector. */
static __inline__ void xyzero_00304C48(vu0_v4 *vector) {
    vector->x = 0;
    vector->y = 0;
    vector->z = 0;
}

/* Fills the damage record h for a Lava Gun hit with push d and damage dmg; from level 4 (V5) the
   hit carries different flags. */
static __inline__ void hitdesc_00304C48(void *info, void *self, void *push, f32 damage) {
    if (row_00304C48(0x11)->level >= 4) {
        damage_info_fill(info, self, 0x11010000, push, damage);
    } else {
        damage_info_fill(info, self, 0x1110000, push, damage);
    }
}

/* Moves the Lava Gun's stream points and stops those that meet the world, with a splash. A moby
   that is hit takes damage, as do those near it; from level 4 (V5) a killing hit on a suitable
   enemy freezes it instead, and credits the gun with experience for it. */
void lava_stream_update(struct Moby *self) {
    struct LavaVars *pvars;
    s32 idx;
    s32 i;
    struct LavaStreamPoints *point;
    vu0_v4 next_position;
    vu0_v4 surface_push;
    vu0_v4 splash_velocity;
    vu0_v4 angles;
    vu0_v4 rotation[4];
    struct Moby *hit_moby;
    struct DamageRecord *damage_record;
    struct Moby *enemy;
    s32 hit_count;
    s32 k;
    s32 next_index;

    if (lava_stream_points == 0) {
        return;
    }
    pvars = self->pvar;
    idx = pvars->newest_point;
    for (i = 0; i < pvars->point_count; i++) {
        point = &lava_stream_points[idx];
        if (i != 0) {
            vec_copy_unless_flag(point, point);
        }
        if (point->curve_slot >= 0) {
            projectile_curve_update(point->curve_slot, &point->vel, point);
        }
        vec_add_ab(&next_position, point, &point->vel);
        if (point->unk_34 == 0) {
            if (coll_line(point, &next_position, 0x10, self, 0) != 0) {
                point->pos = *(vu0_q *)&coll_result.pos;
                qzero(&point->vel);
                vec_set_length(&surface_push, &coll_result.normal, 0.1f);
                vec_add_ba(point, point, &surface_push);
                point->unk_34 = 1;
                projectile_curve_release(point->curve_slot);
                point->curve_slot = -1;
                point->unk_20 = *(vu0_q *)&surface_push;
                vec_set_length(&splash_velocity, &surface_push, 0.01f);
                angles.x = rand_range(-0.7853982f, 0.7853982f);
                angles.y = rand_range(negq_00304C48(), 0.7853982f); /* FAKEMATCH: see negq_00304C48 */
                angles.z = rand_range(-0.7853982f, 0.7853982f);
                matrix_from_angles(rotation, &angles);
                xyzero_00304C48(&rotation[3]);
                vec4_transform(&splash_velocity, &splash_velocity, rotation);
                if (row_00304C48(0x11)->level >= 4) {
                    if ((random_next() & 1) != 0) {
                        particle_spawn_cold_splash(point, &splash_velocity, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (rand_int(0x14, 0x50) * 5 + 2) / 6, 0);
                    }
                } else {
                    particle_spawn_spark(point, &splash_velocity, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit_moby = coll_result.moby;
                if (hit_moby != 0 && hit_moby != hero.body_moby && ((hit_moby->mode_flags & 0x1000) != 0 || hit_moby->pclass->kind == 5)) {
                    damage_record = moby_damage_record(hit_moby);
                    if (damage_record != 0 && *(f32 *)damage_record <= row_00304C48(0x11)->damage && row_00304C48(0x11)->level >= 4 && moby_is_class_500_to_540(coll_result.moby) == 0) {
                        if (damage_record->life_state == 3) {
                            LavaDamageRecord hit;
                            damage_info_fill_unpushed(&hit, coll_result.moby, 0x10010000, row_00304C48(0x11)->damage);
                            hit.unk_18 = 9;
                            damage_queue(coll_result.moby, &hit);
                            next_index = idx - 1;
                        } else {
                            s32 bonus;
                            s32 bits;
                            s32 id;
                            s32 xp;
                            enemy = coll_result.moby;
                            class_sound_play(1, 0, self, 0xC59);
                            death_list_add(enemy, 5, damage_record_state_set);
                            ice_block_spawn(enemy);
                            bonus = (player_bolts[14] + 49) / 50;
                            id = enemy->uid;
                            bits = moby_kill_counts[((s16)id >> 1) + (level_current << 10)];
                            if (((id & 1) ? bits >> 4 : bits) & 8) {
                                xp = moby_bolt_pct(kill_bolt_pct_table_flagged, enemy->xp, (s16)enemy->uid);
                            } else {
                                xp = moby_bolt_pct(kill_bolt_pct_table, enemy->xp, (s16)enemy->uid);
                            }
                            xp <<= hero.bolt_mult_exp;
                            if (challenge_mode_active()) {
                                xp = scale_00304C48(xp);
                            }
                            item_xp.unk_44 += xp + bonus;
                            next_index = idx - 1;
                        }
                    } else {
                        vu0_v4 dir;
                        LavaDamageRecord hit;
                        vec_sub_ba(&dir, &coll_result.moby->position, &self->position);
                        vec_set_length(&dir, &dir, 1.0f);
                        /* BUG: hit has no value yet. No effect, its first vector is written below. */
                        vec_set_length(&hit, &hit, 1.0f);
                        hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->damage);
                        hit.unk_00 = *(vu0_q *)&dir;
                        ((vu0_v4 *) &hit.unk_00)->w = 5627.925f;
                        hit.unk_20 = 1;
                        hit.unk_18 = 9;
                        hit.unk_19 = 1;
                        hit.oclass = coll_result.moby->oclass;
                        damage_queue(coll_result.moby, &hit);
                        if (pvars->sound_cooldown == 0) {
                            if (row_00304C48(0x11)->level >= 4) {
                                pvars->sound_cooldown = 7;
                                class_sound_play(1, 0, self, 0xC59);
                            } else {
                                pvars->sound_cooldown = 7;
                                class_sound_play(1, 0, self, 0x5C9);
                            }
                        }
                        hit_count = ball_damage(&coll_result.moby->position, 0x10, self, 0, 1.5f);
                        if (pvars->sound_cooldown == 0) {
                            if (row_00304C48(0x11)->level >= 4) {
                                pvars->sound_cooldown = 7;
                                class_sound_play(1, 0, self, 0xC59);
                            } else {
                                pvars->sound_cooldown = 7;
                                class_sound_play(1, 0, self, 0x5C9);
                            }
                        }
                        next_index = idx - 1;
                        for (k = 0; k < hit_count; k++) {
                            if (ball_touched_mobys[k] != hero.body_moby) {
                                vec_sub_ab(&dir, ball_touched_mobys[k] + 0x10, &self->position);
                                vec_set_length(&dir, &dir, 1.0f);
                                /* BUG: hit has no value yet. No effect, its first vector is written below. */
                                vec_set_length(&hit, &hit, 1.0f);
                                hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->damage_more[0]);
                                hit.unk_00 = *(vu0_q *)&dir;
                                ((vu0_v4 *) &hit.unk_00)->w = 5627.925f;
                                hit.unk_20 = 1;
                                hit.unk_18 = 9;
                                hit.unk_19 = 1;
                                hit.oclass = ((struct Moby *)ball_touched_mobys[k])->oclass;
                                damage_queue(ball_touched_mobys[k], &hit);
                                if (pvars->sound_cooldown == 0) {
                                    if (row_00304C48(0x11)->level >= 4) {
                                        pvars->sound_cooldown = 7;
                                        class_sound_play(1, 0, self, 0xC59);
                                    } else {
                                        pvars->sound_cooldown = 7;
                                        class_sound_play(1, 0, self, 0x5C9);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    next_index = idx - 1;
                    if (random_next() % 11 == 0) {
                        lava_pool_spawn(self, &coll_result.pos.x, &surface_push, &angles);
                    }
                }
            } else {
                projectile_gravity(point, &point->vel, 0.006f);
                next_index = idx - 1;
            }
        } else {
            next_index = idx - 1;
        }
        vec_add_ab(point, point, &point->vel);
        idx = next_index;
        if (next_index < 0) idx = 0x22;
        if (random_next() % 7 == 0) {
            vec_set_length(&surface_push, &point->vel, 0.05f);
            lava_stream_smoke_spawn(self, point, &point->vel);
        }
        if (random_next() % 22 == 0) {
            vec_set_length(&surface_push, &point->vel, 0.05f);
            if (row_00304C48(0x11)->level >= 4) {
                if ((random_next() & 1) != 0) {
                    particle_spawn_cold_splash(point, &surface_push, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (rand_int(0x14, 0x50) * 5 + 2) / 6, 0);
                }
            } else {
                particle_spawn_spark(point, &surface_push, 0, -1.0f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_00304C48 */
