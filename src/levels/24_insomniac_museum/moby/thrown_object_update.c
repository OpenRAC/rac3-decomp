#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L24_0034DAB8 */
#include "vu0.h"

typedef struct {
    vu0_v4 velocity;
    s32 owner;
    f32 damage;
    u8 pad18[0x24 - 0x18];
    s32 age;
    u8 pad28[4];
    s32 damage_type;
} ThrownObjectVars;

extern struct CollisionResult collision_result;
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_rotate_about_point(void *, void *, f32, f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern void bolts_drop_level(void *, s32, f32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn(void *, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, f32, s32, s32, s32, f32, s32, s32, f32, f32, f32, s32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern s32 colour_lerp(s32, s32, f32);

/* Update of a thrown object. State 0 flies it under gravity until it hits something or 240
   frames pass, then damages the area; state 1 bursts it, with debris, pickups or sparks
   depending on its class, and removes it. */
void thrown_object_update(struct Moby *moby) {
    struct ThrownObjectVars *pvars = moby->pvar;
    vu0_v4 point;
    union {
        ThrownObjectDamage h;
        struct { vu0_v4 d, b; } s;
    } u;
    vu0_v4 push;
    ThrownObjectDamage damage;
    s32 ammo_kind;
    s32 i;
    s32 j;
    s16 moby_class;
    f32 fa, fb, fc, fd;
    s32 cnt;
    s32 pickup_count;

    pvars->age++;
    if (pvars->age > 0xF0) {
        ball_damage_pushed(moby, 0.6f, &moby->position, pvars->damage_type, pvars->damage, 0.0f, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }

    switch (moby->state) {
    case 0:
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = 0.5f;
        moby_rotate_about_point(moby, &point, 0.174532935f, 0.209439516f, 0.251327425f);
        vec_add_ba(&point, &moby->position, &pvars->velocity);
        pvars->velocity.z -= pvars->velocity.w;
        damage_info_fill(&u.h, moby, pvars->damage_type, pvars->damage, pvars);
        u.h.oclass = moby->oclass;
        if (coll_line(&moby->position, &point, 0, moby, &u.h) != 0 ||
            coll_sphere_push(&moby->position, 0, moby, 0.4f) != 0) {
            if (collision_result.hit != 0) {
                if ((s32)collision_result.hit == pvars->owner) {
                    goto fail;
                }
                push = pvars->velocity;
                vec_scale(&push, &push, 2.0f);
                push.w = 5627.9248f;
                damage_info_fill(&damage, moby, pvars->damage_type, pvars->damage, &push);
                damage.unk_18 = 0;
                damage.unk_19 = 1;
                damage.oclass = moby->oclass;
                ball_damage((&collision_result.pos), 0, moby, &damage, 0.4f);
                moby_set_state(moby, 1, -1);
                return;
            } else {
                push = pvars->velocity;
                vec_scale(&push, &push, 3.0f);
                push.w = 5627.9248f;
                damage_info_fill(&damage, moby, pvars->damage_type, pvars->damage, &push);
                damage.unk_18 = 0;
                damage.unk_19 = 1;
                damage.oclass = moby->oclass;
                ball_damage((&collision_result.pos), 0, moby, &damage, 0.6f);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
fail:
        moby->position = point;
        break;
    case 1:
        moby_class = moby->oclass;
        if (moby_class == 0x1F4 || moby_class == 0x15AF) {
            vec_set_length(&point, pvars, -0.200000018f);
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            bolts_drop_level(moby, rand_below(3), 0.0f);
            cnt = 3;
            crate_debris_spawn(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            vec_set_length(&point, pvars, 0.200000018f);
            crate_debris_spawn(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            moby_play_sound(0, 0, moby);
        } else if (moby_class == 0x1FF) {
            vec_set_length(&point, pvars, -0.200000018f);
            ammo_crate_pick(moby, &ammo_kind);
            pickup_count = ammo_crate_pick(moby, &ammo_kind);
            for (i = 0; i < pickup_count; i++) {
                ammo_pickup_spawn(&moby->position, ammo_kind, -1, 0);
            }
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            cnt = 3;
            crate_debris_spawn(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            vec_set_length(&point, pvars, 0.200000018f);
            crate_debris_spawn(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            moby_play_sound(0, 0, moby);
        } else {
            blast_pieces_spawn(moby, pvars, 0, 0.0f, 0.0f, 2.0f, 4, 0, 0, 1.0f, -1, 0, 9.0f, 1.0f, 0.0f, 0, -1, 1, 0x1010001);
            for (i = 0; i < 20; i++) {
                f32 ang, r, z;
                vu0_v4 *pp = &point;
                *(vu0_q *)pp = *(vu0_q *)&moby->position;
                vec_jitter(pp, 0.25f);
                point.z += 0.25f;
                ang = rand_angle();
                r = rand_range(1.0f, 8.0f);
                z = rand_range(2.0f, 6.0f);
                r *= 0.0200000014f;
                /* BUG: both limits are the same, so this is always 0.0. */
                vec_scale(&u.s.d, pvars, rand_range(0.0f, 0.0f) * 0.0200000014f);
                u.s.d.x += fast_cos(ang) * r;
                u.s.d.y += fast_sin(ang) * r;
                u.s.d.z += z * 0.0200000014f;
                u.s.b = u.s.d;
                u.s.b.z -= 0.2f;
                for (j = 0; j < 10; j++) {
                    f32 s;
                    s32 c1, c2;
                    s = rand_range(0.5f, 1.5f);
                    u.s.d.w = s * 0.125f;
                    u.s.b.w = s * 0.0649999976f;
                    vec_jitter(&point, 0.125f);
                    vec_jitter(&u.s.b, 0.0100000007f);
                    c1 = colour_lerp(0x8000EEEE, 0x8000FF90, rand_range(0.0f, 1.0f));
                    c2 = colour_lerp(0xFFEE, 0xFFEE, rand_range(0.0f, 1.0f));
                    particle_spawn_three_phase(&point, &u.s.d, &u.s.b, c1, c2, 8, 0x19,
                                      (s32)((rand_range(5.0f, 25.0f) * 5.0f + 2.0f) / 6.0f), -1);
                }
            }
        }
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L24_0034DAB8 */
