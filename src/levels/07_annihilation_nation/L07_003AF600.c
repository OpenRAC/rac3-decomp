#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AF600 */
void func_0038CB78(s32, s32, s32);
void func_L01_0043A430(void *, s32, s32);
void func_L01_004450F0(void *, s32, s32);
void func_L01_004AA760(s32, void *);

/* Sets up the moby in state 0: clears a 0x40-byte block at pvars+0x90, hooks it to joint 0,
   stops the class's sounds and moves to state 1. */
void func_L07_003AF600(void *moby) {
    s32 joint_layer;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        joint_layer = (*(s32 *)((u8 *)moby + 0x68)) + 0x90;
        func_0038CB78(joint_layer, 0, 0x40);
        func_L01_0043A430(moby, 0, joint_layer);
        func_L01_004AA760(1, moby);
        func_L01_004450F0(moby, 1, -1);
    }
}
/* localdecomp:end func_L07_003AF600 */

/* localdecomp:start func_L07_003AF678 */
typedef struct {
    u8 pad[0x144];
    void *w144;
    s32 w148;
} Pool_003AF678;
extern u8 D_L07_001E1EC0[];

extern s32 func_L01_00456250(void *);
extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern void func_L01_00404A10(void *, void *);
extern void func_L07_003AFC10(void *);

/* Per-frame bookkeeping for the moby: looks for a target in states 2 and 3 or when triggered,
   queues its effect draw while drawn, and claims the slot at camera+0x144 in states 2 to 5
   (releasing it otherwise). */
void func_L07_003AF678(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if ((u32)(moby[0x20] - 2) < 2 || func_L01_00456250(moby) != 0) {
        func_L01_00456C98(moby, 0.0f, 0.0f, 1.0f, *(s32 *)(pvars + 0xD0), 0, 1, 0, 0, 1,
                          0, 0, 0);
    }
    if (moby[0x31] != 0) {
        func_L01_00404A10(func_L07_003AFC10, moby);
    }
    if ((u32)(moby[0x20] - 2) < 4) {
        if (((Pool_003AF678 *)D_L07_001E1EC0)->w144 == 0) {
            ((Pool_003AF678 *)D_L07_001E1EC0)->w144 = moby;
            ((Pool_003AF678 *)D_L07_001E1EC0)->w148 = 0;
        }
    } else {
        if (((Pool_003AF678 *)D_L07_001E1EC0)->w144 == moby) {
            ((Pool_003AF678 *)D_L07_001E1EC0)->w144 = 0;
        }
    }
}
/* localdecomp:end func_L07_003AF678 */

/* localdecomp:start func_L07_003AF758 */
extern s32 D_001A71A4[];
extern s32 func_L01_00456250(void *);
/* Returns 1 when the halfword at pvars+0x44 is 1 and the moby is triggered, otherwise 0. Always
   0 while the hero is in state 0x74. */
s32 func_L07_003AF758(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 result;
    if (D_001A71A4[0] == 0x74) {
        return 0;
    }
    result = *(s16 *)(pvars + 0x44);
    if (result != 1) {
        return 0;
    }
    if (func_L01_00456250(moby) == 0) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L07_003AF758 */

/* localdecomp:start func_L07_003AF7B8 */
extern void func_0038D750(void *, s32, f32);
extern void func_0038D688(void *, void *, void *);
/* Builds a rotation about axis 1 and multiplies it into the quaternion at pvars+0xA0; the angle
   is probably passed through from the caller. */
void func_L07_003AF7B8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 quat[4];
    ((void (*)(void *, s32))func_0038D750)(quat, 1);
    func_0038D688(pvars + 0xA0, pvars + 0xA0, quat);
}
/* localdecomp:end func_L07_003AF7B8 */

/* localdecomp:start func_L07_003AF7F8 */
typedef int Q_003AF7F8 __attribute__((mode(TI)));
/* Turns the moby's yaw and pitch smoothly towards the point at pvars+0x30, taken 0.75 lower than
   stored. */
void func_L07_003AF7F8(u8 *moby) {
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_L01_00448728(s32, f32, s32, f32, f32, f32, s32);
    Q_003AF7F8 target;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 yaw, pitch;
    target = *(Q_003AF7F8 *)(pvars + 0x30);
    ((f32 *)&target)[2] += -0.75f;
    yaw = func_0038DB00(func_0038D160(((f32 *)&target)[0] - *(f32 *)(moby + 0x10),
                                  ((f32 *)&target)[1] - *(f32 *)(moby + 0x14)), 1.57079637f);
    pitch = func_0038D160(func_0038CF38(moby + 0x10, &target),
                         ((f32 *)&target)[2] - *(f32 *)(moby + 0x18));
    func_L01_00448728((s32)(moby + 0xF8), yaw, (s32)(pvars + 0xDC), 0.000720000069f, 0.0144000007f, 0.0f, 0);
    func_L01_00448728((s32)(moby + 0xF0), pitch, (s32)(pvars + 0xD8), 0.000720000069f, 0.0144000007f, 0.0f, 0);
}
/* localdecomp:end func_L07_003AF7F8 */

/* localdecomp:start func_L07_003AF920 */
#include "vu0.h"
extern f32 D_L07_001DE438, D_L07_001DE43C, D_L07_001DE440;
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE438, 4");
__asm__(".extern D_L07_001DE43C, 4");
__asm__(".extern D_L07_001DE440, 4");
/* Fires one bolt from joint 1 along the joint's axis and draws the muzzle flash: four glows and
   three particle bursts. */
void func_L07_003AF920(u8 *moby) {
    extern void func_003C2EC0(void *, s32, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L07_003CAE10(void *, void *, void *, s32, s32, s32, u32, f32, f32);
    extern void func_L01_0046B458(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void func_L01_00470C78(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 matrix[4], velocity, joint_position, bolt_target, bolt_start, flash_position;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_003C2EC0(moby, 1, matrix);
    *(vu0_q *)&velocity = *(vu0_q *)&matrix[1];
    *(vu0_q *)&joint_position = *(vu0_q *)&matrix[3];
    func_0038CF68(&velocity, &velocity, D_L07_001DE438 * 0.020000001415610313f);
    *(vu0_q *)&bolt_start = *(vu0_q *)&matrix[3];
    *(vu0_q *)&flash_position = *(vu0_q *)&matrix[3];
    vec_add_ab(&bolt_target, &bolt_start, &velocity);
    func_L07_003CAE10(&bolt_start, &velocity, moby, 0, 0, -1, 0xFFFFFFFFu, D_L07_001DE43C, (f32)pvars[0x64]);
    func_L01_0046B458(&flash_position, 7, 0xBF204080, 2, 1, D_L07_001D66B0, 1, D_L07_001DE440 * 7.0f, 0.1f, 0.0f);
    func_L01_0046B458(&flash_position, 7, 0xBF2040A0, 2, -1, D_L07_001D66B0, 1, D_L07_001DE440 * 5.0f, 0.1f, 0.0f);
    func_L01_0046B458(&flash_position, 7, 0xC0FFFFFF, 2, 1, D_L07_001D66B0, 1, D_L07_001DE440 * 3.5f, 0.1f, 0.0f);
    func_L01_0046B458(&flash_position, 7, 0xB0FFFFFF, 2, -1, D_L07_001D66B0, 1, D_L07_001DE440 * 2.5f, 0.1f, 0.0f);
    func_L01_00470C78(&flash_position, 6, 0x46787878, 2, 2, D_L07_001D66B0, 0, 2, 6, 1, 1.08f, 0.8400000333786011f);
    func_L01_00470C78(&flash_position, 8, 0x46787878, 2, -1, D_L07_001D66B0, 1, 2, 6, 1, 2.0400002002716064f, 0.8400000333786011f);
    func_L01_00470C78(&flash_position, 8, 0x2D787878, 2, 1, D_L07_001D66B0, 1, 2, 6, 1, 2.4000000953674316f, 1.8000000715255737f);
}
/* localdecomp:end func_L07_003AF920 */

/* localdecomp:start func_L07_003AFC10 */
typedef int Quad_003AFC10 __attribute__((mode(TI)));
/* Draw callback: scrolls the phase at pvars+0xE0 (wrapping at 7) and draws two rings around the
   moby, scaled 2.2 times. */
void func_L07_003AFC10(void *moby) {
    extern void func_0038CC88(void *, void *, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003D9740(void *, s32, u32, s32, s32, f32);
    Quad_003AFC10 matrix[4];
    u8 *moby_bytes = moby;
    u8 *pvars = *(u8 **)(moby_bytes + 0x68);
    *(f32 *)(pvars + 0xE0) += 0.066f;
    if (*(f32 *)(pvars + 0xE0) >= 7.0f)
        *(f32 *)(pvars + 0xE0) -= 7.0f;
    func_0038CC88(matrix, moby_bytes + 0xC0, 0x30);
    matrix[3] = *(Quad_003AFC10 *)(moby_bytes + 0x10);
    func_0038CE20(matrix, matrix, 2.2f);
    func_0038CE20(matrix + 1, matrix + 1, 2.2f);
    func_0038CE20(matrix + 2, matrix + 2, 2.2f);
    func_003D9740(matrix, 0x15, 0x20FF8080, 8, 1, *(f32 *)(pvars + 0xE0));
    func_003D9740(matrix, 0x2B, 0x20FF8080, 8, 1, *(f32 *)(pvars + 0xE0));
}
/* localdecomp:end func_L07_003AFC10 */

/* localdecomp:start func_L07_003AFD10 */
typedef struct {
    u8 pad[0x80];
    f32 x, y;
} Hero_003AFD10;
extern Hero_003AFD10 D_001A4BE0_003AFD10;
extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern s32 func_L07_003B05B0(void *);
extern void func_003C2880(void *);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_00448890(char *a0, char *a1, int a2, float f12, float f13,
                              float f14, float f15);
extern void func_L07_003B0738(u8 *);
extern void func_L07_003B0660(u8 *);
extern void func_L01_00404A10(void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_0038CF68_003AFD10(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_003AA018(void *, void *, void *, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L07_003B0970(u8 *);

static __inline__ void release_003AFD10(u8 *self, u8 *p) {
    s32 index = *(s32 *)(p + 0x7C);
    if (index != -1) {
        u8 *slot = D_001A30B0 + index * 128;
        if (*(u8 **)(slot + 0xDC) == self && slot[0xD0])
            func_003A4F28(index);
    }
    *(s32 *)(p + 0x7C) = -1;
}

/* State machine of a turret that wakes when the hero comes near, turns towards him (at most 45
   degrees either side of its home yaw), charges for 50 frames and fires a beam, then recovers.
   It goes back to rest when the hero leaves its range or shape group. */
void func_L07_003AFD10(u8 *moby) {
    vu0_v4 muzzle_position, beam_direction;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 aim_angle;

    if (func_L07_003B05B0(moby)) {
        func_003C2880(moby);
        return;
    }
    /* pvars+0x7C is the handle of the sound playing for the current state, -1 for none;
       pvars+0xA0 is a frame timer. */
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby) && moby[0x43] != 0)
            func_003C3A10(moby, 0, 0, 8);
        if (*(s32 *)(pvars + 0x80) != -1 ? func_L01_00456500(D_001A4C60, *(s32 *)(pvars + 0x80))
                                     : func_0038CF38(moby + 0x10, D_001A4C60) < *(f32 *)(pvars + 0x84))
            func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            s32 index = *(s32 *)(pvars + 0x7C);
            u8 *slot;
            if (index == -1 || (slot = D_001A30B0 + index * 128, *(u8 **)(slot + 0xDC) != moby) || !slot[0xD0])
                *(s32 *)(pvars + 0x7C) = ((s32 (*)(s32, s32, void *))func_003A52A0)(3, 4, moby);
            if (moby[0x43] != 1)
                func_003C3A10(moby, 1, 0, 0);
        }
        if (moby[0x60] & 2) {
            release_003AFD10(moby, pvars);
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) && moby[0x43] != 2)
            func_003C3A10(moby, 2, 0, 0);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x90)) <= 0.017453292f)
            func_L01_004450F0(moby, 7, -1);
        else
            ((void (*)(void *, void *, f32, f32, f32, f32, s32))func_L01_00448890)(moby + 0xF8, pvars + 0x94, *(f32 *)(pvars + 0x90), 0.004f, 0.004f, 0.6f, 0);
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            s32 index = *(s32 *)(pvars + 0x7C);
            u8 *slot;
            if (index == -1 || (slot = D_001A30B0 + index * 128, *(u8 **)(slot + 0xDC) != moby) || !slot[0xD0])
                *(s32 *)(pvars + 0x7C) = ((s32 (*)(s32, s32, void *))func_003A52A0)(0, 4, moby);
            if (moby[0x43] != 2)
                func_003C3A10(moby, 2, 0, 0);
            *(s32 *)(pvars + 0xA0) = 50;
        }
        aim_angle = func_0038DB00(func_0038D160(D_001A4BE0_003AFD10.x - *(f32 *)(moby + 0x10),
                                            D_001A4BE0_003AFD10.y - *(f32 *)(moby + 0x14)),
                              *(f32 *)(pvars + 0x90));
        if (aim_angle > 0.7853982f)
            aim_angle = 0.7853982f;
        else if (aim_angle < -0.7853982f)
            aim_angle = -0.7853982f;
        aim_angle = func_0038DAB8(*(f32 *)(pvars + 0x90), aim_angle);
        ((void (*)(void *, void *, f32, f32, f32, f32, s32))func_L01_00448890)(moby + 0xF8, pvars + 0x94, aim_angle, 0.004f, 0.004f, 0.6f, 0);
        func_L07_003B0738(moby);
        func_L01_00404A10(func_L07_003B0660, moby);
        if (func_0038CAD0(pvars + 0xA0)) {
            release_003AFD10(moby, pvars);
            func_L01_004450F0(moby, 5, -1);
        } else {
            aim_angle = func_0038DBA0(func_0038D160(D_001A4BE0_003AFD10.x - *(f32 *)(moby + 0x10),
                                                D_001A4BE0_003AFD10.y - *(f32 *)(moby + 0x14)),
                                  *(f32 *)(pvars + 0x90));
            if (aim_angle > 1.5707964f || *(s32 *)(pvars + 0x88) != -1) {
                if (func_L01_00456500(&D_001A4BE0_003AFD10.x, *(s32 *)(pvars + 0x88)))
                    break;
            } else if (!(func_0038CF38(moby + 0x10, &D_001A4BE0_003AFD10.x) > *(f32 *)(pvars + 0x8C))) {
                break;
            }
            release_003AFD10(moby, pvars);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            s32 index = *(s32 *)(pvars + 0x7C);
            u8 *slot;
            if (index == -1 || (slot = D_001A30B0 + index * 128, *(u8 **)(slot + 0xDC) != moby) || !slot[0xD0])
                *(s32 *)(pvars + 0x7C) = ((s32 (*)(s32, s32, void *))func_003A52A0)(1, 4, moby);
            if (moby[0x43] != 3)
                func_003C3A10(moby, 3, 0, 0);
            *(s32 *)(pvars + 0xA0) = 50;
            func_0038CF68_003AFD10(&beam_direction, moby + 0xC0, 1.0000001f);
            func_003C2F58(moby, 1, &muzzle_position);
            func_L01_003AA018(moby, &beam_direction, &muzzle_position, 1, (f32)pvars[0x44]);
        }
        if (func_0038CAD0(pvars + 0xA0)) {
            release_003AFD10(moby, pvars);
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            pvars[0xA8] = 1;
            if (moby[0x43] != 4)
                func_003C3A10(moby, 4, 0, 0);
        }
        if (moby[0x60] & 2)
            func_L01_004450F0(moby, 7, -1);
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            s32 index = *(s32 *)(pvars + 0x7C);
            u8 *slot;
            if (index == -1 || (slot = D_001A30B0 + index * 128, *(u8 **)(slot + 0xDC) != moby) || !slot[0xD0])
                *(s32 *)(pvars + 0x7C) = ((s32 (*)(s32, s32, void *))func_003A52A0)(3, 4, moby);
            if (moby[0x43] != 0)
                func_003C3A10(moby, 0, 0, 8);
            *(s32 *)(pvars + 0xA0) = 10;
        }
        if (pvars[0xA8])
            func_L07_003B0970(moby);
        if (func_0038CAD0(pvars + 0xA0)) {
            release_003AFD10(moby, pvars);
        }
        break;
    }
}
/* localdecomp:end func_L07_003AFD10 */

