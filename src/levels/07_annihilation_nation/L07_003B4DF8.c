#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by earlier blocks of L07_003AF600.c, which this file was cut from */
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad[0x144];
    void *w144;
    s32 w148;
} Pool_003AF678;
extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_00448890(char *a0, char *a1, int a2, float f12, float f13,
                              float f14, float f15);
extern void func_003C2F58(void *, s32, void *);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_00456230(void *, s32);
extern s32 func_L07_003A2380(u8, s32, u8, s16);
extern s32 func_0038CB00(void *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L07_003B4B68(void *, s16, f32);
extern f32 func_L01_004474E8(void *, s32);
extern void func_L01_00459BE8(void *, s32, f32);
extern void func_003C4A40(void *, void *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_0044E820(void *, s32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void func_L07_003A2450(void);
extern void func_L07_003315B0(void *);
extern s32 func_L07_00333D20(s32);
extern void func_L07_003B4DF8(u8 *);

/* localdecomp:start func_L07_003B4DF8 */
typedef struct { u8 pad[0x1F0]; u8 *p; } G_003B4DF8;
extern G_003B4DF8 D_L07_0021EC98;
/* Emits exhaust flames from joints 14 and 15, two particles each, blown backwards along the
   moby's axis. */
void func_L07_003B4DF8(u8 *moby) {
    extern void func_003C2F58(void *, s32, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C4C18(void *, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_0046FB40(void *, void *, s32, u32, s32, s32, s32, s32, f32, f32, f32);
    f32 position[4];
    f32 velocity[4];
    s32 joint_or_life, j, next;
    s32 spin_speed = 3;
    G_003B4DF8 *effect_table = &D_L07_0021EC98;
    f32 start_size, end_size, growth;
    u8 *particle;
    joint_or_life = 0;
    do {
        func_003C2F58(moby, joint_or_life + 14, position);
        next = joint_or_life + 1;
        for (j = 1; j >= 0; j--) {
            func_0038CE20(velocity, moby + 0xC0, -func_003824E0(0.20000001788139343f, 0.30000001192092896f));
            func_003C4C18(velocity, 0.08000000566244125f);
            joint_or_life = func_00382498(40, 60);
            start_size = func_003824E0(63000.00390625f, 147000.0f);
            end_size = func_003824E0(315000.0f, 525000.0f);
            growth = func_003824E0(-0.004000000189989805f, -0.00800000037997961f);
            particle = func_L01_0046FB40(position, velocity, joint_or_life, 0x202020, func_00382468(2) ? spin_speed : -3, 96, 0, 0, start_size, end_size, growth);
            if (particle) {
                u8 color = effect_table->p[1];
                particle[3] = 0x44;
                particle[2] = color;
            }
        }
        joint_or_life = next;
    } while (joint_or_life < 2);
}
/* localdecomp:end func_L07_003B4DF8 */

/* localdecomp:start func_L07_003B4FD0 */
extern s32 func_L01_0045A9F0_003B4FD0(void *);
extern s32 func_L01_0045A748_003B4FD0(void *, void *);
extern void func_L07_003B5CC8(u8 *);
extern void func_L07_003B5E08(u8 *);
extern void func_L07_003B64D0(u8 *, s32);
extern s32 func_L01_0040E020(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_004395E0(void *);
extern f32 func_L01_0040F518(f32, f32);
extern s32 func_00382468(s32);
extern void func_L03_0043FC00(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L07_003B6BD8(u8 *, s32);
extern void func_L07_003B6800(u8 *);
extern f32 func_L07_003B6DC8(u8 *, u8 *);
extern void func_L07_003B6E98(u8 *, u8);
extern s32 func_L07_003B6CD8(u8 *, u8);
extern void func_L07_003B70F0(u8 *, u8);
extern void func_L07_003B7230(u8 *);
extern void func_L07_003B6998(u8 *);
extern void func_L07_003B6AE8(u8 *);
extern void func_L07_003B7378(void *);
extern void func_L07_003B68F0(u8 *);
extern void func_L07_003B8D80(u8 *);
extern void func_L07_003B6B38(u8 *);
extern u8 *D_L07_001DF41C;
extern u8 D_L07_001DE478[8];
__asm__(".extern D_L07_001DE478, 8");
extern u8 D_L07_001E1EC0[];

typedef struct { f32 rate; s32 pad4; s32 count; s32 phase; u8 pad10[0x10]; } Fx_003B4FD0;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B4FD0;

/* Main update of a jumping boss. It drives in, then alternates between beam volleys from its
   joints, thrown projectiles, a close-range strike and leaps to new spots, changes tactics when
   hurt, and at state 25 blows up. */
void func_L07_003B4FD0(u8 *moby) {
    u8 *pvars;
    u8 *home;
    u8 *flags;
    f32 turn_limit;
    f32 target_yaw;
    f32 turn_step;
    f32 frame;
    s32 command;
    u8 throw_window;
    s32 attack_set;
    V4_003B4FD0 destination;

    if (moby[0x20] == 0) {
        func_L07_003B5CC8(moby);
    }
    func_L07_003B5E08(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        func_L01_0045A9F0_003B4FD0(moby);
        if (func_0038CB00(pvars + 0x19E)) {
            func_L07_003B64D0(moby, 3);
        }
        break;
    case 3:
        func_L07_003B64D0(moby, 4);
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(u16 *)(moby + 0x34) |= 0x5000;
        }
        func_L01_0045A748_003B4FD0(moby, *(u8 **)(pvars + 0x190) + 0x10);
        if (func_L01_0040E570(*(u8 **)(pvars + 0x190) + 0x10, moby + 0x10) < 484.0f) {
            pvars[0x1AE] = 1;
            func_L07_003B64D0(moby, 5);
        }
        break;
    case 5:
        func_L01_0045A9F0_003B4FD0(moby);
        func_L07_003B6BD8(moby, 0);
        break;
    case 6:
        if (func_L01_004561B8(moby) && *(s16 *)(pvars + 0x328) == 0) {
            func_L07_003A2380(2, (s32)moby, 0, 100);
            *(s16 *)(pvars + 0x328) = 500;
        }
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 7);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            if (*(s16 *)(pvars + 0x32A) == 0) {
                func_L07_003A2380(14, (s32)(D_L07_001DF41C + (*(s32 *)(pvars + 0x300) << 8)), 0, 100);
                *(s16 *)(pvars + 0x32A) = 1000;
            }
            func_L01_00456230(moby, 0);
        }
        func_L01_0045A9F0_003B4FD0(moby);
        func_L07_003B6800(moby);
        if (func_L01_0040E570(moby + 0x10, pvars + 0x80) < 64.0f) {
            func_L07_003B64D0(moby, 0x11);
        } else if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 8);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 0x31A) = 75;
            if (pvars[0x321] == 5) {
                *(s16 *)(pvars + 0x318) = 333;
            } else {
                *(s16 *)(pvars + 0x318) = 500;
            }
            pvars[0x31C] = 5;
            pvars[0x31D] = func_00382468(4);
        }
        home = pvars + 0x80;
        func_L01_0045A9F0_003B4FD0(moby);
        turn_limit = 0.5235988f;
        func_L07_003B6800(moby);
        target_yaw = func_L07_003B6DC8(moby, home);
        turn_step = (func_0038DBA0(*(f32 *)(moby + 0xF8), target_yaw) / turn_limit * 0.7f + 0.3f) * 0.020943953f;
        if (moby[0x42] == 8) {
            *(f32 *)(moby + 0xF8) = func_0038DB00(*(f32 *)(moby + 0xF8), turn_step);
            if (func_0038DB00(*(f32 *)(moby + 0xF8), target_yaw) < -0.5235988f && moby[0x43] != 7) {
                func_003C3A10(moby, 7, 0, 2);
            }
        } else if (moby[0x42] == 7) {
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), turn_step);
            if (turn_limit < func_0038DB00(*(f32 *)(moby + 0xF8), target_yaw) && moby[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 2);
            }
        }
        func_0038CB00(pvars + 0x31A);
        if (func_L01_0040E020(pvars + 0x31C)) {
            func_L07_003B6E98(moby, pvars[0x31D]);
            pvars[0x31C] = 5;
            pvars[0x31D] = (pvars[0x31D] + 1) % 4;
        }
        if (func_L01_0040E570(moby + 0x10, pvars + 0x80) < 64.0f) {
            func_L07_003B64D0(moby, 0x11);
        } else if (func_0038CB00(pvars + 0x318) || func_L07_003B6CD8(moby, 1)) {
            *(s32 *)(pvars + 0xD8) &= ~0x10;
            func_L07_003B64D0(moby, 9);
        }
        break;
    case 9:
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 10);
        }
        break;
    case 10:
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            pvars[0x320]++;
            if (pvars[0x321] == 0 || pvars[0x321] == 5) {
                func_L07_003B6998(moby);
            } else if (pvars[0x320] >= 2) {
                pvars[0x320] = 0;
                func_L07_003B6998(moby);
            } else {
                if (*(s16 *)(pvars + 0x328) == 0) {
                    func_L07_003A2380(4, (s32)moby, 0, 100);
                    *(s16 *)(pvars + 0x328) = 500;
                }
                func_L07_003B64D0(moby, 12);
            }
        }
        break;
    case 11:
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 12);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            func_L01_00456230(moby, 0);
        }
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 13);
        }
        break;
    case 13:
        func_L01_0045A9F0_003B4FD0(moby);
        if (func_L01_004561B8(moby)) {
            pvars[0x31E] = 0xFF;
            *(s16 *)(pvars + 0x318) = 200;
            if (pvars[0x321] == 2) {
                *(s16 *)(pvars + 0x318) = 100;
            }
        }
        throw_window = (s32)(func_L01_0040F518(func_L01_004395E0(moby) + 1.0f, 10.0f) * 0.5f);
        if (pvars[0x31E] != 0xFF && pvars[0x31E] != throw_window) {
            func_L07_003B70F0(moby, D_L07_001DE478[throw_window]);
        }
        pvars[0x31E] = throw_window;
        if (pvars[0x321] == 3) {
            if ((D_L07_001DF41C + (*(s32 *)(pvars + 0x300) << 8))[0x20] == 1) {
                pvars[0x321] = 4;
                func_L07_003B64D0(moby, 14);
            } else if (func_0038CB00(pvars + 0x318)) {
                func_L07_003B64D0(moby, 14);
            }
        } else if (func_0038CB00(pvars + 0x318) || func_L07_003B6CD8(moby, 1)) {
            func_L07_003B64D0(moby, 14);
        }
        break;
    case 14:
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            if (pvars[0x321] == 5) {
                func_L07_003B64D0(moby, 7);
            } else if (pvars[0x321] == 3) {
                func_L07_003B64D0(moby, 0x16);
            } else if (pvars[0x321] == 4) {
                pvars[0x321] = 5;
                func_L07_003B6B38(moby);
            } else {
                func_L07_003B64D0(moby, 15);
            }
        }
        break;
    case 15:
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            pvars[0x320]++;
            if (pvars[0x321] == 0) {
                func_L07_003B6998(moby);
            } else if (pvars[0x320] >= 2) {
                pvars[0x320] = 0;
                func_L07_003B6998(moby);
            } else {
                func_L07_003B64D0(moby, 7);
            }
        }
        break;
    case 17:
        frame = func_L01_004395E0(moby);
        if (moby[0x42] == 14 && 10.0f <= frame && frame <= 20.0f) {
            func_L07_003B7230(moby);
        }
        if (moby[0x60] & 2) {
            func_L07_003B6998(moby);
        }
        break;
    case 18:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0xD8) &= ~0x415;
            *(u16 *)(moby + 0x34) &= 0xAFFF;
            if (0.0f < *(f32 *)(pvars + 0x148)) {
                *(f32 *)(pvars + 0x148) = 0.0f;
            }
        }
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            func_L07_003B6AE8(moby);
        }
        break;
    /* States 19 to 21 are a leap to the point at pvars+0x2F0: take-off, flight and landing;
       pvars+0x322 is the state to go to after landing, 0xFF to pick a new attack. */
    case 19:
        if (func_L01_004561B8(moby)) {
            flags = pvars + 0xA0;
            *(s32 *)(flags + 0x38) |= 0x415;
        }
        if (moby[0x42] == 2 && 5.0f < func_L01_004395E0(moby)) {
            func_L07_003B7378(moby);
            func_L07_003B68F0(moby);
            destination = *(V4_003B4FD0 *)(moby + 0x10);
            destination.z += 50.0f;
            func_L01_0045A748_003B4FD0(moby, &destination);
        } else {
            func_L01_0045A9F0_003B4FD0(moby);
        }
        if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 0x14);
        }
        break;
    case 20:
        if (func_L01_004561B8(moby)) {
            *(f32 *)(pvars + 0x314) = func_0038CF38(moby + 0x10, pvars + 0x2F0);
        }
        func_L07_003B7378(moby);
        func_L07_003B68F0(moby);
        destination = *(V4_003B4FD0 *)(pvars + 0x2F0);
        destination.z += func_0038CF38(moby + 0x10, &destination) * 20.0f / *(f32 *)(pvars + 0x314) + 5.0f;
        if (func_L01_0045A748_003B4FD0(moby, &destination) & 0x80) {
            func_L07_003B64D0(moby, 0x15);
        }
        break;
    case 21:
        if (moby[0x42] != 4 || func_L01_004395E0(moby) <= 15.0f) {
            func_L07_003B7378(moby);
            func_L07_003B68F0(moby);
            func_L01_0045A748_003B4FD0(moby, pvars + 0x2F0);
        } else {
            if (func_L01_004561B8(moby)) {
                if (pvars[0x322] != 0x16) {
                    Fx_003B4FD0 *fx = (Fx_003B4FD0 *)D_L07_001E1EC0;
                    fx[1].rate = 0.05f;
                    fx[1].count = 12;
                    fx[2].rate = 0.05f;
                    fx[2].count = 12;
                    fx[1].phase = 0;
                }
                func_L07_003B8D80(moby);
            }
            func_L01_0045A9F0_003B4FD0(moby);
        }
        if (moby[0x60] & 2) {
            *(s32 *)(pvars + 0xD8) &= ~0x415;
            if (pvars[0x322] == 0xFF) {
                attack_set = pvars[0x31F];
                if (pvars[0x321] == 5) {
                    attack_set = 1;
                } else if (pvars[0x321] == 1 || func_L07_003B6CD8(moby, 0)) {
                    if (attack_set) {
                        attack_set = 0;
                    } else {
                        attack_set = 1;
                    }
                }
                func_L07_003B6BD8(moby, attack_set);
            } else {
                func_L07_003B64D0(moby, pvars[0x322]);
            }
            if (pvars[0x321] == 5) {
                func_L07_003A2380(5, (s32)moby, 0, 100);
            }
        }
        break;
    /* pvars+0x321 is the stage of the fight; the byte at +0xBC is a command another moby sets on
       the boss. */
    case 22:
        func_L01_0045A9F0_003B4FD0(moby);
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 0x318) = func_00382468(100) + 200;
        }
        func_0038CB00(pvars + 0x318);
        if (pvars[0x321] == 3) {
            if ((D_L07_001DF41C + (*(s32 *)(pvars + 0x300) << 8))[0x20] == 1) {
                pvars[0x321] = 5;
                func_L07_003A2380(7, (s32)moby, 0, 100);
                func_L07_003B6B38(moby);
            } else if (*(s16 *)(pvars + 0x318) == 0) {
                func_L07_003B64D0(moby, 12);
            }
        } else {
            command = moby[0xBC];
            if (command == 4) {
                pvars[0x321] = 3;
                func_L07_003B64D0(moby, 12);
                moby[0xBC] = 0;
            } else if (command == 3) {
                func_L07_003B6B38(moby);
                moby[0xBC] = 0;
            } else if (*(s16 *)(pvars + 0x318) == 0) {
                if (command == 2) {
                    func_L07_003B64D0(moby, 0x17);
                    moby[0xBC] = 0;
                } else if (command == 1) {
                    func_L07_003B64D0(moby, 0x18);
                    moby[0xBC] = 0;
                }
            }
        }
        break;
    case 23:
    case 24:
        func_L01_0045A9F0_003B4FD0(moby);
        if (moby[0x60] & 2) {
            func_L07_003B64D0(moby, 0x16);
        }
        break;
    case 25:
        if (moby[0x60] & 2) {
            func_L07_003A2450();
            if (func_00382468(2)) {
                func_L07_003A2380(0x4F, (s32)moby, 0, 100);
            } else {
                func_L07_003A2380(0x50, (s32)moby, 0, 100);
            }
            func_L03_0043FC00(moby, 0x1FFF, D_L07_001D66B0, 2, 3, 0xFF, 0xB4, 0,
                3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f);
            func_L07_003315B0(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B4FD0 */

/* localdecomp:start func_L07_003B5CC8 */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0044E7D8(void *);
extern void func_L07_003B6320(u8 *);
extern void func_L07_003B62C8(u8 *);

/* One-time setup of the jumping boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void func_L07_003B5CC8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 base_health;

    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    *(f32 *)(pvars + 0x40) = 1.0f;
    pvars[0x3E] = 3;
    *(u16 *)(pvars + 0x32C) = *(u16 *)(pvars + 0x34);
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    base_health = *(u16 *)(moby + 0xB6);
    pvars[0x39] = 0;
    *(f32 *)(pvars + 0xA0) = 3.0f;
    *(f32 *)(pvars + 0xA4) = 1.2f;
    *(f32 *)(pvars + 0xA8) = 1.2f;
    *(f32 *)(pvars + 0xAC) = 1.2f;
    *(f32 *)(pvars + 0xB0) = 3.1415927f;
    *(f32 *)(pvars + 0xD0) = 0.7853982f;
    *(f32 *)(pvars + 0xCC) = 0.00392f;
    *(f32 *)(pvars + 0xD4) = 0.2f;
    *(u16 *)(pvars + 0x32E) = base_health;
    func_L01_0045BD78(moby, 0.072000005f, 0.40000004f, 0.0012566372f, 0.06283186f);
    *(void **)(pvars + 0x194) = func_L07_003B6320;
    *(void **)(pvars + 0x198) = func_L07_003B62C8;
    *(u8 *)(pvars + 0x1AD) = 0xFF;
    *(s16 *)(pvars + 0x19C) = -1;
    *(s32 *)(pvars + 0x33C) = func_L01_0044E7D8(moby);
    func_L07_003B62C8(moby);
}
/* localdecomp:end func_L07_003B5CC8 */

/* localdecomp:start func_L07_003B5E08 */
typedef struct { u8 bytes[16]; } Saved_003B5E08;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x89]; s16 oclass; } M_003B5E08;
typedef struct {
    u8 pad0[0x30]; f32 health; s16 max_health; u8 pad36[0x11]; u8 color;
    u8 pad48[0x16]; u8 flag5E, pad5F, flag60; u8 pad61[0xF]; Saved_003B5E08 damage;
    u8 pad80[0x110]; s32 anim; u8 pad194[0x11C]; u8 bone[0x50]; s32 child_index;
    u8 pad304[4]; M_003B5E08 *child; u8 pad30C[0x15]; u8 phase; u8 pad322[2]; u8 tracking;
    u8 pad325; u8 effect; u8 pad327; s16 timer; u8 pad32A[6]; s16 cooldown;
    u8 pad332[10]; s32 saved;
} State_003B5E08;
extern u8 *D_L07_001DF41C;
extern u8 D_L07_001E1EC0[];
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
/* Handles damage and per-frame upkeep for the jumping boss: health and the two stage changes at
   66 and 33 percent, death, the camera+0x144 slot, the health gauge, target search and nearby
   ground probe. */
