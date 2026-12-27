#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/challenge_terminal_reset.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern u8 *moby_array;
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B28D0 */
/* Puts the moby into state 10. */
void challenge_terminal_finish(s32 moby) {
    moby_set_state(moby, 10, -1);
}
/* localdecomp:end func_L01_003B28D0 */

/* localdecomp:start func_L01_003B28F0 */
/* Returns 1 if the moby is in state 10. */
s32 challenge_terminal_is_finished(struct Moby *moby) {
    return moby->state == 10;
}
/* localdecomp:end func_L01_003B28F0 */

/* localdecomp:start func_L01_003B2900 */
/* Resets a terminal: clears its challenge start frame and enters state 1. */
void challenge_terminal_reset(struct Moby *moby) {
    ((struct ChallengeResetRoundsVars *)moby->pvar)->unk_60 = 0;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
}
/* localdecomp:end func_L01_003B2900 */

/* localdecomp:start func_L01_003B2928 */
extern void challenge_round_release_carriers(struct Moby *a0);
extern struct Moby *challenge_next_round(struct Moby *a0);

/* Walks the terminal's chain of rounds up to the class 0x19E4 end moby and runs
   `challenge_round_release_carriers` on each. */
void challenge_reset_rounds(struct Moby *terminal) {
    s32 first_round = ((struct ChallengeResetRoundsVars *)terminal->pvar)->first_round;
    struct Moby *round;

    if (first_round != -1) {
        round = moby_array + first_round * 256;
        while (round != 0 && round->oclass != 6628) {
            challenge_round_release_carriers(round);
            round = challenge_next_round(round);
        }
    }
}
/* localdecomp:end func_L01_003B2928 */

/* localdecomp:start func_L01_003B29A8 */
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);

/* Teleports the hero to the cuboid named in the terminal's pvars and, if a second number is set,
   passes it to `camera_fixed_reset`. */
void challenge_teleport_hero(struct Moby *terminal) {
    struct ChallengeTeleportHeroVars *vars = terminal->pvar;
    u8 *cuboid = level_cuboids_l01[0] + (vars->unk_10 << 7);
    hero_teleport(cuboid + 48, cuboid + 112, 0, 1);
    if (vars->record_index != -1) {
        camera_fixed_reset(vars->record_index);
    }
}
/* localdecomp:end func_L01_003B29A8 */

/* localdecomp:start func_L01_003B2A08 */
extern u8 *moby_array_003B2A08;
__asm__(".extern D_L01_001E001C_003B2A08, 16");
extern s32 challenge_round_enemy_total(struct Moby *);

/* Sums `challenge_round_enemy_total` over every round in the terminal's chain, up to the class 0x19E4 end
   moby. */
s32 challenge_terminal_enemy_total(struct Moby *terminal) {
    s32 total = 0;
    struct Moby *round = moby_array_003B2A08 + (((struct ChallengeResetRoundsVars *)terminal->pvar)->first_round << 8);
    while (round != 0 && round->oclass != 6628) {
        struct ChallengeVars *round_vars = round->pvar;
        total += challenge_round_enemy_total(round);
        round = moby_array_003B2A08 + (round_vars->moby_index << 8);
    }
    return total;
}
/* localdecomp:end func_L01_003B2A08 */
