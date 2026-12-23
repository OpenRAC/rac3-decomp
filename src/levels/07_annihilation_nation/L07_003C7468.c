#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003C7468 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003C7468;
typedef union {
    u8 b[0x500];
    s16 h[0x280];
    u16 uh[0x280];
    s32 i[0x140];
    u32 u[0x140];
    f32 f[0x140];
    void *p[0x140];
    V_003C7468 v[0x50];
} O_003C7468;

/* Update of a walking laser robot. After the common upkeep it runs the state machine: idling or
   following a path, approaching the hero, firing one of its two side beams and patrolling. */
void func_L07_003C7468(O_003C7468 *moby) {
    extern u8 *D_L07_001DF41C_003C7468;
    extern u8 *D_L07_001DF500;
    extern s32 *D_L07_0021D2C0[];
    extern u8 D_L07_003C9C40[];
    extern u8 D_L07_003C9D50[];
    extern void func_L07_003C7E70(void *);
    extern void func_L07_003C80C0(void *);
    extern s32 func_L01_004561B8(void *);
    extern s32 func_L07_003C8960(void *);
    extern s32 func_0038CB00(void *);
    extern void func_L07_003C8718(void *, s32);
    extern void func_L01_00409598(void *, void *, void *, s32, s32, s32, s32, s32, u32, u32);
    extern void func_L07_003C8A10(void *);
    extern void func_L07_003C8A88(void *);
    extern void func_L07_003C8B18(void *);
    extern void func_L07_003C8C90(void *);
    extern void func_L07_003C8AD0(void *);
    extern void func_L07_003C8B60(void *);
    extern void func_L07_003C8BA0(void *);
    extern void func_L07_003C8C30(void *);
    extern void func_L07_003C9488(void *, s32, s32);
    extern s32 func_L01_0045BDE8(void *, s32);
    extern s32 func_L01_0045A9F0(void *);
    extern s32 func_L01_00454370(void *, void *);
    extern void func_L07_003C8CF8(void *, f32);
    extern void func_L07_003C8FF8(void *, void *, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_L07_003C9150(void *, void *);
    extern void func_L01_0045AA10(void *, f32);
    extern s32 func_L01_0045A748(void *, void *);
    extern s32 func_L07_003BAF28(void *);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L07_003C8D60(void *);
    extern void func_L07_003C91A8(void *, void *);
    extern void func_L07_003C97E0(void *);
    extern void func_L07_003C9780(void *, void *, f32, f32);
    extern void func_L07_003C9280(void *);
    extern void func_L07_003C99A0(void *);
    extern void func_L01_00404808(void *, void *);
    extern void func_L07_003C90F8(void *);
    extern f32 func_L07_003C9528(void *);
    extern void func_L07_003C96C0(void *, void *, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_L07_003C84F8(void *, void *);

    O_003C7468 *vars;
    V_003C7468 old_pos, path_point;
    f32 range, angle, dist, value;

    if (moby->b[0x20] == 1)
        return;
    if (!moby->b[0x20])
        func_L07_003C7E70(moby);
    func_L07_003C80C0(moby);
    vars = moby->p[0x68 / 4];
    old_pos = moby->v[0x10 / 16];

    switch (moby->b[0x20]) {
    case 2:
        if (func_L01_004561B8(moby))
            vars->uh[0x4C6 / 2] = (vars->h[0x4C4 / 2] * 5 + 2) / 6;
        if (func_L07_003C8960(moby) && func_0038CB00(vars->b + 0x4C6))
            func_L07_003C8718(moby, 3);
        break;
    case 3:
        {
            u8 *spawner = D_L07_001DF41C_003C7468 + (vars->i[0x4C0 / 4] << 8);
            func_L01_00409598(moby, spawner + 0x10, spawner + 0xF0, 0, 2, 3, 37, 37, 0x00FF8040, 0x008F1010);
        }
        vars->v[0x440 / 16] = moby->v[0x10 / 16];
        func_L07_003C8A10(moby);
        break;
    case 4:
        if (func_L01_004561B8(moby))
            func_L07_003C9488(moby, vars->i[0x4A8 / 4], 2);
        if (func_L07_003C8960(moby))
            func_L07_003C8B18(moby);
        else if (func_L01_0045BDE8(moby, vars->i[0x4A8 / 4]))
            func_L07_003C8718(moby, 4);
        break;
    case 5:
        func_L01_0045A9F0(moby);
        if (func_L07_003C8960(moby))
            func_L07_003C8B18(moby);
        break;
    case 6:
        if (func_L01_004561B8(moby))
            func_L07_003C9488(moby, vars->i[0x4AC / 4], 1);
        if (func_L07_003C8960(moby))
            func_L07_003C8718(moby, 10);
        else if (func_L01_0045BDE8(moby, vars->i[0x4AC / 4]))
            func_L07_003C8A88(moby);
        break;
    case 7:
        if (func_L07_003C8960(moby))
            func_L07_003C8C90(moby);
        break;
    case 8:
        func_L01_0045A9F0(moby);
        if (func_L01_00454370(moby, vars->b + 0x70) & 2) {
            if (vars->i[0x4B8 / 4] == -1 && vars->i[0x4B0 / 4] == -1)
                func_L07_003C8718(moby, 9);
            else
                func_L07_003C8C90(moby);
        }
        break;
    case 9:
        if (func_L01_004561B8(moby))
            vars->h[0x4C6 / 2] = 250;
        if (func_L07_003C8960(moby))
            func_L07_003C8B18(moby);
        else if (func_0038CB00(vars->b + 0x4C6))
            func_L07_003C8AD0(moby);
        break;
    case 10:
        if (func_L01_004561B8(moby))
            func_L07_003C9488(moby, vars->i[0x4AC / 4], 0);
        if (!func_L07_003C8960(moby))
            func_L07_003C8718(moby, 9);
        else if (func_L01_0045BDE8(moby, vars->i[0x4AC / 4]))
            func_L07_003C8B60(moby);
        break;
    case 11:
        if (func_L01_004561B8(moby)) {
            O_003C7468 *walker_params = (O_003C7468 *)(vars->b + 0x150);
            walker_params->u[0x38 / 4] |= 0x10;
        }
        range = vars->f[0x4CC / 4] + (vars->f[0x4D0 / 4] - vars->f[0x4CC / 4]) * 0.6000000238418579f;
        func_L07_003C8CF8(moby, vars->f[0x4CC / 4] + (vars->f[0x4D0 / 4] - vars->f[0x4CC / 4]) * 0.5f);
        angle = func_0038D160(vars->f[0x130 / 4] - moby->f[0x10 / 4], vars->f[0x134 / 4] - moby->f[0x14 / 4]);
        func_L07_003C8FF8(moby, &old_pos, angle);
        func_L07_003C9150(moby, vars->b + 0x130);
        if (!func_L07_003C8960(moby))
            func_L07_003C8718(moby, 9);
        else if (func_0038CB00(vars->b + 0x4D4)) {
            if (!(func_L01_0040E570(moby->b + 0x10, vars->b + 0x130) < range * range))
                break;
            goto select;
        }
        break;
    case 12:
        if (!func_L07_003C8960(moby))
            func_L07_003C8718(moby, 9);
        else {
            if (vars->i[0x1D0 / 4] >= 9)
                vars->b[0x4DD] = 1;
            if (vars->b[0x4DD] || (func_L01_0045A748(moby, vars->b + 0x440) & 0x80))
                func_L07_003C8718(moby, 13);
        }
        break;
    case 13:
        if (!func_L07_003C8960(moby)) {
            func_L07_003C8718(moby, 9);
            break;
        }
        angle = func_0038D160(vars->f[0x130 / 4] - moby->f[0x10 / 4], vars->f[0x134 / 4] - moby->f[0x14 / 4]);
        func_L01_0045AA10(moby, angle);
        dist = func_0038CF38(moby->b + 0x10, vars->b + 0x130);
        if (func_0038CB00(vars->b + 0x4D4) && vars->f[0x4CC / 4] < dist && dist < vars->f[0x4D0 / 4]) {
            if (func_0038DBA0(angle, moby->f[0xF8 / 4]) < 0.4363323152065277f) {
            select:
                vars->h[0x460 / 2] = func_L07_003BAF28(moby);
                if (vars->h[0x460 / 2] <= 0)
                    func_L07_003C8BA0(moby);
            }
        }
        break;
    case 14:
    case 18:
        func_L01_0045A9F0(moby);
        if (moby->b[0x60] & 2)
            func_L07_003C8718(moby, moby->b[0x20] + 1);
        break;
    case 15:
    case 19:
        if (func_L01_004561B8(moby)) {
            func_003A52A0(2, 0, moby);
            vars->h[0x4C6 / 2] = 25;
        }
        func_L01_0045A9F0(moby);
        func_L07_003C8D60(moby);
        func_L07_003C91A8(moby, vars->b + 0x470);
        func_L07_003C97E0(moby);
        if (func_0038CB00(vars->b + 0x4C6))
            func_L07_003C8718(moby, moby->b[0x20] + 1);
        break;
    case 16:
    case 20:
        if (func_L01_004561B8(moby)) {
            vars->i[0x488 / 4] = 0;
            vars->h[0x4C6 / 2] = 25;
            func_003A52A0(1, 0, moby);
        }
        func_L01_0045A9F0(moby);
        func_L07_003C91A8(moby, vars->b + 0x470);
        func_L07_003C9780(vars->b + 0x488, vars->b + 0x48C, 0.120000005f, 0.192000002f);
        func_L07_003C9280(moby);
        func_L07_003C99A0(moby);
        func_L01_00404808(D_L07_003C9C40, moby);
        if (func_0038CB00(vars->b + 0x4C6))
            func_L07_003C8718(moby, moby->b[0x20] + 1);
        break;
    case 17:
    case 21:
        func_L01_0045A9F0(moby);
        if (moby->b[0x60] & 2)
            func_L07_003C8C30(moby);
        break;
    case 22:
        func_L01_0045A9F0(moby);
        if (moby->b[0x60] & 2)
            func_L07_003C8B60(moby);
        break;
    case 23:
        if (!func_L07_003C8960(moby))
            goto fail7;
        else if (func_L01_0045A748(moby, D_L07_001DF500 + (vars->i[0x4B8 / 4] << 7) + 0x30) & 0x80)
            func_L07_003C8718(moby, 24);
        break;
    case 24:
        if (func_L01_004561B8(moby)) {
            vars->i[0x488 / 4] = 0;
            vars->f[0x4C8 / 4] = moby->f[0xF8 / 4];
        }
        if (!func_L07_003C8960(moby))
            goto fail7;
        func_L07_003C9780(vars->b + 0x488, vars->b + 0x48C, 0.0120000001f, 0.192000002f);
        func_L01_00404808(D_L07_003C9D50, moby);
        func_L01_0045A9F0(moby);
        goto velocity;
    case 25:
        if (func_L01_004561B8(moby)) {
            {
                O_003C7468 *walker_params = (O_003C7468 *)(vars->b + 0x150);
                walker_params->u[0x38 / 4] |= 0x10;
            }
            func_L07_003C9488(moby, vars->i[0x4B0 / 4], 2);
            if (moby->b[0x94] != moby->b[0x20]) {
                vars->i[0x488 / 4] = 0;
                vars->f[0x4C8 / 4] = moby->f[0xF8 / 4];
                if (moby->b[0x94] != moby->b[0x20])
                    func_003A52A0(1, 0, moby);
            }
        }
        if (!func_L07_003C8960(moby))
            goto fail7;
        func_L07_003C9780(vars->b + 0x488, vars->b + 0x48C, 0.0120000001f, 0.192000002f);
        func_L01_00404808(D_L07_003C9D50, moby);
        if (func_L01_0045BDE8(moby, vars->i[0x4B0 / 4]))
            func_L07_003C8718(moby, 25);
        func_L07_003C8FF8(moby, &old_pos, moby->f[0xF8 / 4]);
    velocity:
        func_L07_003C90F8(moby);
        value = vars->f[0x4BC / 4] * 0.01745329238474369f;
        vars->f[0x3A0 / 4] = value;
        vars->f[0x320 / 4] = -value;
        break;
    fail7:
        func_L07_003C8718(moby, 7);
        break;
    case 26:
        if (func_L01_004561B8(moby)) {
            {
                O_003C7468 *walker_params = (O_003C7468 *)(vars->b + 0x150);
                walker_params->u[0x38 / 4] |= 0x10;
            }
            func_L07_003C9488(moby, vars->i[0x4B0 / 4], 2);
            if (moby->b[0x94] != moby->b[0x20]) {
                vars->i[0x488 / 4] = 0;
                value = func_L07_003C9528(moby);
                func_L07_003C96C0(D_L07_0021D2C0[vars->i[0x4B4 / 4]], vars->b + 0x470,
                                 value * (f32)*D_L07_0021D2C0[vars->i[0x4B4 / 4]]);
                if (moby->b[0x94] != moby->b[0x20])
                    func_003A52A0(1, 0, moby);
            }
        }
        if (func_L07_003C8960(moby)) {
            value = func_L07_003C9528(moby);
            func_L07_003C96C0(D_L07_0021D2C0[vars->i[0x4B4 / 4]], &path_point,
                             value * (f32)*D_L07_0021D2C0[vars->i[0x4B4 / 4]]);
            func_0038CDF8(vars->b + 0x470, vars->b + 0x470, &path_point, 0.1f);
            func_L07_003C9780(vars->b + 0x488, vars->b + 0x48C, 0.0120000001f, 0.192000002f);
            func_L07_003C9280(moby);
            func_L07_003C99A0(moby);
            func_L01_00404808(D_L07_003C9C40, moby);
            if (func_L01_0045BDE8(moby, vars->i[0x4B0 / 4]))
                func_L07_003C8718(moby, 26);
            func_L07_003C8FF8(moby, &old_pos, moby->f[0xF8 / 4]);
            func_L07_003C9150(moby, vars->b + 0x470);
            func_L07_003C91A8(moby, vars->b + 0x470);
        } else
            func_L07_003C8718(moby, 7);
        break;
    }
    func_L07_003C84F8(moby, &old_pos);
}
/* localdecomp:end func_L07_003C7468 */

/* localdecomp:start func_L07_003C7E70 */
typedef int Q_003C7E70 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x30 - 0x11];
    f32 f30;
    f32 f34;
    u8 pad38[4];
    f32 f3C;
    u8 pad40[8];
    u8 f48;
    u8 pad49[0x58 - 0x49];
    f32 f58;
    f32 f5C;
    u8 pad60[0x77 - 0x60];
    u8 f77;
    u8 pad78[0xB0 - 0x78];
    f32 fB0;
} Move_003C7E70;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad14[0x2C - 0x14];
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[0xEC - 0x38];
    s32 fEC;
} Tune_003C7E70;

