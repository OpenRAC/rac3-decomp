#include "common.h"

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} S_Sub_003BC958;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    S_Sub_003BC958 *f68;
} S_Obj_003BC958;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x44];
    s32 f6C;
    s16 f70;
    u8 pad2[4];
    s16 f76;
    u8 pad3[0x1C];
    s32 f94;
    s16 f98;
    u8 pad4[4];
    s16 f9E;
} S_1CCFD0_003BC958;

/* localdecomp:start func_L35_003BC958 */
extern S_1CCFD0_003BC958 D_001CCFD0;
extern void func_L35_003BC9F0(void *);
extern void func_L35_003BCA28(S_Obj_003BC958 *);
extern void func_L35_003BCAB8(void *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Update of the level's line announcer (probably voice-over): initializes it, plays the next due
   line when nothing else is playing, and drops its own line when it has to. */
void func_L35_003BC958(S_Obj_003BC958 *moby) {
    S_Sub_003BC958 *pvars = moby->f68;

    if (moby->f20 == 0) {
        func_L35_003BC9F0(moby);
        func_L01_004450F0((u8 *)moby, 1, -1);
    }
    if (D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0 && pvars->f84 == 0) {
        func_L35_003BCAB8(moby);
    }
    func_L35_003BCA28(moby);
}
/* localdecomp:end func_L35_003BC958 */

/* localdecomp:start func_L35_003BC9F0 */
typedef struct {
    u8 pad0[0x60];
    s32 f60; s32 f64; s32 f68; s32 f6C; s32 f70; s32 f74; s32 f78; s32 f7C; s32 f80; s32 f84;
} S_L35_9F0;

/* Initializes the announcer: clears its progress and once-only trigger flags. */
void func_L35_003BC9F0(void *moby) {
    S_L35_9F0 *pvars = (S_L35_9F0 *)((S_Obj_003BC958 *)moby)->f68;

    *((u8 *)moby + 0x30) = 0xFF;
    pvars->f60 = 0;
    pvars->f64 = 0;
    pvars->f68 = 0;
    pvars->f6C = 0;
    pvars->f70 = 0;
    pvars->f74 = 0;
    pvars->f78 = 0;
    pvars->f7C = 0;
    pvars->f80 = 0;
    pvars->f84 = 0;
}
/* localdecomp:end func_L35_003BC9F0 */

/* localdecomp:start func_L35_003BCA28 */
extern S_1CCFD0_003BC958 D_001CCFD0;
extern s32 func_003A1798(void);

/* Clears the announcer's pending flag when the line state at D_001CCFD0 shows a line numbered
   7000 or more, or cancels the line through func_003A1798 in one particular state of it. */
void func_L35_003BCA28(S_Obj_003BC958 *moby)
{
    S_Sub_003BC958 *pvars = moby->f68;

    if (D_001CCFD0.f70 >= 0x1B58) {
        if (pvars->f84 != 0) {
            pvars->f84 = 0;
            D_001CCFD0.f24 = -1;
        }
    }
    if (D_001CCFD0.f76 == 0 && D_001CCFD0.f9E == 3 && D_001CCFD0.f98 < 0x1B58) {
        func_003A1798();
        pvars->f84 = 0;
    }
}
/* localdecomp:end func_L35_003BCA28 */

/* localdecomp:start func_L35_003BCAB8 */
typedef struct {
    u8 pad0[0x48];
    f32 f48;
} S_Inner_003BCAB8;
typedef struct {
    u8 pad0[0x68];
    S_Inner_003BCAB8 *f68;
    u8 pad1[0x100 - 0x6C];
} S_Moby_003BCAB8;
typedef struct {
    s32 snd[16];
    s32 key40;
    s32 key44;
    s32 key48;
    s32 key4C;
    s32 key50;
    s32 key54;
    s32 key58;
    s32 key5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
} S_Sub_003BCAB8;
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad1[0x1B04 - 0x90];
    s32 f1B04;
    u8 pad2[0x1B38 - 0x1B08];
    u32 f1B38;
    u8 pad3[0x25C4 - 0x1B3C];
    s32 f25C4;
} S_Hero_003BCAB8;

