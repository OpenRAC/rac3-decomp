#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} S_0062F240;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} S_62FD10;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern s32 hero_pad_button_for_mp(s32, s32);

/* localdecomp:start func_L39_0062E930 */
#include "vu0.h"

typedef union Buf_0062E930 {
    u8 b[8];
    u32 w[2];
    u128_t q;
} Buf_0062E930;

typedef struct HeroSpeedCurveSegment {
    f32 f0;
    f32 f4;
    s32 n;
    s32 pad;
} HeroSpeedCurveSegment;

typedef struct HeroSpeedCurve {
    s32 start;
    s32 end;
    u8 pad8[0xC];
    HeroSpeedCurveSegment *arr;
    s32 idx;
    s32 cnt;
    f32 val;
} HeroSpeedCurve;

typedef struct HeroPad {
    u8 pad0[0x1A0];
    u32 w1A0;
} HeroPad;

typedef struct S_0062E930 {
    u8 pad0[0xA0];
    Vec4 position;
    u8 padB0[0x120 - 0xB0];
    Vec4 velocity;
    u8 pad130[0x2F0 - 0x130];
    s32 state_timer;
    u8 pad2F4[0x1440 - 0x2F4];
    HeroSpeedCurve seq;
    u8 pad1464[0x1470 - 0x1464];
    Vec4 start_position;
    u8 pad1480[0x14AC - 0x1480];
    u8 b14AC;
    u8 b14AD;
    u8 pad14AE[2];
    f32 max_fall_speed;
    u8 pad14B4[4];
    f32 jump_height;
    s16 takeoff_frame;
    u8 pad14BE[2];
    f32 pending_up_speed;
    f32 applied_up_speed;
    u8 pad14C8[0x1518 - 0x14C8];
    f32 jump_height_min;
    f32 jump_height_max;
    u8 pad1520[0x1528 - 0x1520];
    s16 jump_hold_frames;
    u8 pad152A[0x1530 - 0x152A];
    f32 gravity;
    u8 pad1534[0x19E4 - 0x1534];
    u8 state_handle;
    u8 pad19E5[0x2534 - 0x19E5];
    HeroPad *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 s2544;
} S_0062E930;

