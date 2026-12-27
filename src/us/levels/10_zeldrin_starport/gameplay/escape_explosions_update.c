#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L10_003B8A88 */
extern u8 story_flags_us[];
extern u8 D_L10_001E1BC0_003B8A88[];
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick_us(s32 *);
extern s32 rand_int_us(s32, s32);
extern s32 point_in_front_of_plane(void *, void *, void *);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void *explosion_spawn_us(vu0_q *, s32, s32, s32, s32, s32, s16, s16, f32, f32, f32, f32,
                               s16, s16, s16, s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_random_direction_length(f32 *out, f32 low, f32 high);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 *particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* While the escape is under way, sets off effects around the moby at random intervals when it
   passes a view or range check: sometimes an explosion, always a spray of falling colored sparks.
   */
void escape_explosions_update_us(struct Moby *m) {
    struct EscapeExplosionsVars *v = m->pvar;
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 q;
    s32 i;
    s16 a;
    s16 b;
    s16 c;
    f32 f;
    s32 col;

    if (story_flags_us[2] == 0 || story_flags_us[0x7A] != 0) {
        return;
    }
    switch (m->state) {
    case 0:
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        moby_set_state(m, 1, -1);
        /* Fall through to the active emitter. */
    case 1:
        if (timer_tick_us(&v->timer) == 0) {
            return;
        }
        v->timer = rand_int_us(v->period >> 1, v->period << 1);
        if (point_in_front_of_plane(&m->position, D_L10_001E1BC0_003B8A88, D_L10_001E1BC0_003B8A88 + 0x20) == 0) {
            return;
        }
        if (rand_below_us(v->chance - 1) == 0) {
            f = v->strength * rand_range_us(0.5f, 2.0f);
            a = rand_below_us(2);
            b = rand_below_us(2);
            c = rand_below_us(2);
            explosion_spawn_us(&m->position, 1, 5, 5, 5, 5, 0x14, 1, f, 0.0f, 0.0f, 0.0f,
                              0, a, b, c, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound_us(1, 0, m);
        } else {
            moby_play_sound_us(0, 0, m);
        }
        for (i = 0; i < v->count; i++) {
            vec_set_length_us(&p, m->matrix, -((f32)v->dist * 0.016666668f));
            vec_random_direction_length(&q.x, 0.0f, (f32)v->dist * 0.65f * 0.016666668f);
            vec_add_ab(&p, &p, &q);
            p.w = v->strength * rand_range_us(0.1f, 0.4f);
            qzero(&r);
            r.z = -(rand_range_us(9.8f, 19.6f) * 0.00027777778f) * 150.0f;
            vec_add_ab(&r, &r, &p);
            col = colour_lerp_us(0x804080FF, 0x80F02050, rand_range_us(0.0f, 1.0f));
            particle_spawn_three_phase_us(&m->position, &p, &r, col, col & 0xFFFFFF, 5, 0x64, 0x32, 0x1003C);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B8A88 */
