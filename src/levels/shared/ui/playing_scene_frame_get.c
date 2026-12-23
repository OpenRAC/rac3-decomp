#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D8528 */
extern s32 playing_scene_frame[];

/* Returns the word at `playing_scene_frame`, which other code reads as a frame count. */
s32 playing_scene_frame_get(void) {
    return playing_scene_frame[0];
}
/* localdecomp:end func_L01_004D8528 */

/* localdecomp:start func_L01_004D8538 */
extern s32 D_L01_001DB8CC;
/* Returns the word at D_L01_001DB8CC. */
s32 func_L01_004D8538(void) {
    return D_L01_001DB8CC;
}
/* localdecomp:end func_L01_004D8538 */
