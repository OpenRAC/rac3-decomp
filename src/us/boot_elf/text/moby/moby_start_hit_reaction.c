#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/enemy.h"
#include "structs/moby_types.h"

/*
 * NTSC-U version of `moby_start_hit_reaction`: func_003C3DC8's last argument 2 -> 3; 2pi/50,
 * 8pi/50 -> 2pi/60, 8pi/60.
 */
/* localdecomp:start func_U_003C5948 */
extern s32 D_U_001D5BEC;
extern void moby_anim_blend_boot_us(void *, s32, s32, s32);
extern void moby_hit_flash_start_us(void *, void *);
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void vec_scale(f32 *, void *, f32);
extern void steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 vec_moby_space_z(s32, s32, s32);
extern s32 moby_pick_reaction_sequence();
extern void moby_get_reaction_values_boot_us();
extern f32 fast_atan2(f32, f32);
extern void angle_add(f32, f32);
extern void set_vector_length_xy(void);
extern void gravity_direction();

/* Starts a moby's knockback reaction of the given kind: picks an animation and its speeds from
   the class data (or the fallbacks in knock), blends to it, and computes the launch velocity from
   the hit direction, under either gravity type. Returns 0 if no animation fits. */
s32 moby_start_hit_reaction_boot_us(struct Moby *obj, struct HitReaction *e, f32 *v, s32 mode, s32 idx) {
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
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->light_hit_key);
            moby_anim_blend_boot_us(obj, idx, e->light_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->light_hit_key)) {
            moby_anim_blend_boot_us(obj, k, e->light_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (!moby_pick_reaction_sequence(obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->light_hit_key)) {
            if (e->light_hit_sequence != 0xFF) {
                a *= 0.5f;
                b *= 0.5f;
                ee = e->hit_frames[0];
                f = e->hit_frames[1];
                moby_anim_blend_boot_us(obj, e->light_hit_sequence, e->light_hit_key, 3);
                obj->anim_time = obj->anim_step;
            } else {
                ok = 0;
            }
        }
        break;
    case 3:
        e->pulse.to[0] = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->heavy_hit_key);
            moby_anim_blend_boot_us(obj, idx, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->heavy_hit_key)) {
            moby_anim_blend_boot_us(obj, k, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->heavy_hit_key)) {
            moby_anim_blend_boot_us(obj, k, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->heavy_hit_sequence != 0xFF) {
            a *= 0.75f;
            b *= 0.75f;
            ee = e->hit_frames[2];
            f = e->hit_frames[3];
            moby_anim_blend_boot_us(obj, e->heavy_hit_sequence, e->heavy_hit_key, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        break;
    case 6:
        e->pulse.to[0] = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[0]);
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 5, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[0])) {
            moby_anim_blend_boot_us(obj, k, 0, 3);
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
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->death_key);
            moby_anim_blend_boot_us(obj, k, e->death_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 3, &k, &a, &b, &c, &d, &ee, &f, &g, &e->death_key)) {
            moby_anim_blend_boot_us(obj, k, e->death_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->death_sequence != 0xFF) {
            ee = e->death_stop_frame;
            f = e->death_end_frame;
            moby_anim_blend_boot_us(obj, e->death_sequence, e->death_key, 3);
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
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 4, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->launched_death_sequence != 0xFF) {
            a *= 1.5f;
            b *= 1.5f;
            ee = e->death_stop_frame;
            f = e->death_end_frame;
            moby_anim_blend_boot_us(obj, e->launched_death_sequence, 0, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        e->rotation.x = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
        e->rotation.y = DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME;
        break;
    }
    moby_hit_flash_start_us(obj, e);
    if (ok) {
        if (mode != 1) {
            if (D_U_001D5BEC != 0) {
                f32 s = vec_moby_space_z((s32)obj, (s32)v, 0);
                if (s < 1.0f) s = 1.0f;
                gravity_direction(&obj->position, m30, 0);
                vec_set_length((s32)m50, (s32)v, -1.0f);
                vec_pack_scaled_bytes(m50, &e->turn_target);
                {
                    f32 t = vec3_dot(m30, v);
                    vec_set_length((s32)m40, (s32)m30, t);
                }
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)v));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)m40));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)v) : "j"(x));
                }
                if (vec_length((s32)v) < 1.0f) {
                    vec_set_length((s32)v, (s32)v, 1.0f);
                }
                vec_scale(&e->velocity.x, v, a);
                vec_set_length((s32)m40, (s32)m30, -b * s);
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)&e->velocity.x));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)m40));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)&e->velocity.x) : "j"(x));
                }
            } else {
                steer_reaction_direction(obj, v, v, 5.0f, DEG_TO_RAD(45.0f), 4.0f);
                if (vec_length_xy(v) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(v, v, 1.0f);
                }
                if (v[2] < 1.0f) {
                    v[2] = 1.0f;
                }
                e->velocity.x = v[0] * a;
                e->velocity.y = v[1] * a;
                e->velocity.z = v[2] * b;
                e->turn_target = ((f32 (*)(f32, f32))angle_add)(fast_atan2(v[0], v[1]), 3.1415901f);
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
/* localdecomp:end func_U_003C5948 */
