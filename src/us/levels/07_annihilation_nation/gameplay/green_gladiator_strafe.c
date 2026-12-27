#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003A45C0 */
extern void vec_set_length_us(f32 *, u8 *, f32);
extern void walker_step_facing_point(struct Moby *, f32 *);
extern f32 fast_atan2_us(f32, f32);
extern void angle_approach(u8 *, u8 *, s32, f32, f32, f32, f32);
extern f32 vec_distance_xy_us(u8 *, u8 *);
extern void arena_group_spread_angle(s32, f32, struct Moby *, u8 *, u8 *);

/* One frame of sidestepping (side 0 or 1) while turning to face the target; every eighth frame
   records how much room there is on that side. */
void green_gladiator_strafe_us(struct Moby *obj, u8 side) {
    struct GreenGladiatorVars *state = obj->pvar;
    u8 *rotation;
    u8 *position;
    f32 step[4] __attribute__((aligned(16)));
    f32 direction;
    f32 angle;

    direction = -1.0f;
    if (side == 0) {
        direction = 1.0f;
    }
    position = &obj->position;
    rotation = &obj->rotation.z;
    vec_set_length_us(step, &obj->matrix[1], direction * 50.0f * 0.033333335f);
    vec_add_ba(step, position, step);
    walker_step_facing_point(obj, step);
    angle = fast_atan2_us(state->target.x - obj->position.x,
                          state->target.y - obj->position.y);
    angle_approach(rotation, state->rate, 0, angle, state->accel,
                       state->top, state->mode);
    if ((obj->state_time & 7) == 0) {
        if (side == 0) {
            arena_group_spread_angle(state->controller, vec_distance_xy_us(position, &state->target), obj, &state->out_left, 0);
        } else {
            arena_group_spread_angle(state->controller, vec_distance_xy_us(position, &state->target), obj, 0, &state->out_left);
        }
    }
    obj->state_time += 1;
}
/* localdecomp:end func_L07_003A45C0 */
