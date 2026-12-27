#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"

/* localdecomp:start func_L20_003E3958 */
extern u8 final_boss_zero_vector[8];
__asm__(".extern D_L20_001D66B0, 16");
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);

/* Spawns a moby (class 0x1CC1) at a1 with velocity a2, owner a0, and two values a3 and a4, sets its
 * heading from the velocity, stops its sounds, sets state 1 and emits a sparkle. Returns the moby. */
struct Moby *boss_beam_spawn_us(u8 *a0, u8 *a1, struct FloranaEnemyProjectileVars *a2, u8 a3, s32 a4) {
    struct Moby *m;
    struct BossBeamL20Vars *d;
    u8 *p;
    vu0_q q;

    m = moby_spawn_us(0x1CC1, 0x40);
    if (m != 0) {
        m->parent = a0;
        m->in_view = 1;
        m->draw_dist = 0xFF;
        m->update_dist = 0xFF;
        d = m->pvar;
        q = *(vu0_q *)a1;
        p = d->start_copy;
        *(vu0_q *)&m->position = q;
        *(vu0_q *)p = q;
        *(vu0_q *)&d->unk_00 = *(vu0_q *)a2;
        m->rotation.z = fast_atan2_us(*(f32 *)a2, a2->from.y);
        m->rotation.y = -fast_atan2_us(vec_length_xy_us(a2), a2->from.z);
        d->unk_2C = 0.5f;
        d->damage = a3;
        d->damage_flags = a4;
        d->unk_25 = 0x14;
        d->unk_34 = 0;
        d->unk_30 = 0;
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        moby_set_state(m, 1, -1);
        particle_spawn_sparkle(p, 10, 0x3F00005F, 0, 2, final_boss_zero_vector, 0, 2.0f, 3.0f, 0.0f);
    }
    return m;
}
/* localdecomp:end func_L20_003E3958 */
