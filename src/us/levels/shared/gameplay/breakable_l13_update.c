#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003C41E0 */
#include "vu0.h"
extern u8 D_L13_001D66B0_003C41E0;
__asm__(".extern D_L13_001DEBD8, 4");
__asm__(".extern D_L13_001DEBDC, 4");
__asm__(".extern D_L13_001DEBE0, 4");
extern f32 breakable_l13_spray_height_us;
extern f32 breakable_l13_explosion_scale_us;
extern f32 breakable_l13_particle_size_us;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_0032FE90_003C41E0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Update of a breakable object: any damage plays its break sound, throws debris, particles and an
   explosion, drops bolts and removes it. */
void breakable_l13_update_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 a;
    f32 t;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x3F, &D_L13_001D66B0_003C41E0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        t = 1.0f / a0->pclass->scale;
        *(vu0_q *)&a = 0;
        a.z = breakable_l13_spray_height_us;
        b = a;
        vec_scale_us(&b, &b, t);
        *(vu0_q *)&a = 0;
        a.z = -0.11666667461f;
        moby_particle_spray_us(a0, &b, 0.1f, &a, 0x14, 0, 0.15f, breakable_l13_particle_size_us * t * a0->scale, 20.0f, 1.0f, 0);
        vec_scale_us(&b, &b, a0->scale);
        vec_rotate_by_matrix_us(&b, &b, a0->matrix);
        vec_add_ab(&b, &b, &a0->position);
        func_L01_0032FE90_003C41E0(&b, 0, 0, 0, 0, 2, 5, 0, breakable_l13_explosion_scale_us * t * a0->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L13_003C41E0 */
