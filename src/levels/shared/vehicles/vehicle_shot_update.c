#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

/* declared by functions of L39_00533790.c, which this file was cut from */
extern void vehicle_shot_predict_impact(void *);

/* localdecomp:start func_L39_005338A8 */
#include "vu0.h"
typedef struct VehicleShotPvars {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 age;
    /* 0x18 */ f32 damage;
    /* 0x1C */ s32 flags;
    /* 0x20 */ s32 variant;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 *unk_28;
    /* 0x2C */ u8 frames_to_impact;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 pos;
} VehicleShotPvars;
extern struct CollResult coll_result;
extern f32 render_time_fraction_mp;
extern s32 *D_001D5A10_sda;
__asm__(".extern D_001D5A10_sda, 4");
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
void vehicle_shot_update(struct Moby *moby) {
    s32 state = moby->state;
    VehicleShotPvars *pvars = moby->pvar;
    vu0_v4 prev_pos;
    vu0_v4 scratch_vec;
    VehicleShotDamageInfo damage_info;
    f32 view_dist;
    f32 trail_dist;
    switch (state) {
    case 0: {
        s32 check_interval;
        prev_pos = moby->position;
        vec_add_ab(&moby->position, &pvars->vel, &moby->position);
        if (moby->position.x < 2.0f || 1021.0f < moby->position.x || moby->position.y < 2.0f || 1021.0f < moby->position.y ||
            moby->position.z < 2.0f || 1021.0f < moby->position.z) goto kill;
        pvars->age++;
        if (pvars->frames_to_impact != 0) pvars->frames_to_impact--;
        vehicle_shot_predict_impact(moby);
        if (pvars->frames_to_impact == 0) {
            vu0_v4 *pv = &pvars->unk_30;
            moby->position = *pv;
            moby->state = 1;
            scratch_vec = pvars->vel;
            vec_scale(&scratch_vec, &scratch_vec, 0.5f);
            scratch_vec.w = 5627.925f;
            damage_info_fill(&damage_info, moby, pvars->flags, pvars->damage, &scratch_vec);
            damage_info.unk_19 = 1;
            damage_info.unk_1A = moby->oclass;
            damage_info.unk_18 = 0;
            ball_damage(pv, 0, moby, &damage_info, 1.0f);
        } else {
            check_interval = 0;
            if (pvars->age < 0x96) {
                if (0.65f < render_time_fraction_mp && render_time_fraction_mp < 0.8f) check_interval = 1;
                else if (0.8f <= render_time_fraction_mp) check_interval = 3;
            }
            if ((pvars->age & check_interval) == check_interval) {
                player_moby_lists_coll_on(((VehicleShotPvarsUnk28 *)pvars->unk_28)->unk_2548);
                if (coll_line(&pvars->pos, &moby->position, 1, moby, 0)) {
                    struct CollResult *t = &coll_result;
                    if (t->moby == 0 || t->moby != moby->parent) {
                        vu0_v4 *tv;
                        tv = &t->pos;
                        moby->position = *tv;
                        moby->state = 1;
                        scratch_vec = pvars->vel;
                        vec_scale(&scratch_vec, &scratch_vec, 0.5f);
                        scratch_vec.w = 5627.925f;
                        damage_info_fill(&damage_info, moby, pvars->flags, pvars->damage, &scratch_vec);
                        damage_info.unk_19 = 1;
                        damage_info.unk_1A = moby->oclass;
                        damage_info.unk_18 = 0;
                        if (t->moby != 0) {
                            if (t->moby != moby->parent) damage_queue(t->moby, &damage_info);
                        } else {
                            ball_damage(tv, 0, moby, &damage_info, 0.6f);
                        }
                    }
                }
                player_moby_lists_coll_off();
                pvars->pos = moby->position;
            }
        }
        if (pvars->age < 0x97) break;
        goto kill;
    }
    case 1:
        vec_set_length(pvars, pvars, -0.1f);
        vec_add_ba(&scratch_vec, &moby->position, &pvars->vel);
        class_sound_play_mp(2, 0, moby, 0x1094);
        if (pvars->variant != 0) {
            damage_info.pos = moby->position;
            damage_info.pos.w = 0.5f;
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
        scratch_vec = moby->position;
        scratch_vec.w = 0.5f;
        if (sphere_in_view_mp(&scratch_vec, &trail_dist, 96.0f) > 0) {
            draw_callback_add(projectile_glow_draw, moby);
            if (trail_dist < 576.0f) {
                if (pvars->variant != 0) {
                    damage_info.pos = moby->position;
                    projectile_ember_trail(moby, &damage_info, &prev_pos);
                } else {
                    damage_info.pos = moby->position;
                    projectile_spark_trail(moby, &damage_info, &prev_pos);
                }
            }
        }
    } else {
        draw_callback_add(projectile_glow_draw, moby);
        if (pvars->variant != 0) {
            scratch_vec = moby->position;
            projectile_ember_trail(moby, &scratch_vec, &prev_pos);
        } else {
            scratch_vec = moby->position;
            projectile_spark_trail(moby, &scratch_vec, &prev_pos);
        }
    }
}
/* localdecomp:end func_L39_005338A8 */
