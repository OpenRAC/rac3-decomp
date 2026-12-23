#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* declared by functions of L39_00533790.c, which this file was cut from */
extern void vehicle_shot_predict_impact(void *);

/* localdecomp:start func_L39_005338A8 */
#include "vu0.h"
typedef struct VehicleShotMoby {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x47]; struct VehicleShotPvars *p68; u8 p6C[0x3E]; u16 hAA;
    u8 pAC[0xC]; void *xB8;
} VehicleShotMoby;
typedef struct VehicleShotPvars {
    vu0_v4 vel; f32 f10; s32 age; f32 f18; s32 w1C; s32 variant; s32 w24; u8 *p28; u8 frames_to_impact; u8 b2D;
    u8 p2E[2]; vu0_v4 v30; vu0_v4 v40;
} VehicleShotPvars;
typedef struct { u8 p0[0x18]; void *w18; u8 p1C[4]; vu0_v4 v20; } VehicleShotCollResult;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } VehicleShotDamageInfo;
extern VehicleShotCollResult coll_result;
extern f32 render_time_fraction_mp;
extern s32 *D_001D5A10_sda;
__asm__(".extern D_001D5A10_sda, 4");
extern void vehicle_shot_predict_impact(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void damage_queue(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 sphere_in_view_mp(void *, f32 *, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void projectile_glow_draw();
extern void projectile_ember_trail(void *, void *, void *);
extern void projectile_spark_trail(void *, void *, void *);

/* Update of the projectile: moves it, explodes it with splash damage when it reaches the
   predicted impact or hits something, removes it when it leaves the world or after 150 frames,
   and draws it and its trail when in view. */
void vehicle_shot_update(VehicleShotMoby *moby) {
    s32 state = moby->b20;
    VehicleShotPvars *pvars = moby->p68;
    vu0_v4 prev_pos;
    vu0_v4 scratch_vec;
    VehicleShotDamageInfo damage_info;
    f32 view_dist;
    f32 trail_dist;
    switch (state) {
    case 0: {
        s32 check_interval;
        prev_pos = moby->pos;
        vec_add_ab(&moby->pos, &pvars->vel, &moby->pos);
        if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
            moby->pos.z < 2.0f || 1021.0f < moby->pos.z) goto kill;
        pvars->age++;
        if (pvars->frames_to_impact != 0) pvars->frames_to_impact--;
        vehicle_shot_predict_impact(moby);
        if (pvars->frames_to_impact == 0) {
            vu0_v4 *pv = &pvars->v30;
            moby->pos = *pv;
            moby->b20 = 1;
            scratch_vec = pvars->vel;
            vec_scale(&scratch_vec, &scratch_vec, 0.5f);
            scratch_vec.w = 5627.925f;
            damage_info_fill(&damage_info, moby, pvars->w1C, pvars->f18, &scratch_vec);
            damage_info.b19 = 1;
            damage_info.h1A = moby->hAA;
            damage_info.b18 = 0;
            ball_damage(pv, 0, moby, &damage_info, 1.0f);
        } else {
            check_interval = 0;
            if (pvars->age < 0x96) {
                if (0.65f < render_time_fraction_mp && render_time_fraction_mp < 0.8f) check_interval = 1;
                else if (0.8f <= render_time_fraction_mp) check_interval = 3;
            }
            if ((pvars->age & check_interval) == check_interval) {
                player_moby_lists_coll_on(*(s32 *)(pvars->p28 + 0x2548));
                if (coll_line(&pvars->v40, &moby->pos, 1, moby, 0)) {
                    VehicleShotCollResult *t = &coll_result;
                    if (t->w18 == 0 || t->w18 != moby->xB8) {
                        vu0_v4 *tv;
                        tv = &t->v20;
                        moby->pos = *tv;
                        moby->b20 = 1;
                        scratch_vec = pvars->vel;
                        vec_scale(&scratch_vec, &scratch_vec, 0.5f);
                        scratch_vec.w = 5627.925f;
                        damage_info_fill(&damage_info, moby, pvars->w1C, pvars->f18, &scratch_vec);
                        damage_info.b19 = 1;
                        damage_info.h1A = moby->hAA;
                        damage_info.b18 = 0;
                        if (t->w18 != 0) {
                            if (t->w18 != moby->xB8) damage_queue(t->w18, &damage_info);
                        } else {
                            ball_damage(tv, 0, moby, &damage_info, 0.6f);
                        }
                    }
                }
                player_moby_lists_coll_off();
                pvars->v40 = moby->pos;
            }
        }
        if (pvars->age < 0x97) break;
        goto kill;
    }
    case 1:
        vec_set_length(pvars, pvars, -0.1f);
        vec_add_ba(&scratch_vec, &moby->pos, &pvars->vel);
        class_sound_play_mp(2, 0, moby, 0x1094);
        if (pvars->variant != 0) {
            damage_info.v = moby->pos;
            damage_info.v.w = 0.5f;
            if (sphere_in_view_mp(&damage_info, &view_dist, 96.0f) > 0) {
                if (view_dist < 144.0f) {
                    explosion_spawn(&scratch_vec, 0, 5, 2, 2, 2, 2, 1, 0.17f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else if (view_dist < 576.0f) {
                    explosion_spawn(&scratch_vec, 0, 3, 0, 0, 0, 0, 0, 0.17f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    explosion_spawn(&scratch_vec, 0, 0, 0, 0, 0, 0, 0, 0.17f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
            }
        } else {
            explosion_spawn(&scratch_vec, 0, 5, 2, 2, 2, 2, 0, 0.14f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0,
                              0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    kill:
        moby_remove(moby);
        return;
    }
    if (*D_001D5A10_sda == 1) {
        scratch_vec = moby->pos;
        scratch_vec.w = 0.5f;
        if (sphere_in_view_mp(&scratch_vec, &trail_dist, 96.0f) > 0) {
            draw_callback_add(projectile_glow_draw, moby);
            if (trail_dist < 576.0f) {
                if (pvars->variant != 0) {
                    damage_info.v = moby->pos;
                    projectile_ember_trail(moby, &damage_info, &prev_pos);
                } else {
                    damage_info.v = moby->pos;
                    projectile_spark_trail(moby, &damage_info, &prev_pos);
                }
            }
        }
    } else {
        draw_callback_add(projectile_glow_draw, moby);
        if (pvars->variant != 0) {
            scratch_vec = moby->pos;
            projectile_ember_trail(moby, &scratch_vec, &prev_pos);
        } else {
            scratch_vec = moby->pos;
            projectile_spark_trail(moby, &scratch_vec, &prev_pos);
        }
    }
}
/* localdecomp:end func_L39_005338A8 */