void func_L07_003B5E08(u8 *moby)
{
    extern s32 func_L01_00447490(void *, s32, s32);
    extern f32 func_L01_004474E8(void *, s32);
    extern s32 func_L01_004AAC98(s32, s32, void *, s32);
    extern void func_L01_00459BE8(void *, s32, f32);
    extern void func_003C4A40(void *, void *);
    extern void func_L01_0044ABD0(void *, void *);
    extern void func_L01_0044E820(void *, s32);
    extern s32 func_0038CB00(void *);
    extern s32 func_L07_003A2380(u8, s32, u8, s16);
    extern void func_L07_003B64D0(u8 *, s32);
    extern void func_L01_0043B9E8(void *, s32, s32, s32);
    extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                                s32, s32, s32, s32, s32, s32, s32);
    extern void func_L07_003315B0(void *);
    extern void func_L01_0047C990(s32, s32, s32, f32);
    extern void func_L01_00456BD0(void *, s32);
    extern s32 func_L07_00333D20(s32);
    extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                                s32, s32, s32, s32);
    extern void func_L07_003B6870(u8 *);
    extern void func_L07_004522E8(void *, s32, void *, f32);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_L01_004472C0(void *);
    Saved_003B5E08 damage_data;
    State_003B5E08 *pvars = *(State_003B5E08 **)(moby + 0x68);
    Saved_003B5E08 *damage_block;
    u8 *helper;
    f32 damage_taken;
    s32 damage_record;
    Pool_003AF678 *pool;
    if (moby[0x20] == 1) return;
    damage_record = func_L01_00447490(moby, -1, 0);
    damage_block = &pvars->damage;
    damage_taken = func_L01_004474E8(moby, damage_record);
    moby[0xA8] = 255;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && damage_taken > 0.0f) {
        if (pvars->cooldown == 0) {
            func_L01_004AAC98(0, 0, moby, 0x1A1C);
            pvars->cooldown = 50;
        }
        pvars->health -= damage_taken;
        func_L01_00459BE8(moby, pvars->color, damage_taken);
        pvars->damage.bytes[7] = 255;
        func_003C4A40(moby, damage_block);
        if ((f32)pvars->max_health * 0.1f <= damage_taken) {
            helper = D_L07_001DF41C + (pvars->child_index << 8);
            if (helper[0xBC] == 0) helper[0xBC] = 2;
        }
    }
    func_L01_0044ABD0(moby, damage_block);
    if (*(s16 *)&pvars->damage == 0) func_L01_0044E820(moby, pvars->saved);
    func_0038CB00(&pvars->cooldown);
    if (pvars->phase == 0) {
        if (pvars->health < (f32)pvars->max_health * 0.66f) {
            func_L07_003A2380(6, (s32)moby, 0, 100);
            func_L07_003B64D0(moby, 18);
            pvars->phase = 1;
            pvars->effect = 3;
            pvars->health = (f32)pvars->max_health * 0.66f;
        }
    } else if (pvars->phase == 1) {
        if (pvars->health < (f32)pvars->max_health * 0.33f) {
            func_L07_003B64D0(moby, 18);
            pvars->phase = 2;
            pvars->effect = 3;
            pvars->health = (f32)pvars->max_health * 0.33f;
        }
    }
    if (pvars->effect) {
        M_003B5E08 *linked = pvars->child;
        if (linked) {
            if (linked->oclass != 0x1C81 || linked->state == 0xFE || linked->state == 0xFD) pvars->child = 0;
        } else {
            ((u8 *)((pvars->child_index << 8) + (s32)D_L07_001DF41C))[0xBC] = pvars->effect;
            pvars->effect = 0;
        }
    }
    if (pvars->health <= 0.0f) {
        damage_data = pvars->damage;
        func_L01_0043B9E8(moby, damage_data.bytes[4], damage_data.bytes[5], damage_data.bytes[6]);
        func_L01_00451FE0(moby, 0x3FFF, D_L07_001D66B0,
                          8.0f, 12.0f, 8.0f, 12.0f, -1.0f, -1.0f, 1.0f, 1.0f, 255, 180, 0, 0, 35, 0, 3);
        func_L07_003315B0(moby);
        return;
    }
    if (pvars->flag5E) {
        func_L07_003315B0(moby);
        pvars->flag5E = 0;
        return;
    }
    if (pvars->flag60) {
        func_L07_003315B0(moby);
        pvars->flag60 = 0;
        return;
    }
    if (pvars->tracking) {
        Pool_003AF678 *g = (Pool_003AF678 *)D_L07_001E1EC0;
        if (g->w144 != moby && g->w144 == 0) {
            g->w144 = moby;
            g->w148 = 0;
        }
    } else {
        Pool_003AF678 *g = (Pool_003AF678 *)D_L07_001E1EC0;
        if (g->w144 == moby) g->w144 = 0;
    }
    pool = (Pool_003AF678 *)D_L07_001E1EC0;
    func_L01_0047C990(2, 0, pool->w144 != moby, pvars->health / (f32)pvars->max_health);
    func_L01_00456BD0(moby, 3);
    damage_record = func_L07_00333D20(pvars->anim);
    func_L01_00456C98(moby, 0.0f, 0.0f, 1.0f, damage_record, 0, 0, 0, 0, 1, 0, 0, 0);
    func_L07_003B6870(moby);
    func_0038CB00(&pvars->timer);
    func_L07_004522E8(moby, 17, pvars->bone, 2.5f);
    if (func_L01_0040E548(pool, moby + 0x10) < 5625.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 70;
    }
}
/* localdecomp:end func_L07_003B5E08 */

