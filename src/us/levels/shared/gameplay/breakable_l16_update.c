#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003E35D8 */
/* from `breakable_wreck_1e85_update` (src/levels/05_daxx/gameplay/breakable_wreck_1e5e_update.c), the same code with level 16's values */
#include "vu0.h"
extern f32 breakable_l16_spray_height_us;
__asm__(".extern D_L16_001DF4BC, 4");
extern f32 breakable_l16_explosion_scale_us;
__asm__(".extern D_L16_001DF4C0, 4");
extern u8 D_L16_001D66B0_003E35D8[8];
__asm__(".extern D_L16_001D66B0_003E35D8, 16");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 func_L01_0032FE90_003E35D8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Update of a breakable object: any damage plays its break sound, throws debris, particles and an
   explosion, drops bolts and removes it. */
void breakable_l16_update_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 b;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x7F, D_L16_001D66B0_003E35D8, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(a0, 0x1CB1, 0);
        *(vu0_q *)&b = 0;
        b.z = breakable_l16_spray_height_us;
        a = b;
        vec_scale_us(&a, &a, 5.6500368f);
        *(vu0_q *)&b = 0;
        b.z = -0.116666675f;
        moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, 1.5f, 20.0f, 1.0f);
        vec_scale_us(&a, &a, a0->scale);
        vec_rotate_by_matrix_us(&a, &a, a0->matrix);
        vec_add_ab(&a, &a, &a0->position);
        func_L01_0032FE90_003E35D8(&a, 0, 0, 0, 0, 2, 5, 0, breakable_l16_explosion_scale_us * 5.6500368f * 0.17439000f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L16_003E35D8 */
