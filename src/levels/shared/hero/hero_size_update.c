#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L04_004FD298 */
extern struct Hero hero;
extern f32 vec_distance_xy(void *a0, void *a1);
extern void approach_float(f32 *a0, f32 a1, f32 a2);
extern void game_spring(f32 *a0, f32 *a1, f32 a2, f32 a3, f32 a4, f32 a5);

/*
 * Chooses the hero's body dimensions from his form and state, then moves the live values toward
 * them. With a0 nonzero it snaps them at once.
 */
void hero_size_update(s32 snap) {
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
    {
        struct Hero *hero_data = &hero;
        if (hero_data->state_type == 4) {
            if (hero_data->jump_push_frames < hero_data->state_timer && !hero_data->past_jump_apex) {
                hero_data->capsule_bottom_target = hero_data->jump_capsule_bottom;
            }
        } else if (hero_data->state == 6) {
            hero_data->capsule_bottom_target = 0.5f;
        } else if (hero_data->state == 4) {
            hero_data->capsule_top_target = 0.350000023841858f;
        } else if (hero_data->state_type == 0x11 || hero_data->state_type == 0x12) {
            hero_data->capsule_top_target = 0.0f;
            hero_data->capsule_bottom_target = 0.0f;
        } else if (hero_data->state == 0x81) {
            hero_data->radius_target = 0.8f;
        } else if (hero_data->state == 0x50) {
            hero_data->radius_target = 0.5f;
        }
    }
    if (snap != 0) {
        struct Hero *hero_data = &hero;
        hero_data->capsule_top = hero_data->capsule_top_target;
        hero_data->capsule_bottom = hero_data->capsule_bottom_target;
        hero_data->radius = hero_data->radius_target;
    }
    if (!hero.wall_hit || hero.prev_state_type == 0x12 ||
        hero.prev_state_type2 == 0x12 ||
        (!hero.body_kind && hero.capsule_bottom < 0.53f) ||
        hero.state_type == 0x11 || hero.in_puddle ||
        vec_distance_xy(&hero.wall_contact_point, &hero.pos) > hero.radius * 0.5f) {
        f32 *live = &hero.capsule_top;
        struct Hero *hero_data = &hero;
        approach_float(live, hero_data->capsule_top_target, 0.024f);
        approach_float(live + 1, hero_data->capsule_bottom_target, 0.024f);
        game_spring(live + 5, live + 6, hero_data->radius_target, 0.0288000014f, 0.43200004f, 0.0800000056f);
    }
}
/* localdecomp:end func_L04_004FD298 */
