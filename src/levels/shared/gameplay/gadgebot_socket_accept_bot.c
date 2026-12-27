#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L19_003556B0 */
/* Returns the number of hits still needed (pvars +0x10) while the moby is in state 2, and 0
   otherwise. */
s32 gadgebot_socket_bots_needed(struct Moby *moby) {
    struct GadgebotSocketBotsNeededVars *pvars = moby->pvar;
    if (moby->state == 2) {
        return pvars->unk_10;
    }
    return 0;
}
/* localdecomp:end func_L19_003556B0 */

/* localdecomp:start func_L19_003556D0 */
extern void vec_set_length(void *, void *, f32);

/* Writes to out the point one unit along the moby's local x axis from its position. */
void gadgebot_socket_front_point(struct Moby *moby, u8 *out) {
    vec_set_length(out, moby->matrix, 1.0f);
    vec_add_ba(out, out, &moby->position);
}
/* localdecomp:end func_L19_003556D0 */

/* localdecomp:start func_L19_00355720 */
typedef struct {
    char pad0[0x10];
    int hits_left;
    char pad14[0x1C - 0x14];
    int hitter;
} Vars;


extern void moby_play_sound(int, int, struct Moby *);
extern void moby_set_state(struct Moby *, int, int);

/* Counts one hit: remembers the moby that made it, decrements the hits left and plays sound 0, 1
   or 2 as 2, 1 or 0 remain. The last hit also moves the object to state 3. */
void gadgebot_socket_accept_bot(struct Moby *moby, int hitter) {
    Vars *pvars = moby->pvar;
    int hits_left;

    pvars->hitter = hitter;
    hits_left = pvars->hits_left - 1;
    pvars->hits_left = hits_left;
    if (hits_left == 2) {
        moby_play_sound(0, 0, moby);
    } else if (hits_left == 1) {
        moby_play_sound(1, 0, moby);
    } else if (hits_left == 0) {
        moby_play_sound(2, 0, moby);
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L19_00355720 */
