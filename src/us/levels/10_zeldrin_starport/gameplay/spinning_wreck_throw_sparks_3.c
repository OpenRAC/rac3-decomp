#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

#include "vu0.h"
extern f32 angle_wrap_us(f32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern u8 hero_position_us[];
extern f32 vec3_dot_us(void *, void *);
extern s32 rand_int_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern void bolts_drop_level(void *, s32, f32);
extern s32 rand_below_us(s32);
extern void spinning_wreck_throw_sparks_us(struct Moby *);

/* localdecomp:start func_L10_003C5DF0 */
__asm__(".extern D_L10_001DE96C, 4");
__asm__(".extern D_L10_001DE970, 4");
__asm__(".extern D_L10_001DE974, 4");
extern f32 spinning_wreck_reverse_turn_rate_us;
extern s32 spinning_wreck_reverse_spark_interval_us;
extern s32 spinning_wreck_reverse_spark_chance_us;

/* Per-frame update of a moby with two states: state 0 picks a direction from the hero and a random
 * timer, then enters state 1; state 1 counts the timer down, spawns pieces now and then and turns
 * the moby, then moves to state 2. */
void spinning_wreck_update_reverse_us(struct Moby *m) {
    struct SpinningVars *v = m->pvar;
    vu0_v4 d;
    s32 t;
    f32 r;

    switch (m->state) {
    case 0:
        vec_sub_ba(&d, hero_position_us, &m->position);
        if (vec3_dot_us(&d, &m->matrix[2]) > 0.0f) {
            *(vu0_v4 *)&v->unk_00 = *(vu0_v4 *)&m->matrix[2];
        } else {
            vec_scale_us(v, &m->matrix[2], -1.0f);
        }
        t = rand_int_us(200, 400);
        v->unk_14 = 0;
        v->duration = t;
        v->timer = t;
        v->unk_18 = rand_range_us(0.68f, 0.72000003f);
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (timer_tick_us(&v->timer) != 0) {
            bolts_drop_level(m, 1, 0.0f);
            moby_set_state(m, 2, -1);
        }
        if (timer_tick_us(&v->unk_14) != 0) {
            r = (f32)v->timer / (f32)v->duration;
            if (v->unk_18 < r && rand_below_us(spinning_wreck_reverse_spark_chance_us) == 0) {
                v->unk_14 = spinning_wreck_reverse_spark_interval_us;
                spinning_wreck_throw_sparks_us(m);
            }
            m->rotation.y = angle_wrap_us(m->rotation.y - spinning_wreck_reverse_turn_rate_us * r);
        }
        break;
    }
    m->hit = 0xFF;
}
/* localdecomp:end func_L10_003C5DF0 */
