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

/* localdecomp:start func_L10_003C4B00 */
extern u8 D_L10_001D66B0_003C4B00[8];
__asm__(".extern D_L10_001D66B0_003C4B00, 16");
extern f32 D_001DE914_sda;
__asm__(".extern D_001DE914_sda, 4");
extern f32 D_001DE918_sda;
__asm__(".extern D_001DE918_sda, 4");
extern f32 D_001DE91C_sda;
__asm__(".extern D_001DE91C_sda, 4");

/* When `damage_queue_get` reports a hit, plays a sound, spawns crate debris and an effect moby
 * (0x1EBA), emits a particle burst via `explosion_spawn_us`, drops bolts and removes the moby. */
void breakable_swap_explode_update_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 b;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x7F, D_L10_001D66B0_003C4B00, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(a0, 0x1EBA, 0);
        *(vu0_q *)&b = 0;
        b.y = D_001DE914_sda;
        b.z = D_001DE918_sda;
        a = b;
        vec_scale_us(&a, &a, 3.252349853515625f);
        *(vu0_q *)&b = 0;
        b.z = -0.116666675f;
        moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, 1.6261749267578125f, 20.0f, 1.0f);
        vec_scale_us(&a, &a, a0->scale);
        vec_rotate_by_matrix_us(&a, &a, a0->matrix);
        vec_add_ab(&a, &a, &a0->position);
        explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, D_001DE91C_sda * 3.252349853515625f * 0.3074699938297272f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L10_003C4B00 */
