#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"


/* localdecomp:start func_L19_004DDFF0 */
extern struct Hero D_1A4BE0;
extern f32 vec_distance_xy_us(void *, void *);
extern void approach_float_us(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the hero's collision capsule targets (top, bottom, radius) from the vehicle mode and move
 * state, snaps to them when snap is set, and otherwise eases the capsule toward them unless a wall
 * hit holds it. */
void hero_update_collision_capsule_thran_us(s32 snap)
{
    switch (D_1A4BE0.body_kind) {
    case 0:
        D_1A4BE0.capsule_top_target = 0.8f;
        D_1A4BE0.capsule_bottom_target = 0.7f;
        D_1A4BE0.radius_target = 0.45f;
        break;
    case 1:
        D_1A4BE0.capsule_top_target = 0.55f;
        D_1A4BE0.capsule_bottom_target = 0.45f;
        D_1A4BE0.radius_target = 0.25f;
        break;
    case 3:
        D_1A4BE0.capsule_top_target = 0.8f;
        D_1A4BE0.capsule_bottom_target = 0.6f;
        D_1A4BE0.radius_target = 0.45f;
        break;
    }
    if (D_1A4BE0.state_type == 4) {
        if (D_1A4BE0.jump_push_frames < D_1A4BE0.state_timer && !D_1A4BE0.past_jump_apex)
            D_1A4BE0.capsule_bottom_target = D_1A4BE0.jump_capsule_bottom;
    } else if (D_1A4BE0.state == 6) {
        D_1A4BE0.capsule_bottom_target = 0.5f;
    } else if (D_1A4BE0.state == 4) {
        D_1A4BE0.capsule_top_target = 0.3500000238418579f;
    } else if (D_1A4BE0.strafe_flag_wade && D_1A4BE0.ground_frames) {
        D_1A4BE0.capsule_top_target = 0.8f;
        D_1A4BE0.capsule_bottom_target = 0.9f;
    } else if (D_1A4BE0.state == 0x81) {
        D_1A4BE0.radius_target = 0.8f;
    } else if (D_1A4BE0.state == 0x50) {
        D_1A4BE0.radius_target = 0.5f;
    }
    if (snap) {
        D_1A4BE0.capsule_top = D_1A4BE0.capsule_top_target;
        D_1A4BE0.capsule_bottom = D_1A4BE0.capsule_bottom_target;
        D_1A4BE0.radius = D_1A4BE0.radius_target;
    }
    if (!D_1A4BE0.wall_hit || D_1A4BE0.prev_state_type == 0x12 ||
        D_1A4BE0.prev_state_type2 == 0x12 ||
        (D_1A4BE0.body_kind == 0 && D_1A4BE0.capsule_bottom < 0.53f) ||
        D_1A4BE0.state_type == 0x11 || D_1A4BE0.in_puddle ||
        vec_distance_xy_us(&D_1A4BE0.wall_contact_point, &D_1A4BE0.pos) >
            D_1A4BE0.radius * 0.5f) {
        approach_float_us(&D_1A4BE0.capsule_top, D_1A4BE0.capsule_top_target, 0.02f);
        approach_float_us(&D_1A4BE0.capsule_bottom, D_1A4BE0.capsule_bottom_target, 0.02f);
        game_spring(&D_1A4BE0.radius, &D_1A4BE0.radius_velocity,
                          D_1A4BE0.radius_target, 0.02f, 0.3f, 0.0666666701f);
    }
}
/* localdecomp:end func_L19_004DDFF0 */
