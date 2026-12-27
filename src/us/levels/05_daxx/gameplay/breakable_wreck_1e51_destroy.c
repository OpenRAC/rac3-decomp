#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003D9378 */
#include "vu0.h"

extern u8 D_L05_001D66B0_003D9378[8];
__asm__(".extern D_L05_001D66B0_003D9378, 16");
extern f32 daxx_breakable_1e51_debris_rise;
__asm__(".extern D_L05_001DF198, 4");
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Destroys a moby: spawns crate debris and a drop, shows a particle burst via `explosion_spawn_us`,
 * drops bolts, and removes the moby. */
void daxx_breakable_1e51_destroy(struct Moby *o) {
    vu0_v4 b;
    vu0_v4 v;
    vu0_q z;
    struct Moby *m;

    crate_debris_spawn_us(o, 0x1FF, D_L05_001D66B0_003D9378, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    m = moby_spawn_at_moby(o, 0x1E51, 0);
    o->collision = 0;
    o->in_view = 0;
    o->mode_flags |= 1;
    if (m != 0) {
        m->collision = m->pclass->collision;
    }
    z = 0;
    *(vu0_q *)&v = z;
    v.z = daxx_breakable_1e51_debris_rise;
    b = v;
    *(vu0_q *)&v = z;
    v.z = -0.116666675f;
    moby_particle_spray_us(o, &b, 0.100000001f, &v, 0x50, 3, 0, 0.15f, 2.5f, 20.0f, 1.0f);
    vec_add_ba(&b, &b, &o->position);
    explosion_spawn_us(&b, 0, 0, 0, 0, 2, 5, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    bolts_drop_level(o, 1, 0.0f);
    moby_remove_us(o);
}
/* localdecomp:end func_L05_003D9378 */
