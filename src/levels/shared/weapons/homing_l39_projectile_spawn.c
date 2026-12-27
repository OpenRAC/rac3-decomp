#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00528D28 */

extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void moby_update_bounds(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);

/* from L39_0054D4B0 (same constructor shape) */
/* Spawns a projectile (class 0x15A5) for owner at position that steers toward target_point, with
   the given yaw, pitch, speed and damage, then plays its sound. Returns the moby, or 0 when none
   is free. */
struct Moby *homing_l39_projectile_spawn(s32 owner, void *position, void *target_point, s32 a3, s32 a4, f32 yaw, f32 pitch, f32 speed, f32 damage) {
    struct Moby *moby = moby_spawn(0x15A5, 0x80);
    struct HomingProjectile2Vars *pvars;
    f32 lo;
    f32 hi;
    if (moby == 0) {
        return 0;
    }
    lo = -0.785398f;
    hi = 0.785398f;
    moby->update_dist = 0xFF;
    moby->rotation.z = yaw;
    moby->rotation.y = pitch;
    moby->draw_dist = 0xFF;
    moby->in_view = 1;
    moby->state = 0;
    moby->scale = moby->pclass->scale * 0.25f;
    pvars = moby->pvar;
    pvars->owner = owner;
    pvars->unk_64 = a4;
    *(vu0_q *)&moby->position = *(vu0_q *)position;
    *(vu0_q *)&pvars->unk_20 = *(vu0_q *)position;
    *(vu0_q *)&pvars->unk_10 = *(vu0_q *)target_point;
    pvars->unk_50 = rand_range_mp(-0.007736f, 0.007736f);
    pvars->unk_54 = rand_range_mp(-0.019248f, 0.019248f);
    pvars->speed = speed;
    pvars->damage = damage;
    pvars->unk_3C = 0;
    pvars->unk_40 = 0;
    pvars->unk_44 = 0;
    pvars->unk_48 = rand_range_mp(lo, hi);
    pvars->unk_4C = rand_range_mp(lo, hi);
    pvars->unk_60 = a3;
    pvars->unk_34 = 0xD0;
    moby_update_bounds(moby);
    moby_play_sound_mp(0, 0, moby);
    return moby;
}
/* localdecomp:end func_L39_00528D28 */
