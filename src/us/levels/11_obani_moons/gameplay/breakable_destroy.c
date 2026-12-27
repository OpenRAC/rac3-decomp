#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `breakable_destroy`. Constants changed from PAL to NTSC-U: 0.03 -> 0.025; 0.16
 * -> 0.133333; 58 -> 70; 0.02 -> 0.0166667.
 */
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L11_003BB9C0 */
extern u8 D_L11_001D66B0_003BB9C0[8];
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_spawn_copy(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void func_L02_00426140_003BB9C0(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_0032FE90_003BB9C0(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Destroys a breakable object: plays its first sound, throws the pieces in piece_mask, drops the
   level's bolts and deletes the moby. It can also leave a moby of wreck_class in its place and
   add glints, a particle spray and an explosion, offset along direction by a distance scaled with
   the moby. */
void breakable_destroy_us(void *self, s32 id, void *direction, s32 unused, s32 sound, s32 sparks, s32 smoke, s32 burst, u32 color, f32 scale, f32 radius) {
    vu0_v4 dir, pos, offset, velocity;
    struct Moby *m = self;
    vu0_v4 *dirp = &dir;
    *(vu0_q *)dirp = *(vu0_q *)direction;
    moby_play_sound_us(0, 0, self);
    crate_debris_spawn_us(self, id, D_L11_001D66B0_003BB9C0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (sound) moby_spawn_copy(self, sound);
    pos = m->position;
    offset = *dirp;
    vec_set_length_us(&offset, &offset, (m->scale / m->pclass->scale) * scale);
    vec_add_ab(&pos, &pos, &offset);
    vec_set_length_us(&velocity, dirp, 0.0250000022f);
    if (sparks) func_L02_00426140_003BB9C0(self, &pos, 1.0f, 15, 0, &velocity, 0.13333334f, 0.5f, 1.0f, color, 0, 70);
    if (smoke) moby_particle_spray_us(self, &pos, &velocity, 15, 0, 1, 1.5f, 0.0166666675f, 2.0f, 6.0f, 1.0f);
    if (burst) func_L01_0032FE90_003BB9C0(&pos, 0, 0, 0, 0, 2, 5, 0, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0, radius, 0.0f, 0.0f, 0.0f);
    bolts_drop_level(self, 1, 0.0f);
    moby_remove_us(self);
}
/* localdecomp:end func_L11_003BB9C0 */
