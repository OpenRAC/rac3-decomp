#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005338A8 (src/levels/shared/L39_005338A8.c) */
extern void vehicle_shot_predict_impact(void *);

/* localdecomp:start func_L39_00533228 */
#include "vu0.h"
typedef struct VehicleShotMoby {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x47]; struct VehicleShotPvars *p68; u8 p6C[0x3E]; u16 hAA;
    u8 pAC[0xC]; void *xB8;
} VehicleShotMoby;
typedef struct VehicleShotPvars {
    vu0_v4 vel; f32 f10; s32 w14; f32 f18; s32 w1C; s32 w20; s32 w24; u8 *p28; u8 b2C; u8 b2D;
    u8 p2E[2]; vu0_v4 v30; vu0_v4 v40;
} VehicleShotPvars;
typedef struct { u8 p0[0x18]; void *w18; u8 p1C[4]; vu0_v4 v20; } VehicleShotCollResult;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } VehicleShotDamageInfo;
extern VehicleShotCollResult coll_result_mp_us;
extern f32 render_time_fraction_mp_us;
extern s32 *D_001D5A10_sda_00533228;
__asm__(".extern D_001D5A10_sda_00533228, 4");
extern void vehicle_shot_predict_impact(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void func_003CF790(void *, s32, void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void damage_queue(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 sphere_in_view_mp(void *, f32 *, f32);
extern void func_L01_0032FE90_00533228(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);
extern void draw_callback_add(void *, void *);
extern void projectile_glow_draw();
extern void projectile_ember_trail(void *, void *, void *);
extern void projectile_spark_trail(void *, void *, void *);

void vehicle_shot_update(VehicleShotMoby *m) {
    s32 st = m->b20;
    VehicleShotPvars *p = m->p68;
    vu0_v4 v90;
    vu0_v4 vA0;
    VehicleShotDamageInfo sB0;
    f32 d0;
    f32 d1;
    switch (st) {
    case 0: {
        s32 mask;
        v90 = m->pos;
        vec_add_ab(&m->pos, &p->vel, &m->pos);
        if (m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f || 1021.0f < m->pos.y ||
            m->pos.z < 2.0f || 1021.0f < m->pos.z) goto kill;
        p->w14++;
        if (p->b2C != 0) p->b2C--;
        vehicle_shot_predict_impact(m);
        if (p->b2C == 0) {
            vu0_v4 *pv = &p->v30;
            m->pos = *pv;
            m->b20 = 1;
            vA0 = p->vel;
            func_003886E8(&vA0, &vA0, 0.5f);
            vA0.w = 5627.925f;
            damage_info_fill(&sB0, m, p->w1C, p->f18, &vA0);
            sB0.b19 = 1;
            sB0.h1A = m->hAA;
            sB0.b18 = 0;
            func_003CF790(pv, 0, m, &sB0, 1.0f);
        } else {
            mask = 0;
            if (p->w14 < 0xB4) {
                if (0.65f < render_time_fraction_mp_us && render_time_fraction_mp_us < 0.8f) mask = 1;
                else if (0.8f <= render_time_fraction_mp_us) mask = 3;
            }
            if ((p->w14 & mask) == mask) {
                player_moby_lists_coll_on(*(s32 *)(p->p28 + 0x2548));
                if (func_003CE740(&p->v40, &m->pos, 1, m, 0)) {
                    VehicleShotCollResult *t = &coll_result_mp_us;
                    if (t->w18 == 0 || t->w18 != m->xB8) {
                        vu0_v4 *tv;
                        tv = &t->v20;
                        m->pos = *tv;
                        m->b20 = 1;
                        vA0 = p->vel;
                        func_003886E8(&vA0, &vA0, 0.5f);
                        vA0.w = 5627.925f;
                        damage_info_fill(&sB0, m, p->w1C, p->f18, &vA0);
                        sB0.b19 = 1;
                        sB0.h1A = m->hAA;
                        sB0.b18 = 0;
                        if (t->w18 != 0) {
                            if (t->w18 != m->xB8) damage_queue(t->w18, &sB0);
                        } else {
                            func_003CF790(tv, 0, m, &sB0, 0.6f);
                        }
                    }
                }
                player_moby_lists_coll_off();
                p->v40 = m->pos;
            }
        }
        if (p->w14 < 0xB5) break;
        goto kill;
    }
    case 1:
        func_00388830(p, p, -0.1f);
        vec_add_ba(&vA0, &m->pos, &p->vel);
        class_sound_play_mp(2, 0, m, 0x1094);
        if (p->w20 != 0) {
            sB0.v = m->pos;
            sB0.v.w = 0.5f;
            if (sphere_in_view_mp(&sB0, &d0, 96.0f) > 0) {
                if (d0 < 144.0f) {
                    func_L01_0032FE90_00533228(&vA0, 0, 5, 2, 2, 2, 2, 1, 0.17f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else if (d0 < 576.0f) {
                    func_L01_0032FE90_00533228(&vA0, 0, 3, 0, 0, 0, 0, 0, 0.17f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    func_L01_0032FE90_00533228(&vA0, 0, 0, 0, 0, 0, 0, 0, 0.17f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
            }
        } else {
            func_L01_0032FE90_00533228(&vA0, 0, 5, 2, 2, 2, 2, 0, 0.14f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                              0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    kill:
        func_003BD360(m);
        return;
    }
    if (*D_001D5A10_sda_00533228 == 1) {
        vA0 = m->pos;
        vA0.w = 0.5f;
        if (sphere_in_view_mp(&vA0, &d1, 96.0f) > 0) {
            draw_callback_add(projectile_glow_draw, m);
            if (d1 < 576.0f) {
                if (p->w20 != 0) {
                    sB0.v = m->pos;
                    projectile_ember_trail(m, &sB0, &v90);
                } else {
                    sB0.v = m->pos;
                    projectile_spark_trail(m, &sB0, &v90);
                }
            }
        }
    } else {
        draw_callback_add(projectile_glow_draw, m);
        if (p->w20 != 0) {
            vA0 = m->pos;
            projectile_ember_trail(m, &vA0, &v90);
        } else {
            vA0 = m->pos;
            projectile_spark_trail(m, &vA0, &v90);
        }
    }
}
/* localdecomp:end func_L39_00533228 */
