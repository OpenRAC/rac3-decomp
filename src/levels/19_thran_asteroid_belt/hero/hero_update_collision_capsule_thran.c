#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/19_thran_asteroid_belt/hero/hero_update_collision_capsule_thran.h"
#include "structs/hero.h"


/* localdecomp:start func_L19_004E24F8 */
extern struct Hero hero;
extern f32 vec_distance_xy(void *, void *);
extern void approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Picks the target size of the hero's collision capsule from his body kind and state, then eases
   the capsule's top, bottom and radius towards it. A nonzero snap sets them at once. */
void hero_update_collision_capsule_thran(s32 snap)
{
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
    case 3:
        hero.capsule_top_target = 0.8f;
        hero.capsule_bottom_target = 0.6f;
        hero.radius_target = 0.45f;
        break;
    }
    if (hero.state_type == 4) {
        if (hero.jump_push_frames < hero.state_timer && !hero.past_jump_apex)
            hero.capsule_bottom_target = hero.jump_capsule_bottom;
    } else if (hero.state == 6) {
        hero.capsule_bottom_target = 0.5f;
    } else if (hero.state == 4) {
        hero.capsule_top_target = 0.3500000238418579f;
    } else if (hero.strafe_flag_wade && hero.ground_frames) {
        hero.capsule_top_target = 0.8f;
        hero.capsule_bottom_target = 0.9f;
    } else if (hero.state == 0x81) {
        hero.radius_target = 0.8f;
    } else if (hero.state == 0x50) {
        hero.radius_target = 0.5f;
    }
    if (snap) {
        hero.capsule_top = hero.capsule_top_target;
        hero.capsule_bottom = hero.capsule_bottom_target;
        hero.radius = hero.radius_target;
    }
    if (!hero.wall_hit || hero.prev_state_type == 0x12 ||
        hero.prev_state_type2 == 0x12 ||
        (hero.body_kind == 0 && hero.capsule_bottom < 0.53f) ||
        hero.state_type == 0x11 || hero.in_puddle ||
        vec_distance_xy(&hero.wall_contact_point, &hero.pos) >
            hero.radius * 0.5f) {
        approach_float(&hero.capsule_top, hero.capsule_top_target, 0.024f);
        approach_float(&hero.capsule_bottom, hero.capsule_bottom_target, 0.024f);
        game_spring(&hero.radius, &hero.radius_velocity,
                          hero.radius_target, 0.028800002f, 0.43200003f, 0.0800000057f);
    }
}
/* localdecomp:end func_L19_004E24F8 */
