#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `breakable_wreck_1c51_update`. Constants changed from PAL to NTSC-U: 0.018 ->
 * 0.015.
 */
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_003AB9B0 */
extern u8 D_L02_001E11E0[];
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, void *, f32, f32, f32, f32, s32, s32, s32);
extern void moby_remove_us(void *);

/* Once `damage_queue_get` reports done, plays a sound, spawns a burst of debris and an effect moby
 * (class 0x1C51) with a velocity, calls `glint_pieces_spawn_us` at a position above the moby, then
 * removes it. */
void breakable_wreck_1c51_update_us(u8 *self) {
    vu0_v4 vel, pos, off;
    struct Moby *r;

    if (damage_queue_get(self, -1, 0) == 0) return;
    moby_play_sound_us(0, 0, self);
    vec_set_length_us(&vel, D_L02_001E11E0, 0.0150000006f);
    crate_debris_spawn_us(self, 7, &vel, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      -1.0f, -1.0f, 1.0f, 1.0f);
    r = moby_spawn_at_moby(self, 0x1C51, 0);
    if (r != 0) r->collision = r->pclass->collision;
    *(vu0_q *)&pos = 0;
    pos.z = 1.0f;
    vec_scale_us(&off, &pos, r->scale * 19.5f);
    vec_add_ab(&pos, &off, self + 0x10);
    glint_pieces_spawn_us(self, &pos, 7, 1, &vel, 1.0f, 3.0f, 0.75f, r->scale * 4.5f, 0x30008720, 0, 0xB4);
    moby_remove_us(self);
}
/* localdecomp:end func_L02_003AB9B0 */