/* Initializes the laser robot: sets its class, scales health and damage by the arena mode, fills
   in the movement and walker tuning and resets it. */
void func_L07_003C7E70(void *moby_ptr) {
    extern void func_L01_00445F40(void *, s32);
    extern s32 func_L07_003C1AF8(void);
    extern f32 func_L07_003C1B40(s32);
    extern void func_L01_00446058(void *, s32, s32);
    extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
    extern void func_L07_003C86D0(char *);
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *stats;
    Move_003C7E70 *move;
    Tune_003C7E70 *tune;
    s32 mode;
    f32 scale;
    f32 half;
    func_L01_00445F40(moby, 0x19BD);
    stats = vars + 0x30;
    mode = func_L07_003C1AF8();
    scale = func_L07_003C1B40(mode);
    *(s16 *)(stats + 4) = (s32)(*(s16 *)(vars + 0x34) * scale);
    *(f32 *)(vars + 0x30) = *(s16 *)(stats + 4);
    stats[0x14] = (s32)(vars[0x44] * scale);
    stats[0x15] = (s32)(vars[0x45] * scale);
    stats[0x16] = (s32)(vars[0x46] * scale);
    if (mode == 1 || mode == 3) {
        func_L01_00446058(moby, 0x1D8A, 0x19BD);
    }
    stats[0x28] = 20;
    stats[0x2A] = 14;
    *(f32 *)(stats + 0x10) = 1.0f;
    stats[0xF] = 0;
    stats[9] = 0;
    move = (Move_003C7E70 *)(vars + 0x70);
    move->f3C = 0.15f;
    move->f30 = 1.0f;
    move->fB0 = 1.0f;
    half = 0.5f;
    move->f58 = 0.35f;
    move->f48 = 255;
    move->f10 = 8;
    move->f34 = half;
    move->f5C = half;
    move->f77 = 1;
    tune = (Tune_003C7E70 *)(vars + 0x150);
    tune->f0 = 0.6f;
    tune->f4 = 0.3f;
    tune->fEC = 0;
    tune->fC = tune->f8 = half;
    tune->f10 = 1.5707963705062866f;
    tune->f30 = 0.24434609711170197f;
    tune->f2C = 0.19600002467632294f;
    tune->f34 = 0.2f;
    *(Q_003C7E70 *)(vars + 0x440) = *(Q_003C7E70 *)(moby + 0x10);
    *(Q_003C7E70 *)(vars + 0x450) = *(Q_003C7E70 *)(moby + 0xF0);
    func_L01_0045BD78(moby, 0.002400000113993883f, 0.12000000476837158f, 0.005026548635214567f, 0.12566371262073517f);
    func_L07_003C86D0((char *)moby);
}
/* localdecomp:end func_L07_003C7E70 */

