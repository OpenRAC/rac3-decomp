#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_gravity_move_to.h"

/* localdecomp:start func_L01_0045CED0 */
#include "vu0.h"
extern s32 walker_gravity_step(u8 *, void *, void *);

/* Calls the gravity walker step with goal and the direction from the moby to it. */
s32 walker_gravity_move_to(u8 *moby, u8 *goal) {
    vu0_v4 direction;

    vec_sub_ab(&direction, goal, moby + 0x10);
    return walker_gravity_step(moby, goal, &direction);
}
/* localdecomp:end func_L01_0045CED0 */

/* localdecomp:start func_L01_0045CF00 */
#include "vu0.h"
extern s32 frame_counter;
extern u8 *moby_get_walker(u8 *);
extern void walker_timer_start(void);
extern void matrix_transpose_rotation(void *, void *);
extern void func_L01_004511C0_0045CF00(u8 *, f32 *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void func_L01_0045B908_0045CF00(u8 *, u8 *);
extern void walker_save_position(u8 *, u8 *);
extern void walker_gravity_probe_ground(u8 *, u8 *);
extern void walker_gravity_steer(u8 *self, u8 *p, void *tgt, s32 a3, s32 t0, s32 t1, s32 t2);
extern void walker_gravity_apply_velocity(u8 *, u8 *, void *, void *);
extern void walker_gravity_check_ground(u8 *a, u8 *b, u8 *c, s32 d);

/* One frame of a walker under local gravity: rotates its velocity into the moby's new frame,
   then steers, moves, collides and checks the ground. Runs once per game frame; returns the
   status flags, or 8 without a walker. */
s32 walker_gravity_step(u8 *moby, void *goal, void *direction) {
    f32 matrix[16] __attribute__((aligned(16)));
    f32 up[4] __attribute__((aligned(16)));
    f32 frame_change[12] __attribute__((aligned(16)));
    f32 v80[4] __attribute__((aligned(16)));
    f32 v90[4] __attribute__((aligned(16)));
    u8 *walker;
    f32 *matrix_ptr;
    s32 last_frame;

    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter == *(s32 *)(walker + 0xBC)) {
        return *(s32 *)(walker + 0x94);
    }
    walker_timer_start();
    matrix_transpose_rotation(matrix, moby + 0xC0);
    matrix_ptr = matrix;
    func_L01_004511C0_0045CF00(moby + 0x10, up, 0);
    matrix_align_to_down(moby + 0xC0, up, frame_change);
    vec_rotate_by_matrix(walker + 0xA0, walker + 0xA0, frame_change);
    *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
    *(s32 *)(walker + 0x94) = 0;
    func_L01_0045B908_0045CF00(moby, walker);
    walker_save_position(moby, walker);
    last_frame = *(s32 *)(walker + 0xBC);
    if (frame_counter - last_frame >= 2 || last_frame == 0) {
        walker_gravity_probe_ground(moby, walker);
        *(s32 *)(walker + 0x80) = 0;
        *(s32 *)(walker + 0x9C) &= ~2;
        walker[0xEA] = 0xFF;
        qzero(walker + 0xA0);
        *(s32 *)(walker + 0xB4) = 0;
    }
    *(s32 *)(walker + 0xBC) = frame_counter;
    walker_gravity_steer(moby, walker, goal, (s32)direction, (s32)v80, (s32)v90, (s32)matrix_ptr);
    walker_gravity_apply_velocity(moby, walker, v90, matrix_ptr);
    walker_gravity_check_ground(moby, walker, goal, (s32)matrix_ptr);
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L01_0045CF00 */

LINKER_REMNANT("asm/levels", func_L01_0045D0A8);