extern S_Hero_003BCAB8 D_001A4BE0;
extern S_Moby_003BCAB8 *D_L35_001DF89C; __asm__(".extern D_L35_001DF89C, 4");
extern f32 D_L35_001DEAA4; __asm__(".extern D_L35_001DEAA4, 16");
extern s32 func_00382380(void *, s32, s32);
extern void func_003A2B68(int, int);

/* Plays the announcer's next due line: first the five opening lines in order, then lines tied to
   the hero entering cuboids, his state, the hazard reaching him and similar events, each once. */
void func_L35_003BCAB8(void *moby) {
    S_Sub_003BCAB8 *pvars = (S_Sub_003BCAB8 *)((S_Obj_003BC958 *)moby)->f68;
    S_Inner_003BCAB8 *hazard_pvars;

    if (((u8)D_001A4BE0.f1B38 ^ 1) & 1) {
        switch (pvars->f60) {
        case 0:
            func_003A2B68((pvars->snd[0] & 0x3FFF) + 0x7D0, 0);
            break;
        case 1:
            func_003A2B68((pvars->snd[1] & 0x3FFF) + 0x7D0, 0);
            break;
        case 2:
            func_003A2B68((pvars->snd[2] & 0x3FFF) + 0x7D0, 0);
            break;
        case 3:
            func_003A2B68((pvars->snd[3] & 0x3FFF) + 0x7D0, 0);
            break;
        case 4:
            func_003A2B68((pvars->snd[4] & 0x3FFF) + 0x7D0, 0);
            D_001A4BE0.f1B38 |= 1;
            break;
        }
        pvars->f84 = 1;
        pvars->f60++;
    } else if (pvars->f64 == 0 && pvars->key50 != -1 && func_00382380(D_001A4BE0.pos, pvars->key50, 0) != 0) {
        pvars->f64 = 1;
        func_003A2B68((pvars->snd[7] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f68 == 0 && pvars->key54 != -1 && func_00382380(D_001A4BE0.pos, pvars->key54, 0) != 0) {
        pvars->f68 = 1;
        func_003A2B68((pvars->snd[8] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f6C == 0 && pvars->key58 != -1 && func_00382380(D_001A4BE0.pos, pvars->key58, 0) != 0) {
        pvars->f6C = 1;
        func_003A2B68((pvars->snd[9] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f7C == 0 && pvars->key48 != -1 && func_00382380(D_001A4BE0.pos, pvars->key48, 0) != 0) {
        pvars->f7C = 1;
        func_003A2B68((pvars->snd[5] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f80 == 0 && pvars->key4C != -1 && func_00382380(D_001A4BE0.pos, pvars->key4C, 0) != 0) {
        pvars->f80 = 1;
        func_003A2B68((pvars->snd[6] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (!(D_001A4BE0.f1B38 & 4) && pvars->key44 != -1 && func_00382380(D_001A4BE0.pos, pvars->key44, 0) != 0) {
        D_001A4BE0.f1B38 |= 4;
        func_003A2B68((pvars->snd[10] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f70 == 0 && D_001A4BE0.f25C4 == 0xA0) {
        pvars->f70 = 1;
        func_003A2B68((pvars->snd[11] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f74 == 0 && pvars->key40 != -1 && func_00382380(D_001A4BE0.pos, pvars->key40, 0) != 0) {
        pvars->f74 = 1;
        func_003A2B68((pvars->snd[12] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f78 == 0 && pvars->key5C != -1 && (hazard_pvars = D_L35_001DF89C[pvars->key5C].f68) != 0
               && D_001A4BE0.pos[2] + D_L35_001DEAA4 < hazard_pvars->f48) {
        pvars->f78 = 1;
        func_003A2B68((pvars->snd[13] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (!(D_001A4BE0.f1B38 & 2) && D_001A4BE0.f1B04 == 2) {
        D_001A4BE0.f1B38 |= 2;
        func_003A2B68((pvars->snd[14] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    }
}
/* localdecomp:end func_L35_003BCAB8 */
