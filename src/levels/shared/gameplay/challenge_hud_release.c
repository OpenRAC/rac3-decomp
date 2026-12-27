#include "common.h"
#include "names/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B4D58 */
extern s32 gui_slot_release(s32);

/* Releases the round's HUD (GUI slot 0) if the round has a time limit. */
void challenge_hud_release(struct Moby *moby, struct Challenge2Vars *vars) {
    if (vars->time_limit != 0) {
        gui_slot_release(0);
    }
}
/* localdecomp:end func_L01_003B4D58 */
