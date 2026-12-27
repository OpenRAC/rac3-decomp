#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

extern void searchlight_drone_init_us(struct Moby *);

/* localdecomp:start func_L19_003A9D50 */

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the searchlight enemy's pvars: walker speeds, health (100 unless preset), cleared
   timers and sound slot, its starting position and a joint layer, then enters state 1. */
void searchlight_drone_init_us(struct Moby *m) {
    SearchlightInitVars *v = m->pvar;
    s32 seven;
    v->unk_1D7 = 1;
    v->unk_1D8 = 0;
    seven = 7;
    v->unk_1D9 = 0;
    v->unk_1A8 = 3;
    v->unk_1DA = 0;
    v->unk_9C = 0;
    v->unk_170 = seven;
    v->unk_19C = 0.15f;
    v->unk_1DB = 0xFF;
    v->unk_70 = 0.7f;
    v->unk_190 = 0.5f;
    v->unk_194 = 0.5f;
    v->unk_74 = 0.5f;
    v->unk_78 = 0.5f;
    v->unk_7C = 1.0f;
    v->unk_80 = 1.5707964f;
    v->unk_A0 = 0.34906584f;
    walker_set_params(m, 0.00166666671f, 0.0500000045f, 0.00232710573f, 0.104719765f);
    v->unk_58 = 20;
    v->unk_5A = 14;
    if (v->unk_34 == 0) {
      v->unk_34 = 100;
      v->unk_30 = 100.0f;
    }
    v->unk_3E = 1;
    v->unk_40 = 2.0f;
    v->unk_39 = 0;
    m->mode_flags |= 0x10;
    v->unk_278 = -1;
    v->unk_240 = 0;
    v->unk_248 = 0;
    v->unk_250 = 0;
    v->unk_254 = 0;
    v->unk_274 = 0;
    v->unk_24C = 0;
    v->unk_264 = 0;
    v->unk_26C = 0;
    v->unk_268 = 0;
    v->unk_27C = 0;
    v->unk_290 = *(vu0_q *)&m->position;
    joint_layer_hook(m, 0, v->layer);
    moby_set_state(m, 1, 1);
}
/* localdecomp:end func_L19_003A9D50 */
