#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x43 - 0x21]; u8 anim; u8 pad44[0x68 - 0x44]; void *pvars; } Obj_0034BC90;
typedef struct { u8 pad0[0x50]; f32 health; s16 max_health; u8 pad56[0x210 - 0x56]; f32 aim_angle; s32 state; s32 period; u8 pad21c[0x220 - 0x21c]; f32 start_angle; } P_0034BC90;

/* localdecomp:start func_L30_00349390 */
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
__asm__(".extern D_L30_001DD2F8, 4");
extern s32 D_L30_001DD2F8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2D8, 4");
extern f32 D_L30_001DD2D8[] __attribute__((section(".sdata")));

typedef struct { u8 pad0[0x9C]; s32 attacks[8]; s32 watched_attack; } S_00349390;

/* In phases 3 to 5, chooses what the boss's head does between attacks and for how long: a
   weighted random pick of the kind, and for kind 2 one of the running attack slots. */
void func_L30_00349390(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 kind = 0;
    f32 roll;

    if (moby[0x20] >= 3 && moby[0x20] < 6) {
        *(s32 *)(pvars + 0xD0) = D_L30_001DD2F8[moby[0x20] - 3];
        roll = func_003824E0(0.0f, 1.0f);
        while (D_L30_001DD2D8[kind] < roll) {
            roll -= D_L30_001DD2D8[kind];
            kind++;
        }
        kind++;
        *(s32 *)(pvars + 0xCC) = kind;
        if (kind == 2) {
            ((S_00349390 *)pvars)->watched_attack = ((S_00349390 *)pvars)->attacks[func_00382498(0, moby[0x20] - 3)];
        }
    }
}
/* localdecomp:end func_L30_00349390 */

/* localdecomp:start func_L30_00349470 */
extern void func_L30_00349630(void *, void *, float *);
extern void func_0038CF68(void *, void *, f32);
extern f32 D_L30_001DD2F0;
__asm__(".extern D_L30_001DD2F0, 4");

/* Sets the head joint's target angles so that the head points at target. */
void func_L30_00349470(u8 *moby, void *target) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 origin[4];
    f32 direction[4];
    f32 scale;

    func_L30_00349630(moby, 0, origin);
    vec_sub_ab(direction, target, origin);
    func_0038CF68(direction, direction, 1.0f);
    scale = D_L30_001DD2F0;
    *(f32 *)(pvars + 0x68) = direction[0] * scale;
    *(f32 *)(pvars + 0x64) = direction[2] * (-scale);
}
/* localdecomp:end func_L30_00349470 */

/* localdecomp:start func_L30_003494F0 */
extern void func_0038CF68(void *, void *, f32);
extern f32 D_L30_001DD2F0;
__asm__(".extern D_L30_001DD2F0, 4");

/* Writes the unit direction the head currently points in, in the x-z plane, to out. */
void func_L30_003494F0(u8 *moby, f32 *out) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 scale;

    qzero(out);
    scale = D_L30_001DD2F0;
    out[0] = *(f32 *)(pvars + 0x48) / scale;
    out[2] = *(f32 *)(pvars + 0x44) / -scale;
    func_0038CF68(out, out, 1.0f);
}
/* localdecomp:end func_L30_003494F0 */

/* localdecomp:start func_L30_00349550 */
__asm__(".extern D_L30_001DD1F0_00349550, 4");
extern s32 D_L30_001DD1F0_00349550[] __attribute__((section(".sdata")));

/* Returns how far the attack in slot has got, from 0 to 1, or 0 outside phases 3 to 5. Slot 0 is
   the head, 1 and 2 the turret pairs, 3 and 4 the bomber droppers. */
f32 func_L30_00349550(u8 *moby, u32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 duration;

    if (slot >= 5) {
        return 0.0f;
    }
    if (moby[0x20] < 3) {
        return 0.0f;
    }
    if (moby[0x20] >= 6) {
        return 0.0f;
    }
    duration = D_L30_001DD1F0_00349550[moby[0x20] - 3];
    if (slot == 0) {
        return 1.0f - *(s32 *)(pvars + 0xD0) / duration;
    }
    if (slot == 1) {
        return 1.0f - *(s32 *)(pvars + 0x110) / duration;
    }
    if (slot == 2) {
        return 1.0f - *(s32 *)(pvars + 0x120) / duration;
    }
    if (slot == 3) {
        return 1.0f - *(s32 *)(pvars + 0xF0) / duration;
    }
    if (slot == 4) {
        return 1.0f - *(s32 *)(pvars + 0x100) / duration;
    }
    return 0.0f;
}
/* localdecomp:end func_L30_00349550 */

/* localdecomp:start func_L30_00349630 */
typedef int Q_00349630 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; Q_00349630 q; u8 p20[0xE0]; } E_00349630;
__asm__(".extern D_L30_001DF71C, 16");
extern u8 *D_L30_001DF71C;
extern void func_003C2EC0(void *, s32, void *);

/* Writes the position of one of the boss's parts to out: joint 3 for part 0, else the moby of
   one of its turrets or bomber droppers (parts 1 to 4). Writes zero for other values. */
void func_L30_00349630(void *moby, void *part, float *out) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    Q_00349630 joint_matrix[4];

    if ((u32)part >= 5) {
        qzero(out);
        return;
    }
    switch ((u32)part) {
    case 0:
        func_003C2EC0(moby, 3, joint_matrix);
        *(Q_00349630 *)out = joint_matrix[3];
        return;
    case 1:
        *(Q_00349630 *)out = ((E_00349630 *)D_L30_001DF71C)[*(s32 *)(pvars + 0x104)].q;
        break;
    case 2:
        *(Q_00349630 *)out = ((E_00349630 *)D_L30_001DF71C)[*(s32 *)(pvars + 0x114)].q;
        break;
    case 3:
        *(Q_00349630 *)out = ((E_00349630 *)D_L30_001DF71C)[*(s32 *)(pvars + 0xE4)].q;
        break;
    case 4:
        *(Q_00349630 *)out = ((E_00349630 *)D_L30_001DF71C)[*(s32 *)(pvars + 0xF4)].q;
        break;
    }
}
/* localdecomp:end func_L30_00349630 */

/* localdecomp:start func_L30_003496D8 */
__asm__(".extern D_001DF71C_sda, 4");
__asm__(".extern D_001DD370_sda, 4");
extern u8 *D_001DF71C_sda;
extern s32 D_001DD370_sda;
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C4A40(void *, void *);

/* Handles hits on the boss. It ignores them while shielded, briefly after the last hit, and when
   they come from a moby of its turrets' class; otherwise it takes off health (pvars +0xB0) and
   flashes. */
