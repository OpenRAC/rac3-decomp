#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003BD810 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);

/* Spawns a moby (class 0x1A9F) linked to the given owner at the given position and rotation, then
 * recursively spawns the next one in the chain until arg5 links exist. Returns the first moby. */
struct Moby *arena_homing_shot_spawn_us(struct Moby *a0, u8 *a1, u8 *a2, s32 a3, u8 a4, s32 a5, s32 a6) {
    struct Moby *m;
    struct ArenaHomingShotL07Vars *d;
    u8 *p10;
    u8 *pF0;

    m = moby_spawn_us(0x1A9F, 0x80);
    if (m != 0) {
        m->parent = a0;
        d = m->pvar;
        p10 = &m->position;
        pF0 = &m->rotation;
        *(vu0_q *)p10 = *(vu0_q *)a1;
        *(vu0_q *)pF0 = *(vu0_q *)a2;
        m->mode_flags = a0->mode_flags;
        m->draw_dist = a0->draw_dist;
        m->update_dist = 0xFF;
        m->in_view = 1;
        d->unk_0C = 0x1E;
        d->unk_10 = 0;
        m->state = 1;
        d->target = a3;
        d->unk_0E = a6;
        d->damage = a4;
        if (a6 > 0) {
            m->mode_flags |= 9;
            m->opacity = (s32)((1.0f - (f32)a6 / (f32)a5) * 128.0f);
        }
        if (a6 + 1 < a5) {
            d->unk_00 = arena_homing_shot_spawn_us(m, p10, pF0, a3, a4, a5, a6 + 1);
        }
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L07_003BD810 */
