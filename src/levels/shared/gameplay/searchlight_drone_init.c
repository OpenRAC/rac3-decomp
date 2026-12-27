#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

extern void searchlight_drone_init(struct Moby *);

/* localdecomp:start func_L19_003AB928 */

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the searchlight enemy's pvars: walker speeds, health (100 unless preset), cleared
   timers and sound slot, its starting position and a joint layer, then enters state 1. */
void searchlight_drone_init(struct Moby *moby) {
    SearchlightInitVars *pvars = moby->pvar;
    s32 seven;
    pvars->unk_1D7 = 1;
    pvars->unk_1D8 = 0;
    seven = 7;
    pvars->unk_1D9 = 0;
    pvars->unk_1A8 = 3;
    pvars->unk_1DA = 0;
    pvars->unk_9C = 0;
    pvars->unk_170 = seven;
    pvars->unk_19C = 0.15f;
    pvars->unk_1DB = 0xFF;
    pvars->unk_70 = 0.7f;
    pvars->unk_190 = 0.5f;
    pvars->unk_194 = 0.5f;
    pvars->unk_74 = 0.5f;
    pvars->unk_78 = 0.5f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 1.5707964f;
    pvars->unk_A0 = 0.34906584f;
    walker_set_params(moby, 0.0024f, 0.060000002f, 0.0033510325f, 0.12566371f);
    pvars->unk_58 = 20;
    pvars->unk_5A = 14;
    if (pvars->unk_34 == 0) {
      pvars->unk_34 = 100;
      pvars->unk_30 = 100.0f;
    }
    pvars->unk_3E = 1;
    pvars->unk_40 = 2.0f;
    pvars->unk_39 = 0;
    moby->mode_flags |= 0x10;
    pvars->unk_278 = -1;
    pvars->unk_240 = 0;
    pvars->unk_248 = 0;
    pvars->unk_250 = 0;
    pvars->unk_254 = 0;
    pvars->unk_274 = 0;
    pvars->unk_24C = 0;
    pvars->unk_264 = 0;
    pvars->unk_26C = 0;
    pvars->unk_268 = 0;
    pvars->unk_27C = 0;
    pvars->unk_290 = *(vu0_q *)&moby->position;
    joint_layer_hook(moby, 0, pvars->layer);
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L19_003AB928 */
