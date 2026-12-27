#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L09_003EE968 */
extern u8 D_L09_001D66B0_003EE968[8];
__asm__(".extern D_L09_001D66B0_003EE968, 16");
extern f32 D_001DF568_sda;
__asm__(".extern D_001DF568_sda, 4");
extern f32 D_001DF56C_sda;
__asm__(".extern D_001DF56C_sda, 4");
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

/* When the moby is hit, plays a sound, spawns debris (probably crate_debris_spawn), a visual effect
 * and a scaled burst via `explosion_spawn_us`, drops bolts (probably bolts_drop_level), then removes
 * the moby. */
void breakable_prop_large_update_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 b;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x1F, D_L09_001D66B0_003EE968, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(a0, 0x1EE0, 0);
        *(vu0_q *)&b = 0;
        b.z = D_001DF568_sda;
        a = b;
        vec_scale_us(&a, &a, 8.448086738586426f);
        *(vu0_q *)&b = 0;
        b.z = -0.11666667461395264f;
        moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, a0->scale * 12.672130584716797f, 20.0f, 1.0f);
        vec_scale_us(&a, &a, a0->scale);
        vec_rotate_by_matrix_us(&a, &a, a0->matrix);
        vec_add_ab(&a, &a, &a0->position);
        explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, D_001DF56C_sda * 8.448086738586426f * a0->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF8A, 0xBD66, 0, 0, 0, 0, 0xFF8A, 0xBD66, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L09_003EE968 */