void func_L30_003496D8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;

    func_L01_0044ABD0(moby, pvars + 0x80);
    hit = func_L01_00447490(moby, 0x10000, 0);
    *(u8 *)(moby + 0xA8) = 0xFF;
    if (*(s32 *)(pvars + 0xA8) != 0 || func_0038CAD0(pvars + 0xAC) == 0) {
        hit = 0;
    }
    if (hit == 0) {
        return;
    }
    attacker = *(u8 **)(hit + 0x20);
    if (attacker != 0 && *(s16 *)(attacker + 0xAA) ==
                       *(s16 *)((*(s32 *)(pvars + 0x104) << 8) + (s32)D_001DF71C_sda + 0xAA)) {
        return;
    }
    {
        f32 damage = *(f32 *)(hit + 0x2C);
        *(u8 *)(pvars + 0x87) = 0xFF;
        *(s32 *)(pvars + 0xB0) -= (s32)damage;
    }
    func_003C4A40(moby, pvars + 0x80);
    *(s32 *)(pvars + 0xAC) = D_001DD370_sda;
}
/* localdecomp:end func_L30_003496D8 */

/* localdecomp:start func_L30_003497B0 */
typedef struct { u8 pad0[0x34]; u16 mode_flags; u8 pad36[0x98 - 0x36]; s32 collision; u8 pad9C[0x100 - 0x9C]; } E_003497B0;
__asm__(".extern D_L30_001DF71C, 16");
extern u8 *D_L30_001DF71C;
__asm__(".extern D_L30_001DD36C, 4");
extern f32 D_L30_001DD36C;
extern void func_L30_00321070(void *, f32);
extern void func_L30_0034BC90(void *, f32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Initializes the boss: clears its attack slots and timers, resets the droppers, puts the four
   turrets into state 4 and hides the moby named by pvars +0x90 (probably an arena barrier). */
void func_L30_003497B0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *part;
    f32 dropper_value;
    s32 i;

    for (i = 2; i >= 0; i--) {
        ((s32 *)(pvars + 0x9C))[i] = -1;
    }
    part = D_L30_001DF71C + (*(s32 *)(pvars + 0xE4) << 8);
    dropper_value = D_L30_001DD36C;
    *(s32 *)(pvars + 0xA8) = 0;
    *(s32 *)(pvars + 0xAC) = 0;
    *(s32 *)(pvars + 0xCC) = 0;
    *(s32 *)(pvars + 0xD0) = 0;
    *(s32 *)(pvars + 0xC4) = 0;
    *(s32 *)(pvars + 0xC8) = 0;
    *(s32 *)(pvars + 0xEC) = 0;
    *(s32 *)(pvars + 0xF0) = 0;
    *(s32 *)(pvars + 0xFC) = 0;
    *(s32 *)(pvars + 0x100) = 0;
    func_L30_00321070(part, dropper_value);
    func_L30_00321070(D_L30_001DF71C + (*(s32 *)(pvars + 0xF4) << 8), D_L30_001DD36C);
    part = D_L30_001DF71C + (*(s32 *)(pvars + 0x104) << 8);
    *(s32 *)(pvars + 0x10C) = 0;
    *(s32 *)(pvars + 0x110) = 0;
    func_L30_0034BC90(part, -0.77f, 4, 0x3C);
    func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x108) << 8), -0.77f, 4, 0x3C);
    part = D_L30_001DF71C + (*(s32 *)(pvars + 0x114) << 8);
    *(s32 *)(pvars + 0x11C) = 0;
    *(s32 *)(pvars + 0x120) = 0;
    func_L30_0034BC90(part, -0.77f, 4, 0x3C);
    func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x118) << 8), -0.77f, 4, 0x3C);
    ((E_003497B0 *)D_L30_001DF71C)[*(s32 *)(pvars + 0x90)].mode_flags |= 0x41;
    ((E_003497B0 *)D_L30_001DF71C)[*(s32 *)(pvars + 0x90)].mode_flags &= 0xEFFF;
    ((E_003497B0 *)D_L30_001DF71C)[*(s32 *)(pvars + 0x90)].collision = 0;
    func_L01_004AA7E8(&((E_003497B0 *)D_L30_001DF71C)[*(s32 *)(pvars + 0x90)], 1);
}
/* localdecomp:end func_L30_003497B0 */

/* localdecomp:start func_L30_00349968 */
/* Returns 1 while the attack in slot is running. With attacks_only non-zero, slot 0 counts only
   for head attack kinds 4 to 6, not the idle aiming. */
