#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00565D30 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00565D30;
extern f32 bolt_fx_near_distance_mp;
extern f32 bolt_fx_far_distance_mp;
__asm__(".extern D_L39_0024B550, 4");
__asm__(".extern D_L39_0024B554, 4");
extern s32 sphere_in_view_mp(V4_00565D30 *, V4_00565D30 *, f32);
extern void explosion_spawn(V4_00565D30 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns the bolt impact explosion at a if it is in view, with less detail the farther away it
   is. */
void bolt_impact_effect_mp(V4_00565D30 *pos, f32 size, s32 b, s32 color) {
    V4_00565D30 v90;
    V4_00565D30 vA0;

    v90 = *pos;
    v90.w = 0.5f;
    if (sphere_in_view_mp(&v90, &vA0, 96.0f) > 0) {
        if (vA0.x < bolt_fx_near_distance_mp * bolt_fx_near_distance_mp) {
            explosion_spawn(pos, 0, 5, 0, 5, 5, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, color, color, color, color, color, color, color, color, color, 0);
        } else if (vA0.x < bolt_fx_far_distance_mp * bolt_fx_far_distance_mp) {
            explosion_spawn(pos, 0, 2, 0, 0, 3, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, color, color, color, color, color, color, color, color, color, 0);
        } else {
            explosion_spawn(pos, 0, 0, 0, 0, 2, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, color, color, color, color, color, color, color, color, color, 0);
        }
    }
}
/* localdecomp:end func_L39_00565D30 */
