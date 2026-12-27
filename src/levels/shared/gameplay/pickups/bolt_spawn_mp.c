#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00565750 */

extern struct Moby *moby_spawn(s32, s32);

/* from rac2-decomp's func_L11_004349F8 */
struct Moby *bolt_spawn_mp(struct Moby *owner, void *start, void *direction, s32 ember_color, s32 impact_color, f32 damage, f32 scale, f32 speed) {
    vu0_q t[2];
    vu0_q *saved = &t[1];
    struct Moby *moby;
    struct Bolt2Vars *pvars;

    t[0] = *(vu0_q *)start;
    *saved = *(vu0_q *)direction;
    moby = moby_spawn(0x1B79, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        moby->parent = owner;
        pvars = moby->pvar;
        moby->light = owner->light;
        moby->position = pvars->position;
        *(vu0_q *)&pvars->position = t[0];
        *(vu0_q *)&pvars->unk_20 = *saved;
        pvars->speed = speed;
        pvars->damage = damage;
        pvars->ember_color = ember_color;
        pvars->impact_color = impact_color;
        pvars->unk_38 = 0;
        pvars->unk_34 = 0;
        moby->scale = scale;
    }
    return moby;
}
/* localdecomp:end func_L39_00565750 */
