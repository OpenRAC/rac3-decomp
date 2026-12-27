#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039D7F8 */
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease(f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 game_mode_current_splitters;

/*
 * Turns the moby's rotation by up to -90 degrees, with an eased motion, while the game is in mode
 * 6, and back again afterwards. pvars +0 is the progress (0 to 1) and +8 the starting angle.
 */
void game_mode_6_quarter_turn_update(struct Moby *moby) {
    struct GameMode6QuarterTurnVars *pvars = moby->pvar;
    if (moby->state == 0) {
        pvars->unk_00 = 0.0f;
        pvars->unk_08 = moby->rotation.y;
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 1:
        if (game_mode_current_splitters == 6) {
            moby_set_state(moby, 2, -1);
        }
        return;
    case 2:
        pvars->unk_00 += 0.012f;
        if (pvars->unk_00 >= 1.0f) {
            pvars->unk_00 = 1.0f;
            moby_set_state(moby, 3, -1);
        } else if (game_mode_current_splitters != 6) {
            moby_set_state(moby, 4, -1);
        }
        moby->rotation.y = angle_add(pvars->unk_08, cosine_ease(0.0f, -1.5707964f, pvars->unk_00));
        break;
    case 3:
        if (game_mode_current_splitters != 6) {
            moby_set_state(moby, 4, -1);
        }
        return;
    case 4:
        pvars->unk_00 -= 0.012f;
        if (pvars->unk_00 <= 0.0f) {
            pvars->unk_00 = 0.0f;
            moby_set_state(moby, 1, -1);
        } else if (game_mode_current_splitters == 6) {
            moby_set_state(moby, 2, -1);
        }
        moby->rotation.y = angle_add(pvars->unk_08, cosine_ease(0.0f, -1.5707964f, pvars->unk_00));
        break;
    }
}
/* localdecomp:end func_L03_0039D7F8 */
