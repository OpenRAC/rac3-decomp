#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003E6138 */
#include "vu0.h"
/* from `koros_breakable_cone_queue_update` (same effect-spawn shape) */
__asm__(".extern D_L16_001DF640_003E6138, 4");
__asm__(".extern D_L16_001DF644_003E6138, 4");
__asm__(".extern D_L16_001DF648_003E6138, 4");
extern f32 D_L16_001DF640_003E6138;
extern f32 D_L16_001DF644_003E6138;
extern f32 D_L16_001DF648_003E6138;
extern s32 damage_queue_get(void *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_0032FE90_003E6138(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
/* When hit, the object bursts: debris, sound, a spawned moby, particles, an explosion above it
   and a bolt drop, and it removes itself. */
void kerwan_exploding_object_update_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 b;
    f32 t;
    if (damage_queue_get(a0, -1, 0) != 0) {
        *(vu0_q *)&a = 0;
        a.y = -1.0f;
        a.z = -0.5f;
        vec_set_length_us(&a, &a, 0.0666666701f);
        vec_rotate_by_matrix_us(&a, &a, a0->matrix);
        crate_debris_spawn_us(a0, 0x7F, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound_us(0, 0, a0);
        moby_spawn_at_moby(a0, 0x1D25, 0);
        t = 7.61092901f;
        *(vu0_q *)&b = 0;
        b.y = D_L16_001DF640_003E6138;
        b.z = D_L16_001DF644_003E6138;
        c = b;
        vec_scale_us(&c, &c, t);
        *(vu0_q *)&b = 0;
        b.z = -0.1166666746f;
        moby_particle_spray_us(a0, &c, 0.1f, &b, 0x14, 0, 0.15f, 1.5f, 20.0f, 1.0f, 0);
        vec_scale_us(&c, &c, a0->scale);
        vec_rotate_by_matrix_us(&c, &c, a0->matrix);
        vec_add_ab(&c, &c, &a0->position);
        func_L01_0032FE90_003E6138(&c, 0, 0, 0, 0, 2, 5, 0, D_L16_001DF648_003E6138 * a0->scale * t, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L16_003E6138 */
