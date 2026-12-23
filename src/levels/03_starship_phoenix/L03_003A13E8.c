#include "common.h"
#include "vu0.h"
f32 func_0038D160(f32, f32);
void func_0038D2D0(void *, float);
f32 func_0038DB00(f32, f32);
void func_003D9740(void *, int, int, int, int, float);
f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
void func_L01_0045A7A8(void *, void *, f32);
void func_L03_0032D6B8(void *);
f32 func_L03_0032DC08(s32, void *, void *, f32);
void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
void func_L03_003A16D8(void *);

typedef struct { u8 pad[0x20]; u8 state; u8 pad21[0x47]; s32 *p68; } S_003A17D8;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } G_003A17D8;

/* localdecomp:start func_L03_003A13E8 */

typedef struct {
    char p0[0x130];
    float x130, x134;
    char p1[0x28];
    float x160, x164, x168, x16C;
    char p2[0x18];
    int x188;
    char p3[0x78];
    char x204[0x4C];
    void *x250;
    char p4[0xC];
    float x260, x264;
} S_003A13E8;

typedef struct {
    char p0[0x10];
    float x10, x14;
    char p1[0xE0];
    char xF8[1];
    char p2[0x6F];
    S_003A13E8 *x68;
} S_003A13E8_o;

/* Walks the lobber towards a point 'distance' units from the target, facing the target when bit
   0x10 of pvars+0x188 is set, and staying near its squad moby. */
void func_L03_003A13E8(void *moby, float distance) {
    char destination[16];
    char *yaw;
    char *moby_bytes = moby;
    S_003A13E8 *pvars = *(S_003A13E8 **)(moby_bytes + 0x68);
    if (pvars->x188 & 0x10) {
        float angle;
        yaw = moby_bytes + 0xF8;
        angle = func_0038D160(pvars->x130 - *(float *)(moby_bytes + 0x10), pvars->x134 - *(float *)(moby_bytes + 0x14));
        func_L01_00448890(yaw, pvars->x204, 0, angle, pvars->x164, pvars->x168, pvars->x16C);
    }
    func_L03_0032FAF0(destination, &pvars->x130, pvars->x264, distance);
    {
        float turn = func_0038DB00(pvars->x260, pvars->x264);
        float heading = func_L03_0032DC08(pvars->x250, moby, destination, turn * 0.15f);
        func_L01_0045A7A8(moby, destination, heading);
    }
    func_L03_0032D6B8(moby);
}
/* localdecomp:end func_L03_003A13E8 */

/* localdecomp:start func_L03_003A14D0 */
#include "vu0.h"
typedef struct { u8 pad0[0x130]; vu0_v4 v130; u8 pad140[0x1C0]; void *p300; } P_003A14D0;
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003C4098(void *, void *, void *, f32);
/* Finds the lobber's landing spot: a ground point 4 to 6 units from the weapon towards the
   target. Writes the weapon joint position to 'opt' if given; 'out' is set outright when 'flag'
   is non-zero, otherwise eased towards the new spot. */
void func_L03_003A14D0(void *moby, void *landing_spot, void *launch_pos, s32 snap) {
    P_003A14D0 *pvars = *(P_003A14D0 **)((u8 *)moby + 0x68);
    vu0_v4 weapon_pos;
    vu0_v4 to_target;
    vu0_v4 point;
    vu0_v4 previous;
    f32 distance;
    u8 snap_byte = snap;
    point = pvars->v130;
    func_003C2F58(pvars->p300, 0, &weapon_pos);
    if (launch_pos != 0) *(vu0_v4 *)launch_pos = weapon_pos;
    vec_sub_ab(&to_target, &point, &weapon_pos);
    to_target.z = 0;
    distance = func_0038CEA8(&to_target);
    if (distance > 6.0f) distance = 6.0f;
    else if (distance < 4.0f) distance = 4.0f;
    func_0038CF68(&point, &to_target, distance);
    vec_add_ab(&point, &weapon_pos, &point);
    point.z = func_003C3D30(&point, 0, 0, 0.5f);
    if (snap_byte != 0) {
        *(vu0_v4 *)landing_spot = point;
    } else {
        previous = *(vu0_v4 *)landing_spot;
        func_003C4098(landing_spot, &point, &previous, 0.90400004f);
    }
}
/* localdecomp:end func_L03_003A14D0 */

