#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003C5A98 (src/boot_elf/text/3C5A98.c): func_003C3DC8's last argument 2 -> 3; 2pi/50, 8pi/50 -> 2pi/60, 8pi/60 */
/* localdecomp:start func_U_003C5948 */
typedef struct {
    u8 p0[7]; u8 f7; u8 p8[9]; u8 f11; u8 f12; u8 p13; u8 f14; u8 p15; u8 f16; u8 f17; u8 p18[4];
    f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34; u16 f38; u8 p3A[0x12];
    f32 f4C; f32 f50; f32 f54; u8 p58[8]; f32 f60; f32 f64; u8 p68[4]; s8 f6C; s8 f6D; s8 f6E; s8 f6F;
    u8 p70[2]; s8 f72; s8 f73; u8 p74[2]; u8 f76; u8 p77; u8 f78; u8 f79; u8 f7A; u8 p7B[5];
    f32 f80; f32 f84; f32 f88; u8 p8C[4]; f32 f90; f32 f94;
} KnockbackState;
typedef struct { u8 p0[0x1C]; f32 *f1C; } KnockbackMobyData;
typedef struct {
    u8 p0[0x34]; u16 f34; u8 p36[0xE]; f32 f44; u8 p48[4]; f32 f4C; u8 p50[0x18]; KnockbackMobyData *f68; u8 p6C[0x2C]; s32 f98;
} KnockbackMoby;
typedef struct { f32 x, y, z, w; } V4_3C5948;
typedef int Q_3C5948 __attribute__((mode(TI)));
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

s32 moby_start_hit_reaction_boot_us(KnockbackMoby *obj, KnockbackState *e, f32 *v, s32 mode, s32 idx) {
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

    t = obj->f68->f1C;
    if (idx != -1) {
        k = idx;
    }
    c = e->f24;
    d = e->f28;
    a = e->f1C;
    b = e->f20;
    g = e->f2C;
    if (t != 0) {
        e->f30 = *t;
        e->f34 = *t;
    }
    e->f14 = 0;
    ok = 1;
    switch (mode) {
    case 1:
    default:
        ok = 0;
        e->f7 = 0xFF;
        break;
    case 2:
        e->f7 = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->f78);
            moby_anim_blend_boot_us(obj, idx, e->f78, 3);
            obj->f44 = obj->f4C;
        } else if (moby_pick_reaction_sequence((void *)obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f78)) {
            moby_anim_blend_boot_us(obj, k, e->f78, 3);
            obj->f44 = obj->f4C;
        } else if (!moby_pick_reaction_sequence((void *)obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f78)) {
            if (e->f11 != 0xFF) {
                a *= 0.5f;
                b *= 0.5f;
                ee = e->f6C;
                f = e->f6D;
                moby_anim_blend_boot_us(obj, e->f11, e->f78, 3);
                obj->f44 = obj->f4C;
            } else {
                ok = 0;
            }
        }
        break;
    case 3:
        e->f7 = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->f79);
            moby_anim_blend_boot_us(obj, idx, e->f79, 3);
            obj->f44 = obj->f4C;
        } else if (moby_pick_reaction_sequence((void *)obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f79)) {
            moby_anim_blend_boot_us(obj, k, e->f79, 3);
            obj->f44 = obj->f4C;
        } else if (moby_pick_reaction_sequence((void *)obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f79)) {
            moby_anim_blend_boot_us(obj, k, e->f79, 3);
            obj->f44 = obj->f4C;
        } else if (e->f12 != 0xFF) {
            a *= 0.75f;
            b *= 0.75f;
            ee = e->f6E;
            f = e->f6F;
            moby_anim_blend_boot_us(obj, e->f12, e->f79, 3);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        break;
    case 6:
        e->f7 = 0xFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[0]);
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->f44 = obj->f4C;
        } else if (moby_pick_reaction_sequence((void *)obj, 5, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[0])) {
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        break;
    case 4:
        e->f7 = 0xFF;
        e->f38 |= 1;
        obj->f98 = 0;
        obj->f34 &= 0xEFFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->f7A);
            moby_anim_blend_boot_us(obj, k, e->f7A, 3);
            obj->f44 = obj->f4C;
        } else if (moby_pick_reaction_sequence((void *)obj, 3, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f7A)) {
            moby_anim_blend_boot_us(obj, k, e->f7A, 3);
            obj->f44 = obj->f4C;
        } else if (e->f16 != 0xFF) {
            ee = e->f72;
            f = e->f73;
            moby_anim_blend_boot_us(obj, e->f16, e->f7A, 3);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        break;
    case 5:
        e->f7 = 0xFF;
        e->f38 |= 2;
        obj->f98 = 0;
        obj->f34 &= 0xEFFF;
        if (idx != -1) {
            moby_get_reaction_values_boot_us(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->f44 = obj->f4C;
        } else if (moby_pick_reaction_sequence((void *)obj, 4, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend_boot_us(obj, k, 0, 3);
            obj->f44 = obj->f4C;
        } else if (e->f17 != 0xFF) {
            a *= 1.5f;
            b *= 1.5f;
            ee = e->f72;
            f = e->f73;
            moby_anim_blend_boot_us(obj, e->f17, 0, 3);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        e->f90 = 0.104719765f;
        e->f94 = 0.418879062f;
        break;
    }
    moby_hit_flash_start_us(obj, e);
    if (ok) {
        if (mode != 1) {
            if (D_U_001D5BEC != 0) {
                f32 s = vec_moby_space_z((s32)obj, (s32)v, 0);
                if (s < 1.0f) s = 1.0f;
                gravity_direction((u8 *)obj + 0x10, m30, 0);
                vec_set_length((s32)m50, (s32)v, -1.0f);
                vec_pack_scaled_bytes(m50, &e->f64);
                {
                    f32 t = vec3_dot(m30, v);
                    vec_set_length((s32)m40, (s32)m30, t);
                }
                {
                    Q_3C5948 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C5948 *)v));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C5948 *)m40));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C5948 *)v) : "j"(x));
                }
                if (vec_length((s32)v) < 1.0f) {
                    vec_set_length((s32)v, (s32)v, 1.0f);
                }
                vec_scale(&e->f80, v, a);
                vec_set_length((s32)m40, (s32)m30, -b * s);
                {
                    Q_3C5948 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C5948 *)&e->f80));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C5948 *)m40));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C5948 *)&e->f80) : "j"(x));
                }
            } else {
                steer_reaction_direction(obj, v, v, 5.0f, 0.7853982f, 4.0f);
                if (vec_length_xy(v) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(v, v, 1.0f);
                }
                if (v[2] < 1.0f) {
                    v[2] = 1.0f;
                }
                e->f80 = v[0] * a;
                e->f84 = v[1] * a;
                e->f88 = v[2] * b;
                e->f64 = ((f32 (*)(f32, f32))angle_add)(fast_atan2(v[0], v[1]), 3.1415901f);
            }
            if (e->f76 != 0 && mode < 4) {
                e->f4C = 0.0f;
                e->f50 = 0.0f;
                e->f54 = -1.0f;
                e->f60 = -1.0f;
            } else {
                e->f54 = ee;
                e->f60 = f;
                e->f4C = c;
                e->f50 = d;
                e->f2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_U_003C5948 */