s32 func_L30_00349968(u8 *moby, u32 slot, s32 attacks_only) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (slot >= 5) {
        return 0;
    }
    if (slot == 0 && *(s32 *)(pvars + 0xD0) > 0) {
        if (attacks_only != 0 && *(s32 *)(pvars + 0xCC) != 4 && *(s32 *)(pvars + 0xCC) != 5 && *(s32 *)(pvars + 0xCC) != 6) {
            return 0;
        }
        return 1;
    }
    if (slot == 1 && *(s32 *)(pvars + 0x110) > 0) {
        return 1;
    }
    if (slot == 2 && *(s32 *)(pvars + 0x120) > 0) {
        return 1;
    }
    if (slot == 3 && *(s32 *)(pvars + 0xF0) > 0) {
        return 1;
    }
    if (slot == 4 && *(s32 *)(pvars + 0x100) > 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L30_00349968 */

/* localdecomp:start func_L30_00349A20 */
extern f32 D_L30_001DD278[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD278, 8");
extern f32 D_L30_001DD288[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD288, 8");
extern f32 D_L30_001DD298[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD298, 8");
extern s32 D_L30_001DD1F0_00349A20[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD1F0_00349A20, 8");
extern f32 func_003824E0(f32, f32);

/* Starts a bomber dropper attack (slot 3 or 4): picks its kind from the phase's weight table and
   restarts that dropper's timer and drop count. */
void func_L30_00349A20(u8 *moby, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *weights;
    s32 duration;
    s32 kind;
    f32 roll;

    kind = 0;
    if (moby[0x20] == 3) {
        weights = D_L30_001DD278;
    } else if (moby[0x20] == 4) {
        weights = D_L30_001DD288;
    } else if (moby[0x20] == 5) {
        weights = D_L30_001DD298;
    } else {
        return;
    }
    duration = D_L30_001DD1F0_00349A20[moby[0x20] - 3];
    roll = func_003824E0(0.0f, 1.0f);
    while (weights[kind] < roll) {
        roll -= weights[kind];
        kind++;
    }
    kind++;
    if (slot == 3) {
        *(s32 *)(pvars + 0xEC) = kind;
        *(s32 *)(pvars + 0xF0) = duration;
        *(s32 *)(pvars + 0xE8) = 0;
    } else {
        *(s32 *)(pvars + 0xFC) = kind;
        *(s32 *)(pvars + 0x100) = duration;
        *(s32 *)(pvars + 0xF8) = 0;
    }
}
/* localdecomp:end func_L30_00349A20 */

/* localdecomp:start func_L30_00349B28 */
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
__asm__(".extern D_L30_001DD1F0, 4");
extern s32 D_L30_001DD1F0[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2A8, 4");
extern f32 D_L30_001DD2A8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2B8, 4");
extern f32 D_L30_001DD2B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2C8, 4");
extern f32 D_L30_001DD2C8[] __attribute__((section(".sdata")));
extern s32 D_L30_001DD2F4;

/* Starts a head attack: picks kind 4 (sweep, in a random direction), 5 or 6 from the phase's
   weight table and restarts the head's timer. Kind 6 also shields the boss. */
void func_L30_00349B28(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *weights;
    f32 roll;
    s32 kind = 0;

    if (moby[0x20] == 3) {
        weights = D_L30_001DD2A8;
    } else if (moby[0x20] == 4) {
        weights = D_L30_001DD2B8;
    } else if (moby[0x20] == 5) {
        weights = D_L30_001DD2C8;
    } else {
        return;
    }
    *(s32 *)(pvars + 0xD0) = D_L30_001DD1F0[moby[0x20] - 3];
    roll = func_003824E0(0.0f, 1.0f);
    while (weights[kind] < roll) {
        roll -= weights[kind];
        kind++;
    }
    kind += 4;
    *(s32 *)(pvars + 0xCC) = kind;
    if (kind == 4) {
        *(s32 *)(pvars + 0xC0) = func_00382498(0, 1);
    }
    if (*(s32 *)(pvars + 0xCC) == 6) {
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, (D_L30_001DD2F4 * 5 + 2) / 6);
        }
        *(s32 *)(pvars + 0xA8) = 1;
    } else {
        if (moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, (D_L30_001DD2F4 * 5 + 2) / 6);
        }
        *(s32 *)(pvars + 0xA8) = 0;
    }
}
/* localdecomp:end func_L30_00349B28 */

/* localdecomp:start func_L30_00349CA8 */
extern f32 func_003824E0(f32, f32);
extern void func_L30_0034BC90(void *, f32, s32, s32);
__asm__(".extern D_L30_001DF71C, 16");
extern u8 *D_L30_001DF71C;
__asm__(".extern D_L30_001DD1F0_00349CA8, 4");
extern s32 D_L30_001DD1F0_00349CA8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD248, 4");
extern f32 D_L30_001DD248[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD258, 4");
extern f32 D_L30_001DD258[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD268, 4");
extern f32 D_L30_001DD268[] __attribute__((section(".sdata")));

/* Starts an attack of a turret pair (slot 1 or 2): picks a kind from the phase's weight table;
   kinds 1 and 2 put both turrets into that turret state with their start angles and start the
   slot's timer. */
void func_L30_00349CA8(u8 *moby, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *weights;
    f32 roll;
    s32 duration;
    s32 kind = 0;

    if (moby[0x20] == 3) {
        weights = D_L30_001DD248;
    } else if (moby[0x20] == 4) {
        weights = D_L30_001DD258;
    } else if (moby[0x20] == 5) {
        weights = D_L30_001DD268;
    } else {
        return;
    }
    duration = D_L30_001DD1F0_00349CA8[moby[0x20] - 3];
    roll = func_003824E0(0.0f, 1.0f);
    while (weights[kind] < roll) {
        roll -= weights[kind];
        kind++;
    }
    kind++;
    switch (kind) {
    case 1:
        if (slot == 1) {
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x104) << 8), -0.77f, 1, 0x3C);
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x108) << 8), -1.54f, 1, 0x3C);
            *(s32 *)(pvars + 0x10C) = kind;
            *(s32 *)(pvars + 0x110) = duration;
        } else {
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x114) << 8), -2.31f, 1, 0x3C);
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x118) << 8), -1.54f, 1, 0x3C);
            *(s32 *)(pvars + 0x11C) = kind;
            *(s32 *)(pvars + 0x120) = duration;
        }
        break;
    case 3:
    case 4:
        break;
    case 2:
        if (slot == 1) {
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x104) << 8), -0.77f, 2, 0x3C);
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x108) << 8), -1.54f, 2, 0x3C);
            *(s32 *)(pvars + 0x10C) = kind;
            *(s32 *)(pvars + 0x110) = duration;
        } else {
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x114) << 8), -2.31f, 2, 0x3C);
            func_L30_0034BC90(D_L30_001DF71C + (*(s32 *)(pvars + 0x118) << 8), -1.54f, 2, 0x3C);
            *(s32 *)(pvars + 0x11C) = kind;
            *(s32 *)(pvars + 0x120) = duration;
        }
        break;
    }
}
/* localdecomp:end func_L30_00349CA8 */

/* localdecomp:start func_L30_00349EE8 */
extern s32 func_L30_00349968(u8 *, u32, s32);
extern void func_L30_00349B28(u8 *);
extern void func_L30_00349CA8(u8 *, s32);
extern void func_L30_00349A20(u8 *, s32);
extern f32 func_003824E0(f32, f32);
__asm__(".extern D_L30_001DD200_00349EE8, 4");
extern f32 D_L30_001DD200_00349EE8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD218, 4");
extern f32 D_L30_001DD218[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD230, 4");
extern f32 D_L30_001DD230[] __attribute__((section(".sdata")));

/* Picks one of the five attack slots that is not busy, weighted by the phase's table, starts its
   attack and returns the slot, or -1 if none can be picked. */
s32 func_L30_00349EE8(u8 *moby) {
    f32 *weights;
    f32 total_weight = 0.0f;
    f32 roll;
    s32 slot;
    s32 found;

    if (moby[0x20] == 3) {
        weights = D_L30_001DD200_00349EE8;
    } else if (moby[0x20] == 4) {
        weights = D_L30_001DD218;
    } else if (moby[0x20] == 5) {
        weights = D_L30_001DD230;
    } else {
        return -1;
    }
    for (slot = 0; slot < 5; slot++) {
        if (func_L30_00349968(moby, slot, 1) == 0) {
            total_weight += weights[slot];
        }
    }
    roll = func_003824E0(0.0f, total_weight);
    found = 0;
    for (slot = 0; !found && slot < 5; slot++) {
        if (func_L30_00349968(moby, slot, 1) == 0) {
            if (roll < weights[slot]) {
                found = 1;
            } else {
                roll -= weights[slot];
            }
        }
    }
    if (!found) {
        return -1;
    }
    slot--;
    if (slot == 0) {
        func_L30_00349B28(moby);
    }
    if ((u32)(slot - 1) < 2) {
        func_L30_00349CA8(moby, slot);
    }
    if ((u32)(slot - 3) < 2) {
        func_L30_00349A20(moby, slot);
    }
    return slot;
}
/* localdecomp:end func_L30_00349EE8 */

/* localdecomp:start func_L30_0034A058 */
extern u8 D_L30_001D66B0;
extern void func_L30_00349630(void *, void *, float *);
extern void func_L30_00342C80(float *, u8 *, float, float);
/* Drops a bomber with zero velocity from just above the given boss part. */
void func_L30_0034A058(void *moby, s32 unused, void *part) {
    float position[4];
    func_L30_00349630(moby, part, position);
    position[2] += 0.5f;
    func_L30_00342C80(position, &D_L30_001D66B0, 0.5f, 1.0f);
}
/* localdecomp:end func_L30_0034A058 */

/* localdecomp:start func_L30_0034A0A8 */
__asm__(".extern D_L30_001DF728, 16");
extern u8 *D_L30_001DF728;
__asm__(".extern D_L30_001DEAB0, 4");
extern s32 D_L30_001DEAB0;

/* Sets the value at +0x10C of the camera controller (class 0x1B55) to 1 or 0, probably a camera
   zone's weight, and turns the clamp that keeps the hero in view off when flag is set, on
   otherwise. */
void func_L30_0034A0A8(s32 unused, s32 flag) {
    u8 *other = D_L30_001DF728;
    u8 *camera_pvars = 0;

    if (other != 0) {
        do {
            if (*(s16 *)(other + 0xAA) == 0x1B55) {
                camera_pvars = *(u8 **)(other + 0x68);
            }
            other = *(u8 **)(other + 0x28);
        } while (other != 0);
    }
    if (camera_pvars != 0) {
        if (flag != 0) {
            *(f32 *)(camera_pvars + 0x10C) = 1.0f;
        } else {
            *(s32 *)(camera_pvars + 0x10C) = 0;
        }
    }
    D_L30_001DEAB0 = flag ^ 1;
}
/* localdecomp:end func_L30_0034A0A8 */

LINKER_REMNANT("asm/levels", func_L30_0034A100);

/* localdecomp:start func_L30_0034A108 */
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[0x34 - 0x28]; u16 h34; u8 pad36[0x98 - 0x36]; s32 w98; u8 pad9C[0x100 - 0x9C]; } E_0034A108;
typedef struct {
    s32 barrier_a;
    s32 barrier_b;
    u8 pad8[0x10 - 0x8];
    s32 arena_cuboid;
    f32 near_x;
    f32 far_x;
    s32 side;
    u8 pad20[0x24 - 0x20];
    s32 invulnerable;
    s32 shot_frames;
    f32 ground_z;
    s32 turning;
    s32 timer;
} S_0034A108;

