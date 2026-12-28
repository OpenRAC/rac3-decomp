#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef struct {
    /* 0x00 */ f32 x, y, z, w;
} __attribute__((aligned(16))) V4;
typedef struct {
    s32 path_index;
    s32 unk_04;
    f32 target;
    f32 unk_0C;
    f32 pos_x;
    f32 vel_x;
    s32 unk_18;
    u8 pad1C[4];
    V4 unk_20;
    f32 angle;
    f32 angle2;
    f32 angle3;
} PathSliderVars;
#include "vu0.h"
extern f32 fast_sin_us(f32);
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern f32 path_total_length_holostar_us;
extern u8 *coll_hit_moby_holostar[];
void path_measure_lengths(s32);
void path_point_at_distance(void *out, s32 idx, f32 dist);
extern void moby_set_state(void *, s32, s32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 fast_cos_us(f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 coll_sphere_push(void *a0, s32 a1, u8 *a2, f32 f12);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L23_003B6610 */
#include "vu0.h"
extern f32 path_slider_flipped_scale_holostar_us;
__asm__(".extern D_L23_001DE55C, 4");
extern f32 path_slider_flipped_half_length_holostar_us;
__asm__(".extern D_L23_001DE560, 4");
extern f32 D_L23_001DE558_003B6610;
__asm__(".extern D_L23_001DE558_003B6610, 4");
extern f32 D_L23_001DE554_003B6610;
__asm__(".extern D_L23_001DE554_003B6610, 4");
extern void path_measure_lengths(s32);
extern void path_point_at_distance(void *out, s32 idx, f32 dist);

/* Steps a moby that slides back and forth along a path: state 0 sets up its range and scale, state
 * 1 eases it between two ends, derives its position and heading from two path points, and checks
 * collision with coll_line. */
void path_slider_flipped_update_holostar_us(struct Moby *m)
{
    PathSliderVars *v = m->pvar;
    V4 a;
    V4 b;
    V4 d;
    V4 c;
    V4 f;
    V4 e;
    f32 z;

    if (m->state == 0) {
        path_measure_lengths(v->path_index);
        m->scale *= path_slider_flipped_scale_holostar_us;
        v->unk_18 = 0;
        v->pos_x = v->target;
        v->target += path_slider_flipped_half_length_holostar_us + 0.001f;
        v->unk_0C += path_total_length_holostar_us - 0.001f - path_slider_flipped_half_length_holostar_us;
        m->update_dist = 0xFE;
        moby_set_state(m, 1, -1);
        return;
    }
    if (m->state == 1) {
        if (v->unk_18 == 0) {
            approach_eased_us(&v->pos_x, &v->vel_x, v->unk_0C, D_L23_001DE558_003B6610, D_L23_001DE558_003B6610, D_L23_001DE554_003B6610);
        } else {
            approach_eased_us(&v->pos_x, &v->vel_x, v->target, D_L23_001DE558_003B6610, D_L23_001DE558_003B6610, D_L23_001DE554_003B6610);
        }
        path_point_at_distance(&a, v->path_index, v->pos_x - path_slider_flipped_half_length_holostar_us);
        path_point_at_distance(&b, v->path_index, v->pos_x + path_slider_flipped_half_length_holostar_us);
        m->rotation.z = angle_add_us(fast_atan2_us(b.x - a.x, b.y - a.y), v->unk_04 != 0 ? 0.0f : DEG_TO_RAD(180.0f));
        vec_add_ab(&m->position, &a, &b);
        vec_scale_us(&m->position, &m->position, 0.5f);
        if (v->unk_18 == 0 && fabs_asm(v->pos_x - v->unk_0C) < 0.01f) {
            v->unk_18 = 1;
        } else if (v->unk_18 == 1 && fabs_asm(v->pos_x - v->target) < 0.01f) {
            v->unk_18 = 0;
        }
        c = b;
        d = b;
        c.z += 1.0f;
        d.z = 0.01f;
        if (!(coll_line_us(&c, &d, 0, m, 0) != 0 && coll_hit_moby_holostar[0] != 0 &&
              (((struct Moby *)coll_hit_moby_holostar[0])->oclass == 0x1C26 || ((struct Moby *)coll_hit_moby_holostar[0])->oclass == 0x1C27))) {
            e = a;
            f = a;
            e.z += 1.0f;
            f.z = 0.01f;
            if (!(coll_line_us(&e, &f, 0, m, 0) != 0 && coll_hit_moby_holostar[0] != 0 &&
                  (((struct Moby *)coll_hit_moby_holostar[0])->oclass == 0x1C26 || ((struct Moby *)coll_hit_moby_holostar[0])->oclass == 0x1C27))) {
                moby_set_state(m, 2, -1);
            }
        }
        if (damage_queue_get(m, -1, 0) != 0) {
            moby_set_state(m, 3, -1);
        }
    } else if (m->state == 2) {
        if (moby_state_entered((u8 *)m) != 0) {
            v->unk_20.x = fast_cos_us(m->rotation.z) * v->vel_x;
            v->unk_20.y = fast_sin_us(m->rotation.z) * v->vel_x;
            v->unk_20.z = 0.0f;
            z = v->unk_20.z;
            v->angle = rand_range_signed_us(z, DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME);
            v->angle2 = rand_range_us(DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
            v->angle3 = rand_range_signed_us(z, DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME);
            if (v->unk_18 == 1) {
                v->angle2 = -v->angle2;
            }
        }
        v->unk_20.z += -0.0027777778f;
        vec_add_ba(&m->position, &m->position, &v->unk_20);
        m->rotation.x = angle_add_us(m->rotation.x, v->angle);
        m->rotation.y = angle_add_us(m->rotation.y, v->angle2);
        m->rotation.z = angle_add_us(m->rotation.z, v->angle3);
        if (coll_sphere_push(&m->position, 0, (u8 *)m, path_slider_flipped_half_length_holostar_us) != 0) {
            moby_set_state(m, 3, -1);
        }
    } else if (m->state == 3) {
        moby_play_sound_us(0, 0, m);
        explosion_spawn_us((u8 *)&m->position, 1, 4, 10, 2, 10, 20, 4, path_slider_flipped_scale_holostar_us + path_slider_flipped_scale_holostar_us, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280,
                          0x7F004020, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L23_003B6610 */
