#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L30_004B8528 */

extern struct Hero hero_us;
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Picks target values for the hero's body-size/shape parameters (tgt_x, tgt_y, tgt_z) from its body
 * kind and current state, then eases the current values toward them with approach and game_spring. */
void hero_l30_collision_size_update_us(s32 snap) {
    switch (hero_us.body_kind) {
    case 0:
        hero_us.capsule_top_target = 0.8f;
        hero_us.capsule_bottom_target = 0.7f;
        hero_us.radius_target = 0.45f;
        break;
    case 1:
        hero_us.capsule_top_target = 0.55f;
        hero_us.capsule_bottom_target = 0.45f;
        hero_us.radius_target = 0.25f;
        break;
    case 5:
        hero_us.capsule_top_target = 1.71999991f;
        hero_us.capsule_bottom_target = 1.2f;
        hero_us.radius_target = 0.85f;
        break;
    case 3:
        hero_us.capsule_top_target = 0.8f;
        hero_us.capsule_bottom_target = 0.6f;
        hero_us.radius_target = 0.45f;
        break;
    }

    if (hero_us.state_type == 4) {
        if (hero_us.jump_push_frames < hero_us.state_timer && hero_us.past_jump_apex == 0) {
            hero_us.capsule_bottom_target = hero_us.jump_capsule_bottom;
        }
    } else if (hero_us.state == 6) {
        hero_us.capsule_bottom_target = 0.5f;
    } else if (hero_us.state == 4) {
        hero_us.capsule_top_target = 0.350000024f;
    } else if (hero_us.state_type == 0x11 || hero_us.state_type == 0x12) {
        hero_us.capsule_top_target = 0.0f;
        hero_us.capsule_bottom_target = 0.0f;
    } else if (hero_us.strafe_flag_wade != 0 && hero_us.ground_frames != 0) {
        hero_us.capsule_top_target = 0.8f;
        hero_us.capsule_bottom_target = 0.9f;
    } else if (hero_us.state == 0x81) {
        hero_us.radius_target = 0.8f;
    } else if (hero_us.state == 0x50) {
        hero_us.radius_target = 0.5f;
    } else if (hero_us.state == 0xA3) {
        hero_us.capsule_top_target = 1.4f - hero_us.radius;
        hero_us.radius_target = 0.57f;
    } else if (hero_us.state == 0xA6) {
        hero_us.capsule_top_target = 1.3f - hero_us.radius;
        hero_us.radius_target = 0.9f;
    }

    if (hero_us.body_kind == 5) {
        approach_float_us(&hero_us.capsule_top, hero_us.capsule_top_target, 0.2f);
        approach_float_us(&hero_us.capsule_bottom, hero_us.capsule_bottom_target, 0.2f);
        approach_float_us(&hero_us.radius, hero_us.radius_target, 0.116666675f);
        return;
    }
    if (snap) {
        hero_us.capsule_top = hero_us.capsule_top_target;
        hero_us.capsule_bottom = hero_us.capsule_bottom_target;
        hero_us.radius = hero_us.radius_target;
    }
    if (hero_us.wall_hit == 0 || hero_us.prev_state_type == 0x12 || hero_us.prev_state_type2 == 0x12
        || (hero_us.body_kind == 0 && hero_us.capsule_bottom < 0.53f) || hero_us.state_type == 0x11 || hero_us.in_puddle != 0
        || vec_distance_xy_us(&hero_us.wall_contact_point, &hero_us.pos.x) > hero_us.radius * 0.5f) {
        approach_float_us(&hero_us.capsule_top, hero_us.capsule_top_target, 0.02f);
        approach_float_us(&hero_us.capsule_bottom, hero_us.capsule_bottom_target, 0.02f);
        game_spring(&hero_us.radius, &hero_us.radius_velocity, hero_us.radius_target, 0.02f, 0.3f, 0.06666667f);
    }
}
/* localdecomp:end func_L30_004B8528 */
