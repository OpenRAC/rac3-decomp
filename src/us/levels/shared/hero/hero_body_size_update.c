#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"


extern struct Hero hero_us;
extern f32 vec_distance_xy_us(vu0_v4 *a, vu0_v4 *b);
extern f32 approach_float_us(f32 *, f32, f32);
/* localdecomp:start func_L01_004EA298 */
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the hero collision capsule's target top, bottom and radius from the vehicle mode and move
 * state, then eases the current values toward them (or snaps to them when a0 is nonzero). */
void hero_body_size_update_us(s32 a0) {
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
    case 3:
        hero_us.capsule_top_target = 0.8f;
        hero_us.capsule_bottom_target = 0.6f;
        hero_us.radius_target = 0.45f;
        break;
    }
    if (hero_us.state_type == 4) {
        if (hero_us.jump_push_frames < hero_us.state_timer &&
            !hero_us.past_jump_apex)
            hero_us.capsule_bottom_target = hero_us.jump_capsule_bottom;
    } else if (hero_us.state == 6) {
        hero_us.capsule_bottom_target = 0.5f;
    } else if (hero_us.state == 4) {
        hero_us.capsule_top_target = 0.3500000238418579f;
    } else if ((u32)(hero_us.state_type - 17) < 2) {
        hero_us.capsule_top_target = 0.0f;
        hero_us.capsule_bottom_target = 0.0f;
    } else if (hero_us.strafe_flag_wade && hero_us.ground_frames) {
        hero_us.capsule_top_target = 0.8f;
        hero_us.capsule_bottom_target = 0.9f;
    } else if (hero_us.state == 129) {
        hero_us.radius_target = 0.8f;
    } else if (hero_us.state == 80) {
        hero_us.radius_target = 0.5f;
    }
    if (a0 != 0) {
        hero_us.capsule_top = hero_us.capsule_top_target;
        hero_us.capsule_bottom = hero_us.capsule_bottom_target;
        hero_us.radius = hero_us.radius_target;
    }
    if (!hero_us.wall_hit ||
        hero_us.prev_state_type == 18 ||
        hero_us.prev_state_type2 == 18 ||
        (hero_us.body_kind == 0 && hero_us.capsule_bottom < 0.53f) ||
        hero_us.state_type == 17 ||
        hero_us.in_puddle ||
        vec_distance_xy_us(&hero_us.wall_contact_point, &hero_us.pos) >
            hero_us.radius * 0.5f) {
        approach_float_us(&hero_us.capsule_top, hero_us.capsule_top_target, 0.02f);
        approach_float_us(&hero_us.capsule_bottom, hero_us.capsule_bottom_target, 0.02f);
        game_spring(&hero_us.radius, &hero_us.radius_velocity,
                          hero_us.radius_target, 0.02f, 0.3f, 0.0666666701f);
    }
}
/* localdecomp:end func_L01_004EA298 */
