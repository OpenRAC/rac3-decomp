#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L39_00632B68 */
#include "vu0.h"


extern void vec_set_length(void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/* Copies in to out with the component along the hero's up axis removed; the axis is world z, the
   ground normal or the down direction, by gravity mode. */
void hero_remove_up_component_mp(struct MpHero *ratchet, GatlingVec4 *out, GatlingVec4 *in)
{
    GatlingVec4 up_part;
    GatlingVec4 *down;

    switch (ratchet->gravity_mode) {
    case 0:
        *out = *in;
        out->f[2] = 0;
        break;
    case 1:
        ((void (*)(void *, void *, f32))vec_set_length)(&up_part, &ratchet->ground_normal, 1.0f);
        vec_scale(&up_part, &up_part, vec3_dot(&up_part, in));
        vec_sub_ab(out, in, &up_part);
        break;
    case 2:
        down = &ratchet->gravity_dir;
        vec_scale(&up_part, down, vec3_dot(down, in));
        vec_sub_ab(out, in, &up_part);
        break;
    }
}
/* localdecomp:end func_L39_00632B68 */