extern u8 hero_value_decode_table[];
extern s32 hero_pad_button_for_mp(s32, s32);
extern void hero_set_up_component_mp(S_62FD10 *, Vec4 *, Vec4 *, f32);
extern void hero_apply_gravity_mp(void *, Vec4 *, Vec4 *, f32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern void hero_add_up_mp(void *, Vec4 *, Vec4 *, f32);
extern void approach_float(f32 *, f32, f32);

/* Updates the multiplayer hero's vertical velocity for the current state: applies gravity along
   the gravity mode's up axis, and runs the jump, where holding the jump button raises the target
   height and so adds upward speed. Some moves also add a per-frame speed curve from a segment
   table. */
void hero_vertical_velocity_mp(S_0062E930 *ratchet) {
    Buf_0062E930 buf;
    u32 dec;
    s32 eq;

    {
    u8 *q = &ratchet->state_handle;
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
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        dec = b;
    }
    }
    eq = dec == 0x1B;
    if (!eq || ratchet->state_timer >= 8) {
        if (ratchet->state_timer < ratchet->takeoff_frame) {
            hero_set_up_component_mp((S_62FD10 *)ratchet, &ratchet->velocity, &ratchet->velocity, 0.0f);
            hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0192f);
        } else if (ratchet->b14AC != 0) {
            hero_set_up_component_mp((S_62FD10 *)ratchet, &ratchet->velocity, &ratchet->velocity, 0.0f);
            hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0216f);
        } else {
            f32 r;
            f32 lim;
            hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, ratchet->gravity);
            r = hero_up_component_mp((u8 *)ratchet, (f32 *)&ratchet->velocity);
            lim = -ratchet->max_fall_speed;
            if (r < lim) {
                r = lim;
            }
            hero_set_up_component_mp((S_62FD10 *)ratchet, &ratchet->velocity, &ratchet->velocity, r);
        }
    }

    {
    u8 *q = &ratchet->state_handle;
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
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        dec = b;
    }
    }
    eq = dec == 0xE;
    if (eq) {
        f32 d;
        f32 lim;
        f32 r;
        Vec4 unused[2];

        vec_sub_ab(&buf, &ratchet->position, &ratchet->start_position);
        d = hero_up_component_mp((u8 *)ratchet, (f32 *)&buf);
        lim = 0.14000001f;
        if (2.1f < d) {
            lim = 0.063000008f;
        } else if (1.7f < d) {
            lim = 0.098000012f;
        }
        if (ratchet->state_timer < 7) {
            r = hero_up_component_mp((u8 *)ratchet, (f32 *)&ratchet->velocity);
            if (r < lim) {
                approach_float(&r, lim, 0.060000002f);
            }
            hero_set_up_component_mp((S_62FD10 *)ratchet, &ratchet->velocity, &ratchet->velocity, r);
        }
    } else {
        s32 still = 0;
        if (ratchet->pending_up_speed == 0.0f && ratchet->applied_up_speed == 0.0f) {
            still = 1;
        }
        if ((ratchet->p2534->w1A0 & hero_pad_button_for_mp(0x40, ratchet->s2544)) != 0 || still != 0) {
            goto ramp;
        }
        {
        u8 *q = &ratchet->state_handle;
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
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
        }
        eq = dec == 0x12;
        if (eq) {
        ramp:
            if (ratchet->jump_height < ratchet->jump_height_max && ratchet->jump_hold_frames >= ratchet->state_timer) {
                f32 hi = ratchet->jump_height_max;
                f32 v = ratchet->jump_height + (hi - ratchet->jump_height_min) / (f32)ratchet->jump_hold_frames;
                ratchet->jump_height = v;
                if (hi < v) {
                    ratchet->jump_height = hi;
                }
                ratchet->pending_up_speed = ratchet->pending_up_speed + (sqrt_asm((ratchet->jump_height + ratchet->jump_height) * ratchet->gravity) - ratchet->applied_up_speed - ratchet->pending_up_speed);
            }
        }
        if (ratchet->state_timer >= ratchet->takeoff_frame) {
            if (0.0f < ratchet->pending_up_speed) {
                hero_add_up_mp(ratchet, &ratchet->velocity, &ratchet->velocity, ratchet->pending_up_speed);
                ratchet->applied_up_speed = ratchet->applied_up_speed + ratchet->pending_up_speed;
                ratchet->pending_up_speed = 0.0f;
            }
        }
        if (ratchet->b14AD != 0 && ratchet->state_timer >= ratchet->seq.start && ratchet->state_timer < ratchet->seq.end) {
            HeroSpeedCurve *p = &ratchet->seq;
            p->cnt++;
            while (p->idx == -1 || p->cnt >= (p->arr[p->idx].n * 5 + 2) / 6) {
                p->idx++;
                p->cnt = 0;
                if (p->arr[p->idx].f0 != -999999.0f) {
                    p->val = p->arr[p->idx].f0 * 0.00040000002f;
                }
            }
            if (p->cnt > 0) {
                p->val += p->arr[p->idx].f4 * 0.00040000002f;
            }
            hero_add_up_mp(ratchet, &ratchet->velocity, &ratchet->velocity, p->val);
        }
    }
}
/* localdecomp:end func_L39_0062E930 */

/* localdecomp:start func_L39_0062EF58 */
#include "vu0.h"

typedef int q_0062EF58 __attribute__((mode(TI)));

typedef union HeroValueDecodeBuffer {
    q_0062EF58 q;
    u8 b[8];
    u32 w[2];
    f32 f[4];
} HeroValueDecodeBuffer;

typedef union V_0062EF58 {
    q_0062EF58 q;
    f32 f[4];
} V_0062EF58;

