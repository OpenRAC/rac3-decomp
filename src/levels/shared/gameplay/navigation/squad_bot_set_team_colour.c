#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L40_003ED980 */
__asm__(".extern D_L40_00246DA0, 6");
extern u8 squad_bot_team_colours[2][3];
extern void moby_set_colour_packed(void *, s32);

/* Tints a squad bot with its team color from the table `squad_bot_team_colours` (RGB per team), only while
   the halfword at pVar +0x160 is 0. team is 0 or 1; a negative value gives black. */
void squad_bot_set_team_colour(struct Moby *moby, s32 team) {
    struct SquadBotSetTeamColourVars *pvars = moby->pvar;
    s32 r = 0;
    s32 g = 0;
    s32 b = 0;
    if (team >= 0) {
        r = squad_bot_team_colours[team][0];
        g = squad_bot_team_colours[team][1];
        b = squad_bot_team_colours[team][2];
    }
    if (pvars->unk_160 == 0) {
        moby_set_colour_packed(moby, (b << 16) | ((g << 8) | 0xFF000000) | r);
    }
}
/* localdecomp:end func_L40_003ED980 */

/* localdecomp:start func_L40_003EDA10 */
__asm__(".extern D_L40_00246DB8, 4");
__asm__(".extern D_L40_00246DC0, 8");
extern s32 squad_bot_exhaust_point;
extern vu0_v4 squad_bot_exhaust_particle_types[] __attribute__((section(".sdata")));
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern void moby_point_position(void *, s32, void *);
extern void *particle_spawn_jet_mp(void *, void *, void *, void *, s32);

/* Emits one exhaust puff of a squad bot from its attach point, drifting down with a random
   speed. Does nothing while the byte at moby +0x31 is 0. */
void squad_bot_emit_exhaust(struct Moby *moby) {
    vu0_v4 nozzle_pos;
    vu0_v4 velocity;
    vu0_v4 drift;

    if (moby->in_view != 0) {
        *(vu0_q *)&drift = 0;
        drift.z = -(rand_range_mp(1.0f, 2.0f) * 0.020000001f);
        velocity = drift;
        moby_point_position(moby, squad_bot_exhaust_point, &nozzle_pos);
        particle_spawn_jet_mp(moby, &nozzle_pos, &velocity, &squad_bot_exhaust_particle_types[rand_below_mp(3)], 1);
    }
}
/* localdecomp:end func_L40_003EDA10 */
