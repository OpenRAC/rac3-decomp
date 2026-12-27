#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_003BF0C0 */
extern u8 zero_vector;
__asm__(".extern D_L23_001D66B0, 16");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);
void breakable_smoke_puffs(void *, f32, f32, f32);

/* Breakable object update: once anything has damaged it, plays its sound, throws debris and
   smoke puffs, drops its bolts and removes itself. */
void breakable_update_a(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        crate_debris_spawn(self, 3, &zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      2.5f, 3.0f, 2.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs(self, 0.35f, 0.65f, 0.25f);
        bolts_drop_level(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BF0C0 */

/* localdecomp:start func_L23_003BF1A8 */
__asm__(".extern D_L23_001D66B0, 16");
extern void breakable_smoke_puffs(void *, f32, f32, f32);

/* Same as `breakable_update_a` with a wider spread of smoke puffs. */
void breakable_update_b(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        crate_debris_spawn(self, 3, &zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      2.5f, 3.0f, 2.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs(self, 0.45f, 0.65f, 0.25f);
        bolts_drop_level(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BF1A8 */

/* localdecomp:start func_L23_003BF290 */
#include "vu0.h"
extern s32 rand_below(s32);
extern void vec_jitter(f32 *v, f32 r);
extern f32 rand_range(f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);

/* Spawns 30 smoke puffs around the moby: `spread` is the horizontal radius, `height` the
   half-range of their height and `base` its center above the moby. */
void breakable_smoke_puffs(void *moby, f32 spread, f32 height, f32 base) {
    vu0_v4 pos;
    vu0_v4 vel;
    s32 i;
    s32 variation;

    for (i = 0; i < 30; i++) {
        variation = rand_below(30);
        qzero(&pos);
        vec_jitter(&pos.x, spread);
        pos.z = rand_range(-height, height) + base;
        vec_add_ab(&pos, &((struct Moby *)moby)->position, &pos);
        qzero(&vel);
        vec_jitter(&vel.x, 0.0060000005f);
        vel.z += rand_range(0.0f, 0.010000001f);
        particle_spawn_smoke_puff(&pos, &vel, 0x70507080, 0, 0x4B, variation + 0x1E, variation + 0x6E, i < 26);
    }
}
/* localdecomp:end func_L23_003BF290 */

/* localdecomp:start func_L23_003BF3B0 */
__asm__(".extern D_L23_001D66B0, 16");

/* Breakable object update like `breakable_update_a`, with larger debris and its own smoke spread. */
void breakable_update_c(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        crate_debris_spawn(self, 31, &zero_vector, 255, 180, 0, 0, 35, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs(self, 0.5f, 0.5f, 0.25f);
        bolts_drop_level(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BF3B0 */

/* localdecomp:start func_L23_003BF488 */
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern void moby_sounds_stop(struct Moby *a0, s32 a1);

/*
 * While `game_mode_current` is 2, hides the moby, zeroes its word and stops its sounds. Otherwise
 * restores those from the values in its class data.
 */
void moby_hide_in_game_mode_2(struct Moby *moby) {
    if (game_mode_current == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        struct MobyClass *class_data = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= class_data->mode_flags & 0x1000;
        moby->collision = class_data->collision;
    }
}
/* localdecomp:end func_L23_003BF488 */
