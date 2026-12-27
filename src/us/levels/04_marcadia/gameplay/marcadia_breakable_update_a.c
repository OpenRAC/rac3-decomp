#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L04_003E9C70 */
extern u8 D_L04_001D66B0_003E9C70[8];
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* When `damage_queue_get` reports a hit, plays a sound, bursts `crate_debris_spawn_us` (probably
 * crate_debris_spawn) pieces and an effect particle burst, drops bolts via `bolts_drop_level`
 * (probably bolts_drop_level) and removes the moby (a breakable crate). */
void marcadia_breakable_update_a_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 a;
    f32 t;
    struct Moby *e;

    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x7FF, D_L04_001D66B0_003E9C70, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        e = moby_spawn_at_moby(a0, 0x1CC9, 0);
        if (e != 0) {
            e->collision = e->pclass->collision;
        }
        t = a0->scale / 0.14969000f;
        *(vu0_q *)&a = 0;
        a.z = t + t;
        b = a;
        *(vu0_q *)&a = 0;
        a.z = -0.116666675f;
        moby_particle_spray_us(a0, &b, 0.1f, &a, 0x50, 3, 0.15f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&b, &b, &a0->position);
        explosion_spawn_us(&b, 0, 0, 0, 0, 2, 5, 0, t, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L04_003E9C70 */
