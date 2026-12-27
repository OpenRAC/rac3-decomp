#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"

#include "vu0.h"
#include "structs/hero.h"
extern s32 frame_counter_holostar;
extern void draw_callback2_add(void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_remove_us(void *);
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_003B9DC8 */
extern struct CollResult coll_result_holostar_us;
__asm__(".extern D_L23_001E8800, 16");
__asm__(".extern D_L23_001DE5D0, 4");
__asm__(".extern D_L23_001DE5D4, 4");
extern s32 glow_shot_burst_puff_count_us;
extern s32 glow_shot_trail_particle_count_us;
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void *particle_spawn_glare_us(void *, void *, s32, f32);
extern f32 rand_angle_us(void);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 coll_line_us(void *, void *, s32, s32, void *);
extern s32 ball_damage_us(void *, s32, f32, s32, void *);
extern s32 func_L01_0032FE90_003B9DC8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void glow_l23_shot_draw_us(struct Moby *m);

/* Updates a glowing shot: emits particles in its first frames, moves by its velocity, and
   explodes and is removed if it hits something (unless the hit moby has class 0x1B6A). It is also
   removed when its time runs out; otherwise it queues its draw callback. */
void glow_l23_shot_update_us(struct Moby *m)
{
    struct GlowShotRecord *v = *(u8 **)&m->pvar;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 p;
    vu0_v4 w;
    s32 i;
    s32 j;
    s32 r1;
    s32 r2;
    s32 r3;
    f32 f;
    struct Moby *h;

    *(vu0_q *)&a = *(vu0_q *)&m->position;
    vec_add_ab(&b, &a, &v->unk_40);
    if (m->state_time < 5) {
        for (i = 0; i < glow_shot_trail_particle_count_us; i++) {
            rand_direction_us(&p, m->scale * 0.0833333358169f, m->scale * 0.333333343267f);
            vec_add_ab(&p, &p, &v->unk_40);
            vec_scale_us(&p, &p, 0.8f);
            particle_spawn_glare_us(&*(vu0_q *)&m->position, &p, rand_int_us(0x19, 0x28), 0.00405555590987f);
        }
    }
    if (m->state_time < 2) {
        for (j = 0; j < glow_shot_burst_puff_count_us; j++) {
            p.x = fast_cos_us(rand_angle_us()) * rand_range_us(0.0f, 0.333333343267f);
            p.y = fast_sin_us(rand_angle_us()) * rand_range_us(0.0f, 0.333333343267f);
            p.z = 0.0f;
            vec_add_ab(&p, &p, &v->unk_40);
            vec_scale_us(&p, &p, 0.3f);
            qzero(&w);
            w.z = 0.166666671634f;
            p.w = m->scale;
            w.w = m->scale + m->scale;
            r1 = rand_int_us(5, 10);
            r2 = rand_int_us(10, 20);
            r3 = rand_int_us(8, 12);
            particle_spawn_three_phase_us(&a, &p, &w, 0x60000030, 0x60101010, r1, r2, r3, -1);
        }
    }
    if (coll_line_us(&a, &b, 0, v->owner, v->unk_10) != 0 || ball_damage_us(&b, 0, 0.2f, v->owner, v->unk_10) != 0) {
        h = (struct Moby *)coll_result_holostar_us.moby;
        if (h == 0 || h->oclass != 0x1B6A) {
            func_L01_0032FE90_003B9DC8((u8 *)&b, 1, 2, 0, 2, 0x14, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(m);
            return;
        }
    } else {
        *(vu0_q *)&m->position = *(vu0_q *)&b;
    }
    m->state_time++;
    if (v->unk_04 < frame_counter_holostar) {
        moby_remove_us(m);
    } else {
        draw_callback2_add(glow_l23_shot_draw_us, m);
    }
}
/* localdecomp:end func_L23_003B9DC8 */
