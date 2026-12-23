#include "common.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct Obj_3543C8 {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} Obj_3543C8;
typedef struct Vars_3543C8 {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} Vars_3543C8;

/* declared by functions of L18_003514B8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L18_00352AF8 */
typedef int u128_00352AF8 __attribute__((mode(TI)));
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_00352AF8;

extern f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CEA8(void *);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L01_0046E078(void *, void *, void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
__asm__(".extern D_L18_001DD358, 8");
extern V_00352AF8 D_L18_001DD358[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L18_001DD388, 4");
extern f32 D_L18_001DD388;
__asm__(".extern D_L18_001DD38C, 4");
extern f32 D_L18_001DD38C;
__asm__(".extern D_L18_001DD390, 4");
extern f32 D_L18_001DD390;
__asm__(".extern D_L18_001DD394, 4");
extern f32 D_L18_001DD394;
__asm__(".extern D_L18_001DD398, 4");
extern f32 D_L18_001DD398;

/* Spawns the exhaust jets from the vehicle's two engine joints (6 and 7), longer the faster it
   goes. */
void func_L18_00352AF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 yaw;
    f32 pitch;
    f32 speed_scale;
    s32 i;
    s32 color_set;
    V_00352AF8 jet_velocity;
    V_00352AF8 nozzle_pos;
    V_00352AF8 jet_pos_a;
    V_00352AF8 jet_pos_b;
    V_00352AF8 jet_pos_c;

    yaw = func_0038DB00(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x2C4));
    pitch = *(f32 *)(pvars + 0x2C8);
    *(u128_00352AF8 *)&jet_velocity = 0;
    speed_scale = func_0038CEA8(pvars + 0x290) / 0.48000002f;
    if (speed_scale > 1.0f) {
        speed_scale = 1.0f;
    } else if (speed_scale < 0.5f) {
        speed_scale = 0.5f;
    }
    color_set = 0;
    for (i = 0; i < 2; i++) {
        func_003C2F58(moby, i == 0 ? 6 : 7, &nozzle_pos);
        nozzle_pos.v[3] = 0.0f;
        *(u128_00352AF8 *)&jet_pos_a = *(u128_00352AF8 *)&nozzle_pos;
        *(u128_00352AF8 *)&jet_pos_b = *(u128_00352AF8 *)&nozzle_pos;
        *(u128_00352AF8 *)&jet_pos_c = *(u128_00352AF8 *)&nozzle_pos;
        func_003C4C18(&jet_pos_a, D_L18_001DD388);
        func_003C4C18(&jet_pos_b, D_L18_001DD388);
        func_003C4C18(&jet_pos_c, D_L18_001DD388);
        func_00382760(&jet_velocity, -(func_003824E0(D_L18_001DD38C, D_L18_001DD390) * 0.020000001f) * speed_scale, pitch, yaw);
        func_L01_0046E078(moby, &jet_pos_a, &jet_velocity, &D_L18_001DD358[color_set][0], 1);
        func_0038CE20(&jet_velocity, &jet_velocity, func_003824E0(D_L18_001DD394, D_L18_001DD398));
        func_L01_0046E078(moby, &jet_pos_b, &jet_velocity, &D_L18_001DD358[color_set][1], 1);
        func_0038CE20(&jet_velocity, &jet_velocity, func_003824E0(D_L18_001DD394, D_L18_001DD398));
        func_L01_0046E078(moby, &jet_pos_c, &jet_velocity, &D_L18_001DD358[color_set][2], 1);
    }
}
/* localdecomp:end func_L18_00352AF8 */

