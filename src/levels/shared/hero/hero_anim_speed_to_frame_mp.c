#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0062B740 */
typedef struct {
    /* 0x00 */ u8 pad[16];
    /* 0x10 */ u8 b16;
} HeroAnimSpeedSequence;
typedef struct {
    /* 0x00 */ u8 pad[72];
    /* 0x48 */ HeroAnimSpeedSequence *info[1];
} HeroAnimSpeedClass;
typedef struct {
    u8 pad[0x610];
    f32 anim_speed;
    f32 anim_key_rate;
    u8 pad2[4];
    s32 anim_changing;
    u8 pad3[8];
    f32 anim_frame;
    u8 pad4[0x2524 - 0x62C];
    struct Moby *sub;
} HeroAnimSpeedView;
extern f32 approach_float(f32 *, f32, f32);
/* Sets the hero's animation speed so that the sequence reaches a given frame position in the
   given number of ticks, wrapping round the loop if that frame is already past; smoothing -1
   sets the speed at once, otherwise it is approached. */
void hero_anim_speed_to_frame_mp(HeroAnimSpeedView *hero, f32 target_frame, f32 ticks, f32 scale, f32 smoothing) {
    f32 frames_left;
    f32 frames_per_key;
    if (hero->anim_frame < target_frame) {
        frames_left = target_frame - hero->anim_frame;
    } else {
        frames_per_key = 2.0f;
        if (hero->anim_changing == 0) {
            frames_per_key = 0.5f / hero->anim_key_rate;
        }
        frames_left = target_frame + (frames_per_key * (*(HeroAnimSpeedClass **)&hero->sub->pclass)->info[*(u8 *)&hero->sub->cur_seq]->b16 - hero->anim_frame);
    }
    if (ticks > 0.0f) {
        f32 frame_step = hero->anim_key_rate;
        f32 speed;
        if (hero->anim_changing != 0) {
            frame_step = **(f32 **)&hero->sub->cur_keyframe;
        }
        speed = (scale * frames_left) / (ticks * frame_step);
        if (smoothing == -1.0f) {
            hero->anim_speed = speed;
        } else {
            approach_float(&hero->anim_speed, speed, smoothing);
        }
    }
}
/* localdecomp:end func_L39_0062B740 */
