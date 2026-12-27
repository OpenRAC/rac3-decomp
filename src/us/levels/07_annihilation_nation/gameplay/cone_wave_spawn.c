#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_0030FC78 */
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void class_sound_play(s32, s32, void *, s32);

extern void cone_wave_damage_us(void *, void *);

/* Spawns a cone wave (class 0xABE) for parent at pos, raised by 0.5 and heading along the given
   angle, with random jitter values for its draw effect. damage is stored for its hits. Returns
   the moby, or 0. */
struct Moby *cone_wave_spawn_us(struct Moby *parent, vu0_q *pos, u8 b, f32 x) {
    vu0_v4 tmp;
    struct Moby *m;
    struct ConeWaveL07Vars *v;
    f32 *p;
    s32 i;

    *(vu0_q *)&tmp = *pos;
    m = moby_spawn_us(0xABE, 0x80);
    if (m != 0) {
        m->update_dist = 0x7F;
        m->draw_dist = 0x7F;
        m->in_view = 1;
        m->light = parent->light;
        v = m->pvar;
        m->position = tmp;
        qzero(&m->rotation);
        m->rotation.z = x;
        m->position.z += 0.5f;
        v->unk_70 = 0.5f;
        m->parent = parent;
        v->damage = b;
        v->unk_74 = 0;
        v->unk_78 = 0;
        p = (f32 *)v;
        for (i = 0; i < 28; i++) {
            p[i] = rand_range_us(-4.0f, 4.0f) * 0.4f / 120.0f;
            if (i == 0 || i == 27) {
                p[i] = 0.0f;
            }
        }
        class_sound_play(0x10, 4, m, 0x1A1F);
        cone_wave_damage_us(m, v);
    }
    return m;
}
/* localdecomp:end func_L07_0030FC78 */
