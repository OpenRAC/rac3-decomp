#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_004FFC48 */
typedef struct Cam_004C6068 {
    u8 pad0[0x80];
    vu0_v4 position;
    vu0_v4 rotation;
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
    s16 no_cap_timer;
    u8 pad1F2[0x284 - 0x1F2];
    f32 radius;
    u8 pad288[4];
    s32 moby_touched;
    u8 pad290[0x2A7 - 0x290];
    u8 b2A7;
    u8 pad2A8[0x33C - 0x2A8];
    f32 height_above_ground;
    u8 pad340[0x538 - 0x340];
    s32 platform;
    u8 pad53C[0x9E0 - 0x53C];
    vu0_v4 push;
    u8 pad9F0[0x25C4 - 0x9F0];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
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
extern void func_L04_004FE9E0(void);
extern void func_L01_004F02D8(void);
extern f32 func_L01_004F05F0(void *);

/* Moves the hero for this frame: caps his velocity, adds it and any push to his position,
   resolves collision (again after any platform carry) and records how far he actually moved and
   the speeds and slope derived from that. */
void func_L04_004FFC48(void) {
    vu0_v4 start_pos;
    vu0_v4 tmp;
    vu0_v4 up_part;
    s32 state;

    *(vu0_q *)&start_pos = *(vu0_q *)&D_001A4BE0.position;
    func_L01_00511B50(D_001A4BE0.platform, &D_001A4BE0.platform_carry, &D_001A4BE0.rotation);
    state = D_001A4BE0.state;
    if (state == 0x14 || state == 0x5F || state == 0x5C || state == 0xA2 || state == 0x86) {
        if (D_001A4BE0.no_cap_timer == 0) {
            f32 length = func_L01_00511408(&D_001A4BE0.velocity);
            f32 max_move = D_001A4BE0.radius - 0.02f;
            if (max_move < length) {
                func_L01_00511588(&D_001A4BE0.velocity, &D_001A4BE0.velocity, max_move);
            }
        }
        {
            f32 up_speed = func_L01_005114B0(&D_001A4BE0.velocity);
            if (up_speed < 0.0f) {
                f32 ground_drop = -D_001A4BE0.height_above_ground;
                if (up_speed < ground_drop) {
                    f32 min_up_speed = ground_drop - 0.1f;
                    if (up_speed < min_up_speed) {
                        up_speed = min_up_speed;
                    }
                    if (0.0f < up_speed) {
                        up_speed = 0.0f;
                    }
                    func_L01_00511508(&D_001A4BE0.velocity, &D_001A4BE0.velocity, up_speed);
                }
            }
        }
        if (D_001A4BE0.state == 0x14) {
            f32 length = func_0038CEA8(&D_001A4BE0.velocity);
            f32 max_move = D_001A4BE0.radius - 0.02f;
            if (max_move < length) {
                func_0038CE20(&D_001A4BE0.velocity, &D_001A4BE0.velocity, max_move / length);
            }
        }
    } else if (D_001A4BE0.state_type == 0xD) {
    } else if (D_001A4BE0.state_type == 0xE) {
    } else if (state == 0x44) {
    } else if (D_001A4BE0.no_cap_timer == 0) {
        f32 length = func_0038CEA8(&D_001A4BE0.velocity);
        f32 max_move = D_001A4BE0.radius - 0.02f;
        if (max_move < length) {
            func_0038CF68(&D_001A4BE0.velocity, &D_001A4BE0.velocity, max_move);
        }
    }
    vec_add_ab(&D_001A4BE0.position, &D_001A4BE0.position, &D_001A4BE0.velocity);
    /* A one-frame push, cleared once applied. */
    vec_add_ab(&D_001A4BE0.position, &D_001A4BE0.position, &D_001A4BE0.push);
    qzero(&D_001A4BE0.push);
    D_001A4BE0.b2A7 = 0;
    D_001A4BE0.moby_touched = 0;
    if (func_0038CEA8(&D_001A4BE0.platform_carry) <= 0.0001f) {
        func_L01_004F0AB0();
        func_L04_004FE9E0();
        vec_sub_ab(&D_001A4BE0.displacement, &D_001A4BE0.position, &start_pos);
        func_L01_004F02D8();
    } else {
        func_L04_004FE9E0();
    }
    vec_sub_ba(&D_001A4BE0.moved_velocity, &D_001A4BE0.position, &start_pos);
    *(vu0_q *)&D_001A4BE0.level_velocity = *(vu0_q *)&D_001A4BE0.moved_velocity;
    *(vu0_q *)&D_001A4BE0.vertical_velocity = *(vu0_q *)&D_001A4BE0.moved_velocity;
    func_0038CF68(&D_001A4BE0.moved_velocity, &D_001A4BE0.moved_velocity, 1.0f);
    {
        f32 along = func_0038CE68(&D_001A4BE0.moved_velocity, &D_001A4BE0.velocity);
        if (along < 0.0f) {
            along = 0.0f;
        }
        func_0038CF68(&D_001A4BE0.moved_velocity, &D_001A4BE0.velocity, along);
    }
    *(vu0_q *)&tmp = *(vu0_q *)&D_001A4BE0.velocity;
    func_L01_00511320(&tmp, &tmp);
    func_L01_00511320(&D_001A4BE0.level_velocity, &D_001A4BE0.level_velocity);
    func_0038CF68(&D_001A4BE0.level_velocity, &D_001A4BE0.level_velocity, 1.0f);
    {
        f32 along = func_0038CE68(&D_001A4BE0.level_velocity, &tmp);
        if (along < 0.0f) {
            along = 0.0f;
        }
        func_0038CF68(&D_001A4BE0.level_velocity, &tmp, along);
    }
    *(vu0_q *)&up_part = *(vu0_q *)&D_001A4BE0.velocity;
    func_L01_00511588(&up_part, &up_part, 0.0f);
    func_L01_00511588(&D_001A4BE0.vertical_velocity, &D_001A4BE0.vertical_velocity, 0.0f);
    func_0038CF68(&D_001A4BE0.vertical_velocity, &D_001A4BE0.vertical_velocity, 1.0f);
    {
        f32 along = func_0038CE68(&D_001A4BE0.vertical_velocity, &up_part);
        if (along < 0.0f) {
            along = 0.0f;
        }
        func_0038CF68(&D_001A4BE0.vertical_velocity, &up_part, along);
    }
    D_001A4BE0.speed = func_0038CEA8(&D_001A4BE0.moved_velocity);
    D_001A4BE0.level_speed = func_L01_00511408(&D_001A4BE0.moved_velocity);
    *(vu0_q *)&tmp = *(vu0_q *)&D_001A4BE0.moved_velocity;
    D_001A4BE0.forward_speed = func_L01_004F05F0(&tmp);
    D_001A4BE0.up_speed = func_L01_005114B0(&D_001A4BE0.moved_velocity);
    if (D_001A4BE0.forward_speed < 0.0f) {
        D_001A4BE0.forward_speed = 0.0f;
    }
    *(vu0_q *)&tmp = *(vu0_q *)&D_001A4BE0.position;
    if (0.0001f < func_0038CEA8(&D_001A4BE0.platform_carry)) {
        f32 carry_w;
        vec_add_ba(&D_001A4BE0.position, &D_001A4BE0.position, &D_001A4BE0.platform_carry);
        carry_w = D_001A4BE0.platform_carry.w;
        qzero(&D_001A4BE0.platform_carry);
        D_001A4BE0.platform_carry.w = carry_w;
        func_L01_004F0AB0();
        func_L04_004FE9E0();
        vec_sub_ab(&D_001A4BE0.displacement, &D_001A4BE0.position, &start_pos);
        func_L01_004F02D8();
    }
    vec_sub_ba(&D_001A4BE0.carried_move, &D_001A4BE0.position, &tmp);
    D_001A4BE0.carried_distance = func_0038CEA8(&D_001A4BE0.carried_move);
    D_001A4BE0.carried_move.w = D_001A4BE0.platform_carry.w;
    D_001A4BE0.platform_carry.w = 0.0f;
    vec_sub_ba(&D_001A4BE0.displacement, &D_001A4BE0.position, &start_pos);
    D_001A4BE0.slope = 0.0f;
    if (0.004f < D_001A4BE0.level_speed) {
        f32 slope_ratio = D_001A4BE0.displacement.z / D_001A4BE0.level_speed;
        D_001A4BE0.slope = slope_ratio;
        if (0.5f < slope_ratio) {
            D_001A4BE0.slope = 0.5f;
        } else if (slope_ratio < -0.5f) {
            D_001A4BE0.slope = -0.5f;
        }
    }
    if (1.0400001f < D_001A4BE0.speed) {
        func_0038CE20(&D_001A4BE0.displacement, &D_001A4BE0.displacement, 1.0400001f / D_001A4BE0.speed);
        D_001A4BE0.speed = 1.0400001f;
    }
}
/* localdecomp:end func_L04_004FFC48 */
