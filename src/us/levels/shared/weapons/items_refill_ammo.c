#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00457240 */
extern s32 game_mode_cooldown_frames_us;

/* Stores value into a global (`game_mode_cooldown_frames_us`). */
void game_mode_cooldown_start_us(s32 value) {
    game_mode_cooldown_frames_us = value;
}
/* localdecomp:end func_L01_00457240 */
