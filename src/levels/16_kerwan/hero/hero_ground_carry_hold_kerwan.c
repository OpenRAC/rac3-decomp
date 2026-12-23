#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/level_16.h"

/* localdecomp:start func_L16_004DCA98 */
extern s32 frame_counter;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 ground_carry_end_frame __attribute__((section(".sdata")));

/* Stores `frame_counter` (probably the game tick counter) plus value in `ground_carry_end_frame`, probably
   setting a time that many ticks ahead. */
void hero_ground_carry_hold_kerwan(s32 ticks) {
    ground_carry_end_frame = frame_counter + ticks;
}
/* localdecomp:end func_L16_004DCA98 */
