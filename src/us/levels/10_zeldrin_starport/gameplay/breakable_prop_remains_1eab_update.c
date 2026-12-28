#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* NTSC-U counterpart of func_L05_003C3C98 (src/levels/05_daxx/L05_003DBE18.c) */
#include "vu0.h"
/* localdecomp:start func_L10_003C3C98 */
extern u8 D_L10_001D66B0_003C3C98[8];
__asm__(".extern D_L10_001D66B0_003C3C98, 16");
extern f32 breakable_debris_throw_speed_starport_us;
__asm__(".extern D_L10_001DE8C8, 4");
extern f32 breakable_explosion_size_starport_us;
__asm__(".extern D_L10_001DE8CC, 4");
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

/* When `damage_queue_get` reports a hit, plays a sound, spawns crate debris and an effect moby
 * (0x1EAB), emits a particle burst via `explosion_spawn_us`, drops bolts and removes the moby. */
void breakable_prop_debris_update_starport_us(struct Moby *a0) {
    vu0_v4 a;
    vu0_v4 b;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0xF, D_L10_001D66B0_003C3C98, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(a0, 0x1EAB, 0);
        *(vu0_q *)&b = 0;
        b.z = breakable_debris_throw_speed_starport_us;
        a = b;
        vec_scale_us(&a, &a, 21.81024932861328f);
        *(vu0_q *)&b = 0;
        b.z = -0.11666667461395264f;
#ifdef VERSION_KR
        {
            f32 size = a0->scale * 1.5f;
            moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, size * 21.81024932861328f, 20.0f, 1.0f);
        }
#else
        moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, a0->scale * 32.71537399291992f, 20.0f, 1.0f);
#endif
        vec_scale_us(&a, &a, a0->scale);
        vec_rotate_by_matrix_us(&a, &a, a0->matrix);
        vec_add_ab(&a, &a, &a0->position);
#ifdef VERSION_KR
        {
            f32 size = breakable_explosion_size_starport_us * 21.81024932861328f;
            explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, size * a0->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF, 0x9090FF, 0, 0, 0, 0, 0x5186FF, 0x2A5CFF, 0, 0);
        }
#else
        explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, breakable_explosion_size_starport_us * 21.81024932861328f * a0->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF, 0x9090FF, 0, 0, 0, 0, 0x5186FF, 0x2A5CFF, 0, 0);
#endif
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L10_003C3C98 */
