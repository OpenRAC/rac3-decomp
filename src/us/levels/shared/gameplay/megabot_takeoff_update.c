#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L06_00355F90. */
/* localdecomp:start func_L06_00355290 */
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend_with_part(u8 *, u8 *, s32, s32, s32);
extern s32 megabot_turret_center_us(s32, u8 *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 megabot_path_marker_value(u8 *, s32);
s32 megabot_takeoff_update(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 0x68);
    if (moby_state_entered(a0)) {
        *(s32 *)(v + 0x350) = 1;
        *(f32 *)(v + 0x354) = megabot_path_marker_value(v, *(s32 *)(v + 0x344));
        *(f32 *)(v + 0xA4) = 0.15f;
        walker_set_params(a0, 0.00277777785f, 0.166666672f, 0.00698131742f, 0.209439531f);
        moby_anim_blend_with_part(a0, v, 6, 0, 10);
    }
    megabot_turret_center_us((s32)a0, v);
    if (a0[0x60] & 2) {
        moby_set_state(a0, 6, -1);
        moby_anim_blend_with_part(a0, v, 7, 0, 5);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355290 */
