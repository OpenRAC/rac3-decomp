#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003C56A0 */
typedef struct {
    u8 pad0[0x200];
    f32 reel_angle[4];
    f32 reel_target[4];
    s32 reel_target_quarters[4];
    u8 pad230[0x10];
    s32 prize;
    s32 reel_symbol[3];
} SlotMachineReelVars;
extern s32 rand_below(s32);
extern f32 angle_wrap_front(f32);
extern s32 rand_int(s32, s32);

/* Turns the chosen prize into a final symbol for each of the three reels (all matching for a
   win, never all matching for a loss) and sets each reel's target angle a few whole turns plus
   that symbol ahead. The middle reel turns the other way. */
void slot_machine_set_reel_targets(struct Moby *moby)
{
    SlotMachineReelVars *pvars = moby->pvar;
    s32 i;

    for (i = 0; i < 3; i++) {
        pvars->reel_symbol[i] = pvars->prize - 1;
        if (pvars->prize == 0) {
            pvars->reel_symbol[i] += rand_below(4);
        }
    }
    if (pvars->prize == 0 && pvars->reel_symbol[0] == pvars->reel_symbol[1] && pvars->reel_symbol[0] == pvars->reel_symbol[2]) {
        pvars->reel_symbol[2] += rand_below(3) + 1;
    }
    for (i = 0; i < 3; i++) {
        pvars->reel_angle[i] = angle_wrap_front(pvars->reel_angle[i]);
        if (i != 1) {
            pvars->reel_target_quarters[i] = rand_int(4, 6) * 4 + pvars->reel_symbol[i];
        } else {
            s32 turns_quarters = rand_int(4, 6) * 4;
            s32 offset = pvars->reel_symbol[1] - 4;
            pvars->reel_target_quarters[1] = turns_quarters - offset;
        }
        pvars->reel_target[i] = (f32)pvars->reel_target_quarters[i] * 6.2831855f * 0.25f;
    }
}
/* localdecomp:end func_L13_003C56A0 */
