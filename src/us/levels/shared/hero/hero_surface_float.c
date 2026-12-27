#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

extern void game_spring(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern struct Hero hero_us;

/* localdecomp:start func_L01_00501458 */
/* The bob's fabs is the game's fabs_asm (include/vu0.h). */
#include "vu0.h"
extern f32 approach_float_us(f32 *value, f32 target, f32 step);

/*
 * Sets the hero's height on the surface: a tracked surface height (spring 0.027, 0.3) less 0.12,
 * plus a bobbing offset with its own rate.
 */
void hero_surface_float_us(void) {
    if (hero_us.state_timer > 10 || (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob < 0.0f ||
        hero_us.prev_state_type == 17 || hero_us.prev_state_type2 == 17) {
        if (hero_us.state == 53) {
            /* the surface swim springs the bob to 0 */
            game_spring(&hero_us.surface_bob, 0.0f, &hero_us.swim_bob_rate,
                              0.03f, 0.3f, 0.025000002f);
            (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate = 0.0f;
        } else {
            /* a damped spring: stiffness 0.005, damping 0.045 */
            f32 rate = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate;
            f32 bob = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob;
            rate -= bob * 0.005f + rate * 0.045f;
            (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate = rate;
            if (fabs_asm(bob) < 0.00100000005f && rate < 9.99999975e-05f) {
                (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate = 0.0f;
            }
        }
    }
    (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob += (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate;
    if (hero_us.state == 53 && (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob > 0.0f) {
        if ((*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate > 0.0f) {
            (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob_rate = 0.0f;
        }
        approach_float_us(&hero_us.surface_bob, 0.0f, 0.011666667f); /* sinks 0.0117 a tick */
    }
    if (hero_us.state != 0x81 && hero_us.state != 0x50) {
        game_spring(&hero_us.float_height, hero_us.water_height,
                          &hero_us.float_rate, 0.027f, 0.3f, 0.0f);
    }
    /* the feet rest 0.12 u under the surface (0.05 as Clank) */
    if (hero_us.body_kind == 0) {
        hero_us.pos.z = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).float_height + -0.119999997f + (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob;
    } else {
        hero_us.pos.z = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).float_height + -0.0500000007f + (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero_us)).bob;
    }
}
/* localdecomp:end func_L01_00501458 */
