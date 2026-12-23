#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005651F0 (src/levels/shared/L39_00565008.c) */
/* localdecomp:start func_L39_00564678 */
#include "vu0.h"

typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    u8 pad30[4];
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[4];
    s32 f44;
    s32 f48;
    f32 f4C;
} BoltVars;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[0x14];
    vu0_v4 v30;
} BoltDamageRecord;

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1C[4];
    vu0_v4 v20;
} BoltCollResult;

typedef struct {
    u8 pad0[0x2548];
    s32 team;
} BoltTeamPlayer;

extern f32 bolt_fx_far_distance_mp_us;
__asm__(".extern D_L39_0024B664, 4");
extern u8 zero_vector_mp_us;
extern BoltTeamPlayer *mp_local_player_us;
extern BoltCollResult coll_result_mp_us;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 func_L39_005B25C8_00564678(void);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388800(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern s32 moby_is_triggered(void *);
extern void bolt_impact_effect_mp(void *, s32, s32, f32);
extern void moby_set_triggered(void *, s32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void straight_shot_trail_callback(u8 *);
extern void draw_callback_add(void *, void *);
/* level 39 calls func_L01_003500C0's place, level 45 another empty function */
extern void func_L01_0034F5E8_00564678(void *);
extern void func_003BD360(void *);

void bolt_update_mp(u8 *obj) {
    BoltVars *p = *(BoltVars **)(obj + 0x68);
    vu0_q seg[2];
    vu0_v4 dir;
    BoltDamageRecord hit;
    vu0_v4 back;
    f32 t;
    f32 s;
    f32 scale;
    s32 r;
    s32 last;
    f32 step;
    s32 team;
    BoltCollResult *g;
    vu0_v4 *pos;

    t = p->f38 + 1.0f;
    s = p->f3C;
    p->f38 = t;
    if (t > 32.0f) {
        s *= 1.0f - (t - 32.0f) / 6.0f;
    }
    scale = (s > 1.0f) ? s : 1.0f;
    if (t > 2.0f) {
        seg[0] = *(vu0_q *)&p->v10;
    } else {
        seg[0] = *(vu0_q *)&p->v0;
    }
    seg[1] = *(vu0_q *)&p->v10;
    ((f32 *)&seg[1])[3] = 0.5f;
    if (sphere_in_view_mp(&seg[1], 0, bolt_fx_far_distance_mp_us) != -1) {
        particle_spawn_ember_us(&p->v10, &zero_vector_mp_us, 4, 0x60, p->f44, (s32)func_L39_005B25C8_00564678(),
                          *(f32 *)(obj + 0x2C) * 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    }
    if (p->f38 < 15.0f) {
        p->f34 += p->f4C * 0.0166666675f;
        func_00388830(&p->v10, &p->v20, p->f34);
        func_00388830(&dir, &p->v20, 0.0666666701f);
        damage_info_fill(&hit, obj, 0x10001, scale, &dir);
        hit.f1A = *(u16 *)(obj + 0xAA);
        vec_add_ba(&p->v10, &p->v0, &p->v10);
        func_00388830(&hit.v30, &p->v20, -(p->f4C * 0.0166666675f));
        vec_add_ab(&hit.v30, &hit.v30, &p->v10);
        team = -1;
        if (mp_local_player_us != 0) {
            team = mp_local_player_us->team;
        }
        player_moby_lists_coll_on(team);
        r = func_003CE740(&p->v10, seg, 0x10, obj, &hit);
        player_moby_lists_coll_off();
        if (r != 0 && (g = &coll_result_mp_us)->f18 != *(u8 **)(obj + 0xB8)) {
            last = g->f18 == 0;
            pos = &g->v20;
            *(vu0_q *)&p->v10 = *(vu0_q *)pos;
            if (moby_is_triggered(obj) == 0) {
                bolt_impact_effect_mp(pos, 0x14, p->f48, *(f32 *)(obj + 0x2C));
                moby_set_triggered(obj, 1);
                if (last) {
                    ball_damage_pushed((s32)obj, 0.75f, (s32)pos, 0x10001, scale, 1.0f, 0, 1, 0);
                }
            }
            func_003BD360(obj);
            return;
        }
        draw_callback_add(straight_shot_trail_callback, obj);
    } else if (p->f38 < 38.0f) {
        f32 d = func_00388800(p, &p->v10);
        step = p->f4C * 0.0166666675f;
        if (step < d) {
            p->f34 += step;
            func_00388830(&p->v10, &p->v20, p->f34);
            func_00388830(&dir, &p->v20, 0.0666666701f);
            damage_info_fill(&hit, obj, 0x10001, scale, &dir);
            hit.f1A = *(u16 *)(obj + 0xAA);
            vec_add_ba(&p->v10, &p->v0, &p->v10);
            func_00388830(&hit.v30, &p->v20, -(p->f4C * 0.0166666675f));
            vec_add_ab(&hit.v30, &hit.v30, &p->v10);
            team = -1;
            if (mp_local_player_us != 0) {
                team = mp_local_player_us->team;
            }
            player_moby_lists_coll_on(team);
            r = func_003CE740(&p->v10, seg, 0x10, obj, &hit);
            player_moby_lists_coll_off();
            if (r != 0 && (g = &coll_result_mp_us)->f18 != *(u8 **)(obj + 0xB8)) {
                last = g->f18 == 0;
                if (g->f18 == 0 || *(s16 *)(g->f18 + 0xAA) != 0x1625) {
                    pos = &g->v20;
                    *(vu0_q *)&p->v10 = *(vu0_q *)pos;
                    if (moby_is_triggered(obj) == 0) {
                        bolt_impact_effect_mp(pos, 0x14, p->f48, *(f32 *)(obj + 0x2C));
                        moby_set_triggered(obj, 1);
                        if (last) {
                            ball_damage_pushed((s32)obj, 0.75f, (s32)pos, 0x10001, scale, 1.0f, 0, 1, 0);
                        }
                    }
                    func_003BD360(obj);
                    return;
                }
            }
            func_00388830(&back, &p->v20, p->f4C * 2.0f * 0.0166666675f);
            vec_add_ab(&p->v0, &p->v0, &back);
            draw_callback_add(straight_shot_trail_callback, obj);
        }
    } else {
        func_L01_0034F5E8_00564678(&p->v10);
        func_003BD360(obj);
        return;
    }
    *(vu0_q *)(obj + 0x10) = *(vu0_q *)&p->v0;
}
/* localdecomp:end func_L39_00564678 */
