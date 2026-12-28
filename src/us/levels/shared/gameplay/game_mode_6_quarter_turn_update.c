#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039C098 */
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease_us(f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 D_L03_001D6694_0039C098;

/*
 * Turns the moby's rotation by up to -90 degrees, with an eased motion, while the game is in mode
 * 6, and back again afterwards. pvars +0 is the progress (0 to 1) and +8 the starting angle.
 */
void game_mode_6_quarter_turn_update_us(struct Moby *a0) {
    struct GameMode6QuarterTurnVars *pv = a0->pvar;
    if (a0->state == 0) {
        pv->unk_00 = 0.0f;
        pv->unk_08 = a0->rotation.y;
        moby_set_state(a0, 1, -1);
    }
    switch (a0->state) {
    case 1:
        if (D_L03_001D6694_0039C098 == 6) {
            moby_set_state(a0, 2, -1);
        }
        return;
    case 2:
        pv->unk_00 += 0.01f;
        if (pv->unk_00 >= 1.0f) {
            pv->unk_00 = 1.0f;
            moby_set_state(a0, 3, -1);
        } else if (D_L03_001D6694_0039C098 != 6) {
            moby_set_state(a0, 4, -1);
        }
        a0->rotation.y = angle_add_us(pv->unk_08, cosine_ease_us(0.0f, -DEG_TO_RAD(90.0f), pv->unk_00));
        break;
    case 3:
        if (D_L03_001D6694_0039C098 != 6) {
            moby_set_state(a0, 4, -1);
        }
        return;
    case 4:
        pv->unk_00 -= 0.01f;
        if (pv->unk_00 <= 0.0f) {
            pv->unk_00 = 0.0f;
            moby_set_state(a0, 1, -1);
        } else if (D_L03_001D6694_0039C098 == 6) {
            moby_set_state(a0, 2, -1);
        }
        a0->rotation.y = angle_add_us(pv->unk_08, cosine_ease_us(0.0f, -DEG_TO_RAD(90.0f), pv->unk_00));
        break;
    }
}
/* localdecomp:end func_L03_0039C098 */
