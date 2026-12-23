#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0054A250 (src/levels/shared/L39_0054A250.c) */
/* localdecomp:start func_L39_00549930 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    s32 a[5];
} V20_0054A250;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    void *p68;
} BombLauncherMoby;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
} BombHeroTargetMoby;
typedef struct {
    u8 pad0[0x10];
    void *(*fn10)(void *);
} BombTargetVtable;
typedef struct {
    u8 pad0[0x14];
    BombTargetVtable *vt;
} BombTargetGuber;
typedef struct {
    u8 pad0[0x1A4];
    s32 w1A4;
} BombHeroPad;
typedef struct {
    u8 pad0[0x2D8];
    s16 h2D8;
    u8 pad2DA[0x30C - 0x2DA];
    s32 w30C;
    u8 pad310[0x3B0 - 0x310];
    f32 v3B0[4];
    u8 pad3C0[0x3E0 - 0x3C0];
    BombHeroTargetMoby *p3E0;
    u8 pad3E4[0x460 - 0x3E4];
    s32 w460;
    u8 pad464[0x1310 - 0x464];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 pad1A08[0x1A14 - 0x1A08];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40[1];
    u8 pad1A41[0x24FE - 0x1A41];
    u8 b24FE;
    u8 pad24FF;
    u8 b2500;
    u8 pad2501[0x2524 - 0x2501];
    s32 w2524;
    u8 pad2528[0x2534 - 0x2528];
    BombHeroPad *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 w2544;
} BombLauncherHero;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s32 w34;
    u8 pad38[0x3C - 0x38];
    s32 w3C;
    BombLauncherHero *p40;
    void *p44;
} BombLauncherVars;
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} BombWeaponRow;
typedef struct {
    u8 pad0[0x26];
    u8 b86;
    u8 pad27[0x2C - 0x27];
    u32 w8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x50 - 0x48];
} BombShotData;
typedef struct {
    u8 pad0[0x10];
    u128_t q10;
} BombTargetPosition;
typedef struct {
    u8 pad0[0x10];
    u128_t q10;
    u8 pad20[0x100 - 0x20];
    u8 big[16];
} BombAimScratch;
typedef struct {
    f32 pos[3];
    s32 w;
    s32 x;
} BombTargetPoint;

extern void func_003BDA38(void *, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern f32 *func_0037E0B8(void *);
extern s32 hero_team_mobys_mp(void *);
extern void *gun_aim_target_mp(void *, void *, void *, s32, s32, f32, f32, f32, f32, f32, s32, s32, void *, s32, s32, s32);
extern void throw_velocity_solve_mp(f32, f32, f32, f32, void *, void *, void *, void *, s32);
extern s32 projectile_path_trace_us(void *, void *, void *, void *, void *, void *, s32, s32, s32, s32, f32);
extern void mp_player_find_by_moby(void *, void *);
extern void hero_fire_anim_stop_mp(void *);
extern s32 gadget_event_take(void *, s32, s32, void *);
extern BombTargetGuber *guber_find(s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 rumble_start(void *, void *);
extern void bomb_spawn_mp(void *, void *, void *, s32, s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void rumble_stop(s32, void *);
extern void draw_callback_add(void *, void *);
extern void bomb_arc_preview_draw_mp(u8 *);

extern f32 bomb_max_range_mp_us;
__asm__(".extern D_L39_0024B120, 4");
extern f32 bomb_min_range_mp_us;
__asm__(".extern D_L39_0024B124, 4");
extern f32 bomb_gravity_mp_us;
__asm__(".extern D_L39_0024B128, 4");
extern f32 bomb_throw_speed_mp_us;
__asm__(".extern D_L39_0024B12C, 4");
typedef union {
    u8 b[16];
    u32 w[4];
    f32 f[4];
} BombScratchBuffer;

extern u8 hero_value_decode_table_us[];

static inline u32 Dec_0054A250(u8 *q, BombScratchBuffer *bp) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = bp->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = bp->w[0] ^ (u32)q;
    b = bp->w[1] ^ a;
    bp->w[0] = a;
    bp->w[1] = b;
    return b;
}

static inline s32 DecEq_0054A250(u8 *q, s32 v, BombScratchBuffer *bp) {
    return Dec_0054A250(q, bp) == v;
}

static inline s32 Busy_0054A250(BombLauncherHero *s, BombScratchBuffer *bp) {
    return DecEq_0054A250(&s->b19E4, 1, bp) || DecEq_0054A250(&s->b19E4, 0x1D, bp) ||
           s->b24FE != 0 || s->b2500 != 0;
}
extern V20_0054A250 D_L39_0024B130;
extern s32 bomb_release_sound_pending_mp_us[8] __attribute__((section(".sdata")));
extern u8 bomb_rumble_pattern_mp_us[];
extern BombWeaponRow mp_weapon_table_us[];

void bomb_launcher_update_mp(BombLauncherMoby *obj) {
    BombLauncherVars *m = obj->p68;
    BombLauncherHero *e = m->p40;
    f32 vec[4];
    BombScratchBuffer v30;
    BombTargetPoint loc;
    BombShotData w;
    BombAimScratch sx;
    u8 flag;
    s32 r;

    if (e != 0) {
        if (e->b1A14 != 0) {
            func_003BDA38(obj, 0, vec);
        }
    }
    if (obj->b42 == obj->b43 && (obj->b60 & 2)) {
        moby_anim_blend_flags(obj, 1, 0, 2, 0);
    }
    m->p44 = 0;
    if (e != 0) {
        BombHeroTargetMoby *p = e->p3E0;
        if (p != 0 && p->b20 != 254 && p->b20 != 253) {
            f32 *q = func_0037E0B8(p);
            if (q != 0 && 0.0f < *q) {
                m->p44 = e->p3E0;
            }
        }
        if (e->b1A14 != 0) {
            flag = Busy_0054A250(e, &v30);
            if (flag == 0 && e->w1310 == 0 && m->p44 == 0) {
                *(V20_0054A250 *)&loc = D_L39_0024B130;

                r = hero_team_mobys_mp(e);
                m->p44 = gun_aim_target_mp(vec, &e->v3B0, sx.big, 0, 0, 0.3926991f, 0.7853982f, 11.1f, 0.0f, 0.0f, r, 0, &loc, 1, e->h2D8, 0);
            }
        }
    }
    if (e != 0) {
        if (e->b1A14 != 0) {
            throw_velocity_solve_mp(bomb_min_range_mp_us, bomb_max_range_mp_us, bomb_throw_speed_mp_us * 0.01666666753590107f, bomb_gravity_mp_us * 0.00027777778450399637f, e, (u8 *)m + 0x20, vec, m->p44, 0);
            m->w34 = projectile_path_trace_us(e, vec, (u8 *)m + 0x20, m, (u8 *)m + 0x10, obj, 1, 0, 0, 0,
                                       bomb_gravity_mp_us * 0.00027777778450399637f);
        }
    }
    switch (obj->b20) {
    case 0:
        mp_player_find_by_moby(obj, &m->p40);
        e = m->p40;
        obj->b20 = 1;
        m->w3C = -1;
    case 1:
        if (e == 0) {
            return;
        }
        if (e->w30C >= 21) {
            hero_fire_anim_stop_mp(e);
        }
        r = gadget_event_take(e->b1A40, 0, 1, &w);
        if (r == 8) {
            if (e->b1A14 == 0) {
                func_003BDA38(obj, 0, vec);
            }
            if (w.b86 & 0x80) {
                v30.f[0] = w.f9C;
                v30.f[1] = w.fA0;
                v30.f[2] = w.fA4;
                v30.f[3] = 0;
            } else {
                loc.pos[0] = w.f90;
                loc.pos[1] = w.f94;
                loc.pos[2] = w.f98;
                loc.w = 0;
                if (w.w8C != 0xFFFFFFFF) {
                    BombTargetGuber *rr = guber_find(w.w8C);
                    BombTargetPosition *zz = rr ? rr->vt->fn10(rr) : 0;
                    if (zz != 0) {
                        *(u128_t *)&loc = zz->q10;
                    }
                }
                sx.q10 = *(u128_t *)&loc;
                throw_velocity_solve_mp(bomb_min_range_mp_us, bomb_max_range_mp_us, bomb_throw_speed_mp_us * 0.01666666753590107f, bomb_gravity_mp_us * 0.00027777778450399637f, e, &v30, vec, &sx, 0);
            }
            bomb_release_sound_pending_mp_us[e->w2544] = 1;
            hero_fire_anim_start_mp(e, -1);
            m->w3C = rumble_start(bomb_rumble_pattern_mp_us, e->p2534);
            moby_anim_blend_flags(obj, 2, 0, 2, 0);
            bomb_spawn_mp(obj, vec, &v30, 0, e->w2524, e);
            moby_play_sound_mp(0, 0, obj);
            {
                BombWeaponRow *t;
                if (hero_weapon_upgraded_mp(e, 5)) {
                    u8 *d = (u8 *)mp_weapon_table_us;
                    t = (BombWeaponRow *)(d + (((s8 *)d)[0x2A1] << 7));
                } else {
                    u8 *d = (u8 *)mp_weapon_table_us;
                    t = (BombWeaponRow *)(d + 0x280);
                }
                m->f30 = 1.0f / t->f28;
            }
        } else if (r == 4) {
            if ((e->p2534->w1A4 & e->w460) != 0 || bomb_release_sound_pending_mp_us[e->w2544] == 1) {
                moby_play_sound_mp(1, 0, obj);
                bomb_release_sound_pending_mp_us[e->w2544] = 0;
            }
        }
        if (r != 8 || e->b1A07 == 0) {
            if (m->w3C >= 0) {
                rumble_stop(m->w3C, e->p2534);
                m->w3C = -1;
            }
        }
        obj->b20 = 1;
        break;
    }
    if (e->b1A14 != 0) {
        draw_callback_add(bomb_arc_preview_draw_mp, obj);
    }
}
/* localdecomp:end func_L39_00549930 */
