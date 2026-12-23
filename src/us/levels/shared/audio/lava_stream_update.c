#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00304C48: 60 Hz values (no (n * 5 + 2) / 6 rescale of the two particle lifetimes, w68 timer 8 for PAL's 7). */

/* localdecomp:start func_L01_00304A18 */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 b0;
    u8 b1;
    u8 p2[0x6A];
    f32 f6C;
    f32 f70;
    u8 p74[0x7C];
} LavaGunRow;

typedef struct {
    u8 p0[0x18];
    u8 *w18;
    u8 p1C[4];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
} LavaCollisionResult;

typedef struct {
    u8 p0[0x25C0];
    u8 *x25C0;
    u8 p25C4[0x28C8 - 0x25C4];
    u8 shift;
} LavaStreamHero;

typedef struct {
    u8 p0[0x44];
    s32 w44;
    s32 w48;
    u8 p4C[4];
    f32 f50;
    u8 p54[0x14];
    s32 w68;
} LavaStreamVars;

typedef struct {
    vu0_q v0;
    s32 w10;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    s32 w28;
} LavaDamageRecord;

typedef struct {
    u8 p0[0x44];
    s32 w44;
} LavaGunXpRecord;

typedef struct {
    vu0_q pos;
    vu0_q vel;
    vu0_q q20;
    u8 p30[4];
    s32 w34;
    s32 w38;
    u8 p3C[4];
} LavaStreamPoint;
extern LavaStreamPoint *lava_stream_points_us;
__asm__(".extern D_L01_001DC604, 4");
extern LavaCollisionResult coll_result_us;
extern u8 *ball_touched_mobys_us[];
extern LavaGunRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern LavaStreamHero hero_us;
extern s32 player_bolts_us[];
extern LavaGunXpRecord item_xp_us;
extern s32 level_current_us;
extern u8 moby_kill_counts_us[];
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_mode_bolt_scale_alt_us;
extern f32 challenge_mode_bolt_scale_by_level_us[];

