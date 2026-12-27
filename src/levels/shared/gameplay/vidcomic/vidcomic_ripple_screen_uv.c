#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00346080 */
#include "vu0.h"
__asm__(".extern D_L30_001DCF2C, 4");
__asm__(".extern D_L30_001DCF30, 4");
__asm__(".extern D_L30_001DCF34, 4");
extern f32 vidcomic_ripple_amplitude;
extern f32 vidcomic_ripple_speed;
extern f32 vidcomic_ripple_frequency;
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
/* Projects a world point to screen texture coordinates, adds a ripple that depends on the
   point's grid position and on time and dies out as progress reaches 1, and clamps both
   coordinates to 0..1. */
void vidcomic_ripple_screen_uv(struct Moby *moby, void *point, f32 *out_u, f32 *out_v, f32 grid_u, f32 grid_v, f32 amplitude, f32 progress) {
    f32 t;
    f32 ripple;
    f32 fade;
    f32 u;
    world_to_screen_uv(point, out_u, out_v);
    t = vidcomic_ripple_frequency * grid_v;
    fade = 1.0f - progress;
    t = t - cvtsw_asm(cvtws_asm(t));
    ripple = t + vidcomic_ripple_speed * progress;
    ripple = fast_sin(angle_wrap_front(ripple * 6.2831855f));
    ripple *= fade * vidcomic_ripple_amplitude * amplitude;
    *out_u += ripple;
    u = vidcomic_ripple_frequency * grid_u;
    u = u - cvtsw_asm(cvtws_asm(u));
    ripple = u + vidcomic_ripple_speed * progress;
    ripple = fast_sin(angle_wrap_front(ripple * 6.2831855f));
    ripple *= fade * vidcomic_ripple_amplitude * amplitude;
    *out_v += ripple;
    if (1.0f < *out_u) {
        *out_u = 1.0f;
    } else if (*out_u < 0.0f) {
        *out_u = 0.0f;
    }
    if (1.0f < *out_v) {
        *out_v = 1.0f;
    } else if (*out_v < 0.0f) {
        *out_v = 0.0f;
    }
}
/* localdecomp:end func_L30_00346080 */
