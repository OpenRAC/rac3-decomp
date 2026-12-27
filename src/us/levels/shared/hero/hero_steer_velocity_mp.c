#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/hero_types.h"
extern f32 hero_flat_length_mp(void *, void *);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);

/* localdecomp:start func_L39_0062A9B8 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x120];
    vu0_v4 pos;
    u8 pad130[0x1A4 - 0x130];
    f32 flat_speed;
    f32 unk_1A8;
    u8 pad1AC[0x216 - 0x1AC];
    u8 wall_hit;
    u8 pad217[0x2DA - 0x217];
    s16 unk_2DA;
    u8 pad2DC[0x3E4 - 0x2DC];
    s16 lockon_strafing;
    u8 pad3E6[0xFB0 - 0x3E6];
    f32 target_speed;
    f32 ground_speed;
    u8 padFB8[0xFC0 - 0xFB8];
    vu0_q move_dir;
    f32 move_yaw;
    u8 padFD4[0x1310 - 0xFD4];
    s32 look_cam_mode;
    u8 pad1314[0x1534 - 0x1314];
    s16 unk_1534;
    u8 pad1536[0x15A0 - 0x1536];
    vu0_q unk_15A0;
    u8 pad15B0[0x19E4 - 0x15B0];
    u8 state;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 gravity_mode;
    u8 pad1A07[0x2534 - 0x1A07];
    s32 unk_2534;
} HeroSteerVelocityHeroMp;

extern u8 hero_value_decode_table_us[];
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_length_xy_us(void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 hero_forward_component_mp(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);

/*
 * Steers the hero's velocity toward the stick's target (move angle and target speed, or the move
 * vector under other gravity) by at most accel a tick, up to 3 times that when turning against it,
 * and updates his current speed.
 */
void hero_steer_velocity_mp_us(HeroSteerVelocityHeroMp *g, f32 a) {
    vu0_v4 v;
    HeroDecayMomentumHeroValueDecodeBuffer buf;
    vu0_v4 v2;
    f32 ang;
    f32 s;
    f32 r1;
    f32 r2;

    switch (g->gravity_mode) {
    case 0:
        ang = g->move_yaw;
        s = g->target_speed;
        {
            u8 *q = &g->unk_19E6;
            u32 dec;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            if ((dec ^ 4) == 0 && g->unk_1534 != 0 && g->wall_hit != 0) {
                s = 0.0833333358f;
            }
        }
        if (g->unk_2DA != 0) {
            {
                u8 *q = &g->state;
                u32 dec;
                if (*q == 0) {
                    dec = 0;
                } else {
                    u32 a;
                    u32 b;
                    s32 n;
                    s32 k;
                    s32 m;
                    s32 i;
                    u8 *d;

                    n = *q;
                    k = ((u32)q - n) & 7;
                    m = n + 1;
                    d = buf.b;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                    }
                    a = buf.w[0] ^ (u32)q;
                    b = buf.w[1] ^ a;
                    buf.w[0] = a;
                    buf.w[1] = b;
                    dec = b;
                }
                if ((dec ^ 0xE) == 0 && 0.0166666675f < s) {
                    s = 0.0166666675f;
                }
            }
        }
        v.x = fast_cos_us(ang) * s;
        v.y = fast_sin_us(ang) * s;
        v.z = g->pos.z;
        s = -(g->pos.x * v.x + g->pos.y * v.y);
        r1 = vec_length_xy_us(&v);
        r2 = vec_length_xy_us(&g->pos);
        if (r1 == 0.0f || r2 == 0.0f) {
            s = 0.0f;
        } else {
            s /= r1;
            s /= r2;
        }
        s += 1.0f;
        s *= 1.5f;
        if (3.0f < s) {
            s = 3.0f;
        }
        if (s < 1.0f) {
            s = 1.0f;
        }
        vec_sub_ab(&v, &v, &g->pos);
        a *= s;
        if (a < vec_length_xy_us(&v)) {
            set_vector_length_xy_us(&v, &v, a);
        }
        vec_add_ab(&g->pos, &g->pos, &v);
        buf.move_vector = g->unk_15A0;
        g->ground_speed = g->unk_1A8 - hero_forward_component_mp(g, &buf);
        if (g->lockon_strafing != 0 ||
            (g->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, g->unk_2534) != 0 && hero_held_item_mp(g) != 10)) {
            {
                u8 *q = &g->state;
                u32 dec;
                if (*q == 0) {
                    dec = 0;
                } else {
                    u32 a;
                    u32 b;
                    s32 n;
                    s32 k;
                    s32 m;
                    s32 i;
                    u8 *d;

                    n = *q;
                    k = ((u32)q - n) & 7;
                    m = n + 1;
                    d = buf.b;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                    }
                    a = buf.w[0] ^ (u32)q;
                    b = buf.w[1] ^ a;
                    buf.w[0] = a;
                    buf.w[1] = b;
                    dec = b;
                }
                if ((dec ^ 0x10) != 0) {
                    g->ground_speed = g->flat_speed;
                }
            }
        }
        break;
    case 1:
    case 2:
        buf.move_vector = g->move_dir;
        s = g->target_speed;
        hero_set_up_component_mp(g, &v, &buf, 0.0f);
        vec_set_length_us(&v, &v, s);
        hero_set_up_component_mp(g, &v2, &g->pos, 0.0f);
        s = -vec3_dot_us(&v2, &v);
        r1 = hero_flat_length_mp(g, &v);
        r2 = hero_flat_length_mp(g, &g->pos);
        if (r1 == 0.0f || r2 == 0.0f) {
            s = 0.0f;
        } else {
            s /= r1;
            s /= r2;
        }
        s += 1.0f;
        s *= 1.5f;
        if (3.0f < s) {
            s = 3.0f;
        }
        if (s < 1.0f) {
            s = 1.0f;
        }
        vec_sub_ab(&v, &v, &g->pos);
        hero_set_up_component_mp(g, &v, &v, 0.0f);
        a *= s;
        if (a < hero_flat_length_mp(g, &v)) {
            hero_set_flat_length_mp(g, &v, &v, a);
        }
        vec_add_ab(&g->pos, &g->pos, &v);
        g->ground_speed = g->unk_1A8;
        if (g->lockon_strafing != 0 ||
            (g->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, g->unk_2534) != 0 && hero_held_item_mp(g) != 10)) {
            {
                u8 *q = &g->state;
                HeroDecayMomentumHeroValueDecodeBuffer buf;
                u32 dec;
                if (*q == 0) {
                    dec = 0;
                } else {
                    u32 a;
                    u32 b;
                    s32 n;
                    s32 k;
                    s32 m;
                    s32 i;
                    u8 *d;

                    n = *q;
                    k = ((u32)q - n) & 7;
                    m = n + 1;
                    d = buf.b;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                    }
                    a = buf.w[0] ^ (u32)q;
                    b = buf.w[1] ^ a;
                    buf.w[0] = a;
                    buf.w[1] = b;
                    dec = b;
                }
                if ((dec ^ 0x10) != 0) {
                    g->ground_speed = g->flat_speed;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_0062A9B8 */
