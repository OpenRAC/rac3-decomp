#include "common.h"
#include "names/us/mp_core.h"
#include "structs/moby.h"
#include "structs/enemy.h"
#include "structs/moby_types.h"

/* NTSC-U version of func_0029B3A0 (src/mp_core/moby/reaction.c): the mode argument 2 -> 3 of its 15 calls of `mp_blend_moby_animation_us`; 0.125663713f (2 pi / 50) -> 0.104719765f (2 pi / 60), 0.50265485f -> 0.418879062f */

extern s32 D_241DBC;
extern void func_U_002802C0(f32 *, void *, f32);
__asm__(".extern D_241DBC, 16");
/* localdecomp:start func_U_0029B330 */
#include "vu0.h"
extern f32 func_U_0029B1D8(void *, void *, s32);
extern s32 D_U_00241F3C_0029B3A0;
extern void func_U_0029AF58(void *, void *);
extern f32 func_U_002802F0(void *, void *);
extern s32 func_U_0029BFB8(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_U_00280360(f32 *);
extern s32 mp_pick_reaction_sequence_us();
extern void mp_read_reaction_sequence_us();
extern f32 func_U_00280508(f32, f32);
extern void func_U_00280440(void);
extern void mp_blend_moby_animation_us(void *, s32, s32, s32);
extern f32 func_U_002809C0(f32, f32);
extern void mp_start_moby_colour_timer_us(void *, void *);
extern void func_U_002803F0(void *, void *, f32);
extern f32 func_U_00280330(void *);
extern void func_U_0029B200(void *, f32 *, s32);

/* Select a reaction by mode and optional sequence index, then update the moby's animation, colour
   timer and motion state. The direction is adjusted in place. Return 1 on selection or 0 if
   unavailable. */
s32 mp_start_moby_reaction_us(struct Moby *obj, struct HitReaction *e, f32 *v, s32 mode, s32 idx) {
    u8 cc[2];
    f32 m30[4] __attribute__((aligned(16)));
    f32 m40[4] __attribute__((aligned(16)));
    f32 m50[4] __attribute__((aligned(16)));
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 k;
    s32 ok;
    f32 *t;

    t = ((KnockbackMobyData *)obj->pvar)->unk_1C;
    if (idx != -1) {
        k = idx;
    }
    c = e->hit_acceleration;
    d = e->hit_fall_acceleration;
    a = e->hit_speed;
    b = e->hit_up_speed;
    g = e->damping;
    if (t != 0) {
        e->probe_range = *t;
        e->probe_offset = *t;
    }
    e->idle_ticks = 0;
    ok = 1;
    switch (mode) {
    case 1:
    default:
        ok = 0;
        e->pulse.to[0] = 0xFF;
        break;
    case 2:
        e->pulse.to[0] = 0xFF;
        if (idx != -1) {
            mp_read_reaction_sequence_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->light_hit_key);
            mp_blend_moby_animation_us(obj, idx, e->light_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (mp_pick_reaction_sequence_us(obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->light_hit_key)) {
            mp_blend_moby_animation_us(obj, k, e->light_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (!mp_pick_reaction_sequence_us(obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->light_hit_key)) {
            if (e->light_hit_sequence != 0xFF) {
                a *= 0.5f;
                b *= 0.5f;
                ee = e->hit_frames[0];
                f = e->hit_frames[1];
                mp_blend_moby_animation_us(obj, e->light_hit_sequence, e->light_hit_key, 3);
                obj->anim_time = obj->anim_step;
            } else {
                ok = 0;
            }
        }
        break;
    case 3:
        e->pulse.to[0] = 0xFF;
        if (idx != -1) {
            mp_read_reaction_sequence_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->heavy_hit_key);
            mp_blend_moby_animation_us(obj, idx, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (mp_pick_reaction_sequence_us(obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->heavy_hit_key)) {
            mp_blend_moby_animation_us(obj, k, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (mp_pick_reaction_sequence_us(obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->heavy_hit_key)) {
            mp_blend_moby_animation_us(obj, k, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->heavy_hit_sequence != 0xFF) {
            a *= 0.75f;
            b *= 0.75f;
            ee = e->hit_frames[2];
            f = e->hit_frames[3];
            mp_blend_moby_animation_us(obj, e->heavy_hit_sequence, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        break;
    case 6:
        e->pulse.to[0] = 0xFF;
        if (idx != -1) {
            mp_read_reaction_sequence_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[0]);
            mp_blend_moby_animation_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (mp_pick_reaction_sequence_us(obj, 5, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[0])) {
            mp_blend_moby_animation_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        break;
    case 4:
        e->pulse.to[0] = 0xFF;
        e->flags |= 1;
        obj->collision = 0;
        obj->mode_flags &= 0xEFFF;
        if (idx != -1) {
            mp_read_reaction_sequence_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->death_key);
            mp_blend_moby_animation_us(obj, k, e->death_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (mp_pick_reaction_sequence_us(obj, 3, &k, &a, &b, &c, &d, &ee, &f, &g, &e->death_key)) {
            mp_blend_moby_animation_us(obj, k, e->death_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->death_sequence != 0xFF) {
            ee = e->death_stop_frame;
            f = e->death_end_frame;
            mp_blend_moby_animation_us(obj, e->death_sequence, e->death_key, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        break;
    case 5:
        e->pulse.to[0] = 0xFF;
        e->flags |= 2;
        obj->collision = 0;
        obj->mode_flags &= 0xEFFF;
        if (idx != -1) {
            mp_read_reaction_sequence_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[1]);
            mp_blend_moby_animation_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (mp_pick_reaction_sequence_us(obj, 4, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[1])) {
            mp_blend_moby_animation_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->launched_death_sequence != 0xFF) {
            a *= 1.5f;
            b *= 1.5f;
            ee = e->death_stop_frame;
            f = e->death_end_frame;
            mp_blend_moby_animation_us(obj, e->launched_death_sequence, 0, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        e->rotation.x = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
        e->rotation.y = DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME;
        break;
    }
    mp_start_moby_colour_timer_us(obj, e);
    if (ok) {
        if (mode != 1) {
            if (D_U_00241F3C_0029B3A0 != 0) {
                f32 s = func_U_0029B1D8(obj, v, 0);
                if (s < 1.0f) s = 1.0f;
                func_U_0029B200(&obj->position, m30, 0);
                func_U_002803F0(m50, v, -1.0f);
                func_U_0029AF58(m50, &e->turn_target);
                {
                    f32 t = func_U_002802F0(m30, v);
                    func_U_002803F0(m40, m30, t);
                }
                vec_sub_ab(v, v, m40);
                if (func_U_00280330(v) < 1.0f) {
                    func_U_002803F0(v, v, 1.0f);
                }
                func_U_002802C0(&e->velocity.x, v, a);
                func_U_002803F0(m40, m30, -b * s);
                vec_add_ab(&e->velocity.x, &e->velocity.x, m40);
            } else {
                func_U_0029BFB8(obj, v, v, 5.0f, DEG_TO_RAD(45.0f), 4.0f);
                if (func_U_00280360(v) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))func_U_00280440)(v, v, 1.0f);
                }
                if (v[2] < 1.0f) {
                    v[2] = 1.0f;
                }
                e->velocity.x = v[0] * a;
                e->velocity.y = v[1] * a;
                e->velocity.z = v[2] * b;
                e->turn_target = func_U_002809C0(func_U_00280508(v[0], v[1]), 3.1415901f);
            }
            if (e->keeps_speed != 0 && mode < 4) {
                e->acceleration = 0.0f;
                e->fall_acceleration = 0.0f;
                e->stop_frame = -1.0f;
                e->end_frame = -1.0f;
            } else {
                e->stop_frame = ee;
                e->end_frame = f;
                e->acceleration = c;
                e->fall_acceleration = d;
                e->damping = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_U_0029B330 */
