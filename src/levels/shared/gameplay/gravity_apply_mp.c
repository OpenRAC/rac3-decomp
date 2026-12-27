#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_005FF060 */
#include "vu0.h"

extern void gravity_up_mp(void *, void *, f32 *);
extern void vec_scale(f32 *, void *, f32);

/* Applies one step of gravity to a velocity: finds up at the point for the hero and subtracts t
   times it from v. */
void gravity_apply_mp(struct MpHero *ratchet, void *point, f32 *velocity, f32 gravity) {
    f32 up[4];

    gravity_up_mp(ratchet, point, up);
    vec_scale(up, up, gravity);
    vec_sub_ab(velocity, velocity, up);
}
/* localdecomp:end func_L39_005FF060 */

/* localdecomp:start func_L39_005FF0B8 */
#include "vu0.h"

extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 collision_hit_material(void);

/* Subtracts gravity a from the velocity out. When flag is set, keeps a only if a line cast 6
   units along -a from p hits material 2 (probably a magnetic surface); otherwise resets a to
   straight down with strength f. Returns the updated flag. */
s32 gravity_step_magnetic(f32 strength, vu0_v4 *gravity, vu0_v4 *point, vu0_v4 *velocity, s32 on_surface) {
    vu0_v4 t;

    if (on_surface != 0) {
        vec_set_length(&t, gravity, -6.0f);
        vec_add_ab(&t, &t, point);
        if (coll_line(point, &t, 2, 0, 0) == 0 || collision_hit_material() != 2) {
            vu0_q q;
            __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
            __asm__("sqc2 %1, %0" : "=m"(*gravity) : "j"(q));
            vec_scale((f32 *)gravity, gravity, strength);
            on_surface = 0;
        }
    }
    vec_sub_ba(velocity, velocity, gravity);
    return on_surface;
}
/* localdecomp:end func_L39_005FF0B8 */
