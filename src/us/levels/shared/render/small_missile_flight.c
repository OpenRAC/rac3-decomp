#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00343BD8 (src/levels/shared/L01_00342938.c): age 0x33 -> 0x3D and 0xD -> 0x10,
   0.02 -> 1/60, accel no longer scaled by 1.44, steering 0.036/0.24 -> 0.03/0.2 */
#include "vu0.h"

extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *out, void *in, f32 s);

/* localdecomp:start func_L01_00343330 */
typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 trail[4];      /* 0x10..0x4F: position history, newest first */
    u8 *target;           /* 0x50 */
    s32 unk_54;           /* 0x54 */
    f32 wander_a;         /* 0x58 */
    f32 wander_b;         /* 0x5C */
    f32 speed;            /* 0x60 */
    f32 phase64;          /* 0x64 */
    f32 max_speed;        /* 0x68 */
    s16 light;            /* 0x6C (low half: puff counter) and 0x6E (light handle) */
    s16 light_h;
    f32 accel;            /* 0x70 */
    f32 unk_74;           /* 0x74 */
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
typedef struct { s32 v[2]; } SmallMissileSmokePair;
typedef struct { vu0_v4 dir; u8 *source; s32 w14; u8 b18; u8 b19; u16 h1A; f32 f1C; s32 w20; } SmallMissileHit;
typedef union {
    struct { vu0_v4 a; vu0_v4 aim; vu0_v4 dir; } v;
    struct { vu0_v4 a; SmallMissileHit hit; } h;
    struct { vu0_v4 a; SmallMissileSmokePair pair; } t;
} Info_00343BD8;
extern s32 level_custom_gravity_us;
extern s32 gravity_cylinder_mode;
extern vu0_q hero_position_us;
extern s32 carry_platform_us;
extern u8 *coll_hit_moby_us[];
extern u8 coll_resolved_position_us[];
extern s32 hero_moby[];
extern s16 hero_on_gravity_boots_us[];
extern SmallMissileSmokePair D_L01_001DD320_00343330 __attribute__((section(".data")));
extern u8 hero_us[];
typedef struct { u8 pad[0x25C0]; u8 *player; } HeroPlayerMobyView;
extern u8 *ball_touched_mobys_us[];
extern s32 func_0013D3E0(void);
extern void ReleaseDeadOrExpiredSlots(s32);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_003887C8(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_00388398(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void carry_vector_if_platform(void *, void *);
extern s32 func_003CF790(void *, s32, f32, void *, s32);
extern s32 target_claimed_free(s32, u8 *);
extern void target_claim(s32, u8 *, s32);
extern s32 coll_sphere_push(f32, void *, s32, u8 *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern void func_L01_0034BF98(u8 *, s32, u8 *);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void moby_level_up(void *, void *);
extern u8 *func_0037E0B8(void *);
extern void func_L01_00449148(void *, void *, void *, void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern s32 hero_ground_carry_check(void);
extern u8 *particle_spawn_rising_smoke_us(u8 *, u8 *, s32, s32, s32, f32);
extern void projectile_curve_release(s32);
extern void target_claims_release(s32);
extern void projectile_curve_update(s32, void *, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void small_missile_draw_callback(char *);

void small_missile_flight_us(u8 *self) {
    SmallMissileVars *v = *(SmallMissileVars **)(self + 0x68);
    vu0_v4 oldpos;
    vu0_v4 vA0 = { 0.0f, 0.0f, 1.0f, 0.0f };
    vu0_v4 vB0 = { -0.3f };
    vu0_v4 tmpC0;
    Info_00343BD8 info;
    s32 tmp110, tmp114, tmp118;
    s32 k, hit, flag;
    f32 d, len, travelled;

    vB0.w = 1.0f;
    ReleaseDeadOrExpiredSlots((s32)self);
    *(u16 *)(self + 0x96) += 1;
    switch (self[0x20]) {
    case 0: {
        s32 r;
        self[0x20] = 1;
        r = func_0013D3E0();
        v->phase64 = 0.0f;
        v->light = r % 2;
        func_00388830(self + 0xC0, v, 1.0f);
        func_00388758(self + 0xD0, self + 0xC0, &vA0);
        func_00388830(self + 0xD0, self + 0xD0, 1.0f);
        func_00388758(self + 0xE0, self + 0xD0, self + 0xC0);
        func_003888C8(&vB0, &vB0, self + 0xC0);
        vec_copy_unless_flag(self + 0x10, self + 0x10);
        carry_vector_if_platform(v, v);
        vec_add_ab(&vB0, &vB0, self + 0x10);
        func_00388830(&tmpC0, &vB0, 0.01f);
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
            if ((s8)v->target[0x20] < 0 || *(s32 *)(v->target + 0x98) == 0 || v->target == self) {
                v->target = 0;
            }
            if (v->target == 0) {
                s32 cnt, i;
                if (v->weave != 0 && *(u16 *)(self + 0x96) >= 0x3D) {
                    cnt = func_003CF790(self + 0x10, 0, 30.0f, self, 0);
                } else {
                    cnt = func_003CF790(self + 0x10, 0, 15.0f, self, 0);
                }
                for (i = 0; i < cnt; i++) {
                    u8 *obj = ball_touched_mobys_us[i];
                    s16 cls;
                    if (!(*(u16 *)(obj + 0x34) & 0x1000)) {
                        continue;
                    }
                    cls = *(s16 *)(obj + 0xAA);
                    if (cls == 0xA7E || cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                        continue;
                    }
                    if (obj == ((HeroPlayerMobyView *)hero_us)->player) {
                        continue;
                    }
                    if ((*(u8 **)(obj + 0x24))[0x46] != 5) {
                        continue;
                    }
                    if (target_claimed_free((s32)((HeroPlayerMobyView *)hero_us)->player, obj) != 0) {
                        target_claim((s32)((HeroPlayerMobyView *)hero_us)->player, obj, 0xC8);
                        v->target = obj;
                        break;
                    }
                }
            }
        }
    }
    oldpos = *(vu0_v4 *)(self + 0x10);
    func_00388830(self + 0xC0, v, 1.0f);
    func_00388758(self + 0xD0, self + 0xC0, &vA0);
    func_00388830(self + 0xD0, self + 0xD0, 1.0f);
    func_00388758(self + 0xE0, self + 0xD0, self + 0xC0);
    if (v->weave != 0) {
        f32 k1 = 0.017453292f;
        len = func_00388770(v);
        info.v.a = *(vu0_v4 *)(self + 0xC0);
        v->weave_phase = func_00389380(v->weave_phase, v->weave_rate * k1);
        func_00389158(v, &info.v.a, self + 0xD0, v->weave_phase * k1);
        func_00389158(v, v, self + 0xE0, v->weave_phase * k1);
        func_00388830(v, v, len);
    }
    vec_add_ba(self + 0x10, self + 0x10, v);
    tmp110 = v->life;
    if (func_00388398(&tmp110) != 0) {
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    v->life = (u16)tmp110;
    if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f
        || *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f
        || *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
        self[0x20] = 2;
        *(vu0_v4 *)(self + 0x10) = oldpos;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    vB0.x = -0.3f; vB0.y = 0.0f; vB0.z = 0.0f; vB0.w = 1.0f;
    func_003888C8(&vB0, &vB0, self + 0xC0);
    vec_add_ab(&vB0, &vB0, self + 0x10);
    vec_copy_unless_flag(&vB0, &vB0);
    *(f32 *)(self + 0xD4) *= 0.5f;
    *(f32 *)(self + 0xE8) *= 0.5f;
    hit = 0;
    if (v->weave != 0) {
        if (*(u16 *)(self + 0x96) >= 0x10) {
            if (coll_sphere_push(0.25f, self + 0x10, 0x10, self) != 0) {
                hit = 1;
            } else {
                hit = func_003CE740(&oldpos, self + 0x10, 0x10, self, 0) != 0;
            }
            if (hit && coll_hit_moby_us[0] != 0) {
                u16 hc = *(u16 *)(coll_hit_moby_us[0] + 0xAA);
                s16 cls;
                /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
                if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                    hit = 0;
                }
            }
        }
    } else {
        if (coll_sphere_push(0.25f, self + 0x10, 0x10, self) != 0) {
            hit = 1;
        } else {
            hit = func_003CE740(&oldpos, self + 0x10, 0x10, self, 0) != 0;
        }
        if (hit && coll_hit_moby_us[0] != 0) {
            u16 hc = *(u16 *)(coll_hit_moby_us[0] + 0xAA);
            s16 cls;
            /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
            if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                hit = 0;
            }
        }
    }
    if (hit) {
        s32 cnt, i;
        cnt = func_003CF790(self + 0x10, 0, 1.0f, self, 0);
        for (i = 0; i < cnt; i++) {
            u16 fl = *(u16 *)(ball_touched_mobys_us[i] + 0x34);
            s16 cls;
            f32 dmg;
            if (!(fl & 0x1000)) {
                if (!(fl & 0x4000)) {
                    continue;
                }
                cls = *(s16 *)(ball_touched_mobys_us[i] + 0xAA);
                if (cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                    continue;
                }
            }
            dmg = v->unk_74;
            if (v->weave != 0) {
                damage_info_fill(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else if (v->unk_81 != 0) {
                damage_info_fill(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else {
                damage_info_fill(&info.h.hit, self, 0x110000, v, dmg);
            }
            info.h.hit.b18 = 5;
            info.h.hit.b19 = 3;
            info.h.hit.h1A = *(u16 *)(self + 0xAA);
            damage_queue(ball_touched_mobys_us[i], &info.h.hit);
            if (v->weave == 0) {
                func_L01_0034BF98(ball_touched_mobys_us[i], 0xA2, *(u8 **)(self + 0xB8));
            }
        }
        if (v->weave != 0) {
            func_0039FE80(0, 0, self);
            func_L01_0032FE90(coll_resolved_position_us, 0, 1, 1, 1, 1, 1, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else {
            small_blast_spawn_us(self, coll_resolved_position_us, 0, 1.0f, 13.0f);
        }
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    /* 3444C0: speed and steering */
    {
        f32 s;
        if (v->max_speed < v->speed) {
            s = v->max_speed * 0.016666668f;
        } else {
            s = v->speed * 0.016666668f;
        }
        func_00388830(v, v, s);
    }
    v->speed = v->speed + v->accel;
    if (v->target != 0) {
        u8 *r = func_0037E0B8(v->target);
        moby_gravity_up(v->target, &info.v.a, 1);
        /* FAKEMATCH: extra temporary; the snapshot of `level_custom_gravity_us` only changes gcse's table size */
        flag = level_custom_gravity_us;
        if (r != 0 && flag == 0) {
            func_003886E8(&info.v.aim, v->target + 0xE0, *(f32 *)(r + 0x10));
            vec_add_ab(&info.v.aim, &info.v.aim, v->target + 0x10);
        } else if (flag != 0) {
            moby_level_up(self, &info.v.dir);
            func_00388830(&info.v.dir, &info.v.dir, 1.0f);
            vec_add_ab(&info.v.aim, &info.v.dir, v->target + 0x10);
        } else {
            info.v.aim = *(vu0_v4 *)(v->target + 0x10);
        }
        d = func_003887C8(self + 0x10, &info.v.aim);
        if (v->rgba[3] != 0) {
            if (d < 1.5f) {
                d = 0.0f;
            }
        } else if (d < 0.25f) {
            d = 0.0f;
        }
        if (level_custom_gravity_us == 0 && gravity_cylinder_mode == 0 && hero_on_gravity_boots_us[0] == 0) {
            info.v.aim.y += func_00388978(v->wander_b) * (d * 0.749f > 0.749f ? 0.749f : d * 0.749f);
            info.v.aim.x -= func_00388960(v->wander_b) * (d * 0.751f > 0.751f ? 0.751f : d * 0.751f);
            info.v.aim.z += (func_00388978(v->wander_a) + 1.0f) * (d * 0.5f > 0.5f ? 0.5f : d * 0.5f);
        }
        if (v->rgba[3] != 0) {
            func_L01_00449148(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.03f, 0.2f, 0.0f, 1.0f);
        } else {
            func_L01_00449148(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.03f, 0.2f, 0.0f, 0.25f);
        }
    }
    travelled = func_003887C8(self + 0x10, &oldpos);
    info.v.a.w = -1.0f;
    tmp114 = v->rgba[2];
    if (func_00388398(&tmp114) != 0 || v->rgba[2] == 0) {
        info.t.pair = D_L01_001DD320_00343330;
        if (!(v->weave != 0 && vec_distance_squared(self + 0x10, &hero_position_us) > 900.0f) && hero_ground_carry_check() == 0) {
            particle_spawn_rising_smoke_us(self, (u8 *)&info.v.a, info.t.pair.v[v->light % 2], v->rgba[0], v->rgba[1], travelled * 0.5f);
        }
        v->light = v->light + 1;
    }
    v->rgba[2] = (u8)tmp114;
    v->wander_b = func_00389380(v->wander_b, func_0037E250(0.01f, 0.1f));
    v->wander_a = func_003893C8(v->wander_a, func_0037E250(0.025f, 0.25f));
    tmp118 = v->trail_timer;
    if (carry_platform_us != 0) {
        for (k = 3; k > 0; k--) {
            vu0_v4 *p = &v->trail[k];
            p[0] = p[-1];
            vec_copy_unless_flag(p, p);
        }
        v->trail[0] = vB0;
    } else if (func_00388398(&tmp118) != 0) {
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
        func_003BD360((void *)self);
        return;
    }
    if (self != 0 && self[0x20] != 0xFE && self[0x20] != 0xFD) {
        vec_copy_unless_flag(self + 0x10, self + 0x10);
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
