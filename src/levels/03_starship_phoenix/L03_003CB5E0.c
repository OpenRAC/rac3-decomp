#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x44];
    s32 w6C;
    u8 pad70[0x24];
    s32 w94;
} S_001CCFD0_003CBB68;

typedef struct {
    u8 p0[0x76];
    s16 f76;
    u8 p78[0x20];
    s16 f98;
    u8 p9A[0x4];
    s16 f9E;
} S_L03_003CBBD8;

/* localdecomp:start func_L03_003CB5E0 */
typedef struct {
    u8 pad0[0x40];
    s32 line_timer;
    s32 quiet_cuboid;
    s32 alarm_timer;
    s32 p4C;
    s32 cuboid_lines[6];
    s32 cuboids[6];
    s32 played_mask;
    s32 enabled_mask;
    u8 pad88[0xC];
    s32 advance_pending;
} S_003CB5E0;
extern u8 D_001426E0[];
extern u8 D_001A4C60[];
extern s32 D_L03_001DE858;
__asm__(".extern D_L03_001DE858, 16");
extern s32 D_L03_001DEF28;
__asm__(".extern D_L03_001DEF28, 16");
extern s32 D_L03_001DEEF0;
__asm__(".extern D_L03_001DEEF0, 16");
extern s32 D_L03_001DEF60;
__asm__(".extern D_L03_001DEF60, 16");
extern s32 func_L01_004BA800(void);
extern void func_L03_003CBD50(void *a0);
extern void func_L03_003CBA20(void *a0);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_00382498(s32, s32);
extern s32 func_L03_003CBB68(s32 a0, s32 a1);
extern f32 func_0038D098(f32);
extern f32 func_L01_004451A8(f32);
extern void func_L03_003CBC28(void *a0, f32 t);
extern void func_L03_003CBBD8(void *a0);

/* Update of what is probably the ship's announcer. In state 3, after a delay, it plays the next
   of 14 lines whose bit is set in D_L03_001DE858; one kind of line also flashes the alarm tint.
   In state 4 each of six cuboids the hero enters plays its line once. Outside play
   (func_L01_004BA800) it only removes a tint in progress. */
void func_L03_003CB5E0(void *moby) {
    S_003CB5E0 *pvars = *(S_003CB5E0 **)((u8 *)moby + 0x68);
    s32 i;
    s32 line_index;
    s32 unlocked_mask;
    s32 first_index;
    if (func_L01_004BA800() != 0) {
        if (pvars->alarm_timer != 0) {
            func_L03_003CBD50(moby);
        }
        return;
    }
    func_L03_003CBA20(moby);
    switch (*((u8 *)moby + 0x20)) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (func_00382380(D_001A4C60, pvars->quiet_cuboid, 0) == 0 && func_0038CAD0(&pvars->line_timer) != 0) {
            if (pvars->advance_pending != 0) {
                unlocked_mask = D_L03_001DE858;
                first_index = D_001426E0[0x77];
                /* Step to the next unlocked line; give up if the index comes full circle. */
                do {
                    line_index = (D_001426E0[0x77] + 1) % 14;
                    D_001426E0[0x77] = line_index;
                    if (line_index == first_index) return;
                } while ((((unlocked_mask >> (&D_L03_001DEF28)[D_001426E0[0x77]]) ^ 1) & 1) != 0);
                pvars->line_timer = (func_00382498(0xE10, 0x1518) * 5 + 2) / 6;
                pvars->advance_pending = 0;
                if ((&D_L03_001DEEF0)[D_001426E0[0x77]] == 4) {
                    pvars->line_timer = 0x10B;
                } else if ((&D_L03_001DEEF0)[D_001426E0[0x77]] == 7) {
                    pvars->alarm_timer = 0xA7;
                    pvars->line_timer = 0x21;
                }
            }
            if (func_L03_003CBB68((s32)moby, *(s32 *)((s32)pvars + ((&D_L03_001DEEF0)[D_001426E0[0x77]] << 2))) != 0) {
                pvars->advance_pending = 1;
            }
        }
        if (func_0038CAD0(&pvars->alarm_timer) == 0) {
            func_L03_003CBC28(moby, func_L01_004451A8((1.0f - func_0038D098((f32)(pvars->alarm_timer % 33) * 6.2831855f / 33.0f)) * 0.5f));
        }
        if (pvars->alarm_timer == 1) {
            func_L03_003CBD50(moby);
        }
        break;
    case 4:
        for (i = 0; i < 6; i++) {
            if ((pvars->enabled_mask >> i) & 1) {
                if (((pvars->played_mask >> i) ^ 1) & 1) {
                    if (func_00382380(D_001A4C60, pvars->cuboids[i], 0) != 0) {
                        if (func_L03_003CBB68((s32)moby, pvars->cuboid_lines[(&D_L03_001DEF60)[i]]) != 0) {
                            pvars->played_mask |= 1 << i;
                        }
                    }
                }
            }
        }
        break;
    }
    func_L03_003CBBD8(moby);
}
/* localdecomp:end func_L03_003CB5E0 */

