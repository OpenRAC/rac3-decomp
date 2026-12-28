#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_00630F00 */


extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void func_0013D528(void *, void *);
extern void vec_scale_us(void *, void *, f32);

/* For an airborne hero near the ground and against a surface steeper than 50 degrees, removes the
   velocity heading into it and adds a little downward speed. */
void hero_slide_off_steep_mp_us(struct MpHero *o) {
    vu0_v4 v;
    f32 f;

    if (o->air_frames == 0) {
        return;
    }
    if (o->ground_distance < 0.15f) {
        if (0.0f < o->outside_push.z) {
            if (o->wall_hit == 0) {
                return;
            }
            if (0.0f < o->wall_contact_normal.z) {
                f = fast_atan2_us(o->wall_contact_normal.z, vec_length_xy_us(&o->wall_contact_normal));
                if (DEG_TO_RAD(50.0f) <= f) {
                    v = o->wall_contact_normal;
                    v.z = 0.0f;
                    func_0013D528(&v, &v);
                    f = -o->velocity.x * v.x - o->velocity.y * v.y;
                    if (0.0f < f) {
                        vec_scale_us(&v, &v, f);
                        vec_add_ab(&o->velocity, &o->velocity, &v);
                        o->velocity.z = o->velocity.z - 0.030000001f;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00630F00 */