__asm__(".extern D_L30_001DF71C, 16");
extern u8 *D_L30_001DF71C;
extern u8 D_001A4C60[];
__asm__(".extern D_L30_001DD3C0, 4");
extern f32 D_L30_001DD3C0 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3C4, 4");
extern f32 D_L30_001DD3C4 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3C8, 4");
extern f32 D_L30_001DD3C8 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3CC, 4");
extern f32 D_L30_001DD3CC __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3D0, 4");
extern f32 D_L30_001DD3D0 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3D4, 4");
extern f32 D_L30_001DD3D4 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3D8, 4");
extern s32 D_L30_001DD3D8 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3E4, 4");
extern f32 D_L30_001DD3E4 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3E8, 4");
extern f32 D_L30_001DD3E8 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3EC, 4");
extern f32 D_L30_001DD3EC __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD400, 4");
extern s32 D_L30_001DD400 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD404, 4");
extern s32 D_L30_001DD404 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD408, 4");
extern s32 D_L30_001DD408 __attribute__((section(".sdata")));
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_0038CAD0(void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003C2880(void *);
extern void func_L30_0034ACC8(s32, s32);
extern void func_L30_0034AA20(void *);
extern void func_L30_0034A968(void *);
extern void func_L30_0034ABF8(u8 *);

/* Update of a vid-comic boss that fights from two sides of an arena: it waits for the hero to
   enter, shoots, leaps across to the other side and turns round, reacts to hits and is removed
   after its death animation. */
void func_L30_0034A108(u8 *moby) {
    S_0034A108 *pvars = *(S_0034A108 **)(moby + 0x68);
    s32 anim_base;
    f32 frame;
    f32 progress;

    switch (moby[0x20]) {
    case 0:
        pvars->side = 0;
        pvars->shot_frames = 0;
        pvars->timer = 0;
        pvars->invulnerable = 1;
        ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].h34 |= 0x41;
        ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].h34 &= 0xEFFF;
        ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].w98 = 0;
        func_L01_004AA7E8(&((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a], 1);
        ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].h34 |= 0x41;
        ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].h34 &= 0xEFFF;
        ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].w98 = 0;
        func_L01_004AA7E8(&((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b], 1);
        pvars->ground_z = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 0);
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_00382380(D_001A4C60, pvars->arena_cuboid, 0) != 0) {
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].h34 &= 0xFFBE;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].h34 |= *(u16 *)(((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].p24 + 0x44) & 0x1000;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].w98 = *(s32 *)(((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].p24 + 0x10);
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].h34 &= 0xFFBE;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].h34 |= *(u16 *)(((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].p24 + 0x44) & 0x1000;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].w98 = *(s32 *)(((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].p24 + 0x10);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            pvars->timer = D_L30_001DD400;
        }
        func_L30_0034ACC8((s32)moby, 0);
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            pvars->turning = 0;
            pvars->timer = D_L30_001DD408;
            pvars->invulnerable = 0;
            *(f32 *)(moby + 0x48) = D_L30_001DD3D4;
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
        }
        if (pvars->turning != 0) {
            if (pvars->side == 1) {
                *(f32 *)(moby + 0xF8) = (1.0f - (f32)pvars->timer / (f32)D_L30_001DD404) * 3.1415927f;
            } else {
                *(f32 *)(moby + 0xF8) = (f32)pvars->timer / (f32)D_L30_001DD404 * 3.1415927f;
            }
        }
        if (func_0038CAD0(&pvars->timer)) {
            if (pvars->turning == 0) {
                pvars->invulnerable = 1;
                pvars->timer = D_L30_001DD404;
                pvars->turning = 1;
                if (moby[0x43] != 6) {
                    func_003C3A10(moby, 6, 0, 8);
                }
            } else {
                pvars->turning = 0;
                pvars->side = pvars->side == 0;
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            pvars->invulnerable = 1;
            *(f32 *)(moby + 0x48) = D_L30_001DD3D0;
            if (moby[0x43] != (pvars->side == 1 ? 3 : 2)) {
                func_003C3A10(moby, pvars->side == 1 ? 3 : 2, 0, 8);
            }
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        anim_base = pvars->side == 1 ? 4 : 0;
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != anim_base + 8) {
                func_003C3A10(moby, anim_base + 8, 0, 8);
            }
            moby[0xBC] = 0;
            *(f32 *)(moby + 0x48) = D_L30_001DD3C4;
            pvars->shot_frames = 0;
        }
        if (moby[0x60] & 2) {
            if (moby[0xBC] == 0) {
                if (moby[0x43] != anim_base + 10) {
                    func_003C3A10(moby, anim_base + 10, 0, 2);
                }
                moby[0xBC] = 1;
                *(f32 *)(moby + 0x48) = D_L30_001DD3C0;
                func_L30_0034AA20(moby);
            }
            if (moby[0xBC] == 1) {
                pvars->shot_frames++;
                func_L30_0034AA20(moby);
                if (pvars->shot_frames >= D_L30_001DD3D8) {
                    if (moby[0x43] != anim_base + 11) {
                        func_003C3A10(moby, anim_base + 11, 0, 2);
                    }
                    moby[0xBC] = 2;
                    *(f32 *)(moby + 0x48) = D_L30_001DD3C4;
                }
            }
            if (moby[0xBC] == 2) {
                func_L01_004450F0(moby, 6, -1);
            }
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 4);
            }
            *(f32 *)(moby + 0x48) = D_L30_001DD3C8;
        }
        frame = func_L01_004395E0(moby);
        if (D_L30_001DD3E4 <= frame && frame <= D_L30_001DD3E8) {
            progress = (frame - D_L30_001DD3E4) / (D_L30_001DD3E8 - D_L30_001DD3E4);
            if (pvars->side == 1) {
                *(f32 *)(moby + 0x10) = func_003C4088(pvars->near_x, pvars->far_x, progress);
            } else {
                *(f32 *)(moby + 0x10) = func_003C4088(pvars->far_x, pvars->near_x, progress);
            }
            /* Parabolic leap height. */
            *(f32 *)(moby + 0x18) = pvars->ground_z + D_L30_001DD3EC * 4.0f * progress * (1.0f - progress);
        }
        if (D_L30_001DD3E8 < frame) {
            pvars->invulnerable = 0;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(f32 *)(moby + 0x18) = pvars->ground_z;
            *(f32 *)(moby + 0x10) = pvars->side == 1 ? pvars->far_x : pvars->near_x;
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 0x10) {
                func_003C3A10(moby, 0x10, 0, 8);
            }
            *(f32 *)(moby + 0x48) = D_L30_001DD3CC;
            pvars->invulnerable = 1;
        }
        if (moby[0x60] & 2) {
            if (pvars->turning == 0) {
                pvars->timer = 0;
            }
            if (moby[0x43] != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            moby[0x20] = 3;
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 0x11) {
                func_003C3A10(moby, 0x11, 0, 8);
            }
        }
        func_L30_0034ACC8((s32)moby, 1);
        if (moby[0x60] & 2) {
            func_L30_0034ACC8((s32)moby, 1);
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].h34 |= 0x41;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].h34 &= 0xEFFF;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a].w98 = 0;
            func_L01_004AA7E8(&((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_a], 1);
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].h34 |= 0x41;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].h34 &= 0xEFFF;
            ((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b].w98 = 0;
            func_L01_004AA7E8(&((E_0034A108 *)D_L30_001DF71C)[pvars->barrier_b], 1);
            func_003C2880(moby);
            return;
        }
        break;
    }
    if (moby[0x20] != 6) {
        func_L30_0034A968(moby);
    }
    func_L30_0034ABF8(moby);
}
/* localdecomp:end func_L30_0034A108 */

