#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_gravity_move_to.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_0045CED0 */
#include "vu0.h"
extern s32 walker_gravity_step(struct Moby *, void *, void *);

/* Calls the gravity walker step with goal and the direction from the moby to it. */
s32 walker_gravity_move_to(struct Moby *moby, u8 *goal) {
    vu0_v4 direction;

    vec_sub_ab(&direction, goal, &moby->position);
    return walker_gravity_step(moby, goal, &direction);
}
/* localdecomp:end func_L01_0045CED0 */

/* localdecomp:start func_L01_0045CF00 */
#include "vu0.h"
extern s32 frame_counter;
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern void walker_timer_start(void);
extern void matrix_transpose_rotation(void *, void *);
extern void gravity_direction(u8 *, f32 *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void check_moby_ground_mover(struct Moby *, struct WalkerRecord *);
extern void walker_save_position(struct Moby *, struct WalkerRecord *);
extern void walker_gravity_probe_ground(struct Moby *, struct WalkerRecord *);
extern void walker_gravity_steer(struct Moby *self, struct WalkerRecord *p, void *tgt, s32 a3, s32 t0, s32 t1, s32 t2);
extern void walker_gravity_apply_velocity(struct Moby *, struct WalkerRecord *, void *, void *);
extern void walker_gravity_check_ground(struct Moby *a, struct WalkerRecord *b, u8 *c, s32 d);

/* One frame of a walker under local gravity: rotates its velocity into the moby's new frame,
   then steers, moves, collides and checks the ground. Runs once per game frame; returns the
   status flags, or 8 without a walker. */
s32 walker_gravity_step(struct Moby *moby, void *goal, void *direction) {
    f32 matrix[16] __attribute__((aligned(16)));
    f32 up[4] __attribute__((aligned(16)));
    f32 frame_change[12] __attribute__((aligned(16)));
    f32 v80[4] __attribute__((aligned(16)));
    f32 v90[4] __attribute__((aligned(16)));
    struct WalkerRecord *walker;
    f32 *matrix_ptr;
    s32 last_frame;

    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter == walker->last_frame) {
        return walker->status;
    }
    walker_timer_start();
    matrix_transpose_rotation(matrix, moby->matrix);
    matrix_ptr = matrix;
    gravity_direction(&moby->position, up, 0);
    matrix_align_to_down(moby->matrix, up, frame_change);
    vec_rotate_by_matrix(&walker->velocity, &walker->velocity, frame_change);
    walker->last_status = walker->status;
    walker->status = 0;
    check_moby_ground_mover(moby, walker);
    walker_save_position(moby, walker);
    last_frame = walker->last_frame;
    if (frame_counter - last_frame >= 2 || last_frame == 0) {
        walker_gravity_probe_ground(moby, walker);
        walker->blocked_frames = 0;
        walker->state &= ~2;
        walker->unk_EA = 0xFF;
        qzero(&walker->velocity);
        *(s32 *)&walker->turn_speed = 0;
    }
    walker->last_frame = frame_counter;
    walker_gravity_steer(moby, walker, goal, (s32)direction, (s32)v80, (s32)v90, (s32)matrix_ptr);
    walker_gravity_apply_velocity(moby, walker, v90, matrix_ptr);
    walker_gravity_check_ground(moby, walker, goal, (s32)matrix_ptr);
    return walker->status;
}
/* localdecomp:end func_L01_0045CF00 */

LINKER_REMNANT("asm/levels", func_L01_0045D0A8);
