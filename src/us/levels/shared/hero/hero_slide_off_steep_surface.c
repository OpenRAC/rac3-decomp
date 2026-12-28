#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004EB490 */
#include "vu0.h"

/*
 * Pushes the hero off a steep surface: when the surface normal tilts 50 degrees or more, removes
 * the part of his velocity that goes into it and lowers the vertical velocity.
 */
void hero_slide_off_steep_surface_us(void) {
    extern f32 vec_length_xy_us(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    GatlingVec4 v;
    struct Hero *h = &hero_us;
    f32 dot;
    if (h->air_frames != 0 &&
        h->ground_clearance < 0.15f &&
        h->vel.z > 0.0f &&
        h->wall_hit != 0 &&
        h->wall_contact_normal.z > 0.0f) {
        f32 len = vec_length_xy_us(&h->wall_contact_normal);
        if (fast_atan2_us(h->wall_contact_normal.z, len) >= DEG_TO_RAD(50.0f)) {
            v.q = *(vu0_q *)&h->wall_contact_normal;
            v.f[2] = 0.0f;
            func_0012FE98(&v, &v);
            dot = -h->intended_vel.x * v.f[0] - h->intended_vel.y * v.f[1];
            if (dot > 0.0f) {
                vec_scale_us(&v, &v, dot);
                vec_add_ab(&h->intended_vel, &h->intended_vel, &v);
                h->intended_vel.z -= 0.0300000012f;
            }
        }
    }
}

/* localdecomp:end func_L01_004EB490 */
