#include "common.h"

/* localdecomp:start func_L34_003515A0 */
s32 func_003C24B0(s32, s32);
void func_L01_00456160(s32, s32);
void func_003C7C38(s32);
void func_L01_004450F0(s32, s32, s32);

/* Spawns a class 0x16F4 shot from the given moby and returns it, or 0. With small set it is
   shrunk to 0.4 of its size and starts in state 2. */
s32 func_L34_003515A0(s32 owner, s32 small) {
    u8 *shot = (u8 *)func_003C24B0(0x16F4, 0x80);
    u8 *pvars;

    if (shot != 0) {
        func_L01_00456160((s32)shot, owner);
        *(s32 *)(shot + 0xF4) = 0;
        func_003C7C38((s32)shot);
        pvars = *(u8 **)(shot + 0x68);
        *(s32 *)(pvars + 0x0) = 0x14D;
        *(s32 *)(pvars + 0x10) = -1;
        *(s32 *)(pvars + 0x14) = 0;
        if (small != 0) {
            *(f32 *)(shot + 0x2C) = *(f32 *)(shot + 0x2C) * 0.4f;
            func_L01_004450F0((s32)shot, 2, -1);
        }
    }
    return (s32)shot;
}
/* localdecomp:end func_L34_003515A0 */

/* localdecomp:start func_L34_00351648 */
typedef struct {
    f32 x;
    f32 y;
    u8 pad8[8];
} E_00351648;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    E_00351648 e[1];
} T_00351648;

extern u8 D_001A30B0[];
extern u8 D_001A4BE0[];
extern T_00351648 *D_L34_0021D840[];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L34_00351B58(u8 *);
extern void func_L34_00352018(u8 *);
extern void func_L34_00351C68(u8 *);
extern void func_L34_00351D48(u8 *);
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 fabsf(f32);

/* Update of a flying vid-comic craft: it comes down to its attack height (state 1), moves into
   the hero's y plane (2), then strafes along its spline, firing bursts of three shots when the
   hero is close ahead (3). Keeps its engine sound going. */
