#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00528810 */

extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void moby_update_bounds_us(void *);
extern void moby_play_sound_mp(s32, s32, void *);

/* from L39_0054D4B0 (same constructor shape) */
/* Spawns a moby of class 0x15A5 at a1 with velocity a2, quarter scale and random small drift
 * values, and fills its data from the arguments. */
struct Moby *homing_l39_projectile_spawn_us(s32 a0, void *a1, void *a2, s32 a3, s32 a4, f32 f0, f32 f1, f32 f2, f32 f3) {
    struct Moby *object = moby_spawn_us(0x15A5, 0x80);
    struct HomingProjectile2Vars *state;
    f32 lo;
    f32 hi;
    if (object == 0) {
        return 0;
    }
    lo = -0.785398f;
    hi = 0.785398f;
    object->update_dist = 0xFF;
    object->rotation.z = f0;
    object->rotation.y = f1;
    object->draw_dist = 0xFF;
    object->in_view = 1;
    object->state = 0;
    object->scale = object->pclass->scale * 0.25f;
    state = object->pvar;
    state->owner = a0;
    state->unk_64 = a4;
    *(vu0_q *)&object->position = *(vu0_q *)a1;
    *(vu0_q *)&state->unk_20 = *(vu0_q *)a1;
    *(vu0_q *)&state->unk_10 = *(vu0_q *)a2;
    state->unk_50 = rand_range_mp_us(-0.0064466665f, 0.0064466665f);
    state->unk_54 = rand_range_mp_us(-(4.0902f / 255.0f), (4.0902f / 255.0f));
    state->speed = f2;
    state->damage = f3;
    state->unk_3C = 0;
    state->unk_40 = 0;
    state->unk_44 = 0;
    state->unk_48 = rand_range_mp_us(lo, hi);
    state->unk_4C = rand_range_mp_us(lo, hi);
    state->unk_60 = a3;
    state->unk_34 = 0xFA;
    moby_update_bounds_us(object);
    moby_play_sound_mp(0, 0, object);
    return object;
}
/* localdecomp:end func_L39_00528810 */
