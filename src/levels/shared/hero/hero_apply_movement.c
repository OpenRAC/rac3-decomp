#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L08_004D1D30 */
typedef struct Cam_004C6068 {
    u8 pad0[0x80];
    vu0_v4 position;
    vu0_v4 v90;
    u8 padA0[0xF0 - 0xA0];
    vu0_v4 velocity;
    vu0_v4 platform_carry;
    vu0_v4 displacement;
    vu0_v4 moved_velocity;
    vu0_v4 vertical_velocity;
    vu0_v4 level_velocity;
    vu0_v4 carried_move;
    u8 pad160[0x10];
    f32 speed;
    f32 level_speed;
    f32 forward_speed;
    f32 slope;
    f32 up_speed;
    f32 carried_distance;
    u8 pad188[0x1F0 - 0x188];
    s16 h1F0;
    u8 pad1F2[0x284 - 0x1F2];
    f32 f284;
    u8 pad288[4];
    s32 w28C;
    u8 pad290[0x2A7 - 0x290];
    u8 b2A7;
    u8 pad2A8[0x33C - 0x2A8];
    f32 f33C;
    u8 pad340[0x538 - 0x340];
    s32 w538;
    u8 pad53C[0x9E0 - 0x53C];
    vu0_v4 push;
    u8 pad9F0[0x25C4 - 0x9F0];
    s32 state;
    u8 pad25C8[4];
    s32 w25CC;
} Cam_004C6068;

