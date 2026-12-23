#include "common.h"

typedef struct S_Foo_0032D228 {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} S_Foo_0032D228;

typedef struct S_0032D598 {
    u8 pad[0xB4];
    s32 cnt[16];
} S_0032D598;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } Ent_32CF78;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;


/* localdecomp:start func_L03_0032CED0 */
extern u8 *D_L03_001DFA80;
__asm__(".extern D_L03_001DFA80, 16");
extern s32 D_L03_001DF514;
__asm__(".extern D_L03_001DF514, 16");
extern void func_L01_004F50C8(void *a, void *b, s32 c, s32 d);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
void func_L01_004450F0(s32, s32, s32);

/* Puts the hero back at the controller's start cuboid, switches to the scripted camera, clears
   two result fields and sets state 2. */
void func_L03_0032CED0(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 *cuboid = D_L03_001DFA80 + (*(s32 *)(vars + 0xD0) << 7);
    func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    cuboid = D_L03_001DFA80 + (*(s32 *)(vars + 0xD8) << 7);
    func_L01_003EB438(0, cuboid + 0x30, cuboid + 0x70, 1, 0, 0);
    D_L03_001DF514 = 0;
    *(s32 *)(vars + 0x100) = 0;
    *(s32 *)(vars + 0x108) = 0;
    func_L01_004450F0((s32)moby, 2, -1);
}
/* localdecomp:end func_L03_0032CED0 */

/* localdecomp:start func_L03_0032CF78 */
extern u8 *D_L03_001DFA80;
__asm__(".extern D_L03_001DFA80, 16");
extern void func_L01_004F50C8(void *a, void *b, s32 c, s32 d);
extern s32 func_L03_0032F670(void *a);
extern void func_L03_0032CFE8(void *a, s32 b);

/* Teleports the hero to the controller's start cuboid and begins the course that belongs to the
   item. */
void func_L03_0032CF78(Obj_32CF78 *moby, void *item) {
    u8 *cuboid = D_L03_001DFA80 + (moby->p68->idx << 7);
    func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    func_L03_0032CFE8(moby, func_L03_0032F670(item));
}
/* localdecomp:end func_L03_0032CF78 */

/* localdecomp:start func_L03_0032CFE8 */
typedef struct S_0032CFE8 {
    char pad0[0x68];
    void *p68;
} S_0032CFE8;
typedef struct S_0032CFE8_p {
    char pad[0xCC]; s32 fCC; char padD0[4]; s32 fD4; char padD8[0x14];
    s32 fEC; u8 fF0; u8 fF1; u16 fF2; u8 fF4; char padF5[3]; s32 fF8;
    char padFC[0x10]; u16 f10C;
} S_0032CFE8_p;
typedef struct E_0032CFE8 { char pad[0x14]; s32 f14; s32 f18; char pad2[0xC]; } E_0032CFE8;
extern u8 D_001CCFD0[];
__asm__(".extern D_001CCFD0, 16");
extern u8 D_00142CAB[];
extern char *D_L03_001DFA80_0032CFE8;
extern char *D_L03_001DF99C_0032CFE8;
__asm__(".extern D_L03_001DF99C_0032CFE8, 16");
__asm__(".extern D_L03_001DFA80_0032CFE8, 16");
extern E_0032CFE8 D_L03_002AE4D0_0032CFE8[];
extern u8 D_00142CA0[];
extern u8 D_001427F0[];
extern u8 D_001427C3[];
extern u8 D_001427B6[];
extern u8 D_00142D40[];
extern s32 D_00142668[];
extern u8 D_001A4BE0[];
__asm__(".extern D_001A4BE0, 16");
void func_L01_00419188(s32);
void func_L03_003A1C60();
void func_L01_004A3610();
void func_L01_004F50C8();
void func_L01_004450F0();
void func_L01_004C94B0();
void func_0039EF28();
void func_L01_005003D0();
void func_L01_003EB5E0();
void func_L01_00459AF8();
/* Begins course number course_index: sets the time limit (table frames scaled by 5/6, probably
   60 to 50 frames a second), lends the course's item, refills health and resets the hero and
   camera. With index 0 it instead moves the hero out and sets state 1. */
