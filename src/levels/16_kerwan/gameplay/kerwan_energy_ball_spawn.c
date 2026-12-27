#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L16_003E6C48 */
extern struct Moby *moby_spawn(s32, s32);
extern void kerwan_energy_ball_arcs_update(struct Moby *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 kerwan_energy_ball_next_arc_set;
extern vu0_v4 zero_vector __attribute__((section(".sdata")));

typedef struct {
    s32 unk_00;
    u8 *owner;
    s32 unk_08;
    u8 padC[4];
    s32 unk_10;
    f32 damage;
    f32 size;
    s32 unk_1C;
    vu0_q unk_20;
} KerwanEnergyBallSpawnVars;

/* Spawns the Kerwan boss's energy ball (class 0x1D01) at a point with a full size and damage,
   gives it the next of eight sets of lightning arcs and returns it, or 0 if no moby slot is
   free. */
struct Moby *kerwan_energy_ball_spawn(struct Moby *owner, vu0_q *start, f32 size, f32 damage) {
    struct Moby *ball;
    KerwanEnergyBallSpawnVars *pvars;
    s32 arc_set;

    ball = moby_spawn(0x1D01, 0x80);
    if (ball != 0) {
        ball->update_dist = 0xFF;
        pvars = ball->pvar;
        ball->draw_dist = owner->draw_dist;
        *(vu0_q *)&ball->position = *start;
        pvars->owner = (u8 *)owner;
        pvars->damage = damage;
        arc_set = kerwan_energy_ball_next_arc_set;
        pvars->size = size;
        pvars->unk_1C = arc_set << 5;
        pvars->unk_00 = 0;
        pvars->unk_08 = -1;
        pvars->unk_10 = 0;
        kerwan_energy_ball_next_arc_set = (arc_set + 1) % 8;
        qzero(&pvars->unk_20);
        kerwan_energy_ball_arcs_update(ball, &zero_vector, 1);
        moby_set_state(ball, 0, -1);
    }
    return ball;
}
/* localdecomp:end func_L16_003E6C48 */
