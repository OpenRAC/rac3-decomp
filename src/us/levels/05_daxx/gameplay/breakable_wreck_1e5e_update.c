#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L05_003D99D8 */
extern f32 daxx_breakable_1e5e_debris_speed;
__asm__(".extern D_L05_001DF1A8, 4");
extern f32 daxx_breakable_1e5e_blast_size;
__asm__(".extern D_L05_001DF1AC, 4");
extern s32 daxx_breakable_1e5e_blast_colour_a;
__asm__(".extern D_L05_001DF1A0, 4");
extern s32 daxx_breakable_1e5e_blast_colour_b;
__asm__(".extern D_L05_001DF1A4, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* When the moby is destroyed (`damage_queue_get` nonzero), spawns debris and effects, plays a sound,
 * spawns a moby of class 0x1E5E, drops bolts probably via bolts_drop_level, and removes itself. */
void daxx_breakable_1e5e_update(struct Moby *a0) {
    vu0_v4 c;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *cp;
    u8 *m;

    if (damage_queue_get(a0, -1, 0) != 0) {
        cp = &c;
        m = a0->matrix;
        c = *(vu0_v4 *)m;
        c.z -= 0.5f;
        vec_set_length_us(cp, cp, 0.10000001f);
        crate_debris_spawn_us(a0, 0x7F, cp, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound_us(0, 0, a0);
        moby_spawn_at_moby(a0, 0x1E5E, 0);
        *(vu0_q *)&b = 0;
        b.x = daxx_breakable_1e5e_debris_speed;
        a = b;
        vec_scale_us(&a, &a, 15.651901f);
        *(vu0_q *)&b = 0;
        b.z = -0.116666675f;
        moby_particle_spray_us(a0, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, 1.5f, 20.0f, 1.0f);
        vec_scale_us(&a, &a, a0->scale);
        vec_rotate_by_matrix_us(&a, &a, m);
        vec_add_ab(&a, &a, &a0->position);
        explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, daxx_breakable_1e5e_blast_size * 15.651901f * 0.06389f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x1000000, 0, daxx_breakable_1e5e_blast_colour_a, daxx_breakable_1e5e_blast_colour_a, 0, 0, 0, 0,
                          daxx_breakable_1e5e_blast_colour_b, daxx_breakable_1e5e_blast_colour_b, 0, 0);
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L05_003D99D8 */
