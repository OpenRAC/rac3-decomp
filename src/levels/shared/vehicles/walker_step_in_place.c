#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

typedef struct {
    u8 pad[0xDC];
    f32 unk_DC;
    s16 unk_E0;
    s16 unk_E2;
    s16 unk_E4;
} WalkerStepRecord;

/* localdecomp:start func_L01_0045A9F0 */
extern s32 walker_step(f32 *, f32 *, f32);
/* Runs walker_step with the moby's own position and yaw as the goal, so it stays where it is. */
void walker_step_in_place(struct Moby *moby) {
    ((void (*)(struct Moby *, void *, f32))walker_step)(moby, (u8 *)&moby->position, moby->rotation.z);
}
/* localdecomp:end func_L01_0045A9F0 */

/* localdecomp:start func_L01_0045AA10 */
/* Runs walker_step with the moby's own position as the goal, passing the yaw argument through. */
void walker_step_in_place_yaw(struct Moby *moby) {
    ((void (*)(u8 *, u8 *))walker_step)(moby, &moby->position);
}
/* localdecomp:end func_L01_0045AA10 */

/* localdecomp:start func_L01_0045AA30 */
extern WalkerStepRecord *moby_get_walker(struct Moby *);
extern void walker_save_position(struct Moby *, struct WalkerRecord *);
extern f32 vec_length(u8 *);
extern f32 vec_length_xy(u8 *);
extern void walker_apply_velocity(struct Moby *, struct WalkerRecord *);
extern void walker_check_ground_short(struct Moby *, struct WalkerRecord *);

/* Moves a walker by a given step for this frame, then applies collision and the ground checks.
   Returns its status flags, or 8 without a walker. */
s32 walker_move_by(struct Moby *moby, vu0_q *step) {
    struct WalkerRecord *walker;
    u8 *velocity;

    walker = ((u8 * (*)(u8 *))moby_get_walker)(moby);
    if (walker == 0) {
        return 8;
    }
    velocity = &walker->velocity;
    *(vu0_q *)velocity = *step;
    walker_save_position(moby, walker);
    if (walker->flags & 0x400) {
        walker->speed = vec_length(&walker->velocity);
    } else {
        walker->speed = vec_length_xy(&walker->velocity);
    }
    walker_apply_velocity(moby, walker);
    walker_check_ground_short(moby, walker);
    return walker->status;
}
/* localdecomp:end func_L01_0045AA30 */