void func_L34_00351648(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 sequence;
    T_00351648 *spline;
    u8 *sound;

    sound_slot = *(s32 *)(pvars + 0x18C);
    if (sound_slot == -1 || (sound = D_001A30B0 + (sound_slot << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
        *(s32 *)(pvars + 0x18C) = func_003A52A0(0, 4, moby);
    }
    func_L34_00351B58(moby);
    switch (moby[0x20]) {
    case 0:
        func_L34_00352018(moby);
        func_L01_004450F0((s32)moby, 3, -1);
        break;
    case 1:
        *(f32 *)(pvars + 0x64) = 0.2617994f;
        func_L01_00448890(moby + 0xF8, pvars + 0x168, 0, -1.5707964f, 0.0069813174f, 0.0034906587f, 0.17453294f);
        func_003C41A0((f32 *)(moby + 0x18), pvars + 0x170, *(f32 *)(pvars + 0x16C), 0.006f, 0.0028000001f, 0.14000002f);
        func_L34_00351C68(moby);
        if (fabsf(*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x16C)) < 2.5f) {
            func_L01_004450F0((s32)moby, 2, -1);
        }
        break;
    case 2: {
        u8 *hero;

        *(f32 *)(pvars + 0x64) = 0.7853982f;
        func_L01_00448890(moby + 0xF8, pvars + 0x168, 0, -1.5707964f, 0.0069813174f, 0.0034906587f, 0.17453294f);
        func_003C41A0((f32 *)(moby + 0x18), pvars + 0x170, *(f32 *)(pvars + 0x16C), 0.006f, 0.0028000001f, 0.10000001f);
        hero = D_001A4BE0;
        func_003C41A0((f32 *)(moby + 0x14), pvars + 0x174, *(f32 *)(hero + 0x84), 0.0028000001f, 0.002f, 0.10000001f);
        func_L34_00351C68(moby);
        if (fabsf(*(f32 *)(moby + 0x14) - *(f32 *)(hero + 0x84)) < 1.5f) {
            *(f32 *)(pvars + 0x154) = *(f32 *)(moby + 0x18);
            *(s32 *)(pvars + 0x14C) = 0;
            func_L01_004450F0((s32)moby, 3, -1);
        }
        break;
    }
    case 3: {
        u8 *hero = D_001A4BE0;

        func_003C41A0((f32 *)(moby + 0x14), pvars + 0x174, *(f32 *)(hero + 0x84), 0.0028000001f, 0.002f, 0.10000001f);
        if (*(s32 *)(pvars + 0x17C) == 0 && func_0038CAD0(pvars + 0x188) != 0) {
            if (func_0038DBA0(*(f32 *)(moby + 0xF8),
                              func_0038D160(*(f32 *)(hero + 0x80) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(hero + 0x84) - *(f32 *)(moby + 0x14))) < 1.5707964f
                && fabsf(*(f32 *)(hero + 0x80) - *(f32 *)(moby + 0x10)) < 3.0f) {
                *(s32 *)(pvars + 0x17C) = 1;
                *(s32 *)(pvars + 0x180) = 3;
            }
        }
        if (*(s32 *)(pvars + 0x17C) != 0) {
            sequence = moby[0x43];
            if (sequence == 0) {
                func_003C3A10(moby, 1, 0, 2);
            } else if ((moby[0x60] & 2) && sequence != 2) {
                func_003C3A10(moby, 2, 0, 2);
            }
            if (func_0038CAD0(pvars + 0x184) != 0) {
                func_L34_003515A0((s32)moby, 1);
                *(s32 *)(pvars + 0x184) = func_00382498(6, 12);
                if (--*(s32 *)(pvars + 0x180) <= 0) {
                    *(s32 *)(pvars + 0x17C) = 0;
                    *(s32 *)(pvars + 0x188) = 100;
                }
            }
        } else {
            sequence = moby[0x43];
            if (sequence == 2) {
                func_003C3A10(moby, 3, 0, 2);
            } else if ((moby[0x60] & 2) && sequence != 0) {
                func_003C3A10(moby, 0, 0, 2);
            }
        }
        if (*(s32 *)(pvars + 0x140) != -1) {
            spline = D_L34_0021D840[*(s32 *)(pvars + 0x140)];
            if (*(f32 *)(moby + 0x10) < spline->e[0].x && *(f32 *)(moby + 0x10) < spline->e[spline->count - 1].x) {
                *(s32 *)(pvars + 0x144) = 1;
            } else if (spline->e[0].x < *(f32 *)(moby + 0x10) && spline->e[spline->count - 1].x < *(f32 *)(moby + 0x10)) {
                *(s32 *)(pvars + 0x144) = -1;
            }
            func_L34_00351D48(moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L34_00351648 */

/* localdecomp:start func_L34_00351B58 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A4F28(s32);
extern void func_L34_00351EB0(void *);
extern void func_003C2880(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern u8 D_001A30B0[];

/* Destroys the craft when it has been hit (stops its sound, explodes and removes it); otherwise
   runs its joint layer. */
void func_L34_00351B58(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot;

    if (func_L01_00447490(moby, 0x10000, 0) != 0) {
        sound_slot = *(s32 *)(pvars + 0x18C);
        if (sound_slot != -1) {
            u8 *sound = D_001A30B0 + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        *(s32 *)(pvars + 0x18C) = -1;
        func_L34_00351EB0(moby);
        func_003C2880(moby);
    } else {
        func_L01_0044E850(moby, pvars, 3, 0.028800001f, 0.43200004f);
    }
}
/* localdecomp:end func_L34_00351B58 */

/* localdecomp:start func_L34_00351C18 */
s32 func_003C24B0(s32, s32);
void func_L01_00456160(s32, s32);

/* Spawns a flying craft (class 0x16F5) from the given moby and returns it, or 0. */
s32 func_L34_00351C18(s32 owner) {
    s32 moby;

    moby = func_003C24B0(0x16F5, 0x1C0);
    if (moby != 0) {
        func_L01_00456160(moby, owner);
    }
    return moby;
}
/* localdecomp:end func_L34_00351C18 */

/* localdecomp:start func_L34_00351C68 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00351C68;

extern void func_L01_0043A430(void *, s32, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C3FC0(void *, void *);

/* Spins the craft's three animated joints, adding their layers the first time. */
void func_L34_00351C68(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_00351C68 angles;

    if (pvars[0x81] == 0) {
        func_L01_0043A430(moby, 0, pvars + 0x80);
    }
    qzero(&angles);
    *(f32 *)(pvars + 0x15C) = func_0038DAB8(*(f32 *)(pvars + 0x15C), 0.38397247f);
    angles.z = *(f32 *)(pvars + 0x15C);
    func_003C3FC0(pvars + 0x90, &angles);
    *(f32 *)(pvars + 0x160) = func_0038DAB8(*(f32 *)(pvars + 0x160), 0.12915437f);
    if (pvars[0xC1] == 0) {
        func_L01_0043A430(moby, 1, pvars + 0xC0);
    }
    qzero(&angles);
    angles.y = *(f32 *)(pvars + 0x160);
    func_003C3FC0(pvars + 0xD0, &angles);
    if (pvars[0x101] == 0) {
        func_L01_0043A430(moby, 2, pvars + 0x100);
    }
    func_003C3FC0(pvars + 0x110, &angles);
}
/* localdecomp:end func_L34_00351C68 */

/* localdecomp:start func_L34_00351D48 */
#include "vu0.h"
extern f32 func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_L34_00351C68(u8 *);

/* One tick of strafing: eases the x speed toward the maximum in the current direction, turns to
   face it, moves and bobs the craft and updates its joints. */
void func_L34_00351D48(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 facing;

    func_003C41A0((f32 *)(pvars + 0x148), pvars + 0x164, (f32)*(s32 *)(pvars + 0x144) * *(f32 *)(pvars + 0x178),
                  0.020000001f, 0.020000001f, 0.0028000001f);
    facing = 0.0f;
    if ((f32)*(s32 *)(pvars + 0x144) < 0.0f) {
        facing = 3.1415927f;
    }
    func_L01_00448890(moby + 0xF8, pvars + 0x168, 0, facing, 0.0069813174f, 0.0034906587f, 0.17453294f);
    *(f32 *)(moby + 0x10) += *(f32 *)(pvars + 0x148);
    func_L01_0044EAE0(moby, pvars + 0x14C, pvars + 0x150, 0.25f, 0.06981318f, *(f32 *)(pvars + 0x154));
    *(f32 *)(pvars + 0x64) = fabs_asm(*(f32 *)(pvars + 0x148)) * 0.47123888f / *(f32 *)(pvars + 0x178);
    *(f32 *)(pvars + 0x60) = -(*(f32 *)(pvars + 0x168) * 0.5235988f) / 0.17453294f;
    func_L34_00351C68(moby);
}
/* localdecomp:end func_L34_00351D48 */

/* localdecomp:start func_L34_00351EB0 */
typedef int s128_00351EB0 __attribute__((mode(TI)));

extern u8 D_L34_001D66B0[8];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void *func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* follows func_L01_003E1DC0's call of func_L01_003303B8 */
void func_L34_00351EB0(void *moby) {
    s128_00351EB0 position;
    s128_00351EB0 *position_ptr = &position;

    position = *(s128_00351EB0 *)((u8 *)moby + 0x10);
    func_L01_00451FE0(moby, 0xF, D_L34_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    func_003A52A0(2, 0, moby);
    func_L01_003303B8(position_ptr, 1, 25, 20, 20, 20, 45, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L34_00351EB0 */

/* localdecomp:start func_L34_00352018 */
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);

/* Sets up the craft's strafing: direction, a random top speed around 0.1, a random bob phase and
   its current height as the base. */
void func_L34_00352018(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 speed;

    *(s32 *)(pvars + 0x144) = 1;
    speed = func_003824E0(0.8f, 1.2f) * 0.10000001f;
    *(f32 *)(pvars + 0x178) = speed;
    *(f32 *)(pvars + 0x14C) = func_00382538();
    *(f32 *)(pvars + 0x154) = *(f32 *)(moby + 0x18);
}
/* localdecomp:end func_L34_00352018 */

/* localdecomp:start func_L34_00352090 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[0x28 - 0x24];
    f32 f28;
    f32 f2C;
} V_00352090;

typedef struct {
    u8 pad0[0x10];
    u8 *f10;
    u8 pad14[0x16C - 0x14];
    u8 *f16C;
} T_00352090;

extern T_00352090 D_L34_0021F218;
extern f32 D_L34_001DD758;
extern f32 D_L34_001DD75C;
extern f32 D_L34_001DD760;
extern s32 D_L34_001DD768;
extern s32 D_L34_001DD76C;
extern f32 D_L34_001DD770;
extern f32 D_L34_001DD774;
extern f32 D_L34_001DD778;
extern f32 D_L34_001DD77C;
extern f32 D_L34_001DD780;
extern f32 D_L34_001DD784;
__asm__(".extern D_L34_001DD758, 4");
__asm__(".extern D_L34_001DD75C, 4");
__asm__(".extern D_L34_001DD760, 4");
__asm__(".extern D_L34_001DD768, 4");
__asm__(".extern D_L34_001DD76C, 4");
__asm__(".extern D_L34_001DD770, 4");
__asm__(".extern D_L34_001DD774, 4");
__asm__(".extern D_L34_001DD778, 4");
__asm__(".extern D_L34_001DD77C, 4");
__asm__(".extern D_L34_001DD780, 4");
__asm__(".extern D_L34_001DD784, 4");

extern s32 func_L01_00448D88(u32, s32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00471BF0(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00382468(s32);

/* Emits this frame's particles of the flame jet at the given position: fire puffs, sparks and
   two layers of spinning sprites, each at its own rate. */
void func_L34_00352090(u8 *moby, void *position) {
    V_00352090 *pvars = *(V_00352090 **)(moby + 0x68);
    f32 velocity[4];
    f32 puff_size;
    f32 abs_speed;
    f32 axis_speed;
    s32 color_start;
    s32 color_end;
    u8 *particle;

    puff_size = D_L34_001DD758;
    color_start = func_L01_00448D88(0x4F007FFF, 0);
    color_end = func_L01_00448D88(0x1F00007F, 0);
    pvars->f2C += D_L34_001DD77C;
    while (pvars->f2C >= 1.0f) {
        pvars->f2C -= 1.0f;
        func_00382580(velocity, D_L34_001DD75C * 0.020000001f, D_L34_001DD760 * 0.020000001f);
        axis_speed = -(D_L34_001DD760 * 3.0f * 0.020000001f * *(f32 *)(moby + 0xE8));
        velocity[2] = fabs_asm(velocity[2]) + axis_speed;
        func_L01_00465738(position, velocity, color_start, color_end, func_00382498(0x11, 0x1D), 1, -1, -1, 0, puff_size * 40000.0f);
    }
    pvars->f28 += D_L34_001DD780;
    while (pvars->f28 >= 1.0f) {
        pvars->f28 -= 1.0f;
        func_00382580(velocity, D_L34_001DD770 * 0.020000001f, D_L34_001DD774 * 0.020000001f);
        abs_speed = fabs_asm(velocity[2]);
        axis_speed = -(func_003824E0(D_L34_001DD760, D_L34_001DD760 * 4.0f) * 0.020000001f * *(f32 *)(moby + 0xE8));
        velocity[2] = abs_speed + axis_speed + D_L34_001DD778;
        func_L01_00471BF0(position, velocity, func_00382498(D_L34_001DD76C, D_L34_001DD768));
    }
    pvars->f20 += D_L34_001DD784;
    while (pvars->f20 >= 1.0f) {
        pvars->f20 -= 1.0f;
        func_0038CE20(velocity, moby + 0xE0, -0.18f);
        particle = func_L01_00475C60(position, velocity, 0x19, 1, 0x7F00B4FF, 0x3000B4FF, 147000.0f, 42000.0f, -5.0f, 0);
        if (particle != 0) {
            particle[2] = *D_L34_0021F218.f10;
            particle[3] = func_00382468(2) ? 0x44 : 0x48;
        }
        particle = func_L01_00475C60(position, velocity, 0xC, 1, 0x7F007EFF, 0x40007EFF, 63000.004f, 21000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = *D_L34_0021F218.f16C;
            particle[3] = 0x48;
        }
    }
}
/* localdecomp:end func_L34_00352090 */
