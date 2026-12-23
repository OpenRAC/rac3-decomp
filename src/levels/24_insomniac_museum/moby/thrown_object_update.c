#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0034DAB8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0034DAB8;
typedef struct {
    V4_0034DAB8 v;
    u8 pad[0x18 - 0x10];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad2[0x30 - 0x1C];
} ThrownObjectDamage;
typedef struct {
    V4_0034DAB8 velocity;
    s32 owner;
    f32 damage;
    u8 pad18[0x24 - 0x18];
    s32 age;
    u8 pad28[4];
    s32 damage_type;
} ThrownObjectVars;
typedef struct { u8 pad[0x18]; s32 f18; s32 f1C; u8 f20[1]; } MuseumCollisionResult;

extern MuseumCollisionResult collision_result;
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
extern void func_L01_00451E78(void *, s32, f32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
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
void thrown_object_update(u8 *moby) {
    ThrownObjectVars *pvars = *(ThrownObjectVars **)(moby + 0x68);
    V4_0034DAB8 point;
    union {
        ThrownObjectDamage h;
        struct { V4_0034DAB8 d, b; } s;
    } u;
    V4_0034DAB8 push;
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
        ball_damage_pushed(moby, 0.6f, moby + 0x10, pvars->damage_type, pvars->damage, 0.0f, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }

    switch (moby[0x20]) {
    case 0:
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = 0.5f;
        moby_rotate_about_point(moby, &point, 0.174532935f, 0.209439516f, 0.251327425f);
        vec_add_ba(&point, moby + 0x10, &pvars->velocity);
        pvars->velocity.z -= pvars->velocity.w;
        damage_info_fill(&u.h, moby, pvars->damage_type, pvars->damage, pvars);
        u.h.h1A = *(u16 *)(moby + 0xAA);
        if (coll_line(moby + 0x10, &point, 0, moby, &u.h) != 0 ||
            coll_sphere_push(moby + 0x10, 0, moby, 0.4f) != 0) {
            if (collision_result.f18 != 0) {
                if (collision_result.f18 == pvars->owner) {
                    goto fail;
                }
                *(vu0_q *)&push = *(vu0_q *)&pvars->velocity;
                vec_scale(&push, &push, 2.0f);
                push.w = 5627.9248f;
                damage_info_fill(&damage, moby, pvars->damage_type, pvars->damage, &push);
                damage.b18 = 0;
                damage.b19 = 1;
                damage.h1A = *(u16 *)(moby + 0xAA);
                ball_damage(collision_result.f20, 0, moby, &damage, 0.4f);
                moby_set_state(moby, 1, -1);
                return;
            } else {
                *(vu0_q *)&push = *(vu0_q *)&pvars->velocity;
                vec_scale(&push, &push, 3.0f);
                push.w = 5627.9248f;
                damage_info_fill(&damage, moby, pvars->damage_type, pvars->damage, &push);
                damage.b18 = 0;
                damage.b19 = 1;
                damage.h1A = *(u16 *)(moby + 0xAA);
                ball_damage(collision_result.f20, 0, moby, &damage, 0.6f);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
fail:
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&point;
        break;
    case 1:
        moby_class = *(s16 *)(moby + 0xAA);
        if (moby_class == 0x1F4 || moby_class == 0x15AF) {
            vec_set_length(&point, pvars, -0.200000018f);
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            func_L01_00451E78(moby, rand_below(3), 0.0f);
            cnt = 3;
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            vec_set_length(&point, pvars, 0.200000018f);
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            moby_play_sound(0, 0, moby);
        } else if (moby_class == 0x1FF) {
            vec_set_length(&point, pvars, -0.200000018f);
            ammo_crate_pick(moby, &ammo_kind);
            pickup_count = ammo_crate_pick(moby, &ammo_kind);
            for (i = 0; i < pickup_count; i++) {
                ammo_pickup_spawn(moby + 0x10, ammo_kind, -1, 0);
            }
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            cnt = 3;
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            vec_set_length(&point, pvars, 0.200000018f);
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            moby_play_sound(0, 0, moby);
        } else {
            blast_pieces_spawn(moby, pvars, 0, 0.0f, 0.0f, 2.0f, 4, 0, 0, 1.0f, -1, 0, 9.0f, 1.0f, 0.0f, 0, -1, 1, 0x1010001);
            for (i = 0; i < 20; i++) {
                f32 ang, r, z;
                V4_0034DAB8 *pp = &point;
                *(vu0_q *)pp = *(vu0_q *)(moby + 0x10);
                vec_jitter(pp, 0.25f);
                point.z += 0.25f;
                ang = rand_angle();
                r = rand_range(1.0f, 8.0f);
                z = rand_range(2.0f, 6.0f);
                r *= 0.0200000014f;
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
