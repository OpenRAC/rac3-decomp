#include "common.h"

typedef struct {
    u8 pad0[0x20]; u8 state; u8 pad21[2]; u8 alpha;
    u8 pad24[0x60 - 0x24]; u8 anim_flags;
    u8 pad61[0x68 - 0x61]; void *p68;
} S_0039E470;
typedef struct {
    u8 pad0[0x23]; u8 b23;
} T_0039E470;
typedef struct {
    u8 pad0[0x144]; s16 target_status;
    u8 pad146[0x250 - 0x146]; void *squad_moby;
    u8 pad254[0x268 - 0x254]; s16 fade_frames;
    u8 pad26A[0x300 - 0x26A]; T_0039E470 *weapon;
    u8 pad304[0x309 - 0x304]; u8 spray_frames; s16 wait_frames; f32 fade_step; u8 spray_hit;
} P_0039E470;

typedef struct {
    u8 pad0[0x39];
    u8 b39;
    u8 pad3A[0x6];
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x25];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 pad83[0x3];
    u8 b86;
    u8 pad87[0x5];
    f32 f8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x4];
    f32 fAC;
    u8 padB0[0x8];
    u8 bB8;
    u8 padB9[0x2F];
    u8 bE8;
    u8 bE9;
    u8 padEA[0x1];
    u8 bEB;
    u8 padEC[0x64];
    f32 f150;
    f32 f154;
    f32 f158;
    f32 f15C;
    f32 f160;
    u8 pad164[0x18];
    f32 f17C;
    f32 f180;
    f32 f184;
    s32 w188;
    u8 pad18C[0xB0];
    s32 w23C;
    u8 pad240[0x14];
    void * p254;
    void * p258;
    u8 pad25C[0x11];
    u8 b26D;
    u8 pad26E[0x92];
    s32 w300;
} P_0039E748;

typedef struct {
    u8 pad0[0x44]; u8 b44;
    u8 pad45[0x70 - 0x45]; u8 a70[0xC0];
    f32 f130; f32 f134;
    u8 pad138[0x144 - 0x138]; s16 s144;
    u8 pad146[0x188 - 0x146]; s32 i188;
    u8 pad18C[0x250 - 0x18C]; void *p250;
    u8 pad254[0x268 - 0x254]; s16 s268; s16 s26A; u8 pad26C[4]; u8 a270[0x80];
    u8 a2F0[0x10]; u8 *p300;
    u8 pad304[0x30C - 0x304]; f32 f30C; u8 a310[0x10];
} P_003A05D0;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 st;
    u8 pad21[2]; u8 b23;
    u8 pad24[0x60 - 0x24]; u8 b60;
    u8 pad61[0x68 - 0x61]; P_003A05D0 *p;
    u8 pad6C[0xBC - 0x6C]; u8 bBC;
} S_003A05D0;

typedef struct { u8 pad0[0x16C]; u8 *p16C; } T_0039F028;

typedef struct {
    u8 pad0[0x30]; f32 f30;
    u8 pad34[0x3E - 0x34]; u8 b3E; u8 pad3F[0x5E - 0x3F]; u8 b5E; u8 pad5F; u8 b60;
    u8 pad61[0x70 - 0x61]; u8 a70[0xC0];
    f32 f130; f32 f134;
    u8 pad138[0x188 - 0x138]; s32 i188;
    u8 pad18C[0x228 - 0x18C]; s32 i228;
    u8 pad22C[0x270 - 0x22C]; u8 a270[0x68];
    f32 f2D8; u8 pad2DC[0x2F0 - 0x2DC]; u8 a2F0[0x450 - 0x2F0];
    u8 *p450; u8 pad454[0x45B - 0x454]; u8 b45B;
} P_0039FB18;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 st; u8 pad21[0x10]; u8 f31;
    u8 pad32[0x68 - 0x32]; P_0039FB18 *p; u8 pad6C[3]; u8 b6F; u8 pad70[0x88]; f32 fF8;
} S_0039FB18;
typedef struct S_0039F3C0 S_0039F3C0;
typedef struct P_0039F3C0 P_0039F3C0;
struct P_0039F3C0 {
    u8 pad0[0x70]; u8 a70[0xC0]; f32 target_x; f32 target_y;
    u8 pad138[0x144 - 0x138]; s16 target_status;
    u8 pad146[0x188 - 0x146]; s32 move_flags;
    u8 pad18C[0x250 - 0x18C]; void *squad_moby;
    u8 pad254[0x260 - 0x254]; f32 facing;
    u8 pad264[0x268 - 0x264]; s16 fade_frames; s16 queue_place;
    u8 pad26C[0x270 - 0x26C]; u8 a270[0x80];
    u8 a2F0[0x150]; u8 a440[0x10];
    S_0039F3C0 *weapon; u8 pad454[0x458 - 0x454]; s16 wait_frames; u8 hit_hero; u8 pad45B; f32 fade_step;
};
struct S_0039F3C0 {
    u8 pad0[0x10]; f32 x; f32 y;
    u8 pad18[0x20 - 0x18]; u8 state; u8 pad21[2]; u8 alpha;
    u8 pad24[0x60 - 0x24]; u8 anim_flags;
    u8 pad61[0x68 - 0x61]; P_0039F3C0 *p;
};