/* localdecomp:start func_L03_003A1600 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003A1600;
typedef struct { char pad[0x2F0]; V4_003A1600 pos; char pad2[0x304 - 0x300]; float t; } S_003A1600;
extern int D_L03_001D9BE0;
__asm__(".extern D_L03_001D9BE0, 16");
int func_0038DBD8(float, int, int);
void func_L01_004C70A8(void *, void *, void *, int, float);

/* Draw callback: draws the pulsing landing marker just above the spot at pvars+0x2F0. */
void func_L03_003A1600(void *moby) {
    S_003A1600 *pvars = *(S_003A1600 **)((char *)moby + 0x68);
    V4_003A1600 marker_pos;
    int colors[2];
    float phase, pulse, g;
    marker_pos = pvars->pos;
    marker_pos.z += 0.15f;
    phase = pvars->t + 0.072000004f;
    pvars->t = phase;
    if (2.0f < phase) {
        pvars->t = phase - 2.0f;
    }
    colors[0] = 0x80802020;
    pulse = pvars->t;
    colors[1] = func_0038DBD8(pulse < 1.0f ? pulse : 2.0f - pulse, 0x80A0A0A0, 0x80202080);
    func_L01_004C70A8(&marker_pos, &D_L03_001D9BE0, colors, 1, 1.0f);
}
/* localdecomp:end func_L03_003A1600 */

/* localdecomp:start func_L03_003A16D8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003A16D8;
typedef struct { unsigned char pad0[0x308]; float t; unsigned char pad30C[6]; unsigned char a; } S_003A16D8;
typedef struct { float pad[10]; float f28; float pad2c; V4_003A16D8 pos; } L_003A16D8;

/* Draw callback: draws a ring on the ground under the lobber, scrolling its texture; opacity
   follows the counter at pvars+0x312. */