/* localdecomp:start func_L07_003C80C0 */

#include "vu0.h"
typedef int Q_003C80C0 __attribute__((mode(TI)));
typedef struct { f32 f[4]; } __attribute__((aligned(16))) V_003C80C0;
extern s32 D_L07_001DEF40;
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1EC0[];
/* Per-frame upkeep of the laser robot: takes hits, explodes when health runs out, updates
   targeting and keeps its looping sound playing during states 24 and up. */
void func_L07_003C80C0(char *moby) {
    extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
    extern s32 func_L01_003303B8(void *, f32,f32,f32,f32,
        s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void func_L01_00451FE0(void *,s32,void *,s32,
        f32,f32,f32,f32,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32);
    extern void func_L01_004443E8(void *,s32,s32);
    extern void func_L07_003C86D0(char *);
    extern s32 func_003A52A0(s32,s32,void *);
    extern void func_L01_00446A70(void *,void *,s32,void *,void *,f32);
    extern s32 func_L01_00452860(void *,void *,s32);
    extern void func_L01_00456BD0(void *,s32);
    extern void func_L01_00456C98(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,s32,s32);
    extern void func_L07_004522E8(void *,s32,void *,f32);
    extern f32 func_L01_0040E548(void *,void *);
    extern void func_L01_004472C0(void *);
    extern void func_003A4F28(s32);
    V_003C80C0 blast_pos;
    s32 sound;
    f32 volume;
    u8 *vars = *(u8 **)(moby + 0x68);
    if (func_L01_00452FB0(moby,vars+0x70,0,0,0)) *(s32 *)(vars+0x188) &= ~0x10;
    if (*(f32 *)(vars+0x30) <= 0.0f) {
        *(Q_003C80C0 *)&blast_pos = *(Q_003C80C0 *)(moby+0x10);
        blast_pos.f[2] += *(f32 *)(vars+0x40);
        func_L01_003303B8(&blast_pos,0.5f,0.0f,0.0f,2.0f,0,10,5,4,10,15,0,
            0,0,0,0,0,1,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0);
        func_L01_00451FE0(moby,0x7FFF,D_L07_001D66B0,0xFF,
            3.0f,6.0f,3.0f,6.0f,-1.0f,-1.0f,1.0f,1.0f,180,0,0,35,0,3);
        func_L01_004443E8(moby,0,3);
        func_L07_003C86D0(moby);
        func_003A52A0(8,0,moby);
        return;
    }
    if (*(s32 *)(vars+0x228)==1 || *(s32 *)(vars+0x228)==11) {
        qzero(&blast_pos);
        func_L01_00446A70(moby,moby,0x10000,&blast_pos,&blast_pos,(f32)*(s16 *)(vars+0x34));
    } else if (vars[0x5E] || vars[0x60] || vars[0x3E]==2) {
        func_L01_004443E8(moby,0,3);
        func_L07_003C86D0(moby);
        return;
    }
    func_L01_00452860(moby,vars+0x30,0);
    if (vars[0x5F]) {
        func_L01_00456BD0(moby,5);
        if ((D_L07_001DEF40&15)==(((s32)moby>>8)&15)) {
            func_L01_00456C98(moby,((u8)moby[0x20]>=8 ? *(s32 *)(vars+0x498) : *(s32 *)(vars+0x490)),0,0,0,0,3,0,
                ((u8)moby[0x20]>=8 ? *(f32 *)(vars+0x49C) : *(f32 *)(vars+0x494)),10.0f,1.0f,0,0);
        }
    } else {
        func_L01_00456BD0(moby,3);
        if ((D_L07_001DEF40&15)==(((s32)moby>>8)&15)) {
            func_L01_00456C98(moby,((u8)moby[0x20]>=8 ? *(s32 *)(vars+0x498) : *(s32 *)(vars+0x490)),0,0,0,0,1,0,
                ((u8)moby[0x20]>=8 ? *(f32 *)(vars+0x49C) : *(f32 *)(vars+0x494)),10.0f,1.0f,0,0);
        }
    }
    func_L07_004522E8(moby,8,vars+0x400,2.5f);
    if (*((u8 *)moby+0x31) && func_L01_0040E548(D_L07_001E1EC0,moby+0x10)<576.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 22;
    }
    if ((u8)moby[0x20] >= 24) {
        if (*(s32 *)(vars+0x4D8)==-1) *(s32 *)(vars+0x4D8) = func_003A52A0(11,4,moby);
    } else {
        if (*(s32 *)(vars+0x4D8)!=-1) {
            func_003A4F28(*(s32 *)(vars+0x4D8));
            *(s32 *)(vars+0x4D8)=-1;
        }
    }
}
/* localdecomp:end func_L07_003C80C0 */

/* localdecomp:start func_L07_003C84F8 */
#include "vu0.h"
/* Turns the frame's movement from point into a rotation that is accumulated in the private data,
   probably to roll its wheels or legs, then drives three joint layers. */
void func_L07_003C84F8(u8 *moby, void *old_pos) {
    extern f32 func_0038CE68(f32 *, f32 *);
    extern f32 func_0038DB48(f32);
    extern void func_0038D750(void *, s32, f32);
    extern void func_0038D688(void *, void *, void *);
    extern void func_L01_0044E850(void *, void *, s32, f32, f32);
    vu0_v4 movement;
    vu0_v4 rotation;
    u8 *vars = *(u8 **)(moby + 0x68);
    vec_sub_ba(&movement, moby + 0x10, old_pos);
    {
        f32 angle = func_0038CE68((f32 *)&movement, (f32 *)(moby + 0xC0));
        angle = func_0038DB48(angle / 0.3f);
        func_0038D750(&rotation, 1, angle);
    }
    func_0038D688(vars + 0x3D0, vars + 0x3D0, &rotation);
    func_L01_0044E850(moby, vars + 0x240, 6, 0.014400000683963299f, 0.4320000410079956f);
    func_L01_0044E850(moby, vars + 0x2C0, 3, 0.0432f, 0.4320000410079956f);
    func_L01_0044E850(moby, vars + 0x340, 4, 0.0432f, 0.4320000410079956f);
}
/* localdecomp:end func_L07_003C84F8 */

/* localdecomp:start func_L07_003C8608 */
typedef int Q_003C8608 __attribute__((mode(TI)));
typedef struct { u8 pad[0x480]; u8 enabled[0x40]; } Vars_003C8608;
/* Respawns the laser robot at its saved start position if the slot's enable byte is set, and
   puts it back into its starting state. */
void func_L07_003C8608(u8 *moby, s32 slot) {
    extern void func_L07_003BB1A8(void *);
    extern void func_0038CB78(void *, s32, s32);
    extern void func_L01_0043A430(void *, s32, void *);
    extern void func_L07_003C8718(void *, s32);
    extern void func_L07_003C8A10(void *arg0);
    u8 *vars = *(u8 **)(moby + 0x68);
    if (((Vars_003C8608 *)vars)->enabled[slot]) {
        u8 *effect_block = vars + 0x3C0;
        func_L07_003BB1A8(moby);
        *(Q_003C8608 *)(moby + 0x10) = *(Q_003C8608 *)(vars + 0x440);
        *(Q_003C8608 *)(moby + 0xF0) = *(Q_003C8608 *)(vars + 0x450);
        func_0038CB78(effect_block, 0, 0x40);
        func_L01_0043A430(moby, 5, effect_block);
        *(s16 *)(vars + 0x4D4) = 0;
        vars[0x4DD] = 0;
        if (*(s32 *)(vars + 0x4C0) != -1) {
            func_L07_003C8718(moby, 2);
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xFFBE) | 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            func_L07_003C8A10(moby);
        }
    }
}
/* localdecomp:end func_L07_003C8608 */

