#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_003ECC28 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a walking moby: fills its state block with walker parameters (speeds, turn limits,
 * hit points of 1 if unset), calls walker_set_params, enters state 5, and scales its size from its
 * class. */
s32 ball_bot_init_state_us(struct Moby *a0) {
    struct BallBot2Vars *p = a0->pvar;

    p->unk_7C = 1.0f;
    p->unk_190 = 0.5f;
    p->unk_194 = 0.5f;
    p->unk_1DC = -1;
    p->unk_74 = 0.5f;
    p->unk_170 = 4;
    p->unk_1A8 = 3;
    p->unk_19C = 0.15f;
    p->unk_1D7 = 1;
    p->unk_70 = 0.7f;
    p->unk_78 = 0.5f;
    p->unk_80 = DEG_TO_RAD(85.0f);
    p->unk_A0 = DEG_TO_RAD(20.0f);
    p->unk_9C = 0.008277778f;
    p->unk_AC = -1;
    walker_set_params(a0, 0.0125f, 0.3166667f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    if (p->unk_34 == 0) {
        p->unk_30 = 1.0f;
        p->unk_34 = 1;
    }
    p->unk_40 = 0.2f;
    a0->update_dist = 0xFF;
    a0->draw_dist = 0xFF;
    moby_set_state(a0, 5, 4);
    p->unk_2D4 = a0->pclass->scale / 60.0f;
    p->scale = a0->pclass->scale;
    a0->scale = a0->pclass->scale / 60.0f;
    if (a0->cur_seq != 0) {
        moby_anim_blend_us(a0, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L40_003ECC28 */
