#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L21_003A25C0 */

extern u8 obani_zero_vector_us[8];
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn_us(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Destroys a crate-like moby: plays sound 0, spawns crate debris, an explosion, a smoke effect and
 * a particle burst at its first point, drops bolts with `bolts_drop_level` (probably
 * bolts_drop_level) and removes it. */
void obani_float_lamp_destroy_us(u8 *a0) {
    vu0_v4 v;

    moby_play_sound_us(0, 0, a0);
    crate_debris_spawn_us(a0, 0x3F, obani_zero_vector_us, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      1.0f, 3.0f, 1.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    moby_point_position_us(a0, 0, &v);
    glint_pieces_spawn_us(a0, &v, 0x14, 0, obani_zero_vector_us, 0x80808080, 0, 0x5A, 1.0f, 3.0f, 0.4f, 0.7f);
    moby_particle_spray_us(a0, &v, 1.0f, obani_zero_vector_us, 0xF, 0, 1, 0.041666668f, 2.5f, 5.0f, 1.0f);
    explosion_spawn_us((f32 *)&v, 0, 0, 0, 0, 2, 5, 0, 0.7f, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8080, 0x8040, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    bolts_drop_level(a0, 1, 0.0f);
    moby_remove_us(a0);
}
/* localdecomp:end func_L21_003A25C0 */
