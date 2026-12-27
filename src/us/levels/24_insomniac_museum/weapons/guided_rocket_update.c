#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_00350A50 */
#include "vu0.h"


extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void blast_pieces_spawn_us(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern void moby_remove_us(void *);
extern vu0_v4 museum_up_vector_us;
__asm__(".extern D_001D52FC, 16");
extern struct Pad *hero_pad_us;
__asm__(".extern D_L24_001DD548, 4");
__asm__(".extern D_L24_001DD54C, 4");
__asm__(".extern D_L24_001DD550, 4");
__asm__(".extern D_L24_001DD554, 4");
extern f32 guided_rocket_side_steer_rate_us;
extern f32 guided_rocket_positive_pitch_rate_us;
extern f32 guided_rocket_negative_pitch_rate_us;
extern f32 guided_rocket_steer_blend_us;

/* Update of a rocket steered with the sticks: its horizontal velocity eases toward the direction
   at pvars+0x10, bent sideways and stretched by the stick input; it leaves a smoke trail, and it
   explodes with area damage when it hits something; it is removed outside the level bounds. */
void guided_rocket_update_us(struct Moby *obj) {
    struct GuidedRocketVars *s;
    struct {
        vu0_v4 start[1];
        vu0_v4 from[1];
        union {
            struct {
                vu0_v4 off;
                vu0_v4 vel;
                vu0_v4 dir;
                vu0_v4 last;
                vu0_v4 dest;
            } v;
            GuidedRocketHit hit;
        } u;
    } L;

    L.start[0] = obj->position;
    s = obj->pvar;
    L.from[0] = L.start[0];
    if (obj->state == 0) {
        f32 z;
        s32 n;
        vu0_q qa, qb;

        *(vu0_q *)&L.u.v.dir = 0;
        L.u.v.dir.x = rand_range_us(-1.0f, 1.0f);
        L.u.v.dir.y = rand_range_us(-1.0f, 1.0f);
        L.u.v.dir.z = rand_range_us(-1.0f, 1.0f);
        L.u.v.vel = L.u.v.dir;
        vec_set_length_us(&L.u.v.vel, &L.u.v.vel, rand_range_us(0.1f, 0.2f) * 0.0166666675f);
        vec_set_length_us(&L.u.v.off, s, -rand_range_us(0.0016666668f, 0.0166666675f));
        vec_add_ba(&L.u.v.vel, &L.u.v.vel, &L.u.v.off);
        vec_scale_us(&L.u.v.off, s, rand_range_us(0.0f, 1.0f));
        vec_add_ab(&L.u.v.off, &L.u.v.off, &obj->position);
        n = rand_int_us(0x1C, 0x28);
        particle_spawn_smoke_puff(&L.u.v.off, &L.u.v.vel, 0x6F00AFFF, 0x100000FF, n, 0x28, rand_int_us(0x28, 0x46), 1);
        vec3_cross_us(&L.u.v.off, &s->unk_10, &museum_up_vector_us);
        {
            f32 t;
            f32 w;

            t = -(hero_pad_us->ly + hero_pad_us->ry);
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < -1.0f) {
                t = -1.0f;
            }
            w = -(hero_pad_us->lx + hero_pad_us->rx);
            if (w > 1.0f) {
                w = 1.0f;
            } else if (w < -1.0f) {
                w = -1.0f;
            }
            vec_set_length_us(&L.u.v.off, &L.u.v.off, w * (guided_rocket_side_steer_rate_us * 0.0166666675f));
            if (t > 0.0f) {
                vec_set_length_us(&L.u.v.vel, &s->unk_10, t * (guided_rocket_positive_pitch_rate_us * 0.0166666675f));
            } else {
                vec_set_length_us(&L.u.v.vel, &s->unk_10, t * (guided_rocket_negative_pitch_rate_us * 0.0166666675f));
            }
        }
        vec_add_ba(&L.u.v.dest, &s->unk_10, &L.u.v.vel);
        L.u.v.dir = L.u.v.dest;
        L.u.v.last = L.u.v.dest;
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %3\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0\n\tsqc2 $vf1, %1"
                : "=m"(L.u.v.dir), "=m"(L.u.v.last) : "m"(L.u.v.off), "m"(L.u.v.dir) : "vf1", "vf2");
        L.u.v.dir.z = 0.0f;
        z = s->vel.z;
        s->vel.z = 0.0f;
        vec_scale_us(s, s, 1.0f - guided_rocket_steer_blend_us);
        vec_scale_us(&L.u.v.dir, &L.u.v.dir, guided_rocket_steer_blend_us);
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(L.u.v.dir));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(s->vel));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(s->vel) : "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.last) : "j"(qa));
        s->vel.z = z;
        vec_add_ba(&obj->position, &obj->position, s);
        obj->rotation.z = fast_atan2_us(s->vel.x, s->vel.y);
        obj->rotation.y = -fast_atan2_us(vec_length_xy_us(s), s->vel.z);
        moby_offset_along_gravity(obj, s, s, s->gravity);
        L.u.hit.obj = obj;
        L.u.hit.flags = 0x10001;
        L.u.hit.damage = s->damage;
        L.u.hit.one = 1;
        L.u.hit.vel = s->vel;
        vec_set_length_us(&L.u.hit.vel, &L.u.hit.vel, s->push_scale);
        L.u.hit.vel.w = 5627.925f;
        L.u.hit.b8 = s->unk_38;
        L.u.hit.b9 = s->unk_3C;
        L.u.hit.oclass = obj->oclass;
        if (coll_line_us(L.from, &obj->position, 0, s->owner, (s32)&L.u.hit) != 0
            || coll_sphere_push(&obj->position, 0.2f, 0, s->owner) != 0) {
            moby_play_sound_us(0, 0, obj);
            blast_pieces_spawn_us(obj, s, 0, (s32)(s->size * 5.0f), (s32)(s->size * 4.0f), (s32)(s->size * 10.0f), -1, 1, 1, -1, 0,
                              0x1010001, 0.0f, 0.0f, s->size * 4.0f, s->size + s->size, 9.0f, s->size, s->size * 15.0f);
            ball_damage_us(&obj->position, 0x10, s->owner, &L.u.hit, s->size * 4.0f);
            moby_remove_us(obj);
            return;
        }
    }
    if (obj->position.x < 2.0f || obj->position.x > 1021.0f
        || obj->position.y < 2.0f || obj->position.y > 1021.0f
        || obj->position.z < 2.0f || obj->position.z > 1021.0f) {
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L24_00350A50 */