/* localdecomp:start func_L07_003B0458 */
void func_L07_003B0530(void *);

/* One-time setup in state 0: remembers the current yaw as the home yaw, initializes a few flags
   and counters, then switches the turret off. */
void func_L07_003B0458(void *moby) {
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        u8 *pvars;
        u8 *flag_byte;
        s32 i;

        f32 yaw;
        u8 enabled;

        pvars = (u8 *)(*(s32 *)((u8 *)moby + 0x68));
        yaw = *(f32 *)((u8 *)moby + 0xF8);
        enabled = 1;
        pvars[0x3E] = 3;
        *(f32 *)(pvars + 0x90) = yaw;
        flag_byte = pvars + 0x44;
        pvars[0x3F] = 0;
        pvars[0x64] = 0;
        *(s32 *)(pvars + 0x94) = 0;
        i = 0;
        do {
            *flag_byte = enabled;
            flag_byte--;
            i--;
        } while (i >= 0);
        func_L07_003B0530(moby);
    }
}
/* localdecomp:end func_L07_003B0458 */

/* localdecomp:start func_L07_003B04C8 */
/* If the flag byte at pvars+0x70+a1 is set, switches the turret on: makes it visible and solid
   again and moves it to state 1. */
void func_L07_003B04C8(u8 *moby, s32 a1) {
    u8 *pvars;
    u8 *moby_class;
    s32 old_mode;
    s32 mode;
    s32 collision;

    pvars = *(u8 **)(moby + 0x68);
    if (*(u8 *)(pvars + a1 + 0x70) != 0) {
        old_mode = *(u16 *)(moby + 0x34);
        moby_class = *(u8 **)(moby + 0x24);
        mode = old_mode & 0xFFBE;
        *(u16 *)(moby + 0x34) = mode;
        mode = mode | (*(u16 *)(moby_class + 0x44) & 0x1000);
        *(u16 *)(moby + 0x34) = mode;
        mode = mode & 0xFFFD;
        collision = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) = mode;
        *(s32 *)(moby + 0x98) = collision;
        pvars[0xA8] = 0;
        func_L01_004450F0(moby, 1, -1);
    }
}
/* localdecomp:end func_L07_003B04C8 */

/* localdecomp:start func_L07_003B0530 */
void func_L01_004AA7E8(void *, s32);
void func_L01_004450F0(void *, s32, s32);

/* Switches the turret off: removes its collision, hides it, stops its sounds, restores the home
   yaw and moves it to state 8. */
void func_L07_003B0530(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars;

    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x43) & 0xEFFF;
    *(u8 *)(moby + 0xA8) = 0xFF;
    func_L01_004AA7E8(moby, 1);
    *(f32 *)(moby + 0xF8) = *(f32 *)(pvars + 0x90);
    *(s32 *)(pvars + 0x94) = 0;
    func_L01_004450F0(moby, 8, -1);
}
/* localdecomp:end func_L07_003B0530 */

/* localdecomp:start func_L07_003B05A0 */
/* Returns 1 when the moby is in state 7 or 8. */
s32 func_L07_003B05A0(void *moby) {
    return (u32) ((*(u8 *)((u8 *)moby + 0x20)) - 7) < 2U;
}
/* localdecomp:end func_L07_003B05A0 */

/* localdecomp:start func_L07_003B05B0 */
s32 func_L01_00447490(void *, s32, s32);
void func_L01_00456BD0(void *, s32);
void func_L07_003B0458(void *);

/* Shared start of the turret's update: initializes it in state 0, and in states 4 and 5
   (charging and firing) lets it be hit, which sends it to state 6. Always returns 0. */
s32 func_L07_003B05B0(void *moby) {
    s32 state = *(u8 *)((u8 *)moby + 0x20);

    if (state == 0) {
        func_L07_003B0458(moby);
        return 0;
    }
    state -= 4;
    if ((u8)state >= 2) {
        *(u8 *)((u8 *)moby + 0xA8) = 0xFF;
        *(u16 *)((u8 *)moby + 0x34) &= 0xEFFF;
        return 0;
    }
    {
        s32 damage;

        *(u16 *)((u8 *)moby + 0x34) |= 0x1000;
        damage = func_L01_00447490(moby, 0x30000, 0);
        if (damage != 0) {
            *(u8 *)((u8 *)moby + 0xA8) = 0xFF;
            func_L01_004450F0(moby, 6, -1);
        }
        func_L01_00456BD0(moby, 3);
        return 0;
    }
}
/* localdecomp:end func_L07_003B05B0 */

/* localdecomp:start func_L07_003B0660 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B0660;

extern void func_003C2F58(void *, s32, void *);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback: draws two glows at joint 1 that grow as the charge timer at pvars+0xA0 runs
   down from 50. */
void func_L07_003B0660(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_003B0660 muzzle_position;
    f32 size;
    f32 inner_size;

    size = (1.0f - (f32) * (s32 *)(pvars + 0xA0) / 50.0f) * 3.0f;
    func_003C2F58(moby, 1, &muzzle_position);
    func_003D9508(&muzzle_position, 0x31, 0x60208040, 1, size, 0.5f, func_00382538());
    inner_size = size * 0.4f;
    func_003D9508(&muzzle_position, 0x31, 0x7F208040, 1, inner_size, 0.5f, func_00382538());
}
/* localdecomp:end func_L07_003B0660 */

/* localdecomp:start func_L07_003B0738 */
#include "vu0.h"

typedef struct V4_3B0738 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_3B0738;
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Spawns the charge-up sparks: rays starting around joint 1 and flying into it, more of them and
   from farther out as the timer at pvars+0xA0 runs down. */
void func_L07_003B0738(u8 *moby) {
    V4_3B0738 offset;
    V4_3B0738 position;
    u8 *pvars;
    f32 charge;
    f32 radius;
    f32 yaw;
    s32 count;
    s32 i;
    s32 lifetime;

    pvars = *(u8 **)(moby + 0x68);
    charge = 1.0f - (f32) * (s32 *)(pvars + 0xA0) / 50.0f;
    count = (s32)(charge * 4.0f + 2.0f);
    radius = (charge * 0.8f + 0.2f) * 12.0f;
    for (i = 0; i < count; i++) {
        {
            yaw = func_0038DAB8(*(f32 *)(moby + 0xF8), func_003824E0(-0.7853982f, 0.7853982f));
            func_00382760(&offset, radius, yaw, func_003824E0(-0.7853982f, 0.7853982f));
            func_003C2F58(moby, 1, &position);
            if (*(s32 *)(pvars + 0xA0) < (func_00382498(0x14, 0x28) * 5 + 2) / 6) {
                lifetime = *(s32 *)(pvars + 0xA0);
            } else {
                lifetime = (func_00382498(0x14, 0x28) * 5 + 2) / 6;
            }
            vec_add_ab(&position, &position, &offset);
            func_0038CE20(&offset, &offset, -1.0f / (f32)lifetime);
            func_L01_00474078(&position, &offset, lifetime, 0.15f, 0.75f, 1.2f, 1.0f, 0x8020FF40, 0x40A0FFA0, 0, 0);
        }
    }
}
/* localdecomp:end func_L07_003B0738 */

