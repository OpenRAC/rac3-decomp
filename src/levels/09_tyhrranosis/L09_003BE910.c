#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 func_0038CB00(void *);

/* localdecomp:start func_L09_003BE910 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern s32 func_0038CB00(void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_003CCC20(u8 *, f32 *, f32 *, f32, u8);
typedef struct {
    u8 pad[0xD0];
    f32 v[4];
} S_003BE910;
extern S_003BE910 D_1A4BE0;

/* When the cooldown has expired, fires a bolt from one of the weapon's barrels, or both spread
   25 degrees apart, towards the aim point or along the barrel, pitched towards the hero. */
void func_L09_003BE910(u8 *boss, s32 both_barrels, f32 *aim_point) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = D_L09_001E009C + (*(s32 *)(pvars + 0xCD0) << 8);
    f32 muzzle[4];
    f32 barrel_tip[4];
    f32 direction[4];
    f32 yaw;
    s32 i;
    s32 full_push;
    if (func_0038CB00(pvars + 0xD36) == 0)
        return;
    i = 0;
    full_push = aim_point != 0;
    for (; i < (both_barrels ? 2 : 1); i++) {
        func_003C2F58(weapon, i == 0 ? 9 : 0xD, muzzle);
        func_003C2F58(weapon, i == 0 ? 0xA : 0xE, barrel_tip);
        if (aim_point == 0) {
            if (both_barrels != 0) {
                yaw = func_0038DAB8(func_0038D160(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]),
                                    i == 0 ? -0.43633232f : 0.43633232f);
            } else {
                yaw = func_0038D160(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]);
            }
        } else {
            yaw = func_0038D160(aim_point[0] - muzzle[0], aim_point[1] - muzzle[1]);
        }
        func_00382760(direction, 1.2f, yaw,
                      func_0038D160(func_0038CF38(barrel_tip, D_1A4BE0.v), D_1A4BE0.v[2] - barrel_tip[2]));
        if (*(s16 *)(pvars + 0xD5A) == -1)
            *(s16 *)(pvars + 0xD5A) = func_003A52A0(0, 4, weapon);
        func_L01_003CCC20(boss, barrel_tip, direction, pvars[0x46], full_push);
    }
    *(s16 *)(pvars + 0xD36) = 2;
}
/* localdecomp:end func_L09_003BE910 */

/* localdecomp:start func_L09_003BEB30 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 D_L09_001E2B80[];
__asm__(".extern D_L09_001E2B80, 16");
extern void func_L09_003BC450(u8 *, s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);

/* Starts a move towards the hero: plans the route, sets random reroute and attack timers and, if
   no moby holds the camera focus, gives it to the boss. Always returns 1. */
