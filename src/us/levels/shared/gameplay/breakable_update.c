#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L05_003DA880 */
extern s32 D_L05_001D66B0_003DA880[2];
__asm__(".extern D_L05_001D66B0_003DA880, 16");
extern f32 D_L05_001DF210;
extern f32 D_L05_001DF214;
__asm__(".extern D_L05_001DF210, 4");
__asm__(".extern D_L05_001DF214, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn_copy_random_turn(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 func_L01_0032FE90_003DA880(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Update for a breakable object: when it takes a hit it plays its sound, throws debris, leaves a
   class 0x1EE3 moby in its place, explodes, drops bolts and removes itself. */
void breakable_update_us(struct Moby *self) {
    vu0_v4 a, b;
    f32 r;

    if (damage_queue_get(self, -1, 0) == 0) return;
    moby_play_sound_us(0, 0, self);
    crate_debris_spawn_us(self, 0x7F, D_L05_001D66B0_003DA880, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    moby_spawn_copy_random_turn(self, 0x1EE3, 0);
    r = self->scale / self->pclass->scale;
    *(vu0_q *)&b = 0;
    b.z = D_L05_001DF210;
    a = b;
    vec_scale_us(&a, &a, r);
    *(vu0_q *)&b = 0;
    b.z = -0.116666675f;
    moby_particle_spray_us(self, &a, &b, 0x14, 0, 0, 0.1f, 0.15f, r * 0.5f, 20.0f, 1.0f);
    vec_scale_us(&a, &a, self->scale);
    vec_rotate_by_matrix_us(&a, &a, self->matrix);
    vec_add_ab(&a, &a, &self->position);
    func_L01_0032FE90_003DA880((u8 *)&a, 0, 0, 0, 0, 2, 5, 0, D_L05_001DF214 * r, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
    bolts_drop_level(self, 1, 0.0f);
    moby_remove_us(self);
}
/* localdecomp:end func_L05_003DA880 */
