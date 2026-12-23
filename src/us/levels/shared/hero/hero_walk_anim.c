#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_005063E8 (src/levels/shared/L01_005063E8.c). */
#include "common.h"

/* localdecomp:start func_L01_005024B8 */
typedef struct { f32 start, end, reserved0, reserved1; } WalkSpeedBand;
__asm__(".extern D_L01_001DBD90, 4");
__asm__(".extern D_L01_001DBE40, 4");
__asm__(".extern D_L01_001DBE60, 4");
extern f32 hero_disguise_anim_rate_scale_us;
extern WalkSpeedBand hero_walk_speed_bands_us[] __attribute__((section(".sdata")));
extern s32 hero_walk_keyframe_offsets_us[][2] __attribute__((section(".sdata")));
extern u8 hero_us[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);

typedef struct {
    u8 pad0[0x170];
    f32 f170;                      /* 0x170 */
    u8 pad174[0x1B4 - 0x174];
    f32 speed;                     /* 0x1B4 */
    u8 pad1B8[0x1C0 - 0x1B8];
    s32 count_1C0;                 /* 0x1C0 */
    u8 pad1C4[0x3EE - 0x1C4];
    u8 b3EE;                       /* 0x3EE */
    u8 pad3EF[0xC00 - 0x3EF];
    f32 anim_scale;                /* 0xC00 */
    u8 padC04[0x1434 - 0xC04];
    s16 h1434;                     /* 0x1434 */
    u8 b1436;                      /* 0x1436 */
    u8 pad1437[0x16B0 - 0x1437];
    s32 camera_mode;               /* 0x16B0 */
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *moby;                      /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    s32 frame;                     /* 0x25C8 */
    u8 pad25CC[0x25E4 - 0x25CC];
    u8 mode;                       /* 0x25E4 */
} HeroWalkAnim;

/* the moby class: its sequence table, each sequence's byte 0x10 its keyframe count */
typedef struct { u8 pad[0x48]; u8 *entry[1]; } MobyClassSequences;

void hero_walk_anim_us(void) {
    s32 old;
    if (((HeroWalkAnim *)hero_us)->mode == 3) {
        ((HeroWalkAnim *)hero_us)->anim_scale = ((HeroWalkAnim *)hero_us)->f170 * hero_disguise_anim_rate_scale_us;
        if (((HeroWalkAnim *)hero_us)->anim_scale < 0.7f) ((HeroWalkAnim *)hero_us)->anim_scale = 0.7f;
        return;
    }
    if (((HeroWalkAnim *)hero_us)->mode == 1) {
        ((HeroWalkAnim *)hero_us)->anim_scale = ((HeroWalkAnim *)hero_us)->f170 * 90.0f;
        if (((HeroWalkAnim *)hero_us)->anim_scale < 0.5f) ((HeroWalkAnim *)hero_us)->anim_scale = 0.5f;
        return;
    }
    if (((HeroWalkAnim *)hero_us)->h1434 != 0 || (((HeroWalkAnim *)hero_us)->camera_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
        if (((HeroWalkAnim *)hero_us)->b1436 != 0) {
            if (((HeroWalkAnim *)hero_us)->moby[0x43] != 20)
                hero_anim_set(20, 0, 11.0f);
            ((HeroWalkAnim *)hero_us)->anim_scale = ((HeroWalkAnim *)hero_us)->speed * 25.0f;
            if (((HeroWalkAnim *)hero_us)->anim_scale < 0.7f) ((HeroWalkAnim *)hero_us)->anim_scale = 0.7f;
            if (2.2f < ((HeroWalkAnim *)hero_us)->anim_scale) ((HeroWalkAnim *)hero_us)->anim_scale = 2.2f;
            return;
        }
    }
    if (((HeroWalkAnim *)hero_us)->moby[0x43] == 20) {
        hero_anim_set(((HeroWalkAnim *)hero_us)->frame + 3, 0, 7.0f);
    } else if (((HeroWalkAnim *)hero_us)->count_1C0 > 4 && ((HeroWalkAnim *)hero_us)->b3EE == 0) {
        f32 time = ((HeroWalkAnim *)hero_us)->speed;
        f32 start;
        s32 before_range;
        start = hero_walk_speed_bands_us[((HeroWalkAnim *)hero_us)->frame].start * 0.0166666675f;
        before_range = time < start;
        if (before_range || hero_walk_speed_bands_us[((HeroWalkAnim *)hero_us)->frame].end * 0.0166666675f < time) {
            old = ((HeroWalkAnim *)hero_us)->frame;
            if (before_range) {
                if (time < start) {
                    do {
                        --((HeroWalkAnim *)hero_us)->frame;
                    } while (time < hero_walk_speed_bands_us[((HeroWalkAnim *)hero_us)->frame].start * 0.0166666675f);
                }
            } else {
                while (hero_walk_speed_bands_us[((HeroWalkAnim *)hero_us)->frame].end * 0.0166666675f < time) ((HeroWalkAnim *)hero_us)->frame++;
            }
            if (((HeroWalkAnim *)hero_us)->frame < 0) ((HeroWalkAnim *)hero_us)->frame = 0;
            if (((HeroWalkAnim *)hero_us)->frame > 1) ((HeroWalkAnim *)hero_us)->frame = 1;
            if (old != ((HeroWalkAnim *)hero_us)->frame) {
                u8 *object = ((HeroWalkAnim *)hero_us)->moby;
                MobyClassSequences *frames = *(MobyClassSequences **)(object + 0x24);
                s32 before = frames->entry[old + 3][0x10];
                s32 after = frames->entry[((HeroWalkAnim *)hero_us)->frame + 3][0x10];
                s32 offset = hero_walk_keyframe_offsets_us[old][((HeroWalkAnim *)hero_us)->frame];
                hero_anim_set(((HeroWalkAnim *)hero_us)->frame + 3, (object[0x41] * after / before + offset) % after, 8.0f);
            }
        }
    }
    switch (((HeroWalkAnim *)hero_us)->frame) {
    case 0:
        ((HeroWalkAnim *)hero_us)->anim_scale = ((HeroWalkAnim *)hero_us)->speed * 157.0f;
        if (((HeroWalkAnim *)hero_us)->anim_scale < 0.6f) ((HeroWalkAnim *)hero_us)->anim_scale = 0.6f;
        if (4.0f < ((HeroWalkAnim *)hero_us)->anim_scale) ((HeroWalkAnim *)hero_us)->anim_scale = 4.0f;
        break;
    case 1:
        ((HeroWalkAnim *)hero_us)->anim_scale = ((HeroWalkAnim *)hero_us)->speed * 13.0f;
        if (((HeroWalkAnim *)hero_us)->anim_scale < 0.6f) ((HeroWalkAnim *)hero_us)->anim_scale = 0.6f;
        if (2.2f < ((HeroWalkAnim *)hero_us)->anim_scale) ((HeroWalkAnim *)hero_us)->anim_scale = 2.2f;
        break;
    }
}
/* localdecomp:end func_L01_005024B8 */
