#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} HeroStateMoveVec4;
extern u8 hero_value_decode_table_us[];
#include "vu0.h"
#include "structs/hero_types.h"
extern void hero_set_up_component_mp(HeroWallGravityView *, HeroStateMoveVec4 *, HeroStateMoveVec4 *, f32);
extern void approach_float_us(f32 *, f32, f32);

/* localdecomp:start func_L39_0062C710 */
#include "vu0.h"

typedef int q_0062EF58 __attribute__((mode(TI)));

typedef union HeroStateMoveHeroValueDecodeBuffer {
    q_0062EF58 q;
    u8 b[8];
    u32 w[2];
    f32 f[4];
} HeroStateMoveHeroValueDecodeBuffer;

typedef union V_0062EF58 {
    q_0062EF58 q;
    f32 f[4];
} V_0062EF58;

typedef struct HeroStateMoveHeroMp {
    u8 pad0[0x20];
    u8 unk_20[0x20];
    u8 unk_40[0x78];
    f32 unk_B8;
    u8 padBC[0x120 - 0xBC];
    HeroStateMoveVec4 unk_120;
    u8 pad130[0x190 - 0x130];
    q_0062EF58 unk_190;
    u8 pad1A0[4];
    f32 unk_1A4;
    u8 pad1A8[0x2D8 - 0x1A8];
    s16 unk_2D8;
    s16 unk_2DA;
    u8 pad2DC[0x2F0 - 0x2DC];
    s32 state_timer;
    u8 pad2F4[0x3D0 - 0x2F4];
    q_0062EF58 unk_3D0;
    u8 pad3E0[4];
    s16 unk_3E4;
    u8 pad3E6[2];
    f32 unk_3E8;
    u8 pad3EC[0x628 - 0x3EC];
    f32 unk_628;
    u8 pad62C[0xFB0 - 0x62C];
    f32 target_speed;
    f32 speed;
    u8 padFB8[0xFC0 - 0xFB8];
    V_0062EF58 stick_direction;
    f32 heading;
    u8 unk_FD4[4];
    f32 unk_FD8;
    u8 padFDC[0x1310 - 0xFDC];
    s32 unk_1310;
    u8 pad1314[0x1464 - 0x1314];
    f32 unk_1464;
    u8 pad1468[0x1480 - 0x1468];
    HeroStateMoveVec4 unk_1480;
    q_0062EF58 unk_1490;
    u8 pad14A0[4];
    f32 unk_14A4;
    u8 pad14A8[0x14AE - 0x14A8];
    u8 unk_14AE;
    u8 pad14AF[0x14BE - 0x14AF];
    s16 unk_14BE;
    u8 pad14C0[0x14CC - 0x14C0];
    f32 unk_14CC;
    f32 unk_14D0;
    f32 unk_14D4;
    u8 pad14D8[0x14E4 - 0x14D8];
    s32 unk_14E4;
    f32 unk_14E8;
    f32 unk_14EC;
    u8 pad14F0[0x1500 - 0x14F0];
    V_0062EF58 unk_1500;
    u8 pad1510[0x1530 - 0x1510];
    f32 unk_1530;
    s16 unk_1534;
    u8 pad1536[0x153D - 0x1536];
    u8 unk_153D;
    u8 pad153E[0x15A0 - 0x153E];
    q_0062EF58 unk_15A0;
    u8 pad15B0[0x15C4 - 0x15B0];
    f32 unk_15C4;
    u8 pad15C8[0x19E4 - 0x15C8];
    u8 state_handle;
    u8 pad19E5;
    u8 state_type_handle;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 gravity_mode;
    u8 pad1A07[0x23B8 - 0x1A07];
    f32 unk_23B8;
    u8 pad23BC[4];
    q_0062EF58 unk_23C0;
    u8 pad23D0[0x2468 - 0x23D0];
    f32 stick_amount;
    u8 pad246C[0x2534 - 0x246C];
    s32 unk_2534;
} HeroStateMoveHeroMp;

