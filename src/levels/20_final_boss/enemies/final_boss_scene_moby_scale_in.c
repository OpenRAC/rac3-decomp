#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_00443310 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_0043FFF0.c */
extern s32 final_boss_scene_frame[];
extern void vec_set_length(u8 *, u8 *, f32);

/* Between scene frames start and end (given in 60 Hz frames), scales two of the moby's matrix
   rows from 0 up to 1 and the third from 2 down to 1. */
void final_boss_scene_moby_scale_in(u8 *moby, s32 start, s32 end) {
    s32 frame = final_boss_scene_frame[0];
    f32 progress;
    u8 *row;
    u8 *last_row;
    s32 i;

    /* (x * 5 + 2) / 6 converts 60 Hz frame counts to 50 Hz. */
    if (frame < (start * 5 + 2) / 6) {
        return;
    }
    if ((end * 5 + 2) / 6 < frame) {
        return;
    }
    progress = (f32)(frame - (start * 5 + 2) / 6) / (f32)(((end - start) * 5 + 2) / 6);
    if (moby != 0) {
        last_row = moby + 0xE0;
        row = moby + 0xC0;
        for (i = 1; i >= 0; i--) {
            vec_set_length(row, row, progress);
            row += 0x10;
        }
        vec_set_length(last_row, last_row, (1.0f - progress) + 1.0f);
    }
}
/* localdecomp:end func_L20_00443310 */
