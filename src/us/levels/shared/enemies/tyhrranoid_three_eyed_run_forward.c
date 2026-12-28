#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern s32 timer_tick_us(void *);
extern f32 angle_between_us(f32, f32);

/* localdecomp:start func_L04_00363AC0 */
extern void vec_set_length_us(void *, void *, f32);
extern void walker_frame_move_to(void *, void *);

/* Walker check: if `moby_state_entered` is true, sets walker params and blends to animation 3; then
 * aims a point 2 units ahead and, if close to the stored target and facing it (or a timer expires),
 * switches to state 0xD and returns 1, else 0. */
s32 tyhrranoid_three_eyed_run_forward_us(struct Moby *a0) {
    struct TyhrranoidThreeEyed2Vars *pv = a0->pvar;
    vu0_v4 d;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.004444444552063942f, 0.10000000894069672f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, rand_int_us(8, 0xE));
        }
    }
    d = a0->matrix[0];
    vec_set_length_us(&d, &d, 2.0f);
    vec_add_ab(&d, &d, &a0->position);
    walker_frame_move_to(a0, &d);
    if (level_current_us != 0x16 && vec_distance_xy_us(&a0->position, &pv->unk_220) < 15.0f
        && angle_between_us(a0->rotation.z, fast_atan2_us(pv->unk_220.x - a0->position.x, pv->unk_220.y - a0->position.y)) < DEG_TO_RAD(10.0f)) {
        moby_set_state(a0, 0xD, -1);
        return 1;
    }
    if (timer_tick_us(&pv->timer_4E8) != 0) {
        pv->timer_4E8 = 1;
        moby_set_state(a0, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363AC0 */