/* localdecomp:start func_L18_00352D30 */
typedef struct {
    u32 flag;
    u8 pad[0x1C];
} E_00352D30;
typedef struct {
    u8 p0[0x2260];
    f32 x2260;
    f32 x2264;
    u8 p2268[0x25C4 - 0x2268];
    s32 x25C4;
} G_00352D30;
extern G_00352D30 D_001A4BE0_00352D30;
extern u8 *D_001D52FC;
extern u8 D_001439F4[];
extern E_00352D30 D_00143A70[];
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L18_00352AF8(u8 *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D750(void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_003C3FC0(void *, void *);

/* Animates the vehicle's moving parts from the pad sticks while the hero rides it (and settles
   them otherwise), then emits the exhaust. */
void func_L18_00352D30(u8 *moby) {
    u8 *pvars;
    u8 *pad;
    f32 flap_a;
    f32 flap_b;
    f32 rudder;
    f32 stick;
    f32 stick_abs;
    f32 z;
    f32 invert_sign;
    f32 t;
    s32 pad_index;

    pvars = *(u8 **)(moby + 0x68);
    flap_a = 0.0f;
    flap_b = 0.0f;
    rudder = 0.0f;
    pad = D_001D52FC;
    if (D_001A4BE0_00352D30.x25C4 != 0x31) {
        func_003C4138((f32 *)(pvars + 0x390), 0.05235988f, 0.0034906587f);
    } else {
        stick = D_001A4BE0_00352D30.x2260;
        stick_abs = fabs_asm(stick);
        if (stick > 0.0f) {
            flap_b = stick_abs * -0.6f;
        } else if (stick < 0.0f) {
            flap_a = stick_abs * -0.6f;
        }
        rudder = stick * 0.3f;
        stick = D_001A4BE0_00352D30.x2264;
        stick_abs = fabs_asm(stick);
        if (stick > 0.0f) {
            z = stick_abs * 0.5f;
            flap_b += z;
            flap_a += z;
        } else if (stick < 0.0f) {
            z = stick_abs * -0.6f;
            flap_b += z;
            flap_a += z;
        }
        pad_index = D_001439F4[0];
        invert_sign = 1.0f;
        if (D_00143A70[pad_index].flag != 0) {
            invert_sign = -1.0f;
        }
        if (pad_index == 0) {
            invert_sign = 1.0f;
        }
        stick = *(f32 *)(pad + 0x100) * invert_sign;
        stick_abs = fabs_asm(stick);
        if (stick > 0.0f) {
            flap_b += stick_abs * -0.6f;
            flap_a += stick_abs * 0.5f;
        } else if (stick < 0.0f) {
            flap_b += stick_abs * 0.5f;
            flap_a += stick_abs * -0.6f;
        }
        if (flap_b > 0.5f) {
            flap_b = 0.5f;
        }
        if (flap_b < -0.6f) {
            flap_b = -0.6f;
        }
        if (flap_a > 0.5f) {
            flap_a = 0.5f;
        }
        if (flap_a < -0.6f) {
            flap_a = -0.6f;
        }
        rudder += stick * 0.3f;
        if (rudder > 0.3f) {
            rudder = 0.3f;
        }
        if (rudder < -0.3f) {
            rudder = -0.3f;
        }
        if (*(s32 *)(pvars + 0x3BC) == 0) {
            t = flap_b;
            flap_b = flap_a;
            flap_a = t;
        }
    }
    func_L18_00352AF8(moby);
    *(f32 *)(pvars + 0x388) = func_0038DB00(*(f32 *)(pvars + 0x388), *(f32 *)(pvars + 0x390));
    *(f32 *)(pvars + 0x38C) = func_0038DAB8(*(f32 *)(pvars + 0x38C), *(f32 *)(pvars + 0x390));
    func_0038D750(pvars + 0xA0, 2, *(f32 *)(pvars + 0x388));
    func_0038D750(pvars + 0xE0, 2, *(f32 *)(pvars + 0x38C));
    func_003C4138((f32 *)(pvars + 0x394), flap_b, 0.034906588f);
    func_003C4138((f32 *)(pvars + 0x39C), flap_a, 0.034906588f);
    func_0038D750(pvars + 0x120, 1, *(f32 *)(pvars + 0x394));
    func_0038D750(pvars + 0x160, 1, *(f32 *)(pvars + 0x39C));
    t = func_0038DAB8(*(f32 *)(pvars + 0x350), *(f32 *)(pvars + 0x2B4));
    func_L01_00448728(pvars + 0x2C4, -t, pvars + 0x3A4, 0.028800001f, 0.21600002f, 0.034906588f, 0);
    func_L01_00448728(pvars + 0x2C8, *(s32 *)(pvars + 0x3BC) != 0 ? -rudder : rudder, pvars + 0x3A8, 0.011520001f, 0.28800002f, 0.034906588f, 0);
    func_003C3FC0(pvars + 0x1A0, pvars + 0x2C0);
    *(u128_t *)(pvars + 0x1E0) = *(u128_t *)(pvars + 0x1A0);
}
/* localdecomp:end func_L18_00352D30 */

/* localdecomp:start func_L18_00353110 */
/* Restores the position saved after last frame's movement: only the height on flat levels, the
   whole position on round worlds. */
void func_L18_00353110(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x368);
    } else {
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x420);
    }
}
/* localdecomp:end func_L18_00353110 */