typedef struct HeroMp {
    u8 pad0[0x20];
    u8 m20[0x20];
    u8 m40[0x78];
    f32 fB8;
    u8 padBC[0x120 - 0xBC];
    Vec4 velocity;
    u8 pad130[0x190 - 0x130];
    q_0062EF58 q190;
    u8 pad1A0[4];
    f32 f1A4;
    u8 pad1A8[0x2D8 - 0x1A8];
    s16 h2D8;
    s16 h2DA;
    u8 pad2DC[0x2F0 - 0x2DC];
    s32 state_timer;
    u8 pad2F4[0x3D0 - 0x2F4];
    q_0062EF58 q3D0;
    u8 pad3E0[4];
    s16 h3E4;
    u8 pad3E6[2];
    f32 f3E8;
    u8 pad3EC[0x628 - 0x3EC];
    f32 f628;
    u8 pad62C[0xFB0 - 0x62C];
    f32 target_speed;
    f32 speed;
    u8 padFB8[0xFC0 - 0xFB8];
    V_0062EF58 stick_direction;
    f32 heading;
    u8 mFD4[4];
    f32 fFD8;
    u8 padFDC[0x1310 - 0xFDC];
    s32 w1310;
    u8 pad1314[0x1464 - 0x1314];
    f32 f1464;
    u8 pad1468[0x1480 - 0x1468];
    Vec4 v1480;
    q_0062EF58 q1490;
    u8 pad14A0[4];
    f32 f14A4;
    u8 pad14A8[0x14AE - 0x14A8];
    u8 b14AE;
    u8 pad14AF[0x14BE - 0x14AF];
    s16 h14BE;
    u8 pad14C0[0x14CC - 0x14C0];
    f32 f14CC;
    f32 f14D0;
    f32 f14D4;
    u8 pad14D8[0x14E4 - 0x14D8];
    s32 w14E4;
    f32 f14E8;
    f32 f14EC;
    u8 pad14F0[0x1500 - 0x14F0];
    V_0062EF58 v1500;
    u8 pad1510[0x1530 - 0x1510];
    f32 f1530;
    s16 h1534;
    u8 pad1536[0x153D - 0x1536];
    u8 b153D;
    u8 pad153E[0x15A0 - 0x153E];
    q_0062EF58 q15A0;
    u8 pad15B0[0x15C4 - 0x15B0];
    f32 f15C4;
    u8 pad15C8[0x19E4 - 0x15C8];
    u8 state_handle;
    u8 pad19E5;
    u8 state_type_handle;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 gravity_mode;
    u8 pad1A07[0x23B8 - 0x1A07];
    f32 f23B8;
    u8 pad23BC[4];
    q_0062EF58 q23C0;
    u8 pad23D0[0x2468 - 0x23D0];
    f32 stick_amount;
    u8 pad246C[0x2534 - 0x246C];
    s32 w2534;
} HeroMp;