/* localdecomp:start func_L07_003B0970 */
#include "vu0.h"
extern s32 D_L07_001DEF40;
/* Every fourth frame, puts out one drifting particle from a random point within half a unit of
   the moby, a little above it; probably smoke. */
void func_L07_003B0970(u8 *moby) {
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_004668A0(void *, void *, u32, s32, f32, s32);
    vu0_v4 position, puff_velocity, new_velocity;
    f32 angle, radius, speed, height, size;
    u32 color, green;
    vu0_v4 *velocity;
    s32 shade;
    s32 unused_life;
    if (D_L07_001DEF40 & 3) {
        *(vu0_q *)&position = *(vu0_q *)(moby + 0x10);
        position.z += 0.5f;
        angle = func_00382538();
        radius = func_003824E0(0.0f, 0.5f);
        position.x += func_0038D098(angle) * radius;
        position.y += func_0038D0B0(angle) * radius;
        speed = func_003824E0(0.010000000707805157f, 0.04000000283122063f);
        height = func_003824E0(0.04000000283122063f, 0.08000000566244125f);
        *(vu0_q *)&new_velocity = 0;
        new_velocity.x = speed * func_0038D098(angle);
        new_velocity.y = speed * func_0038D0B0(angle);
        new_velocity.z = height;
        *(vu0_q *)&puff_velocity = *(vu0_q *)&new_velocity;
        shade = func_00382498(8, 16) & 0xFF;
        green = (shade << 8) | 0x80000000;
        color = (shade << 16) | green | shade;
        velocity = &puff_velocity;
        size = func_003824E0(315000.0f, 630000.0f);
        func_L01_004668A0(&position, velocity, color, 0x101010, size, func_00382498(50, 67));
    }
}
/* localdecomp:end func_L07_003B0970 */

/* localdecomp:start func_L07_003B0B08 */
/* State machine of an enemy spawner: state 3 releases the enemies, state 4 swings the lid open,
   state 2 waits until the opening is clear, state 5 closes the lid and state 6 damages anything
   still inside before going back to rest (state 1). */
void func_L07_003B0B08(u8 *moby)
{
    extern void func_L07_003B0CF8(u8 *);
    extern void func_L01_004AA760(s32, void *);
    extern void func_L07_003B0FE0(u8 *);
    extern void func_L07_003B0F20(u8 *);
    extern void func_L07_003B0E08(void *, s32);
    extern s32 func_L07_003B12D8(u8 *);
    extern void func_L07_003B13E8(u8 *);
    extern f32 func_003C3BE8(f32, f32, f32);
    extern void func_003C7C38(void *);
    u8 *pvars;
    func_L07_003B0CF8(moby);
    pvars=*(u8 **)(moby+0x68);
    switch (moby[0x20]) {
    case 3:
        if(moby[0x60]&2) {
            func_L01_004AA760(0,moby);
            func_L07_003B0FE0(moby);
            func_L07_003B0E08(moby,4);
        } else func_L07_003B0F20(moby);
        break;
    /* pvars+0x48 is how far the lid is open, 0 to 1; pvars+0x44 is the lid moby. */
    case 4:
        *(f32 *)(pvars+0x48)+=0.012f;
        if(*(f32 *)(pvars+0x48)>=1.0f) {
            *(f32 *)(pvars+0x48)=1.0f;
            func_L01_004AA760(1,moby);
            func_L07_003B0E08(moby,2);
        }
        *(f32 *)(*(u8 **)(pvars+0x44)+0xf0)=func_003C3BE8(0.0f,-1.5707964f,*(f32 *)(pvars+0x48));
        func_003C7C38(*(void **)(pvars+0x44));
        break;
    case 2:
        if(func_L07_003B12D8(moby)) func_L07_003B0E08(moby,5);
        break;
    case 5: {
        f32 zero;
        if(!func_L07_003B12D8(moby)) {
            func_L07_003B0E08(moby,4);
            break;
        }
        zero = 0.0f;
        *(f32 *)(pvars+0x48)-=0.012f;
        if(*(f32 *)(pvars+0x48)<=zero) {
            *(f32 *)(pvars+0x48)=zero;
            func_L01_004AA760(1,moby);
            func_L07_003B0E08(moby,6);
        }
        *(f32 *)(*(u8 **)(pvars+0x44)+0xf0)=func_003C3BE8(zero,-1.5707964f,*(f32 *)(pvars+0x48));
        func_003C7C38(*(void **)(pvars+0x44));
        break;
    }
    case 6:
        if(moby[0x60]&2) {
            func_L01_004AA760(0,moby);
            func_L07_003B13E8(moby);
            func_L07_003B0E08(moby,1);
        } else func_L07_003B0F20(moby);
        break;
    case 1: break;
    }
}
/* localdecomp:end func_L07_003B0B08 */

/* localdecomp:start func_L07_003B0CF8 */
#include "vu0.h"
/* One-time setup of the spawner in state 0: spawns its two attached mobys (classes 0x1172 and
   0x1D6D) at joint 0, stores them and the reset and activate callbacks in pvars, then resets. */
void func_L07_003B0CF8(u8 *moby) {
    extern void func_003C2F58(void *, s32, void *);
    extern u8 *func_003C24B0(s32, s32);
    extern void func_003C7C38(void *);
    extern void func_L07_003B0F78(void *);
    extern void func_L07_003B0FC0(void *);
    vu0_q joint_position;
    u8 *attached;
    u8 *pvars;
    if (moby[0x20] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        func_003C2F58(moby, 0, &joint_position);
        attached = func_003C24B0(0x1172, 0x80);
        if (attached) {
            *(u16 *)(attached + 0x34) |= 7;
            attached[0x30] = moby[0x30];
            *(u16 *)(attached + 0x32) = 0;
            *(vu0_q *)(attached + 0x10) = joint_position;
            *(f32 *)(attached + 0xF8) = *(f32 *)(moby + 0xF8);
            func_003C7C38(attached);
        }
        *(u8 **)(pvars + 0x40) = attached;
        attached = func_003C24B0(0x1D6D, 0x80);
        if (attached) {
            *(u16 *)(attached + 0x34) |= 6;
            attached[0x30] = moby[0x30];
            *(u16 *)(attached + 0x32) = *(u16 *)(moby + 0x32);
            attached[0x31] = 1;
            *(unsigned long *)(attached + 0x38) = *(unsigned long *)(moby + 0x38);
            *(vu0_q *)(attached + 0x10) = joint_position;
            *(f32 *)(attached + 0xF8) = *(f32 *)(moby + 0xF8);
            func_003C7C38(attached);
        }
        *(u8 **)(pvars + 0x44) = attached;
        *(void (**)(void *))(pvars + 4) = func_L07_003B0F78;
        *(void (**)(void *))(pvars + 8) = func_L07_003B0FC0;
        func_L07_003B0F78(moby);
    }
}
/* localdecomp:end func_L07_003B0CF8 */

/* localdecomp:start func_L07_003B0E08 */
/* Moves the spawner to a new state, starting the matching animation and playing or stopping its
   sound. */
void func_L07_003B0E08(void *moby,s32 state) {
 extern void func_L01_004AAC98(s32,s32,void *,s32);
 extern void func_003C3A10(void *,s32,s32,s32);
 extern void func_L01_004450F0(void *,s32,s32);
 u8 *moby_bytes=moby;
 switch(state) {
 case 1:
  if(moby_bytes[0x43]!=0)func_003C3A10(moby_bytes,0,0,0);
  break;
 case 3:
  func_L01_004AAC98(0,4,moby_bytes,0x19E7);
  if(moby_bytes[0x43]!=1)func_003C3A10(moby_bytes,1,0,0);
  break;
 case 4:case 5:
  func_L01_004AAC98(1,4,moby_bytes,0x19E7);
 case 2:
  if(moby_bytes[0x43]!=2)func_003C3A10(moby_bytes,2,0,0);
  break;
 case 6:
  func_L01_004AAC98(0,4,moby_bytes,0x19E7);
  if(moby_bytes[0x43]!=3)func_003C3A10(moby_bytes,3,0,0);
  break;
 }
 func_L01_004450F0(moby_bytes,state,-1);
}
/* localdecomp:end func_L07_003B0E08 */

/* localdecomp:start func_L07_003B0F20 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B0F20;
extern void func_003C2F58(void *, s32, void *);
extern void func_003C7C38(void *);
/* Moves both attached mobys to the spawner's joint 0 and updates their bounds. */
void func_L07_003B0F20(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_003B0F20 joint_position;
    func_003C2F58(moby, 0, &joint_position);
    *(V4_003B0F20 *)(*(u8 **)(pvars + 0x40) + 0x10) = joint_position;
    func_003C7C38(*(u8 **)(pvars + 0x40));
    *(V4_003B0F20 *)(*(u8 **)(pvars + 0x44) + 0x10) = joint_position;
    func_003C7C38(*(u8 **)(pvars + 0x44));
}
/* localdecomp:end func_L07_003B0F20 */

/* localdecomp:start func_L07_003B0F78 */
void func_003C7C38(void *);
void func_L07_003B0E08(void *, s32);

/* Resets the spawner: closes the lid and goes to state 1. */
void func_L07_003B0F78(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(s32 *)((u8 *)pvars + 0x48) = 0;
    *(s32 *)((u8 *)((*(void **)((u8 *)pvars + 0x44))) + 0xF0) = 0;
    func_003C7C38((*(void **)((u8 *)pvars + 0x44)));
    func_L07_003B0E08(moby, 1);
}
/* localdecomp:end func_L07_003B0F78 */

/* localdecomp:start func_L07_003B0FC0 */
/* from rac4-decomp's func_01EEBC54 */
void func_L07_003B0FC0(void *moby) {
    func_L07_003B0E08(moby, 3);
}
/* localdecomp:end func_L07_003B0FC0 */

/* localdecomp:start func_L07_003B0FE0 */
#include "vu0.h"
extern u8 *D_L07_001DF41C;
extern s32 D_L07_001DF458;
extern s16 *D_L07_0021C020[];
typedef struct { void *owner; u8 pad[8]; u8 counts[7]; u8 pad13[13]; u8 *group[4]; u8 *special[4]; } Vars_003B0FE0;
/* Releases the queued enemies from the spawner's group: places each idle one 2 units out from a
   point 2.5 below joint 1 (the second kind 3 higher), turning the direction by 90 degrees each
   time, faces it, and records it in one of two lists in pvars by kind. */
