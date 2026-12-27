#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L40_003F14B0 */
extern f32 D_001DB760_sda;
__asm__(".extern D_001DB760_sda, 4");
extern f32 D_001DB764_sda;
__asm__(".extern D_001DB764_sda, 4");
extern void game_spring(void *, void *, f32, f32, f32, f32);
extern s32 unit_position_is_clear(void *, void *);

/*
 * Moves the moby's z toward the target at d+0x268 with game_spring, and restores the old value if
 * `unit_position_is_clear` rejects the new position.
 */
void ranger_bot_height_spring_us(struct Moby *a0) {
    vu0_q v;
    f32 saved;
    struct SquadVars *d;
    f32 x;

    saved = a0->position.z;
    d = a0->pvar;
    x = D_001DB760_sda * 0.000277777785f;
    game_spring(&a0->position.z, d->rate2, d->target, x, x, D_001DB764_sda * 0.0166666675f);
    v = *(vu0_q *)&a0->position;
    if (unit_position_is_clear(a0, &v) == 0) {
        a0->position.z = saved;
    }
}
/* localdecomp:end func_L40_003F14B0 */
