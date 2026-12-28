#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L24_0034CC68 */
#include "vu0.h"

typedef struct {
    vu0_v4 off;
    s32 unk_10;
    f32 unk_14;
    u8 pad18[0x24 - 0x18];
    s32 timer;
    u8 pad28[4];
    s32 unk_2C;
} ThrownObjectVars;
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[1];
} MuseumCollisionResult;

extern MuseumCollisionResult D_L24_001E8F40_0034CC68;
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_rotate_about_point(void *, void *, f32, f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern void bolts_drop_level(void *, s32, f32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn_us(void *, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, s32, s32, s32, f32, s32, s32, f32, f32, f32, s32, s32, s32, s32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);

/* Update of a thrown object. State 0 flies it under gravity until it hits something or 240 frames
   pass, then damages the area; state 1 bursts it, with debris, pickups or sparks depending on its
   class, and removes it. */
void thrown_object_update_us(struct Moby *a0) {
    struct ThrownObjectVars *v = a0->pvar;
    vu0_v4 p;
    union {
        ThrownObjectDamage h;
        struct { vu0_v4 d, b; } s;
    } u;
    vu0_v4 d;
    ThrownObjectDamage h2;
    s32 n;
    s32 i;
    s32 j;
    s16 type;
    f32 fa, fb, fc, fd;
    s32 cnt;
    s32 hits;

    v->age++;
    if (v->age > 0xF0) {
        ball_damage_pushed(a0, 0.6f, &a0->position, v->damage_type, v->damage, 0.0f, 0, 1, 0);
        moby_set_state(a0, 1, -1);
    }

    switch (a0->state) {
    case 0:
        p.x = 0.0f;
        p.y = 0.0f;
        p.z = 0.5f;
        moby_rotate_about_point(a0, &p, DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        vec_add_ba(&p, &a0->position, &((ThrownObjectVars *)v)->off);
        v->velocity.z -= v->velocity.w;
        damage_info_fill(&u.h, a0, v->damage_type, v->damage, v);
        u.h.oclass = a0->oclass;
        if (coll_line_us(&a0->position, &p, 0, a0, &u.h) != 0 ||
            coll_sphere_push(&a0->position, 0, a0, 0.4f) != 0) {
            if (D_L24_001E8F40_0034CC68.unk_18 != 0) {
                if (D_L24_001E8F40_0034CC68.unk_18 == v->owner) {
                    goto fail;
                }
                d = v->velocity;
                vec_scale_us(&d, &d, 2.0f);
                d.w = 5627.9248f;
                damage_info_fill(&h2, a0, v->damage_type, v->damage, &d);
                h2.unk_18 = 0;
                h2.unk_19 = 1;
                h2.oclass = a0->oclass;
                ball_damage_us(D_L24_001E8F40_0034CC68.unk_20, 0, a0, &h2, 0.4f);
                moby_set_state(a0, 1, -1);
                return;
            } else {
                d = v->velocity;
                vec_scale_us(&d, &d, 3.0f);
                d.w = 5627.9248f;
                damage_info_fill(&h2, a0, v->damage_type, v->damage, &d);
                h2.unk_18 = 0;
                h2.unk_19 = 1;
                h2.oclass = a0->oclass;
                ball_damage_us(D_L24_001E8F40_0034CC68.unk_20, 0, a0, &h2, 0.6f);
                moby_set_state(a0, 1, -1);
                return;
            }
        }
fail:
        a0->position = p;
        break;
    case 1:
        type = a0->oclass;
        if (type == 0x1F4 || type == 0x15AF) {
            vec_set_length_us(&p, v, -0.1666666716337204f);
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            bolts_drop_level(a0, rand_below_us(3), 0.0f);
            cnt = 3;
            crate_debris_spawn_us(a0, 0x25, &p, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            vec_set_length_us(&p, v, 0.1666666716337204f);
            crate_debris_spawn_us(a0, 0x25, &p, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            moby_play_sound_us(0, 0, a0);
        } else if (type == 0x1FF) {
            vec_set_length_us(&p, v, -0.1666666716337204f);
            ammo_crate_pick(a0, &n);
            hits = ammo_crate_pick(a0, &n);
            for (i = 0; i < hits; i++) {
                ammo_pickup_spawn_us(&a0->position, n, -1, 0);
            }
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            cnt = 3;
            crate_debris_spawn_us(a0, 0x25, &p, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            vec_set_length_us(&p, v, 0.1666666716337204f);
            crate_debris_spawn_us(a0, 0x25, &p, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            moby_play_sound_us(0, 0, a0);
        } else {
            blast_pieces_spawn_us(a0, v, 0, 0.0f, 0.0f, 2.0f, 4, 0, 0, 1.0f, -1, 0, 9.0f, 1.0f, 0.0f, 0, -1, 1, 0x1010001);
            for (i = 0; i < 20; i++) {
                f32 ang, r, z;
#ifdef VERSION_KR
                f32 way_x, way_y;
#endif
                vu0_v4 *pp = &p;
                *(vu0_q *)pp = *(vu0_q *)&a0->position;
                vec_jitter_us(pp, 0.25f);
                p.z += 0.25f;
                ang = rand_angle_us();
                r = rand_range_us(1.0f, 8.0f);
                z = rand_range_us(2.0f, 6.0f);
#ifndef VERSION_KR
                r *= NTSC_FRAME_TIME;
#endif
                /* BUG: both limits are the same, so this is always 0.0. */
                vec_scale_us(&u.s.d, v, rand_range_us(0.0f, 0.0f) * NTSC_FRAME_TIME);
#ifdef VERSION_KR
                way_x = fast_cos_us(ang) * NTSC_FRAME_TIME;
                u.s.d.x += way_x * r;
                way_y = fast_sin_us(ang) * NTSC_FRAME_TIME;
                u.s.d.y += way_y * r;
#else
                u.s.d.x += fast_cos_us(ang) * r;
                u.s.d.y += fast_sin_us(ang) * r;
#endif
                u.s.d.z += z * NTSC_FRAME_TIME;
                u.s.b = u.s.d;
                u.s.b.z -= 0.1666666716337204f;
                for (j = 0; j < 10; j++) {
                    f32 s;
                    s32 c1, c2;
                    s = rand_range_us(0.5f, 1.5f);
                    u.s.d.w = s * 0.125f;
                    u.s.b.w = s * 0.0649999976f;
                    vec_jitter_us(&p, 0.125f);
                    vec_jitter_us(&u.s.b, 0.008333333767950535f);
                    c1 = colour_lerp_us(0x8000EEEE, 0x8000FF90, rand_range_us(0.0f, 1.0f));
                    c2 = colour_lerp_us(0xFFEE, 0xFFEE, rand_range_us(0.0f, 1.0f));
                    particle_spawn_three_phase_us(&p, &u.s.d, &u.s.b, c1, c2, 10, 30,
                                      (s32)rand_range_us(5.0f, 25.0f), -1);
                }
            }
        }
        moby_remove_us(a0);
        break;
    }
}
/* localdecomp:end func_L24_0034CC68 */
