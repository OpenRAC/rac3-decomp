#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L17_003BCB88 */
extern s32 zero_vector_crash_site_us[2];
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void moby_spawn_copy(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void glint_pieces_spawn_us(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Destroys a moby with effects: plays its sound 0, throws the pieces in piece_mask, spawns a
   wreck moby of wreck_class (if nonzero) and, as the three switches ask, glint debris, a particle
   spray and an explosion at a point offset along its up axis. Then drops its bolts and deletes
   it. */
void moby_explode_and_drop_bolts_us(struct Moby *self, s32 id, s32 snd, f32 speed, f32 scale, s32 fx1, s32 fx2, s32 fx3, s32 col1, s32 col2, s32 col3, s32 col4, s32 col5, u8 flag) {
    vu0_v4 pos, vel;
    vu0_v4 *pt;

    moby_play_sound_us(0, 0, self);
    crate_debris_spawn_us(self, id, zero_vector_crash_site_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (snd != 0) moby_spawn_copy(self, snd);
    pt = &pos;
    pos = *(vu0_v4 *)&self->position;
    vel = *(vu0_v4 *)&self->matrix[2];
    vec_set_length_us(&vel, &vel, self->scale / self->pclass->scale * speed);
    vec_add_ab(&pos, &pos, &vel);
    if (fx1 != 0) {
        glint_pieces_spawn_us(self, pt, self->scale / self->pclass->scale * 4.0f, 0x14, 0,
                          zero_vector_crash_site_us, 0.166666672f, 1.0f, 1.5f, col1, 0, 0x5A);
    }
    if (fx2 != 0) {
        moby_particle_spray_us(self, pt, 1.0f, zero_vector_crash_site_us, 0xF, 0, 0.0416666679f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (fx3 != 0) {
        explosion_spawn_us((u8 *)pt, 0, 0, 0, 0, 4, 5, 0,
                          self->scale / self->pclass->scale * scale, 0.0f, 0.0f, 0.0f,
                          flag, 1, 0, 0, 0, 0, 0x1000000, 0, col2, col3, 0, 0, 0, 0, col4, col5, 0, 0);
    }
    bolts_drop_level(self, 1, 0.0f);
    moby_remove_us(self);
}
/* localdecomp:end func_L17_003BCB88 */
