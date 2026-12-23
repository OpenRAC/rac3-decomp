/* NTSC-U counterpart of func_L01_004F3BE0 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int s128_004ECCD8 __attribute__((mode(TI)));
typedef struct {
    u8 pad[128];
    s128_004ECCD8 out;
    u8 pad2[9972 - 144];
    s32 idx;
    s32 count;
} St_004ECCD8;
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad_0[0x98];
    f32 yaw;
    u8 pad_9C[0x118 - 0x9C];
    f32 vel_z;
    u8 pad_11C[0x174 - 0x11C];
    f32 speed_own_b;
    u8 pad_178[0x1A0 - 0x178];
    f32 move_angle;
    f32 yaw_rate;
    f32 turn_left;
    u8 pad_1AC[0x1B8 - 0x1AC];
    s32 state_timer;
    u8 pad_1BC[0x3EF - 0x1BC];
    u8 skid;
    u8 pad_3F0[0x1420 - 0x3F0];
    f32 strafe_vec[4];
    u8 pad_1430[0x1434 - 0x1430];
    s16 lockon_strafing;
    u8 lockon_strafe_back;
    u8 pad_1437;
    f32 lockon_strafe_heading;
    u8 pad_143C[0x16B0 - 0x143C];
    s32 camera_mode;
    u8 pad_16B4[0x25C4 - 0x16B4];
    s32 state;
    s32 substate;
    s32 state_type;
    u8 pad_25D0[0x25EC - 0x25D0];
    u8 hold_type;
    u8 pad_25ED[0x25F4 - 0x25ED];
    u8 clavicles_near;
    u8 pad_25F5[0x2838 - 0x25F5];
    f32 stick_mag;
} H_4F2E68;

/* localdecomp:start func_L01_004EFDD8 */
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
typedef struct {
    u8 p0[0x10E0]; f32 f10E0; u8 p10E4[4]; f32 f10E8;
    u8 p10EC[0x1190-0x10EC]; f32 f1190, f1194, f1198;
    u8 p119C[0x1240-0x119C]; f32 f1240;
} Springs_004F3BE0;
extern Springs_004F3BE0 D_L01_002F4580;
void func_L01_004EFDD8(void) {
    if ((*(H_4F2E68 *)&D_001A4BE0).state == 0x40) {
        f32 c = (*(H_4F2E68 *)&D_001A4BE0).yaw_rate * 9.0f;
        f32 speed;
        f32 neg;
        if (c > 0.7f) c = 0.7f;
        else if (c < -0.7f) c = -0.7f;
        c = c * fabs_asm(c) * 1.25f;
        neg = -c;
        D_L01_002F4580.f1240 = neg * 0.2f;
        speed = (*(H_4F2E68 *)&D_001A4BE0).speed_own_b / 0.0500000045f;
        if (speed > 1.0f) speed = 1.0f;
        if (speed < 0.0f) speed = 0.0f;
        D_L01_002F4580.f1240 *= speed;
        D_L01_002F4580.f10E8 = c;
        D_L01_002F4580.f10E0 = neg * 0.35f;
        D_L01_002F4580.f1198 = c * 1.35f;
        D_L01_002F4580.f1194 = fabs_asm(c) * 0.25f;
    } else if ((*(H_4F2E68 *)&D_001A4BE0).state == 0x4B) {
        f32 c = (*(H_4F2E68 *)&D_001A4BE0).turn_left * 1.6f;
        if (c > 1.25f) c = 1.25f;
        else if (c < -1.25f) c = -1.25f;
        D_L01_002F4580.f1240 = -c * 0.52f;
        if (D_L01_002F4580.f1240 > 0.28f) D_L01_002F4580.f1240 = 0.28f;
        else if (D_L01_002F4580.f1240 < -0.28f) D_L01_002F4580.f1240 = -0.28f;
        D_L01_002F4580.f1198 = c * 1.7f;
        D_L01_002F4580.f10E8 = c * 0.58f;
        if (D_L01_002F4580.f1198 > 0.7f) D_L01_002F4580.f1198 = 0.7f;
        else if (D_L01_002F4580.f1198 < -0.7f) D_L01_002F4580.f1198 = -0.7f;
        D_L01_002F4580.f1194 = fabs_asm(c) * 0.2f;
        if (D_L01_002F4580.f1194 > 0.2f) D_L01_002F4580.f1194 = 0.2f;
        else if (D_L01_002F4580.f1194 < -0.2f) D_L01_002F4580.f1194 = -0.2f;
        D_L01_002F4580.f1190 = fabs_asm(c) * 0.16f;
    } else if ((*(H_4F2E68 *)&D_001A4BE0).state_type == 2 || (*(H_4F2E68 *)&D_001A4BE0).state_type == 4) {
        f32 c = (*(H_4F2E68 *)&D_001A4BE0).turn_left;
        if (c > 1.4f) c = 1.4f;
        else if (c < -1.4f) c = -1.4f;
        D_L01_002F4580.f10E8 = c * 0.29f;
        D_L01_002F4580.f1198 = c * 0.87f;
    }
}
/* localdecomp:end func_L01_004EFDD8 */