void func_L03_0032CFE8(void *moby, s32 course_index) {
    S_0032CFE8 *self = moby;
    char placement[0x20];
    S_0032CFE8_p *vars;
    u16 *music;
    music = (u16 *)D_001CCFD0;
    vars = self->p68;
    if ((u16)(music[0x76/2] - 6) >= 2) music[0x76/2] = 5;
    if ((u16)(music[0x9E/2] - 6) >= 2) music[0x9E/2] = 5;
    if (course_index == 0) {
        if (D_00142CAB[0] == 0) {
            func_L01_00419188(11);
            func_L01_00419188(20);
        }
        func_L03_003A1C60(D_L03_001DF99C_0032CFE8 + (vars->fCC << 8), placement, placement + 16);
        func_L01_004A3610(placement, placement + 16);
        {
            char *cuboid = D_L03_001DFA80_0032CFE8 + (vars->fD4 << 7);
            func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, 0, 1);
        }
        func_L01_004450F0(self, 1, -1);
    } else {
        s32 is_basic_course;
        u8 *q;
        E_0032CFE8 *course = &D_L03_002AE4D0_0032CFE8[course_index];
        vars->fF1 = course_index;
        vars->fEC = -1;
        if (course->f14 != -1) vars->fEC = (course->f14 * 5 + 2) / 6;
        is_basic_course = course_index < 9;
        if (course->f18 != -1) {
            u8 *owned = D_00142CA0;
            if (owned[0x16] != 0) {
                u8 ammo = D_001427F0[0x58];
                *(s32 *)(D_001427F0 + 0x58) = 0;
                D_001427C3[0] = ammo + 1;
                func_L01_004C94B0();
            }
            if (!is_basic_course && owned[course->f18] == 0) {
                owned[course->f18] = 1;
                D_00142D40[course->f18] = 1;
                func_0039EF28();
                D_001427B6[0] = course->f18;
            }
        }
        {
            q = D_001A4BE0;
            *(s32 *)(q + 0x2850) = D_00142668[0];
        }
        func_L01_005003D0(0, 1);
        func_L01_003EB5E0(0, 2);
        vars->fF0 = 0; vars->fF4 = 0; vars->fF8 = 0; vars->f10C = 0;
        if (is_basic_course) func_L01_004A3610(q + 0x80, q + 0x90);
        func_L01_00459AF8();
        vars->fF2 = 0x11;
        func_L01_004450F0(self, 4, -1);
    }
}
/* localdecomp:end func_L03_0032CFE8 */

/* localdecomp:start func_L03_0032D228 */
extern u8 D_001426E0[];
extern s32 D_00142848[];
extern u8 D_001A74A9[];
s32 func_L01_004AAC98(s32, s32, s32, s32);
void func_L01_004450F0(s32, s32, s32);
void func_L01_004126C8(void);

/* Ends a course, won or failed: plays the sound for the outcome, restores the stashed item ammo
   and starts the 200-frame result state (9). */
void func_L03_0032D228(u8 *moby) {
    S_Foo_0032D228 *vars = *(S_Foo_0032D228 **)(moby + 0x68);
    u8 *save_flags;
    s32 stashed;
    u32 stashed_plus_one;

    if (vars->f4 != 0) {
        func_L01_004AAC98(8, 0, (s32) moby, 0x1936);
    } else {
        vars->f108 = 0;
        func_L01_004AAC98(9, 0, (s32) moby, 0x1936);
    }
    save_flags = D_001426E0;
    stashed = save_flags[0xE3];
    stashed_plus_one = stashed;
    if (stashed != 0) {
        s32 *item_22_ammo = D_00142848;
        stashed = 0;
        save_flags[0xE3] = 0;
        do {
            *item_22_ammo = stashed_plus_one - 1;
        } while (0);
    }
    D_001A74A9[0] = 0;
    func_L01_004126C8();
    vars->f2 = 0xC8;
    func_L01_004450F0((s32) moby, 9, -1);
}
/* localdecomp:end func_L03_0032D228 */

/* localdecomp:start func_L03_0032D2D8 */
extern s32 func_L03_0032D348(void *p, s32 i);

/* Shares out attack tokens in all three enemy groups; returns 1 while any group still has a
   member. */
s32 func_L03_0032D2D8(void *moby) {
    s32 group = 0;
    s32 any_left = 0;
    s32 one = 1;

    do {
        s32 has_member = func_L03_0032D348(moby, group);
        group++;
        if (has_member != 0) {
            any_left = one;
        }
    } while (group < 3);
    return any_left;
}
/* localdecomp:end func_L03_0032D2D8 */