extern Cam_004C6068 D_001A4BE0;
extern void func_L01_00511B50(s32, void *, void *);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511588(void *, void *, f32);
extern f32 func_L01_005114B0(void *);
extern void func_L01_00511508(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_00511320(void *, void *);
extern void func_L01_004F0AB0(void);
extern void func_L01_004EF840(void);
extern void func_L01_004F02D8(void);
extern f32 func_L01_004F05F0(void *);

/* Applies the hero's movement for the frame: caps the velocity, moves and resolves him against
   the ground, adds the platform's carry, and records the speed actually achieved (total, across
   and along his up axis, forward) and the slope. */
void func_L08_004D1D30(void) {
    vu0_v4 old_position;
    vu0_v4 t1;
    vu0_v4 t2;
    s32 state;

    *(vu0_q *)&old_position = *(vu0_q *)&D_001A4BE0.position;
    func_L01_00511B50(D_001A4BE0.w538, &D_001A4BE0.platform_carry, &D_001A4BE0.v90);
    state = D_001A4BE0.state;
    if (state == 0x14 || state == 0x5F || state == 0x5C || state == 0xA2 || state == 0x86) {
        if (D_001A4BE0.h1F0 == 0) {
            f32 len = func_L01_00511408(&D_001A4BE0.velocity);
            f32 limit = D_001A4BE0.f284 - 0.02f;
            if (limit < len) {
                func_L01_00511588(&D_001A4BE0.velocity, &D_001A4BE0.velocity, limit);
            }
        }
        {
            f32 x = func_L01_005114B0(&D_001A4BE0.velocity);
            if (x < 0.0f) {
                f32 lim = -D_001A4BE0.f33C;
                if (x < lim) {
                    f32 lo = lim - 0.1f;
                    if (x < lo) {
                        x = lo;
                    }
                    if (0.0f < x) {
                        x = 0.0f;
                    }
                    func_L01_00511508(&D_001A4BE0.velocity, &D_001A4BE0.velocity, x);
                }
            }
        }
        if (D_001A4BE0.state == 0x14) {
            f32 len = func_0038CEA8(&D_001A4BE0.velocity);
            f32 limit = D_001A4BE0.f284 - 0.02f;
            if (limit < len) {
                func_0038CE20(&D_001A4BE0.velocity, &D_001A4BE0.velocity, limit / len);
            }
        }
    } else if (D_001A4BE0.state == 0x44) {
    } else if (D_001A4BE0.h1F0 == 0) {
        f32 len = func_0038CEA8(&D_001A4BE0.velocity);
        f32 limit = D_001A4BE0.f284 - 0.02f;
        if (limit < len) {
            func_0038CF68(&D_001A4BE0.velocity, &D_001A4BE0.velocity, limit);
        }
    }
    vec_add_ab(&D_001A4BE0.position, &D_001A4BE0.position, &D_001A4BE0.velocity);
    /* A one-frame push, cleared once applied. */
    vec_add_ab(&D_001A4BE0.position, &D_001A4BE0.position, &D_001A4BE0.push);
    qzero(&D_001A4BE0.push);
    D_001A4BE0.b2A7 = 0;
    D_001A4BE0.w28C = 0;
    if (func_0038CEA8(&D_001A4BE0.platform_carry) <= 0.0001f) {
        func_L01_004F0AB0();
        func_L01_004EF840();
        vec_sub_ab(&D_001A4BE0.displacement, &D_001A4BE0.position, &old_position);
        func_L01_004F02D8();
    } else {
        func_L01_004EF840();
    }
    vec_sub_ba(&D_001A4BE0.moved_velocity, &D_001A4BE0.position, &old_position);
    *(vu0_q *)&D_001A4BE0.level_velocity = *(vu0_q *)&D_001A4BE0.moved_velocity;
    *(vu0_q *)&D_001A4BE0.vertical_velocity = *(vu0_q *)&D_001A4BE0.moved_velocity;
    func_0038CF68(&D_001A4BE0.moved_velocity, &D_001A4BE0.moved_velocity, 1.0f);
    {
        f32 d = func_0038CE68(&D_001A4BE0.moved_velocity, &D_001A4BE0.velocity);
        if (d < 0.0f) {
            d = 0.0f;
        }
        func_0038CF68(&D_001A4BE0.moved_velocity, &D_001A4BE0.velocity, d);
    }
    *(vu0_q *)&t1 = *(vu0_q *)&D_001A4BE0.velocity;
    func_L01_00511320(&t1, &t1);
    func_L01_00511320(&D_001A4BE0.level_velocity, &D_001A4BE0.level_velocity);
    func_0038CF68(&D_001A4BE0.level_velocity, &D_001A4BE0.level_velocity, 1.0f);
    {
        f32 d = func_0038CE68(&D_001A4BE0.level_velocity, &t1);
        if (d < 0.0f) {
            d = 0.0f;
        }
        func_0038CF68(&D_001A4BE0.level_velocity, &t1, d);
    }
    *(vu0_q *)&t2 = *(vu0_q *)&D_001A4BE0.velocity;
    func_L01_00511588(&t2, &t2, 0.0f);
    func_L01_00511588(&D_001A4BE0.vertical_velocity, &D_001A4BE0.vertical_velocity, 0.0f);
    func_0038CF68(&D_001A4BE0.vertical_velocity, &D_001A4BE0.vertical_velocity, 1.0f);
    {
        f32 d = func_0038CE68(&D_001A4BE0.vertical_velocity, &t2);
        if (d < 0.0f) {
            d = 0.0f;
        }
        func_0038CF68(&D_001A4BE0.vertical_velocity, &t2, d);
    }
    D_001A4BE0.speed = func_0038CEA8(&D_001A4BE0.moved_velocity);
    D_001A4BE0.level_speed = func_L01_00511408(&D_001A4BE0.moved_velocity);
    *(vu0_q *)&t1 = *(vu0_q *)&D_001A4BE0.moved_velocity;
    D_001A4BE0.forward_speed = func_L01_004F05F0(&t1);
    D_001A4BE0.up_speed = func_L01_005114B0(&D_001A4BE0.moved_velocity);
    if (D_001A4BE0.forward_speed < 0.0f) {
        D_001A4BE0.forward_speed = 0.0f;
    }
    *(vu0_q *)&t1 = *(vu0_q *)&D_001A4BE0.position;
    if (0.0001f < func_0038CEA8(&D_001A4BE0.platform_carry)) {
        f32 w;
        vec_add_ba(&D_001A4BE0.position, &D_001A4BE0.position, &D_001A4BE0.platform_carry);
        w = D_001A4BE0.platform_carry.w;
        qzero(&D_001A4BE0.platform_carry);
        D_001A4BE0.platform_carry.w = w;
        func_L01_004F0AB0();
        func_L01_004EF840();
        vec_sub_ab(&D_001A4BE0.displacement, &D_001A4BE0.position, &old_position);
        func_L01_004F02D8();
    }
    vec_sub_ba(&D_001A4BE0.carried_move, &D_001A4BE0.position, &t1);
    D_001A4BE0.carried_distance = func_0038CEA8(&D_001A4BE0.carried_move);
    D_001A4BE0.carried_move.w = D_001A4BE0.platform_carry.w;
    D_001A4BE0.platform_carry.w = 0.0f;
    vec_sub_ba(&D_001A4BE0.displacement, &D_001A4BE0.position, &old_position);
    D_001A4BE0.slope = 0.0f;
    if (0.004f < D_001A4BE0.level_speed) {
        f32 q = D_001A4BE0.displacement.z / D_001A4BE0.level_speed;
        D_001A4BE0.slope = q;
        if (0.5f < q) {
            D_001A4BE0.slope = 0.5f;
        } else if (q < -0.5f) {
            D_001A4BE0.slope = -0.5f;
        }
    }
    if (1.0400001f < D_001A4BE0.speed) {
        func_0038CE20(&D_001A4BE0.displacement, &D_001A4BE0.displacement, 1.0400001f / D_001A4BE0.speed);
        D_001A4BE0.speed = 1.0400001f;
    }
}
/* localdecomp:end func_L08_004D1D30 */
