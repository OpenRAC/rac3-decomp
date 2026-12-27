#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U version of `projectile_spawn`. Constants changed from PAL to NTSC-U: 67 -> 80. */

/* localdecomp:start func_L23_0032AA28 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);

/* Spawns a moby of class 0xF5D at a position, stores a direction and a value in its vars, builds
 * its orientation basis from the direction and an up vector found at the position, and sets its
 * scale; returns it or 0. */
struct Moby *projectile_spawn(vu0_v4 *pos, vu0_v4 *dir, f32 *arg, f32 scale)
{
    vu0_v4 up;
    vu0_v4 fwd;
    struct Moby *m;
    struct ProjectileL23Vars *v;

    gravity_direction_us(pos, &up, 1);
    m = moby_spawn_us(0xF5D, 0x80);
    if (m != 0) {
        v = m->pvar;
        v->unk_1C = *arg;
        v->unk_10 = 0x50;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->state = 0;
        *(vu0_v4 *)&m->position = *pos;
        *(vu0_v4 *)&v->unk_00 = *dir;
        v->unk_18 = 0;
        v->unk_14 = 0;
        vec_set_length_us(&fwd, dir, 1.0f);
        m->scale = scale;
        *(vu0_v4 *)&m->matrix[0] = fwd;
        func_0038CE90(&m->matrix[1], m->matrix, &up);
        vec_set_length_us(&m->matrix[1], &m->matrix[1], 1.0f);
        func_0038CE90(&m->matrix[2], &m->matrix[1], m->matrix);
        m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
    }
    return m;
}
/* localdecomp:end func_L23_0032AA28 */