s32 func_L09_003BEB30(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 a4) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = D_L09_001E009C + (*(s32 *)(pvars + 0xCD0) << 8);
    u8 *camera;
    pvars[0xD42] &= ~1;
    func_L09_003BC450(boss, path_ids, path_count, links, 0);
    *(s16 *)(pvars + 0xD38) = (f32)func_00382498(5, 10) * 50.0f;
    *(s16 *)(pvars + 0xD30) = (f32)func_00382498(15, 25) * 50.0f;
    *(s16 *)(pvars + 0xD34) = 0;
    pvars[0xD40] = 0;
    camera = D_L09_001E2B80;
    if (*(u8 **)(camera + 0x144) == weapon)
        *(u8 **)(camera + 0x144) = 0;
    if (*(u8 **)(camera + 0x144) == 0) {
        *(u8 **)(camera + 0x144) = boss;
        *(s32 *)(camera + 0x148) = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BEB30 */

/* localdecomp:start func_L09_003BEC20 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 D_L09_001E2B80[];
__asm__(".extern D_L09_001E2B80, 16");
extern void func_L09_003BC450(u8 *, s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);

/* Starts a move with the given route mode, marks the boss as retreating, sets random timers and,
   if no moby holds the camera focus, gives it to the weapon. Always returns 1. */
s32 func_L09_003BEC20(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = D_L09_001E009C + (*(s32 *)(pvars + 0xCD0) << 8);
    u8 *camera;
    pvars[0xD42] &= ~1;
    func_L09_003BC450(boss, path_ids, path_count, links, mode);
    *(s16 *)(pvars + 0xD38) = (f32)func_00382498(5, 10) * 50.0f;
    *(s16 *)(pvars + 0xD30) = (f32)func_00382498(15, 25) * 50.0f;
    *(s16 *)(pvars + 0xD34) = 0;
    pvars[0xD40] = 1;
    camera = D_L09_001E2B80;
    if (*(u8 **)(camera + 0x144) == boss)
        *(u8 **)(camera + 0x144) = 0;
    if (*(u8 **)(camera + 0x144) == 0) {
        *(u8 **)(camera + 0x144) = weapon;
        *(s32 *)(camera + 0x148) = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BEC20 */

/* localdecomp:start func_L09_003BED10 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 D_L09_001E2B80[];
__asm__(".extern D_L09_001E2B80, 16");
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);

/* Ends state 11: moves on to the next fight stage (sub-state plus one) with state 1. Returns 1
   if the boss was in state 11, else 0. */
s32 func_L09_003BED10(u8 *boss) {
    u8 *pvars;
    u8 *camera;
    u8 *weapon;
    s32 weapon_index;
    if (boss[0x20] != 11)
        return 0;
    pvars = *(u8 **)(boss + 0x68);
    weapon_index = *(s32 *)(pvars + 0xCD0);
    camera = D_L09_001E2B80;
    weapon = D_L09_001E009C + (weapon_index << 8);
    pvars[0xD40] = 0;
    if (*(u8 **)(camera + 0x144) == weapon)
        *(u8 **)(camera + 0x144) = 0;
    if (*(u8 **)(camera + 0x144) == 0) {
        *(u8 **)(camera + 0x144) = boss;
        *(s32 *)(camera + 0x148) = 0;
    }
    func_L01_004450F0(boss, 1, boss[0x95] + 1);
    func_L01_00445188(boss, 0);
    return 1;
}
/* localdecomp:end func_L09_003BED10 */

/* localdecomp:start func_L09_003BEDA8 */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);
extern s32 func_0038CB00(void *);
extern void func_L09_003BC790(u8 *, s32, s32, s32, s32);
extern void func_L09_003BD560(u8 *, s32, s32, s32, s32);
extern void func_L09_003BD8A8(u8 *, s32, s32, s32);

/* Runs one frame of a chase: starts an attack when one is requested, replans when the time limit
   (in units of 50 ticks, -1 for none) or reroute timer runs out, follows the next leg on
   arrival, and otherwise watches for the hero nearby. Returns 1. */
s32 func_L09_003BEDA8(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 time_limit) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    if (pvars[0xD42] & 1) {
        pvars[0xD42] &= ~1;
        func_L01_004450F0(boss, 0xC, -1);
        func_L01_00445188(boss, 1);
    } else if (time_limit != -1 && (*(s16 *)(pvars + 0xD34))++ >= (s32)((f32)time_limit * 50.0f)) {
        func_L09_003BC790(boss, path_ids, path_count, links, 0);
        func_L01_004450F0(boss, 0xF, -1);
        func_L01_00445188(boss, 1);
    } else if (func_0038CB00(pvars + 0xD38) != 0) {
        func_L09_003BC790(boss, path_ids, path_count, links, 0);
    } else if (pvars[0xD42] & 2) {
        func_L09_003BD560(boss, path_ids, path_count, links, 0);
    } else {
        func_L09_003BD8A8(boss, path_ids, path_count, links);
    }
    return 1;
}
/* localdecomp:end func_L09_003BEDA8 */

/* localdecomp:start func_L09_003BEF00 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003BD680.c */
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF38(void *, void *);

extern u8 D_001A4C60[];

/* Runs one frame of the retreat along the route away from the hero. Returns 1 when the boss is
   ready to attack: the hero is more than 25 units away or 500 ticks have passed. A pending flag
   sends it to state 0xD instead. */
s32 func_L09_003BEF00(u8 *boss, s32 path_ids, s32 path_count, s32 links) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    s16 *ticks = (s16 *)(pvars + 0xD34);

    if (*(unsigned long *)(pvars + 0xD40) & 0x50000) {
        pvars[0xD42] &= 0xFE;
        func_L01_004450F0(boss, 0xD, -1);
        func_L01_00445188(boss, 1);
        return 0;
    }
    if (func_0038CB00(pvars + 0xD38)) {
        func_L09_003BC790(boss, path_ids, path_count, links, 1);
        return 0;
    }
    if (func_0038CF38(boss + 0x10, D_001A4C60) > 25.0f) {
        *ticks = 0;
        return 1;
    }
    if ((*ticks)++ >= 500) {
        *ticks = 0;
        return 1;
    }
    if (pvars[0xD42] & 2) {
        func_L09_003BD560(boss, path_ids, path_count, links, 1);
    }
    return 0;
}
/* localdecomp:end func_L09_003BEF00 */

