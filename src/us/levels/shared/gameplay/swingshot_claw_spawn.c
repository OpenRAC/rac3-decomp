#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_0052AE98 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_point_position_us(struct SwingshotClawWeapon *, s32, u8 *);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_update_bounds_us(struct Moby *);

/* Spawns a moby of class 0x18E1 following a0: stores a0 and f in its vars, sets grey colour, copies
 * a0's position and matrix, starts animation 0 and returns it, or null if the spawn fails. */
struct Moby *swingshot_claw_spawn_us(struct SwingshotClawWeapon *a0, f32 f) {
    struct Moby *m = moby_spawn_us(0x18E1, 0x80);
    struct SwingshotClawVars *p;
    if (m != 0) {
        p = m->pvar;
        p->unk_04 = f;
        p->weapon = a0;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        moby_set_colour(m, 0x80, 0x80, 0x80);
        moby_point_position_us(a0, 0, &m->position);
        m->matrix[0] = a0->unk_C0;
        m->matrix[1] = a0->unk_D0;
        m->matrix[2] = a0->unk_E0;
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        moby_update_bounds_us(m);
        m->state = 0;
        m->mode_flags |= 5;
    }
    return m;
}
/* localdecomp:end func_L39_0052AE98 */
