#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

/* localdecomp:start func_L01_003B2688 */
extern u8 *moby_array;
extern void moby_set_state(s32, s32, s32);

typedef struct {
    s32 terminal;
    u8 pad4[4];
    void *terminal2;
} ChallengeRoundLinkVars;
typedef struct {
    u8 pad0[0x18];
    s32 first_round;
    u8 pad1C[0x2C - 0x1C];
    f32 unk_2C;
    s32 unk_30;
} ChallengeTerminalInitVars;

/* Initializes a terminal: links the chain of rounds that starts at its first-round moby back to
   the terminal, sets the update distance byte and enters state 1. */
void challenge_terminal_init(struct Moby *moby, void *vars) {
    struct Moby *terminal = moby;
    ChallengeTerminalInitVars *terminal_vars = vars;
    s32 first_round;
    struct Moby *link;
    ChallengeRoundLinkVars *link_vars;

    terminal->update_dist = 0xFF;
    first_round = terminal_vars->first_round;
    if (first_round != -1) {
        link = (struct Moby *)(moby_array + (first_round << 8));
        for (;;) {
            if (link->oclass == 0x19E3) {
                link_vars = link->pvar;
                link_vars->terminal2 = terminal;
                link = (struct Moby *)(moby_array + (link_vars->terminal << 8));
                continue;
            }
            ((ChallengeRoundLinkVars *)link->pvar)->terminal = (s32)terminal;
            break;
        }
    }
    if (terminal_vars->unk_30 == 0) {
        if (terminal_vars->unk_2C == -8.0f) {
            terminal_vars->unk_2C = 0.0f;
        }
    }
    moby_set_state((s32)terminal, 1, -1);
}
/* localdecomp:end func_L01_003B2688 */
