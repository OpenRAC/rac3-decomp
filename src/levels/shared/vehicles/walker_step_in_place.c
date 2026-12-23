#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerStepMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} WalkerStepRecord;
typedef struct { u8 pad[16]; u8 position[248 - 16]; f32 yaw; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045A9F0 */
extern s32 walker_step(f32 *, f32 *, f32);
/* Runs walker_step with the moby's own position and yaw as the goal, so it stays where it is. */
void walker_step_in_place(S457 *moby) {
    ((void (*)(S457 *, void *, f32))walker_step)(moby, moby->position, moby->yaw);
}
/* localdecomp:end func_L01_0045A9F0 */

/* localdecomp:start func_L01_0045AA10 */
extern s32 walker_step(f32 *, f32 *, f32);
/* Runs walker_step with the moby's own position as the goal, passing the yaw argument through. */
void walker_step_in_place_yaw(u8 *moby) {
    ((void (*)(u8 *, u8 *))walker_step)(moby, moby + 16);
}
/* localdecomp:end func_L01_0045AA10 */

/* localdecomp:start func_L01_0045AA30 */
extern WalkerStepRecord *moby_get_walker(WalkerStepMoby *);
extern void walker_save_position(u8 *, u8 *);
extern f32 vec_length(u8 *);
extern f32 vec_length_xy(u8 *);
extern void walker_apply_velocity(u8 *, u8 *);
extern void walker_check_ground_short(u8 *, u8 *);

/* Moves a walker by a given step for this frame, then applies collision and the ground checks.
   Returns its status flags, or 8 without a walker. */
s32 walker_move_by(u8 *moby, u128_t *step) {
    u8 *walker;
    u8 *velocity;

    walker = ((u8 * (*)(u8 *))moby_get_walker)(moby);
    if (walker == 0) {
        return 8;
    }
    velocity = walker + 160;
    *(u128_t *)velocity = *step;
    walker_save_position(moby, walker);
    if (*(s32 *)(walker + 56) & 0x400) {
        *(f32 *)(walker + 176) = vec_length(walker + 160);
    } else {
        *(f32 *)(walker + 176) = vec_length_xy(walker + 160);
    }
    walker_apply_velocity(moby, walker);
    walker_check_ground_short(moby, walker);
    return *(s32 *)(walker + 148);
}
/* localdecomp:end func_L01_0045AA30 */