/* localdecomp:start func_L03_0039E470 */
extern void func_L03_0039E748(void *);
extern void func_L03_0039E8F0();
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CB00(void *);
extern void func_L03_0039ECA0(void *, s32);
extern void func_L01_0045A9F0(void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L03_0032D598(void *, void *);
extern s32 func_L03_0032D640(void *, void *);
extern s32 func_L03_0039EEE8(void *);
extern void func_L03_0039EE10(void *, f32);
extern s32 func_00382468(s32);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);

/* Update for an enemy with a held spray weapon. Runs its state machine: fades in, takes
   knockback, waits for its turn, sprays at the target, pauses and closes in. */
void func_L03_0039E470(S_0039E470 *moby) {
    P_0039E470 *pvars;
    func_L03_0039E748(moby);
    func_L03_0039E8F0(moby);
    pvars = moby->p68;
    switch (moby->state) {
    case 2:
        if (func_L01_004561B8(moby)) {
            pvars->fade_step = 1.0f / (f32)pvars->fade_frames;
        }
        moby->alpha = (s32)((1.0f - pvars->fade_step * (f32)pvars->fade_frames) * 128.0f);
        if (func_0038CB00(&pvars->fade_frames)) {
            moby->alpha = 0x80;
            func_L03_0039ECA0(moby, 3);
        }
        if (pvars->weapon != 0) {
            pvars->weapon->b23 = moby->alpha;
        }
        break;
    case 3:
        func_L01_0045A9F0(moby);
        func_L03_0039ECA0(moby, 5);
    case 4:
        if (func_L01_00454370(moby, (u8 *)pvars + 0x70) & 2) {
            func_L03_0039ECA0(moby, 5);
        }
        break;
    case 5:
        func_L01_0045A9F0(moby);
        if (func_0038CB00(&pvars->wait_frames)) {
            if (pvars->target_status == 1) {
                if (func_L03_0032D598(pvars->squad_moby, moby) != 0) {
                    func_L03_0039ECA0(moby, 6);
                } else {
                    func_L03_0039ECA0(moby, 8);
                }
            }
        }
        break;
    case 6:
        if (pvars->weapon != 0) {
            if (pvars->spray_frames < 0xFF) pvars->spray_frames++;
            if (func_L03_0039EEE8(moby)) pvars->spray_hit = 1;
        }
        func_L03_0039EE10(moby, 3.0f);
        if (pvars->spray_hit != 0 && pvars->spray_frames >= 0x19) {
            func_L03_0039ECA0(moby, 7);
        }
        if (pvars->target_status != 1) {
            func_L03_0032D640(pvars->squad_moby, moby);
            func_L03_0039ECA0(moby, 5);
        } else if (func_L03_0032D598(pvars->squad_moby, moby) == 0) {
            func_L03_0039ECA0(moby, 8);
        }
        break;
    case 7:
        func_L03_0039EE10(moby, 3.0f);
        if (moby->anim_flags & 2) {
            pvars->wait_frames = func_00382468(0x19) + 0x32;
            func_L03_0039ECA0(moby, 6);
        }
        break;
    case 8:
        func_L03_0039EE10(moby, 5.0f);
        if (pvars->target_status != 1) {
            func_L03_0039ECA0(moby, 5);
        } else if (func_L03_0032D598(pvars->squad_moby, moby) != 0) {
            func_L03_0039ECA0(moby, 6);
        }
        break;
    case 1:
    default:
        break;
    }
    func_L01_00451DF8(moby, (u8 *)pvars + 0x270, 2, 1, 1.5f);
}
/* localdecomp:end func_L03_0039E470 */

/* localdecomp:start func_L03_0039E748 */
extern void func_L03_0039EBE8();
extern void func_L03_0039EB90(void *);
extern void func_00449540(void *, f32, f32, f32, f32);
/* On the moby's first frame (state 0), fills in the enemy's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void func_L03_0039E748(void *moby) {
    P_0039E748 *pvars;
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        pvars = *(P_0039E748 **)((u8 *)moby + 0x68);
        pvars->bB8 = 0xFF;
        pvars->b39 = 0;
        pvars->w23C = 0;
        pvars->b26D = 0;
        pvars->b80 = 4;
        pvars->b81 = 3;
        pvars->b82 = 3;
        pvars->bE8 = 5;
        pvars->bE9 = 5;
        pvars->fAC = 0.150000006f;
        pvars->bEB = 0xFF;
        pvars->b86 = 0xFF;
        pvars->f8C = 0.300000012f;
        pvars->f90 = 0.0200000014f;
        pvars->f94 = 0.0100000007f;
        pvars->f98 = 0.0140000004f;
        pvars->f9C = 0.000800000038f;
        pvars->b58 = 0x14;
        pvars->b5A = 0xE;
        pvars->f40 = 1.0f;
        pvars->f160 = 1.57079637f;
        pvars->f180 = 0.244346097f;
        pvars->f17C = 0.196000025f;
        pvars->fA0 = 0.5f;
        pvars->fA4 = 0.5f;
        pvars->f150 = 0.5f;
        pvars->f154 = 0.5f;
        pvars->f158 = 0.5f;
        pvars->f15C = 0.5f;
        pvars->f184 = 0.5f;
        pvars->p254 = func_L03_0039EBE8;
        pvars->p258 = func_L03_0039EB90;
        func_00449540(moby, 0.00120000006f, 0.0600000024f, 0.00125663716f, 0.0628318563f);
        pvars->w188 |= 0x10;
        func_L03_0039EB90(moby);
        pvars->w300 = 0;
    }
}
/* localdecomp:end func_L03_0039E748 */