/* localdecomp:start func_L07_003C86D0 */
extern void func_003C2C98(void *, void *);
extern void func_L07_003BB038(void *);
extern void func_L07_003BB1F0(void *);
extern void func_L07_003C8718(void *, s32);

/* Deactivates the laser robot, leaving it in state 1. */
void func_L07_003C86D0(char *moby) {
    func_003C2C98(moby, *(char **)(moby + 0x68) + 0x3C0);
    func_L07_003BB038(moby);
    func_L07_003BB1F0(moby);
    func_L07_003C8718(moby, 1);
}
/* localdecomp:end func_L07_003C86D0 */

/* localdecomp:start func_L07_003C8718 */
/* Changes the laser robot's state, blending to the animation that goes with the new state. */
void func_L07_003C8718(void *moby_ptr, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    u8 *moby = moby_ptr;
    switch (state) {
    case 1: case 2: case 3:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 0);
        break;
    case 4:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 5:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 6:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 9:
        if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 7);
        break;
    case 13:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 14:
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 7);
        break;
    case 15:
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 7);
        break;
    case 16:
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 7);
        break;
    case 17:
        if (moby[0x43] != 8) func_003C3A10(moby, 8, 0, 7);
        break;
    case 18:
        if (moby[0x43] != 9) func_003C3A10(moby, 9, 0, 7);
        break;
    case 19:
        if (moby[0x43] != 10) func_003C3A10(moby, 10, 0, 7);
        break;
    case 20:
        if (moby[0x43] != 11) func_003C3A10(moby, 11, 0, 7);
        break;
    case 21:
        if (moby[0x43] != 12) func_003C3A10(moby, 12, 0, 7);
        break;
    case 22:
        if (moby[0x43] != 14) func_003C3A10(moby, 14, 0, 7);
        break;
    case 7: case 10: case 11: case 12: case 23:
        if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 7);
        break;
    case 24: case 25:
        if (moby[0x43] != 13) func_003C3A10(moby, 13, 0, 7);
        *(f32 *)(moby + 0x48) = 0.15f;
        break;
    case 26:
        if (moby[0x43] != 11) func_003C3A10(moby, 11, 0, 25);
        break;
    case 8: break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003C8718 */