/* localdecomp:start func_L03_003CB910 */
typedef struct {
    u8 pad[0x7C];
    s32 goal_cuboid;
    u8 pad2[0x0C];
    s32 timing_cuboid;
    s32 ticks_inside;
} S_003CB910;
extern u8 D_001426E0[];
extern u8 D_001A4C60[];
extern s16 D_001426A0[];
__asm__(".extern D_001426A0, 16");
extern void func_L01_00459C50(s32);
extern s32 func_00382380(void *, s32, s32);

/* Awards three skill points from the level's update: index 2 when five counters are all at least
   100 and five flag bits are set, index 3 when the hero reaches the cuboid at pvars+0x7C within
   2500 ticks spent in the one at pvars+0x8C, and index 4 while armor 4 is worn. */
void func_L03_003CB910(void *moby) {
    S_003CB910 *pvars = *(S_003CB910 **)((u8 *)moby + 0x68);
    u8 *t = D_001426E0;
    s32 r;
    if (t[0x4B] >= 100 && t[0x4C] >= 100 && t[0x4D] >= 100 && t[0x4E] >= 100 && t[0x4F] >= 100 && (t[0x51] & 0x3E) == 0x3E) {
        func_L01_00459C50(2);
    }
    if (func_00382380(D_001A4C60, pvars->timing_cuboid, 0) != 0) {
        pvars->ticks_inside = pvars->ticks_inside + 1;
        if (pvars->ticks_inside < 0x9C4) {
            if (func_00382380(D_001A4C60, pvars->goal_cuboid, 0) != 0) {
                func_L01_00459C50(3);
            }
        }
    } else {
        pvars->ticks_inside = 0;
    }
    if (D_001426A0[0] == 4) {
        func_L01_00459C50(4);
    }
}
/* localdecomp:end func_L03_003CB910 */

