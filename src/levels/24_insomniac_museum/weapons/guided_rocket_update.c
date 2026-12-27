#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_003519E8 */
#include "vu0.h"


extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void blast_pieces_spawn(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void moby_remove(void *);
extern vu0_v4 D_001D9A20;
__asm__(".extern D_001D52FC, 16");
extern struct Pad *hero_pad;
__asm__(".extern D_L24_001DD508, 4");
__asm__(".extern D_L24_001DD50C, 4");
__asm__(".extern D_L24_001DD510, 4");
__asm__(".extern D_L24_001DD514, 4");
extern f32 guided_rocket_side_steer_rate;
extern f32 guided_rocket_positive_pitch_rate;
extern f32 guided_rocket_negative_pitch_rate;
extern f32 guided_rocket_steer_blend;

/* Update of a rocket steered with the sticks: its horizontal velocity eases toward the direction
   at pvars+0x10, bent sideways and stretched by the stick input; it leaves a smoke trail, and it
   explodes with area damage when it hits something; it is removed outside the level bounds. */
void guided_rocket_update(struct Moby *moby) {
    struct GuidedRocketVars *pvars;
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

    L.start[0] = moby->position;
    pvars = moby->pvar;
    L.from[0] = L.start[0];
    if (moby->state == 0) {
        f32 z;
        vu0_q qa, qb;

        *(vu0_q *)&L.u.v.dir = 0;
        L.u.v.dir.x = rand_range(-1.0f, 1.0f);
        L.u.v.dir.y = rand_range(-1.0f, 1.0f);
        L.u.v.dir.z = rand_range(-1.0f, 1.0f);
        L.u.v.vel = L.u.v.dir;
        vec_set_length(&L.u.v.vel, &L.u.v.vel, rand_range(0.1f, 0.2f) * 0.020000001f);
        vec_set_length(&L.u.v.off, pvars, -rand_range(0.002f, 0.020000001f));
        vec_add_ba(&L.u.v.vel, &L.u.v.vel, &L.u.v.off);
        vec_scale(&L.u.v.off, pvars, rand_range(0.0f, 1.0f));
        vec_add_ab(&L.u.v.off, &L.u.v.off, &moby->position);
        particle_spawn_smoke_puff(&L.u.v.off, &L.u.v.vel, 0x6F00AFFF, 0x100000FF, (rand_int(0x1C, 0x28) * 5 + 2) / 6, 0x28,
                          rand_int(0x28, 0x46), 1);
        vec3_cross(&L.u.v.off, &pvars->unk_10, &D_001D9A20);
        {
            f32 t;
            f32 w;

            t = -(hero_pad->ly + hero_pad->ry);
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < -1.0f) {
                t = -1.0f;
            }
            w = -(hero_pad->lx + hero_pad->rx);
            if (w > 1.0f) {
                w = 1.0f;
            } else if (w < -1.0f) {
                w = -1.0f;
            }
            vec_set_length(&L.u.v.off, &L.u.v.off, w * (guided_rocket_side_steer_rate * 0.020000001f));
            if (t > 0.0f) {
                vec_set_length(&L.u.v.vel, &pvars->unk_10, t * (guided_rocket_positive_pitch_rate * 0.020000001f));
            } else {
                vec_set_length(&L.u.v.vel, &pvars->unk_10, t * (guided_rocket_negative_pitch_rate * 0.020000001f));
            }
        }
        vec_add_ba(&L.u.v.dest, &pvars->unk_10, &L.u.v.vel);
        L.u.v.dir = L.u.v.dest;
        L.u.v.last = L.u.v.dest;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(L.u.v.off));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(L.u.v.dir));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.dir) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.last) : "j"(qb));
        L.u.v.dir.z = 0.0f;
        z = pvars->vel.z;
        pvars->vel.z = 0.0f;
        vec_scale(pvars, pvars, 1.0f - guided_rocket_steer_blend * 1.2f);
        vec_scale(&L.u.v.dir, &L.u.v.dir, guided_rocket_steer_blend * 1.2f);
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(L.u.v.dir));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->vel));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->vel) : "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(L.u.v.last) : "j"(qa));
        pvars->vel.z = z;
        vec_add_ba(&moby->position, &moby->position, pvars);
        moby->rotation.z = fast_atan2(pvars->vel.x, pvars->vel.y);
        moby->rotation.y = -fast_atan2(vec_length_xy(pvars), pvars->vel.z);
        moby_offset_along_gravity(moby, pvars, pvars, pvars->gravity);
        L.u.hit.obj = moby;
        L.u.hit.flags = 0x10001;
        L.u.hit.damage = pvars->damage;
        L.u.hit.one = 1;
        L.u.hit.vel = pvars->vel;
        vec_set_length(&L.u.hit.vel, &L.u.hit.vel, pvars->push_scale);
        L.u.hit.vel.w = 5627.925f;
        L.u.hit.b8 = pvars->unk_38;
        L.u.hit.b9 = pvars->unk_3C;
        L.u.hit.oclass = moby->oclass;
        if (coll_line(L.from, &moby->position, 0, pvars->owner, (s32)&L.u.hit) != 0
            || coll_sphere_push(&moby->position, 0.2f, 0, pvars->owner) != 0) {
            moby_play_sound(0, 0, moby);
            blast_pieces_spawn(moby, pvars, 0, (s32)(pvars->size * 5.0f), (s32)(pvars->size * 4.0f), (s32)(pvars->size * 10.0f), -1, 1, 1, -1, 0,
                              0x1010001, 0.0f, 0.0f, pvars->size * 4.0f, pvars->size + pvars->size, 9.0f, pvars->size, pvars->size * 15.0f);
            ball_damage(&moby->position, 0x10, pvars->owner, &L.u.hit, pvars->size * 4.0f);
            moby_remove(moby);
            return;
        }
    }
    if (moby->position.x < 2.0f || moby->position.x > 1021.0f
        || moby->position.y < 2.0f || moby->position.y > 1021.0f
        || moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L24_003519E8 */