/* localdecomp:start func_L07_003C8960 */
extern s32 D_L07_001DF41C;
s32 func_L07_003BAC58();
s32 func_L07_003BADA8();

/* Returns 1 if the robot may engage: its walker flag at 0x144 is 1, the optional mobys or groups
   it waits for allow it, and (when it has both patrol paths) byte 0x31 of the moby is set. */
s32 func_L07_003C8960(void *moby) {
    u8 *vars;
    s32 link;

    vars = *(u8 **)((u8 *)moby + 0x68);
    if (*(s16 *)(vars + 0x144) != 1) {
        return 0;
    }
    link = *(s32 *)(vars + 0x4A0);
    if (link != -1) {
        if (func_L07_003BAC58(D_L07_001DF41C + (link << 8)) == 0) {
            return 0;
        }
    }
    link = *(s32 *)(vars + 0x4A4);
    if (link != -1) {
        if (func_L07_003BADA8() == 0) {
            return 0;
        }
    }
    if (*(s32 *)(vars + 0x4B8) != -1 && *(s32 *)(vars + 0x4B0) != -1) {
        if (*((u8 *)moby + 0x31) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003C8960 */

/* localdecomp:start func_L07_003C8A10 */
s32 func_L07_003C8960(void *);
void func_L07_003C8718(void *, s32);
void func_L07_003C8A88(void *);
void func_L07_003C8B18(void *);

/* Picks the state to start from: state 7 if it has either route at 0x4B0 or 0x4B8, otherwise
   chase or idle depending on whether it can engage. */
void func_L07_003C8A10(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    if (*(s32 *)(vars + 0x4B8) == -1 && *(s32 *)(vars + 0x4B0) == -1) {
        if (func_L07_003C8960(moby)) {
            func_L07_003C8B18(moby);
        } else {
            func_L07_003C8A88(moby);
        }
    } else {
        func_L07_003C8718(moby, 7);
    }
}
/* localdecomp:end func_L07_003C8A10 */

/* localdecomp:start func_L07_003C8A88 */
void func_L07_003C8718(void *, s32);

/* Goes idle: state 4 if it has an idle path, state 5 otherwise. */
void func_L07_003C8A88(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x4a8)) != -1) {
        func_L07_003C8718(moby, 4);
        return;
    }
    func_L07_003C8718(moby, 0x5);
}
/* localdecomp:end func_L07_003C8A88 */