/* localdecomp:start func_L03_0039E8F0 */
typedef struct {
    u8 pad0[0x30]; f32 f30;
    u8 pad34[0x3E - 0x34]; u8 b3E; u8 pad3F[0x5E - 0x3F]; u8 b5E; u8 pad5F; u8 b60;
    u8 pad61[0x70 - 0x61]; u8 a70[0xC0];
    f32 f130; f32 f134;
    u8 pad138[0x228 - 0x138]; s32 i228;
    u8 pad22C[0x270 - 0x22C]; u8 a270[0x68];
    f32 f2D8; u8 pad2DC[0x300 - 0x2DC]; u8 *p300; u8 pad304[4]; u8 b308;
} P_0039E8F0;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 st; u8 pad21[0x10]; u8 f31;
    u8 pad32[0x68 - 0x32]; P_0039E8F0 *p; u8 pad6C[3]; u8 b6F; u8 pad70[0x88]; f32 fF8;
} S_0039E8F0;
void func_L01_00404808(void *, void *);
void func_L01_00452FB0(void *, void *, s32, s32, s32);
void func_L03_0032DDC8(void *, s32, s32);
void func_L03_0032DF10(void *);
void func_003A52A0(s32, s32, void *);
void func_L03_0032FBC8(void *);
void func_003C2F58(void *, s32, void *);
void func_003C2EC0(void *, s32, void *);
void func_0038D590(void *, void *);
void func_0038CF68(void *, void *, f32);
void func_003C7C38(void *);
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
void func_L01_0044E850(void *, void *, s32, f32, f32);
f32 func_L01_0040E548(void *, void *);
void func_L01_004472C0(void *);
void func_L03_0039F2C8(void *);
extern u8 D_L03_001E24C0[];
/* Per-frame housekeeping for the sprayer: draws the ground ring while pvars+0x228 is 1, takes
   hits and dies when health runs out, keeps the weapon on the hand joint, turns the upper body
   towards the target and probes the ground. */
void func_L03_0039E8F0(S_0039E8F0 *moby) {
    P_0039E8F0 *pvars;
    char joint_matrix[0x40];
    f32 scale;
    f32 aim_angle;
    pvars = moby->p;
    if (moby->st == 1) return;
    if (pvars->i228 == 1) {
        func_L01_00404808(func_L03_0039F2C8, moby);
        if (pvars->b308 < 15) pvars->b308++;
    } else if (pvars->b308 != 0) {
        func_L01_00404808(func_L03_0039F2C8, moby);
        pvars->b308--;
    }
    func_L01_00452FB0(moby, pvars->a70, 0, 0, 0);
    if (pvars->f30 <= 0.0f) {
        func_L03_0032DDC8(moby, 15, 2);
        func_L03_0032DF10(moby);
        func_003A52A0(6, 0, moby);
        return;
    }
    if (pvars->b5E != 0 || pvars->b60 != 0 || pvars->b3E == 2) {
        func_L03_0032DF10(moby);
        return;
    }
    func_L03_0032FBC8(moby);
    if (pvars->p300 != 0) {
        scale = 1.0f;
        func_003C2F58(moby, 0, pvars->p300 + 0x10);
        func_003C2EC0(moby, 0, joint_matrix);
        func_0038D590(pvars->p300 + 0xC0, joint_matrix);
        func_0038CF68(pvars->p300 + 0xC0, pvars->p300 + 0xC0, scale);
        func_0038CF68(pvars->p300 + 0xD0, pvars->p300 + 0xD0, scale);
        func_0038CF68(pvars->p300 + 0xE0, pvars->p300 + 0xE0, scale);
        func_003C7C38(pvars->p300);
    }
    if (moby->st >= 6) {
        aim_angle = func_0038DB00(func_0038D160(pvars->f130 - moby->x, pvars->f134 - moby->y), moby->fF8);
        pvars->f2D8 = aim_angle;
        if (aim_angle > 1.04719758f) pvars->f2D8 = 1.04719758f; else if (aim_angle < -1.04719758f) pvars->f2D8 = -1.04719758f;
    }
    func_L01_0044E850(moby, pvars->a270, 1, 0.0432000011f, 0.432000041f);
    if (moby->f31 != 0) {
        if (func_L01_0040E548(D_L03_001E24C0, &moby->x) < 576.0f) {
            func_L01_004472C0(moby);
            moby->b6F = 22;
        }
    }
}
/* localdecomp:end func_L03_0039E8F0 */

/* localdecomp:start func_L03_0039EB90 */
void func_003C2880(s32);
void func_L03_0032FD50(void *);
void func_L03_0039ECA0(void *, s32);

/* Reset callback for the sprayer: removes its weapon moby, resets the shared enemy state and
   goes to state 1. */
