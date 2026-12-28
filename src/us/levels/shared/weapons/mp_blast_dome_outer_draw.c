#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00520408 */
#include "vu0.h"


extern struct CollResult coll_result_mp_us;

extern f32 fast_atan2_us(f32, f32);
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec_length_us(void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void *particle_spawn_drifting_smoke_us(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void matrix_from_angles_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void spawn_explosion_effects_mp_us(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern s32 mp_rand_us(void);

/* port of `corkscrew_shot_l18_update` (src/levels/shared/gameplay/corkscrew_shot_l18_update.c), the same code in level 18 */
void corkscrew_shot_update_mp_us(struct Moby *m) {
    struct CorkscrewShot2Vars *v;
    vu0_v4 save;
    vu0_v4 n;
    vu0_v4 w;
    vu0_v4 e;
    vu0_v4 d;
    s32 hit;
    f32 dist;

    if (m == 0) {
        return;
    }
    v = m->pvar;
    if (v == 0) {
        return;
    }
    n = (vu0_v4){0};
    n.z = 0.13333334f;
    m->scale += (m->pclass->scale - m->scale) * 0.05f;
    v->length += (1.0f - v->length) * 0.1f;
    vec_sub_ab(&d, &v->unk_10, &m->position);
    if (v->timer < 0xF5) {
        f32 len;

        m->rotation.z = angle_spring_step(m->rotation.z, fast_atan2_us(d.x, d.y), (f32 *)&v->target_3C,
                                               DEG_TO_RAD(1.5f), 0.0f, 0.0f);
        len = vec_length_xy_us(&d);
        m->rotation.y = angle_spring_step(m->rotation.y, -fast_atan2_us(len, d.z), (f32 *)&v->target_40,
                                               DEG_TO_RAD(1.5f), 0.0f, 0.0f);
        vec_sub_ab(&d, &v->unk_10, &v->unk_20);
        len = vec_length_us(&d);
        if (len < 6.0f) {
            v->dist *= len / 6.0f;
        } else {
            v->dist += 0.1f;
        }
    }
    {
        {
            vu0_v4 q;
            vu0_v4 r;
            f32 h[16];

            dir_from_angles_us(&e, v->length, m->rotation.z, -m->rotation.y);
            r = (vu0_v4){0};
            r.x = rand_range_mp_us(-1.0f, 1.0f);
            r.y = rand_range_mp_us(-1.0f, 1.0f);
            r.z = rand_range_mp_us(-1.0f, 1.0f);
            q = r;
            vec_set_length_us(&q, &q, rand_range_mp_us(0.1f, 0.2f) * NTSC_FRAME_TIME);
            vec_set_length_us(&w, &e, -rand_range_mp_us(0.0016666668f, NTSC_FRAME_TIME));
            vec_add_ba(&q, &q, &w);
            vec_set_length_us(&w, &e, rand_range_mp_us(0.0f, 1.0f) * v->length);
            vec_add_ab(&w, &w, &m->position);
            {
                s32 life = rand_int_mp_us(0x1C, 0x28);

                particle_spawn_drifting_smoke_us(&w, &q, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int_mp_us(0x28, 0x46), 1);
            }
            save = m->position;
            vec_add_ba(&v->unk_20, &v->unk_20, &e);
            v->unk_48 = angle_add_us(v->unk_48, v->unk_50);
            v->unk_4C = angle_add_us(v->unk_4C, v->unk_54);
            v->unk_48 = angle_add_us(v->unk_48, fast_sin_us(v->unk_4C) * 0.075f);
            if (0.7f < v->dist) {
                v->dist = 0.7f;
            }
            hit = 0;
            for (;;) {
                q.y = v->dist * fast_sin_us(v->unk_48) * fast_cos_us(v->unk_4C);
                q.z = v->dist * fast_cos_us(v->unk_48) * fast_cos_us(v->unk_4C);
                q.x = q.w = 0.0f;
                matrix_from_angles_us(h, &m->rotation);
                vec4_transform_us(&q, &q, h);
                vec_add_ba(&m->position, &v->unk_20, &q);
                if (coll_line_us(&save, &m->position, 6, v->owner, 0) != 0) {
                    dist = v->dist * 0.7f;
                    v->dist = dist;
                    hit = 1;
                } else {
                    break;
                }
                if (0.1f < dist) {
                } else {
                    break;
                }
            }
            if (hit) {
                m->rotation.z = fast_atan2_us(m->position.x - save.x, m->position.y - save.y);
                m->rotation.y = -fast_atan2_us(vec_distance_xy_us(&save, &m->position), m->position.z - save.z);
                v->target_3C = 0;
                v->target_40 = 0;
            }
        }
    }
    if (m->position.x < 0.0f || m->position.y < 0.0f || m->position.z < 0.0f) {
        moby_remove_us(m);
        return;
    }
    {
        CorkscrewDamageRecord rec;

        rec.owner = v->owner;
        rec.flags = 0x1030001;
        rec.unk_1C = v->puff_count;
        rec.dir = e;
        rec.unk_20 = 1;
        set_vector_length_xy_us(&rec, &rec, 1.0f);
        rec.dir.z = 1.0f;
        rec.dir.w = 5627.9248f;
        rec.unk_18 = 3;
        rec.unk_19 = 3;
        rec.oclass = m->oclass;
        rec.unk_28 = v->unk_60;
        if (coll_line_us(&save, &m->position, 0, v->owner, &rec) != 0) {
            struct CollResult *cr = &coll_result_mp_us;

            if (cr->moby != 0) {
                if (cr->moby != v->owner && cr->moby->oclass != 0x1092) {
                    m->class_byte = 2;
                    m->position = cr->pos;
                    vec_reflect(&n, &e, &cr->normal);
                    vec_set_length_us(&n, &n, 0.033333335f);
                    spawn_explosion_effects_mp_us(m, &n, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0,
                                      0x1010001);
                    moby_remove_us(m);
                    return;
                }
            } else if (cr->surface > 0) {
                m->class_byte = 1;
                m->position = cr->pos;
                vec_reflect(&n, &e, &cr->normal);
                vec_set_length_us(&n, &n, 0.033333335f);
                spawn_explosion_effects_mp_us(m, &n, 0, 0.0f, v->puff_count, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1,
                                  -1, 0, 0x1010001);
                moby_remove_us(m);
                return;
            }
        } else if (timer_tick_us(&v->timer) != 0) {
            moby_remove_us(m);
            return;
        }
    }
    if ((v->timer & 0x1F) == 0) {
        if (mp_rand_us() & 1) {
            v->unk_50 *= rand_range_mp_us(-0.7f, -1.5f);
        }
        if (mp_rand_us() & 1) {
            v->unk_54 *= rand_range_mp_us(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L39_00520408 */
