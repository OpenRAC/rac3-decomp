#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003DA1A8 */
void draw_callback2_add(void *, void *);
s32 moby_state_entered(void *);
void rope_simulate(void *);
void rope_hit_targets(void *);
extern s32 D_L07_001DE948_003DA1A8;
extern s32 rope_params_strike_us;
extern u8 rope_draw_callback_us[];

/* Per-frame update of a moby: in states 0 and 1 points its two data slots at a table when the
 * animation ends or after 0x15 frames, calls `rope_simulate`, adds draw_callback2_add, and
 * increments a saturating frame counter. */
void rope_update_us(struct Moby *moby) {
    u16 state_time;
    u8 state;
    struct RopeVars *pvars;

    state = moby->state;
    pvars = moby->pvar;
    switch (state) {                              /* irregular */
    case 0:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_114 = &D_L07_001DE948_003DA1A8;
        }
        if ((u16) (moby->state_time) >= 0x15U) {
            pvars->unk_110 = &D_L07_001DE948_003DA1A8;
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_114 = &rope_params_strike_us;
        }
        if ((u16) (moby->state_time) >= 0x15U) {
            pvars->unk_110 = &rope_params_strike_us;
        }
        rope_hit_targets(moby);
        break;
    }
    rope_simulate(moby);
    draw_callback2_add(rope_draw_callback_us, moby);
    state_time = moby->state_time;
    if (state_time <= 0xFFFEU) {
        moby->state_time = (u16) (state_time + 1);
    }
}
/* localdecomp:end func_L07_003DA1A8 */