/* localdecomp:start func_L07_003C8AD0 */
void func_L07_003C8718(void *, s32);
void func_L07_003C8A88_003C8AD0(void *, void *);

/* Goes to state 6 if it has a combat path, otherwise goes idle. */
void func_L07_003C8AD0(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x4AC)) != -1) {
        func_L07_003C8718(moby, 0x6);
        return;
    }
    func_L07_003C8A88_003C8AD0(moby, moby);
}
/* localdecomp:end func_L07_003C8AD0 */

/* localdecomp:start func_L07_003C8B18 */
void func_L07_003C8718(void *, s32);
void func_L07_003C8B60(void *, void *);

/* Starts engaging: state 10 if it has a combat path, otherwise straight to the attack choice. */
void func_L07_003C8B18(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x4AC)) != -1) {
        func_L07_003C8718(moby, 0xA);
        return;
    }
    func_L07_003C8B60(moby, moby);
}
/* localdecomp:end func_L07_003C8B18 */

/* localdecomp:start func_L07_003C8B60 */
/* Enters the attack approach: state 12 if byte 0x4D6 is set, otherwise state 11. The second
   argument is not used. */
void func_L07_003C8B60(void *moby, void *unused) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    if (vars[0x4D6] != 0) {
        func_L07_003C8718(moby, 0xC);
        return;
    }
    func_L07_003C8718(moby, 0xB);
}
/* localdecomp:end func_L07_003C8B60 */