/* localdecomp:start func_L30_0034A968 */
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern f32 D_L30_001DD3F0;
__asm__(".extern D_L30_001DD3F0, 4");
extern s32 D_L30_001DD3DC;
__asm__(".extern D_L30_001DD3DC, 4");

typedef struct {
    u8 pad0[0x20];
    s32 flags;
    u8 pad24[0xC];
} S_0034A968;

/* Queues contact damage around the boss, a little above its origin, pushing what it touches
   towards the middle of the arena. */
void func_L30_0034A968(void *moby_ptr) {
    u8 *moby;
    u8 *pvars;
    S_0034A968 damage;
    vu0_v4 push;
    vu0_v4 center;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    center = *(vu0_v4 *)(moby + 0x10);
    push = *(vu0_v4 *)(moby + 0x10);
    center.z += D_L30_001DD3F0;
    push.z = *(f32 *)(pvars + 0x2C);
    push.x = (*(f32 *)(pvars + 0x14) + *(f32 *)(pvars + 0x18)) * 0.5f;
    vec_sub_ba(&push, &push, moby + 0x10);
    func_L01_00446760(&damage, moby, 1, (f32)D_L30_001DD3DC, &push);
    damage.flags |= 1;
    func_003D4D00(&center, 0x10, moby, &damage, D_L30_001DD3F0);
}
/* localdecomp:end func_L30_0034A968 */

/* localdecomp:start func_L30_0034AA20 */
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C2EC0(void *, s32, void *);
extern char *func_L30_0034C300(char *object, char *a1, char *a2, s32 a3, s32 a4, float f12);
extern u8 D_001A4C60[];
__asm__(".extern D_L30_001DD3E0, 4");
extern s32 D_L30_001DD3E0;
__asm__(".extern D_L30_001DD3F4, 4");
extern f32 D_L30_001DD3F4;
__asm__(".extern D_L30_001DD3F8, 4");
extern f32 D_L30_001DD3F8;
__asm__(".extern D_L30_001DD3FC, 4");
extern f32 D_L30_001DD3FC;

/* Fires the boss's two shots from the joints of the side it faces. While its health is above
   D_L30_001DD3E0 they fly level across the arena with some random spread; below that they are
   aimed at the hero and use another color. */