/* localdecomp:start func_L07_003B62C8 */
extern u8 D_L07_001E1EC0[];
extern void func_L07_00334740(void *);
extern void func_L07_003B64D0(u8 *, s32);
/* Reset callback: clears the tint, releases the camera+0x144 slot and goes to state 1. */
void func_L07_003B62C8(u8 *moby) {
    u8 *camera = D_L07_001E1EC0;
    u8 *pvars = *(u8 **)(moby + 0x68);
    pvars[0x77] = 0;
    pvars[0x78] = 0;
    pvars[0x79] = 0;
    if (*(u8 **)(camera + 0x144) == moby) *(u8 **)(camera + 0x144) = 0;
    func_L07_00334740(moby);
    func_L07_003B64D0(moby, 1);
}
/* localdecomp:end func_L07_003B62C8 */

/* localdecomp:start func_L07_003B6320 */
extern u8 D_001426E0[];
extern u8 D_00142660[];
/* Spawn callback: scales health by challenge mode or by the player's level (probably maximum
   health), clears the fight's progress and starts in state 2. */
void func_L07_003B6320(u8 *moby) {
    extern s32 func_L01_0041A4F0(void);
    extern f32 func_L07_00334A98(s32);
    extern f32 func_L01_004DFE88(s32);
    extern void func_L07_00334800(u8 *);
    u8 *save_data = D_001426E0;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 ratio, hit_points;
    u8 tint;
    if (!save_data[0x83]) {
        save_data[0x83] = D_00142660[8];
        save_data[0xD7] = D_00142660[0x40];
    }
    if (func_L01_0041A4F0()) {
        *(s16 *)(pvars + 0x34) = 1000;
        *(f32 *)(pvars + 0x30) = 1000.0f;
        ratio = 1000.0f / (f32)*(s16 *)(pvars + 0x32C);
    } else {
        ratio = func_L07_00334A98(save_data[0x83]);
        *(s16 *)(pvars + 0x34) = (f32)*(s16 *)(pvars + 0x32C) * ratio;
        *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
    }
    hit_points = ratio * (f32)*(s16 *)(pvars + 0x32E);
    if (hit_points > 65535.0f) hit_points = 65535.0f;
    *(s16 *)(moby + 0xB6) = hit_points;
    tint = (u8)(((f32)D_001426E0[0x83] / func_L01_004DFE88(D_001426E0[0xD7])) * 0.125f);
    {
    s32 one = 1;
    pvars[0x327] = 0;
    pvars[0x321] = 0;
    *(s16 *)(pvars + 0x328) = 0;
    pvars[0x324] = one;
    *(f32 *)(pvars + 0x310) = (f32)*(s16 *)(pvars + 0x34);
    pvars[0x44] = tint;
    pvars[0x45] = tint;
    pvars[0x46] = tint;
    func_L07_00334800(moby);
    }
    func_L07_003B64D0(moby, 2);
}
/* localdecomp:end func_L07_003B6320 */