/* localdecomp:start func_L03_003CBA20 */
typedef struct {
    u8 pad0[0x40];
    s32 line_timer;
    s32 f44;
    u8 pad48[0x3C];
    s32 enabled_mask;
    s32 f88;
    s32 f8C;
    u8 pad90[4];
    s32 advance_pending;
} S_003CBA20;
extern u8 D_00142757[];
extern u8 D_00142CBE[];
extern u8 D_001A4C60[];
extern s32 D_L03_001DEF28;
__asm__(".extern D_L03_001DEF28, 16");
extern s32 D_L03_001DE858;
__asm__(".extern D_L03_001DE858, 16");
__asm__(".extern D_00142757, 16");
__asm__(".extern D_00142CBE, 16");
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445130(void *, s32, s32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern void func_L03_003CB910(void *);

/* Picks the moby's state from where the hero is: 4 inside the cuboid at pvars+0x8C, else (only
   with the flag at D_00142CBE) 2 or 3 inside the cuboids at +0x44 or +0x88, else 1. On the first
   run it also sets up the line timer. Then checks the skill points. */
void func_L03_003CBA20(void *moby) {
    S_003CBA20 *pvars;
    s32 state;
    s32 i;
    pvars = *(S_003CBA20 **)((u8 *)moby + 0x68);
    if (*((u8 *)moby + 0x20) == 0) {
        *((u8 *)moby + 0x30) = 0xFF;
        pvars->enabled_mask = 0x3F;
        i = D_00142757[0];
        if ((((D_L03_001DE858 >> (&D_L03_001DEF28)[i]) ^ 1) & 1) != 0) {
            pvars->advance_pending = 1;
        }
        func_L01_004450F0(moby, 1, -1);
        state = func_00382498(0x4B0, 0x960);
        pvars->line_timer = (state * 5 + 2) / 6;
    }
    state = 1;
    if (D_00142CBE[0] != 0) {
        if (func_00382380(D_001A4C60, pvars->f44, 0) != 0) {
            state = 2;
        } else if (func_00382380(D_001A4C60, pvars->f88, 0) != 0) {
            state = 3;
        }
    }
    if (func_00382380(D_001A4C60, pvars->f8C, 0) != 0) {
        state = 4;
    }
    func_L01_00445130(moby, state, -1);
    func_L03_003CB910(moby);
}
/* localdecomp:end func_L03_003CBA20 */

/* localdecomp:start func_L03_003CBB68 */
extern S_001CCFD0_003CBB68 D_001CCFD0;
extern s32 func_L01_004BA800(void);
extern void func_003A2B68(s32, s32);

/* Starts speech line (a1 & 0x3FFF) + 2000 if the game is in play and no message is busy; returns
   1 if it did, 0 if not. a0 is unused. */
s32 func_L03_003CBB68(s32 a0, s32 line) {
    if (func_L01_004BA800() != 0) {
        return 0;
    }
    if (D_001CCFD0.w6C != 0) {
        return 0;
    }
    if (D_001CCFD0.w24 != -1) {
        return 0;
    }
    if (D_001CCFD0.w94 != 0) {
        return 0;
    }
    func_003A2B68((line & 0x3FFF) + 0x7D0, 0);
    return 1;
}
/* localdecomp:end func_L03_003CBB68 */

/* localdecomp:start func_L03_003CBBD8 */
extern S_L03_003CBBD8 D_001CCFD0_003CBBD8;
extern s32 func_003A1798(void);

/* Calls func_003A1798 when the message state is at kind 3 with its counter below 7000, probably
   to end the line being spoken. a0 is unused. */
void func_L03_003CBBD8(void *a0) {
    if (D_001CCFD0_003CBBD8.f76 == 0 && D_001CCFD0_003CBBD8.f9E == 3 && D_001CCFD0_003CBBD8.f98 < 0x1B58) {
        func_003A1798();
    }
}
/* localdecomp:end func_L03_003CBBD8 */

/* localdecomp:start func_L03_003CBC28 */
typedef struct {
    u8 p0[0x228];
    f32 w228;
    f32 w22C;
    u8 p230[8];
    f32 w238;
    f32 w23C;
    u8 p240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} S_003CBC28;
extern u8 D_L03_001DF364;
__asm__(".extern D_L03_001DF364, 16");
extern u8 D_L03_001DF365;
__asm__(".extern D_L03_001DF365, 16");
extern u8 D_L03_001DF366;
__asm__(".extern D_L03_001DF366, 16");
extern f32 D_L03_001DF368;
__asm__(".extern D_L03_001DF368, 16");
extern f32 D_L03_001DF36C;
__asm__(".extern D_L03_001DF36C, 16");
extern f32 D_L03_001DF370;
__asm__(".extern D_L03_001DF370, 16");
extern f32 D_L03_001DF374;
__asm__(".extern D_L03_001DF374, 16");
extern S_003CBC28 D_L03_001E7000_003CBC28;
extern f32 func_003C4088(f32 a, f32 b, f32 c);
extern void func_003873C0();

/* Blends seven view settings from their saved values towards the alarm look by t (0 to 1):
   probably the fog color, turning red (240, 30, 20), and the fog distances. Then rebuilds the
   view projection. a0 is unused. */
void func_L03_003CBC28(void *a0, f32 t) {
    D_L03_001E7000_003CBC28.w250 = func_003C4088(D_L03_001DF364, 240.0f, t);
    D_L03_001E7000_003CBC28.w254 = func_003C4088(D_L03_001DF365, 30.0f, t);
    D_L03_001E7000_003CBC28.w258 = func_003C4088(D_L03_001DF366, 20.0f, t);
    D_L03_001E7000_003CBC28.w228 = func_003C4088(D_L03_001DF368, 0.0f, t);
    D_L03_001E7000_003CBC28.w22C = func_003C4088(D_L03_001DF36C, 20480.0f, t);
    D_L03_001E7000_003CBC28.w238 = func_003C4088(D_L03_001DF370, 172.0f, t);
    D_L03_001E7000_003CBC28.w23C = func_003C4088(D_L03_001DF374, 171.0f, t);
    func_003873C0();
}
/* localdecomp:end func_L03_003CBC28 */

/* localdecomp:start func_L03_003CBD50 */
typedef struct {
    u8 p0[0x228];
    f32 f228;
    f32 f22C;
    u8 p230[8];
    f32 f238;
    f32 f23C;
    u8 p240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} S_001E7000_003CBD50;

extern S_001E7000_003CBD50 D_L03_001E7000;
extern u8 D_L03_001DF364;
__asm__(".extern D_L03_001DF364, 16");
extern u8 D_L03_001DF365;
__asm__(".extern D_L03_001DF365, 16");
extern u8 D_L03_001DF366;
__asm__(".extern D_L03_001DF366, 16");
extern f32 D_L03_001DF368;
__asm__(".extern D_L03_001DF368, 16");
extern f32 D_L03_001DF36C;
__asm__(".extern D_L03_001DF36C, 16");
extern f32 D_L03_001DF370;
__asm__(".extern D_L03_001DF370, 16");
extern f32 D_L03_001DF374;
__asm__(".extern D_L03_001DF374, 16");
extern void func_003873C0(void);

/* Restores the seven view settings that func_L03_003CBC28 tints to their saved values and
   rebuilds the view projection. a0 is unused. */
void func_L03_003CBD50(void *a0) {
    D_L03_001E7000.f250 = D_L03_001DF364;
    D_L03_001E7000.f254 = D_L03_001DF365;
    D_L03_001E7000.f258 = D_L03_001DF366;
    D_L03_001E7000.f22C = D_L03_001DF36C;
    D_L03_001E7000.f228 = D_L03_001DF368;
    D_L03_001E7000.f23C = D_L03_001DF374;
    D_L03_001E7000.f238 = D_L03_001DF370;
    func_003873C0();
}
/* localdecomp:end func_L03_003CBD50 */
