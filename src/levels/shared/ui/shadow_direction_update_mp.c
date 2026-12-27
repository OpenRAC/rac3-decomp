#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_005ABA28 */
extern u8 *mp_player_objects;
extern f32 mp_shadow_direction[];
extern void get_moby_light_direction(s32, f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Writes the vector `mp_shadow_direction` from local hero 0's moby light direction: its heading at a
   length of 0.14 in x and y, with z fixed at -0.99. Probably the direction shadows are cast. */
void shadow_direction_update_mp(void)
{
    f32 v[3];
    f32 angle;
    f32 zero;
    struct MpHero *p;

    p = mp_player_objects;
    if (p != 0 && p->body_moby != 0) {
        get_moby_light_direction((s32)p->body_moby, v);
    } else {
        zero = 0.0f;
        v[1] = zero;
        v[2] = -0.99f;
        v[0] = zero;
    }
    angle = fast_atan2(v[0], v[1]);
    mp_shadow_direction[0] = fast_cos(angle) * 0.14f;
    mp_shadow_direction[1] = fast_sin(angle) * 0.14f;
    mp_shadow_direction[2] = -0.99f;
}
/* localdecomp:end func_L39_005ABA28 */
