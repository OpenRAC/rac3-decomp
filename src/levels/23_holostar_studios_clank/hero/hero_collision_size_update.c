#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/hero/hero_collision_size_update.h"
#include "structs/hero.h"


/* localdecomp:start func_L23_004D0308 */
extern struct Hero hero;
extern f32 vec_distance_xy(void *, void *);
extern void approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the target sizes of the hero's collision shape for the body and state, then eases the
   current values toward them. A nonzero `snap` snaps to the targets at once. */
void hero_collision_size_update(s32 snap)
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
    case 2:
        hero.capsule_top_target = 3.75f;
        hero.capsule_bottom_target = 2.775f;
        hero.radius_target = 2.25f;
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
    } else if ((u32)(hero.state_type - 17) < 2) {
        hero.capsule_top_target = 0.0f;
        hero.capsule_bottom_target = 0.0f;
    } else if (hero.strafe_flag_wade && hero.ground_frames) {
        hero.capsule_top_target = 0.8f;
        hero.capsule_bottom_target = 0.9f;
    } else if (hero.state == 129) {
        hero.radius_target = 0.8f;
    } else if (hero.state == 80) {
        hero.radius_target = 0.5f;
    }
    if (snap) {
        hero.capsule_top = hero.capsule_top_target;
        hero.capsule_bottom = hero.capsule_bottom_target;
        hero.radius = hero.radius_target;
    }
    if (!hero.wall_hit || hero.prev_state_type == 18 ||
        hero.prev_state_type2 == 18 ||
        (hero.body_kind == 0 && hero.capsule_bottom < 0.53f) ||
        hero.state_type == 17 || hero.in_puddle ||
        vec_distance_xy(&hero.wall_contact_point, &hero.pos) >
            hero.radius * 0.5f) {
        approach_float(&hero.capsule_top, hero.capsule_top_target, 0.024f);
        approach_float(&hero.capsule_bottom, hero.capsule_bottom_target, 0.024f);
        game_spring(&hero.radius, &hero.radius_velocity,
                          hero.radius_target, 0.028800002f, 0.43200004f,
                          0.080000006f);
    }
}
/* localdecomp:end func_L23_004D0308 */