extern f32 hero_run_speed_mp;
extern void func_L31_004F3CA0_0062EF58(void *, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_steer_velocity_mp(void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern void hero_face_camera_mp(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_between(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub(f32, f32);
extern void hero_rotate_about_center_mp(void *, f32, f32, f32);
extern f32 hero_flat_length_mp(void *, void *);

/* Updates the multiplayer hero's movement over the ground plane for the current state: target
   and current speed, heading, turning and velocity. Each state value picks its own branch; the
   remaining states steer by the stick and pass an acceleration rate to `hero_steer_velocity_mp`. */
void hero_state_move_mp(HeroMp *ratchet) {
    HeroValueDecodeBuffer buf;
    HeroValueDecodeBuffer buf2;
    f32 spring_yaw;
    f32 len;
    f32 r;

    if (((({
            u8 *q = &ratchet->state_handle;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            dec;
        }) ^ 0xA) == 0)) {
        func_L31_004F3CA0_0062EF58(ratchet, 0.7f, 0.0f);
        ratchet->q190 = ratchet->q15A0;
        ratchet->speed = ratchet->f1A4;
    } else if (((({
            u8 *q = &ratchet->state_handle;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            dec;
        }) ^ 0x10) == 0)) {
        if (ratchet->state_timer >= 0x2E) {
            ((f32 (*)(f32 *, f32, f32))approach_float)(&ratchet->f1530, 0.010000001f, 0.0028000001f);
        }
        if (ratchet->state_timer < 0x2E) {
            ratchet->target_speed = ratchet->f1464;
        } else {
            ratchet->target_speed = 0.07000001f;
        }
        hero_approach_speed_mp(ratchet, 0.0176f, 0.018000001f);
        hero_set_flat_length_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0f);
        hero_add_forward_mp(ratchet, &ratchet->velocity, &ratchet->velocity, ratchet->speed);
    } else if (((({
            u8 *q = &ratchet->state_handle;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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

        if (ratchet->state_timer >= 0x22) {
            hero_turn_towards_mp(ratchet, 0, 0.057600003f, 0.28800002f, 0.30019665f);
            hero_steer_velocity_mp(ratchet, 0.008f);
        }
        x = ratchet->f628;
        if (13.0f <= x && x <= 30.0f) {
            if (27.0f < x) {
                ((f32 (*)(f32 *, f32, f32))approach_float)(&ratchet->f14CC, 0.0f, 0.0032000002f);
            } else {
                ((f32 (*)(f32 *, f32, f32))approach_float)(&ratchet->f14CC, 0.040000003f, 0.0032000002f);
            }
        }
        buf.f[0] = ratchet->f14CC;
        buf.f[1] = 0.0f;
        buf.f[2] = vec3_dot(&ratchet->velocity, ratchet->m40);
        vec_rotate_by_matrix(&ratchet->velocity, &buf, ratchet->m20);
    } else if (((({
            u8 *q = &ratchet->state_handle;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            dec;
        }) ^ 0xB) == 0)) {
        if ((ratchet->h3E4 != 0 ||
             (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->w2534) != 0 &&
              hero_held_item_mp(ratchet) != 10)) &&
            ((({
                    u8 *q = &ratchet->state_handle;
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
                            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = b;
                        dec = b;
                    }
                    dec;
                }) ^ 0x10) != 0)) {
            hero_face_camera_mp(ratchet);
        } else {
            ratchet->heading = ratchet->f14D4;
            ratchet->stick_direction.q = ratchet->q1490;
            hero_turn_towards_mp(ratchet, 0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (ratchet->w14E4 != 3) {
            ratchet->speed = ratchet->f14E8;
        } else {
            ratchet->speed = 0.0f;
        }
        if (ratchet->b153D != 0) {
            f32 r = ratchet->stick_amount * 0.10000001f;
            if (r < 0.040000003f) {
                r = 0.040000003f;
            }
            ((f32 (*)(f32 *, f32, f32))approach_float)(&ratchet->f14EC, r, 0.014800001f);
            ratchet->speed = ratchet->f1A4;
        } else if (ratchet->b14AE != 0 && ratchet->h14BE < 10) {
            ((f32 (*)(f32 *, f32, f32))approach_float)(&ratchet->f14EC, 0.0f, 0.0032000002f);
        } else {
            ((f32 (*)(f32 *, f32, f32))approach_float)(&ratchet->f14EC, 0.084f, 0.0032000002f);
        }
        if (ratchet->gravity_mode == 0) {
            ratchet->velocity.f[0] = fast_cos(ratchet->f14D0) * ratchet->f14EC;
            ratchet->velocity.f[1] = fast_sin(ratchet->f14D0) * ratchet->f14EC;
        } else {
            hero_set_flat_length_mp(ratchet, &buf, &ratchet->v1480, ratchet->f14EC);
            hero_set_up_component_mp((S_62FD10 *)ratchet, (Vec4 *)&buf, (Vec4 *)&buf, 0.0f);
            hero_set_flat_length_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0f);
            vec_add_ab(&ratchet->velocity, &ratchet->velocity, &buf);
        }
        if (ratchet->gravity_mode == 0 && ratchet->b153D == 0) {
            f32 k = ratchet->f14E8 * fast_sin(angle_between(ratchet->f14D4, ratchet->f14D0));
            ratchet->velocity.f[0] += fast_cos(ratchet->f14D4) * k;
            ratchet->velocity.f[1] += fast_sin(ratchet->f14D4) * k;
        }
        func_L31_004F3CA0_0062EF58(ratchet, 0.7f, 0.0f);
        ratchet->q190 = ratchet->q15A0;
    } else if (((({
            u8 *q = &ratchet->state_handle;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            dec;
        }) ^ 0x11) == 0)) {
        V_0062EF58 *dir = &ratchet->stick_direction;

        ratchet->heading = ratchet->v1500.f[3];
        dir->q = ratchet->v1500.q;
        if (ratchet->state_timer >= 8) {
            hero_turn_towards_mp(ratchet, -1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (ratchet->state_timer >= 7) {
            if (ratchet->h2D8 == 0) {
                ratchet->velocity.f[0] = fast_cos(ratchet->heading) * 0.09800001f;
                ratchet->velocity.f[1] = fast_sin(ratchet->heading) * 0.09800001f;
            } else {
                hero_set_flat_length_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0f);
                vec_set_length(&buf, dir, 0.09800001f);
                vec_add_ab(&ratchet->velocity, &ratchet->velocity, &buf);
            }
        }
        ratchet->speed = ratchet->f1A4;
    } else if (((({
            u8 *q = &ratchet->state_handle;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            dec;
        }) ^ 0x83) == 0)) {
        if (ratchet->w1310 != 0) {
            ratchet->heading = ratchet->f23B8;
        }
        hero_turn_towards_mp(ratchet, 0, 0.057600003f, 0.28800002f, ratchet->f14A4);
        ratchet->speed = 0.0f;
    } else {
        if (((({
                u8 *q = &ratchet->state_handle;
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
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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

            spring_yaw = ratchet->fB8;
            ratchet->fFD8 = angle_spring(&spring_yaw, ratchet->heading, ratchet->mFD4, 0.02592f, 0.28800002f, 0.14660767f, 0);
            yaw = angle_sub(spring_yaw, ratchet->fB8);
            hero_rotate_about_center_mp(ratchet, 0.0f, 0.0f, yaw);
        } else {
            f32 stick_heading;

            buf.q = ratchet->stick_direction.q;
            stick_heading = ratchet->heading;
            if ((ratchet->h3E4 != 0 ||
                 (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->w2534) != 0 &&
                  hero_held_item_mp(ratchet) != 10)) &&
                ((({
                        u8 *q = &ratchet->state_handle;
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
                                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                            }
                            a = buf2.w[0] ^ (u32)q;
                            b = buf2.w[1] ^ a;
                            buf2.w[0] = a;
                            buf2.w[1] = b;
                            dec = b;
                        }
                        dec;
                    }) ^ 0x10) != 0)) {
                ratchet->heading = ratchet->f23B8;
                ratchet->stick_direction.q = ratchet->q23C0;
            }
            hero_turn_towards_mp(ratchet, 0, 0.057600003f, 0.28800002f, ratchet->f14A4);
            if ((ratchet->h3E4 != 0 ||
                 (ratchet->w1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->w2534) != 0 &&
                  hero_held_item_mp(ratchet) != 10)) &&
                ((({
                        u8 *q = &ratchet->state_handle;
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
                                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                            }
                            a = buf2.w[0] ^ (u32)q;
                            b = buf2.w[1] ^ a;
                            buf2.w[0] = a;
                            buf2.w[1] = b;
                            dec = b;
                        }
                        dec;
                    }) ^ 0x10) != 0)) {
                ratchet->f3E8 = stick_heading;
                ratchet->q3D0 = buf.q;
                ratchet->heading = stick_heading;
                ratchet->stick_direction.q = buf.q;
            }
        }
        func_L31_004F3CA0_0062EF58(ratchet, 0.7f, 0.0f);
        ratchet->q190 = ratchet->q15A0;
        r = 0.008f;
        if (ratchet->target_speed < hero_run_speed_mp * 0.020000001f * 0.2f) {
            if (((({
                    u8 *q = &ratchet->state_type_handle;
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
                            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = b;
                        dec = b;
                    }
                    dec;
                }) ^ 2) == 0)) {
                f32 rate = ratchet->f15C4;

                len = hero_flat_length_mp(ratchet, &ratchet->velocity);
                ((f32 (*)(f32 *, f32, f32))approach_float)(&len, 0.0f, rate);
                hero_set_flat_length_mp(ratchet, &ratchet->velocity, &ratchet->velocity, len);
                return;
            }
            if (ratchet->h2DA != 0) {
                r = 0.0044f;
            } else if (ratchet->h1534 != 0) {
                r = 0.00080000004f;
            } else {
                r = 0.0032000002f;
            }
        }
        hero_steer_velocity_mp(ratchet, r);
    }
}
/* localdecomp:end func_L39_0062EF58 */

/* localdecomp:start func_L39_0062FCF0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0062FCF0;
typedef struct {
    u8 p00[0x10];
    V4_0062FCF0 pos;
} AimTarget;
typedef struct {
    u8 p00[0x20];
    V4_0062FCF0 v20;
    u8 p30[0x70];
    V4_0062FCF0 position;
    u8 pB0[8];
    f32 yaw;
    u8 pBC[0xF04];
    V4_0062FCF0 stick_direction;
    f32 stick_heading;
    u8 pFD4[0x6C];
    V4_0062FCF0 aim_vector;
    u8 p1050[0x14];
    AimTarget *aim_target;
    s32 f1068;
    f32 aim_yaw;
    u8 p1070[8];
    AimTarget *locked_target;
    u8 p107C[0x998];
    u8 f1A14;
    u8 p1A15[0xA53];
    f32 stick_amount;
} O_0062FCF0;

extern f32 fast_atan2(f32, f32);
extern void hero_stick_move_mp(void *, s32, f32);
extern AimTarget *hero_find_target_mp(void *, f32, f32, f32, f32, V4_0062FCF0 *, s32, s32);
extern void hero_set_up_component_mp(S_62FD10 *, Vec4 *, Vec4 *, f32);

/* Chooses where the multiplayer hero's attack aims, once: along his facing or the stick, or at a
   target found by `hero_find_target_mp`. Stores the target, the heading to it and the aim vector
   flattened in his frame. */
void hero_auto_aim_mp(O_0062FCF0 *ratchet, f32 a, f32 b, f32 c) {
    V4_0062FCF0 aim_dir;
    AimTarget *target;
    AimTarget *locked;
    f32 yaw;

    if (ratchet->f1068 == 0) {
        aim_dir = ratchet->v20;
        yaw = ratchet->yaw;
        if (ratchet->stick_amount > 0.5f) {
            hero_stick_move_mp(ratchet, 0, 1.0f);
            ratchet->f1068 = 1;
            aim_dir = ratchet->stick_direction;
            ratchet->aim_target = 0;
            yaw = ratchet->stick_heading;
        }
        if (ratchet->f1A14 != 0 || (locked = ratchet->locked_target) == 0) {
            target = hero_find_target_mp(ratchet, a, yaw, b, c, &aim_dir, -1, 0);
        } else {
            target = locked;
        }
        if (target != 0 && (ratchet->aim_target == 0 || ratchet->f1068 != 0)) {
            ratchet->aim_yaw = fast_atan2(target->pos.x - ratchet->position.x, target->pos.y - ratchet->position.y);
            vec_sub_ab(&ratchet->aim_vector, &target->pos, &ratchet->position);
            ratchet->aim_target = target;
            if (ratchet->f1A14 != 0) {
                ratchet->locked_target = target;
            }
        } else {
            ratchet->aim_yaw = yaw;
            ratchet->aim_vector = aim_dir;
        }
        hero_set_up_component_mp((S_62FD10 *)ratchet, (Vec4 *)&ratchet->aim_vector, (Vec4 *)&ratchet->aim_vector, 0.0f);
    }
}
/* localdecomp:end func_L39_0062FCF0 */
