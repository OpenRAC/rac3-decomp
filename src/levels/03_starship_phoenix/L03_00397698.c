#include "common.h"

/* localdecomp:start func_L03_00397698 */
typedef struct { int f0; char p4[0x14]; int f18; u8 c1c; u8 c1d; u8 c1e; u8 c1f; } S_00397698b;
typedef struct { char p[0x20]; u8 c20; char p21[0x75]; u16 h96; } S_00397698a;
typedef struct { char p[0x1A4]; int f1A4; } S_00397698c;
extern s32 D_001D4CF0; __asm__(".extern D_001D4CF0, 16");
extern s32 D_001D545C_sda_00397698; __asm__(".extern D_001D545C_sda_00397698, 4");
extern s32 D_001D6694_sda_00397698; __asm__(".extern D_001D6694_sda_00397698, 4");
extern s32 D_L03_001D6694; __asm__(".extern D_L03_001D6694, 16");
extern u8 D_001426E8[]; __asm__(".extern D_001426E8, 16");
extern s32 D_001DF4C0_sda; __asm__(".extern D_001DF4C0_sda, 4");
extern s32 D_00142660[]; __asm__(".extern D_00142660, 16");
extern char *D_L03_001DF99C; __asm__(".extern D_L03_001DF99C, 16");
extern s32 D_00142C10[]; __asm__(".extern D_00142C10, 16");
extern s32 D_L03_002D09B0[]; __asm__(".extern D_L03_002D09B0, 16");
extern S_00397698c *D_001D52FC_sda_00397698; __asm__(".extern D_001D52FC_sda_00397698, 4");
extern s32 D_001DE320_sda; __asm__(".extern D_001DE320_sda, 4");
extern s32 D_001DE330_sda; __asm__(".extern D_001DE330_sda, 4");
extern s32 D_001DE2F0_sda; __asm__(".extern D_001DE2F0_sda, 4");
extern u8 D_001DE308_sda; __asm__(".extern D_001DE308_sda, 4");
extern void func_L03_003979F0();
extern int func_L01_004BA800();
extern int func_L03_00397CF8(void *);
extern int func_L03_00397BF0(void *);
extern void func_L03_00397B38(void *);
extern void func_L01_00456230(void *, int);
extern int func_L01_004561B8(void *);
extern void func_L01_003EB438(int, void *, void *, int, int, int);
extern void func_L01_003EB5E0(int, int);
extern s32 func_L01_00452560(int, int, int, int, int, int, int);
extern void func_L01_004450F0(void *, int, int);
extern void func_003A0EC0(int, int, int, int, int);
extern void func_L03_0034B348(int);
extern void func_003A2CD8(void *);
/* Update of the vid-comic console (probably): pays out bolts and first-time rewards after an
   issue, then runs the states for using it, its messages, the issue menu and starting a level. */
