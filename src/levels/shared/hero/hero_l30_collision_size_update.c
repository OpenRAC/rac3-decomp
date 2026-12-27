#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L30_004BC210 */

extern struct Hero hero;
extern f32 approach_float(f32 *, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the target height, center height and radius of the hero's collision body for his body
   kind and state, then eases the current values towards them; snap jumps straight there first
   (not for body kind 5). */
void hero_l30_collision_size_update(s32 snap) {
    switch (hero.body_kind) {
    case 0:
        hero.capsule_top_target = 0.8f;
        hero.capsule_bottom_target = 0.7f;
        hero.radius_target = 0.45f;
        break;
    case 1:
        hero.capsule_top_target = 0.55f;
        hero.capsule_bottom_target = 0.45f;
        hero.radius_target = 0.25f;
        break;
    case 5:
        hero.capsule_top_target = 1.71999991f;
        hero.capsule_bottom_target = 1.2f;
        hero.radius_target = 0.85f;
        break;
    case 3:
        hero.capsule_top_target = 0.8f;
        hero.capsule_bottom_target = 0.6f;
        hero.radius_target = 0.45f;
        break;
    }

    if (hero.state_type == 4) {
        if (hero.jump_push_frames < hero.state_timer && hero.past_jump_apex == 0) {
            hero.capsule_bottom_target = hero.jump_capsule_bottom;
        }
    } else if (hero.state == 6) {
        hero.capsule_bottom_target = 0.5f;
    } else if (hero.state == 4) {
        hero.capsule_top_target = 0.350000024f;
    } else if (hero.state_type == 0x11 || hero.state_type == 0x12) {
        hero.capsule_top_target = 0.0f;
        hero.capsule_bottom_target = 0.0f;
    } else if (hero.strafe_flag_wade != 0 && hero.ground_frames != 0) {
        hero.capsule_top_target = 0.8f;
        hero.capsule_bottom_target = 0.9f;
    } else if (hero.state == 0x81) {
        hero.radius_target = 0.8f;
    } else if (hero.state == 0x50) {
        hero.radius_target = 0.5f;
    } else if (hero.state == 0xA3) {
        hero.capsule_top_target = 1.4f - hero.radius;
        hero.radius_target = 0.57f;
    } else if (hero.state == 0xA6) {
        hero.capsule_top_target = 1.3f - hero.radius;
        hero.radius_target = 0.9f;
    }

    if (hero.body_kind == 5) {
        approach_float(&hero.capsule_top, hero.capsule_top_target, 0.24000001f);
        approach_float(&hero.capsule_bottom, hero.capsule_bottom_target, 0.24000001f);
        approach_float(&hero.radius, hero.radius_target, 0.140000015f);
        return;
    }
    if (snap) {
        hero.capsule_top = hero.capsule_top_target;
        hero.capsule_bottom = hero.capsule_bottom_target;
        hero.radius = hero.radius_target;
    }
    if (hero.wall_hit == 0 || hero.prev_state_type == 0x12 || hero.prev_state_type2 == 0x12
        || (hero.body_kind == 0 && hero.capsule_bottom < 0.53f) || hero.state_type == 0x11 || hero.in_puddle != 0
        || vec_distance_xy(&hero.wall_contact_point, &hero.pos.x) > hero.radius * 0.5f) {
        approach_float(&hero.capsule_top, hero.capsule_top_target, 0.024f);
        approach_float(&hero.capsule_bottom, hero.capsule_bottom_target, 0.024f);
        game_spring(&hero.radius, &hero.radius_velocity, hero.radius_target, 0.0288000014f, 0.432000041f, 0.0800000057f);
    }
}
/* localdecomp:end func_L30_004BC210 */
