#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "vu0.h"


/* declared by functions of L16_003E6C48.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L16_003E7280 */
extern f32 vec_length(void *);
extern s32 frame_counter;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 kerwan_energy_ball_fade_delay;

/* Launches the held energy ball: stores its velocity, drift, speed, target moby and the frame at
   which it starts to fade, and switches it to the flying state. */
void kerwan_energy_ball_launch(struct Moby *ball, vu0_q *velocity, vu0_q *drift, s32 target_moby) {
    struct KerwanEnergyBallVars *pvars = ball->pvar;
    pvars->shrink_start_frame = frame_counter + kerwan_energy_ball_fade_delay;
    *(vu0_q *)&pvars->unk_20 = *velocity;
    *(vu0_q *)&pvars->delta = *drift;
    pvars->length = vec_length(velocity);
    *(s32 *)&pvars->boss_moby = target_moby;
    moby_set_state(ball, 1, -1);
}
/* localdecomp:end func_L16_003E7280 */

/* localdecomp:start func_L16_003E7300 */
/* Keeps a held energy ball in the thrower's hands: sets its size, sets its velocity to reach the
   hand point next update and copies the drift. */
void kerwan_energy_ball_hold(struct Moby *ball, vu0_q *hand_pos, vu0_q *drift, f32 size) {
    struct KerwanEnergyBallVars *pvars = ball->pvar;
    /* BUG: both branches do the same. */
    if (1.0f < size) { pvars->size2 = size; } else { pvars->size2 = size; }
    vec_sub_ab(&pvars->unk_20, hand_pos, &ball->position);
    *(vu0_q *)&pvars->delta = *drift;
}
/* localdecomp:end func_L16_003E7300 */