void func_L03_00397698(S_00397698a *moby) {
    S_00397698b *pvars = *(S_00397698b **)((char *)moby + 0x68);
    int arg;
    int pending_bolts;
    int mode;
    if (moby->c20 == 0) {
        func_L03_003979F0(moby);
        mode = D_001D6694_sda_00397698;
    } else {
        if ((u32)(D_001D4CF0 - 0x1F) < 5) D_001D4CF0 = D_001D545C_sda_00397698;
        mode = D_L03_001D6694;
    }
    if (mode == 2) return;
    if (func_L01_004BA800() != 0) return;
    switch (moby->c20) {
    case 3:
        if (D_001426E8[0] == 0) return;
        if (D_001DF4C0_sda < 6) return;
        if (func_L01_004BA800() != 0) return;
        if (pvars->c1c != 0) {
            func_L03_00397CF8(moby);
            pvars->c1c = 0;
        }
        pending_bolts = pvars->f18;
        if (pending_bolts != 0) {
            D_00142660[0] += pending_bolts;
            pvars->f18 = 0;
        }
        if (func_L03_00397BF0(moby) == 0) return;
        func_L03_00397B38(moby);
        if (pvars->c1d & 1) {
            func_L01_00456230(D_L03_001DF99C + (pvars->f0 << 8), 1);
            if (D_00142C10[0] & 0x80000) {
                func_L01_004450F0(moby, 6, -1);
                return;
            } else {
                func_L01_004450F0(moby, 1, -1);
                return;
            }
        } else {
            func_L01_004450F0(moby, 6, -1);
            return;
        }
    case 10:
        if (func_L01_004561B8(moby) != 0) func_L01_003EB438(0, &D_001DE320_sda, &D_001DE330_sda, 4, 0, 0);
        moby->h96++;
        if (D_001DE2F0_sda < moby->h96) {
            func_L01_003EB5E0(0, 2);
            func_L01_004450F0(moby, 3, -1);
        }
        return;
    case 6:
        if (pvars->c1e != 0) {
            func_L01_004450F0(moby, 9, -1);
            return;
        } else {
            func_L01_004450F0(moby, 5, -1);
            return;
        }
    case 5:
        func_L01_00452560(0, 1, 0xA22, 1, 0, 0, 0);
        if (D_L03_002D09B0[0] == 1 && (D_001D52FC_sda_00397698->f1A4 & 0x10)) func_L01_004450F0(moby, 7, -1);
        if (func_L03_00397BF0(moby) != 0) return;
        func_L01_004450F0(moby, 3, -1);
        return;
    case 9:
        func_L01_00452560(0, 1, 0xA23, 1, 0, 0, 0);
        if (D_L03_002D09B0[0] == 1 && (D_001D52FC_sda_00397698->f1A4 & 0x10)) func_L01_004450F0(moby, 4, -1);
    case 7:
        if (func_L03_00397BF0(moby) != 0) return;
        func_L01_004450F0(moby, 3, -1);
        return;
    case 4:
        func_003A0EC0(3, 1, 0xF, 0, 0);
        func_L01_004450F0(moby, 3, -1);
        return;
    case 1:
        if ((D_00142C10[0] & 0x80000) == 0) return;
        func_L03_0034B348(D_001DE308_sda);
        func_003A2CD8(D_001D52FC_sda_00397698);
        func_L01_004450F0(moby, 3, -1);
        return;
    case 8:
        if (func_L01_004BA800() != 0) return;
        func_L03_0034B348(pvars->c1f);
        func_L01_004450F0(moby, 3, -1);
        return;
    case 2:
    default:
        return;
    }
}
/* localdecomp:end func_L03_00397698 */

/* localdecomp:start func_L03_003979F0 */
typedef struct { char p0[0x10]; int f10; char p14[4]; int f18; char p1c; } S_003979F0b;
typedef struct { char p[0x20]; u8 c20; } S_003979F0a;
extern void *D_001DE310_sda_003979F0; __asm__(".extern D_001DE310_sda_003979F0, 4");
extern s32 D_001D4CF0_sda; __asm__(".extern D_001D4CF0_sda, 4");
extern s32 D_001D4CF0; __asm__(".extern D_001D4CF0, 16");
extern u8 D_001426E0[];
extern u8 *D_L03_001DFA80; __asm__(".extern D_L03_001DFA80, 16");
extern void func_L03_00397B38(void *);
extern int func_L03_00397CF8(void *);
extern void func_L01_004F50C8(u8 *, u8 *, int, int);
extern void func_0039EC28(int, int);
extern void func_L01_004450F0(void *, int, int);
/* Sets up the console. When the hero comes back from a vid-comic level it collects the bolts won
   there, grants that issue's reward and moves the hero back in front of it. */
