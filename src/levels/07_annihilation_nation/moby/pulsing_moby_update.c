#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D2AB8 */
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);
extern u8 zero_vector[] __attribute__((section(".sdata")));

/* Update of a moby that feeds the change in its rotation to `moby_record_motion`, probably so that part
   of it sways as it turns. */
void moby_turn_motion_update(struct Moby *moby) {
    struct MobyTurnMotionVars *vars = moby->pvar;

    if (moby->state == 0) {
        vars->rot = moby->rotation;
        vars->unk_6C |= 0x10;
        moby_set_state(moby, 1, -1);
    }
    moby_record_motion(vars->unk_30, zero_vector, &vars->rot, &moby->rotation);
    vars->rot = moby->rotation;
}
/* localdecomp:end func_L07_003D2AB8 */

/* localdecomp:start func_L07_003D2B30 */
void moby_init_disabled(struct Moby *arg0);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Update of a hidden moby that pulses in color; initializes it on the first frame. */
void pulsing_moby_update(struct Moby *moby) {
    u8 *vars = moby->pvar;

    if (moby->state == 0) {
        moby_init_disabled(moby);
    }
    moby_colour_pulse(moby, vars + 8, 0x7FC81414, 0x7FC81460, 0.0942477882f);
}
/* localdecomp:end func_L07_003D2B30 */

/* localdecomp:start func_L07_003D2B98 */
/* If byte i of the moby's private data is set, unhides the moby and restores its collision. */
void moby_enable_if_flagged(struct Moby *moby, s32 slot) {
    if (((u8 *)moby->pvar)[slot] != 0) {
        struct MobyClass *moby_class = moby->pclass;
        moby->mode_flags &= 0xFFBC;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
    }
}
/* localdecomp:end func_L07_003D2B98 */

/* localdecomp:start func_L07_003D2BE0 */
void moby_sounds_stop(s32, s32);
void moby_set_state(void *, s32, s32);

/* Initializes the moby as disabled: no collision, hidden flags set and sounds stopped, then
   state 1. */
void moby_init_disabled(struct Moby *moby) {
    moby->collision = 0;
    moby->mode_flags = (u16) (((moby->mode_flags) | 0x43) & 0xEFFF);
    moby_sounds_stop((s32) moby, 1);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003D2BE0 */
