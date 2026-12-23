#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0039D7F8 */
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease(f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 game_mode_current_splitters;

/* Turns the moby's rotation at +0xF4 by up to -90 degrees, with an eased motion, while the game
   is in mode 6, and back again afterwards. pvars +0 is the progress (0 to 1) and +8 the starting
   angle. */
void game_mode_6_quarter_turn_update(u8 *moby) {
    f32 *pvars = *(f32 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        pvars[0] = 0.0f;
        pvars[2] = *(f32 *)(moby + 0xF4);
        moby_set_state(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (game_mode_current_splitters == 6) {
            moby_set_state(moby, 2, -1);
        }
        return;
    case 2:
        pvars[0] += 0.012f;
        if (pvars[0] >= 1.0f) {
            pvars[0] = 1.0f;
            moby_set_state(moby, 3, -1);
        } else if (game_mode_current_splitters != 6) {
            moby_set_state(moby, 4, -1);
        }
        *(f32 *)(moby + 0xF4) = angle_add(pvars[2], cosine_ease(0.0f, -1.5707964f, pvars[0]));
        break;
    case 3:
        if (game_mode_current_splitters != 6) {
            moby_set_state(moby, 4, -1);
        }
        return;
    case 4:
        pvars[0] -= 0.012f;
        if (pvars[0] <= 0.0f) {
            pvars[0] = 0.0f;
            moby_set_state(moby, 1, -1);
        } else if (game_mode_current_splitters == 6) {
            moby_set_state(moby, 2, -1);
        }
        *(f32 *)(moby + 0xF4) = angle_add(pvars[2], cosine_ease(0.0f, -1.5707964f, pvars[0]));
        break;
    }
}
/* localdecomp:end func_L03_0039D7F8 */