void func_L03_003979F0(S_003979F0a *moby) {
    S_003979F0b *pvars = *(S_003979F0b **)((char *)moby + 0x68);
    int i;
    int rewarded;
    D_001DE310_sda_003979F0 = moby;
    func_L03_00397B38(moby);
    if ((u32)(D_001D4CF0 - 0x1F) < 5) {
        pvars->f18 = 0;
        for (i = 2; i >= 0; i--) {
            pvars->f18 <<= 8;
            pvars->f18 += D_001426E0[0x57 - (2 - i)];
        }
        D_001426E0[0x55] = 0;
        D_001426E0[0x56] = 0;
        D_001426E0[0x57] = 0;
        pvars->p1c = D_001D4CF0;
        rewarded = func_L03_00397CF8(moby) & 0xFF;
        pvars->p1c = 0;
        func_L01_004F50C8(D_L03_001DFA80 + (pvars->f10 << 7) + 0x30, D_L03_001DFA80 + (pvars->f10 << 7) + 0x70, 0, 1);
        if (moby->c20 == 0) {
            if (rewarded) {
                int previous_level = D_001D4CF0_sda;
                D_001D4CF0_sda = 3;
                func_0039EC28(1, -1);
                D_001D4CF0 = previous_level;
                func_L01_004450F0(moby, 10, -1);
            } else {
                func_L01_004450F0(moby, 3, -1);
            }
        }
    } else {
        func_L01_004450F0(moby, 3, -1);
    }
}
/* localdecomp:end func_L03_003979F0 */

/* localdecomp:start func_L03_00397B38 */
typedef struct { char pad[0x1D]; unsigned char m1D; unsigned char c1E; } S_00397B38;
extern u8 D_001D5530[8]; __asm__(".extern D_001D5530, 16");
/* Rebuilds the mask and count of playable vid-comic issues: an issue must be found and, after
   the first, the one before it completed. */
void func_L03_00397B38(void *moby) {
    S_00397B38 *pvars = *(S_00397B38 **)((char *)moby + 0x68);
    u8 *progress = D_001426E0;
    int issue = 0;
    u32 previous;
    u32 level;
    pvars->m1D = 0;
    pvars->c1E = 0;
    do {
        level = (&D_001DE308_sda)[issue];
        if (D_001D5530[level] != 0) {
            if (issue != 0) {
                previous = (&D_001DE308_sda)[issue - 1];
                previous -= 0x1E;
            }
            if (issue == 0 || (previous < 8 && !(((progress[0x54] >> ((&D_001DE308_sda)[issue - 1] - 0x1E)) ^ 1) & 1))) {
                pvars->m1D |= 1 << issue;
                pvars->c1E++;
            }
        }
        issue++;
    } while (issue < 6);
}
/* localdecomp:end func_L03_00397B38 */

/* localdecomp:start func_L03_00397BF0 */
typedef struct { s32 f00; u8 pad04[0x20]; s32 f24; } S_00397BF0a;
typedef struct { u8 pad00[0x80]; u8 f80[0x25E4 - 0x80]; u8 b25E4; u8 pad25E5[0x288C - 0x25E5]; s16 h288C; } S_00397BF0b;
typedef struct { u8 pad00[0x14]; s32 f14; } S_00397BF0c;
extern S_00397BF0a D_L03_002E52F0;
extern u16 D_00143954[];
extern S_00397BF0b D_001A4BE0;
extern s32 func_00382380(void *, s32, s32);
/* Returns 1 if the hero is inside the console's cuboid and free to use it. */
s32 func_L03_00397BF0(void *moby) {
    S_00397BF0c *pvars = *(S_00397BF0c **)((u8 *)moby + 0x68);
    s32 usable = 0;
    if ((D_L03_002E52F0.f00 != 0 || D_L03_002E52F0.f24 != -1) && D_00143954[0] != 0) {
    } else if (D_001A4BE0.b25E4 == 0 && D_001A4BE0.h288C == 0) {
        usable = func_00382380(D_001A4BE0.f80, pvars->f14, 0) != 0;
    }
    return usable;
}
/* localdecomp:end func_L03_00397BF0 */

/* localdecomp:start func_L03_00397C78 */
typedef struct { char pad[0x30]; unsigned char c30; char pad2[0x33]; void (*f64)(void *); } S_00397C78;
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern void func_L01_00456230(void *, int);
extern void func_L01_005003D0(int, int);
extern void func_L01_004450F0(void *, int, int);
/* Plays the scene moby of the given index: marks it triggered, runs its update once, lets go of
   the hero and puts the console in state 3. */
