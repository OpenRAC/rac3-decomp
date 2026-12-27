#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L01_00310538 */
#include "vu0.h"
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 random_next(void);
extern f32 angle_add(f32, f32);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_ember_smoke(void *, void *, s32, s32, f32);
extern s32 particle_spawn_ranged_ember_smoke(void *, void *, s32, f32, s32);
extern struct ImpactBurstEmberBlends impact_burst_ember_blends[];

/* Impact burst at `pos` on a surface with normal `dir`: plays the moby's sound 0, throws 24
   particles in a ring around the normal and 24 more along it, and stores a tiny copy of the
   normal at the start of the moby's pvars. */
void projectile_impact_burst(struct Moby *moby, s32 unused, void *pos, void *dir) {
    struct LobbedItem11ShotVars *pvars = moby->pvar;
    vu0_v4 ahead;
    vu0_v4 origin;
    vu0_v4 small_normal;
    vu0_v4 tangent;
    struct ImpactBurstEmberBlends colors;
    vu0_v4 ring_velocity;
    s32 i;
    f32 slot_angle;

    moby_play_sound(0, 0, moby);
    vec_set_length(&ahead, dir, 2.0f);
    vec_add_ab(&ahead, &ahead, pos);
    vec3_cross(&tangent, pos, &ahead);
    vec_set_length(&origin, dir, 0.15f);
    vec_add_ba(&origin, pos, &origin);
    vec_set_length(&tangent, &tangent, 1.0f);
    vec_scale(&small_normal, dir, 0.0009765625f);
    vec_set_length(&small_normal, &small_normal, 1.0f);
    colors = impact_burst_ember_blends[0];
    slot_angle = rand_angle();
    for (i = 23; i >= 0; i--) {
        vec_rotate_axis(&ring_velocity, &tangent, dir, slot_angle);
        particle_spawn_ember_smoke(&origin, &ring_velocity, colors.unk_00[random_next() % 2], 17, 0.050000004f);
        slot_angle = angle_add(slot_angle, 0.27318197f);
    }
    for (i = 0; i < 24; i++) {
        f32 t = (f32)i / 23.0f * 1.5f;
        particle_spawn_ranged_ember_smoke(pos, &small_normal, colors.unk_00[random_next() % 2], t, rand_int(25, 42));
    }
    pvars->roll = small_normal;
}
/* localdecomp:end func_L01_00310538 */