void func_L03_0039EB90(void *moby) {
    s32 weapon;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = *(s32 *)((u8 *)pvars + 0x300);
    *(s8 *)((u8 *)pvars + 0x308) = 0;
    if (weapon != 0) {
        func_003C2880(weapon);
        *(s32 *)((u8 *)pvars + 0x300) = 0;
    }
    func_L03_0032FD50(moby);
    func_L03_0039ECA0(moby, 1);
}
/* localdecomp:end func_L03_0039EB90 */

/* localdecomp:start func_L03_0039EBE8 */
void *func_003C24B0(s32, s32);
void func_003C7C38(void *);
void func_L01_0044A7D0(u8 *);
s32 func_L01_004AAC98(s32, s32, s32, s32);
void func_L03_0032FE10(void *);
void func_L03_0039ECA0(void *, s32);

/* Activate callback for the sprayer: spawns its weapon (class 0x18F9) as an attached moby, plays
   a spawn sound and goes to state 2 (fade in). */
void func_L03_0039EBE8(void *moby) {
    void *pvars;
    void *weapon;
    void *weapon_moby;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = func_003C24B0(0x18F9, 0x80);
    *(void **)((u8 *)pvars + 0x300) = weapon;
    if (weapon != 0) {
        *(u16 *)((u8 *)weapon + 0x34) = (u16) ((*(u16 *)((u8 *)weapon + 0x34)) | 0x100);
        *(u16 *)((u8 *)((*(void **)((u8 *)pvars + 0x300))) + 0x32) = (u16) (*(u16 *)((u8 *)moby + 0x32));
        *(u8 *)((u8 *)((*(void **)((u8 *)pvars + 0x300))) + 0x31) = (u8) (*(u8 *)((u8 *)moby + 0x31));
        *(s8 *)((u8 *)((*(void **)((u8 *)pvars + 0x300))) + 0x30) = 0;
        weapon_moby = *(void **)((u8 *)pvars + 0x300);
        *(void **)((u8 *)pvars + 0x240) = weapon_moby;
        func_L01_0044A7D0(weapon_moby);
        func_003C7C38((*(void **)((u8 *)pvars + 0x300)));
    }
    *(s16 *)((u8 *)pvars + 0x30A) = 0;
    func_L01_004AAC98(4, 4, moby, 0x197A);
    func_L03_0032FE10(moby);
    func_L03_0039ECA0(moby, 2);
}
/* localdecomp:end func_L03_0039EBE8 */

/* localdecomp:start func_L03_0039ECA0 */
void func_003C3A10(void *, s32, s32, s32);
void func_L03_0032D6B8(void *);
void func_L01_004450F0(void *, s32, s32);

/* Enters a sprayer state: picks the animation and movement speeds that go with it, then stores
   the state. */
