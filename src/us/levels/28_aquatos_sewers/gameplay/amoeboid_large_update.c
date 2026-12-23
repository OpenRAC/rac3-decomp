#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_0039F2C0 (src/levels/28_aquatos_sewers/L28_0039F2C0.c) */
#include "vu0.h"
typedef int q_0039F2C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0039F2C0;

/* localdecomp:start func_L28_0039D400 */
extern f32 D_L28_001DE080_0039D400;
__asm__(".extern D_L28_001DE080_0039D400, 4");
extern f32 D_L28_001DE084_0039D400;
__asm__(".extern D_L28_001DE084_0039D400, 4");
extern f32 D_L28_001DE088_0039D400;
__asm__(".extern D_L28_001DE088_0039D400, 4");
extern f32 D_L28_001DE08C_0039D400;
__asm__(".extern D_L28_001DE08C_0039D400, 4");
extern f32 D_L28_001DE090_0039D400;
__asm__(".extern D_L28_001DE090_0039D400, 4");
extern f32 D_L28_001DE094_0039D400;
__asm__(".extern D_L28_001DE094_0039D400, 4");
extern s32 D_L28_001DE098_0039D400;
__asm__(".extern D_L28_001DE098_0039D400, 4");
extern s32 D_L28_001DE0B4_0039D400;
__asm__(".extern D_L28_001DE0B4_0039D400, 4");
extern s32 D_L28_001DE0B8_0039D400;
__asm__(".extern D_L28_001DE0B8_0039D400, 4");
extern s32 D_L28_001DE0BC_0039D400;
__asm__(".extern D_L28_001DE0BC_0039D400, 4");
extern s32 D_L28_001DE0C0_0039D400;
__asm__(".extern D_L28_001DE0C0_0039D400, 4");
extern f32 D_L28_001DE0C4_0039D400;
__asm__(".extern D_L28_001DE0C4_0039D400, 4");
extern f32 D_L28_001DE0C8_0039D400;
__asm__(".extern D_L28_001DE0C8_0039D400, 4");
extern f32 D_L28_001DE0CC_0039D400;
__asm__(".extern D_L28_001DE0CC_0039D400, 4");
extern f32 D_L28_001DE0D0_0039D400;
__asm__(".extern D_L28_001DE0D0_0039D400, 4");
extern f32 D_L28_001DE0D4_0039D400;
__asm__(".extern D_L28_001DE0D4_0039D400, 4");
extern f32 D_L28_001DE0D8_0039D400;
__asm__(".extern D_L28_001DE0D8_0039D400, 4");
extern f32 D_L28_001DE0DC_0039D400;
__asm__(".extern D_L28_001DE0DC_0039D400, 4");
extern f32 D_L28_001DE0E0_0039D400;
__asm__(".extern D_L28_001DE0E0_0039D400, 4");
extern f32 D_L28_001DE0E4_0039D400;
__asm__(".extern D_L28_001DE0E4_0039D400, 4");
extern f32 D_L28_001DE0E8_0039D400;
__asm__(".extern D_L28_001DE0E8_0039D400, 4");
extern s32 D_L28_001DE0EC_0039D400;
__asm__(".extern D_L28_001DE0EC_0039D400, 4");
extern s32 D_L28_001DE0F0_0039D400;
__asm__(".extern D_L28_001DE0F0_0039D400, 4");
extern s32 D_L28_001DE0F4_0039D400;
__asm__(".extern D_L28_001DE0F4_0039D400, 4");
extern s32 D_L28_001DE0F8_0039D400;
__asm__(".extern D_L28_001DE0F8_0039D400, 4");
extern s32 D_L28_001DE0FC_0039D400;
__asm__(".extern D_L28_001DE0FC_0039D400, 4");
extern s32 D_L28_001DE100_0039D400;
__asm__(".extern D_L28_001DE100_0039D400, 4");
extern s32 D_L28_001DE104_0039D400;
__asm__(".extern D_L28_001DE104_0039D400, 4");
extern s32 D_L28_001DE108_0039D400;
__asm__(".extern D_L28_001DE108_0039D400, 4");
extern s32 D_L28_001DE10C_0039D400;
__asm__(".extern D_L28_001DE10C_0039D400, 4");
extern s32 D_L28_001DE110_0039D400;
__asm__(".extern D_L28_001DE110_0039D400, 4");
extern f32 D_L28_001DE114_0039D400;
__asm__(".extern D_L28_001DE114_0039D400, 4");
extern f32 D_L28_001DE118_0039D400;
__asm__(".extern D_L28_001DE118_0039D400, 4");
extern f32 D_L28_001DE11C_0039D400;
__asm__(".extern D_L28_001DE11C_0039D400, 4");
extern f32 D_L28_001DE120_0039D400;
__asm__(".extern D_L28_001DE120_0039D400, 4");
extern f32 D_L28_001DE124_0039D400;
__asm__(".extern D_L28_001DE124_0039D400, 4");
extern f32 D_L28_001DE128_0039D400;
__asm__(".extern D_L28_001DE128_0039D400, 4");
extern f32 D_L28_001DE12C_0039D400;
__asm__(".extern D_L28_001DE12C_0039D400, 4");
extern f32 D_L28_001DE130_0039D400;
__asm__(".extern D_L28_001DE130_0039D400, 4");
extern f32 D_L28_001DE134_0039D400;
__asm__(".extern D_L28_001DE134_0039D400, 4");
extern f32 D_L28_001DE138_0039D400;
__asm__(".extern D_L28_001DE138_0039D400, 4");
extern s32 D_L28_001DE13C_0039D400;
__asm__(".extern D_L28_001DE13C_0039D400, 4");
extern s32 amoeboid_large_burst_end_color_a_us;
__asm__(".extern D_L28_001DE140, 4");
extern s32 amoeboid_large_burst_start_color_b_us;
__asm__(".extern D_L28_001DE144, 4");
extern s32 amoeboid_large_burst_end_color_b_us;
__asm__(".extern D_L28_001DE148, 4");
extern s32 amoeboid_large_burst_fade_in_time_us;
__asm__(".extern D_L28_001DE14C, 4");
extern s32 amoeboid_large_burst_blend_time_us;
__asm__(".extern D_L28_001DE150, 4");
extern s32 amoeboid_large_burst_fade_out_time_us;
__asm__(".extern D_L28_001DE154, 4");
extern s32 amoeboid_large_splash_count_us;
__asm__(".extern D_L28_001DE158, 4");
extern f32 amoeboid_large_splash_height_us;
__asm__(".extern D_L28_001DE15C, 4");
extern s32 amoeboid_large_splash_start_color_us;
__asm__(".extern D_L28_001DE160, 4");
extern s32 amoeboid_large_splash_end_color_us;
__asm__(".extern D_L28_001DE164, 4");
extern f32 amoeboid_large_splash_speed_min_us;
__asm__(".extern D_L28_001DE168, 4");
extern f32 amoeboid_large_splash_speed_max_us;
__asm__(".extern D_L28_001DE16C, 4");
extern f32 amoeboid_large_splash_size_min_us;
__asm__(".extern D_L28_001DE170, 4");
extern f32 amoeboid_large_splash_size_max_us;
__asm__(".extern D_L28_001DE174, 4");
extern f32 amoeboid_large_splash_position_jitter_us;
__asm__(".extern D_L28_001DE178, 4");
extern f32 amoeboid_large_splash_velocity_jitter_us;
__asm__(".extern D_L28_001DE17C, 4");


