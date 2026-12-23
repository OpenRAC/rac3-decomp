#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L06_003564A0. */
/* localdecomp:start func_L06_003557A0 */
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend_with_part(u8 *, u8 *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_in_place(u8 *);
s32 megabot_land_update(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 0x68);

    if (moby_state_entered(a0)) {
        *(s32 *)(v + 0x350) = 0;
        *(f32 *)(v + 0xA4) = 0.5f;
        walker_set_params(a0, 0.00388888898f, 0.0833333358f, 0.00698131742f, 0.209439531f);
    }
    if (a0[0x43] == 8 && (a0[0x60] & 2)) {
        moby_set_state(a0, 3, -1);
        moby_anim_blend_with_part(a0, v, 2, 0, 10);
        return 1;
    }
    if (*(f32 *)(v + 0x100) < *(f32 *)(a0 + 0x18)) {
        walker_step_in_place(a0);
        return 0;
    }
    if (a0[0x43] != 8) {
        moby_anim_blend_with_part(a0, v, 8, 0, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_003557A0 */