void func_L07_003B0FE0(u8 *moby) {
    extern void func_003C2F58(void *, s32, void *);
    extern s32 func_L07_00333CE0(void *, s32);
    extern u8 *func_L07_00333918(void *);
    extern s32 func_00382498(s32, s32);
    extern s32 func_L07_003343E8(s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L07_00333D40(void *, void *);
    extern f32 func_0038D160(f32, f32);
    Vars_003B0FE0 *pvars=*(Vars_003B0FE0 **)(moby+0x68);
    vu0_v4 spawn_position, offset;
    f32 special_angle, normal_angle;
    u8 **group=pvars->group;
    u8 **out;
    s32 special_count;
    s32 clear=3;
    s32 *slot=(s32 *)(group+3);
    s16 *list;
    u8 *enemy, *group_block;
    f32 *angle;
    s32 i;
    do { *slot=0; clear--; slot--; } while(clear>=0);
    func_003C2F58(moby,1,&spawn_position);
    out=group;
    special_count=0;
    spawn_position.z += -2.5f;
    special_angle=normal_angle=*(f32 *)(moby+0xF8);
    for(i=0;i<7;i++) {
        if (pvars->counts[i]) {
            list=D_L07_0021C020[func_L07_00333CE0(pvars->owner,i)];
            goto test;
            do {
body:
                enemy=D_L07_001DF41C+((*(u16 *)list & 0x7FFF)<<8);
                if (!enemy) break;
                if(enemy[0x20]==1) {
                    group_block=func_L07_00333918(enemy);
                    angle=0;
                    *(s16 *)(group_block+0xE)=((func_00382498(-10,10)+20)*5+2)/6;
                    group_block[0x1E]=0;
                    group_block[0x1D]=i;
                    qzero(&offset);
                    if(func_L07_003343E8(i)==1) {
                        pvars->special[special_count]=enemy;
                        special_count++;
                        offset.z=3.0f;
                        angle=&special_angle;
                    } else if(func_L07_003343E8(i)==0) {
                        *out++=enemy;
                        angle=&normal_angle;
                    }
                    offset.x=func_0038D098(*angle)*2.0f;
                    offset.y=func_0038D0B0(*angle)*2.0f;
                    *angle=func_0038DAB8(*angle,1.5707963705062866f);
                    vec_add_ab(enemy+0x10,&spawn_position,&offset);
                    func_L07_00333D40(*(void **)(group_block+4),enemy);
                    *(f32 *)(enemy+0xF8)=func_0038D160(*(f32 *)(*(u8 **)pvars+0x10)-*(f32 *)(enemy+0x10),*(f32 *)(*(u8 **)pvars+0x14)-*(f32 *)(enemy+0x14));
                    if(--pvars->counts[i]==0) break;
                }
                list++;
test:
                if ((u8)func_L07_00333CE0(pvars->owner,i)==255) break;
                if (func_L07_00333CE0(pvars->owner,i)>D_L07_001DF458) break;
                if (!list) break;
                if (list[-1]>=0) goto body;
            } while (list==D_L07_0021C020[func_L07_00333CE0(pvars->owner,i)]);
        }
    }
}
/* localdecomp:end func_L07_003B0FE0 */

/* localdecomp:start func_L07_003B12D8 */
extern s32 D_001A4F3C[];
extern u8 *func_L01_0045B958(u8 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_003C2F58(void *, s32, void *);

/* Returns 1 when the spawner may close: the hero is not standing on the attached moby at
   pvars+0x40, no listed enemy stands on it, and no enemy of the second list is within 6 units of
   joint 1. */
s32 func_L07_003B12D8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 joint_position[4];
    s32 i;
    s32 j;
    u8 *enemy;

    if (D_001A4F3C[0] == *(s32 *)(pvars + 0x40)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        enemy = *(u8 **)(pvars + 0x20 + i * 4);
        if (enemy != 0 && enemy[0x20] >= 2 &&
            *(s32 *)(func_L01_0045B958(enemy) + 0x88) == *(s32 *)(pvars + 0x40)) {
            return 0;
        }
    }
    func_003C2F58(moby, 1, joint_position);
    for (j = 0; j < 4; j++) {
        enemy = *(u8 **)(pvars + 0x30 + j * 4);
        if (enemy != 0 && enemy[0x20] >= 2 &&
            func_L01_0040E548(enemy + 0x10, joint_position) < 36.0f) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003B12D8 */

/* localdecomp:start func_L07_003B13E8 */
#include "vu0.h"
typedef struct { u8 pad[4]; s16 damage; } Damage_003B13E8;
extern u8 *D_L07_001ECC80[];
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
/* Damages every enemy still inside the spawner: those within 3.5 units of joint 1 along the
   spawner's axis and 4.4 units across it take their own damage-record amount. */
void func_L07_003B13E8(u8 *spawner) {
    extern void func_003C2F58(void *, s32, void *);
    extern s32 func_003D4D00(void *, s32, f32, void *, void *);
    extern s32 func_L07_00333A18(u8 *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_L01_0040E4C0(void *);
    extern Damage_003B13E8 *func_00382348(u8 *);
    extern void func_L01_00446A70(u8 *, u8 *, s32, void *, void *, f32);
    vu0_v4 center, offset, along_axis;
    s32 found;
    s32 count;
    u8 **entry;
    func_003C2F58(spawner, 1, &center);
    found = func_003D4D00(&center, 9, 6.0f, 0, 0);
    if (found <= 0) return;
    entry = D_L07_001ECC80;
    count = found;
    do {
        u8 *enemy = *entry;
        if (func_L07_00333A18(enemy) && enemy[0x20] != 1) {
            f32 axial_distance;
            vec_sub_ab(&offset, enemy + 0x10, &center);
            axial_distance = func_0038CE68(&offset, spawner + 0xC0);
            if (fabs_asm(axial_distance) < 3.5f) {
                func_0038CE20(&along_axis, spawner + 0xC0, axial_distance);
                vec_sub_ab(&offset, &offset, &along_axis);
                if (func_L01_0040E4C0(&offset) < 19.36000061f) {
                    Damage_003B13E8 *damage = func_00382348(enemy);
                    func_L01_00446A70(enemy, spawner, 0x10000, enemy + 0x10, D_L07_001D66B0, (f32)damage->damage);
                }
            }
        }
        --count;
        ++entry;
    } while (count != 0);
}
/* localdecomp:end func_L07_003B13E8 */

/* localdecomp:start func_L07_003B1578 */
typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

/* from rac4-decomp's func_L05_004E00A8, renamed, constants adapted */
s32 func_L07_003B1578(Type1 *moby) {
    s32 result;
    u8 state;
    state = moby->f20;
    result = 0;
    if ((state == 4) || (state == 2) || (state == 5)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L07_003B1578 */

/* localdecomp:start func_L07_003B15A8 */
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[4];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    u8 b20;
    u8 pad21[3];
    u8 b24;
    u8 pad25;
    u8 b26;
} Priv_003AFCF0;

typedef struct {
    u8 pad00[0x18];
    u8 *p18;
    s32 w1C;
    vu0_v4 v20;
} Glob_003AFCF0;

extern Glob_003AFCF0 D_L07_001E8C00;
extern u8 *D_001A71A0[];
extern void func_L07_003B1C08(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004CB320(void);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_004CB358(void);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_00446A70(s32, s32, s32, void *, void *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L07_003B1A30(u8 *);
extern void func_L01_00404A10(void *, void *);
extern void func_003C2880(void *);

/* Updates a beam shot (class 0x19F3). State 0 extends the beam until its line test hits or 51
   frames pass, damaging the hero; state 1 fades it and keeps testing for the hero during the
   first half; state 2 waits for the end blast; state 3 removes it. */
void func_L07_003B15A8(u8 *moby) {
    extern void func_0038CF68(void *, void *, f32);
    vu0_v4 beam_end;
    vu0_v4 impulse;
    Priv_003AFCF0 *pvars;
    u8 *hit_moby;
    s32 hit;
    s32 owner;

    pvars = *(Priv_003AFCF0 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->f18 = func_0038DAB8(pvars->f18, 0.12566371262073517f);
        pvars->f10 = pvars->f10 + 1.6000001430511475f;
        func_0038CE20(&beam_end, moby + 0xC0, pvars->f10);
        owner = *(s32 *)(moby + 0xB8);
        vec_add_ba(&beam_end, moby + 0x10, &beam_end);
        func_L01_004CB320();
        hit = func_003D3CB0(moby + 0x10, &beam_end, 0, owner, 0);
        if (hit != 0) {
            hit_moby = D_L07_001E8C00.p18;
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (hit != 0) {
            pvars->f10 = func_0038CF00(moby + 0x10, &D_L07_001E8C00.v20);
            if (D_L07_001E8C00.w1C > 0) {
                *(vu0_q *)pvars = *(vu0_q *)&D_L07_001E8C00.v20;
                pvars->b24 = 1;
                pvars->f08 = pvars->f08 + 0.1f;
            }
            if (D_L07_001E8C00.p18 == D_001A71A0[0]) {
                func_0038CF68(&impulse, moby + 0xC0, 0.10000000894069672f);
                func_L01_00446A70((s32)D_L07_001E8C00.p18, *(s32 *)(moby + 0xB8), 1, &D_L07_001E8C00.v20, &impulse, (f32)pvars->b26);
                func_L01_00456230(*(void **)(moby + 0xB8), 1);
            }
            func_L01_004450F0(moby, 1, -1);
        } else {
            *(u16 *)(moby + 0x96) += 1;
            if (*(u16 *)(moby + 0x96) >= 0x33) {
                func_L01_004450F0(moby, 1, -1);
            }
        }
        func_L01_00404A10(func_L07_003B1C08, moby);
        break;
    case 1:
        if (pvars->f14 < 0.5f) {
            func_0038CE20(&beam_end, moby + 0xC0, pvars->f10);
            vec_add_ba(&beam_end, moby + 0x10, &beam_end);
            if (func_003D3CB0(moby + 0x10, &beam_end, 0, *(s32 *)(moby + 0xB8), 0) != 0) {
                if (D_L07_001E8C00.p18 == D_001A71A0[0]) {
                    func_0038CF68(&impulse, moby + 0xC0, 0.10000000894069672f);
                    func_L01_00446A70((s32)D_L07_001E8C00.p18, *(s32 *)(moby + 0xB8), 1, &D_L07_001E8C00.v20, &impulse, (f32)pvars->b26);
                    func_L01_00456230(*(void **)(moby + 0xB8), 1);
                }
            }
        }
        func_L07_003B1A30(moby);
        pvars->f18 = func_0038DAB8(pvars->f18, 0.12566371262073517f);
        pvars->f14 = pvars->f14 + 0.09600000083446503f;
        if (pvars->f14 >= 1.0f) {
            pvars->f14 = 1.0f;
            if (pvars->b24 != 0) {
                func_L01_004450F0(moby, 2, -1);
            } else {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        func_L01_00404A10(func_L07_003B1C08, moby);
        break;
    case 2:
        if (func_L07_003B1A30(moby) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        func_L01_00404A10(func_L07_003B1C08, moby);
        break;
    case 3:
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L07_003B15A8 */

/* localdecomp:start func_L07_003B1958 */
typedef int Quad_003B1958 __attribute__((mode(TI)));
/* Spawns a beam shot (class 0x19F3) at position with the given yaw and pitch, owned by parent;
   kind is stored as the damage of the beam. Returns the new moby or 0. */
u8 *func_L07_003B1958(void *parent, Quad_003B1958 *position, f32 yaw, f32 pitch, u8 damage) {
    extern u8 *func_003C24B0(s32, s32);
    extern void func_0038D308(void *, void *);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    u8 *moby;
    u8 *pvars;
    moby = func_003C24B0(0x19F3, 0x80);
    if (moby != 0) {
        *(void **)(moby + 0xB8) = parent;
        pvars = *(u8 **)(moby + 0x68);
        *(Quad_003B1958 *)(moby + 0x10) = *position;
        *(f32 *)(moby + 0xF4) = pitch;
        *(f32 *)(moby + 0xF8) = yaw;
        *(s16 *)(moby + 0x32) = 0;
        moby[0x30] = 0xFF;
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(s32 *)(pvars + 0x10) = 0;
        *(f32 *)(pvars + 0x18) = func_00382538();
        *(f32 *)(pvars + 0x20) = func_003824E0(0.0f, 1.0f);
        pvars[0x26] = damage;
        func_L01_004450F0(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L07_003B1958 */

/* localdecomp:start func_L07_003B1A30 */
extern u8 *D_L07_001ECC80[];
typedef struct { u8 pad[0x25C0]; u8 *hero; } HeroState_003B1A30;
extern HeroState_003B1A30 D_001A4BE0;
/* Updates the blast where the beam struck: a damage sphere while the timer at pvars+0x1C is
   below 1.6, and a scroll value at +0x20. Returns 1 once the timer has reached 2 or if the beam
   hit nothing, otherwise 0. */
s32 func_L07_003B1A30(u8 *moby) {
    extern s32 func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_00456230(void *, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 radius;
    s32 hits, left;
    u8 **entry;
    if (pvars[0x24]) {
    if (*(f32 *)(pvars + 0x1C) < 1.6f) {
        radius = *(f32 *)(pvars + 0x1C);
        if (radius < 1.0f) radius *= 0.7f;
        else radius = 0.7f;
        hits = func_L01_00446780(*(void **)(moby + 0xB8), pvars, 1, 0, 1, 0, radius, (f32)pvars[0x26], 1.0f);
        if (hits > 0) {
            entry = D_L07_001ECC80;
            left = hits;
            do {
                if (*entry == D_001A4BE0.hero)
                    func_L01_00456230(*(void **)(moby + 0xB8), 1);
                --left;
                ++entry;
            } while (left);
        }
    }
    *(f32 *)(pvars + 0x20) += 0.096f;
    if (*(f32 *)(pvars + 0x20) > 1.0f) *(f32 *)(pvars + 0x20) -= 1.0f;
    if (!(*(f32 *)(pvars + 0x1C) < 1.0f)) {
        *(f32 *)(pvars + 0x1C) += 0.036000002175569534f;
        if (*(f32 *)(pvars + 0x1C) >= 2.0f) {
            *(f32 *)(pvars + 0x1C) = 2.0f;
            goto done;
        }
    } else {
        *(f32 *)(pvars + 0x1C) += 0.06000000238418579f;
        if (*(f32 *)(pvars + 0x1C) >= 1.0f) *(f32 *)(pvars + 0x1C) = 1.0f;
    }
    return 0;
    }
done:
    return 1;
}
/* localdecomp:end func_L07_003B1A30 */

/* localdecomp:start func_L07_003B1C08 */
typedef struct {
    vu0_v4 pos;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 b24;
} Priv_003B1C08;
typedef struct { f32 x, y, z; } V3_003B1C08;
extern vu0_v4 D_L07_001D9AE0 __attribute__((section(".sdata")));
extern V3_003B1C08 D_L07_002A24C0[];
extern u32 D_L07_002A2808[];
extern f32 D_L07_002A26B8[];
typedef struct { f32 u, v; } UV_003B1C08;
extern UV_003B1C08 D_L07_001DE448[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE448, 4");

static __inline__ void put_003B1C08(V3_003B1C08 *d, vu0_v4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Draw callback of the beam shot: draws the tapering beam and a ribbon twisting around it while
   they fade, and, if the beam hit something, a flat quad, an upright quad and a scrolling glow
   at the impact point. */
void func_L07_003B1C08(void *moby_arg) {
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CC88(void *, void *, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038DB48(f32);
    extern u32 func_0038DBD8(u32, u32, f32);
    extern long func_00389598(s32);
    extern void func_003A9440(s32, unsigned long);
    extern void func_0038C750(void);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    vu0_v4 beam_end;
    vu0_v4 beam;
    vu0_v4 corner;
    vu0_v4 end_side;
    vu0_v4 start_side;
    vu0_v4 to_camera;
    vu0_v4 quad;
    vu0_v4 ribbon_point;
    vu0_v4 ribbon_offset;
    vu0_v4 vertex;
    vu0_v4 scaled_offset;
    Priv_003B1C08 *pvars;
    f32 fade;
    f32 t;
    f32 angle;
    f32 c;
    f32 d;
    f32 width;
    f32 step;
    f32 freq;
    f32 alpha;
    f32 size;
    u32 color;
    u32 color1;
    u32 color2;
    u32 color3;
    u32 edge;
    s32 i;
    s32 j;
    s32 k;
    u8 *moby = moby_arg;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD || *(s16 *)(moby + 0xAA) != 0x19F3) {
        return;
    }
    pvars = *(Priv_003B1C08 **)(moby + 0x68);
    if (pvars->f14 < 1.0f) {
        corner = *(vu0_v4 *)(moby + 0x10);
        func_0038CE20(&beam, moby + 0xC0, pvars->f10);
        vec_add_ba(&beam_end, &corner, &beam);
        fade = 1.0f - pvars->f14;
        func_003A9440(6, func_00389598(0x17));
        func_003A9440(8, 0);
        func_003A9440(0x42, 0x8000000044UL);
        func_0038C750();
        vec_sub_ba(&to_camera, (vu0_v4 *)D_L07_001E1EC0, &beam_end);
        func_0038CE90(&end_side, &beam, &to_camera);
        func_0038CF68(&end_side, &end_side, fade * 0.2f);
        vec_sub_ba(&to_camera, (vu0_v4 *)D_L07_001E1EC0, &corner);
        func_0038CE90(&start_side, &beam, &to_camera);
        func_0038CF68(&start_side, &start_side, fade * 0.05f);
        vec_add_ab(&quad, &beam_end, &end_side);
        put_003B1C08(&D_L07_002A24C0[0], &quad);
        vec_sub_ab(&quad, &beam_end, &end_side);
        put_003B1C08(&D_L07_002A24C0[1], &quad);
        vec_add_ab(&quad, &corner, &start_side);
        put_003B1C08(&D_L07_002A24C0[2], &quad);
        vec_sub_ab(&quad, &corner, &start_side);
        put_003B1C08(&D_L07_002A24C0[3], &quad);
        color1 = ((s32)(fade * 160.0f) << 24) | 0x806040;
        D_L07_002A2808[1] = color1;
        D_L07_002A2808[0] = color1;
        D_L07_002A2808[3] = 0x800603;
        D_L07_002A2808[2] = 0x800603;
        func_003D3A24(4, D_L07_002A24C0, D_L07_002A2808, D_L07_001DE448, 1);

        func_003A9440(6, func_00389598(0x15));
        func_003A9440(8, 0);
        func_003A9440(0x42, 0x8000000048UL);
        func_0038C750();
        color = ((s32)(fade * 64.0f) << 24) | 0x202020;
        freq = pvars->f10 * 6.2831855f * 0.125f;
        width = pvars->f14 * 1.5f + 0.5f;
        step = pvars->f14 * 0.8f + 0.2f;
        vec_neg(&beam, &beam);
        for (i = 0; i <= 20; i++) {
            t = (f32)i / 20.0f;
            angle = func_0038DB48(t * freq + pvars->f18);
            func_0038CE20(&ribbon_point, &beam, t * t);
            vec_add_ab(&ribbon_point, &beam_end, &ribbon_point);
            qzero(&ribbon_offset);
            c = func_0038D098(angle);
            if (c != 0.0f) {
                func_0038CE20(&vertex, moby + 0xD0, c);
                vec_add_ab(&ribbon_offset, &ribbon_offset, &vertex);
            }
            c = func_0038D0B0(angle);
            if (c != 0.0f) {
                func_0038CE20(&vertex, moby + 0xE0, c);
                vec_add_ab(&ribbon_offset, &ribbon_offset, &vertex);
            }
            func_0038CE20(&scaled_offset, &ribbon_offset, width);
            vec_add_ab(&vertex, &ribbon_point, &scaled_offset);
            put_003B1C08(&D_L07_002A24C0[i * 2], &vertex);
            func_0038CE20(&scaled_offset, &ribbon_offset, width + step);
            vec_add_ab(&vertex, &ribbon_point, &scaled_offset);
            put_003B1C08(&D_L07_002A24C0[i * 2 + 1], &vertex);
            edge = func_0038DBD8(color, 0xFFFFFF, t);
            D_L07_002A2808[i * 2] = edge;
            D_L07_002A2808[i * 2 + 1] = edge;
            D_L07_002A26B8[i * 4] = t;
            D_L07_002A26B8[i * 4 + 2] = t;
            D_L07_002A26B8[i * 4 + 3] = 1.0f;
            D_L07_002A26B8[i * 4 + 1] = 0.0f;
        }
        func_003D3A24(0x2A, D_L07_002A24C0, D_L07_002A2808, D_L07_002A26B8, 1);
    }
    if (pvars->b24 != 0) {
        func_003A9440(6, func_00389598(0xB));
        func_003A9440(8, 0);
        func_003A9440(0x42, 0x8000000048UL);
        func_0038C750();
        if (pvars->f1C > 1.0f) {
            size = 1.0f;
            alpha = 2.0f - pvars->f1C;
        } else {
            alpha = pvars->f1C;
            size = alpha;
        }
        for (j = 0; j < 4; j++) {
            func_0038CC88(&D_L07_002A24C0[j], pvars, 12);
            if (j < 2) {
                d = -size;
            } else {
                d = size;
            }
            if (j == 0 || j == 3) {
                D_L07_002A24C0[j].x += d;
            } else {
                D_L07_002A24C0[j].y += d;
            }
        }
        color2 = ((s32)(alpha * 255.0f) << 24) | 0x804020;
        D_L07_002A2808[3] = color2;
        D_L07_002A2808[2] = color2;
        D_L07_002A2808[1] = color2;
        D_L07_002A2808[0] = color2;
        func_003D3A24(4, D_L07_002A24C0, D_L07_002A2808, D_L07_001DE448, 1);

        func_003A9440(6, func_00389598(0x17));
        func_003A9440(8, 0);
        func_003A9440(0x42, 0x8000000048UL);
        func_0038C750();
        vec_sub_ba(&beam, (vu0_v4 *)D_L07_001E1EC0, pvars);
        func_0038CE90(&beam_end, &beam, &D_L07_001D9AE0);
        func_0038CF68(&beam_end, &beam_end, size * 0.8f);
        vec_add_ba(&corner, pvars, &beam_end);
        put_003B1C08(&D_L07_002A24C0[0], &corner);
        vec_sub_ba(&corner, pvars, &beam_end);
        put_003B1C08(&D_L07_002A24C0[1], &corner);
        end_side = pvars->pos;
        end_side.z += size + size;
        vec_add_ba(&corner, &end_side, &beam_end);
        put_003B1C08(&D_L07_002A24C0[2], &corner);
        vec_sub_ab(&corner, &end_side, &beam_end);
        put_003B1C08(&D_L07_002A24C0[3], &corner);
        color3 = ((s32)(alpha * 128.0f) << 24) | 0x804020;
        D_L07_002A2808[1] = color3;
        D_L07_002A2808[0] = color3;
        D_L07_002A2808[3] = 0x804020;
        D_L07_002A2808[2] = 0x804020;
        for (k = 0; k < 4; k++) {
            ((UV_003B1C08 *)D_L07_002A26B8)[k].u = D_L07_001DE448[k].u - pvars->f20;
            ((UV_003B1C08 *)D_L07_002A26B8)[k].v = D_L07_001DE448[k].v;
        }
        func_003D3A24(4, D_L07_002A24C0, D_L07_002A2808, D_L07_002A26B8, 1);
    }
}
/* localdecomp:end func_L07_003B1C08 */

/* localdecomp:start func_L07_003B24C8 */
extern u8 D_001A4C60[];
extern u8 *D_L07_001DF41C;
/* Updates a trigger-driven mechanism: state 1 waits for the hero to enter its cuboid, state 2
   extends it, state 3 holds it open and state 4 retracts it. Bit 4 of the byte at +0xBE is the
   on/off request. */
void func_L07_003B24C8(u8 *moby)
{
    extern void func_0038D308(void *, void *);
    extern void func_L07_003B2870(u8 *);
    extern s32 func_00382380(void *, s32, s32);
    extern s32 func_L01_004561B8(void *);
    extern void func_L01_004AAC98(s32, s32, void *, s32);
    extern void func_L01_004AA760(s32, void *);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_L07_003B2738(u8 *);
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_L07_003B2870(moby);
    }
    switch (moby[0x20]) {
    case 1:
        if (*(s32 *)(pvars + 12) != -1 && func_00382380(D_001A4C60, *(s32 *)(pvars + 12), 0))
            moby[0xBE] |= 4;
        if (moby[0xBE] & 4) func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            func_L01_004AAC98(0, 4, moby, 0x1D79);
            if (*(s32 *)(pvars + 16) != -1)
                ((u8 *)((s32)D_L07_001DF41C + (*(s32 *)(pvars + 16) << 8)))[0xBE] |= 4;
        }
        if (!(moby[0xBE] & 4)) {
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 4, -1);
            break;
        }
        *(f32 *)(pvars + 20) += 0.012f;
        if (*(f32 *)(pvars + 20) >= 1.0f) {
            *(f32 *)(pvars + 20) = 1.0f;
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 3, -1);
        }
        func_L07_003B2738(moby);
        break;
    case 3:
        if (!(moby[0xBE] & 4)) func_L01_004450F0(moby, 4, -1);
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            func_L01_004AAC98(0, 4, moby, 0x1D79);
            if (*(s32 *)(pvars + 16) != -1)
                ((u8 *)((s32)D_L07_001DF41C + (*(s32 *)(pvars + 16) << 8)))[0xBE] &= 0xFB;
        }
        if (moby[0xBE] & 4) {
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 2, -1);
            break;
        }
        *(f32 *)(pvars + 20) -= 0.012f;
        if (*(f32 *)(pvars + 20) <= 0.0f) {
            *(f32 *)(pvars + 20) = 0.0f;
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 1, -1);
        }
        func_L07_003B2738(moby);
        break;
    }
}
/* localdecomp:end func_L07_003B24C8 */

/* localdecomp:start func_L07_003B2738 */
#include "vu0.h"
#include "structs/moby.h"
extern u8 *D_L07_001DF41C;
/* Places the three linked mobys from the progress at pvars+0x14: the first rises from the base
   and the other two sit mirrored to either side of it. */
void func_L07_003B2738(u8 *moby) {
    extern f32 func_003C3BE8(f32, f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C7C38(void *);
    struct Moby *self = (struct Moby *)moby;
    u8 *pvars = self->pvar;
    u8 *center_part = D_L07_001DF41C + (*(s32 *)pvars << 8);
    vu0_v4 side_offset;
    f32 spread;
    *(f32 *)(center_part + 0x18) = self->position.z + *(f32 *)(pvars + 0x18) * func_003C3BE8(2.025f, 6.5f, *(f32 *)(pvars + 0x14));
    spread = func_003C3BE8(1.96f, 6.7f, *(f32 *)(pvars + 0x14));
    func_0038CE20(&side_offset, &self->matrix[1], *(f32 *)(pvars + 0x18) * spread);
    side_offset.z = *(f32 *)(pvars + 0x18) * -0.52f;
    { u8 *a = D_L07_001DF41C + (*(s32 *)(pvars + 4) << 8);
    vec_add_ab(a + 0x10, &self->position, &side_offset);
    func_003C7C38(a); }
    side_offset.x = -side_offset.x;
    side_offset.y = -side_offset.y;
    { u8 *b = D_L07_001DF41C + (*(s32 *)(pvars + 8) << 8);
    vec_add_ab(b + 0x10, &self->position, &side_offset);
    func_003C7C38(b); }
}
/* localdecomp:end func_L07_003B2738 */

/* localdecomp:start func_L07_003B2870 */
extern void func_L07_003B2738(u8 *);
/* Resets the mechanism to retracted and switched off, places its parts and goes to state 1. */
void func_L07_003B2870(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    moby[0xBE] &= ~4;
    *(s32 *)(pvars + 0x14) = 0;
    func_L07_003B2738(moby);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003B2870 */

/* localdecomp:start func_L07_003B28B8 */
typedef struct {
    char _p0[0x20];
    u8 state;
} S_3B28B8;

/* from rac4-decomp's func_L01_0045B5D8 */
s32 func_L07_003B28B8(S_3B28B8 *moby) {
    return moby->state < 2;
}
/* localdecomp:end func_L07_003B28B8 */

/* localdecomp:start func_L07_003B28C8 */
#include "vu0.h"
extern void func_L07_003B3028(u8 *);
extern void func_L07_003B3160(u8 *);
extern s32 func_00382468(s32);
extern s32 func_L07_003A2380(u8, s32, u8, s16);
extern void func_L07_003B3798(u8 *, u8);
extern void func_L01_0045A9F0(void *);
extern s32 func_0038CB00(void *);
extern void func_L07_003B37D0(u8 *, s32);
extern void func_L01_0045A748(void *, void *);
extern void func_L07_003B4470(u8 *, vu0_v4 *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L07_003B4370(u8 *);
extern void func_L07_003B3C78(void *);
extern void func_L07_003B4B68(void *, s16, f32);
extern void func_L07_003B3A88(struct Moby *, f32);
extern s32 func_L01_00456250(void *);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L07_003B4250(u8 *);
extern s32 func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L07_003B4308(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Main update of a wheeled boss. Changes phase at 80, 50 and 25 percent health with a voice
   line, and runs its states: driving in, choosing the next attack, sweeping with flame jets, and
   firing volleys. */
void func_L07_003B28C8(u8 *moby) {
    vu0_q wheel_positions[6];
    vu0_q *dst, *src;
    u8 *pvars;
    u8 *position;
    s32 i;
    if (moby[0x20] == 0) func_L07_003B3028(moby);
    func_L07_003B3160(moby);
    pvars = *(u8 **)(moby + 0x68);
    /* The byte at +0x95 is the phase, 0 to 3. */
    switch (moby[0x95]) {
    case 0:
        if (*(f32 *)(pvars + 0x30) < (f32)*(s16 *)(pvars + 0x34) * 0.8f) {
            if (func_00382468(2)) {
                func_L07_003A2380(18, (s32)moby, 0, 100);
                pvars[0x66B] |= 1;
            } else {
                func_L07_003A2380(19, (s32)moby, 0, 100);
                pvars[0x66B] |= 2;
            }
            func_L07_003B3798(moby, 1);
            pvars[0x668] = 255;
        }
        break;
    case 1:
        if (*(f32 *)(pvars + 0x30) < (f32)*(s16 *)(pvars + 0x34) * 0.5f) {
            func_L07_003A2380(21, (s32)moby, 0, 100);
            func_L07_003B3798(moby, 2);
            pvars[0x668] = 255;
        }
        break;
    case 2:
        if (*(f32 *)(pvars + 0x30) < (f32)*(s16 *)(pvars + 0x34) * 0.25f) {
            if (pvars[0x66B] & 1) {
                func_L07_003A2380(19, (s32)moby, 0, 100);
                pvars[0x66B] |= 2;
            } else {
                func_L07_003A2380(18, (s32)moby, 0, 100);
                pvars[0x66B] |= 1;
            }
            func_L07_003B3798(moby, 3);
            pvars[0x668] = 255;
        }
        break;
    }
    switch (moby[0x20]) {
    case 1: break;
    case 2:
        func_L01_0045A9F0(moby);
        if (func_0038CB00(pvars + 0x19E)) func_L07_003B37D0(moby, 3);
        break;
    case 3:
        func_L07_003B37D0(moby, 4);
        break;
    case 4:
        position = moby + 0x10;
        dst = wheel_positions;
        src = (vu0_q *)(pvars + 0x330);
        i = 5;
        do {
            *dst++ = *src++;
        } while (--i >= 0);
        func_L01_0045A748(moby, *(u8 **)(pvars + 0x190) + 0x10);
        func_L07_003B4470(moby, wheel_positions);
        if (func_L01_0040E570(position, *(u8 **)(pvars + 0x190) + 0x10) < 484.0f) {
            pvars[0x1AE] = 1;
            func_L07_003B37D0(moby, 5);
        }
        break;
    case 5:
        func_L07_003B4370(moby);
        break;
    case 6:
        if (func_0038CB00(pvars + 0x664)) {
            if (func_0038CB00(pvars + 0x660) ||
                func_L01_0040E570(moby + 0x10, pvars + 0x80) < 196.0f) {
                func_L07_003B37D0(moby, 7);
                break;
            }
        }
        func_L07_003B3A88((struct Moby *)moby, 13.0f);
        break;
    /* State 7 sweeps both arms with flame jets; 9 to 11 are the wait, wind-up and firing of a
       volley; pvars+0x666 counts the shots left. */
    case 7:
        func_L07_003B3C78(moby);
        func_L07_003B4B68(moby, *(s16 *)(moby + 0x96), 1.0f);
        ++*(u16 *)(moby + 0x96);
        func_L07_003B3A88((struct Moby *)moby, 8.0f);
        if (func_L01_00456250(moby)) {
            if (!*(s16 *)(pvars + 0x66E)) {
                if (func_00382468(20)) func_L07_003A2380(22, (s32)moby, 0, 100);
                else func_L07_003A2380(26, (s32)moby, 0, 100);
                *(s16 *)(pvars + 0x66E) = func_00382468(167) + 333;
            }
            func_L07_003B37D0(moby, 8);
        } else {
            if (*(s16 *)(pvars + 0x660) == -1 || !func_0038CB00(pvars + 0x660)) break;
            if (moby[0x95] == 3) func_L01_00456230(moby, 1);
            func_L07_003B37D0(moby, 8);
        }
        break;
    case 8:
        func_L07_003B3C78(moby);
        func_L07_003B4B68(moby, -1, (f32)*(s16 *)(pvars + 0x660) / 42.0f);
        if (func_0038CB00(pvars + 0x660)) {
            if (func_L01_00456250(moby)) func_L07_003B37D0(moby, 12);
            else func_L07_003B37D0(moby, 5);
        }
        break;
    case 9:
        if (func_0038CB00(pvars + 0x664)) {
            if (func_0038CB00(pvars + 0x660) ||
                func_L01_0040E570(moby + 0x10, pvars + 0x80) > 144.0f) {
                func_L07_003B37D0(moby, 10);
                break;
            }
        }
        func_L07_003B3A88((struct Moby *)moby, 13.0f);
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            if (!*(s16 *)(pvars + 0x66C)) {
                if ((*(unsigned long *)(pvars + 0x668) & 0xC000000) == 0xC000000)
                    pvars[0x66B] &= 0xF3;
                if ((*(unsigned long *)(pvars + 0x668) & 0xC000000) == 0x4000000 ||
                    func_00382468(2)) {
                    func_L07_003A2380(24, (s32)moby, 0, 100);
                    pvars[0x66B] |= 8;
                } else {
                    func_L07_003A2380(23, (s32)moby, 0, 100);
                    pvars[0x66B] |= 4;
                }
                *(s16 *)(pvars + 0x66C) = func_00382468(250) + 500;
            }
            if (pvars[0x667] == 2) pvars[0x667] = 1;
            else if (pvars[0x667] == 1) pvars[0x667] = 2;
        }
        func_L01_0045A9F0(moby);
        func_L07_003B4250(moby);
        func_L01_004468C8(moby, 13, 1.5f, 1, (f32)pvars[0x45], 1.5f, 0, 1, 0);
        if (func_L01_0044E1B8(moby, 19.0f)) {
            func_L07_003B4308(moby);
            --pvars[0x666];
            func_L07_003B37D0(moby, 11);
        }
        break;
    case 11: {
        f32 size, range;
        func_L01_0045A9F0(moby);
        func_L07_003B4250(moby);
        size = 1.5f;
        range = 1.5f;
        func_L01_004468C8(moby, 13, size, 1, (f32)pvars[0x45], range, 0, 1, 0);
        if (moby[0x60] & 2) {
            if (!pvars[0x666]) {
                ++pvars[0x668];
                func_L07_003B37D0(moby, 5);
            } else if (func_L01_00456250(moby)) {
                ++pvars[0x668];
                func_L07_003B37D0(moby, 12);
            } else {
                if (moby[0x43] != 4) func_003C3A10(moby, 4, 0, 0);
                func_L01_004450F0(moby, 10, -1);
            }
        }
        break;
    }
    case 12:
        func_L07_003B3A88((struct Moby *)moby, 17.0f);
        func_L07_003B4250(moby);
        if (moby[0x60] & 2) func_L07_003B37D0(moby, 5);
        break;
    }
}
/* localdecomp:end func_L07_003B28C8 */

/* localdecomp:start func_L07_003B3028 */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0044E7D8(void *);
extern void func_L07_003B34A0(u8 *);
extern void func_L07_003B3570(u8 *);

/* One-time setup of the wheeled boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void func_L07_003B3028(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 base_health;

    *(f32 *)(pvars + 0x40) = 1.0f;
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    pvars[0x3E] = 3;
    *(u16 *)(pvars + 0x672) = *(u16 *)(pvars + 0x34);
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    base_health = *(u16 *)(moby + 0xB6);
    pvars[0x39] = 0;
    *(s32 *)(pvars + 0xD4) = 0;
    *(f32 *)(pvars + 0xA0) = 3.0f;
    *(f32 *)(pvars + 0xA4) = 1.0f;
    *(f32 *)(pvars + 0xA8) = 1.5f;
    *(f32 *)(pvars + 0xAC) = 0.25f;
    *(f32 *)(pvars + 0xB0) = 3.1415927f;
    *(f32 *)(pvars + 0xD0) = 0.17453292f;
    *(f32 *)(pvars + 0xCC) = 0.00392f;
    *(u16 *)(pvars + 0x674) = base_health;
    func_L01_0045BD78(moby, 0.008f, 0.20000002f, 0.0025132743f, 0.06283186f);
    *(void **)(pvars + 0x194) = func_L07_003B3570;
    *(void **)(pvars + 0x198) = func_L07_003B34A0;
    *(u8 *)(pvars + 0x1AD) = 0xFF;
    *(s16 *)(pvars + 0x19C) = -1;
    *(s32 *)(pvars + 0x67C) = func_L01_0044E7D8(moby);
    func_L07_003B34A0(moby);
}
/* localdecomp:end func_L07_003B3028 */

/* localdecomp:start func_L07_003B3160 */
typedef struct { u8 b[16]; } Hit_003B3160;
extern f32 func_L01_004474E8(void *, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00459BE8(void *, s32, f32);
extern void func_003C4A40(void *, void *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_0044E820(void *, s32);
extern void func_L01_00459C50(s32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void func_L07_003A2450(void);
extern void func_L07_003315B0(void *);
extern s32 func_L07_00333D20(s32);
extern void func_L07_003B4DF8(u8 *);
extern void func_L02_003FB148(s32, s32, f32);
extern void func_L07_003B46E8(u8 *);

/* Handles damage and per-frame upkeep for the wheeled boss: subtracts health (with an occasional
   voice line on a big hit), blows it up at zero, and otherwise updates the target, exhaust,
   health gauge, pose and timers. */
void func_L07_003B3160(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    Hit_003B3160 damage_data;
    f32 damage, old_health;
    s32 damage_record;

    if (moby[0x20] == 1) return;
    damage_record = func_L01_00447490(moby, -1, 0);
    damage = func_L01_004474E8(moby, damage_record);
    moby[0xA8] = 255;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && damage > 0.0f) {
        func_003A52A0(7, 0, moby);
        old_health = *(f32 *)(pvars + 0x30);
        *(f32 *)(pvars + 0x30) = old_health - damage;
        func_L01_00459BE8(moby, pvars[0x47], damage);
        pvars[0x77] = 255;
        if (pvars[0x47] != 9 && pvars[0x47] != 25) pvars[0x676] = 0;
        func_003C4A40(moby, pvars + 0x70);
        if (*(f32 *)(pvars + 0x30) < old_health - (f32)*(s16 *)(pvars + 0x34) * 0.1f && *(s16 *)(pvars + 0x670) == 0) {
            func_L07_003A2380(20, (s32)moby, 0, 100);
            *(s16 *)(pvars + 0x670) = func_00382468(125) + 250;
        }
    }
    func_L01_0044ABD0(moby, pvars + 0x70);
    if (*(s16 *)(pvars + 0x70) == 0) func_L01_0044E820(moby, *(s32 *)(pvars + 0x67C));
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        if (pvars[0x676]) func_L01_00459C50(8);
        damage_data = *(Hit_003B3160 *)(pvars + 0x70);
        func_L01_0043B9E8(moby, damage_data.b[4], damage_data.b[5], damage_data.b[6]);
        func_L01_00451FE0(moby, 0x3FFF, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                          255, 180, 0, 0, 35, 0, 3);
        func_L07_003A2450();
        func_L07_003A2380(81, (s32)moby, 0, 100);
        func_L07_003315B0(moby);
    } else if (pvars[0x5E]) {
        func_L07_003315B0(moby);
        pvars[0x5E] = 0;
    } else if (pvars[0x60]) {
        func_L07_003315B0(moby);
        pvars[0x60] = 0;
    } else {
        func_L01_00456BD0(moby, 3);
        damage_record = func_L07_00333D20(*(s32 *)(pvars + 0x190));
        ((s32 (*)(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32))func_L01_00456C98)(
            moby, 0.0f, 0.0f, 1.0f, damage_record, 0, 0, 0, 0, 1, 0, 0, 0);
        func_L07_003B4DF8(moby);
        func_L02_003FB148(6, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
        func_L07_003B46E8(moby);
        func_0038CB00(pvars + 0x66C);
        func_0038CB00(pvars + 0x66E);
        func_0038CB00(pvars + 0x670);
    }
}
/* localdecomp:end func_L07_003B3160 */

/* localdecomp:start func_L07_003B34A0 */
extern u8 D_L07_001E1EC0[];
extern void func_003C2C98(void *, void *);
extern void func_L07_00334740(void *);
extern void func_L07_003B37D0(u8 *, s32);

/* Reset callback: detaches the joint layers, clears the tint, releases the camera+0x144 slot and
   goes to state 1. */
void func_L07_003B34A0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *wheel_layer = pvars + 0x1B0;
    u8 *layer_active = pvars + 0x1B1;
    s32 i;

    for (i = 5; i >= 0; i--) {
        if (*layer_active != 0) {
            func_003C2C98(moby, wheel_layer);
        }
        wheel_layer += 0x40;
        layer_active += 0x40;
    }
    if (pvars[0x391] != 0) {
        func_003C2C98(moby, pvars + 0x390);
    }
    *(s32 *)(pvars + 0xD8) &= ~0x10;
    pvars[0x77] = 0;
    pvars[0x78] = 0;
    pvars[0x79] = 0;
    {
        u8 *camera = D_L07_001E1EC0;

        if (*(u8 **)(camera + 0x144) == moby) {
            *(u8 **)(camera + 0x144) = 0;
        }
    }
    func_L07_00334740(moby);
    func_L07_003B37D0(moby, 1);
}
/* localdecomp:end func_L07_003B34A0 */

/* localdecomp:start func_L07_003B3570 */
typedef struct { u8 pad[0x144]; void *obj; s32 count; } G_003B3570;
extern u8 D_001426E0[];
extern u8 D_00142660[];
extern u8 D_L07_001E1EC0[];
/* Spawn callback: scales health by challenge mode or by the player's level (probably maximum
   health), hooks up the wheel layers and another at joint 13, and starts the fight in state 2. */
void func_L07_003B3570(u8 *moby) {
    extern s32 func_L01_0041A4F0(void);
    extern f32 func_L07_00334A98(s32);
    extern f32 func_L01_004DFE88(s32);
    extern void func_0038CB78(s32, s32, s32);
    extern void func_L01_0043A430(void *, s32, s32);
    extern void func_L07_003B4688(void *);
    extern void func_L07_00334800(void *);
    extern void func_L07_003B3798(u8 *, u8);
    extern void func_L07_003B37D0(u8 *, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 scale, hit_points;
    s32 i;
    u8 *wheel_layer;
    u8 *turret_layer;
    G_003B3570 *camera;
    u8 damage;
    /* The level is captured the first time only, so retries keep the same difficulty. */
    if (!D_001426E0[0x84]) {
        D_001426E0[0x84] = D_00142660[8];
        D_001426E0[0xD8] = D_00142660[0x40];
    }
    if (func_L01_0041A4F0()) scale = 5.0f;
    else scale = func_L07_00334A98(D_001426E0[0x84]);
    *(s16 *)(pvars + 0x34) = *(s16 *)(pvars + 0x672) * scale;
    hit_points = scale * *(s16 *)(pvars + 0x674);
    *(f32 *)(pvars + 0x30) = *(s16 *)(pvars + 0x34);
    if (hit_points > 65535.0f) hit_points = 65535.0f;
    *(s16 *)(moby + 0xB6) = hit_points;
    i = 0;
    turret_layer = pvars + 0x390;
    damage = (s32)(D_001426E0[0x84] / func_L01_004DFE88(D_001426E0[0xD8]) * 0.125f);
    pvars[0x44] = damage; pvars[0x45] = damage; pvars[0x46] = damage;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    wheel_layer = pvars + 0x1B0;
    for (; i < 6; i++, wheel_layer += 0x40) {
        func_0038CB78((s32)wheel_layer, 0, 0x40);
        func_L01_0043A430(moby, i, (s32)wheel_layer);
    }
    func_0038CB78((s32)turret_layer, 0, 0x40);
    func_L01_0043A430(moby, 13, (s32)turret_layer);
    func_L07_003B4688(moby);
    func_L07_00334800(moby);
    camera = (G_003B3570 *)D_L07_001E1EC0;
    if (!camera->obj) { camera->obj = moby; camera->count = 0; }
    pvars[0x668] = 0;
    pvars[0x66B] = 0;
    *(s16 *)(pvars + 0x66C) = 0;
    *(s16 *)(pvars + 0x66E) = 0;
    *(s16 *)(pvars + 0x670) = 0;
    pvars[0x676] = 1;
    func_L07_003B3798(moby, 0);
    func_L07_003B37D0(moby, 2);
}
/* localdecomp:end func_L07_003B3570 */

/* localdecomp:start func_L07_003B3798 */
extern void func_L07_003B37D0(u8 *, s32);

/* Sets the boss's phase byte and restarts: state 4 (drive in) until it has arrived once, then
   state 5. */
void func_L07_003B3798(u8 *moby, u8 phase) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 state = pvars[0x1AE] == 0 ? 4 : 5;

    moby[0x95] = phase;
    func_L07_003B37D0(moby, state);
}
/* localdecomp:end func_L07_003B3798 */

/* localdecomp:start func_L07_003B37D0 */
/* Moves the wheeled boss to a new state, setting up that state's animation, speed, timers and
   voice. */
void func_L07_003B37D0(u8 *moby, s32 state) {
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_00456230(void *, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (state) {
    case 1: case 3: break;
    case 2:
        if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 0);
        break;
    case 4:
        *(f32 *)(pvars + 0xC8) = 0.20000001788139343f;
        *(u16 *)(moby + 0x34) |= 0x5000;
        break;
    case 5:
        *(s16 *)(pvars + 0x664) = ((func_00382468(10) + 20) * 5 + 2) / 6;
        if (moby[0x95] >= 2) {
            if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 2);
        } else {
            if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 2);
        }
        *(f32 *)(pvars + 0xC8) = 0.20000001788139343f;
        *(s32 *)(pvars + 0xD8) |= 0x10;
        break;
    case 6:
        *(s16 *)(pvars + 0x660) = ((func_00382468(30) + 60) * 5 + 2) / 6;
        break;
    case 7:
        func_L01_00456230(moby, 0);
        pvars[0x66A] = 0;
        *(f32 *)(pvars + 0xC8) = (func_003824E0(0.0f, 1.0f) + 3.0f) * 0.020000001415610313f;
        *(f32 *)(pvars + 0x658) = func_003824E0(0.0f, 2.0f);
        *(f32 *)(pvars + 0x65C) = func_003824E0(0.0f, 2.0f);
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 3);
        break;
    case 8:
        *(s16 *)(pvars + 0x660) = 42;
        break;
    case 9:
        pvars[0x667] = 1 << func_00382498(0, 1);
        *(s16 *)(pvars + 0x660) = ((func_00382468(30) + 60) * 5 + 2) / 6;
        break;
    case 10:
        func_L01_00456230(moby, 0);
        if (moby[0x43] != 4) func_003C3A10(moby, 4, 0, 0);
        break;
    case 11:
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 0);
        break;
    case 12:
        pvars[0x66A] = 0;
        pvars[0x667] = 3;
        if (moby[0x43] != 2) func_003C3A10(moby, 2, 0, 2);
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003B37D0 */

/* localdecomp:start func_L07_003B3A88 */
#include "structs/moby.h"
#include "vu0.h"
typedef struct { vu0_q q[6]; } Saved_003B3A88;
/* Drives the boss one step of at most distance around the point at pvars+0x80, turns it to face
   its travel direction (or the reverse, whichever is nearer the point), spins its wheels and
   damages what it runs into. */
void func_L07_003B3A88(struct Moby *moby, f32 distance) {
    extern void func_0038CF68(void *, void *);
    extern f32 func_L07_00332CF0(void *, void *, void *, f32);
    extern s32 func_L01_0045A7A8(void *, void *, f32);
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_00448890(char *, char *, int, float, float, float, float);
    extern void func_0038D308(void *, void *);
    extern void func_L07_003B4470(u8 *, vu0_v4 *);
    extern void func_L01_00446780(void *, void *, f32, f32, f32, s32, s32, s32, s32);
    vu0_v4 heading_point;
    vu0_v4 old_position;
    Saved_003B3A88 old_wheels;
    u8 *pvars = moby->pvar;
    f32 yaw;
    vu0_q *source;
    s32 i;
    vu0_q *destination;
    vu0_q *saved_start;
    vec_sub_ab(&heading_point, &moby->position, pvars + 0x80);
    func_0038CF68(&heading_point, &heading_point);
    vec_add_ab(&heading_point, pvars + 0x80, &heading_point);
    *(vu0_q *)&old_position = *(vu0_q *)&moby->position;
    saved_start = old_wheels.q;
    source = (vu0_q *)(pvars + 0x330);
    destination = saved_start;
    for (i = 5; i >= 0; i--) {
        *destination++ = *source++;
    }
    func_L01_0045A7A8(moby, &heading_point, func_L07_00332CF0(*(void **)(pvars + 0x190), moby, &heading_point, 0.0f));
    if ((*(s32 *)(pvars + 0xD8) & 0x10) && func_L01_0040E570(&old_position, &moby->position) > 1.0000001111620804e-06f) {
        yaw = func_0038D160(moby->position.x - old_position.x, moby->position.y - old_position.y);
        if (fabs_asm(func_0038DB00(func_0038D160(*(f32 *)(pvars + 0x80) - moby->position.x, *(f32 *)(pvars + 0x84) - moby->position.y), yaw)) > 1.5707963705062866f) {
            yaw = func_0038DAB8(yaw, 3.1415927410125732f);
        }
        func_L01_00448890((char *)moby + 0xF8, (char *)pvars + 0x154, 0, yaw, *(f32 *)(pvars + 0xB4), *(f32 *)(pvars + 0xB8), *(f32 *)(pvars + 0xBC));
        func_0038D308((u8 *)moby + 0xC0, (u8 *)moby + 0xF0);
    }
    func_L07_003B4470(moby, saved_start);
    func_L01_00446780(moby, &moby->position, 3.0f, 1.0f, 1.0f, 0x08000000, 0, 1, 0);
}
/* localdecomp:end func_L07_003B3A88 */

/* localdecomp:start func_L07_003B3C78 */
/* Advances the arm sweep cycle (period 1.5) and poses each arm, the two moving in opposite phase
   between -9 and 9 units to the sides. */
void func_L07_003B3C78(void *moby) {
    extern f32 func_003C3BE8(f32, f32, f32);
    extern void func_L07_003B3DB0(void *, s32, f32);
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 phase;
    f32 offset;
    s32 i;
    f32 period;

    period = 1.5f;
    phase = *(f32 *)(pvars + 0x658) + 0.009000001f;
    *(f32 *)(pvars + 0x658) = phase;
    if (phase > period) {
        phase -= period;
        *(f32 *)(pvars + 0x658) = phase;
    }

    for (i = 0; i < 2; i++) {
        /* Each arm turns the shared phase into its own back-and-forth value from 0 to 1. */
        if (i == 0) {
            period = *(f32 *)(pvars + 0x658);
            if (period < 1.0f) {
                phase = period;
            } else {
                phase = (1.5f - period) * 2.0f;
            }
        } else {
            f32 b;

            /* the group's loop notes make flow count this read of p at loop depth 2 (9 refs),
               so global alloc gives p $s0 before i, as retail; rac2 precedent for the same effect:
               src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
            do { b = *(f32 *)(pvars + 0x658); } while (0);
            if (b < 0.5f) {
                phase = b * 2.0f;
            } else {
                phase = 1.5f - b;
            }
        }
        phase = func_003C3BE8(-7.0f, 7.0f, phase);
        if (i == 0) {
            offset = phase + -2.0f;
        } else {
            offset = phase + 2.0f;
        }
        func_L07_003B3DB0(moby, i, offset);
    }
}
/* localdecomp:end func_L07_003B3C78 */

/* localdecomp:start func_L07_003B3DB0 */
#include "vu0.h"

typedef union {
    vu0_q q;
    vu0_v4 v;
} ArmVector_003B3DB0;

typedef struct {
    u8 pad00[0x60];
    vu0_v4 target;
    u8 pad70[0x10];
} ArmLayer_003B3DB0;

/* func_L07_003B46E8 steps through these shoulder and elbow layers for both sides. */
typedef struct {
    u8 pad00[0x3D0];
    ArmLayer_003B3DB0 shoulder[2];
    ArmLayer_003B3DB0 elbow[2];
} ArmLayers_003B3DB0;

/* Poses one arm (side 0 or 1) so that it reaches towards a point lateral_offset units to the
   side of the target: solves the shoulder's yaw and pitch, then the elbow's in the shoulder's
   frame, within joint limits. */
void func_L07_003B3DB0(void *moby, s32 side, f32 lateral_offset) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003C2F58(void *, s32, void *);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038DB00(f32, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_L07_003B48E8(f32, f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_L01_0040EE50(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    ArmVector_003B3DB0 offset, target, joint, delta, aim, point, local;
    vu0_v4 armMatrix[3], yawMatrix[3];
    ArmVector_003B3DB0 angles;
    u8 *moby_bytes = moby;
    u8 *pvars = *(u8 **)(moby_bytes + 0x68);
    u8 *side_vars;
    const f32 pitchBias = -0.16f;
    const f32 restAngle = -1.65f;
    f32 sign = -1.0f;
    f32 yaw, pitch, length, difference, blend, weight, bend;

    if (!side) {
        sign = 1.0f;
    }
    yaw = func_0038DAB8(*(f32 *)(moby_bytes + 0xF8), *(f32 *)(pvars + 0x618));
    target.q = 0;
    target.v.x = lateral_offset * func_0038D0B0(yaw);
    target.v.y = -lateral_offset * func_0038D098(yaw);
    offset = target;
    vec_sub_ba(&target, pvars + 0x80, moby_bytes + 0x10);
    target.v.z = 0.0f;
    func_0038CF68(&target, &target, 5.0f);
    vec_add_ba(&target, moby_bytes + 0x10, &target);
    vec_add_ba(&target, &target, &offset);

    func_003C2F58(moby_bytes, side * 3 + 6, &joint);
    vec_sub_ab(&delta, &target, &joint);
    pitch = func_0038DB48(func_0038D160(func_0038CED8(&delta), delta.v.z) + pitchBias);
    if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    func_00382760(&aim, 1.5f, func_0038DB00(yaw, sign * restAngle), pitch);
    length = func_0038CEA8(&aim);
    vec_add_ab(&aim, &joint, &aim);
    length *= 1.3089968f;
    difference = func_0038DB00(func_0038D160(target.v.x - aim.v.x, target.v.y - aim.v.y), yaw);

    blend = (4.0f - func_0038CF38(&aim, &target)) / length;
    if (blend > 1.0f) {
        blend = 1.0f;
    } else if (blend < -1.0f) {
        blend = -1.0f;
    }
    if (blend > 0.0f) {
        blend *= 0.5235988f;
    } else {
        blend = -blend * -0.785398f;
    }
    weight = difference / (difference > 0.0f ? 0.5235988f : -0.785398f);
    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < -1.0f) {
        weight = -1.0f;
    }

    side_vars = pvars + side * sizeof(ArmLayer_003B3DB0);
    bend = func_0038DB48(sign * difference * weight + blend * (1.0f - weight));
    bend = func_L07_003B48E8(bend, -0.785398f, 0.5235988f);
    ((ArmLayer_003B3DB0 *)(side_vars + 0x3D0))->target.z = sign * bend;
    ((ArmLayer_003B3DB0 *)(side_vars + 0x3D0))->target.x = sign * pitch;
    func_00382760(&point, 1.5f, func_0038DB48(yaw + sign * (bend - restAngle)), pitch);
    vec_add_ba(&point, &joint, &point);
    vec_sub_ab(&local, &target, &point);

    angles.q = 0;
    angles.v.z = yaw;
    func_0038D308(yawMatrix, &angles);
    func_0038D308(armMatrix, &((ArmLayers_003B3DB0 *)pvars)->shoulder[side].target);
    func_0038D5F0(armMatrix, yawMatrix, armMatrix);
    func_L01_0040EE50(armMatrix, armMatrix);
    func_0038D000(&local, &local, armMatrix);

    {
        f32 *elbowYaw = &((ArmLayer_003B3DB0 *)(side_vars + 0x4D0))->target.z;
        ((ArmLayer_003B3DB0 *)(side_vars + 0x4D0))->target.y = -func_0038D160(func_0038CED8(&local), local.v.z);
        *elbowYaw = sign * func_0038D160(local.v.x, local.v.y);
        if (*elbowYaw > 0.785398f) {
            *elbowYaw = 0.785398f;
        } else if (*elbowYaw < -0.5235988f) {
            *elbowYaw = -0.5235988f;
        }
    }
}
/* localdecomp:end func_L07_003B3DB0 */

/* localdecomp:start func_L07_003B4250 */
extern f32 func_0038DBA0(f32, f32);
extern void func_L07_003B4978(void *, u8);

/* For each arm selected by the bits at pvars+0x667, aims the shoulder to -90 degrees and emits
   muzzle flames once it has nearly got there. */
void func_L07_003B4250(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x667] >> i) & 1) {
            *(f32 *)(pvars + i * 0x80 + 0x434) = -1.5707964f;
            if (func_0038DBA0(*(f32 *)(pvars + i * 0x80 + 0x414), -1.5707964f) < 0.17453292f)
                func_L07_003B4978(moby, i);
        }
    }
}
/* localdecomp:end func_L07_003B4250 */
