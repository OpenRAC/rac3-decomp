#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/hero.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "structs/enemy.h"

#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
#include "vu0.h"
extern void vec_scale_us(f32 *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
extern struct DamageRecord *moby_damage_record_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void dir_from_angles_us(void *, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
#include "vu0.h"
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
#include "vu0.h"
extern void vec_reflect(f32 *, f32 *, f32 *);

/* localdecomp:start func_L24_0034FCD0 */
#include "vu0.h"
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 lensq_cc2e8(void *);
extern f32 vec_length_xy_us(void *);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern u8 D_L24_001E8F40_0034FCD0[];

typedef struct {
    f32 dir[4];
    void *obj;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 damage;
    s32 unk_20;
    u8 unk_24[0x30 - 0x24];
} HomingMissileDamageRecord;

/* Update of the homing missile: speeds up, steers toward where the target will be, leaves a smoke
   trail, and explodes when its path hits something or its lifetime ends. */
void homing_l24_missile_update_us(struct Moby *obj) {
    struct HomingMissileVars *s;
    struct Moby *t;
    struct DamageRecord *r;
    struct HomingMissileHit *g;
    struct Moby *h;
    f32 *from;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 r1;
    f32 r2;
    f32 k;
    s32 n;
    f32 v20[4];
    f32 v30[4];
    f32 v40[4];
    f32 v50[4];

    if (obj == 0) return;
    s = obj->pvar;
    if (s == 0) return;
    *(vu0_q *)v30 = 0;
    v30[2] = 0.13333334f;
    obj->scale += (obj->pclass->scale - obj->scale) * 0.05f;
    s->length += (1.0f - s->length) * 0.1f;
    if (&s->target_18->bsphere != 0) {
        r = moby_damage_record_us(&s->target_18->bsphere);
        if (r != 0) {
            if (*(f32 *)r <= 0.0f) {
                s->target_18 = 0;
            }
        } else if (4.0f < vec_distance_xy_us(&s->target_18->position, s)) {
            s->target_18 = 0;
        }
    }
    if (s->timer < 0xF5) {
        t = &s->target_18->bsphere;
        if (t == 0 || t->oclass != s->oclass || t->state == 0xFE || t->state == 0xFD) {
            s->target_18 = 0;
            obj->rotation.z = angle_spring_step(obj->rotation.z, s->start_yaw, (f32 *)&s->target_24, DEG_TO_RAD(1.5f), 0.0f, 0.0f);
            obj->rotation.y = angle_spring_step(obj->rotation.y, s->start_pitch, (f32 *)&s->target_28, DEG_TO_RAD(1.5f), 0.0f, 0.0f);
        } else {
            f32 v60[4];
            f32 v70[4];
            f32 v80[4];
            f32 v90[4];
            vu0_q p;
            vu0_q a2;

            __asm__("lqc2 %0, %1" : "=j"(p) : "m"(obj->position));
            *(vu0_q *)v80 = *(vu0_q *)&t->position;
            v80[2] += s->target_height;
            vec_sub_ab(v70, v80, s);
            __asm__("lqc2 %0, %1" : "=j"(a2) : "m"(*(vu0_v4 *)v80));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(a2) : "j"(a2), "j"(p));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v60) : "j"(a2));
            *(vu0_q *)&s->position = *(vu0_q *)v80;
            c = lensq_cc2e8(v70);
            b = (v70[0] * v60[0] + v70[1] * v60[1] + v70[2] * v60[2]) * -2.0f;
            a = s->length * s->length - c;
            c = lensq_cc2e8(v60);
            d = sqrt_asm(b * b - a * 4.0f * -c);
            r1 = (-b + d) / (a + a);
            r2 = (-b - d) / (a + a);
            if (0.0f < r1 && 0.0f < r2) {
                k = (r2 < r1) ? r1 : r2;
            } else if (0.0f < r1) {
                k = r1;
            } else if (0.0f < r2) {
                k = r2;
            } else {
                k = -1.0f;
            }
            if (0.0f < k) {
                vec_scale_us(v90, v70, k);
                vec_add_ab(v90, v90, v60);
                obj->rotation.z = angle_spring_step(obj->rotation.z, fast_atan2_us(v90[0], v90[1]), (f32 *)&s->target_24, DEG_TO_RAD(1.5f), 0.0f, 0.0f);
                obj->rotation.y = angle_spring_step(obj->rotation.y, -fast_atan2_us(vec_length_xy_us(v90), v90[2]), (f32 *)&s->target_28, DEG_TO_RAD(1.5f), 0.0f, 0.0f);
            }
        }
    } else {
        if ((u8 *)&s->target_18->bsphere != 0) {
            s->position = s->target_18->position;
        }
    }
    dir_from_angles_us(v50, s->length, obj->rotation.z, -obj->rotation.y);
    {
    {
        f32 v60[4];
        f32 v70[4];

        *(vu0_q *)v70 = 0;
        v70[0] = rand_range_us(-1.0f, 1.0f);
        v70[1] = rand_range_us(-1.0f, 1.0f);
        v70[2] = rand_range_us(-1.0f, 1.0f);
        *(vu0_q *)v60 = *(vu0_q *)v70;
        vec_set_length_us(v60, v60, rand_range_us(0.1f, 0.2f) * NTSC_FRAME_TIME);
        vec_set_length_us(v40, v50, -rand_range_us(0.0016666668f, NTSC_FRAME_TIME));
        vec_add_ba(v60, v60, v40);
        vec_set_length_us(v40, v50, rand_range_us(0.0f, 1.0f) * s->length);
        vec_add_ba(v40, v40, &obj->position);
        n = rand_int_us(0x1C, 0x28);
        particle_spawn_smoke_puff(v40, v60, 0x6F00AFFF, 0x100000FF, n, 0x28, rand_int_us(0x28, 0x46), 1);
    }
    }
    from = v20;
    *(vu0_q *)from = *(vu0_q *)&obj->position;
    vec_add_ab(&obj->position, &obj->position, v50);
    if (obj->position.x < 0.0f || obj->position.y < 0.0f || obj->position.z < 0.0f) {
        moby_remove_us(obj);
        return;
    }
    {
        HomingMissileDamageRecord q;

        q.obj = obj;
        q.unk_14 = 0x01030000;
        q.damage = s->damage;
        q.unk_20 = 1;
        *(vu0_q *)q.dir = *(vu0_q *)v50;
        set_vector_length_xy_us(q.dir, q.dir, 1.0f);
        q.dir[2] = 1.0f;
        q.dir[3] = 5627.925f;
        q.unk_18 = 3;
        q.unk_19 = 3;
        q.oclass = (u16)obj->oclass;
        if (coll_line_us(from, &obj->position, 0, s->owner, &q) != 0) {
            g = D_L24_001E8F40_0034FCD0;
            h = g->touched;
            if (h != 0) {
                if ((u8 *)h == (u8 *)hero_us.body_moby) return;
                if ((u8 *)h == (u8 *)(void *)s->owner) return;
                if (h->oclass == 0x15DB) return;
                if (h->oclass == 0) return;
                obj->class_byte = 2;
                obj->position = g->position;
                vec_reflect(v30, v50, &g->unk_40.x);
                vec_set_length_us(v30, v30, 0.033333335f);
                blast_pieces_spawn_us(obj, v30, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                moby_remove_us(obj);
            } else {
                if (g->unk_1C <= 0) return;
                obj->class_byte = 1;
                obj->position = g->position;
                vec_reflect(v30, v50, &g->unk_40.x);
                vec_set_length_us(v30, v30, 0.033333335f);
                blast_pieces_spawn_us(obj, v30, 0, 0.0f, s->damage, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                moby_remove_us(obj);
            }
        } else if (timer_tick_us(&s->timer) != 0 || 300.0f < vec_distance_xy_us(&obj->position, &hero_us.body_moby->position)) {
            moby_remove_us(obj);
        }
    }
}
/* localdecomp:end func_L24_0034FCD0 */