extern s32 func_0013D3E0(void);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_00382348(void *);
extern s32 func_003C4B50(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_release(s32);
extern void projectile_curve_update(s32, void *, void *);
extern void projectile_gravity(void *, void *, f32);
extern void func_L01_00470258(void *, void *, s32, f32, s32, s16, s32);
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
extern void func_L01_00305710(void *, void *, void *);
extern void lava_pool_spawn(s32, f32 *, void *, void *);

static __inline__ s32 scale_00304C48(s32 n) {
    return (f32)n * ((level_current_us == 7 && annihilation_alt_scale_flag_us[0]) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[level_current_us]);
}

static __inline__ s32 slot_00304C48(s32 w) {
    return item_weapon_rows_us[w];
}

static __inline__ LavaGunRow *row_00304C48(s32 w) {
    return weapon_table_l01_us + slot_00304C48(w);
}

/* FAKEMATCH: the -pi/4 lower bound of v30.y read through an inline helper (permuter-found); it moves the
   constant's load in sched1 so that sw $a0,0xe8($sp) issues after the +pi/4 constant, as retail. */
static __inline__ f32 negq_00304C48(void) {
    return -0.7853982f;
}

static __inline__ void xyzero_00304C48(vu0_v4 *v) {
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static __inline__ void hitdesc_00304C48(void *h, void *self, void *d, f32 dmg) {
    if (row_00304C48(0x11)->b1 >= 4) {
        damage_info_fill(h, self, 0x11010000, d, dmg);
    } else {
        damage_info_fill(h, self, 0x1110000, d, dmg);
    }
}

void lava_stream_update_us(u8 *self) {
    LavaStreamVars *s;
    s32 idx;
    s32 i;
    LavaStreamPoint *e;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 m40[4];
    u8 *t;
    u8 *st;
    u8 *m;
    s32 n;
    s32 k;
    s32 nx;

    if (lava_stream_points_us == 0) {
        return;
    }
    s = *(LavaStreamVars **)(self + 0x68);
    idx = s->w48;
    for (i = 0; i < s->w44; i++) {
        e = &lava_stream_points_us[idx];
        if (i != 0) {
            vec_copy_unless_flag(e, e);
        }
        if (e->w38 >= 0) {
            projectile_curve_update(e->w38, &e->vel, e);
        }
        vec_add_ab(&v0, e, &e->vel);
        if (e->w34 == 0) {
            if (func_003D3CB0(e, &v0, 0x10, self, 0) != 0) {
                e->pos = *(vu0_q *)&coll_result_us.v20;
                qzero(&e->vel);
                func_0038CF68(&v10, &coll_result_us.v40, 0.1f);
                vec_add_ba(e, e, &v10);
                e->w34 = 1;
                projectile_curve_release(e->w38);
                e->w38 = -1;
                e->q20 = *(vu0_q *)&v10;
                func_0038CF68(&v20, &v10, 0.01f);
                v30.x = func_003824E0(-0.7853982f, 0.7853982f);
                v30.y = func_003824E0(negq_00304C48(), 0.7853982f); /* FAKEMATCH: see negq_00304C48 */
                v30.z = func_003824E0(-0.7853982f, 0.7853982f);
                func_0038D328(m40, &v30);
                xyzero_00304C48(&m40[3]);
                func_0038D028(&v20, &v20, m40);
                if (row_00304C48(0x11)->b1 >= 4) {
                    if ((func_0013D3E0() & 1) != 0) {
                        func_L01_00470258(e, &v20, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, func_00382498(0x14, 0x50), 0);
                    }
                } else {
                    particle_spawn_spark_us(e, &v20, 0, -1.0f, 0.0f);
                }
                qzero(&v30);
                t = coll_result_us.w18;
                if (t != 0 && t != hero_us.x25C0 && ((*(u16 *)(t + 0x34) & 0x1000) != 0 || (*(u8 **)(t + 0x24))[0x46] == 5)) {
                    st = func_00382348(t);
                    if (st != 0 && *(f32 *)st <= row_00304C48(0x11)->f6C && row_00304C48(0x11)->b1 >= 4 && func_003C4B50(coll_result_us.w18) == 0) {
                        if (st[0xE] == 3) {
                            LavaDamageRecord hit;
                            damage_info_fill_unpushed(&hit, coll_result_us.w18, 0x10010000, row_00304C48(0x11)->f6C);
                            hit.b18 = 9;
                            damage_queue(coll_result_us.w18, &hit);
                            nx = idx - 1;
                        } else {
                            s32 bonus;
                            s32 bits;
                            s32 id;
                            s32 reward;
                            m = coll_result_us.w18;
                            class_sound_play(1, 0, self, 0xC59);
                            death_list_add(m, 5, damage_record_state_set);
                            ice_block_spawn(m);
                            bonus = (player_bolts_us[14] + 49) / 50;
                            id = *(u16 *)(m + 0xB2);
                            bits = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
                            if (((id & 1) ? bits >> 4 : bits) & 8) {
                                reward = moby_bolt_pct(kill_bolt_pct_table_flagged_us, *(u16 *)(m + 0xB6), *(s16 *)(m + 0xB2));
                            } else {
                                reward = moby_bolt_pct(kill_bolt_pct_table_us, *(u16 *)(m + 0xB6), *(s16 *)(m + 0xB2));
                            }
                            reward <<= hero_us.shift;
                            if (challenge_mode_active()) {
                                reward = scale_00304C48(reward);
                            }
                            item_xp_us.w44 += reward + bonus;
                            nx = idx - 1;
                        }
                    } else {
                        vu0_v4 dir;
                        LavaDamageRecord hit;
                        vec_sub_ba(&dir, coll_result_us.w18 + 0x10, self + 0x10);
                        func_0038CF68(&dir, &dir, 1.0f);
                        func_0038CF68(&hit, &hit, 1.0f);
                        hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->f6C);
                        hit.v0 = *(vu0_q *)&dir;
                        ((f32 *)&hit.v0)[3] = 5627.925f;
                        hit.w20 = 1;
                        hit.b18 = 9;
                        hit.b19 = 1;
                        hit.h1A = *(u16 *)(coll_result_us.w18 + 0xAA);
                        damage_queue(coll_result_us.w18, &hit);
                        if (s->w68 == 0) {
                            if (row_00304C48(0x11)->b1 >= 4) {
                                s->w68 = 8;
                                class_sound_play(1, 0, self, 0xC59);
                            } else {
                                s->w68 = 8;
                                class_sound_play(1, 0, self, 0x5C9);
                            }
                        }
                        n = func_003D4D00(coll_result_us.w18 + 0x10, 0x10, self, 0, 1.5f);
                        if (s->w68 == 0) {
                            if (row_00304C48(0x11)->b1 >= 4) {
                                s->w68 = 8;
                                class_sound_play(1, 0, self, 0xC59);
                            } else {
                                s->w68 = 8;
                                class_sound_play(1, 0, self, 0x5C9);
                            }
                        }
                        nx = idx - 1;
                        for (k = 0; k < n; k++) {
                            if (ball_touched_mobys_us[k] != hero_us.x25C0) {
                                vec_sub_ab(&dir, ball_touched_mobys_us[k] + 0x10, self + 0x10);
                                func_0038CF68(&dir, &dir, 1.0f);
                                func_0038CF68(&hit, &hit, 1.0f);
                                hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->f70);
                                hit.v0 = *(vu0_q *)&dir;
                                ((f32 *)&hit.v0)[3] = 5627.925f;
                                hit.w20 = 1;
                                hit.b18 = 9;
                                hit.b19 = 1;
                                hit.h1A = *(u16 *)(ball_touched_mobys_us[k] + 0xAA);
                                damage_queue(ball_touched_mobys_us[k], &hit);
                                if (s->w68 == 0) {
                                    if (row_00304C48(0x11)->b1 >= 4) {
                                        s->w68 = 8;
                                        class_sound_play(1, 0, self, 0xC59);
                                    } else {
                                        s->w68 = 8;
                                        class_sound_play(1, 0, self, 0x5C9);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    nx = idx - 1;
                    if (func_0013D3E0() % 11 == 0) {
                        lava_pool_spawn((s32)self, &coll_result_us.v20.x, &v10, &v30);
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
        if (func_0013D3E0() % 7 == 0) {
            func_0038CF68(&v10, &e->vel, 0.05f);
            func_L01_00305710(self, e, &e->vel);
        }
        if (func_0013D3E0() % 22 == 0) {
            func_0038CF68(&v10, &e->vel, 0.05f);
            if (row_00304C48(0x11)->b1 >= 4) {
                if ((func_0013D3E0() & 1) != 0) {
                    func_L01_00470258(e, &v10, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, func_00382498(0x14, 0x50), 0);
                }
            } else {
                particle_spawn_spark_us(e, &v10, 0, -1.0f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_00304A18 */