/* localdecomp:start func_L09_003BF038 */
extern s32 func_L09_003BEDA8(u8 *, s32, s32, s32, s32);
extern void func_L09_003BC790(u8 *, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);

/* Runs the movement states 0xE, 0xF and 0x15. Returns 1 if the current state was handled. */
s32 func_L09_003BF038(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 time_limit) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    if (boss[0x20] == 0xE) {
        func_L09_003BEDA8(boss, path_ids, path_count, links, time_limit);
        return 1;
    } else if (boss[0x20] == 0xF) {
        func_L09_003BEDA8(boss, path_ids, path_count, links, -1);
        return 1;
    } else if (boss[0x20] == 0x15) {
        if (pvars[0xD42] & 2) {
            func_L09_003BC790(boss, path_ids, path_count, links, 0);
            *(s16 *)(pvars + 0xD34) = 0;
            func_L01_004450F0(boss, 0xE, -1);
            func_L01_00445188(boss, 1);
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L09_003BF038 */

/* localdecomp:start func_L09_003BF0E0 */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);
extern s32 func_L09_003BEF00(u8 *, s32, s32, s32);
extern void func_L09_003BD560(u8 *, s32, s32, s32, s32);
extern s32 func_00382468(s32);
extern void func_003A4F28(s32);
extern f32 func_0038CF38(void *, void *);
extern u8 D_1A4C60[];

/* Runs the attack cycle: in state 0x10 retreats and then picks one of the attack choices at
   random; in state 10 ends the attack after its repeat count or when a new attack is requested.
   Returns 1 if it handled the frame. */
s32 func_L09_003BF0E0(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 *attack_phases, s32 *attack_repeats, s32 attack_choices) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    s32 repeats;
    if (boss[0x20] == 0x10) {
        if (boss[0xBC] == 1) {
            if (func_L09_003BEF00(boss, path_ids, path_count, links) != 0) {
                *(s16 *)(pvars + 0xD58) = func_00382468(attack_choices);
                func_L01_004450F0(boss, 10, -1);
                ((void (*)(u8 *, s32))func_L01_00445188)(boss, attack_phases[*(s16 *)(pvars + 0xD58)]);
            }
            return 1;
        } else if (boss[0xBC] == 2) {
            if (pvars[0xD42] & 2) {
                func_L09_003BD560(boss, path_ids, path_count, links, 1);
                return 1;
            }
        }
    }
    if (boss[0x20] == 10) {
        if (boss[0xBC] == 1) {
            func_L01_004450F0(boss, 0xD, -1);
            func_L01_00445188(boss, 1);
            return 1;
        }
        if (boss[0xBC] == attack_phases[*(s16 *)(pvars + 0xD58)]) {
            repeats = attack_repeats[*(s16 *)(pvars + 0xD58)];
            if (boss[0xBC] != 7 ? pvars[0xD2E] >= repeats : pvars[0xD2D] >= repeats) {
                if (*(s16 *)(pvars + 0xD5A) != -1) {
                    func_003A4F28(*(s16 *)(pvars + 0xD5A));
                    *(s16 *)(pvars + 0xD5A) = -1;
                }
                if (func_0038CF38(boss + 0x10, D_1A4C60) > 25.0f) {
                    func_L01_004450F0(boss, 10, -1);
                    func_L01_00445188(boss, 2);
                } else {
                    func_L01_004450F0(boss, 0x10, -1);
                    func_L01_00445188(boss, 2);
                }
            } else if (pvars[0xD42] & 1) {
                if (*(s16 *)(pvars + 0xD5A) != -1) {
                    func_003A4F28(*(s16 *)(pvars + 0xD5A));
                    *(s16 *)(pvars + 0xD5A) = -1;
                }
                func_L01_004450F0(boss, 0x10, -1);
                func_L01_00445188(boss, 2);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_003BF0E0 */
