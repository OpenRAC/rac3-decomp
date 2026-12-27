#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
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
s32 moby_start_hit_reaction_boot_us(struct Moby *obj, KnockbackState *e, f32 *v, s32 mode, s32 idx) {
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
    c = e->unk_24;
    d = e->unk_28;
    a = e->speed;
    b = e->up_speed;
    g = e->unk_2C;
    if (t != 0) {
        e->unk_30 = *t;
        e->unk_34 = *t;
    }
    e->unk_14 = 0;
    ok = 1;
    switch (mode) {
    case 1:
    default:
        ok = 0;
        e->unk_07 = 0xFF;
        break;
    case 2:
        e->unk_07 = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->start_key);
            moby_anim_blend_boot_us(obj, idx, e->start_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->start_key)) {
            moby_anim_blend_boot_us(obj, k, e->start_key, 3);
            obj->anim_time = obj->anim_step;
        } else if (!moby_pick_reaction_sequence(obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->start_key)) {
            if (e->unk_11 != 0xFF) {
                a *= 0.5f;
                b *= 0.5f;
                ee = e->unk_6C;
                f = e->unk_6D;
                moby_anim_blend_boot_us(obj, e->unk_11, e->start_key, 3);
                obj->anim_time = obj->anim_step;
            } else {
                ok = 0;
            }
        }
        break;
    case 3:
        e->unk_07 = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->start_key2);
            moby_anim_blend_boot_us(obj, idx, e->start_key2, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->start_key2)) {
            moby_anim_blend_boot_us(obj, k, e->start_key2, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->start_key2)) {
            moby_anim_blend_boot_us(obj, k, e->start_key2, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->unk_12 != 0xFF) {
            a *= 0.75f;
            b *= 0.75f;
            ee = e->unk_6E;
            f = e->unk_6F;
            moby_anim_blend_boot_us(obj, e->unk_12, e->start_key2, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        break;
    case 6:
        e->unk_07 = 0xFF;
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
        e->unk_07 = 0xFF;
        e->unk_38 |= 1;
        obj->collision = 0;
        obj->mode_flags &= 0xEFFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->start_key3);
            moby_anim_blend_boot_us(obj, k, e->start_key3, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 3, &k, &a, &b, &c, &d, &ee, &f, &g, &e->start_key3)) {
            moby_anim_blend_boot_us(obj, k, e->start_key3, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->unk_16 != 0xFF) {
            ee = e->unk_72;
            f = e->unk_73;
            moby_anim_blend_boot_us(obj, e->unk_16, e->start_key3, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        break;
    case 5:
        e->unk_07 = 0xFF;
        e->unk_38 |= 2;
        obj->collision = 0;
        obj->mode_flags &= 0xEFFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (moby_pick_reaction_sequence(obj, 4, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->anim_time = obj->anim_step;
        } else if (e->unk_17 != 0xFF) {
            a *= 1.5f;
            b *= 1.5f;
            ee = e->unk_72;
            f = e->unk_73;
            moby_anim_blend_boot_us(obj, e->unk_17, 0, 3);
            obj->anim_time = obj->anim_step;
        } else {
            ok = 0;
        }
        e->unk_90 = 0.104719765f;
        e->unk_94 = 0.418879062f;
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
                vec_pack_scaled_bytes(m50, &e->angle);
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
                vec_scale(&e->unk_80, v, a);
                vec_set_length((s32)m40, (s32)m30, -b * s);
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)&e->unk_80));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)m40));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)&e->unk_80) : "j"(x));
                }
            } else {
                steer_reaction_direction(obj, v, v, 5.0f, 0.7853982f, 4.0f);
                if (vec_length_xy(v) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(v, v, 1.0f);
                }
                if (v[2] < 1.0f) {
                    v[2] = 1.0f;
                }
                e->unk_80 = v[0] * a;
                e->unk_84 = v[1] * a;
                e->unk_88 = v[2] * b;
                e->angle = ((f32 (*)(f32, f32))angle_add)(fast_atan2(v[0], v[1]), 3.1415901f);
            }
            if (e->unk_76 != 0 && mode < 4) {
                e->unk_4C = 0.0f;
                e->unk_50 = 0.0f;
                e->unk_54 = -1.0f;
                e->unk_60 = -1.0f;
            } else {
                e->unk_54 = ee;
                e->unk_60 = f;
                e->unk_4C = c;
                e->unk_50 = d;
                e->unk_2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_U_003C5948 */
