#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
extern u8 D_L10_001D66B0_003C5F98[8];
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void bolts_drop_level(void *, s32, f32);

/* localdecomp:start func_L10_003C5F98 */
#include "vu0.h"
__asm__(".extern D_L10_001DE978, 4");
__asm__(".extern D_L10_001DE97C, 4");
__asm__(".extern D_L10_001DE980, 4");
__asm__(".extern D_L10_001DE984, 4");
extern f32 exploding_breakable_point_x_starport_us;
extern f32 exploding_breakable_point_y_starport_us;
extern f32 exploding_breakable_point_z_starport_us;
extern f32 exploding_breakable_explosion_scale_starport_us;
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_0032FE90_003C5F98(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, sprays particles from a point on it,
   sets off a small explosion, drops bolts and removes itself. */
void exploding_breakable_starport_update_us(struct Moby *m) {
    vu0_v4 p;
    vu0_v4 a;
    vu0_q z;

    if (damage_queue_get(m, -1, 0) != 0) {
        moby_play_sound_us(0, 0, m);
        crate_debris_spawn_us(m, 7, D_L10_001D66B0_003C5F98, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        z = 0;
        *(vu0_q *)&a = z;
        a.x = exploding_breakable_point_x_starport_us;
        a.y = exploding_breakable_point_y_starport_us;
        a.z = exploding_breakable_point_z_starport_us;
        p = a;
        vec_scale_us(&p, &p, 6.016847f);
        *(vu0_q *)&a = z;
        a.z = -0.116666675f;
#ifdef VERSION_KR
        {
            f32 size = m->scale * 1.5f;
            moby_particle_spray_us(m, &p, 0.1f, &a, 0x14, 0, 0, 0.15f, size * 6.016847f, 20.0f, 1.0f);
        }
#else
        moby_particle_spray_us(m, &p, 0.1f, &a, 0x14, 0, 0, 0.15f, m->scale * 9.02527f, 20.0f, 1.0f);
#endif
        vec_scale_us(&p, &p, m->scale);
        vec_rotate_by_matrix_us(&p, &p, m->matrix);
        vec_add_ab(&p, &p, &m->position);
#ifdef VERSION_KR
        {
            f32 size = exploding_breakable_explosion_scale_starport_us * 6.016847f;
            func_L01_0032FE90_003C5F98(&p, 0, 0, 0, 0, 2, 5, 0, size * m->scale, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        }
#else
        func_L01_0032FE90_003C5F98(&p, 0, 0, 0, 0, 2, 5, 0, exploding_breakable_explosion_scale_starport_us * 6.016847f * m->scale, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
#endif
        bolts_drop_level(m, 1, 0.0f);
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L10_003C5F98 */