extern f32 D_L39_00246190;
extern void func_L31_004F0040_0062C710(void *, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_steer_velocity_mp_us(void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern void hero_face_camera_mp_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_between_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub_us(f32, f32);
extern void hero_rotate_about_center_mp(void *, f32, f32, f32);
extern f32 hero_flat_length_mp(void *, void *);

/* Updates the multiplayer hero's movement over the ground plane for the current state: target and
   current speed, heading, turning and velocity. Each state value picks its own branch; the
   remaining states steer by the stick and pass an acceleration rate to `hero_steer_velocity_mp`.
   */
void hero_state_move_mp_us(HeroStateMoveHeroMp *s) {
    HeroStateMoveHeroValueDecodeBuffer buf;
    HeroStateMoveHeroValueDecodeBuffer buf2;
    f32 t;
    f32 len;
    f32 r;

    if (((({
            u8 *q = &s->state_handle;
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
            dec;
        }) ^ 0xA) == 0)) {
        func_L31_004F0040_0062C710(s, 0.7f, 0.0f);
        s->unk_190 = s->unk_15A0;
        s->speed = s->unk_1A4;
    } else if (((({
            u8 *q = &s->state_handle;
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
            dec;
        }) ^ 0x10) == 0)) {
        if (s->state_timer >= 0x37) {
            ((f32 (*)(f32 *, f32, f32))approach_float_us)(&s->unk_1530, 0.0069444444961845875f, 0.0019444444915279746f);
        }
        if (s->state_timer < 0x37) {
            s->target_speed = s->unk_1464;
        } else {
            s->target_speed = 0.05833333730697632f;
        }
        hero_approach_speed_mp(s, 0.012222222983837128f, 0.012500000186264515f);
        hero_set_flat_length_mp(s, &s->unk_120, &s->unk_120, 0.0f);
        hero_add_forward_mp(s, &s->unk_120, &s->unk_120, s->speed);
    } else if (((({
            u8 *q = &s->state_handle;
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
            dec;
        }) ^ 0x1B) == 0)) {
        f32 x;

        if (s->state_timer >= 0x29) {
            hero_turn_towards_mp_us(s, 0, 0.03999999910593033f, 0.20000000298023224f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME);
            hero_steer_velocity_mp_us(s, 0.0055555556900799274f);
        }
        x = s->unk_628;
        if (13.0f <= x && x <= 30.0f) {
            if (27.0f < x) {
                ((f32 (*)(f32 *, f32, f32))approach_float_us)(&s->unk_14CC, 0.0f, 0.002222222276031971f);
            } else {
                ((f32 (*)(f32 *, f32, f32))approach_float_us)(&s->unk_14CC, 0.03333333507180214f, 0.002222222276031971f);
            }
        }
        buf.f[0] = s->unk_14CC;
        buf.f[1] = 0.0f;
        buf.f[2] = vec3_dot_us(&s->unk_120, s->unk_40);
        vec_rotate_by_matrix_us(&s->unk_120, &buf, s->unk_20);
    } else if (((({
            u8 *q = &s->state_handle;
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
            dec;
        }) ^ 0xB) == 0)) {
        if ((s->unk_3E4 != 0 ||
             (s->unk_1310 == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
              hero_held_item_mp(s) != 10)) &&
            ((({
                    u8 *q = &s->state_handle;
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
                    dec;
                }) ^ 0x10) != 0)) {
            hero_face_camera_mp_us(s);
        } else {
            s->heading = s->unk_14D4;
            s->stick_direction.q = s->unk_1490;
            hero_turn_towards_mp_us(s, 0, 0.03999999910593033f, 0.20000000298023224f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        }
        if (s->unk_14E4 != 3) {
            s->speed = s->unk_14E8;
        } else {
            s->speed = 0.0f;
        }
        if (s->unk_153D != 0) {
            f32 r = s->stick_amount * 0.0833333358168602f;
            if (r < 0.03333333507180214f) {
                r = 0.03333333507180214f;
            }
            ((f32 (*)(f32 *, f32, f32))approach_float_us)(&s->unk_14EC, r, 0.010277777910232544f);
            s->speed = s->unk_1A4;
        } else if (s->unk_14AE != 0 && s->unk_14BE < 12) {
            ((f32 (*)(f32 *, f32, f32))approach_float_us)(&s->unk_14EC, 0.0f, 0.002222222276031971f);
        } else {
            ((f32 (*)(f32 *, f32, f32))approach_float_us)(&s->unk_14EC, 0.07000000029802322f, 0.002222222276031971f);
        }
        if (s->gravity_mode == 0) {
            s->unk_120.f[0] = fast_cos_us(s->unk_14D0) * s->unk_14EC;
            s->unk_120.f[1] = fast_sin_us(s->unk_14D0) * s->unk_14EC;
        } else {
            hero_set_flat_length_mp(s, &buf, &s->unk_1480, s->unk_14EC);
            hero_set_up_component_mp((HeroWallGravityView *)s, (HeroStateMoveVec4 *)&buf, (HeroStateMoveVec4 *)&buf, 0.0f);
            hero_set_flat_length_mp(s, &s->unk_120, &s->unk_120, 0.0f);
            vec_add_ab(&s->unk_120, &s->unk_120, &buf);
        }
        if (s->gravity_mode == 0 && s->unk_153D == 0) {
            f32 k = s->unk_14E8 * fast_sin_us(angle_between_us(s->unk_14D4, s->unk_14D0));
            s->unk_120.f[0] += fast_cos_us(s->unk_14D4) * k;
            s->unk_120.f[1] += fast_sin_us(s->unk_14D4) * k;
        }
        func_L31_004F0040_0062C710(s, 0.7f, 0.0f);
        s->unk_190 = s->unk_15A0;
    } else if (((({
            u8 *q = &s->state_handle;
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
            dec;
        }) ^ 0x11) == 0)) {
        V_0062EF58 *dir = &s->stick_direction;

        s->heading = s->unk_1500.f[3];
        dir->q = s->unk_1500.q;
        if (s->state_timer >= 10) {
            hero_turn_towards_mp_us(s, -1, 0.041999999433755875f, 0.20000000298023224f, DEG_TO_RAD(680.0f) * NTSC_FRAME_TIME);
        }
        if (s->state_timer >= 9) {
            if (s->unk_2D8 == 0) {
                s->unk_120.f[0] = fast_cos_us(s->heading) * 0.08166667073965073f;
                s->unk_120.f[1] = fast_sin_us(s->heading) * 0.08166667073965073f;
            } else {
                hero_set_flat_length_mp(s, &s->unk_120, &s->unk_120, 0.0f);
                vec_set_length_us(&buf, dir, 0.08166667073965073f);
                vec_add_ab(&s->unk_120, &s->unk_120, &buf);
            }
        }
        s->speed = s->unk_1A4;
    } else if (((({
            u8 *q = &s->state_handle;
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
            dec;
        }) ^ 0x83) == 0)) {
        if (s->unk_1310 != 0) {
            s->heading = s->unk_23B8;
        }
        hero_turn_towards_mp_us(s, 0, 0.03999999910593033f, 0.20000000298023224f, s->unk_14A4);
        s->speed = 0.0f;
    } else {
        if (((({
                u8 *q = &s->state_handle;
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
                dec;
            }) ^ 0x2C) == 0)) {
            f32 yaw;

            t = s->unk_B8;
            s->unk_FD8 = angle_spring(&t, s->heading, s->unk_FD4, 0.017999999225139618f, 0.20000000298023224f, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME, 0);
            yaw = angle_sub_us(t, s->unk_B8);
            hero_rotate_about_center_mp(s, 0.0f, 0.0f, yaw);
        } else {
            f32 sf;

            buf.q = s->stick_direction.q;
            sf = s->heading;
            if ((s->unk_3E4 != 0 ||
                 (s->unk_1310 == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
                  hero_held_item_mp(s) != 10)) &&
                ((({
                        u8 *q = &s->state_handle;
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
                            d = buf2.b;
                            for (i = 0; i < 40; i += 5) {
                                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                            }
                            a = buf2.w[0] ^ (u32)q;
                            b = buf2.w[1] ^ a;
                            buf2.w[0] = a;
                            buf2.w[1] = b;
                            dec = b;
                        }
                        dec;
                    }) ^ 0x10) != 0)) {
                s->heading = s->unk_23B8;
                s->stick_direction.q = s->unk_23C0;
            }
            hero_turn_towards_mp_us(s, 0, 0.03999999910593033f, 0.20000000298023224f, s->unk_14A4);
            if ((s->unk_3E4 != 0 ||
                 (s->unk_1310 == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
                  hero_held_item_mp(s) != 10)) &&
                ((({
                        u8 *q = &s->state_handle;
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
                            d = buf2.b;
                            for (i = 0; i < 40; i += 5) {
                                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                            }
                            a = buf2.w[0] ^ (u32)q;
                            b = buf2.w[1] ^ a;
                            buf2.w[0] = a;
                            buf2.w[1] = b;
                            dec = b;
                        }
                        dec;
                    }) ^ 0x10) != 0)) {
                s->unk_3E8 = sf;
                s->unk_3D0 = buf.q;
                s->heading = sf;
                s->stick_direction.q = buf.q;
            }
        }
        func_L31_004F0040_0062C710(s, 0.7f, 0.0f);
        s->unk_190 = s->unk_15A0;
        r = 0.0055555556900799274f;
        if (s->target_speed < D_L39_00246190 * NTSC_FRAME_TIME * 0.2f) {
            if (((({
                    u8 *q = &s->state_type_handle;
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
                    dec;
                }) ^ 2) == 0)) {
                f32 rate = s->unk_15C4;

                len = hero_flat_length_mp(s, &s->unk_120);
                ((f32 (*)(f32 *, f32, f32))approach_float_us)(&len, 0.0f, rate);
                hero_set_flat_length_mp(s, &s->unk_120, &s->unk_120, len);
                return;
            }
            if (s->unk_2DA != 0) {
                r = 0.003055555745959282f;
            } else if (s->unk_1534 != 0) {
                r = 0.0005555555690079927f;
            } else {
                r = 0.002222222276031971f;
            }
        }
        hero_steer_velocity_mp_us(s, r);
    }
}
/* localdecomp:end func_L39_0062C710 */
