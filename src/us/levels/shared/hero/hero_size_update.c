#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L04_004F9180 */
extern struct Hero hero_us;
extern f32 vec_distance_xy_us(void *a0, void *a1);
extern void approach_float_us(f32 *a0, f32 a1, f32 a2);
extern void game_spring(f32 *a0, f32 *a1, f32 a2, f32 a3, f32 a4, f32 a5);

/* Sets the hero's three spring targets at offsets 0x278-0x284 from the hero's state (0x25E4,
 * 0x25C4, 0x25CC), copies them to the current values when a0 is non-zero, then goes on to move them
 * (probably camera or follow springs). */
void hero_size_update_us(s32 a0) {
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
    {
        struct Hero *g = &hero_us;
        if (g->state_type == 4) {
            if (g->jump_push_frames < g->state_timer && !g->past_jump_apex) {
                g->capsule_bottom_target = g->jump_capsule_bottom;
            }
        } else if (g->state == 6) {
            g->capsule_bottom_target = 0.5f;
        } else if (g->state == 4) {
            g->capsule_top_target = 0.350000023841858f;
        } else if (g->state_type == 0x11 || g->state_type == 0x12) {
            g->capsule_top_target = 0.0f;
            g->capsule_bottom_target = 0.0f;
        } else if (g->state == 0x81) {
            g->radius_target = 0.8f;
        } else if (g->state == 0x50) {
            g->radius_target = 0.5f;
        }
    }
    if (a0 != 0) {
        struct Hero *g = &hero_us;
        g->capsule_top = g->capsule_top_target;
        g->capsule_bottom = g->capsule_bottom_target;
        g->radius = g->radius_target;
    }
    if (!hero_us.wall_hit || hero_us.prev_state_type == 0x12 ||
        hero_us.prev_state_type2 == 0x12 ||
        (!hero_us.body_kind && hero_us.capsule_bottom < 0.53f) ||
        hero_us.state_type == 0x11 || hero_us.in_puddle ||
        vec_distance_xy_us(&hero_us.wall_contact_point, &hero_us.pos) > hero_us.radius * 0.5f) {
        f32 *p = &hero_us.capsule_top;
        struct Hero *g = &hero_us;
        approach_float_us(p, g->capsule_top_target, 0.02f);
        approach_float_us(p + 1, g->capsule_bottom_target, 0.02f);
        game_spring(p + 5, p + 6, g->radius_target, 0.02f, 0.3f, 0.0666666701f);
    }
}
/* localdecomp:end func_L04_004F9180 */