void func_L03_00397C78(S_00397C78 *console, int scene_index) {
    S_00397C78 *scene = (S_00397C78 *)(D_L03_001DF99C + (scene_index << 8));
    func_L01_00456230(scene, 1);
    scene->c30 = 0xFF;
    scene->f64(scene);
    console->c30 = 0x40;
    func_L01_005003D0(0, 1);
    func_L01_004450F0(console, 3, -1);
}
/* localdecomp:end func_L03_00397C78 */

/* localdecomp:start func_L03_00397CF8 */
typedef struct { char p0[4]; int f4; int f8; int fC; char p10[0xC]; u8 c1c; } S_00397CF8b;
typedef struct { char p[0x30]; u8 c30; char p31[0x37]; S_00397CF8b *p68; } S_00397CF8a;
extern u8 D_001426EB[]; __asm__(".extern D_001426EB, 16");
extern u8 D_00142734[]; __asm__(".extern D_00142734, 16");
extern s32 D_00142C24[]; __asm__(".extern D_00142C24, 16");
extern s32 D_00142C20[]; __asm__(".extern D_00142C20, 16");
extern s32 D_00142BC4[]; __asm__(".extern D_00142BC4, 16");
extern char D_L03_001E8FC0[]; __asm__(".extern D_L03_001E8FC0, 16");
extern int func_00392B20(void *, int);
extern void func_00392C78(void *);
/* Grants the one-time reward of the finished issue (level id in pvars+0x1C) if it has not been
   given. Returns 0 when it starts a reward scene, otherwise 1. */
int func_L03_00397CF8(void *moby) {
    S_00397CF8a *console = moby;
    S_00397CF8b *pvars = console->p68;
    int scene;
    char *messages;
    unsigned long owned;
    switch (pvars->c1c) {
    case 0x1F:
        if (D_001426EB[0] == 0) return 1;
        owned = D_00142C24[0];
        if (((owned >> 5) & 1) == 1) return 1;
        scene = pvars->f4;
        goto tailA;
    case 0x20:
        if ((D_00142734[0] & 4) == 0) return 1;
        owned = D_00142C20[0];
        if (((owned >> 1) & 1) == 1) return 1;
        scene = pvars->f8;
        goto tailA;
    case 0x21:
        if ((D_00142734[0] & 8) == 0) return 1;
        owned = D_00142BC4[0];
        if (((owned >> 4) & 1) == 0) {
            messages = D_L03_001E8FC0;
            scene = 0x24;
            goto tailB;
        }
        return 1;
    case 0x22:
        if ((D_00142734[0] & 0x10) == 0) return 1;
        owned = D_00142BC4[0];
        if (((owned >> 6) & 1) == 0) {
            messages = D_L03_001E8FC0;
            scene = 0x26;
        tailB:
            if (func_00392B20(messages, scene)) func_00392C78(messages);
        }
        return 1;
    case 0x23:
        if ((D_00142734[0] & 0x20) == 0) return 1;
        owned = D_00142C24[0];
        if (((owned >> 4) & 1) == 1) return 1;
        scene = pvars->fC;
    tailA:
        func_L03_00397C78(console, scene);
        console->c30 = 0xFF;
        return 0;
    default:
        return 1;
    }
}
/* localdecomp:end func_L03_00397CF8 */

/* localdecomp:start func_L03_00397E78 */
typedef struct { char pad[0x68]; char *p68; } S_00397E78;
extern S_00397E78 *D_001DE310_sda;
__asm__(".extern D_001DE310_sda, 4");
/* Stores a in the console's pvars+0x1C, the finished-issue slot. */
void func_L03_00397E78(int level) {
    char *pvars = D_001DE310_sda->p68;
    if (pvars != 0) {
        pvars[0x1C] = level;
    }
}
/* localdecomp:end func_L03_00397E78 */
