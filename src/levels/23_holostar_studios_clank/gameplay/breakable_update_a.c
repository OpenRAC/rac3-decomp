#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L23_003BF0C0 */
extern u8 zero_vector;
__asm__(".extern D_L23_001D66B0, 16");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
void breakable_smoke_puffs(void *, f32, f32, f32);

/* Breakable object update: once anything has damaged it, plays its sound, throws debris and
   smoke puffs, drops its bolts and removes itself. */
void breakable_update_a(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        func_L01_00451FE0(self, 3, &zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      2.5f, 3.0f, 2.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs(self, 0.35f, 0.65f, 0.25f);
        func_L01_00451E78(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BF0C0 */

/* localdecomp:start func_L23_003BF1A8 */
extern u8 zero_vector;
__asm__(".extern D_L23_001D66B0, 16");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void breakable_smoke_puffs(void *, f32, f32, f32);

/* Same as `breakable_update_a` with a wider spread of smoke puffs. */
void breakable_update_b(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        func_L01_00451FE0(self, 3, &zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      2.5f, 3.0f, 2.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs(self, 0.45f, 0.65f, 0.25f);
        func_L01_00451E78(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BF1A8 */

/* localdecomp:start func_L23_003BF290 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern s32 rand_below(s32);
extern void vec_jitter(f32 *v, f32 r);
extern f32 rand_range(f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);

/* Spawns 30 smoke puffs around the moby: `spread` is the horizontal radius, `height` the
   half-range of their height and `base` its center above the moby. */
void breakable_smoke_puffs(void *moby, f32 spread, f32 height, f32 base) {
    V4 pos;
    V4 vel;
    s32 i;
    s32 variation;

    for (i = 0; i < 30; i++) {
        variation = rand_below(30);
        qzero(&pos);
        vec_jitter(&pos.x, spread);
        pos.z = rand_range(-height, height) + base;
        vec_add_ab(&pos, (u8 *)moby + 0x10, &pos);
        qzero(&vel);
        vec_jitter(&vel.x, 0.0060000005f);
        vel.z += rand_range(0.0f, 0.010000001f);
        particle_spawn_smoke_puff(&pos, &vel, 0x70507080, 0, 0x4B, variation + 0x1E, variation + 0x6E, i < 26);
    }
}
/* localdecomp:end func_L23_003BF290 */

/* localdecomp:start func_L23_003BF3B0 */
extern u8 zero_vector;
__asm__(".extern D_L23_001D66B0, 16");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                              f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void breakable_smoke_puffs(void *, f32, f32, f32);

/* Breakable object update like `breakable_update_a`, with larger debris and its own smoke spread. */
void breakable_update_c(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        func_L01_00451FE0(self, 31, &zero_vector, 255, 180, 0, 0, 35, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        breakable_smoke_puffs(self, 0.5f, 0.5f, 0.25f);
        func_L01_00451E78(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BF3B0 */

/* localdecomp:start func_L23_003BF488 */
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern void moby_sounds_stop(u8 *a0, s32 a1);

/* While `game_mode_current` is 2, hides the moby, zeroes its word at +0x98 and stops its sounds.
   Otherwise restores those from the values in its class data. */
void moby_hide_in_game_mode_2(u8 *moby) {
    if (game_mode_current == 2) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        u8 *class_data = *(u8 **)(moby + 36);
        *(u16 *)(moby + 52) &= ~0x41;
        *(u16 *)(moby + 52) |= *(u16 *)(class_data + 68) & 0x1000;
        *(s32 *)(moby + 152) = *(s32 *)(class_data + 16);
    }
}
/* localdecomp:end func_L23_003BF488 */