/* localdecomp:start func_L07_003C8BA0 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003C8BA0;
/* Picks the side to fire from by which side of the robot the target is on, then starts that
   side's attack (state 14 or 18). */
void func_L07_003C8BA0(u8 *moby)
{
    extern f32 func_0038CE68(f32 *, f32 *);
    Vec_003C8BA0 to_robot;
    u8 *vars = *(u8 **)(moby + 0x68);
    vars[0x4D7] = 0;
    __asm__ (
        "lqc2 $vf1, 0x130(%1)\n"
        "lqc2 $vf2, 0x10(%2)\n"
        "vsub.xyz $vf2, $vf2, $vf1\n"
        "sqc2 $vf2, %0\n"
        : "=m" (to_robot) : "r" (vars), "r" (moby) : "vf1", "vf2", "memory");
    if (func_0038CE68(&to_robot.x, (f32 *)(moby + 0xD0)) >= 0.0f) {
        vars[0x4DC] = 1;
        func_L07_003C8718(moby, 0x12);
    } else {
        vars[0x4DC] = 0;
        func_L07_003C8718(moby, 0xE);
    }
}
/* localdecomp:end func_L07_003C8BA0 */

/* localdecomp:start func_L07_003C8C30 */
void func_L07_003BB038(void *);
void func_L07_003C8718(void *, s32);
void func_L07_003C8B60_003C8C30(void *) __asm__("func_L07_003C8B60");

/* Finishes a shot: sets the cooldown and, if the beam hit the hero, goes to state 22, otherwise
   back to approaching. */
void func_L07_003C8C30(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    func_L07_003BB038(moby);
    *(s16 *)(vars + 0x4D4) = 0x25;
    if (vars[0x4D7] != 0) {
        func_L07_003C8718(moby, 0x16);
    } else {
        func_L07_003C8B60_003C8C30(moby);
    }
}
/* localdecomp:end func_L07_003C8C30 */

/* localdecomp:start func_L07_003C8C90 */
void func_L07_003C8718(void *, s32);

/* Chooses the patrol state from the robot's routes: state 23 for the route at 0x4B8, state 26 or
   25 for the path at 0x4B0 (26 when there is also a path at 0x4B4). */
void func_L07_003C8C90(unsigned char *moby)
{
    unsigned char *vars = *(unsigned char **)(moby + 0x68);

    if (*(s32 *)(vars + 0x4B8) != -1) {
        func_L07_003C8718(moby, 0x17);
        return;
    }
    if (*(s32 *)(vars + 0x4B0) == *(s32 *)(vars + 0x4B8)) {
        return;
    }
    if (*(s32 *)(vars + 0x4B4) != *(s32 *)(vars + 0x4B8)) {
        *(u8 *)(vars + 0x4DC) = 1;
        func_L07_003C8718(moby, 0x1A);
    } else {
        func_L07_003C8718(moby, 0x19);
    }
}
/* localdecomp:end func_L07_003C8C90 */

/* localdecomp:start func_L07_003C8CF8 */
typedef struct Pvar_003C8CF8 {
    u8 pad_0[0x130];
    Vec4f origin;
} Pvar_003C8CF8;
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0045A748(f32 *, f32 *);

/* Walks the moby toward the point at the given distance from its target, along the line from the
   target to the moby. */
void func_L07_003C8CF8(struct Moby *moby, f32 distance) {
    Vec4f goal __attribute__((aligned(16)));
    Pvar_003C8CF8 *vars = moby->pvar;
    vec_sub_ab(&goal, &moby->position, &vars->origin);
    func_0038CF68(&goal, &goal, distance);
    vec_add_ab(&goal, &vars->origin, &goal);
    func_L01_0045A748((f32 *)moby, (f32 *)&goal);
}
/* localdecomp:end func_L07_003C8CF8 */

/* localdecomp:start func_L07_003C8D60 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003C8D60;
extern V_003C8D60 D_L07_001E8C20;
/* Picks the aim point of the current side's beam: toward the target, limited to the robot's
   range and to 15 degrees of turn from the joint's facing, and stores it at 0x470 of the private
   data. */
