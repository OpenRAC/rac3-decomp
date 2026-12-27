#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L11_003ACE38 */
extern vu0_v4 D_L11_001E84E0_003ACE38;
extern s32 D_L11_001E1020_003ACE38[12] __attribute__((section(".sdata")));
__asm__(".extern D_L11_001DE190_003ACE38, 4");
extern s32 D_L11_001DE190_003ACE38;
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_gravity_up(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void obani_trooper_shot_build_arc_us(struct Moby *);

/* Spawns a moby (class 0x1C55) at pos with an owner field and a saved vector, snaps it to the
 * ground with a line test, adds a shadow, and claims a free slot of 12 in `trooper_shot_arc_slots_us`. Returns
 * the moby or 0. */
struct Moby *obani_trooper_fire_us(vu0_v4 *pos, s32 a1, vu0_v4 *a2)
{
    vu0_v4 s0[2];
    vu0_v4 mtx;
    vu0_v4 a;
    vu0_v4 b;
    struct Moby *m;
    struct ObaniTrooperFireVars *v;
    s32 i;

    s0[0] = *a2;
    m = moby_spawn_us(0x1C55, 0x80);
    if (m != 0) {
        *(s32 *)&m->parent = a1;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->state = 0;
        v = m->pvar;
        m->position = *pos;
        moby_gravity_up(m, &mtx, 1);
        vec_set_length_us(&a, &mtx, 3.0f);
        vec_set_length_us(&b, &mtx, -3.0f);
        vec_add_ba(&a, &a, &m->position);
        vec_add_ab(&b, &b, &m->position);
        if (coll_line_us(&a, &b, 2, (s32)m->parent, 0) != 0) {
            m->position = D_L11_001E84E0_003ACE38;
            vec_set_length_us(&a, &mtx, 0.75f);
            vec_add_ab(&m->position, &m->position, &a);
        }
        v->unk_14 = D_L11_001DE190_003ACE38;
        v->unk_00 = s0[0];
        v->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
        m->state = 0;
        v->unk_18 = 0;
        obani_trooper_shot_build_arc_us(m);
        v->unk_2C = 5;
        for (i = 0; i < 12; i++) {
            if (D_L11_001E1020_003ACE38[i] == 0) {
                D_L11_001E1020_003ACE38[i] = 1;
                v->unk_40 = i;
                break;
            }
        }
    }
    return m;
}
/* localdecomp:end func_L11_003ACE38 */
