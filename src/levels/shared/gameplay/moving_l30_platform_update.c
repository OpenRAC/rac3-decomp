#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00343398 */
#include "vu0.h"
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter;
extern void vidcomic_platform_init(u8 *);
extern void vidcomic_vanishing_platform_update(u8 *);
extern void vidcomic_rocket_platform_update(u8 *);
extern void vidcomic_shuttle_platform_update(u8 *);
extern void func_L01_003500C0(u8 *);
extern void vidcomic_timed_platform_update(u8 *);
extern void vidcomic_conveyor_platform_update(u8 *);
extern void vidcomic_platform_step_sound(u8 *);
extern void vidcomic_platform_post_update(u8 *);
extern void moby_record_motion(void *, void *, void *, void *);
/* Update function of a moving platform: initializes it in state 0, runs the movement mode
   selected in its pvars, applies the new position and carries whatever rides on it. */
void moving_l30_platform_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 previous_pos;
    vu0_v4 previous_rotation;
    vu0_v4 delta;
    if (moby[0x20] == 0) {
        vidcomic_platform_init(moby);
    }
    previous_pos = *(vu0_v4 *)(pvars + 0x130);
    if (pvars[0x1B1] != 0 && *(s32 *)(pvars + 0x19C) == 0) {
        *(s32 *)(pvars + 0x188) = -frame_counter;
    }
    previous_rotation = *(vu0_v4 *)(moby + 0xF0);
    switch (*(u32 *)(pvars + 0x168)) {
    case 0:
        vidcomic_vanishing_platform_update(moby);
        break;
    case 1:
        vidcomic_rocket_platform_update(moby);
        break;
    case 2:
        vidcomic_shuttle_platform_update(moby);
        break;
    case 3:
        func_L01_003500C0(moby);
        break;
    case 4:
        vidcomic_timed_platform_update(moby);
        break;
    case 5:
        vidcomic_conveyor_platform_update(moby);
        break;
    case 6:
        vidcomic_platform_step_sound(moby);
        break;
    }
    vidcomic_platform_post_update(moby);
    vec_sub_ab(&delta, pvars + 0x130, &previous_pos);
    if (*(s32 *)(pvars + 0x168) != 6 || pvars[0x1B1] == 0) {
        moby_record_motion(pvars + 0x30, &delta, &previous_rotation, moby + 0xF0);
    }
}
/* localdecomp:end func_L30_00343398 */
