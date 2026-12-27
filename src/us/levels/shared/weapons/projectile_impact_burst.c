#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/*
 * NTSC-U version of `projectile_impact_burst`. Constants changed from PAL to NTSC-U: 0.05 ->
 * 0.0416667; 17 -> 20; 25 -> 30; 42 -> 50.
 */
/* localdecomp:start func_L01_00310248 */
#include "vu0.h"
extern void moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_angle_us(void);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 random_next_us(void);
extern f32 angle_add_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_ember_smoke(void *, void *, s32, s32, f32);
extern s32 particle_spawn_ranged_ember_smoke_us(void *, void *, s32, f32, s32);
extern struct ImpactBurstEmberBlends impact_burst_ember_blends_us[];

/*
 * Impact burst at `pos` on a surface with normal `dir`: plays the moby's sound 0, throws 24
 * particles in a ring around the normal and 24 more along it, and stores a tiny copy of the normal
 * at the start of the moby's pvars.
 */
void projectile_impact_burst_us(struct Moby *m, s32 unused, void *pos, void *dir) {
    struct LobbedItem11ShotVars *vars = m->pvar;
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    struct ImpactBurstEmberBlends tbl;
    vu0_v4 v4;
    s32 i;
    f32 f;

    moby_play_sound_us(0, 0, m);
    vec_set_length_us(&v0, dir, 2.0f);
    vec_add_ab(&v0, &v0, pos);
    vec3_cross_us(&v3, pos, &v0);
    vec_set_length_us(&v1, dir, 0.15f);
    vec_add_ba(&v1, pos, &v1);
    vec_set_length_us(&v3, &v3, 1.0f);
    vec_scale_us(&v2, dir, 0.0009765625f);
    vec_set_length_us(&v2, &v2, 1.0f);
    tbl = impact_burst_ember_blends_us[0];
    f = rand_angle_us();
    for (i = 23; i >= 0; i--) {
        vec_rotate_axis_us(&v4, &v3, dir, f);
        particle_spawn_ember_smoke(&v1, &v4, tbl.unk_00[random_next_us() % 2], 20, 0.0416666679f);
        f = angle_add_us(f, 0.27318197f);
    }
    for (i = 0; i < 24; i++) {
        f32 t = (f32)i / 23.0f * 1.5f;
        particle_spawn_ranged_ember_smoke_us(pos, &v2, tbl.unk_00[random_next_us() % 2], t, rand_int_us(30, 50));
    }
    vars->roll = v2;
}
/* localdecomp:end func_L01_00310248 */
