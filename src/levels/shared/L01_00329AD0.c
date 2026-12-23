#include "common.h"

typedef struct {
    int w[4];
    char pad10[0x21 - 0x10];
    unsigned char b33;
    char pad22[0xA0 - 0x22];
    unsigned char b160[4];
    int w164;
} Sub;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    char pad31[0x34 - 0x31];
    unsigned short h52;
    char pad36[0x68 - 0x36];
    Sub *p104;
} Obj_00329E70;
typedef int s128_329AA8 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00329AD0 */
#include "vu0.h"
extern u8 D_L01_001EAA40[];
typedef struct {
    vu0_v4 velocity;
    f32 pitch, yaw;
    s16 timer, duration, scale, alpha;
    s32 colors[4];
    s32 kind, collide, texture;
    s16 a, b;
} Vars_00329AD0;
/* Updates a piece of debris: tumbles and moves it, optionally bouncing off the world at 0.76 of
   its speed, applies a pull scaled from its pvars, sheds particles and shrinks it over the last
   quarter of its life. */
void func_L01_00329AD0(u8 *moby) {
    extern f32 func_0038DAB8(f32, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_L01_0040E790(void *, void *, void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00451388_00329AD0(void *, void *, void *, f32);
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
    extern void func_003C2880(void *);
    extern s32 func_0038CB00(void *);
    Vars_00329AD0 *debris = *(Vars_00329AD0 **)(moby + 0x68);
    vu0_v4 scratch;
    s32 fade_frames;
    s32 i;
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), debris->pitch);
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), debris->yaw);
    if (debris->collide) {
        *(vu0_q *)&scratch = *(vu0_q *)(moby + 0x10);
        vec_add_ab(moby + 0x10, moby + 0x10, debris);
        if (func_003D3CB0(&scratch, moby + 0x10, 16, moby, 0)) {
            f32 speed;
            func_L01_0040E790(debris, debris, D_L01_001EAA40);
            speed = func_0038CEA8(debris);
            func_0038CF68(debris, debris, speed * 0.76f);
        }
    } else {
        vec_add_ab(moby + 0x10, moby + 0x10, debris);
    }
    func_L01_00451388_00329AD0(moby, debris, debris, (f32)debris->alpha * 0.0078125f * 0.0004000000189989805f);
    if (debris->kind == 1) {
        if (func_00382468(2)) {
            vu0_v4 random = {0};
            random.x = func_003824E0(-1.0f, 1.0f);
            random.y = func_003824E0(-1.0f, 1.0f);
            random.z = func_003824E0(-1.0f, 1.0f);
            *(vu0_q *)&scratch = *(vu0_q *)&random;
            func_0038CF68(&scratch, &scratch, 0.020000001415610313f);
            func_L01_004637C8(moby + 0x10, &scratch, debris->colors[func_00382468(4)], 0, 0x25, debris->a, debris->b, debris->texture);
        }
    }
    if (debris->kind == 4 || debris->kind == 2) {
        for (i = 0; i < 3; i++) {
            vu0_v4 random = {0};
            random.x = func_003824E0(-1.0f, 1.0f);
            random.y = func_003824E0(-1.0f, 1.0f);
            random.z = func_003824E0(-1.0f, 1.0f);
            *(vu0_q *)&scratch = *(vu0_q *)&random;
            func_0038CF68(&scratch, &scratch, 0.020000001415610313f);
            func_L01_004637C8(moby + 0x10, &scratch, debris->colors[func_00382468(4)], 0, 0x25, debris->a, debris->b, debris->texture);
        }
    }
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        func_003C2880(moby);
        return;
    }
    fade_frames = debris->duration / 4;
    if (debris->timer < fade_frames)
        *(f32 *)(moby + 0x2C) = (f32)debris->scale * 0.0078125f * (f32)debris->timer / (f32)fade_frames;
    if (func_0038CB00(&debris->timer)) func_003C2880(moby);
}
/* localdecomp:end func_L01_00329AD0 */

/* localdecomp:start func_L01_00329E70 */
extern void func_L01_004450F0(void *, s32, s32);



/* On the first frame, gathers the indices of the up to four used target slots into a compact
   list, sets the byte at +0x30 to 255 and mode flag 2 and moves to state 1. */
