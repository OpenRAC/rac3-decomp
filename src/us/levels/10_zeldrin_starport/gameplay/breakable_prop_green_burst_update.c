#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L10_003C4F90 */
extern u8 D_L10_001D66B0_003C4F90[8];
__asm__(".extern D_L10_001D66B0_003C4F90, 16");
extern f32 D_L10_001DE928_003C4F90;
__asm__(".extern D_L10_001DE928_003C4F90, 4");
extern f32 D_L10_001DE92C_003C4F90;
__asm__(".extern D_L10_001DE92C_003C4F90, 4");

/* When `damage_queue_get` reports the moby was hit, plays a sound, drops bolts, spawns debris and a
 * flash effect, then removes the moby with moby_remove. */
void breakable_prop_remains_1ebe_update_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 b;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x7F, D_L10_001D66B0_003C4F90, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(a0, 0x1EBE, 0);
        *(vu0_q *)&b = 0;
        b.z = D_L10_001DE928_003C4F90;
        a = b;
        vec_scale_us(&a, &a, 5.05025f);
        *(vu0_q *)&b = 0;
        b.z = -0.116666675f;
        moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, 2.525125f, 20.0f, 1.0f);
        vec_scale_us(&a, &a, a0->scale);
        vec_rotate_by_matrix_us(&a, &a, a0->matrix);
        vec_add_ab(&a, &a, &a0->position);
        explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, D_L10_001DE92C_003C4F90 * 5.05025f * 0.19801f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x00FFA939, 0x00FFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L10_003C4F90 */
