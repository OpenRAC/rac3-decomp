#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U version of `holostar_projectile_spawn`, with a 180-frame lifetime. */
/* localdecomp:start func_L23_003AF078 */
extern struct Moby *moby_spawn_us(s32, s32);
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");

/* Spawns a projectile (class 0x1BC8) at pos with the given velocity, set to expire 180 frames
   from now. A nonzero last argument makes it home in on the hero. Returns the new moby, or 0 if
   none could be spawned. */
struct Moby *holostar_projectile_spawn_us(s32 a0, vu0_q *pos, vu0_q *target, s32 a3, s32 a4, s32 a5) {
    struct Moby *m = moby_spawn_us(0x1BC8, 0x80);
    struct HolostarProjectileVars *v;

    if (m != 0) {
        m->state = 0;
        m->update_dist = 0xFF;
        v = m->pvar;
        *(vu0_q *)&m->position = *pos;
        *(vu0_q *)&v->velocity = *target;
        v->target_moby = a3;
        v->owner = a0;
        v->unk_08 = frame_counter_holostar + 180;
        v->homing = a5;
    }
    return m;
}
/* localdecomp:end func_L23_003AF078 */
