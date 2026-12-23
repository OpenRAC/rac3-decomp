#include "common.h"

/* localdecomp:start func_L04_00500298 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xF0];
    vu0_v4 fF0;
    u8 pad100[0x74];
    f32 f174;
    f32 f178;
    u8 pad17C[0x14];
    vu0_v4 f190;
    f32 f1A0;
    u8 pad1A4[0xC];
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0xEF];
    u8 f2A7;
    u8 pad2A8[0xC2];
    s16 f36A;
    u8 pad36C[0x188];
    s16 f4F4;
    u8 pad4F6[0x4EA];
    vu0_v4 f9E0;
    u8 pad9F0[0xA44];
    s16 f1434;
    u8 pad1436[0x27A];
    s32 f16B0;
    u8 pad16B4[0xF10];
    s32 f25C4;
    u8 pad25C8[0x4];
    s32 f25CC;
    u8 pad25D0[0x24];
    u8 f25F4;
} Hero_L04_00500298;

__asm__(".extern D_001A4BE0, 16");
extern Hero_L04_00500298 D_001A4BE0;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CED8(void *);
extern void func_0038CFB8(void *, void *, f32);
extern f32 func_L01_004F05F0(void *);
extern void func_L01_00511508(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511588(void *, void *, f32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);

/* Steers the hero's velocity toward his goal speed and direction, changing it by at most amount
   per frame, with up to three times that when reversing. Handles normal and tilted gravity
   separately. */
void func_L04_00500298(f32 max_change) {
    vu0_v4 goal;
    vu0_v4 tmp;
    vu0_v4 current;
    f32 angle;
    f32 speed;
    f32 turn_boost;
    f32 goal_len;
    f32 current_len;

    switch (D_001A4BE0.f25F4) {
    case 0:
        angle = D_001A4BE0.f1A0;
        speed = D_001A4BE0.f1B0;
        if (D_001A4BE0.f25CC == 4 && D_001A4BE0.f4F4 != 0 && D_001A4BE0.f2A7 != 0) {
            speed = 0.100000009f;
        }
        if (D_001A4BE0.f36A != 0 && D_001A4BE0.f25C4 == 14 && 0.0200000014f < speed) {
            speed = 0.0200000014f;
        }
        goal.x = func_0038D098(angle) * speed;
        goal.y = func_0038D0B0(angle) * speed;
        goal.z = D_001A4BE0.fF0.z;
        turn_boost = -(D_001A4BE0.fF0.x * goal.x + D_001A4BE0.fF0.y * goal.y);
        goal_len = func_0038CED8(&goal);
        current_len = func_0038CED8(&D_001A4BE0.fF0);
        if (goal_len == 0.0f || current_len == 0.0f) {
            turn_boost = 0.0f;
        } else {
            turn_boost /= goal_len;
            turn_boost /= current_len;
        }
        if (D_001A4BE0.f25C4 == 0xB0) {
            turn_boost += 0.5f;
        } else {
            turn_boost += 1.0f;
            turn_boost *= 1.5f;
        }
        if (3.0f < turn_boost) {
            turn_boost = 3.0f;
        }
        if (turn_boost < 1.0f) {
            turn_boost = 1.0f;
        }
        vec_sub_ab(&goal, &goal, &D_001A4BE0.fF0);
        max_change *= turn_boost;
        if (max_change < func_0038CED8(&goal)) {
            func_0038CFB8(&goal, &goal, max_change);
        }
        vec_add_ab(&D_001A4BE0.fF0, &D_001A4BE0.fF0, &goal);
        *(vu0_q *)&tmp = *(vu0_q *)&D_001A4BE0.f9E0;
        D_001A4BE0.f1B4 = D_001A4BE0.f178 - func_L01_004F05F0(&tmp);
        if (D_001A4BE0.f1434 != 0 || (D_001A4BE0.f16B0 == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
            D_001A4BE0.f1B4 = D_001A4BE0.f174;
        }
        break;
    case 1:
    case 2:
        *(vu0_q *)&tmp = *(vu0_q *)&D_001A4BE0.f190;
        speed = D_001A4BE0.f1B0;
        func_L01_00511508(&goal, &tmp, 0.0f);
        func_0038CF68(&goal, &goal, speed);
        func_L01_00511508(&current, &D_001A4BE0.fF0, 0.0f);
        turn_boost = -func_0038CE68(&current, &goal);
        goal_len = func_L01_00511408(&goal);
        current_len = func_L01_00511408(&D_001A4BE0.fF0);
        if (goal_len == 0.0f || current_len == 0.0f) {
            turn_boost = 0.0f;
        } else {
            turn_boost /= goal_len;
            turn_boost /= current_len;
        }
        turn_boost += 1.0f;
        turn_boost *= 1.5f;
        if (3.0f < turn_boost) {
            turn_boost = 3.0f;
        }
        if (turn_boost < 1.0f) {
            turn_boost = 1.0f;
        }
        vec_sub_ab(&goal, &goal, &D_001A4BE0.fF0);
        func_L01_00511508(&goal, &goal, 0.0f);
        max_change *= turn_boost;
        if (max_change < func_L01_00511408(&goal)) {
            func_L01_00511588(&goal, &goal, max_change);
        }
        vec_add_ab(&D_001A4BE0.fF0, &D_001A4BE0.fF0, &goal);
        D_001A4BE0.f1B4 = D_001A4BE0.f178;
        if (D_001A4BE0.f1434 != 0 || (D_001A4BE0.f16B0 == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
            D_001A4BE0.f1B4 = D_001A4BE0.f174;
        }
        break;
    default:
        return;
    }
}
/* localdecomp:end func_L04_00500298 */
