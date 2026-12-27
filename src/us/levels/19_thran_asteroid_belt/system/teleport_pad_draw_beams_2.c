#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

extern void vec_scale_us(void *, void *, f32);
extern u8 D_L19_001D66F0_003D66D8;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L19_003D66D8 */
__asm__(".extern D_L19_001DED5C, 4");
__asm__(".extern D_L19_001DED60, 4");
extern f32 thran_remains_explosion_scale_us;
extern f32 thran_remains_particle_spread_us;
extern u8 *moby_spawn_at_moby(void *, s32, s32);

/* Once its animation finishes, plays a sound and spawns debris, an effect and a particle burst
 * scaled by the moby's size, drops bolts, then removes the moby. */
void thran_breakable_remains_update_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 a;
    f32 t;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0xF, &D_L19_001D66F0_003D66D8, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(a0, 0x1EEE, 0);
        t = 1.0f / a0->pclass->scale;
        *(vu0_q *)&b = 0;
        b.z = 0.53f;
        vec_scale_us(&b, &b, t);
        *(vu0_q *)&a = 0;
        a.z = 0.116666675f;
        moby_particle_spray_us(a0, &b, 0.1f, &a, 0x14, 0, 0.15f, thran_remains_particle_spread_us * t * a0->scale, 20.0f, 1.0f, 0);
        vec_scale_us(&b, &b, a0->scale);
        vec_rotate_by_matrix_us(&b, &b, a0->matrix);
        vec_add_ab(&b, &b, &a0->position);
        explosion_spawn_us(&b, 0, 0, 0, 0, 2, 5, 0, thran_remains_explosion_scale_us * t * a0->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L19_003D66D8 */
