#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L33_00352298 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern s32 D_L33_001DDB88_00352298;
__asm__(".extern D_L33_001DDB88_00352298, 4");
extern s32 vidcomic_blob_hit_anim_blend_frames_us;
__asm__(".extern D_L33_001DDB84, 4");
extern s32 D_L33_001DDAB0_00352298;
__asm__(".extern D_L33_001DDAB0_00352298, 4");
extern f32 vidcomic_blob_emerge_anim_speed_us;
__asm__(".extern D_L33_001DD928, 4");
extern f32 vidcomic_blob_leap_anim_frame_us;
__asm__(".extern D_L33_001DDAC4, 4");
extern f32 D_L33_001DDAAC_00352298;
__asm__(".extern D_L33_001DDAAC_00352298, 4");
extern f32 D_L33_001DD8B8_00352298[2];
__asm__(".extern D_L33_001DD8B8_00352298, 8");
extern f32 D_L33_001DD8A8_00352298[2];
__asm__(".extern D_L33_001DD8A8_00352298, 8");
extern f32 D_L33_001DD998_00352298[2];
__asm__(".extern D_L33_001DD998_00352298, 8");
extern f32 vidcomic_blob_fall_anim_speed_us[2];
__asm__(".extern D_L33_001DD9C8, 8");
extern f32 D_L33_001DDA70_00352298[2];
__asm__(".extern D_L33_001DDA70_00352298, 8");
extern f32 D_L33_001DD9F0_00352298[2];
__asm__(".extern D_L33_001DD9F0_00352298, 8");
extern f32 D_L33_001DDA80_00352298[2];
__asm__(".extern D_L33_001DDA80_00352298, 8");
extern f32 D_L33_001DDAA0_00352298[2];
__asm__(".extern D_L33_001DDAA0_00352298, 8");

/* Sets a splitting blob's state and starts the animation, at the speed for its size, that goes
   with it. */
void vidcomic_blob_set_state_us(struct Moby *a0, s32 a1) {
    s32 i = 0x1761 - a0->oclass;

    moby_set_state(a0, a1, -1);
    switch (a0->state) {
    case 1:
        moby_anim_blend_us(a0, 4, (s32)D_L33_001DD8B8_00352298[i], D_L33_001DDB88_00352298);
        a0->anim_speed = D_L33_001DD8A8_00352298[i];
        break;
    case 2:
        if (a0->cur_seq != 0xB) {
            moby_anim_blend_us(a0, 0xB, (s32)D_L33_001DD998_00352298[i], vidcomic_blob_hit_anim_blend_frames_us);
        }
        a0->anim_time += a0->anim_step;
        a0->anim_speed = 1.0f;
        break;
    case 3:
        if (a0->cur_seq != 7) {
            moby_anim_blend_us(a0, 7, 0, D_L33_001DDB88_00352298);
        }
        a0->anim_speed = vidcomic_blob_fall_anim_speed_us[i];
        break;
    case 4:
        moby_anim_blend_us(a0, 0xA, (s32)D_L33_001DDA70_00352298[i], vidcomic_blob_hit_anim_blend_frames_us);
        a0->anim_speed = D_L33_001DD9F0_00352298[i];
        a0->anim_time += a0->anim_step;
        break;
    case 5:
        if (rand_int_us(0, 1) == 0) {
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, D_L33_001DDB88_00352298);
            }
        } else {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, D_L33_001DDB88_00352298);
            }
        }
        a0->anim_speed = 1.0f;
        break;
    case 7:
        if (a0->cur_seq != 5) {
            moby_anim_blend_us(a0, 5, 0, D_L33_001DDB88_00352298);
        }
        a0->anim_speed = vidcomic_blob_emerge_anim_speed_us;
        break;
    case 8:
        if (a0->cur_seq != 6) {
            moby_anim_blend_us(a0, 6, (s32)vidcomic_blob_leap_anim_frame_us, D_L33_001DDB88_00352298);
        }
        a0->anim_speed = 1.0f;
        break;
    case 9:
        if (a0->cur_seq != 6) {
            moby_anim_blend_us(a0, 6, 0, D_L33_001DDB88_00352298);
        }
        break;
    case 10:
        if (a0->cur_seq != 0xC) {
            moby_anim_blend_us(a0, 0xC, (s32)D_L33_001DDAAC_00352298, D_L33_001DDAB0_00352298);
        }
        a0->anim_speed = D_L33_001DDA80_00352298[i];
        break;
    case 11:
        if (a0->cur_seq != 8) {
            moby_anim_blend_us(a0, 8, (s32)D_L33_001DDAA0_00352298[i], D_L33_001DDAB0_00352298);
        }
        a0->anim_speed = D_L33_001DDA80_00352298[i];
        break;
    case 13:
        if (a0->cur_seq != 9) {
            moby_anim_blend_us(a0, 9, 0, D_L33_001DDB88_00352298);
        }
        a0->anim_speed = 1.0f;
        break;
    case 6:
    case 12:
    case 14:
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, D_L33_001DDB88_00352298);
        }
        break;
    case 15:
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, D_L33_001DDB88_00352298);
        }
        a0->anim_speed = 1.0f;
        break;
    case 0:
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L33_00352298 */
