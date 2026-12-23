#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_start_hit_reaction.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3C4D90.c's earlier functions (tools/port_from_us.py) */
extern s32 moby_class_is_500_to_540(s16);
extern u32 moby_table_start[];
extern u32 D_001DA4A4[];
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 rand_range(f32, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
typedef int u128_3BF838 __attribute__((mode(TI)));
typedef struct { u128_3BF838 r[4]; } MovingCollisionMatrix;
extern void matrix_from_angles();
extern void matrix_transpose_rotation();
extern void mat4_multiply();
extern void matrix_to_angles();
extern s32 vector_to_packed_chars(f32 *);
typedef struct { u8 pad[0x40]; } MobySpaceMatrix;
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFBA8;
typedef int Q_3BFBA8 __attribute__((mode(TI)));
extern f32 gravity_axis_point;
extern void vec_scale(f32 *, void *, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFC18;
typedef int Q_3BFC18 __attribute__((mode(TI)));
extern s32 gravity_is_local_003C5538;
extern s32 gravity_is_cylinder;
typedef struct { u8 p0[0xB0]; V4_3BFC18 v; } HeroGravityView;
extern HeroGravityView hero;
extern void vec_scale(f32 *, void *, f32);
extern void gravity_dir_around_axis(void *, void *, s32);
extern void gravity_direction(void *);
extern s32 gravity_is_local[];
extern void gravity_direction_003C5630();
extern void vec_set_length(s32, s32, f32);
extern void offset_down_gravity(void *);
extern void vec_scale(f32 *, void *, f32);
extern void matrix_align_up(s32, f32 *, s32);
extern void vec3_cross(f32 *, f32 *, s32);
extern void front_mat3_from_quat(f32 *, f32 *);
extern void matrix_multiply(s32, f32 *, s32);
extern void copy_memory_aligned(s32, f32 *, s32);

typedef int Q_3BFEF0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BFEF0;
typedef struct { f32 m[4][4]; s32 c[4]; f32 uv[8]; long gs[4]; } CameraQuadPacket;
extern V_3BFEF0 camera_eye_position;
extern f32 camera_quad_corners[2];
extern void vec4_transform();
extern void fx_quad_draw();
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
extern s32 gravity_is_local_003C5A98;
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 vec_moby_space_z(s32, s32, s32);
extern s32 moby_pick_reaction_sequence();
extern void moby_get_reaction_values();
extern f32 fast_atan2(f32, f32);
extern void angle_add(f32, f32);
extern void set_vector_length_xy(void);
typedef struct { f32 x, y, z, w; } V4_3C0188;
typedef int Q_3C0188 __attribute__((mode(TI)));
/* localdecomp:start func_003C5A98 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);



/* Starts a moby's knockback reaction of the given kind: picks an animation and its speeds from
   the class data (or the fallbacks in knock), blends to it, and computes the launch velocity
   from the hit direction, under either gravity type. Returns 0 if no animation fits. */
s32 moby_start_hit_reaction(KnockbackMoby *moby, KnockbackState *knock, f32 *hit_dir, s32 kind, s32 seq) {
    u8 cc[2];
    f32 m30[4] __attribute__((aligned(16)));
    f32 m40[4] __attribute__((aligned(16)));
    f32 m50[4] __attribute__((aligned(16)));
    f32 speed;
    f32 up_speed;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 picked_seq;
    s32 have_anim;
    f32 *t;

    t = moby->f68->f1C;
    if (seq != -1) {
        picked_seq = seq;
    }
    c = knock->f24;
    d = knock->f28;
    speed = knock->f1C;
    up_speed = knock->f20;
    g = knock->f2C;
    if (t != 0) {
        knock->f30 = *t;
        knock->f34 = *t;
    }
    knock->f14 = 0;
    have_anim = 1;
    switch (kind) {
    case 1:
    default:
        have_anim = 0;
        knock->f7 = 0xFF;
        break;
    case 2:
        knock->f7 = 0xFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f78);
            moby_anim_blend(moby, seq, knock->f78, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 0, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f78)) {
            moby_anim_blend(moby, picked_seq, knock->f78, 2);
            moby->f44 = moby->f4C;
        } else if (!moby_pick_reaction_sequence((void *)moby, 1, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f78)) {
            if (knock->f11 != 0xFF) {
                speed *= 0.5f;
                up_speed *= 0.5f;
                ee = knock->f6C;
                f = knock->f6D;
                moby_anim_blend(moby, knock->f11, knock->f78, 2);
                moby->f44 = moby->f4C;
            } else {
                have_anim = 0;
            }
        }
        break;
    case 3:
        knock->f7 = 0xFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f79);
            moby_anim_blend(moby, seq, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 1, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f79)) {
            moby_anim_blend(moby, picked_seq, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 0, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f79)) {
            moby_anim_blend(moby, picked_seq, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else if (knock->f12 != 0xFF) {
            speed *= 0.75f;
            up_speed *= 0.75f;
            ee = knock->f6E;
            f = knock->f6F;
            moby_anim_blend(moby, knock->f12, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        break;
    case 6:
        knock->f7 = 0xFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0]);
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 5, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0])) {
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        break;
    case 4:
        knock->f7 = 0xFF;
        knock->f38 |= 1;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f7A);
            moby_anim_blend(moby, picked_seq, knock->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 3, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f7A)) {
            moby_anim_blend(moby, picked_seq, knock->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (knock->f16 != 0xFF) {
            ee = knock->f72;
            f = knock->f73;
            moby_anim_blend(moby, knock->f16, knock->f7A, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        break;
    case 5:
        knock->f7 = 0xFF;
        knock->f38 |= 2;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 4, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else if (knock->f17 != 0xFF) {
            speed *= 1.5f;
            up_speed *= 1.5f;
            ee = knock->f72;
            f = knock->f73;
            moby_anim_blend(moby, knock->f17, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        knock->f90 = 0.125663713f;
        knock->f94 = 0.50265485f;
        break;
    }
    moby_hit_flash_start_front(moby, knock);
    if (have_anim) {
        if (kind != 1) {
            if (gravity_is_local_003C5A98 != 0) {
                f32 s = vec_moby_space_z((s32)moby, (s32)hit_dir, 0);
                if (s < 1.0f) s = 1.0f;
                gravity_direction_003C5630((u8 *)moby + 0x10, m30, 0);
                vec_set_length((s32)m50, (s32)hit_dir, -1.0f);
                vec_pack_scaled_bytes(m50, &knock->f64);
                {
                    f32 t = vec3_dot(m30, hit_dir);
                    vec_set_length((s32)m40, (s32)m30, t);
                }
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C0188 *)hit_dir));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C0188 *)m40));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C0188 *)hit_dir) : "j"(x));
                }
                if (vec_length((s32)hit_dir) < 1.0f) {
                    vec_set_length((s32)hit_dir, (s32)hit_dir, 1.0f);
                }
                vec_scale(&knock->f80, hit_dir, speed);
                vec_set_length((s32)m40, (s32)m30, -up_speed * s);
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C0188 *)&knock->f80));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C0188 *)m40));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C0188 *)&knock->f80) : "j"(x));
                }
            } else {
                steer_reaction_direction(moby, hit_dir, hit_dir, 5.0f, 0.7853982f, 4.0f);
                if (vec_length_xy(hit_dir) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(hit_dir, hit_dir, 1.0f);
                }
                if (hit_dir[2] < 1.0f) {
                    hit_dir[2] = 1.0f;
                }
                knock->f80 = hit_dir[0] * speed;
                knock->f84 = hit_dir[1] * speed;
                knock->f88 = hit_dir[2] * up_speed;
                knock->f64 = ((f32 (*)(f32, f32))angle_add)(fast_atan2(hit_dir[0], hit_dir[1]), 3.1415901f);
            }
            if (knock->f76 != 0 && kind < 4) {
                knock->f4C = 0.0f;
                knock->f50 = 0.0f;
                knock->f54 = -1.0f;
                knock->f60 = -1.0f;
            } else {
                knock->f54 = ee;
                knock->f60 = f;
                knock->f4C = c;
                knock->f50 = d;
                knock->f2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C5A98 */
