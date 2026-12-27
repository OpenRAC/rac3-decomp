#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L07_00327350 */
extern float D_L07_001DCA08;
__asm__(".extern D_L07_001DCA08, 4");
extern float D_L07_001DCA0C;
__asm__(".extern D_L07_001DCA0C, 4");
extern float D_L07_001DCA10;
__asm__(".extern D_L07_001DCA10, 4");
extern s32 arena_spectator_wave_period;
__asm__(".extern D_L07_001DCA14, 4");
extern float arena_spectator_wave_half_width;
__asm__(".extern D_L07_001DCA18, 4");
extern s32 annihilation_frame_counter;
__asm__(".extern D_L07_001DEF40, 16");
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_below(s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern float fast_atan2(float, float);
extern float angle_between(float, float);
extern float angle_add(float, float);

/* Update of what is probably an arena spectator. It switches between three states, driven by
   level values compared with 2.5 (each with a 1 in 60 chance per frame), and picks an idle
   animation for each. In state 3 it plays animation 4 while a beam rotating about the point
   (500, 600) passes over it, like a stadium wave. */
void arena_spectator_update(struct Moby *moby) {
    float centre[4];
    float wave_angle, heading, unused_y;
    s32 sequence;
    u8 current_sequence;
    float threshold = 2.5f;

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            current_sequence = moby->cur_seq;
            if (current_sequence != rand_below(2)) {
                sequence = rand_below(2);
                moby_anim_blend(moby, sequence, 0, 8);
            }
        }
        if (D_L07_001DCA10 < threshold && rand_below(60) == 0) {
            moby_set_state(moby, 2, -1);
        } else if (threshold < D_L07_001DCA08 && rand_below(60) == 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            current_sequence = moby->cur_seq;
            if (current_sequence != rand_below(2) + 2) {
                sequence = rand_below(2);
                moby_anim_blend(moby, sequence + 2, 0, 8);
            }
        } else if (threshold < D_L07_001DCA0C && rand_below(60) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        centre[3] = 1.0f;
        centre[0] = 500.0f;
        centre[1] = 600.0f;
        centre[2] = 500.0f;
        wave_angle = ((float)(annihilation_frame_counter % arena_spectator_wave_period) * -6.2831855f) / (float)arena_spectator_wave_period + 3.1415927f;
        heading = fast_atan2(moby->position.x - centre[0], moby->position.y - centre[1]);
        if (angle_between(heading, wave_angle) < arena_spectator_wave_half_width
            || angle_between(heading, angle_add(wave_angle, 3.1415927f)) < arena_spectator_wave_half_width) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
        } else if (moby->anim_flags & 2) {
            current_sequence = moby->cur_seq;
            if (current_sequence != rand_below(2)) {
                sequence = rand_below(2);
                moby_anim_blend(moby, sequence, 0, 8);
            }
        }
        if (D_L07_001DCA0C < threshold && rand_below(60) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_00327350 */