extern u8 *D_L28_001DEC9C_0039D400;
__asm__(".extern D_L28_001DEC9C_0039D400, 16");
extern s32 D_L28_001DE840_0039D400;
extern u8 *D_001A73E8[];
extern u8 hero_us[];

extern s32 amoeboid_large_take_hit(u8 *);
extern void amoeboid_large_split(u8 *);
extern void amoeboid_large_tick(u8 *);
extern void func_003BD360(void *);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_frame_move_to(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern void func_00388758(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388800(void *, void *);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void func_003BF6A8(void *, f32);
extern s32 func_003894A0(f32, u32, u32);
extern void func_L01_00470258(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

static inline f32 fmin_0039F2C0(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
static inline f32 fmin2_0039F2C0(f32 a, f32 b) {
    return a < b ? a : b;
}
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

#define BURST_0039F2C0(Pv, Pa, Pb, Pc, Pn)                                                              \
    (Pv) = *(V4_0039F2C0 *)(self + 0xE0);                                                               \
    for (n8 = 0; n8 < D_L28_001DE0C0_0039D400; n8++) {                                                           \
        f32 ang, r, z, s, g;                                                                            \
        s32 c1, c2;                                                                                     \
        ang = func_0037E2A8();                                                                          \
        r = func_0037E250(D_L28_001DE0D0_0039D400, D_L28_001DE0D4_0039D400);                                              \
        z = func_0037E250(D_L28_001DE0D8_0039D400, D_L28_001DE0DC_0039D400);                                              \
        qzero(&(Pb));                                                                                   \
        (Pb).x += func_00388960(ang) * (r * 0.016666668f);                                              \
        (Pb).y += func_00388978(ang) * (r * 0.016666668f);                                              \
        func_00388830(&(Pn), &(Pv), z * 0.016666668f);                                                  \
        vec_add_ba(&(Pb), &(Pb), &(Pn));                                                                \
        (Pc) = (Pb);                                                                                    \
        func_00388830(&(Pn), &(Pv), -(D_L28_001DE0E0_0039D400 * 0.00027777778f) * (f32)(D_L28_001DE100_0039D400));  \
        vec_add_ab(&(Pc), &(Pc), &(Pn));                                                                \
        s = func_0037E250(0.5f, 1.5f);                                                                  \
        (Pb).w = s * D_L28_001DE0E4_0039D400;                                                                    \
        (Pc).w = s * D_L28_001DE0E8_0039D400;                                                                    \
        func_00388830(&(Pa), &(Pv), D_L28_001DE0C4_0039D400);                                                    \
        vec_add_ba(&(Pa), &(Pa), self + 0x10);                                                          \
        func_003BF6A8(&(Pa), D_L28_001DE0C8_0039D400);                                                           \
        func_003BF6A8(&(Pc), D_L28_001DE0CC_0039D400 * 0.016666668f);                                            \
        c1 = func_003894A0(func_0037E250(0.0f, 1.0f), D_L28_001DE0EC_0039D400, D_L28_001DE0F4_0039D400);                  \
        c2 = func_003894A0(func_0037E250(0.0f, 1.0f), D_L28_001DE0F0_0039D400, D_L28_001DE0F8_0039D400);                  \
        g = func_0037E250((f32)D_L28_001DE104_0039D400, (f32)D_L28_001DE108_0039D400);                                    \
        func_L01_0045FEC8(&(Pa), &(Pb), &(Pc), c1, c2, (D_L28_001DE0FC_0039D400), (D_L28_001DE100_0039D400),  \
                          (s32)g, -1);                                         \
    }

void amoeboid_large_update(u8 *self) {
    V4_0039F2C0 v;
    V4_0039F2C0 a;
    V4_0039F2C0 b;
    V4_0039F2C0 c;
    V4_0039F2C0 n;
    V4_0039F2C0 w;
    u8 *st = *(u8 **)(self + 0x68);
    u8 *m;
    s32 idx;
    s32 i, j, k, n6, r8;
    f32 f, g, f6, f9, save;

    if (amoeboid_large_take_hit(self) != 0) {
        amoeboid_large_split(self);
        func_003BD360(self);
        return;
    }

    switch (self[0x20]) {
    case 1:
        if (S32(st, 0x2FC) == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        idx = S32(st, 0x2F0);
        if (idx != -1) {
            m = D_L28_001DEC9C_0039D400 + (idx << 8);
            if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
                if (func_0037E1D8(0x3C) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (S32(st, 0x2F8) != idx) {
            m = D_L28_001DEC9C_0039D400 + (S32(st, 0x2F8) << 8);
            if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
                if (func_0037E1D8(0x3C) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (S16(st, 0x234) == 1) {
            if (func_0037E1D8(0x3C) == 0) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            u8 *o = *(u8 **)(self + 0x24);
            U16(self, 0x34) &= ~0x41;
            U16(self, 0x34) |= U16(o, 0x44) & 0x1000;
            S32(self, 0x98) = S32(o, 0x10);
            if (self[0x43] != 2) {
                func_003BE4F0(self, 2, 0, 10);
            }
            S16(st, 0x36) = 0x28;
            S32(self, 0xE0) = 0;
            S32(self, 0xE4) = 0;
            F32(self, 0xE8) = 1.0f;
            F32(self, 0xC0) = 1.0f;
            S32(self, 0xC4) = 0;
            S32(self, 0xC8) = 0;
            vec_sub_ba(&v, st + 0x220, self + 0x10);
            func_00388830(&v, &v, 1.0f);
            if (abs_asm(func_00388730(&v, self + 0xE0) < 0.9f)) {
                *(q_0039F2C0 *)(self + 0xC0) = *(q_0039F2C0 *)&v;
            }
            func_00388758(self + 0xD0, self + 0xE0, self + 0xC0);
            func_00388830(self + 0xD0, self + 0xD0, 1.0f);
            func_00388758(self + 0xC0, self + 0xD0, self + 0xE0);
            func_00388830(self + 0xC0, self + 0xC0, 1.0f);
            F32(st, 0x308) = F32(self, 0x2C);
            func_0039FE80(6, 0, self);
        }
        walker_frame_move_to(self, self + 0x10);
        F32(self, 0x2C) = fmin2_0039F2C0(F32(st, 0x308) * (f32)U16(self, 0x96) / 30.0f, F32(st, 0x308));
        if (self[0x60] & 2) {
            moby_set_state(self, 3, -1);
            if (self[0x43] != 1) {
                func_003BE4F0(self, 1, 0, 10);
            }
            F32(self, 0x2C) = F32(st, 0x308);
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            if (self[0x42] != 1 && self[0x43] != 1) {
                func_003BE4F0(self, 1, 0, 10);
            }
        }
        walker_frame_move_to(self, self + 0x10);
        if (S16(st, 0x234) == 1 && (func_0037E1D8(0x3C) == 0 || U16(self, 0x96) > 0x3C)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (S32(st, 0x300) != 0 && (func_0037E1D8(0x1E) == 0 || U16(self, 0x96) > 0x1E)) {
            moby_set_state(self, 5, -1);
            S32(st, 0x300) = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            f32 ang4, r4;
            if (self[0x42] != 0 && self[0x43] != 0) {
                func_003BE4F0(self, 0, 0, 10);
            }
            ang4 = func_0037E2A8();
            r4 = func_0037E250(4.0f, 8.0f);
            qzero(st + 0x2E0);
            F32(st, 0x2E0) = func_00388960(ang4) * r4;
            F32(st, 0x2E4) = func_00388978(ang4) * r4;
            vec_add_ab(st + 0x2E0, st + 0x2E0, st + 0x2D0);
            walker_set_params(self, D_L28_001DE084_0039D400 * 0.5f * 0.00027777778f, D_L28_001DE080_0039D400 * 0.5f * 0.016666668f,
                              0.0069813174f, 0.20943953f);
        }
        func_00388830(&a, self + 0xC0, 3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        walker_frame_move_to(self, &v);
        f = func_00388A28(F32(st, 0x2E0) - F32(self, 0x10), F32(st, 0x2E4) - F32(self, 0x14));
        if (func_00389468(F32(self, 0xF8), f) > 0.17453292f) {
            func_00389158(self + 0xC0, self + 0xC0, self + 0xE0, 0.07563094f);
            func_00389158(self + 0xD0, self + 0xD0, self + 0xE0, 0.07563094f);
            F32(self, 0xF8) = func_00388A28(F32(self, 0xC0), F32(self, 0xC4));
        }
        if (func_00388800(self + 0x10, st + 0x2E0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (S16(st, 0x234) == 1 || (D_L28_001DE0B4_0039D400) < U16(self, 0x96)) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            if (self[0x42] != 1 && self[0x43] != 1) {
                func_003BE4F0(self, 1, 0, 10);
            }
        }
        walker_frame_move_to(self, self + 0x10);
        if (S16(st, 0x234) == 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        if ((D_L28_001DE0B8_0039D400) < U16(self, 0x96) && func_0037E1D8(0x64) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (self[0x43] != 0) {
                func_003BE4F0(self, 0, 0, 10);
            }
            self[0xBC] = 0;
            walker_set_params(self, D_L28_001DE084_0039D400 * 0.00027777778f, D_L28_001DE080_0039D400 * 0.016666668f, 0.0069813174f,
                              0.20943953f);
        }
        if (self[0xBC] == 0) {
            walker_frame_move_to(self, st + 0x220);
            F32(self, 0xF8) = func_00388A28(F32(self, 0xC0), F32(self, 0xC4));
            if (func_0037E1D8((D_L28_001DE0BC_0039D400)) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, st + 0x220, self + 0x10);
            func_00388830(&v, &v, 1.0f);
            f6 = func_00388730(&v, self + 0xC0);
            if (func_00388800(self + 0x10, st + 0x220) < D_L28_001DE088_0039D400 && D_L28_001DE08C_0039D400 < f6) {
                self[0xBC] = 1;
                if (self[0x43] != 4) {
                    func_003BE4F0(self, 4, 0, 10);
                }
                walker_set_params(self, D_L28_001DE094_0039D400 * 0.00027777778f, D_L28_001DE090_0039D400 * 0.016666668f,
                                  0.0069813174f, 0.20943953f);
            }
        } else if (self[0xBC] == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && self[0x42] == 4 &&
                func_00388800(self + 0x10, st + 0x220) > 1.75f) {
                save = F32(st, 0xA4);
                S32(st, 0xA4) = 0;
                for (n6 = 0; n6 < D_L28_001DE098_0039D400; n6++) {
                    vec_sub_ba(&v, st + 0x220, self + 0x10);
                    func_003886E8(&v, &v, 1.0f / (f32)D_L28_001DE098_0039D400);
                    vec_add_ba(&a, self + 0x10, &v);
                    walker_frame_move_to(self, &a);
                    S32(st, 0x12C) = D_L28_001DE840_0039D400 - 1;
                }
                F32(st, 0xA4) = save;
                {
                    u8 *h = hero_us;
                    ball_damage_pushed_at_joint(self, 0, S32(st, 0x230) == S32(h, 0x25C0) ? 1 : 0x10001, 0, 1, 0, 1.1f,
                                      9.0f, 1.5f);
                }
            }
            if (self[0x60] & 2) {
                if (D_001A73E8[0] == self) {
                    moby_set_state(self, 7, -1);
                } else {
                    moby_set_state(self, 6, -1);
                }
            }
        }
        if (S16(st, 0x234) != 1) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(self) != 0 && self[0x43] != 3) {
            func_003BE4F0(self, 3, 0, 6);
        }
        walker_frame_move_to(self, self + 0x10);
        if (self[0x60] & 2) {
            moby_set_state(self, self[0x94], -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (self[0x43] != 5) {
                func_003BE4F0(self, 5, 0, 3);
            }
            {
                s32 n8;
                BURST_0039F2C0(v, a, b, c, n);
            }
        }
        r8 = enemy_knockback_update(self, st + 0x160);
        if ((r8 & 1) || F32(st, 0x30) <= 0.0f) {
            moby_set_state(self, 9, -1);
            break;
        }
        if (r8 & 2) {
            *(q_0039F2C0 *)&v = 0;
            v.z = 1.0f;
            if (func_00388730(self + 0xE0, &v) < 0.7f) {
                {
                    s32 n8;
                    BURST_0039F2C0(a, b, c, n, w);
                }
                S32(self, 0x98) = 0;
                U16(self, 0x34) = (U16(self, 0x34) | 0x41) & ~0x1000;
                moby_sounds_stop(self, 1);
                moby_set_state(self, 2, 0);
            } else {
                moby_set_state(self, 6, 0);
            }
        }
        break;
    case 9:
        amoeboid_large_split(self);
        v = *(V4_0039F2C0 *)(self + 0xE0);
        for (i = 0; i < amoeboid_large_splash_count_us; i++) {
            func_00388830(&a, &v, func_0037E250(amoeboid_large_splash_speed_min_us, amoeboid_large_splash_speed_max_us) * 0.016666668f);
            func_003BF6A8(&a, amoeboid_large_splash_velocity_jitter_us * 0.016666668f);
            func_00388830(&b, &v, amoeboid_large_splash_height_us);
            vec_add_ab(&b, &b, self + 0x10);
            func_003BF6A8(&b, amoeboid_large_splash_position_jitter_us);
            f9 = func_0037E250(amoeboid_large_splash_size_min_us, amoeboid_large_splash_size_max_us) * 210000.0f;
            func_L01_00470258(&b, &a, amoeboid_large_splash_start_color_us, amoeboid_large_splash_end_color_us, (func_0037E208(0x78, 0xF0)), 0, f9);
        }
        for (j = 0; j < D_L28_001DE10C_0039D400; j++) {
            f32 ang, r, z;
            a = *(V4_0039F2C0 *)(self + 0x10);
            func_003BF6A8(&a, D_L28_001DE114_0039D400);
            ang = func_0037E2A8();
            r = func_0037E250(D_L28_001DE120_0039D400, D_L28_001DE124_0039D400);
            z = func_0037E250(D_L28_001DE128_0039D400, D_L28_001DE12C_0039D400);
            qzero(&b);
            b.x += func_00388960(ang) * (r * 0.016666668f);
            b.y += func_00388978(ang) * (r * 0.016666668f);
            b.z += z * 0.016666668f;
            c = b;
            c.z -= D_L28_001DE130_0039D400 * 0.00027777778f * (f32)(amoeboid_large_burst_blend_time_us);
            for (k = 0; k < D_L28_001DE110_0039D400; k++) {
                f32 s, g;
                s32 c1, c2;
                s = func_0037E250(0.5f, 1.5f);
                b.w = s * D_L28_001DE134_0039D400;
                c.w = s * D_L28_001DE138_0039D400;
                func_003BF6A8(&a, D_L28_001DE118_0039D400);
                func_003BF6A8(&c, D_L28_001DE11C_0039D400 * 0.016666668f);
                c1 = func_003894A0(func_0037E250(0.0f, 1.0f), D_L28_001DE13C_0039D400, amoeboid_large_burst_start_color_b_us);
                c2 = func_003894A0(func_0037E250(0.0f, 1.0f), amoeboid_large_burst_end_color_a_us, amoeboid_large_burst_end_color_b_us);
                g = (f32)amoeboid_large_burst_fade_out_time_us;
                g = func_0037E250(g * 0.5f, g * 2.5f);
                particle_spawn_three_phase(&a, &b, &c, c1, c2, (amoeboid_large_burst_fade_in_time_us), (amoeboid_large_burst_blend_time_us),
                                  (s32)g, -1);
            }
        }
        func_003BD360(self);
        return;
    }
    amoeboid_large_tick(self);
}
/* localdecomp:end func_L28_0039D400 */
