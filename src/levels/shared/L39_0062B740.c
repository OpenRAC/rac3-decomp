#include "common.h"

/* localdecomp:start func_L39_0062B740 */
typedef struct { u8 pad[16]; u8 b16; } Info_0062B740;
typedef struct { u8 pad[72]; Info_0062B740 *info[1]; } Tbl_0062B740;
typedef struct { u8 pad0[36]; Tbl_0062B740 *tbl; u8 pad1[27]; u8 b67; u8 pad2[0x5C - 0x44]; f32 *p5C; } Sub_0062B740;
typedef struct {
    u8 pad[0x610];
    f32 f610;
    f32 f614;
    u8 pad2[4];
    s32 w61C;
    u8 pad3[8];
    f32 f628;
    u8 pad4[0x2524 - 0x62C];
    Sub_0062B740 *sub;
} Obj_0062B740;
extern f32 func_003C4138(f32 *, f32, f32);
/* Sets the hero's animation speed so that the sequence reaches a given frame position in the
   given number of ticks, wrapping round the loop if that frame is already past; smoothing -1
   sets the speed at once, otherwise it is approached. */
void func_L39_0062B740(Obj_0062B740 *hero, f32 target_frame, f32 ticks, f32 scale, f32 smoothing) {
    f32 frames_left;
    f32 frames_per_key;
    if (hero->f628 < target_frame) {
        frames_left = target_frame - hero->f628;
    } else {
        frames_per_key = 2.0f;
        if (hero->w61C == 0) {
            frames_per_key = 0.5f / hero->f614;
        }
        frames_left = target_frame + (frames_per_key * hero->sub->tbl->info[hero->sub->b67]->b16 - hero->f628);
    }
    if (ticks > 0.0f) {
        f32 frame_step = hero->f614;
        f32 speed;
        if (hero->w61C != 0) {
            frame_step = *hero->sub->p5C;
        }
        speed = (scale * frames_left) / (ticks * frame_step);
        if (smoothing == -1.0f) {
            hero->f610 = speed;
        } else {
            func_003C4138(&hero->f610, speed, smoothing);
        }
    }
}
/* localdecomp:end func_L39_0062B740 */