void func_L03_0039ECA0(void *moby, s32 state) {
    u8 *moby_bytes = moby;
    f32 *move_values;
    f32 *slow_values;
    u8 *pvars = *(u8 **)(moby_bytes + 0x68);
    switch (state) {
    case 1:
    case 2:
        if (moby_bytes[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 0);
            break;
        }
        break;
    case 3:
        *(u16 *)(moby_bytes + 0x34) |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        if (moby_bytes[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 2);
            break;
        }
        break;
    case 6:
        move_values = (f32 *)(pvars + 0x150);
        move_values[8] = 0.0012000001f;
        move_values[10] = 0.060000002f;
        move_values[9] = 0.0012000001f;
        pvars[0x310] = 0;
        pvars[0x309] = 0;
        func_L03_0032D6B8(moby);
        if (moby_bytes[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 2);
            break;
        }
        break;
    case 7:
        if (moby_bytes[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 2);
            break;
        }
        break;
    case 8:
        slow_values = (f32 *)(pvars + 0x150);
        slow_values[8] = 0.00080000004f;
        slow_values[10] = 0.040000003f;
        slow_values[9] = 0.00080000004f;
        if (moby_bytes[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 3);
        }
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L03_0039ECA0 */

/* localdecomp:start func_L03_0039EE10 */
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
f32 func_L03_0032DC08(s32, void *, void *, f32);
void func_L01_0045A7A8(void *, void *, f32);
void func_L03_0032D6B8(void *);

/* Walks the sprayer towards a point 'distance' units from the target along the angle at
   pvars+0x264, turning its yaw to face the target and staying near its squad moby. */
void func_L03_0039EE10(void *moby, f32 distance) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 angle;
    void *yaw;
    yaw = (u8 *)moby + 0xF8;
    func_L03_0032FAF0((f32 *)(pvars + 0x2F0), (f32 *)(pvars + 0x130), *(f32 *)(pvars + 0x264), distance);
    angle = func_0038D160(*(f32 *)(pvars + 0x130) - *(f32 *)((u8 *)moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)((u8 *)moby + 0x14));
    func_L01_00448890(yaw, pvars + 0x204, 0, angle, *(f32 *)(pvars + 0x164), *(f32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
    angle = func_0038DB00(*(f32 *)(pvars + 0x260), *(f32 *)(pvars + 0x264));
    angle = func_L03_0032DC08(*(s32 *)(pvars + 0x250), moby, pvars + 0x2F0, angle * 0.15f);
    func_L01_0045A7A8(moby, pvars + 0x2F0, angle);
    func_L03_0032D6B8(moby);
}
/* localdecomp:end func_L03_0039EE10 */

/* localdecomp:start func_L03_0039EEE8 */
#include "vu0.h"
typedef struct { vu0_v4 r[4]; } M_0039EEE8;
typedef struct { u8 pad0[0x44]; u8 b44; u8 pad45[0x2BB]; void *p300; u8 pad304[5]; u8 b309; } P_0039EEE8;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L03_0039F028(void *, void *, void *, f32);
extern s32 func_L03_0032DBC0(void *);
extern s32 func_L03_0032DBD0(void *, s32);
extern s32 func_L03_00433C70(void *, void *, void *, s32, f32, f32, s32, s32, s32);
/* Sprays from the weapon's first joint: emits particles and traces a damaging line whose length
   grows over the first 8 frames. Returns whether the line hit. */
s32 func_L03_0039EEE8(void *moby) {
    P_0039EEE8 *pvars = *(P_0039EEE8 **)((u8 *)moby + 0x68);
    M_0039EEE8 joint_matrix;
    vu0_v4 reach_end;
    vu0_v4 nozzle;
    f32 full = 1.0f;
    f32 reach;
    vu0_v4 *start;
    s32 damage_flags;
    func_003C2EC0(pvars->p300, 0, &joint_matrix);
    func_0038CF68(&reach_end, &joint_matrix.r[1], -2.0f);
    reach = pvars->b309 * 0.125f;
    if (full < reach) reach = full;
    nozzle = joint_matrix.r[3];
    func_L03_0039F028(moby, &nozzle, &reach_end, reach);
    func_0038CE20(&reach_end, &reach_end, reach);
    vec_add_ab(&reach_end, &joint_matrix.r[3], &reach_end);
    start = &joint_matrix.r[3];
    damage_flags = func_L03_0032DBC0(moby);
    return func_L03_00433C70(moby, start, &reach_end, damage_flags, (f32)pvars->b44, full, func_L03_0032DBD0(moby, 5), 1, 0) != 0;
}
/* localdecomp:end func_L03_0039EEE8 */

/* localdecomp:start func_L03_0039F028 */
extern T_0039F028 D_L03_0021F298;
__asm__(".extern D_L03_0021F298, 16");
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(f32 *v, f32 r);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_004739D8(void *, void *, f32, s32, s32, s16, s32);

/* Emits the spray particles from 'src' along 'dir'; 'reach' (0 to 1) sets how many and how far.
   About one frame in 20 also adds a splash particle. */
void func_L03_0039F028(void *moby, void *origin, void *direction, f32 reach) {
    vu0_v4 start;
    vu0_v4 aim;
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 velocity;
    int count;
    vu0_v4 *start_ptr = &start;
    vu0_v4 *aim_ptr = &aim;
    start = *(vu0_v4 *)origin;
    aim = *(vu0_v4 *)direction;
    count = (s32)(reach * 8.0f);
    {
        int j;
        for (j = 0; j < count; j++) {
            f32 dist = func_003824E0(0.0f, reach);
            s32 lifetime;
            f32 size;
            u8 *particle;
            func_0038CE20(&offset, aim_ptr, dist);
            vec_add_ba(&pos, start_ptr, &offset);
            func_003C4C18(&pos.x, dist * 0.19f + 0.01f);
            *(vu0_q *)&velocity = 0;
            velocity.z = dist * 0.120000005f + 0.20000002f;
            lifetime = func_00382498(4, 6);
            size = dist * 294000.0f + 126000.01f;
            particle = func_L01_0046A610(&pos, &velocity, lifetime, 0x7F, 0xFF4040, func_00382468(2) != 0 ? 3 : -3, size, -size / (f32)lifetime, 1.0f, 0.0f, 0.0f);
            if (particle != 0) {
                particle[2] = D_L03_0021F298.p16C[1];
            }
        }
    }
    if (func_00382468(20) == 0) {
        f32 size;
        func_0038CF68(&pos, aim_ptr, func_003824E0(0.060000002f, 0.16000001f));
        func_003C4C18(&pos.x, 0.020000001f);
        size = func_003824E0(21000.0f, 63000.004f);
        func_L01_004739D8(start_ptr, &pos, size, 0x80A02020, 0x20808080, func_00382498(0x21, 0x32), 0);
    }
}
/* localdecomp:end func_L03_0039F028 */

/* localdecomp:start func_L03_0039F2C8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_0039F2C8;
typedef struct { unsigned char pad0[0x2F0]; V4_0039F2C8 pos; unsigned char pad300[4]; float t; unsigned char a; } S_0039F2C8;
typedef struct { float pad[10]; float f28; float pad2c; V4_0039F2C8 pos; } L_0039F2C8;
void func_0038D2D0(void *, float);
void func_003D9740(void *, int, int, int, int, float);

/* Draw callback: draws a ring on the ground under the moby, scrolling its texture each frame;
   opacity follows the 0-15 counter at pvars+0x308. */
void func_L03_0039F2C8(void *moby) {
    S_0039F2C8 *pvars = *(S_0039F2C8 **)((char *)moby + 0x68);
    L_0039F2C8 ring;
    float scroll;
    scroll = pvars->t + 0.096f;
    pvars->t = scroll;
    if (1.0f < scroll) {
        pvars->t = scroll - 1.0f;
    }
    func_0038D2D0(&ring, 0.75f);
    ring.pos = *(V4_0039F2C8 *)((char *)moby + 0x10);
    ring.f28 = -0.85f;
    ring.pos.z += 0.85f;
    func_003D9740(&ring, 0x28, ((int)(pvars->a / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, pvars->t);
}
/* localdecomp:end func_L03_0039F2C8 */

/* localdecomp:start func_L03_0039F3C0 */
/* PAL port of the NTSC-U match src/us/levels/func_L03_0039DBE8.c */

extern void func_L03_0039F960(u8 *);
extern void func_L03_0039FB18(S_0039FB18 *s);
void func_L03_0039FEF0(void *, s32);
void func_L03_003A02B0(void *, f32);
s32 func_L03_003A0398(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_0045A9F0(void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L03_0032D598(void *, void *);
f32 func_L01_0040E570(void *, void *);
f32 func_0038D160(f32, f32);
s32 func_L01_0045AA10(void *, f32);
void func_L03_0032DA08(void *);
s32 func_L03_0032D8C0(void *);
s32 func_L03_0032DB58(void *);
s32 func_L01_0044E1B8(void *, f32);
void func_L01_0044E468(void *, s32);
s32 func_L01_0045A748(void *, void *);
void func_L01_0044E740(void *);
extern s32 func_00382468(s32);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);

/* Update for an enemy that lunges. Fades in, closes on the target, waits for its turn to attack,
   winds up, dashes forward and recovers. */
void func_L03_0039F3C0(S_0039F3C0 *moby) {
    P_0039F3C0 *pvars;
    s32 walk_flags;
    s32 w;
    s32 n;
    s32 m;
    func_L03_0039F960(moby);
    func_L03_0039FB18(moby);
    pvars = moby->p;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            pvars->fade_step = 1.0f / pvars->fade_frames;
        }
        moby->alpha = (1.0f - pvars->fade_step * pvars->fade_frames) * 128.0f;
        if (func_0038CB00(&pvars->fade_frames)) {
            moby->alpha = 0x80;
            func_L03_0039FEF0(moby, 3);
        }
        if (pvars->weapon != 0) {
            pvars->weapon->alpha = moby->alpha;
        }
        break;
    case 3:
        func_L01_0045A9F0(moby);
        func_L03_0039FEF0(moby, 5);
    case 4:
        if ((func_L01_00454370(moby, pvars->a70) & 2) == 0) {
            break;
        }
        goto L884;
    case 5:
        func_L01_0045A9F0(moby);
        if (pvars->target_status == 1) {
            if (func_L03_0032D598(pvars->squad_moby, moby)) {
                if (func_L01_0040E570(&moby->x, &pvars->target_x) < 36.0f) {
                    goto L650;
                }
                goto L660;
            }
            goto L6C8;
        }
        break;
    case 6:
        func_L01_0045AA10(moby, func_0038D160(pvars->target_x - moby->x, pvars->target_y - moby->y));
        if (moby->anim_flags & 2) {
            func_L03_0039FEF0(moby, 7);
        }
        break;
    case 7:
        func_L03_003A02B0(moby, 2.0f);
        if (pvars->target_status == 1) {
            if (func_L03_0032D598(pvars->squad_moby, moby)) {
                if (!(func_L01_0040E570(&moby->x, &pvars->target_x) < 6.25f)) {
                    break;
                }
            }
        }
        func_L03_0039FEF0(moby, 8);
        break;
    case 8:
        if (!(moby->anim_flags & 2)) {
            break;
        }
        if (pvars->target_status != 1) {
            goto L884;
        }
        if (func_L03_0032D598(pvars->squad_moby, moby)) {
            if (!(func_L01_0040E570(&moby->x, &pvars->target_x) < 36.0f)) {
                goto L660;
            }
            pvars->wait_frames = 0;
L650:
            func_L03_0039FEF0(moby, 9);
            break;
L660:
            func_L03_0039FEF0(moby, 6);
            break;
        }
        goto L6C8;
    case 9:
        func_L03_003A02B0(moby, 3.5f);
        if (pvars->target_status != 1) {
            pvars->move_flags &= ~0x10;
            func_L03_0032DA08(moby);
            goto L884;
        }
        if (func_L03_0032D598(pvars->squad_moby, moby) == 0) {
            func_L03_0032DA08(moby);
L6C8:
            func_L03_0039FEF0(moby, 14);
            break;
        }
        if (func_0038CB00(&pvars->wait_frames)) {
            if (pvars->queue_place == -1) {
                pvars->queue_place = func_L03_0032D8C0(moby);
            }
            if (func_L03_0032DB58(moby)) {
                pvars->move_flags &= ~0x10;
                func_L03_0039FEF0(moby, 10);
            }
        }
        break;
    case 10:
        func_L01_0045AA10(moby, func_0038D160(pvars->target_x - moby->x, pvars->target_y - moby->y));
        if (func_L01_0044E1B8(moby, 17.0f)) {
            func_L01_004AAC98(6, 0, moby, 0x197B);
        }
        if (moby->anim_flags & 2) {
            func_L03_0039FEF0(moby, 11);
        }
        break;
    case 11:
        func_L01_0044E468(pvars->a2F0, 0);
        walk_flags = func_L01_0045A748(moby, pvars->a440);
        pvars->facing = func_0038D160(moby->x - pvars->target_x, moby->y - pvars->target_y);
        if (!(walk_flags & 0x80)) {
            if (func_L03_003A0398(moby) == 0) {
                break;
            }
        }
        pvars->move_flags &= ~0x10;
        func_L01_0044E740(pvars->a2F0);
        func_L03_0039FEF0(moby, 12);
        break;
    case 12:
        func_L01_0045A9F0(moby);
        pvars->facing = func_0038D160(moby->x - pvars->target_x, moby->y - pvars->target_y);
        if (moby->anim_flags & 2) {
            pvars->wait_frames = func_00382468(25) + 50;
            func_L03_0032DA08(moby);
            if (pvars->hit_hero) {
                func_L03_0039FEF0(moby, 13);
                break;
            }
L884:
            func_L03_0039FEF0(moby, 5);
        }
        break;
    case 13:
        func_L03_003A02B0(moby, 3.5f);
        if (moby->anim_flags & 2) {
            pvars->move_flags &= ~0x10;
            func_L03_0039FEF0(moby, 5);
        }
        break;
    case 14:
        func_L03_003A02B0(moby, 5.0f);
        if (pvars->target_status != 1) {
            pvars->move_flags &= ~0x10;
            func_L03_0039FEF0(moby, 5);
            break;
        }
        if (func_L03_0032D598(pvars->squad_moby, moby)) {
            pvars->move_flags &= ~0x10;
            func_L03_0039FEF0(moby, 6);
        }
        break;
    }
    func_L01_00451DF8(moby, pvars->a270, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_0039F3C0 */

/* localdecomp:start func_L03_0039F960 */
void func_L03_0039FDE0(void *);
void func_L03_0039FE40(void *);
void func_L01_0045BD78(u8 *a0, f32 a, f32 b, f32 c, f32 d);

/* On the moby's first frame (state 0), fills in the lunger's pvars: walker settings, activate
   and reset callbacks and movement limits. */
void func_L03_0039F960(u8 *moby) {
    u8 *pvars;
    if (moby[0x20] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        pvars[0x80] = 4;
        pvars[0xB8] = 255;
        pvars[0x81] = 9;
        pvars[0xE8] = 5;
        pvars[0x82] = 9;
        pvars[0xEB] = 255;
        pvars[0xE9] = 5;
        *(f32 *)(pvars + 0xAC) = 0.15f;
        pvars[0x86] = 255;
        *(f32 *)(pvars + 0x8C) = 0.3f;
        *(f32 *)(pvars + 0xA0) = 0.5f;
        *(f32 *)(pvars + 0x90) = 0.020000001f;
        *(f32 *)(pvars + 0x94) = 0.010000001f;
        *(f32 *)(pvars + 0x98) = 0.014f;
        *(f32 *)(pvars + 0x9C) = 0.00080000004f;
        *(f32 *)(pvars + 0x118) = 0.25f;
        pvars[0x58] = 20;
        *(f32 *)(pvars + 0xA4) = 0.5f;
        *(f32 *)(pvars + 0x150) = 0.5f;
        pvars[0x5A] = 14;
        pvars[0x39] = 0;
        *(f32 *)(pvars + 0x40) = 1.0f;
        *(f32 *)(pvars + 0x160) = 1.5707964f;
        *(s32 *)(pvars + 0x23C) = 0;
        *(f32 *)(pvars + 0x180) = 0.2443461f;
        *(f32 *)(pvars + 0x154) = 0.5f;
        *(f32 *)(pvars + 0x158) = 0.5f;
        *(f32 *)(pvars + 0x17C) = 0.19600002f;
        *(f32 *)(pvars + 0x15C) = 0.5f;
        *(f32 *)(pvars + 0x184) = 0.5f;
        *(void **)(pvars + 0x254) = func_L03_0039FE40;
        *(void **)(pvars + 0x258) = func_L03_0039FDE0;
        pvars[0x26D] = 2;
        func_L01_0045BD78(moby, 0.0012f, 0.060000002f, 0.0012566372f, 0.06283186f);
        *(s16 *)(pvars + 0x26A) = -1;
        func_L03_0039FDE0(moby);
        *(s32 *)(pvars + 0x450) = 0;
    }
}
/* localdecomp:end func_L03_0039F960 */

/* localdecomp:start func_L03_0039FB18 */
void func_L01_00404808(void *, void *);
s32 func_L01_00452FB0_0039FB18(void *, void *, s32, s32, s32);
void func_L01_0044E740(void *);
void func_L03_0032DA08(void *);
void func_L03_0032DDC8(void *, s32, s32);
void func_L03_0032DF10(void *);
void func_003A52A0(s32, s32, void *);
void func_L03_0032FBC8(void *);
void func_003C2F58(void *, s32, void *);
void func_003C2EC0(void *, s32, void *);
void func_0038D590(void *, void *);
void func_0038CF68(void *, void *, f32);
void func_003C7C38(void *);
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
void func_L01_0044E850(void *, void *, s32, f32, f32);
f32 func_L01_0040E548(void *, void *);
void func_L01_004472C0(void *);
void func_L03_003A04D0(void *);
extern u8 D_L03_001E24C0[];
/* Per-frame housekeeping for the lunger: ground ring, hit reactions (a hit drops its trail and
   place in the attack queue), death, the held weapon, upper-body aim and ground probe. */
void func_L03_0039FB18(S_0039FB18 *moby) {
    P_0039FB18 *pvars;
    char joint_matrix[0x40];
    f32 scale;
    f32 aim_angle;
    pvars = moby->p;
    if (moby->st == 1) return;
    if (pvars->i228 == 1) {
        func_L01_00404808(func_L03_003A04D0, moby);
        if (pvars->b45B < 15) pvars->b45B++;
    } else if (pvars->b45B != 0) {
        func_L01_00404808(func_L03_003A04D0, moby);
        pvars->b45B--;
    }
    if (func_L01_00452FB0_0039FB18(moby, pvars->a70, 0, 0, 0)) {
        func_L01_0044E740(pvars->a2F0);
        func_L03_0032DA08(moby);
        pvars->i188 &= ~0x10;
    }
    if (pvars->f30 <= 0.0f) {
        func_L03_0032DDC8(moby, 7, 1);
        func_L03_0032DF10(moby);
        func_003A52A0(7, 0, moby);
        return;
    }
    if (pvars->b5E != 0 || pvars->b60 != 0 || pvars->b3E == 2) {
        func_L03_0032DF10(moby);
        return;
    }
    func_L03_0032FBC8(moby);
    if (pvars->p450 != 0) {
        scale = 1.0f;
        func_003C2F58(moby, 0, pvars->p450 + 0x10);
        func_003C2EC0(moby, 0, joint_matrix);
        func_0038D590(pvars->p450 + 0xC0, joint_matrix);
        func_0038CF68(pvars->p450 + 0xC0, pvars->p450 + 0xC0, scale);
        func_0038CF68(pvars->p450 + 0xD0, pvars->p450 + 0xD0, scale);
        func_0038CF68(pvars->p450 + 0xE0, pvars->p450 + 0xE0, scale);
        func_003C7C38(pvars->p450);
    }
    if (moby->st >= 6) {
        aim_angle = func_0038DB00(func_0038D160(pvars->f130 - moby->x, pvars->f134 - moby->y), moby->fF8);
        pvars->f2D8 = aim_angle;
        if (aim_angle > 1.04719758f) pvars->f2D8 = 1.04719758f; else if (aim_angle < -1.04719758f) pvars->f2D8 = -1.04719758f;
    }
    func_L01_0044E850(moby, pvars->a270, 1, 0.0432000011f, 0.432000041f);
    if (moby->f31 != 0) {
        if (func_L01_0040E548(D_L03_001E24C0, &moby->x) < 576.0f) {
            func_L01_004472C0(moby);
            moby->b6F = 22;
        }
    }
}
/* localdecomp:end func_L03_0039FB18 */

/* localdecomp:start func_L03_0039FDE0 */
void func_003C2880(s32);
void func_L01_0044E740(void *);
void func_L03_0032FD50(void *);
void func_L03_0039FEF0(void *, s32);

/* Reset callback for the lunger: removes its weapon moby, clears the dash trail, resets the
   shared enemy state and goes to state 1. */
void func_L03_0039FDE0(void *moby) {
    s32 weapon;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = *(s32 *)((u8 *)pvars + 0x450);
    if (weapon != 0) {
        func_003C2880(weapon);
        *(s32 *)((u8 *)pvars + 0x450) = 0;
    }
    func_L01_0044E740(pvars + 0x2F0);
    func_L03_0032FD50(moby);
    func_L03_0039FEF0(moby, 1);
}
/* localdecomp:end func_L03_0039FDE0 */

/* localdecomp:start func_L03_0039FE40 */
void *func_003C24B0(s32, s32);
void func_003C7C38(void *);
void func_L01_0044A7D0(u8 *);
s32 func_L01_004AAC98(s32, s32, s32, s32);
void func_L03_0032FE10(void *);
void func_L03_0039FEF0(void *, s32);

/* Activate callback for the lunger: spawns its weapon (class 0x18FE) as an attached moby, plays
   a spawn sound and goes to state 2 (fade in). */
void func_L03_0039FE40(void *moby) {
    void *pvars;
    void *weapon;
    void *weapon_moby;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = func_003C24B0(0x18FE, 0x80);
    *(void **)((u8 *)pvars + 0x450) = weapon;
    if (weapon != 0) {
        *(u16 *)((u8 *)weapon + 0x34) = (u16) ((*(u16 *)((u8 *)weapon + 0x34)) | 0x100);
        *(u16 *)((u8 *)((*(void **)((u8 *)pvars + 0x450))) + 0x32) = (u16) (*(u16 *)((u8 *)moby + 0x32));
        *(u8 *)((u8 *)((*(void **)((u8 *)pvars + 0x450))) + 0x31) = (u8) (*(u8 *)((u8 *)moby + 0x31));
        *(s8 *)((u8 *)((*(void **)((u8 *)pvars + 0x450))) + 0x30) = 0;
        weapon_moby = *(void **)((u8 *)pvars + 0x450);
        *(void **)((u8 *)pvars + 0x240) = weapon_moby;
        func_L01_0044A7D0(weapon_moby);
        func_003C7C38((*(void **)((u8 *)pvars + 0x450)));
    }
    func_L01_004AAC98(4, 4, moby, 0x197B);
    func_L03_0032FE10(moby);
    func_L03_0039FEF0(moby, 2);
}
/* localdecomp:end func_L03_0039FE40 */
