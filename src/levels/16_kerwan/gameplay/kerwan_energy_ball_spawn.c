#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L16_003E6C48 */
extern u8 *moby_spawn(s32, s32);
extern void kerwan_energy_ball_arcs_update(u8 *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 kerwan_energy_ball_next_arc_set;
extern vu0_v4 zero_vector __attribute__((section(".sdata")));

typedef struct {
    s32 unk0;
    u8 *owner;
    s32 unk8;
    u8 padC[4];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
    u128_t unk20;
} KerwanEnergyBallSpawnVars;

/* Spawns the Kerwan boss's energy ball (class 0x1D01) at a point with a full size and damage,
   gives it the next of eight sets of lightning arcs and returns it, or 0 if no moby slot is
   free. */
u8 *kerwan_energy_ball_spawn(u8 *owner, u128_t *start, f32 size, f32 damage) {
    u8 *ball;
    KerwanEnergyBallSpawnVars *pvars;
    s32 arc_set;

    ball = moby_spawn(0x1D01, 0x80);
    if (ball != 0) {
        ball[0x30] = 0xFF;
        pvars = *(KerwanEnergyBallSpawnVars **)(ball + 0x68);
        *(u16 *)(ball + 0x32) = *(u16 *)(owner + 0x32);
        *(u128_t *)(ball + 0x10) = *start;
        pvars->owner = owner;
        pvars->unk14 = damage;
        arc_set = kerwan_energy_ball_next_arc_set;
        pvars->unk18 = size;
        pvars->unk1C = arc_set << 5;
        pvars->unk0 = 0;
        pvars->unk8 = -1;
        pvars->unk10 = 0;
        kerwan_energy_ball_next_arc_set = (arc_set + 1) % 8;
        qzero(&pvars->unk20);
        kerwan_energy_ball_arcs_update(ball, &zero_vector, 1);
        moby_set_state(ball, 0, -1);
    }
    return ball;
}
/* localdecomp:end func_L16_003E6C48 */