void func_L07_003C8D60(u8 *moby) {
    extern void func_003CA4A0(void *, s32, s32 *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    V_003C8D60 joint_matrix[4] __attribute__((aligned(16)));
    V_003C8D60 muzzle __attribute__((aligned(16)));
    V_003C8D60 forward __attribute__((aligned(16)));
    V_003C8D60 destination __attribute__((aligned(16)));
    V_003C8D60 delta __attribute__((aligned(16)));
    V_003C8D60 endpoint __attribute__((aligned(16)));
    s32 joint;
    u8 *vars=*(u8 **)(moby+0x68);
    f32 scale=*(f32 *)(moby+0x2C)*0.0009765625f;
    f32 distance, target_angle, facing, turn_step;
    joint=vars[0x4DC]+3;
    func_003CA4A0(moby,1,&joint,joint_matrix);
    func_0038CE20(&muzzle,&joint_matrix[3],scale);
    func_0038D000(&muzzle,&muzzle,moby+0xC0);
    vec_add_ab(&muzzle,&muzzle,moby+0x10);
    distance=func_0038CF38(&muzzle,vars+0x130);
    if(distance>*(f32 *)(vars+0x4D0)) distance=*(f32 *)(vars+0x4D0);
    else if(distance<*(f32 *)(vars+0x4CC)) distance=*(f32 *)(vars+0x4CC);
    target_angle=func_0038D160(*(f32 *)(vars+0x130)-muzzle.x,*(f32 *)(vars+0x134)-muzzle.y);
    func_0038D000(&forward,&joint_matrix[1],moby+0xC0);
    facing=func_0038D160(forward.x,forward.y);
    if(vars[0x4DC]==1) facing=func_0038DAB8(facing,3.1415927410125732f);
    turn_step=func_0038DB00(target_angle,facing);
    if(turn_step>0.2617993950843811f) turn_step=0.2617993950843811f;
    else if(turn_step<-0.2617993950843811f) turn_step=-0.2617993950843811f;
    target_angle=func_0038DAB8(facing,turn_step);
    destination.x=func_0038D098(target_angle)*(distance+1.0f);
    destination.y=func_0038D0B0(target_angle)*(distance+1.0f);
    destination.z=0;
    vec_add_ab(&destination,&muzzle,&destination);
    {
        f32 z=*(f32 *)(vars+0x138)-0.3f;
        if(muzzle.z<z) z=muzzle.z;
        destination.z=z;
    }
    vec_sub_ab(&delta,&destination,&muzzle);
    func_0038CF68(&delta,&delta,20.0f);
    vec_add_ab(&endpoint,&muzzle,&delta);
    if(func_003D3CB0(&muzzle,&endpoint,2,0,0)) {
        *(V_003C8D60 *)(vars+0x470)=D_L07_001E8C20;
    }else {
        *(V_003C8D60 *)(vars+0x470)=endpoint;
    }
}
/* localdecomp:end func_L07_003C8D60 */

/* localdecomp:start func_L07_003C8FF8 */
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);

/* If the moby moved since old_pos, turns the angle at 0xF8 toward the direction of travel,
   facing backwards rather than turning more than 90 degrees. */
void func_L07_003C8FF8(u8 *moby, u8 *old_pos, f32 yaw) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (func_L01_0040E570(old_pos, moby + 0x10) > 0.0001f) {
        f32 heading = func_0038D160(*(f32 *)(moby + 0x10) - *(f32 *)old_pos,
                              *(f32 *)(moby + 0x14) - *(f32 *)(old_pos + 4));

        if (func_0038DBA0(yaw, heading) > 1.5707964f) {
            heading = func_0038DAB8(heading, 3.1415927f);
        }
        func_L01_00448890(moby + 0xF8, vars + 0x204, 0, heading, *(f32 *)(vars + 0x164),
                      *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C));
    }
}
/* localdecomp:end func_L07_003C8FF8 */

/* localdecomp:start func_L07_003C90F8 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);

/* Advances the spin angle at 0x4C8 by 0.063 radians per frame and writes its offset from the yaw
   into two joint angles. */
void func_L07_003C90F8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 angle = func_0038DAB8(*(f32 *)(vars + 0x4C8), 0.06283186f);

    *(f32 *)(vars + 0x4C8) = angle;
    angle = func_0038DB00(angle, *(f32 *)(moby + 0xF8));
    *(f32 *)(vars + 0x288) = angle;
    *(f32 *)(vars + 0x2A8) = angle;
}
/* localdecomp:end func_L07_003C90F8 */

/* localdecomp:start func_L07_003C9150 */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);

/* Turns a joint (angle at 0x2A8) toward the point, relative to the moby's yaw. */
void func_L07_003C9150(u8 *moby, u8 *point) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 heading = func_0038D160(*(f32 *)(point + 0) - *(f32 *)(moby + 0x10),
                          *(f32 *)(point + 4) - *(f32 *)(moby + 0x14));
    *(f32 *)(vars + 0x2A8) = func_0038DB00(heading, *(f32 *)(moby + 0xF8));
}
/* localdecomp:end func_L07_003C9150 */

/* localdecomp:start func_L07_003C91A8 */
extern void func_003C2F58(u8 *a, s32 b, f32 *out);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_0038DB48(f32 a);

/* Turns the current side's gun joint toward the point, limited to 50 degrees either way. */
void func_L07_003C91A8(u8 *moby, f32 *point) {
    u8 *vars;
    u8 *q1;
    u8 *q2;
    f32 joint_pos[4];
    f32 angle;

    vars = *(u8 **)(moby + 0x68);
    func_003C2F58(moby, vars[0x4DC] + 3, joint_pos);
    angle = func_0038D160(point[0] - joint_pos[0], point[1] - joint_pos[1]);
    angle = func_0038DB48((angle - *(f32 *)(vars + 0x288)) - *(f32 *)(moby + 0xF8));
    q1 = vars + vars[0x4DC] * 128;
    *(f32 *)(q1 + 0x328) = angle;
    q2 = vars + vars[0x4DC] * 128;
    angle = *(f32 *)(q2 + 0x328);
    if (angle > 0.87266463f) {
        *(f32 *)(q2 + 0x328) = 0.87266463f;
    } else if (angle < -0.87266463f) {
        *(f32 *)(q2 + 0x328) = -0.87266463f;
    }
}
/* localdecomp:end func_L07_003C91A8 */
