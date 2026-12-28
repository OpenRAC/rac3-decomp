#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void tyhrranoid_three_eyed_guard_move(struct Moby *, struct TyhrranoidThreeEyedVars *, f32);
extern f32 tyhrranoid_three_eyed_lean_out_speed_us;
extern f32 tyhrranoid_three_eyed_lean_out_accel_us;

/* localdecomp:start func_L04_00364C50 */
__asm__(".extern D_L04_001DD710, 4");
__asm__(".extern D_L04_001DD714, 4");

/* Steps a walker moby: when its anim ends sets walker params and plays animation 7 or 0xB with
 * random blend, calls `tyhrranoid_three_eyed_guard_move` when frame distance is between 3 and 12, and enters state
 * 0x17 returning 2 on flag 2. */
s32 tyhrranoid_three_eyed_step_out_positive_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    f32 d;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, tyhrranoid_three_eyed_lean_out_accel_us * 0.00027777778450399637f, tyhrranoid_three_eyed_lean_out_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (a0->cur_seq != 7) {
            moby_anim_blend_us(a0, 7, 0, rand_int_us(6, 0xC));
        }
        if ((a0->mode_flags & 0x8000) && a0->cur_seq != 0xB) {
            moby_anim_blend_us(a0, 0xB, 0, rand_int_us(6, 0xC));
        }
    }
    d = moby_anim_frame_number(a0);
    if (3.0f < d && d < 12.0f) {
        tyhrranoid_three_eyed_guard_move(a0, pv, 1.0f);
    }
    if (a0->anim_flags & 2) {
        moby_set_state(a0, 0x17, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364C50 */
