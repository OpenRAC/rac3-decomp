#include "common.h"
#include "names/levels/level_32.h"

/* localdecomp:start func_L32_0034B5A8 */
extern s32 ring_boss_frame_counter __attribute__((section(".data")));
extern s32 bomb_target_list[4];
extern s32 bomb_target_list_frames[4];

/* Records id in the four-entry list of this frame's targets: first frees entries left from
   earlier frames, then takes the first empty one. */
void bomb_target_note(s32 target) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (bomb_target_list_frames[i] < ring_boss_frame_counter) {
            bomb_target_list[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (bomb_target_list[i] == 0) {
            bomb_target_list[i] = target;
            bomb_target_list_frames[i] = ring_boss_frame_counter;
            return;
        }
    }
}
/* localdecomp:end func_L32_0034B5A8 */
