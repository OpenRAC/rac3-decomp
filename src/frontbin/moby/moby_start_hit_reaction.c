#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_start_hit_reaction.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern f32 vec_moby_space_z(s32 a, s32 b, s32 c);
/* --- end of declarations from other files --- */

typedef int Q_3BFEF0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BFEF0;
typedef struct { f32 m[4][4]; s32 c[4]; f32 uv[8]; long gs[4]; } CameraQuadPacket;
extern V_3BFEF0 front_published_camera;
extern f32 fx_billboard_corners[2];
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
extern s32 front_special_gravity;
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_length_xy(f32 *);
extern s32 moby_pick_reaction_sequence();
extern void moby_get_reaction_values();
extern f32 fast_atan2(f32, f32);
extern void set_vector_length_xy(void);
typedef struct { f32 x, y, z, w; } KnockbackVector;
typedef int Q_3C0188 __attribute__((mode(TI)));
/* localdecomp:start func_003C56E0 */
/* the copy of func_003C5A98 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vec_set_length(s32, s32, f32) __asm__("func_0038CF68");
extern f32 vec_length(s32) __asm__("func_0038CEA8");
extern void vec_scale(f32 *, void *, f32) __asm__("func_0038CE20");



/* Starts a moby's reaction to a hit of the given kind: picks an animation sequence (the one
   given, a random one of that kind, or the record's default), blends to it, and sets the
   knock-back velocity and facing from direction. Returns 1 if a reaction was started. Same code
   as func_003C5A98. */
s32 moby_start_hit_reaction(KnockbackMoby *moby, KnockbackState *reaction, f32 *direction, s32 kind, s32 sequence) {
    u8 cc[2];
    f32 down[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 reversed[4] __attribute__((aligned(16)));
    f32 speed;
    f32 up_speed;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 chosen_sequence;
    s32 started;
    f32 *t;

    t = moby->f68->f1C;
    if (sequence != -1) {
        chosen_sequence = sequence;
    }
    c = reaction->f24;
    d = reaction->f28;
    speed = reaction->f1C;
    up_speed = reaction->f20;
    g = reaction->f2C;
    if (t != 0) {
        reaction->f30 = *t;
        reaction->f34 = *t;
    }
    reaction->f14 = 0;
    started = 1;
    switch (kind) {
    case 1:
    default:
        started = 0;
        reaction->f7 = 0xFF;
        break;
    case 2:
        reaction->f7 = 0xFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f78);
            moby_anim_blend(moby, sequence, reaction->f78, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 0, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f78)) {
            moby_anim_blend(moby, chosen_sequence, reaction->f78, 2);
            moby->f44 = moby->f4C;
        } else if (!moby_pick_reaction_sequence((void *)moby, 1, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f78)) {
            if (reaction->f11 != 0xFF) {
                speed *= 0.5f;
                up_speed *= 0.5f;
                ee = reaction->f6C;
                f = reaction->f6D;
                moby_anim_blend(moby, reaction->f11, reaction->f78, 2);
                moby->f44 = moby->f4C;
            } else {
                started = 0;
            }
        }
        break;
    case 3:
        reaction->f7 = 0xFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f79);
            moby_anim_blend(moby, sequence, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 1, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f79)) {
            moby_anim_blend(moby, chosen_sequence, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 0, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f79)) {
            moby_anim_blend(moby, chosen_sequence, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else if (reaction->f12 != 0xFF) {
            speed *= 0.75f;
            up_speed *= 0.75f;
            ee = reaction->f6E;
            f = reaction->f6F;
            moby_anim_blend(moby, reaction->f12, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        break;
    case 6:
        reaction->f7 = 0xFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0]);
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 5, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0])) {
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        break;
    case 4:
        reaction->f7 = 0xFF;
        reaction->f38 |= 1;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f7A);
            moby_anim_blend(moby, chosen_sequence, reaction->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 3, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f7A)) {
            moby_anim_blend(moby, chosen_sequence, reaction->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (reaction->f16 != 0xFF) {
            ee = reaction->f72;
            f = reaction->f73;
            moby_anim_blend(moby, reaction->f16, reaction->f7A, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        break;
    case 5:
        reaction->f7 = 0xFF;
        reaction->f38 |= 2;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else if (moby_pick_reaction_sequence((void *)moby, 4, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else if (reaction->f17 != 0xFF) {
            speed *= 1.5f;
            up_speed *= 1.5f;
            ee = reaction->f72;
            f = reaction->f73;
            moby_anim_blend(moby, reaction->f17, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        reaction->f90 = 0.125663713f;
        reaction->f94 = 0.50265485f;
        break;
    }
    moby_hit_flash_start_front(moby, reaction);
    if (started) {
        if (kind != 1) {
            if (front_special_gravity != 0) {
                f32 s = vec_moby_space_z((s32)moby, (s32)direction, 0);
                if (s < 1.0f) s = 1.0f;
                func_003C5180_003C56E0((u8 *)moby + 0x10, down, 0);
                vec_set_length((s32)reversed, (s32)direction, -1.0f);
                vec_pack_scaled_bytes(reversed, &reaction->f64);
                {
                    f32 t = vec3_dot(down, direction);
                    vec_set_length((s32)offset, (s32)down, t);
                }
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(KnockbackVector *)direction));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(KnockbackVector *)offset));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(KnockbackVector *)direction) : "j"(x));
                }
                if (vec_length((s32)direction) < 1.0f) {
                    vec_set_length((s32)direction, (s32)direction, 1.0f);
                }
                vec_scale(&reaction->f80, direction, speed);
                vec_set_length((s32)offset, (s32)down, -up_speed * s);
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(KnockbackVector *)&reaction->f80));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(KnockbackVector *)offset));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(KnockbackVector *)&reaction->f80) : "j"(x));
                }
            } else {
                steer_reaction_direction(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
                if (vec_length_xy(direction) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(direction, direction, 1.0f);
                }
                if (direction[2] < 1.0f) {
                    direction[2] = 1.0f;
                }
                reaction->f80 = direction[0] * speed;
                reaction->f84 = direction[1] * speed;
                reaction->f88 = direction[2] * up_speed;
                reaction->f64 = angle_add(fast_atan2(direction[0], direction[1]), 3.1415901f);
            }
            if (reaction->f76 != 0 && kind < 4) {
                reaction->f4C = 0.0f;
                reaction->f50 = 0.0f;
                reaction->f54 = -1.0f;
                reaction->f60 = -1.0f;
            } else {
                reaction->f54 = ee;
                reaction->f60 = f;
                reaction->f4C = c;
                reaction->f50 = d;
                reaction->f2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C56E0 */