void func_L01_00329E70(Obj_00329E70 *moby) {
    Sub *pvars;
    int i, used;

    if (moby->b32 == 0) {
        pvars = moby->p104;
        if (pvars->b33 != 0) {
            used = 0;
            for (i = 0; i < 4; i++) {
                if (pvars->w[i] != -1) {
                    pvars->b160[used] = i;
                    used++;
                }
            }
            pvars->w164 = 0;
        }
        moby->b48 = 255;
        moby->h52 |= 2;
        ((void (*)(Obj_00329E70 *, int, int))func_L01_004450F0)(moby, 1, -1);
    }
}
/* localdecomp:end func_L01_00329E70 */

/* localdecomp:start func_L01_00329F00 */
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0100;
extern void func_L01_003362B0(u8 *a0, s32 a1);
extern void func_L01_00335F28(u8 *a0, s32 a1);
/* Runs the steps of a scripted action node: for each of its 24 non-zero step bytes, either
   chains to another node (in turn, stored, or after moving a moby to a cuboid), ends the script,
   or hands the runner the step as its next action and returns. */
void func_L01_00329F00(u8 *node, u8 *runner) {
    u8 *node_pvars;
    u8 *runner_pvars;
    s8 *targets;
    u8 *step;
    u8 *cuboid;
    u8 *moved;
    s32 step_index;
    s32 value;

    node_pvars = *(u8 **)(node + 104);
    runner_pvars = *(u8 **)(runner + 104);
    targets = (s8 *)(node_pvars + 160);
    for (step_index = 0, step = node_pvars + 16; step_index < 24; step_index++, step++) {
        if (*step == 0) {
            continue;
        }
        if (step_index == 17) {
            value = *(s32 *)(node_pvars + 164);
            if (value >= 4 || targets[value] == -1) {
                *(s32 *)(node_pvars + 164) = 0;
            }
            if (*(s32 *)(node_pvars + 164) != -1) {
                func_L01_00329F00(D_L01_001E001C + (((s32 *)node_pvars)[targets[*(s32 *)(node_pvars + 164)]] << 8), runner);
                *(s32 *)(node_pvars + 164) += 1;
            }
        } else if (step_index == 18) {
            if (*(s32 *)(runner_pvars + 76) != -1) {
                func_L01_00329F00(D_L01_001E001C + (*(s32 *)(runner_pvars + 76) << 8), runner);
            }
        } else if (step_index == 19) {
            func_L01_003362B0(runner, 0);
            return;
        } else if (step_index == 21) {
            value = *(s32 *)(node_pvars + 100);
            if (value != -1) {
                cuboid = D_L01_001E0100 + (value << 7);
                moved = D_L01_001E001C + (*(s32 *)(runner_pvars + 80) << 8);
                *(s128_329AA8 *)(moved + 16) = *(s128_329AA8 *)(cuboid + 48);
                *(s128_329AA8 *)(moved + 240) = *(s128_329AA8 *)(cuboid + 112);
            }
            func_L01_00329F00(D_L01_001E001C + (*(s32 *)node_pvars << 8), runner);
        } else {
            *(s32 *)(runner_pvars + 76) = (*(u8 **)(runner + 184) - D_L01_001E001C) >> 8;
            *(u8 **)(runner + 184) = node;
            func_L01_00335F28(runner, step_index);
            return;
        }
    }
}
/* localdecomp:end func_L01_00329F00 */

/* localdecomp:start func_L01_0032A0C8 */
/* The integer abs is the game's abs_asm (include/vu0.h): retail runs it on a value it has just
   tested, which the compiler would fold away. */
#include "vu0.h"
extern u8 *D_L01_001E001C;

/* If the node's signed link byte at slot link_slot is positive, runs the linked node it numbers
   (1-based) on the runner. */
void func_L01_0032A0C8(void *node, u8 *runner, s32 link_slot) {
    u8 *pvars = *(u8 **)((u8 *)node + 0x68);
    s32 link = *(s8 *)(pvars + link_slot + 0x30);

    if (link > 0) {
        link = abs_asm(link);
        func_L01_00329F00(D_L01_001E001C + (*(s32 *)(pvars + link * 4 - 4) << 8), runner);
    }
}
/* localdecomp:end func_L01_0032A0C8 */

