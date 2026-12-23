#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B2C30 */
typedef int u128_003B2C30 __attribute__((mode(TI)));
extern u8 story_flag_20[];
extern void moby_remove(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_reset_heading(u8 *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_between(f32, f32);

/* Update of a moby that turns between two headings: state 1 swings back to its home yaw, state 2
   swings to the yaw at pvars+8 and sets pvars+4 once there. It removes itself if `story_flag_20` is
   set. */
void two_heading_swivel_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (story_flag_20[0] != 0) {
            moby_remove(moby);
            return;
        }
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(u128_003B2C30 *)(vars + 0x20) = *(u128_003B2C30 *)(moby + 0xC0);
        *(f32 *)(vars + 0xC) = *(f32 *)(moby + 0xF8);
        moby_reset_heading(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        angle_approach(moby + 0xF8, *(f32 *)(vars + 0xC), vars, 0.00125663716f, 0.00251327432f, 0.146607667f, 0);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(s32 *)(vars + 4) = 0;
        break;
    case 2:
        angle_approach(moby + 0xF8, *(f32 *)(vars + 8), vars, 0.00125663716f, 0.00251327432f, 0.146607667f, 0);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(s32 *)(vars + 4) = angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(vars + 8)) < 0.05f;
        break;
    }
}
/* localdecomp:end func_L03_003B2C30 */
