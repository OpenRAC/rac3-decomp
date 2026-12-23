#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0043AB98 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

extern s32 hero_moby[];
extern f32 hero_light_tilt_direction[];
extern void get_moby_light_direction(s32, Vec4 *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Sets the direction at `hero_light_tilt_direction` to a mostly downward vector tilted toward the horizontal
   direction of the hero moby's light. Probably the shadow direction. */
void func_L01_0043AB98(void)
{
    Vec4 light_dir;
    f32 angle;

    get_moby_light_direction(hero_moby[0], &light_dir);
    angle = fast_atan2(light_dir.v[0], light_dir.v[1]);
    hero_light_tilt_direction[0] = fast_cos(angle) * 0.14f;
    hero_light_tilt_direction[1] = fast_sin(angle) * 0.14f;
    hero_light_tilt_direction[2] = -0.99f;
}
/* localdecomp:end func_L01_0043AB98 */
