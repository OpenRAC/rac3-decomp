#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BCB20();
extern void func_003BE2F8();
extern void func_003C1058();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1848 */
/* PAL candidate for func_003C1848 (frontbin). The US draft called func_003A26D0;
   in PAL that callee is func_003A7EF8 (src/frontbin/3A53E8.c). */

extern void func_003A6B90_003C1848(void *);
extern void func_003A7EF8(void *);
extern void func_003A8850_003C1848();
/* Once the byte at +0x95 of the argument reaches 11, runs func_003A6B90 and func_003A7EF8 on it
   and then func_003A8850. */
void func_003C1848(u8 *moby) {
    if (moby[0x95] < 11) return;
    func_003A6B90_003C1848(moby);
    func_003A7EF8(moby);
    func_003A8850_003C1848();
}
/* localdecomp:end func_003C1848 */

/* localdecomp:start func_003C1890 */
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } S_3BBFC8;
extern u8 D_002D2008[];
extern S_3BBFC8 D_00225700_003C1890;
extern void func_003BCEB0();
extern void func_0038E530(s32);
extern void func_00389620();
extern void func_00389750();
extern void func_0038EBC8_003C1890(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* While the D_002D2008 record is active (+0x51), draws its contents at +0x10 with an alpha that
   fades as D_00225700's counter at +0x40 moves past its value at +0x34. */
void func_003C1890(void) {
    s32 alpha;
    u8 *record;
    S_3BBFC8 *state;
    func_003BCEB0();
    record = D_002D2008;
    if (record[0x51] != 0) {
        func_0038E530(1);
        func_00389620(1);
        state = &D_00225700_003C1890;
        alpha = 0xE0 - (state->h40 - state->f34) * 3;
        if (alpha < 0) alpha = 0;
        if (alpha > 0xC0) alpha = 0xC0;
        if (alpha > 0) {
            func_0038EBC8_003C1890(70.0f, (f32)(*(s32 *)0x1D4BC4 - 0x5A), (alpha << 24) | 0xC37A33, record + 0x10, -1, 1.5f, 1.5f, 0, 1, (unsigned long)(s32)0x80000000, 2.0f, 2.0f);
        }
        func_00389750();
    }
}
/* localdecomp:end func_003C1890 */

/* localdecomp:start func_003C1980 */
extern s16 D_0016C5AC[];
 
/* Calls func_003BE2F8, func_003BCB20 and func_003C1058 in turn, then sets the flag D_0016C5AC to
   1. */
void func_003C1980(void) {
    func_003BE2F8();
    func_003BCB20();
    func_003C1058();
    D_0016C5AC[0] = 1;
}
/* localdecomp:end func_003C1980 */

extern s32 func_003823D0(s32);
extern void func_003BBDC0(s32, s32);
extern void func_003BC7C0(s32, s32);
extern s32 func_0011B754(void *, s32);
extern u8 D_001D9088;
extern volatile s32 D_001D4B4C;
typedef struct { u8 n0[0x10]; u8 n1[0x10]; u8 n2[0x10]; s32 f30, f34, f38, f3C, f40, f44, f48, f4C, f50; u8 p54[0xC]; s8 f60; } S_BC0F0;
extern S_BC0F0 D_002D2060[];
typedef struct { u8 pad[0x1AF8]; s32 f1AF8; u8 p2[0x1B14-0x1AFC]; s32 f1B14, f1B18, f1B1C; } S_BC0F0b;
extern S_BC0F0b D_001A4BE0[];
/* localdecomp:start func_003C19B8 */
typedef struct { s32 f0; s32 f4; } S_003C19B8;
__asm__(".extern D_001D4B48_003C19B8, 16");
extern S_003C19B8 D_001D4B48_003C19B8;
/* Sets up the panel state at D_002D2060, probably an end-of-challenge results screen: loads its
   three label strings and copies the time and two totals from the hero data. title is the panel
   image index; show_tally selects the full results panel rather than the emblem animation.
   Returns 1. */
s32 func_003C19B8(s32 title, s32 show_tally) {
    S_BC0F0 *screen = D_002D2060;
    S_BC0F0b *hero_data;
    func_0011B754(screen->n0, func_003823D0(0x1645));
    func_0011B754(screen->n1, func_003823D0(0x1646));
    func_0011B754(screen->n2, func_003823D0(0xF07));
    screen->f30 = 0;
    hero_data = D_001A4BE0;
    screen->f34 = hero_data->f1B14;
    screen->f38 = hero_data->f1B1C;
    screen->f3C = hero_data->f1B18;
    screen->f40 = show_tally;
    if (show_tally != 0 && hero_data->f1AF8 != 0) {
        screen->f40 = 0;
    }
    D_002D2060->f44 = title;
    D_002D2060->f60 = 0;
    func_003BBDC0(0, 0);
    if (D_002D2060->f40 == 0) {
        D_002D2060->f48 = 0;
        D_002D2060->f4C = 0x32;
        D_002D2060->f50 = 0;
        D_001D4B48_003C19B8.f4 = 0;
    } else {
        D_002D2060->f48 = 0;
        D_002D2060->f4C = 0x32;
        func_003BC7C0(3, (s32)&D_001D9088);
    }
    return 1;
}
/* localdecomp:end func_003C19B8 */

/* localdecomp:start func_003C1AE0 */
/* D_002D2060 (S_BC0F0, above) seen with its float fields as floats: f30 and f50 are written with swc1. */
typedef struct { u8 n[0x30]; f32 f30; s32 f34, f38, f3C, f40, f44, f48, f4C; f32 f50; u8 p54[0xC]; u8 f60; } T_3C1AE0;
extern s32 D_001D9094;
extern f32 D_001D9044;
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern void func_003BBC00(s32);
extern s32 func_0038CEB0(void *);
extern s32 func_003BE2D0();
extern void func_003BBD20();
extern s32 func_003BE6B8(void);
extern void func_003BBCA8(s32, f32);
extern f32 func_0038DE98(f32, f32);
/* Advances the panel at D_002D2060 by one tick through its fade-in, hold, counting and fade-out
   phases (the phase is at +0x48, its countdown at +0x4C). Returns 1 when the panel has finished. */
s32 func_003C1AE0(void) {
    s32 done = 0;

    if (((T_3C1AE0 *)D_002D2060)->f60 == 0) {
        func_003BBC00(2);
        ((T_3C1AE0 *)D_002D2060)->f60 = 1;
    }
    if (((T_3C1AE0 *)D_002D2060)->f40) {
        switch (((T_3C1AE0 *)D_002D2060)->f48) {
        case 0:
            ((T_3C1AE0 *)D_002D2060)->f30 = 1.0f - (f32)((T_3C1AE0 *)D_002D2060)->f4C / 50.0f;
            if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                ((T_3C1AE0 *)D_002D2060)->f48 = 1;
                ((T_3C1AE0 *)D_002D2060)->f4C = 75;
            }
            break;
        case 1:
            if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                ((T_3C1AE0 *)D_002D2060)->f48 = 2;
                ((T_3C1AE0 *)D_002D2060)->f4C = ((T_3C1AE0 *)D_002D2060)->f34 * 3;
            }
            break;
        case 2:
            ((T_3C1AE0 *)D_002D2060)->f30 = 1.0f;
            if ((((T_3C1AE0 *)D_002D2060)->f34 * 3 - ((T_3C1AE0 *)D_002D2060)->f4C) % D_001D9094 == 0) {
                func_003BBC00(0);
            }
            if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                ((T_3C1AE0 *)D_002D2060)->f48 = 3;
                ((T_3C1AE0 *)D_002D2060)->f4C = 75;
                func_003BBC00(1);
            }
            break;
        case 3:
            ((T_3C1AE0 *)D_002D2060)->f30 = 1.0f;
            if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                ((T_3C1AE0 *)D_002D2060)->f48 = 4;
                ((T_3C1AE0 *)D_002D2060)->f4C = 100;
            }
            /* Probably a button press that cuts the wait short. */
            if (*(u32 *)(D_001D52FC + 0x1C4) & 0x40) {
                ((T_3C1AE0 *)D_002D2060)->f4C = 0;
            }
            break;
        case 4:
            if (func_003BE2D0()) {
                func_003BBD20();
            }
            if (func_003BE6B8()) {
                if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                    ((T_3C1AE0 *)D_002D2060)->f48 = 5;
                    ((T_3C1AE0 *)D_002D2060)->f4C = 50;
                }
            }
            break;
        case 5:
            done = (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C) == 1);
            ((T_3C1AE0 *)D_002D2060)->f30 = (f32)((T_3C1AE0 *)D_002D2060)->f4C / 50.0f;
            func_003BBCA8(2, ((T_3C1AE0 *)D_002D2060)->f30);
            break;
        }
    } else {
        switch (((T_3C1AE0 *)D_002D2060)->f48) {
        case 0:
            ((T_3C1AE0 *)D_002D2060)->f30 = 1.0f - (f32)((T_3C1AE0 *)D_002D2060)->f4C / 50.0f;
            if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                ((T_3C1AE0 *)D_002D2060)->f48 = 1;
                ((T_3C1AE0 *)D_002D2060)->f4C = 100;
            }
            break;
        case 1:
            ((T_3C1AE0 *)D_002D2060)->f30 = 1.0f;
            if (func_003BE6B8()) {
                if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C)) {
                    ((T_3C1AE0 *)D_002D2060)->f48 = 2;
                    ((T_3C1AE0 *)D_002D2060)->f4C = 50;
                }
            }
            break;
        case 2:
            if (func_0038CEB0(&((T_3C1AE0 *)D_002D2060)->f4C) == 1) {
                done = 1;
            }
            ((T_3C1AE0 *)D_002D2060)->f30 = (f32)((T_3C1AE0 *)D_002D2060)->f4C / 50.0f;
            break;
        }
        ((T_3C1AE0 *)D_002D2060)->f50 = func_0038DE98(((T_3C1AE0 *)D_002D2060)->f50, D_001D9044);
    }
    return done;
}
/* localdecomp:end func_003C1AE0 */
INCLUDE_RODATA("asm/boot_elf/nonmatchings/text/rodata", D_0031C9E8);
