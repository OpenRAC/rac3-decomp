#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

extern void vehicle_shot_predict_impact_us(void *);

/* localdecomp:start func_L39_00533228 */
#include "vu0.h"
typedef struct VehicleShotUpdateVehicleShotMoby {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ struct VehicleShotPvars *unk_68;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ u16 unk_AA;
    /* 0xAC */ u8 unk_AC[0xC];
    /* 0xB8 */ void *unk_B8;
} VehicleShotUpdateVehicleShotMoby;
typedef struct VehicleShotPvars {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 counter;
    /* 0x18 */ f32 damage;
    /* 0x1C */ s32 flags;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 *unk_28;
    /* 0x2C */ u8 timer;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 pos;
} VehicleShotPvars;
extern struct CollResult coll_result_mp_us;
extern f32 render_time_fraction_mp_us;
extern s32 *D_001D5A10_sda_00533228;
__asm__(".extern D_001D5A10_sda_00533228, 4");
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void damage_queue(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 sphere_in_view_mp(void *, f32 *, f32);
extern void func_L01_0032FE90_00533228(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void draw_callback_add(void *, void *);
extern void projectile_glow_draw();
extern void projectile_ember_trail_us(void *, void *, void *);
extern void projectile_spark_trail_us(void *, void *, void *);


/*
 * Update of the projectile: moves it, explodes it with splash damage when it reaches the predicted
 * impact or hits something, removes it when it leaves the world or after 180 frames, and draws it
 * and its trail when in view.
 */
void vehicle_shot_update_us(VehicleShotUpdateVehicleShotMoby *m) {
    s32 st = m->unk_20;
    VehicleShotPvars *p = m->unk_68;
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
        p->counter++;
        if (p->timer != 0) p->timer--;
        vehicle_shot_predict_impact_us(m);
        if (p->timer == 0) {
            vu0_v4 *pv = &p->unk_30;
            m->pos = *pv;
            m->unk_20 = 1;
            vA0 = p->vel;
            vec_scale_us(&vA0, &vA0, 0.5f);
            vA0.w = 5627.925f;
            damage_info_fill(&sB0, m, p->flags, p->damage, &vA0);
            sB0.unk_19 = 1;
            sB0.unk_1A = m->unk_AA;
            sB0.unk_18 = 0;
            ball_damage_us(pv, 0, m, &sB0, 1.0f);
        } else {
            mask = 0;
            if (p->counter < 0xB4) {
                if (0.65f < render_time_fraction_mp_us && render_time_fraction_mp_us < 0.8f) mask = 1;
                else if (0.8f <= render_time_fraction_mp_us) mask = 3;
            }
            if ((p->counter & mask) == mask) {
                player_moby_lists_coll_on(((VehicleShotPvarsUnk28 *)p->unk_28)->unk_2548);
                if (coll_line_us(&p->pos, &m->pos, 1, m, 0)) {
                    struct CollResult *t = &coll_result_mp_us;
                    if (t->moby == 0 || t->moby != m->unk_B8) {
                        vu0_v4 *tv;
                        tv = &t->pos;
                        m->pos = *tv;
                        m->unk_20 = 1;
                        vA0 = p->vel;
                        vec_scale_us(&vA0, &vA0, 0.5f);
                        vA0.w = 5627.925f;
                        damage_info_fill(&sB0, m, p->flags, p->damage, &vA0);
                        sB0.unk_19 = 1;
                        sB0.unk_1A = m->unk_AA;
                        sB0.unk_18 = 0;
                        if (t->moby != 0) {
                            if (t->moby != m->unk_B8) damage_queue(t->moby, &sB0);
                        } else {
                            ball_damage_us(tv, 0, m, &sB0, 0.6f);
                        }
                    }
                }
                player_moby_lists_coll_off();
                p->pos = m->pos;
            }
        }
        if (p->counter < 0xB5) break;
        goto kill;
    }
    case 1:
        vec_set_length_us(p, p, -0.1f);
        vec_add_ba(&vA0, &m->pos, &p->vel);
        class_sound_play_mp(2, 0, m, 0x1094);
        if (p->unk_20 != 0) {
            sB0.pos = m->pos;
            sB0.pos.w = 0.5f;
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
        moby_remove_us(m);
        return;
    }
    if (*D_001D5A10_sda_00533228 == 1) {
        vA0 = m->pos;
        vA0.w = 0.5f;
        if (sphere_in_view_mp(&vA0, &d1, 96.0f) > 0) {
            draw_callback_add(projectile_glow_draw, m);
            if (d1 < 576.0f) {
                if (p->unk_20 != 0) {
                    sB0.pos = m->pos;
                    projectile_ember_trail_us(m, &sB0, &v90);
                } else {
                    sB0.pos = m->pos;
                    projectile_spark_trail_us(m, &sB0, &v90);
                }
            }
        }
    } else {
        draw_callback_add(projectile_glow_draw, m);
        if (p->unk_20 != 0) {
            vA0 = m->pos;
            projectile_ember_trail_us(m, &vA0, &v90);
        } else {
            vA0 = m->pos;
            projectile_spark_trail_us(m, &vA0, &v90);
        }
    }
}
/* localdecomp:end func_L39_00533228 */
