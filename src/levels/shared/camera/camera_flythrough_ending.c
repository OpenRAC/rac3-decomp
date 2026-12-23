#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003D0D08 */
extern u8 *current_camera_aquatos[];
extern u8 *level_cameras_aquatos;
extern f32 screen_fade_level;

/* Returns 1 unless the halfword at +0x86 of the first record of `current_camera_aquatos` is 0x13; in that
   case follows entry index of the table at `level_cameras_aquatos` to a record and returns 1 when its
   +0x14 is 3, or is 1 while `screen_fade_level` is 1.0. */
s32 camera_flythrough_ending(s32 index) {
    u8 *record;

    if (*(s16 *)(current_camera_aquatos[0] + 0x86) != 0x13) {
        return 1;
    }
    record = (u8 *)(*(s32 *)(*(s32 *)(*(u8 **)(level_cameras_aquatos + index * 32 + 0x1C) + 4) + 0x70) + 0x40);
    if (*(s16 *)(record + 0x14) == 1 && 1.0f == screen_fade_level) {
        return 1;
    }
    return *(s16 *)(record + 0x14) == 3;
}
/* localdecomp:end func_L08_003D0D08 */