void func_L03_003A16D8(void *moby) {
    S_003A16D8 *pvars = *(S_003A16D8 **)((char *)moby + 0x68);
    L_003A16D8 ring;
    float scroll;
    func_0038D2D0(&ring, 0.75f);
    ring.pos = *(V4_003A16D8 *)((char *)moby + 0x10);
    ring.f28 = -0.85f;
    ring.pos.z += 0.85f;
    scroll = pvars->t + 0.096f;
    pvars->t = scroll;
    if (1.0f < scroll) {
        pvars->t = scroll - 1.0f;
    }
    func_003D9740(&ring, 0x28, ((int)(pvars->a / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, pvars->t);
}
/* localdecomp:end func_L03_003A16D8 */

/* localdecomp:start func_L03_003A17D8 */
extern u8 D_001A4C60[];
extern u8 D_0014271D[];
extern s32 D_00142C14[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 D_L03_001DF2D0;
__asm__(".extern D_L03_001DF2D0, 16");
extern f32 D_L03_001DF2D8;
__asm__(".extern D_L03_001DF2D8, 16");
extern s32 D_L03_002D09B0[];
__asm__(".extern D_L03_002D09B0, 16");
extern G_003A17D8 *D_001D52FC_sda_003A17D8;
__asm__(".extern D_001D52FC_sda_003A17D8, 4");
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_005003D0(s32, s32);
extern void func_L03_0032CED0(void *);
extern s32 func_L03_003A1CD8();
extern void func_L03_003A1A78();
extern void func_L01_004450F0(void *, s32, s32);

/* Update for a pad the hero stands on: offers a prompt (message 0xA24) and on the confirm press
   probably fades the screen out and back around moving the hero; state 6 runs func_L03_0032CED0
   on a linked moby. Also activates another moby while the hero is in a cuboid and a progress
   flag allows it. */
void func_L03_003A17D8(S_003A17D8 *moby) {
    s32 *pvars;
    u8 *linked_moby;
    func_L03_003A1A78(moby);
    pvars = moby->p68;
    if (D_0014271D[0] != 0 && !(D_00142C14[2] & 0x20000000)
        && func_00382380(D_001A4C60, pvars[1], 0) != 0) {
        linked_moby = D_L03_001DF99C + (pvars[2] << 8);
        func_L01_00456230(linked_moby, 1);
        (*(void (**)(void *))(linked_moby + 0x64))(linked_moby);
    }
    switch (moby->state) {
    case 1:
        if (func_L03_003A1CD8(moby) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        func_L01_00452560(0, 12, 0xA24, 1, 0, 0, 0);
        if (D_L03_002D09B0[0] == 12 && (D_001D52FC_sda_003A17D8->f1A4 & 0x10)) {
            func_L01_004450F0(moby, 5, -1);
        } else if (func_L03_003A1CD8(moby) == 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 3:
        D_L03_001DF2D0 = D_L03_001DF2D0 - 0.120000005f;
        if (D_L03_001DF2D0 < 0.0f) {
            D_L03_001DF2D0 = 0.0f;
            func_L01_005003D0(0, 1);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 5:
        D_L03_001DF2D0 = D_L03_001DF2D0 + 0.120000005f;
        if (D_L03_001DF2D0 >= 1.0f) {
            D_L03_001DF2D0 = 1.0f;
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        func_L03_0032CED0(D_L03_001DF99C + (pvars[0] << 8));
        func_L01_004450F0(moby, 1, -1);
        break;
    case 7:
        D_L03_001DF2D0 = D_L03_001DF2D0 - 0.120000005f;
        if (D_L03_001DF2D0 <= 0.0f) {
            func_L01_005003D0(0, 1);
            D_L03_001DF2D0 = 0.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 8:
        D_L03_001DF2D8 = D_L03_001DF2D8 - 0.036000002f;
        if (D_L03_001DF2D8 <= 0.0f) {
            func_L01_005003D0(0, 1);
            D_L03_001DF2D8 = 0.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A17D8 */

/* localdecomp:start func_L03_003A1A78 */
extern u8 D_00142CA0[];
extern u8 D_00142D40[];
__asm__(".extern D_00142D40, 16");
__asm__(".extern D_00142CA0, 16");
__asm__(".extern D_00142765, 16");
extern u8 D_00142765[];
extern s32 D_L03_00235A00[];
extern f32 D_L03_001DF5B0;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad2[0x47]; f32 *p68; } S_003A1A78;
void func_0039EF28(void);
void func_L03_0040F9E8(s32);
void func_L03_004F54E0(s32);
s32 func_L01_0044CD60(s32);
void func_L01_004450F0(void *, s32, s32);

/* First-frame setup for that pad: if the player has item 0xB or 0x14 (outside a finished
   progress flag), takes both away, equips item 9 and may start at state 5; otherwise state 1. */
void func_L03_003A1A78(S_003A1A78 *moby) {
    u8 *owned;
    if (moby->f20 == 0) {
        moby->p68[3] = D_L03_001DF5B0;
        owned = D_00142CA0;
        if ((owned[0xB] != 0 || owned[0x14] != 0) && D_00142765[0] == 0) {
            owned[0xB] = 0;
            D_00142D40[0xB] = 0;
            func_0039EF28();
            func_L03_0040F9E8(0xB);
            func_L03_004F54E0(0xB);
            owned[0x14] = 0;
            D_00142D40[0x14] = 0;
            func_0039EF28();
            func_L03_0040F9E8(0x14);
            func_L03_004F54E0(0x14);
            func_L01_0044CD60(9);
            if (D_L03_00235A00[0] != 0) {
                func_L01_004450F0(moby, 5, -1);
                return;
            }
        }
        func_L01_004450F0(moby, 1, -1);
    }
}
/* localdecomp:end func_L03_003A1A78 */

/* localdecomp:start func_L03_003A1B70 */
typedef struct { char pad[0xC]; float f; } S_003A1B70;
extern float D_L03_001DF5B0;
__asm__(".extern D_L03_001DF5B0, 16");
extern float D_001DF2D8_sda;
__asm__(".extern D_001DF2D8_sda, 4");
void func_L01_005003D0(int, int);
void func_L03_003A1C60(void *, void *, void *);
void func_L01_004F50C8(void *, void *, int, int);
void func_L03_003A2B48(void);
void func_L01_004450F0(void *, int, int);

/* Puts the hero at moby 'a' in state 0x74. Mode 0 moves him and sets the moby to state 3; mode 1
   also remembers the saved value from pvars, restores the hero's opacity and starts the state 8
   fade. */
void func_L03_003A1B70(void *exit_moby, int mode) {
    S_003A1B70 *pvars = *(S_003A1B70 **)((char *)exit_moby + 0x68);
    char pos_and_rot[0x20];
    func_L01_005003D0(0x74, 1);
    if (mode == 0) {
        func_L03_003A1C60(exit_moby, pos_and_rot, pos_and_rot + 0x10);
        func_L01_004F50C8(pos_and_rot, pos_and_rot + 0x10, 0x74, 1);
        func_L01_004450F0(exit_moby, 3, -1);
    } else if (mode == 1) {
        D_L03_001DF5B0 = pvars->f;
        func_L03_003A1C60(exit_moby, pos_and_rot, pos_and_rot + 0x10);
        func_L01_004F50C8(pos_and_rot, pos_and_rot + 0x10, 0x74, 1);
        func_L03_003A2B48();
        D_001DF2D8_sda = 0.6f;
        func_L01_004450F0(exit_moby, 8, -1);
    }
}
/* localdecomp:end func_L03_003A1B70 */

/* localdecomp:start func_L03_003A1C60 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; u128_t v; u8 pad20[0xD8]; f32 fF8; } S_003A1C60;
typedef struct { f32 x, y, z, w; } V_003A1C60;
extern f32 func_0038DAB8(f32, f32);
/* Writes where the hero should appear at moby 'a': position 'b' is the moby's position raised
   0.2, rotation 'c' is zero but for a yaw facing opposite to the moby's. */
void func_L03_003A1C60(void *moby_ptr, void *out_pos, void *out_rot) {
    S_003A1C60 *moby = moby_ptr;
    V_003A1C60 *pos = out_pos;
    V_003A1C60 *rot = out_rot;
    qzero(rot);
    rot->z = func_0038DAB8(moby->fF8, 3.14159274f);
    *(u128_t *)pos = moby->v;
    pos->z += 0.2f;
}
/* localdecomp:end func_L03_003A1C60 */

/* localdecomp:start func_L03_003A1CD8 */
typedef struct { s32 x0; u8 pad4[0x20]; s32 x24; } S_003A1CD8a;
typedef struct { u8 pad0[0x35C]; s32 x35C; s32 x360; u8 pad364[0x2280]; u8 x25E4; u8 pad25E5[0x2A7]; s16 x288C; } S_003A1CD8b;
extern S_003A1CD8a D_L03_002E52F0;
extern u16 D_00143954[];
extern S_003A1CD8b D_001A4BE0;

/* Returns 1 if the hero (as Ratchet) is standing on the given moby and can interact with it,
   with no speech or other hold-up in progress. */
s32 func_L03_003A1CD8(s32 moby) {
    s32 result = 0;
    if ((D_L03_002E52F0.x0 == 0 && D_L03_002E52F0.x24 == -1) || D_00143954[0] == 0) {
        if (D_001A4BE0.x360 != 0 && D_001A4BE0.x35C == moby && D_001A4BE0.x25E4 == 0) {
            result = D_001A4BE0.x288C == 0;
        }
    }
    return result;
}
/* localdecomp:end func_L03_003A1CD8 */