/* localdecomp:start func_L01_0032A118 */
/* The integer abs is the game's abs_asm (include/vu0.h): retail runs it on a value it has just
   tested, which the compiler would fold away. */
#include "vu0.h"
extern u8 *D_L01_001E001C;

/* If the node's signed link byte at slot link_slot is negative, runs the linked node it numbers
   (1-based) on the runner. */
void func_L01_0032A118(void *node, u8 *runner, s32 link_slot) {
    u8 *pvars = *(u8 **)((u8 *)node + 0x68);
    s32 link = *(s8 *)(pvars + link_slot + 0x30);

    if (link < 0) {
        link = abs_asm(link);
        func_L01_00329F00(D_L01_001E001C + (*(s32 *)(pvars + link * 4 - 4) << 8), runner);
    }
}
/* localdecomp:end func_L01_0032A118 */

/* localdecomp:start func_L01_0032A168 */
extern s32 D_001D545C;
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 b8;
    s8 c9;
    u8 ba;
    s8 cb;
    s8 cc;
    u8 bd;
    u8 pe;
    u8 bf;
    s32 w10;
    s32 w14;
    u8 p18[8];
    s32 w20[4];
    s32 w30;
    s32 w34;
    s8 c38;
    u8 b39;
    u8 b3a;
    u8 b3b;
} V_32A168;

typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x47];
    V_32A168 *vars;
    u8 p6c[0x28];
    u8 b94;
    u8 p95[0x1B];
    u8 bb0;
    u8 pb1[0xB];
    u8 bbc;
} O_32A168;

typedef struct {
    u8 p0[0x80];
    f32 x80;
    f32 y84;
    f32 z88;
    u8 p8c[0xC];
    f32 f98;
    u8 p9c[0x25C4 - 0x9C];
    s32 w25C4;
    u8 p25C8[0x2850 - 0x25C8];
    s32 w2850;
} H_32A168;

typedef struct {
    u8 p0[0x26];
    s16 h26;
    u8 p28[0x48];
    vu0_q q70;
} G_32A168;

typedef struct {
    u8 p0[0x24];
    void (*f24)(s32, s32);
    u8 p28[0x1C];
    void (*f44)(s32);
} Vt_32A168;

typedef struct {
    u8 p0[0x30];
    u8 b30;
    u8 p31[3];
    u16 h34;
    u8 p36[0x2E];
    void (*f64)(u8 *);
} E_32A168;

extern u8 D_001D5530[8];
__asm__(".extern D_001D5530, 16");
extern u8 D_001BBC40[][16];
extern u8 *D_001D52FC;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001DFB94;
extern s32 D_L01_001E1880;
extern s32 D_L01_001DFC28;
extern f32 D_L01_001DF950;
extern s32 D_L01_001E6DB0[];
extern s32 D_L01_001D6694;
extern s32 D_L01_001D6690;
extern s32 D_L01_002D15F0[];
extern u8 D_00142CAD[];
extern u8 D_0014275D[];
extern u8 D_0014275C[];
extern u8 D_00142CA0[];
extern u8 D_00142CBE[];
extern u8 D_00142D62[];
extern u8 D_001426E0[];
extern u8 D_001BBDA2;
extern u8 D_L01_001DFE82;
extern u32 D_00142BA0[];
extern u8 D_L01_001EA7C0[];
extern s32 D_L01_001F3F40[];
extern s16 **D_L01_002AF350[];
extern H_32A168 D_001A4BE0;
extern G_32A168 D_0016C580;
extern u8 D_001A4C60[];

extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern void func_003C2880(void *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern void func_L01_004BA7B8(void);
extern s32 func_L01_004BA800(void);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_0044CCC8(s32);
extern void func_0039EF28(void);
extern void func_L01_0044FC48(s32, s32);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern void func_00392DF0(s32, s32);
extern void func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_0039EC28(s32, s32);
extern void func_L01_0042B068(s32, s32);
extern Vt_32A168 *func_L01_0043B548(s32, s32);
extern void func_L01_00419188(s32);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_00511A40(void *, s32, f32);

/* Update of what is probably a cutscene trigger moby: waits until triggered and allowed, loads
   its scenes, starts them behind a screen fade and, once they end, gives its rewards (items,
   flags, triggered mobys, level change or hero move) and removes itself. */
void func_L01_0032A168(O_32A168 *moby) {
    V_32A168 *pvars;
    s32 i;
    s32 j;
    s32 scene_id;
    s32 granted;
    s32 nothing_to_play;
    s32 granted_early;
    s16 **tbl;
    s16 *p;
    u8 *hero;
    E_32A168 *woken;
    vu0_v4 vector;
    Vt_32A168 *vt;
    s32 c;
    u32 request;

    pvars = moby->vars;
    if (D_001D545C == 0x11 && moby->b20 == 0 && pvars->w10 != 0 && (D_001BBC40[D_001D545C][moby->bb0] & 0x80)) {
        for (i = 0; i < 4; i++) {
            if (pvars->w20[i] >= 0) {
                func_L01_00456230(D_L01_001E001C + (pvars->w20[i] << 8), 1);
            }
        }
        func_003C2880(moby);
        return;
    }
    if (D_L01_001DFB40 <= 0) {
        return;
    }
    switch (moby->b20) {
    case 0:
        if (pvars->c9 != -1 && D_001D5530[pvars->c9] != 0) {
            func_003C2880(moby);
            return;
        }
        if (moby->bb0 != 0xFF && (D_001BBC40[D_001D545C][moby->bb0] & 0x80)) {
            func_003C2880(moby);
            return;
        }
        func_L01_004450F0(moby, 1, -1);
    case 1:
        if (pvars->ba == 0 && func_L01_00456250(moby) == 0 && moby->bbc == 0) {
            return;
        }
        pvars->ba = 1;
        func_L01_004450F0(moby, 2, -1);
    case 2:
        if (pvars->w14 != 0) {
            if (D_00142CAD[0] == 0) {
                return;
            }
            if (D_0014275D[0] == 0) {
                return;
            }
            if (D_001D545C == 0xD) {
                if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) == 0) {
                    return;
                }
                if (D_L01_002D15F0[0] == 0xC) {
                    return;
                }
            }
        }
        if (D_001D545C == 4 && D_L01_001D6694 == 6) {
            return;
        }
        if (pvars->ba == 0) {
            func_L01_004450F0(moby, 1, -1);
            return;
        }
        if (D_001A4BE0.w25C4 == 0x1C) {
            return;
        }
        if (D_001A4BE0.w25C4 == 0x31) {
            return;
        }
        if (D_001A4BE0.w2850 <= 0) {
            return;
        }
        if (D_L01_001D6694 != 0) {
            return;
        }
        if (pvars->w0 != -1 && func_00382380(&D_001A4BE0.x80, pvars->w0, 0) == 0) {
            return;
        }
        nothing_to_play = 1;
        D_L01_001E1880 = D_L01_001DFB94;
        scene_id = -1;
        if (D_L01_002AF350[D_001D545C] != 0 && D_L01_002AF350[D_001D545C][pvars->b8] != 0) {
            for (j = 0; D_L01_002AF350[D_001D545C][pvars->b8][j] != -1; j++) {
                scene_id = D_L01_002AF350[D_001D545C][pvars->b8][j];
                if (pvars->bd == 0 && (pvars->w34 == -1 || (D_001BBC40[D_001D545C][pvars->w34] & 0x80)) &&
                    (D_00142BA0[(u32)scene_id >> 2] & (1 << (scene_id & 0x1F)))) {
                    continue;
                }
                if (func_00392B20(D_L01_001EA7C0, scene_id) == 0 && j == 0) {
                    return;
                }
                nothing_to_play = 0;
            }
        }
        if (nothing_to_play != 0) {
            pvars->bf = 0;
            func_L01_004450F0(moby, 4, -1);
            return;
        }
        pvars->bf = 1;
        func_00392C78(D_L01_001EA7C0);
        if (D_L01_001DFB40 < 5 || D_L01_001DF950 >= 0.83f) {
            D_L01_001DF950 = 1.5f;
            func_L01_004BA7B8();
        }
        func_L01_004450F0(moby, 3, -1);
        break;
    case 3:
        if (D_001D545C == 3 && pvars->b8 == 0) {
            D_L01_001DFB94 = 0;
        }
        if (D_001D545C == 0xA && (u32)(D_L01_001E6DB0[0] - 5) < 2) {
            D_L01_001DFB94 = 0;
        }
        if (D_L01_001D6694 != 2) {
            if (D_L01_001DFB40 < 300 && D_L01_001DF950 > 0.7f) {
                D_L01_001DF950 = 1.5f;
            }
            if (pvars->w14 != 0 && D_001D545C == 0xD && D_L01_001D6690 != 6 && D_L01_001D6694 != 6) {
                vector.x = 260.53f;
                vector.y = 268.38f;
                vector.z = 100.0f;
                D_L01_001DFC28 = 1;
                D_0016C580.h26 = 1;
                D_0016C580.q70 = *(vu0_q *)&vector;
            }
        }
        if (func_L01_004BA800() == 0) {
            if (pvars->w4 != -1) {
                func_L01_004F50C8(D_L01_001E0100 + (pvars->w4 << 7) + 0x30, D_L01_001E0100 + (pvars->w4 << 7) + 0x70, 0, 1);
            }
            func_L01_004450F0(moby, 4, -1);
        }
        if (D_001D545C != 0 || pvars->c9 == -1 || func_L01_004BA800() != 0) {
            goto chk;
        }
        granted_early = 0;
        if (pvars->c9 != -1) {
            func_L01_0044CCC8(pvars->c9);
            func_0039EF28();
            if (pvars->c9 != 0x18) {
                func_L01_0044FC48(pvars->c9, 0);
            }
            granted_early = 1;
        }
        if (moby->bb0 != 0xFF && (D_001BBC40[D_001D545C][moby->bb0] & 0x80) == 0) {
            func_L01_0043B510(moby->bb0);
            granted_early = 1;
        }
        if (pvars->cb != 0) {
            if (*(u32 *)((u8 *)pvars + 0xC) & 0xFFFF0000) {
                if (pvars->w4 != -1) {
                    func_L01_004A3610(D_L01_001E0100 + (pvars->w4 << 7) + 0x30, D_L01_001E0100 + (pvars->w4 << 7) + 0x70);
                } else {
                    func_L01_004A3610((u8 *)moby + 0x10, (u8 *)moby + 0xF0);
                }
            }
        }
        if (pvars->cc != -1) {
            if (pvars->b39 == 0) {
                func_00392DF0(pvars->cc, 1);
            } else {
                D_L01_001D6694 = 3;
                D_L01_001D6690 = -2;
                func_003A0EC0(6, 2, 1, pvars->cc, 0);
            }
        } else if (granted_early != 0 || pvars->bf != 0) {
            func_0039EC28(0, -1);
        }
    chk:
        if (moby->b20 != 4) {
            break;
        }
    case 4:
        D_L01_001DFB94 = D_L01_001E1880;
        granted = 0;
        if (pvars->c9 != -1) {
            func_L01_0044CCC8(pvars->c9);
            func_0039EF28();
            func_L01_0044FC48(pvars->c9, 0);
            if (pvars->c38 != -1) {
                func_L01_0044CCC8(pvars->c38);
                func_0039EF28();
                func_L01_0044FC48(pvars->c38, 1);
            }
            granted = 1;
        }
        if (moby->bb0 != 0xFF && (D_001BBC40[D_001D545C][moby->bb0] & 0x80) == 0) {
            func_L01_0043B510(moby->bb0);
            granted = 1;
        }
        if (pvars->w10 != 0) {
            if (D_001D545C == 0x13) {
                D_001426E0[0x82] |= 1;
                func_0039EF28();
            } else if (D_001D545C == 0x11) {
                if (D_00142CA0[0x22] == 0) {
                    D_00142CA0[0x22] = 1;
                    D_00142D62[0] = 1;
                    func_0039EF28();
                    func_L01_00452560(0, 0xF, 0x14EB, 0x96, 0, 0, 0);
                }
            } else if (D_001D545C == 7) {
                if (D_00142CBE[0] == 0) {
                    func_L01_00419188(0x1E);
                    func_L01_00452560(0, 0xF, 0xAF0, 0x96, 0, 0, 0);
                }
            } else {
                D_0014275C[0] = 1;
            }
            granted = 1;
        }
        if (pvars->cb > 0 && (*(u32 *)((u8 *)pvars + 0xC) & 0xFFFF0000)) {
            if (pvars->w4 != -1) {
                func_L01_004A3610(D_L01_001E0100 + (pvars->w4 << 7) + 0x30, D_L01_001E0100 + (pvars->w4 << 7) + 0x70);
            } else {
                func_L01_004A3610(D_001A4C60, D_001A4C60 + 0x10);
            }
        }
        for (i = 0; i < 4; i++) {
            if (pvars->w20[i] >= 0) {
                func_L01_00456230(D_L01_001E001C + (pvars->w20[i] << 8), 1);
            }
        }
        if (D_001D545C == 0x16) {
            if (pvars->w20[0] >= 0) {
                vt = func_L01_0043B548(0x19E1, 0x6C);
                vt->f24(0, 0);
                vt->f44(1);
                D_001BBC40[0x16][2] = 0x80;
                D_L01_001DFE82 = 0x80;
                request = ((D_001D545C & 0x1F) << 11) | 0x64;
                D_001426E0[0x72] = request;
                D_001426E0[0x71] = request >> 8;
            }
        }
        if (pvars->cc != -1) {
            if (D_001D545C == 0xA && pvars->b8 == 0) {
                func_L01_0042B068(1, 0);
            } else if (pvars->cc == D_001D545C) {
                if (D_L01_001F3F40[3] > 0) {
                    func_L01_0042B068(1 - D_L01_001F3F40[0], 0);
                } else {
                    goto lab_a40;
                }
            } else {
            lab_a40:
                if (pvars->b39 == 0) {
                    func_00392DF0(pvars->cc, 1);
                } else {
                    D_L01_001D6694 = 3;
                    D_L01_001D6690 = -2;
                    func_003A0EC0(6, 2, 1, pvars->cc, 0);
                }
            }
        } else if (granted != 0 || pvars->bf != 0) {
            if (pvars->cb != pvars->cc) {
                func_0039EC28(0, -1);
            }
        }
        if (pvars->w30 != -1) {
            woken = (E_32A168 *)(D_L01_001E001C + (pvars->w30 << 8));
            func_L01_00456230(woken, 1);
            woken->h34 &= ~2;
            woken->b30 = 0xFF;
            woken->f64((u8 *)woken);
        }
        if (pvars->b3a != 0) {
            func_0038CE20(&vector, &D_001A4BE0, 3.0f);
            vec_add_ab(&vector, &vector, &D_001A4BE0.x80);
            vector.z += 0.5f;
            vector.z = func_003C3D30(&vector, 0, 0, 0.5f);
            if (fabs_asm(D_001A4BE0.z88 - vector.z) > 0.3f) {
                return;
            }
            func_L01_00511A40(&vector, 1, D_001A4BE0.f98);
        }
        if (pvars->b3b != 0 && moby->b94 == 3) {
            func_003A0EC0(5, 1, 6, 0, 0);
        }
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L01_0032A168 */

/* localdecomp:start func_L01_0032AD70 */
extern s32 D_001D545C;
extern s16 **D_L01_002AF350[];

/* Returns the first id of the moby's scene list for the current level, or 0 without one. */
s32 func_L01_0032AD70(u8 *moby) {
    s16 **level_lists = D_L01_002AF350[D_001D545C];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *list;

    if (level_lists != 0) {
        list = level_lists[pvars[8]];
        if (list != 0) {
            return *list;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0032AD70 */

/* localdecomp:start func_L01_0032ADC0 */
extern u8 D_L01_001DCE18;
__asm__(".extern D_L01_001DCE18, 4");

/* For a1 of 0, stores 4 through size and returns D_L01_001DCE18; otherwise returns 0. */
u8 *func_L01_0032ADC0(s32 a0, s32 a1, s32 *size) {
    if (a1 == 0) {
        *size = 4;
        return &D_L01_001DCE18;
    }
    return 0;
}
/* localdecomp:end func_L01_0032ADC0 */

LINKER_REMNANT("asm/levels", func_L01_0032ADE0);

/* localdecomp:start func_L01_0032ADE8 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_0032ADE8(void) {
}
/* localdecomp:end func_L01_0032ADE8 */