void func_L30_0034AA20(void *moby_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 velocity[4] __attribute__((aligned(16)));
    f32 joint_matrix[16] __attribute__((aligned(16)));
    s32 color;

    qzero(velocity);
    if (D_L30_001DD3E0 < *(s32 *)(pvars + 0x20)) {
        velocity[0] = (*(s32 *)(pvars + 0x1C) == 1) ? 1.0f : -1.0f;
        color = 0xFF0000;
        velocity[2] = func_003824E0(-D_L30_001DD3F4, D_L30_001DD3F4);
        func_0038CF68(velocity, velocity, D_L30_001DD3FC);
    } else {
        vec_sub_ba(velocity, D_001A4C60, moby + 0x10);
        color = 0xFF00;
        velocity[0] *= func_003824E0(1.0f - D_L30_001DD3F8, D_L30_001DD3F8 + 1.0f);
        func_0038CF68(velocity, velocity, D_L30_001DD3FC);
    }
    if (*(s32 *)(pvars + 0x1C) == 1) {
        func_003C2EC0(moby, 3, joint_matrix);
        func_L30_0034C300((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
        func_003C2EC0(moby, 4, joint_matrix);
        func_L30_0034C300((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
    } else {
        func_003C2EC0(moby, 1, joint_matrix);
        func_L30_0034C300((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
        func_003C2EC0(moby, 2, joint_matrix);
        func_L30_0034C300((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
    }
}
/* localdecomp:end func_L30_0034AA20 */

/* localdecomp:start func_L30_0034ABF8 */
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 D_L30_001DF0D8;

/* Handles hits on the boss unless it is invulnerable: takes off health and switches to the
   flinch state (7), or the death state (8) when none is left. Hits from class 0x9DE are ignored. */
void func_L30_0034ABF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    s32 damage;

    D_L30_001DF0D8 = 0.0f;
    hit = func_L01_00447490(moby, 0x10000, 0);
    moby[0xA8] = 0xFF;
    if (*(s32 *)(pvars + 0x24) != 0) {
        return;
    }
    if (hit == 0) {
        return;
    }
    attacker = *(u8 **)(hit + 0x20);
    if (attacker != 0) {
        if (*(s16 *)(attacker + 0xAA) == 0x9DE) {
            return;
        }
    }
    damage = *(f32 *)(hit + 0x2C);
    moby[0xA8] = 0xFF;
    *(s32 *)(pvars + 0x20) -= damage;
    D_L30_001DF0D8 = 1.0f;
    if (*(s32 *)(pvars + 0x20) > 0) {
        func_L01_004450F0(moby, 7, -1);
    } else {
        func_L01_004450F0(moby, 8, -1);
    }
}
/* localdecomp:end func_L30_0034ABF8 */

/* localdecomp:start func_L30_0034ACC8 */
__asm__(".extern D_L30_001DF728, 16");
extern u8 *D_L30_001DF728;
__asm__(".extern D_L30_001DEAB0, 4");
extern s32 D_L30_001DEAB0;

/* Sets the value at +0xEC of the camera controller (class 0x1B55) to 1 or 0, probably a camera
   zone's weight, and turns the clamp that keeps the hero in view off when flag is set, on
   otherwise. */
void func_L30_0034ACC8(s32 unused, s32 flag) {
    u8 *other = D_L30_001DF728;
    u8 *camera_pvars = 0;

    if (other != 0) {
        do {
            if (*(s16 *)(other + 0xAA) == 0x1B55) {
                camera_pvars = *(u8 **)(other + 0x68);
            }
            other = *(u8 **)(other + 0x28);
        } while (other != 0);
    }
    if (camera_pvars != 0) {
        if (flag != 0) {
            *(f32 *)(camera_pvars + 0xEC) = 1.0f;
        } else {
            *(s32 *)(camera_pvars + 0xEC) = 0;
        }
    }
    D_L30_001DEAB0 = flag ^ 1;
}
/* localdecomp:end func_L30_0034ACC8 */

/* localdecomp:start func_L30_0034AD28 */
extern void func_L24_0043C3B0(u8 *, s32, s32, s32, f32, f32);
extern s32 func_L30_0034B2F0(u8 *);
extern void func_0038D308(void *, void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L30_0034B4A0(u8 *);
extern void func_L30_0034B538(u8 *);
extern void func_L30_0034B688(u8 *);
extern f32 func_003824E0(f32, f32);
__asm__(".extern D_001DD434, 4");
extern f32 D_001DD434;
__asm__(".extern D_L30_001DD40C, 4");
extern f32 D_L30_001DD40C;
__asm__(".extern D_L30_001DD410, 4");
extern s32 D_L30_001DD410;
__asm__(".extern D_L30_001DD414, 4");
extern f32 D_L30_001DD414;
__asm__(".extern D_L30_001DD41C, 4");
extern f32 D_L30_001DD41C;
__asm__(".extern D_L30_001DD420, 4");
extern f32 D_L30_001DD420;
__asm__(".extern D_L30_001DD428, 4");
extern s32 D_L30_001DD428;
__asm__(".extern D_L30_001DD42C, 4");
extern f32 D_L30_001DD42C;
__asm__(".extern D_L30_001DD430, 4");
extern s32 D_L30_001DD430;
__asm__(".extern D_L30_001DD438, 4");
extern s32 D_L30_001DD438;
__asm__(".extern D_L30_001DD43C, 4");
extern f32 D_L30_001DD43C;

typedef struct {
    u8 pad0[0x30];
    f32 center_x;
    u8 pad34[0x44 - 0x34];
    s16 h44;
    u8 pad46[0x190 - 0x46];
    s32 timer;
    s32 stance;
    f32 stance_chance;
} St_0034AD28;

/* Update of a vid-comic shooting enemy: it turns to the side the arena lies on, sometimes
   switches between its two stances, winds up, fires on a set animation frame and recovers. State
   0x42 hides it. */
void func_L30_0034AD28(u8 *moby) {
    St_0034AD28 *pvars = *(St_0034AD28 **)(moby + 0x68);
    s32 timer_done;
    s32 has_target;
    s32 facing;
    s32 old_stance;
    s32 new_stance;

    func_L24_0043C3B0(moby, -1, 0, 0, D_L30_001DD41C, D_L30_001DD420);
    if (func_L30_0034B2F0(moby)) {
        func_L01_004450F0(moby, 0x42, -1);
    }
    *(f32 *)(moby + 0x48) = D_L30_001DD40C;
    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_0038CF68(moby + 0xD0, moby + 0xD0, D_001DD434);
    switch (moby[0x20]) {
    case 0:
        func_L30_0034B688(moby);
        break;
    case 1:
        if (func_L01_004561B8(moby)) {
            pvars->timer = D_L30_001DD430;
            if (pvars->stance) {
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, (D_L30_001DD410 * 5 + 2) / 6);
            }
        }
        func_L30_0034B4A0(moby);
        timer_done = func_0038CAD0(&pvars->timer) != 0;
        has_target = pvars->h44 == 1;
        if (*(f32 *)(moby + 0x10) < pvars->center_x) {
            facing = D_L30_001DD414 > fabs_asm(*(f32 *)(moby + 0xF8));
        } else {
            facing = D_L30_001DD414 > fabs_asm(3.1415927f - *(f32 *)(moby + 0xF8));
        }
        if (timer_done && has_target && facing) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            old_stance = pvars->stance;
            new_stance = pvars->stance_chance < func_003824E0(0.0f, 1.0f);
            pvars->stance = new_stance;
            if (new_stance != old_stance) {
                if (new_stance) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, (D_L30_001DD410 * 5 + 2) / 6);
                    }
                } else if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
            } else {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, (D_L30_001DD410 * 5 + 2) / 6);
            }
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 9) {
                    func_003C3A10(moby, 9, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
                pvars->timer = D_L30_001DD428;
            } else {
                if (moby[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
                pvars->timer = D_L30_001DD438;
            }
        }
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 0xA) {
                    func_003C3A10(moby, 0xA, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 6) {
                func_003C3A10(moby, 6, 0, (D_L30_001DD410 * 5 + 2) / 6);
            }
        }
        if (func_L01_0044E1B8(moby, pvars->stance ? D_L30_001DD42C : D_L30_001DD43C)) {
            func_L30_0034B538(moby);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 0xB) {
                    func_003C3A10(moby, 0xB, 0, (D_L30_001DD410 * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 7) {
                func_003C3A10(moby, 7, 0, (D_L30_001DD410 * 5 + 2) / 6);
            }
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 0x42:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L30_0034AD28 */

/* localdecomp:start func_L30_0034B2F0 */
extern void func_L01_0044ABD0(void *, void *);
extern void func_003C4A40(void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);

/* Handles hits on the shooting enemy. When its health (pvars +0x50) runs out it spawns an
   explosion, plays a sound and returns 1; otherwise it flashes on a hit and returns 0. */
s32 func_L30_0034B2F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;
    vu0_v4 position;

    hit = func_L01_00447490(moby, 0x10000, 0);
    func_L01_0044ABD0(moby, pvars + 0x180);
    if (hit == 0) {
        return 0;
    }
    damage = *(f32 *)(hit + 0x2C);
    if (0.0f < damage && moby[0x20] != 0x42) {
        *(f32 *)(pvars + 0x50) -= damage;
        moby[0xA8] = 0xFF;
        if (*(f32 *)(pvars + 0x50) <= 0.0f) {
            position = *(vu0_v4 *)(moby + 0x10);
            position.z += *(f32 *)(pvars + 0x60);
            func_L01_003303B8(&position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003A52A0(1, 0, moby);
            return 1;
        }
        pvars[0x187] = 0xFF;
        func_003C4A40(moby, pvars + 0x180);
    }
    return 0;
}
/* localdecomp:end func_L30_0034B2F0 */

/* localdecomp:start func_L30_0034B4A0 */
extern s32 func_L01_0045BD10(u8 *, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
__asm__(".extern D_001DD434, 4");
extern f32 D_001DD434;

/* Turns the shooter towards the side its center point is on, and scales its matrix's second axis
   by how far round it has turned. */
void func_L30_0034B4A0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 yaw, sine;
    u8 *side_axis;

    if (*(f32 *)(pvars + 0x30) < *(f32 *)(moby + 0x10)) {
        func_L01_0045BD10(moby, 3.1415927f);
    } else {
        func_L01_0045BD10(moby, 0.0f);
    }
    side_axis = moby + 0xD0;
    yaw = *(f32 *)(moby + 0xF8);
    sine = func_0038D0B0(yaw);
    func_0038CF68(side_axis, side_axis, D_001DD434 + (1.0f - D_001DD434) * fabs_asm(sine));
}
/* localdecomp:end func_L30_0034B4A0 */

/* localdecomp:start func_L30_0034B538 */
extern void func_003C2F58(void *, s32, void *);
extern void *func_L30_00342D98(u8 *, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern s32 func_0011A264(void *, s32, s32);
__asm__(".extern D_L30_001DD418, 4");
extern f32 D_L30_001DD418;
__asm__(".extern D_L30_001DD424, 4");
extern f32 D_L30_001DD424;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0034B538;

/* Fires the shooter's projectile from joint 0 to the left or right, higher in its second stance.
   If something solid lies just behind the muzzle, the shot starts there with its byte at +0xBC
   set. */
void func_L30_0034B538(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_0034B538 back;
    V_0034B538 muzzle;
    V_0034B538 direction;
    u8 *shot;

    func_003C2F58(moby, 0, &muzzle);
    muzzle.y = *(f32 *)(moby + 0x14);
    if (*(s32 *)(pvars + 0x194)) {
        muzzle.z += D_L30_001DD424;
    }
    func_0011A264(&direction, 0, 0x10);
    if (1.5707964f < *(f32 *)(moby + 0xF8)) {
        direction.x = -1.0f;
    } else {
        direction.x = 1.0f;
    }
    shot = func_L30_00342D98(moby, &muzzle, &direction);
    back = muzzle;
    if (1.5707964f < *(f32 *)(moby + 0xF8)) {
        back.x += D_L30_001DD418 * 2.1f;
    } else {
        back.x -= D_L30_001DD418 * 2.1f;
    }
    if (func_L01_003FB640(&back, 0x10, moby, D_L30_001DD418)) {
        shot[0xBC] = 1;
        *(f32 *)(shot + 0x10) = back.x;
    }
}
/* localdecomp:end func_L30_0034B538 */

/* localdecomp:start func_L30_0034B688 */
extern void func_L01_004450F0(void *, s32, s32);
__asm__(".extern D_L30_001DD440, 4");
__asm__(".extern D_L30_001DD444, 4");
__asm__(".extern D_L30_001DD448, 4");
extern f32 D_L30_001DD440;
extern f32 D_L30_001DD444;
extern f32 D_L30_001DD448;

typedef struct { u8 pad0[0x60]; f32 center_height; u8 pad64[0xA4 - 0x64]; f32 fA4; f32 fA8; f32 fAC; } S_0034B688;

/* Initializes the shooter: its height offset for the explosion, its turning rates from
   per-degree settings, and enters state 1. */
void func_L30_0034B688(u8 *moby) {
    S_0034B688 *pvars = *(S_0034B688 **)(moby + 0x68);

    pvars->center_height = 0.75f;
    pvars->fA4 = D_L30_001DD440 * 0.017453292f * (0.024f * (1.0f / 60.0f));
    pvars->fA8 = D_L30_001DD444 * 0.017453292f * (0.024f * (1.0f / 60.0f));
    pvars->fAC = D_L30_001DD448 * 0.017453292f * (1.2f * (1.0f / 60.0f));
    *(u16 *)(moby + 0x34) |= 0x100;
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L30_0034B688 */

/* localdecomp:start func_L30_0034B720 */
extern void func_L30_0034BBC0(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L30_0034BD28(u8 *);
extern s32 func_L30_0034B980(u8 *);
extern void func_L30_0034BA88(u8 *);
__asm__(".extern D_L30_001DD458, 4");
extern f32 D_L30_001DD458;
__asm__(".extern D_L30_001DD450, 4");
extern f32 D_L30_001DD450;
extern s32 D_L30_001DF2C0;
__asm__(".extern D_L30_001DF2C0, 16");

/* Update of one of the boss's turrets: state 1 or 3 fires at a fixed angle, state 2 tracks the
   hero, and state 4 is knocked out, after which it recovers with full health and returns to its
   set state. */
void func_L30_0034B720(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 anim = 2;

    func_L30_0034BBC0(moby);
    switch (moby[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x228) = 0;
        *(f32 *)(pvars + 0x210) = *(f32 *)(pvars + 0x220);
        *(s32 *)(pvars + 0x218) = (*(s32 *)(pvars + 0x218) * 5 + 2) / 6;
        *(s32 *)(pvars + 0x21C) = (*(s32 *)(pvars + 0x21C) * 5 + 2) / 6;
        if (*(f32 *)(pvars + 0x224) <= 0.0f) {
            *(f32 *)(pvars + 0x224) = D_L30_001DD458;
        }
        if ((u32)(*(s32 *)(pvars + 0x214) - 1) < 0x41) {
            func_L01_004450F0(moby, *(s32 *)(pvars + 0x214), -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) && moby[0x43] != anim) {
            func_003C3A10(moby, anim, 0, 0);
        }
        func_L30_0034BD28(moby);
        if (func_L30_0034B980(moby)) {
            func_L30_0034BA88(moby);
        }
        break;
    case 1:
    case 3:
        if (func_L01_004561B8(moby) && moby[0x43] != anim) {
            func_003C3A10(moby, anim, 0, 0);
        }
        if (func_L30_0034B980(moby)) {
            func_L30_0034BA88(moby);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) && moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 0);
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] == 4) {
                func_003C3A10(moby, 0, 0, 0);
            } else if (moby[0x43] == 0) {
                if ((f32)*(s32 *)(pvars + 0x228) + D_L30_001DD450 < (f32)D_L30_001DF2C0) {
                    func_003C3A10(moby, 1, 0, 0);
                }
            } else if (moby[0x43] == 1) {
                *(f32 *)(pvars + 0x50) = (f32)*(s16 *)(pvars + 0x54);
                func_L01_004450F0(moby, *(s32 *)(pvars + 0x214), -1);
            }
        }
        break;
    case 0xFF:
        break;
    }
}
/* localdecomp:end func_L30_0034B720 */

/* localdecomp:start func_L30_0034B980 */
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_L01_0044E850(f32, f32, void *, void *, s32);
__asm__(".extern D_L30_001DD460, 4");
extern f32 D_L30_001DD460;
__asm__(".extern D_L30_001DD45C, 4");
extern f32 D_L30_001DD45C;

/* Turns the turret's joint towards its aim angle, falling back to straight left or right when
   the angle is too low. Returns 0 in that case and 1 otherwise. */
s32 func_L30_0034B980(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;
    s32 in_arc = 1;
    f32 cosine;

    angle = *(f32 *)(pvars + 0x210) + *(f32 *)(moby + 0xF4);
    if (func_0038D0B0(angle) < D_L30_001DD460) {
        cosine = func_0038D098(angle);
        angle = (cosine < 0.0f) ? 3.1415927f : 0.0f;
        in_arc = 0;
    }
    if (func_0038D098(angle) < 0.0f) {
        *(f32 *)(pvars + 0x1F8) = -D_L30_001DD45C;
        *(f32 *)(pvars + 0x1F0) = angle - 3.1415927f;
    } else {
        *(f32 *)(pvars + 0x1F8) = D_L30_001DD45C;
        *(f32 *)(pvars + 0x1F0) = -angle;
    }
    func_L01_0044E850(0.0432000011f, 0.432000041f, moby, pvars + 0x190, 1);
    return in_arc;
}
/* localdecomp:end func_L30_0034B980 */

/* localdecomp:start func_L30_0034BA88 */
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C2EC0(void *, s32, void *);
extern char *func_L30_0034C300(char *object, char *a1, char *a2, s32 a3, s32 a4, float f12);
extern u8 D_001A4C60[];
extern s32 D_L30_001DF2C0;
__asm__(".extern D_L30_001DF2C0, 16");
__asm__(".extern D_L30_001DD44C_0034BA88, 4");
extern s32 D_L30_001DD44C_0034BA88;
__asm__(".extern D_L30_001DD454_0034BA88, 4");
extern f32 D_L30_001DD454_0034BA88;
__asm__(".extern D_L30_001DD464, 4");
extern f32 D_L30_001DD464;
__asm__(".extern D_L30_001DD468_0034BA88, 4");
extern s32 D_L30_001DD468_0034BA88;
__asm__(".extern D_L30_001DD46C_0034BA88, 4");
extern s32 D_L30_001DD46C_0034BA88;
__asm__(".extern D_L30_001DD470_0034BA88, 4");
extern s32 D_L30_001DD470_0034BA88;
__asm__(".extern D_L30_001DD474_0034BA88, 4");
extern s32 D_L30_001DD474_0034BA88;

typedef struct {
    u8 pad0[0x64]; u8 damage; u8 pad65[0x210 - 0x65];
    f32 aim_angle; u8 pad214[0x218 - 0x214]; s32 period; s32 phase; u8 pad220[0x228 - 0x220]; s32 last_shot;
} P_0034BA88;

/* While the hero is within range, fires one shot along the aim angle at the start of each of the
   turret's firing periods. */
void func_L30_0034BA88(u8 *moby) {
    P_0034BA88 *pvars = *(P_0034BA88 **)(moby + 0x68);
    u8 joint_matrix[0x30];
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 now, period_frame;

    if (D_L30_001DD454_0034BA88 < func_0038CF00(D_001A4C60, moby + 0x10)) {
        return;
    }
    now = D_L30_001DF2C0;
    period_frame = (now + pvars->phase) % pvars->period;
    if (period_frame < D_L30_001DD44C_0034BA88) {
        period_frame = now - period_frame;
        if (pvars->last_shot < period_frame) {
            pvars->last_shot = period_frame;
            func_003C2EC0(moby, 2, joint_matrix);
            qzero(velocity);
            velocity[0] = func_0038D098(pvars->aim_angle) * D_L30_001DD464;
            velocity[2] = func_0038D0B0(pvars->aim_angle) * D_L30_001DD464;
            if (moby[0x20] == 1) {
                func_L30_0034C300((char *)moby, (char *)velocity, (char *)muzzle, D_L30_001DD468_0034BA88, D_L30_001DD46C_0034BA88, pvars->damage);
            }
            if (moby[0x20] == 2) {
                func_L30_0034C300((char *)moby, (char *)velocity, (char *)muzzle, D_L30_001DD470_0034BA88, D_L30_001DD474_0034BA88, pvars->damage);
            }
        }
    }
}
/* localdecomp:end func_L30_0034BA88 */

/* localdecomp:start func_L30_0034BBC0 */
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern void func_003C4A40(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Handles hits on a turret: flashes it, takes off health (pvars +0x50) and knocks it out (state
   4) when none is left. A knocked-out turret ignores damage. */
void func_L30_0034BBC0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit = func_L01_00447490(moby, 0x10000, 0);
    f32 damage;

    func_L01_0044ABD0(moby, pvars + 0x180);
    if (hit == 0) {
        return;
    }
    moby[0xA8] = 0xFF;
    damage = *(f32 *)(hit + 0x2C);
    if (0.0f < damage) {
        if (moby[0x20] == 4) {
            return;
        }
        *(f32 *)(pvars + 0x50) = *(f32 *)(pvars + 0x50) - damage;
        if (*(f32 *)(pvars + 0x50) <= 0.0f) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            pvars[0x187] = 0xFF;
            func_003C4A40(moby, pvars + 0x180);
        }
    }
}
/* localdecomp:end func_L30_0034BBC0 */

/* localdecomp:start func_L30_0034BC90 */
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up a turret: restores its health and gives it an aim angle, a state to be in and a firing
   period, switching to the state at once if it is already initialized. */
void func_L30_0034BC90(void *turret, f32 angle, s32 state, s32 period) {
    Obj_0034BC90 *moby = (Obj_0034BC90 *)turret;
    P_0034BC90 *pvars = (P_0034BC90 *)moby->pvars;
    pvars->health = (f32)pvars->max_health;
    pvars->start_angle = pvars->aim_angle = angle;
    pvars->state = state;
    pvars->period = period;
    if (moby->anim != 2) func_003C3A10(turret, 2, 0, 0);
    if ((u32)(pvars->state - 1) < 0x42 && moby->state) func_L01_004450F0(turret, pvars->state, -1);
}
/* localdecomp:end func_L30_0034BC90 */

/* localdecomp:start func_L30_0034BD28 */
extern u8 D_001A4C60[];
extern f32 func_0038D160(f32, f32);

/* Turns the turret's aim angle in the x-z plane towards the hero by at most its turn step (pvars
   +0x224), going the shorter way round. */
void func_L30_0034BD28(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 offset;
    f32 angle;
    f32 target_angle;
    f32 ccw;
    f32 cw;
    f32 r;

    vec_sub_ab(&offset, D_001A4C60, moby + 0x10);
    angle = *(f32 *)(pvars + 0x210);
    target_angle = func_0038D160(offset.x, offset.z);
    *(f32 *)(pvars + 0x210) = target_angle;
    if (angle < target_angle) {
        cw = angle - target_angle + 6.2831855f;
        ccw = target_angle - angle;
    } else {
        ccw = target_angle - angle + 6.2831855f;
        cw = angle - target_angle;
    }
    if (ccw <= cw) {
        if (*(f32 *)(pvars + 0x224) < ccw) {
            ccw = *(f32 *)(pvars + 0x224);
        }
        r = ccw + angle;
        *(f32 *)(pvars + 0x210) = r;
        if (3.1415927f < r) {
            *(f32 *)(pvars + 0x210) = r - 6.2831855f;
        }
    } else {
        if (*(f32 *)(pvars + 0x224) < cw) {
            cw = *(f32 *)(pvars + 0x224);
        }
        r = angle - cw;
        *(f32 *)(pvars + 0x210) = r;
        if (r < -3.1415927f) {
            *(f32 *)(pvars + 0x210) = r + 6.2831855f;
        }
    }
}
/* localdecomp:end func_L30_0034BD28 */
