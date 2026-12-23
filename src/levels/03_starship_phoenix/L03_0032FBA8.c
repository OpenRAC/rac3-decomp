#include "common.h"

typedef struct S_0032FD50 {
    f32 f00;
    s16 f04;
    u8 pad06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[0x34 - 0x0A];
    u16 f34;
    s16 pad36;
    s16 f38;
    u8 pad3A[0x7F - 0x3A];
    u8 f7F;
    u8 pad80[0x98 - 0x80];
    s32 f98;
    u8 pad9C[0xD8 - 0x9C];
    s32 fD8;
} S_0032FD50;

typedef struct S_00330A58 {
    u8 pad[0xF8];
    f32 f0F8;
} S_00330A58;

/* localdecomp:start func_L03_0032FBA8 */
/* Returns the console's word at pvars+0xC8, or -1 while it is in state 9. Enemies pass it to
   their target search. */
int func_L03_0032FBA8(char *console) {
    char *pvars = *(char **)(console + 0x68);
    if (*(unsigned char *)(console + 0x20) == 9)
        return -1;
    return *(int *)(pvars + 0xC8);
}
/* localdecomp:end func_L03_0032FBA8 */

/* localdecomp:start func_L03_0032FBC8 */
typedef struct S_0032FBC8a { u8 pad00[0x10]; s32 f10; s16 f14; } S_0032FBC8a;
typedef struct S_0032FBC8b { u8 pad00[0x2F]; u8 f2F; } S_0032FBC8b;
typedef struct S_0032FBC8c { s32 f00; u8 pad04[8]; s32 fC; u8 pad10[0xC]; u8 f1C; } S_0032FBC8c;
extern void *func_L01_00449020(void *);
extern void *func_00382348(void *);
extern void *func_L03_0032F6A8();
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L03_0032D640(s32, void *);
extern void func_L01_00404A10_0032FBC8(void *, s32);
extern void func_L01_00456C98(void *, s32, f32, f32, s32, s32, s32, s32, f32, s32, s32, s32, s32);
extern s32 func_L03_0032FBA8_0032FBC8(s32);
extern s32 D_L03_001DF4C0;
/* Per-frame targeting of a challenge enemy: updates infection, registers a draw callback and
   searches for a target. An infected enemy also gives back its attack token and goes to record
   state 3. */
void func_L03_0032FBC8(void *moby) {
    S_0032FBC8a *target_info;
    S_0032FBC8b *damage;
    S_0032FBC8c *record;

    target_info = func_L01_00449020(moby);
    damage = func_00382348(moby);
    record = func_L03_0032F6A8(moby);
    if (damage->f2F == 0 && target_info->f14 == 1 && (D_L03_001DF4C0 & 7) != 0) return;
    func_L01_00452860(moby, damage, 0);
    if (damage->f2F != 0) {
        if (record->f1C == 1) func_L03_0032D640(record->f00, moby);
        record->f1C = 3;
        func_L01_00404A10_0032FBC8(moby, 5);
        func_L01_00456C98(moby, func_L03_0032FBA8_0032FBC8(record->f00), 0, 0, 0, 1, 0, 0, 1.0f, 3, 0, 0, 0);
    } else {
        func_L01_00404A10_0032FBC8(moby, 3);
        func_L01_00456C98(moby, func_L03_0032FBA8_0032FBC8(record->f00), 0, 0, 0, 1, 0, 0, 1.0f, 1, 0, 0, 0);
    }
    if (target_info->f14 == 1) record->fC = target_info->f10; else record->fC = 0;
}
/* localdecomp:end func_L03_0032FBC8 */

/* localdecomp:start func_L03_0032FD50 */
extern void *func_L01_0045B958(void *);
extern void *func_00382348(void *);
extern void *func_L01_00448FF0(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L03_0032F600(void *);
extern void *func_L03_0032F6A8(void *);
extern void func_L03_0032DA08(void *);
extern void func_L03_0032D640(s32, void *);

/* Takes a challenge enemy out of play: restores its health, hides it, stops its sounds and gives
   up its place in line and its token. */
void func_L03_0032FD50(S_0032FD50 *moby) {
    void *record;
    S_0032FD50 *damage;
    S_0032FD50 *target_info;

    moby->f7F = 0;
    ((S_0032FD50 *)func_L01_0045B958(moby))->fD8 = -1;
    damage = func_00382348(moby);
    damage->f00 = (f32)damage->f04;
    target_info = func_L01_00448FF0(moby);
    target_info->f38 = 0;
    target_info->f07 = 0;
    target_info->f09 = 0;
    target_info->f08 = 0;
    moby->f98 = 0;
    moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    moby->f34 = moby->f34 | 6;
    func_L03_0032F600(moby);
    record = func_L03_0032F6A8(moby);
    func_L03_0032DA08(moby);
    func_L03_0032D640(((s32 *)record)[0], moby);
}
/* localdecomp:end func_L03_0032FD50 */

/* localdecomp:start func_L03_0032FE10 */
#include "vu0.h"
typedef struct S_0032FE10 {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
} S_0032FE10;
typedef struct S_0032FE10b {
    u8 pad00[0xE];
    u8 fE;
    u8 pad0F[0x1F];
    u8 f2E;
    u8 f2F;
    u8 f30;
} S_0032FE10b;
typedef struct S_0032FE10c {
    u8 pad00[0x24];
    S_0032FE10 *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x54];
    u8 fF0[16];
} S_0032FE10c;
extern void *func_00382348(void *);
/* Brings a hidden challenge enemy back into play: clears its damage flags and hiding mode bits
   and restores collision and scale from its class. */
void func_L03_0032FE10(S_0032FE10c *moby) {
    S_0032FE10b *damage = func_00382348(moby);
    damage->f2E = 0;
    damage->f30 = 0;
    damage->f2F = 0;
    damage->fE = 1;
    moby->f34 &= 0xBFB8;
    moby->f98 = moby->f24->f10;
    qzero(moby->fF0);
    moby->f2C = moby->f24->f24;
}
/* localdecomp:end func_L03_0032FE10 */

/* localdecomp:start func_L03_0032FE70 */
/* PAL port of the NTSC-U match src/us/levels/func_L03_0032F7A0.c */
/* NTSC-U counterpart of func_L03_0032FE70 (src/levels/03_starship_phoenix/L03_0032FBA8.c).
 * In the buttons & 0x40 arm 'r = 1' is written AFTER the last call: with r = 1 right after func_003A5348(4, 0, 0)
 * sched2 orders the argument moves a0, a1, a2 instead of retail's a2, a0, a1 (3 differing words). */

extern u8 *D_001D52FC;
extern u8 *D_L03_001DD104;
__asm__(".extern D_L03_001DD104, 4");
extern u8 D_L03_001DD108;
__asm__(".extern D_L03_001DD108, 1");
extern u8 D_L03_001DD109;
__asm__(".extern D_L03_001DD109, 1");
extern s32 D_L03_001DF514;
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A2CD8(void *);
extern s32 func_003A5348(s32, s32, s32);
extern void func_L03_00330140(void *);
extern void func_L03_0032CFE8(void *, s32);
extern void func_L01_00516558(s32, f32 *, f32 *);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_005170B8(s32, s32);

/* Handles input for the challenge menu: up and down move the cursor and scroll the five visible
   rows, cross starts the chosen challenge and triangle (probably) leaves. Also pulses the
   cursor's color. Returns 1 when the menu closes. */
s32 func_L03_0032FE70(void) {
    s32 closed;
    u8 *console;
    u8 *pvars;
    s32 buttons;
    s32 element;
    f32 phase;
    f32 blend;
    f32 next_phase;
    f32 buf[2];

    closed = 0;
    console = D_L03_001DD104;
    pvars = *(u8 **)(console + 0x68);
    if (*(s32 *)(D_001D52FC + 0x1C4) & 0x10) {
        D_L03_001DF514 = 2;
        func_L01_004450F0(console, 12, -1);
        closed = 1;
        func_003A2CD8(D_001D52FC);
    }
    buttons = *(s32 *)(D_001D52FC + 0x1C4);
    if (buttons & 0x1000) {
        if (D_L03_001DD109 != 0) {
            func_003A5348(3, 0, 0);
            D_L03_001DD109 = D_L03_001DD109 - 1;
            if (D_L03_001DD109 < D_L03_001DD108) {
                D_L03_001DD108 = D_L03_001DD108 - 1;
            }
            func_L03_00330140(console);
            func_003A2CD8(D_001D52FC);
        }
    } else if (buttons & 0x4000) {
        if (D_L03_001DD109 < pvars[0x112] - 1) {
            func_003A5348(3, 0, 0);
            D_L03_001DD109 = D_L03_001DD109 + 1;
            if (D_L03_001DD109 - D_L03_001DD108 >= 5) {
                D_L03_001DD108 = D_L03_001DD108 + 1;
            }
            func_L03_00330140(console);
            func_003A2CD8(D_001D52FC);
        }
    } else if (buttons & 0x40) {
        D_L03_001DF514 = 2;
        func_003A5348(4, 0, 0);
        func_L03_0032CFE8(console, pvars[0xFF]);
        func_003A2CD8(D_001D52FC);
        closed = 1;
    }
    next_phase = *(f32 *)(pvars + 0x100) + 0.060000002f;
    *(f32 *)(pvars + 0x100) = next_phase;
    if (2.0f < next_phase) {
        *(f32 *)(pvars + 0x100) = next_phase - 2.0f;
    }
    element = 0x470024 + (D_L03_001DD109 - D_L03_001DD108);
    func_L01_00516558(element, &buf[0], &buf[1]);
    func_L01_00516470(0x470023, buf[0], buf[1]);
    phase = *(f32 *)(pvars + 0x100);
    blend = (phase <= 1.0f) ? phase : 2.0f - phase;
    func_L01_005170B8(element, func_0038DBD8(0x66D6EEFA, 0x80FFFFFF, blend));
    return closed;
}
/* localdecomp:end func_L03_0032FE70 */

/* localdecomp:start func_L03_003300A0 */
typedef struct { char pad[0x10E]; s16 a, b, c; } S_003300A0;
typedef struct { char pad[0x68]; S_003300A0 *p; } T_003300A0;
extern T_003300A0 *D_001DD104_sda;
__asm__(".extern D_001DD104_sda, 4");
extern u8 D_001DD108_sda;
__asm__(".extern D_001DD108_sda, 1");
extern u8 D_001DD109_sda;
__asm__(".extern D_001DD109_sda, 1");
extern int D_L03_001E11F8;
extern int D_L03_001E11F0;
extern void func_L01_00516FD8(int, void *);
extern int func_00381FF0(int);
extern void func_L01_00516AA0(int, int, int);
extern void func_L03_0032F810(void *, void *, void *);
extern void func_L03_00330140(void *);

/* Opens the challenge menu: sets the fixed texts, computes which challenges are won and open,
   puts the cursor at the top and fills the list. */
void func_L03_003300A0(void) {
    T_003300A0 *console = D_001DD104_sda;
    S_003300A0 *pvars = console->p;
    func_L01_00516FD8(0x47001E, &D_L03_001E11F8);
    func_L01_00516FD8(0x47001A, &D_L03_001E11F0);
    func_L01_00516FD8(0x470007, (void *)func_00381FF0(0xC44));
    func_L01_00516AA0(0x470014, 1, 0);
    func_L03_0032F810(&pvars->a, &pvars->b, &pvars->c);
    D_001DD108_sda = 0;
    D_001DD109_sda = 0;
    func_L03_00330140(console);
}
/* localdecomp:end func_L03_003300A0 */

/* localdecomp:start func_L03_00330140 */
typedef struct S_00330140 { u8 pad00[0xFF]; u8 fFF; u8 pad100[0x10E - 0x100]; s16 f10E; s16 f110; } S_00330140;
extern u8 D_L03_002AE4D0[];
extern int D_L03_001DD148[];
__asm__(".extern D_L03_001DD148, 16");
extern void func_L03_00330438_00330140(void *, int, int *, int);
extern void func_L01_00517190(int, int);
extern int func_L03_0032FA50(int);
extern int func_L03_0032F948(int);
extern void func_L03_0032FA78(int, int *, int *);
extern void func_0011B2E8();

/* Refreshes the challenge menu: lists the open challenges and then the won ones, and shows the
   selected one's texts, win count, prize and rule icons. */
void func_L03_00330140(void *console) {
    S_00330140 *pvars = *(S_00330140 **)((u8 *)console + 0x68);
    int row;
    int v[3];
    int *p;
    int i, id;

    row = 0;
    func_L03_00330438_00330140(console, pvars->f110, &row, 0x8066CCFF);
    func_L03_00330438_00330140(console, pvars->f10E, &row, 0x80808080);
    {
        u8 *e = D_L03_002AE4D0 + pvars->fFF * 0x28;
        func_L01_00516FD8(0x47000F, (void *)func_00381FF0(*(int *)(e + 0x20)));
        func_L01_00516FD8(0x470012, (void *)func_00381FF0(*(int *)(e + 0x24)));
    }
    func_L01_00516FD8(0x470019, (void *)func_00381FF0(0xC45));
    func_0011B2E8(&D_L03_001E11F0, D_L03_001DD148, func_L03_0032FA50(pvars->fFF));
    func_0011B2E8(&D_L03_001E11F8, D_L03_001DD148, func_L03_0032F948(pvars->fFF));
    func_L01_00517190(0x47001C, pvars->fFF + 1);
    p = &v[1];
    func_L03_0032FA78(pvars->fFF, p, &v[2]);
    id = 0x470015;
    for (i = 1; i >= 0; i--, p++) {
        if (*p == 0) {
            func_L01_00516AA0(id, 1, 0);
        } else {
            func_L01_00516AA0(id, 1, 1);
            func_L01_00517190(id, *p);
        }
        id++;
    }
}
/* localdecomp:end func_L03_00330140 */

/* localdecomp:start func_L03_003302D0 */
typedef struct { u8 pad00[0xF1]; u8 bF1; } S_003302D0;
extern u8 D_L03_002AE4D0_003302D0[];
extern u8 D_L03_001E1218[4];
extern u8 D_L03_001E1228[4];
extern void func_L03_003AECB0();
extern void func_L01_00516FD8(s32, void *);
extern void func_L01_00517190(s32, s32);
extern void func_L03_003AF098(s32);
extern void func_L03_00330380(u8 *);
/* Sets up the in-challenge HUD: texts, the clock icon for a timed challenge, and the first round
   and time values. */
void func_L03_003302D0(void *console) {
    s32 timed = 0;
    u8 *row;
    S_003302D0 *pvars = *(S_003302D0 **)((u8 *)console + 0x68);
    func_L03_003AECB0();
    func_L01_00516FD8(0x150006, D_L03_001E1218);
    func_L01_00516FD8(0x150007, D_L03_001E1228);
    row = D_L03_002AE4D0_003302D0 + pvars->bF1 * 0x28;
    if (*(s32 *)(row + 0x14) != -1) {
        func_L01_00517190(0x150008, 0xEC5A);
        timed = 1;
    }
    func_L03_003AF098(timed);
    func_L03_00330380(console);
}
/* localdecomp:end func_L03_003302D0 */

/* localdecomp:start func_L03_00330380 */
extern u8 D_L03_002AE4D0[];
extern u8 D_L03_001DD150[];
extern u8 D_L03_001DD158[];
extern u8 D_L03_001E1218[4];
extern u8 D_L03_001E1228[4];
extern s32 func_00381FF0(s32);
extern void func_L03_0032FAB8(s32, s32 *, s32 *);
extern void func_0011B2E8();

/* Updates the HUD's round counter (current of total) and, for a timed challenge, the time left. */
void func_L03_00330380(u8 *console) {
    s32 first;
    s32 second;
    u8 *pvars;
    u8 *row;

    pvars = *(u8 **)(console + 0x68);
    row = D_L03_002AE4D0 + pvars[0xF1] * 0x28;
    func_0011B2E8(D_L03_001E1218, D_L03_001DD150, pvars[0xF0] + 1, *(s16 *)row);
    if (*(s32 *)(row + 0x14) != -1) {
        func_L03_0032FAB8(*(s32 *)(pvars + 0xEC), &first, &second);
        func_0011B2E8(D_L03_001E1228, D_L03_001DD158, first, second);
    } else {
        func_0011B2E8(D_L03_001E1228, func_00381FF0(0x1921));
    }
}
/* localdecomp:end func_L03_00330380 */

/* localdecomp:start func_L03_00330438 */
typedef struct S_00330438 { u8 pad00[0x20]; s32 f20; u8 pad24[0x28-0x24]; } S_00330438;
typedef struct S_00330438b { u8 pad00[0x68]; u8 *f68; } S_00330438b;
extern S_00330438 D_L03_002AE4D0_00330438[];
extern u8 D_001DD108_sda;
__asm__(".extern D_001DD108_sda, 1");
extern u8 D_001DD109_sda;
__asm__(".extern D_001DD109_sda, 1");
extern s32 func_00381FF0(s32);
extern void func_L01_00516FD8_00330438(s32, s32);
extern s32 func_L01_005170B8(s32, s32);
/* Writes the names of the challenges set in mask into the menu rows that are in view, counting
   rows in c, and stores the one under the cursor in pvars+0xFF. */
void func_L03_00330438(S_00330438b *console, s16 mask, s32 *row, s32 color) {
    u8 *pvars = console->f68;
    s32 i;
    for (i = 0; i < 9; i++) {
        if ((mask >> i) & 1) {
            s32 visible_row = *row - D_001DD108_sda;
            if ((u32)visible_row < 5) {
                s32 element = visible_row + 0x470024;
                s32 text = func_00381FF0(D_L03_002AE4D0_00330438[i].f20);
                func_L01_00516FD8_00330438(element, text);
                func_L01_005170B8(element, color);
                if (*row == D_001DD109_sda) pvars[0xFF] = i;
            }
            *row = *row + 1;
        }
    }
}
/* localdecomp:end func_L03_00330438 */

/* localdecomp:start func_L03_00330530 */
/* localdecomp:start func_L03_00330530 */
typedef struct S_00330530 { u8 pad00[0x68]; u8 *f68; } S_00330530;
extern s32 func_00381FF0(s32);
extern void func_0011B2E8();
extern void func_003910C0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_0038FA18(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void func_0038C3B0(s32, s32, s32, s32, s32, s32);
extern void func_L01_00436020(s32, s32, f32, f32, f32, f32);
extern u8 D_L03_001DD168[];
extern u8 D_L03_001DD170[];
extern f32 D_L03_001E0B24;
extern s32 D_L03_001E0B20;
extern s32 D_001D4BC8;
__asm__(".extern D_001D4BC8, 16");
extern s32 D_L03_001D64E8;

static __inline__ s32 scale_00330530(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)(v * D_L03_001E0B24 + 0.5f + (D_L03_001E0B20 == 1 ? z0 : z1));
}

/* Draws the result message box of a finished challenge: the bolt prize, or another text when
   pvars+0x108 is -2 or 0. Draws nothing when it is -1. */
void func_L03_00330530(S_00330530 *console) {
    char buf[0x400];
    u16 m[16];
    s32 *pvars = (s32 *)console->f68;
    s32 prize = pvars[0x108 / 4];
    s32 h, w;

    if (prize == -1) return;
    if (prize == -2) {
        func_0011B2E8(buf, D_L03_001DD168, func_00381FF0(0x269));
    } else if (prize == 0) {
        func_0011B2E8(buf, D_L03_001DD168, func_00381FF0(0x58B));
    } else {
        u8 *fmt = D_L03_001DD170;
        s32 a = func_00381FF0(0x269);
        s32 b = func_00381FF0(0x125C);
        s32 c = func_00381FF0(0x282);
        func_0011B2E8(buf, fmt, a, b, pvars[0x108 / 4], c);
    }
    m[12] = 2;
    m[13] = 2;
    func_003910C0((s16 *)m, scale_00330530(256.0f), scale_00330530(384.0f), D_001D4BC8 - 0x90, D_001D4BC8 + 0x90, D_001D4BC8, 0x140, 0x10, 0x27);
    func_0038FA18(m, 0x8066CCFFL, buf, -1, 0x80000000UL, 1.0f, 1.0f);
    w = ((s16)m[6] >> 1) + 8;
    h = ((s16)m[7] >> 1) + 8;
    func_0038C3B0(((s16)m[5]) - h, ((s16)m[5]) + h, ((s16)m[4]) - w, ((s16)m[4]) + w, 0x33, 0x331465B7);
    func_L01_00436020(0x33, 0x332299DE, (s16)m[5] - h, (s16)m[5] + h, (s16)m[4] - w, (s16)m[4] + w);
    m[9] &= 0xFFFB;
    func_0038FA18(m, 0x8066CCFFL, buf, -1, 0x80000000UL, 1.0f, 1.0f);
    D_L03_001D64E8 = 1;
}
/* localdecomp:end func_L03_00330530 */
/* localdecomp:end func_L03_00330530 */

/* localdecomp:start func_L03_003307D0 */
#include "vu0.h"
/* the quad descriptor of func_003D2DA0, laid out as in func_L05_003B27F8 */
typedef struct {
    vu0_v4 v[4];
    s32 color[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} Q_003307D0;
typedef struct { u8 pad0[0xE0]; f32 scroll[2]; u8 padE8[0xFC - 0xE8]; u8 bFC; } S_003307D0;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_003307D0 *p68; } A_003307D0;
extern f32 D_001DD110_sda[2];
__asm__(".extern D_001DD110_sda, 8");
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_003D2DA0(void *, s32, s32);

/* corner i of the quad: 0 and 1 on the left, 1 and 3 at the top */
static __inline__ s32 left_003307D0(s32 i) { return i < 2; }
static __inline__ s32 top_003307D0(s32 i) { return i & 1; }

/* Draws a large flat four-cornered surface centered on the moby (corners 75 units out along x
   and y): a still layer and then a scrolling one. */
void func_L03_003307D0(void *moby_arg) {
    A_003307D0 *moby = moby_arg;
    S_003307D0 *pvars = moby->p68;
    vu0_v4 pos;
    Q_003307D0 quad;
    f32 offset[4];
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    for (i = 0; i < 2; i++) {
        pvars->scroll[i] = pvars->scroll[i] + D_001DD110_sda[i] * 1.2f;
        if (pvars->scroll[i] > 1.0f) pvars->scroll[i] = pvars->scroll[i] - 1.0f;
    }
    pos = moby->pos;
    quad.x78 = func_00389598(pvars->bFC + 0x64);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x800000006AL;
    quad.x70 = 0;
    quad.color[3] = (s32)0xFFFF8040;
    quad.color[2] = (s32)0xFFFF8040;
    quad.color[1] = (s32)0xFFFF8040;
    quad.color[0] = (s32)0xFFFF8040;
    for (j = 0; j < 4; j++) {
        if (left_003307D0(j)) quad.uv[j][0] = -7.0f; else quad.uv[j][0] = 7.0f;
        if (top_003307D0(j)) quad.uv[j][1] = -7.0f; else quad.uv[j][1] = 7.0f;
    }
    for (k = 0; k < 4; k++) {
        qzero(offset);
        {
            s32 axis = (u32)(k - 1) < 2;
            f32 sign = left_003307D0(k) ? 1.0f : -1.0f;
            offset[axis] = sign * 75.0f;
        }
        vec_add_ab(&quad.v[k], &pos, offset);
    }
    func_003A9440(0x47, 0x51001);
    func_003D2DA0(&quad, 0, 0);
    quad.x78 = func_00389598(pvars->bFC + 0x64);
    quad.x88 = 0x8000000058L;
    for (m = 0; m < 4; m++) {
        quad.uv[m][0] = pvars->scroll[0] + (left_003307D0(m) ? -6.0f : 6.0f);
        quad.uv[m][1] = pvars->scroll[1] + (top_003307D0(m) ? -6.0f : 6.0f);
    }
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L03_003307D0 */

/* localdecomp:start func_L03_00330A58 */
extern void func_L03_00330B18(void *p, s32 n, f32 a, f32 b);

/* Draw callback for the section-opening effect: draws both beam sets, growing with the effect
   timer and fading during its second half. */
void func_L03_00330A58(void *console) {
    u8 *pvars;
    f32 radius;
    f32 alpha;
    f32 t;

    pvars = *(u8 **)((u8 *)console + 0x68);
    if (1.0f < ((S_00330A58 *)pvars)->f0F8) {
        radius = 6.0f;
    } else {
        radius = ((S_00330A58 *)pvars)->f0F8 * 6.0f;
    }
    t = 2.0f - ((S_00330A58 *)pvars)->f0F8;
    if (1.0f < t) {
        alpha = 1.0f;
    } else {
        alpha = t;
    }
    func_L03_00330B18(console, 0, radius, alpha);
    func_L03_00330B18(console, 1, radius, alpha);
}
/* localdecomp:end func_L03_00330A58 */

/* localdecomp:start func_L03_00330B18 */
typedef struct S_00330B18b { u8 pad00[0xF7]; u8 fF7; u8 padF8[5]; u8 fFD; } S_00330B18b;
typedef struct S_00330B18a { u8 pad00[0x68]; S_00330B18b *f68; } S_00330B18a;
typedef struct S_00330B18c { u8 pad[0x40]; s32 c0; s32 c1; s32 c2; s32 c3; s32 z0; s32 z1; s32 z2; f32 g0; f32 g1; s32 z3; f32 g2; f32 g3; } S_00330B18c;
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_L03_00330CD0_00330B18(void *a, void *b, s32 n, f32 x, f32 y, f32 z, f32 w);
/* Draws one beam set (n is 0 or 1) over the sections that have just opened. */
void func_L03_00330B18(void *console, s32 n, f32 radius, f32 alpha) {
    S_00330B18a *console_obj = console;
    S_00330B18b *pvars = console_obj->f68;
    S_00330B18c quad;
    char buf[32];
    s32 color;
    f32 from, to;
    func_003D93B0(&quad, pvars->fFD + 100, 1, 128);
    color = ((s32)(alpha * 64.0f) << 24) | 0xFF2020;
    quad.c1 = color; quad.c0 = color;
    quad.c3 = 0xFF2020; quad.c2 = 0xFF2020;
    quad.z0 = 0; quad.z1 = 0; quad.z2 = 0;
    quad.g0 = 1.0f; quad.g1 = 1.0f; quad.z3 = 0; quad.g2 = 1.0f; quad.g3 = 1.0f;
    if (pvars->fF7 & 0x10) {
        from = 10.5f; if ((pvars->fF7 >> n) & 1) from = 22.83f;
        to = -10.5f; if ((pvars->fF7 >> (n + 2)) & 1) to = -22.83f;
        func_L03_00330CD0_00330B18(console_obj, &quad, n, radius, alpha, from, to);
    } else {
        if ((pvars->fF7 >> n) & 1) func_L03_00330CD0_00330B18(console_obj, &quad, n, radius, alpha, 10.5f, 22.83f);
        if ((pvars->fF7 >> (n + 2)) & 1) func_L03_00330CD0_00330B18(console_obj, &quad, n, radius, alpha, -10.5f, -22.83f);
    }
}
/* localdecomp:end func_L03_00330B18 */

/* localdecomp:start func_L03_00330CD0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct S_00330CD0 { f32 a[4]; f32 b[4]; } S_00330CD0;
extern void func_L03_00330DC0(void *a, s32 i, f32 b, f32 c);
extern f32 func_0038DB00(f32, f32);
/* Places a beam's two end points at offsets c and d along axis i from the source position and
   draws the arch at angle b times a quarter turn, plus its mirror image while b is not 1. */
void func_L03_00330CD0(u128_t *source, S_00330CD0 *quad, s32 axis, f32 radius, f32 progress, f32 from, f32 to) {
    f32 angle = progress * 1.5707964f;
    *(u128_t *)quad->a = source[1];
    quad->a[axis] += from;
    *(u128_t *)quad->b = source[1];
    quad->b[axis] += to;
    func_L03_00330DC0(quad, axis, radius, angle);
    if (progress != 1.0f) {
        func_L03_00330DC0(quad, axis, radius, func_0038DB00(3.1415927f, angle));
    }
}
/* localdecomp:end func_L03_00330CD0 */

/* localdecomp:start func_L03_00330DC0 */
#include "vu0.h"
typedef struct { f32 f[4]; } __attribute__((aligned(16))) V_00330DC0;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);
/* Draws a beam quad twice, with its two edges offset from the end points by a vector at angle c
   around the beam axis: first at radius b, then 0.66 of it. */
void func_L03_00330DC0(void *quad, s32 axis, f32 radius, f32 angle) {
    V_00330DC0 offset;
    f32 k;
    f32 *q = &offset.f[1 - axis];
    qzero(&offset);
    k = radius * 0.66f;
    *q = func_0038D098(angle);
    offset.f[2] = func_0038D0B0(angle);
    func_0038CF68(&offset, &offset, radius);
    vec_add_ba((u8 *)quad + 0x20, quad, &offset);
    vec_add_ba((u8 *)quad + 0x30, (u8 *)quad + 0x10, &offset);
    func_003D2DA0(quad, 0, 0);
    func_0038CF68(&offset, &offset, k);
    vec_add_ba((u8 *)quad + 0x20, quad, &offset);
    vec_add_ba((u8 *)quad + 0x30, (u8 *)quad + 0x10, &offset);
    func_003D2DA0(quad, 0, 0);
}
/* localdecomp:end func_L03_00330DC0 */

/* localdecomp:start func_L03_00330EC8 */
#include "vu0.h"
typedef struct S_00330EC8b { u8 pad00[0xF7]; u8 fF7; f32 fF8; } S_00330EC8b;
typedef struct S_00330EC8a { u8 pad00[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_00330EC8b *f68; } S_00330EC8a;
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* 0 or 1 at random */
static __inline__ s32 coin_00330EC8(void) {
    return func_00382468(2);
}

/* 1 or -1: the sign sg, or a random one when sg is -1 */
static __inline__ s32 rsign_00330EC8(s32 sg) {
    s32 s;

    if (sg == -1 ? coin_00330EC8() : sg) {
        s = 1;
    } else {
        s = -1;
    }
    return s;
}

/* the axis ax, or a random one (x or y) when ax is -1 */
static __inline__ s32 pick_00330EC8(s32 ax) {
    s32 k;

    if (ax == -1) {
        k = coin_00330EC8();
    } else {
        k = ax;
    }
    return k;
}

/* a random length between lo and hi, with sign s */
static __inline__ f32 rand_len_00330EC8(f32 lo, f32 hi, s32 s) {
    f32 d = func_003824E0(lo, hi);

    return d * (f32)s;
}

/* Throws random sparks along the sections that have just opened: four per door section and eight
   for the ring, fewer in height as the effect ends. */
void func_L03_00330EC8(void *console) {
    S_00330EC8a *moby = console;
    S_00330EC8b *pvars = moby->f68;
    vu0_v4 offset;
    f32 t;
    f32 spread;
    f32 lo;
    f32 hi;
    s32 section;
    s32 spark;
    s32 n;
    s32 axis;
    s32 side;

    t = 2.0f - pvars->fF8;
    if (1.0f < t) {
        spread = 1.0f;
    } else {
        spread = t;
    }
    for (section = 0; section < 5; section++) {
        n = 4;
        if (!((pvars->fF7 >> section) & 1)) continue;
        if (section == 4) {
            n = 8;
            lo = 0.0f;
            hi = 10.5f;
            axis = -1;
            side = -1;
        } else {
            lo = 10.5f;
            hi = 22.83f;
            axis = section % 2;
            side = 1 - section / 2;
        }
        for (spark = 0; spark < n; spark++) {
            f32 *q;

            {
                s32 k = pick_00330EC8(axis);
                s32 s = rsign_00330EC8(side);

                qzero(&offset);
                q = &(&offset.x)[k];
                *q = rand_len_00330EC8(lo, hi, s);
            }
            {
                vu0_v4 w;

                vec_add_ab(&w, &moby->pos, &offset);
                {
                    vu0_v4 u;

                    {
                        f32 r = func_00382538();

                        func_00382760(&u, 0.40000004f, r, func_003824E0(1.0f, spread) * 1.5707964f);
                    }
                    func_L01_00474078(&w, &u, 0x11, 0.08f, 2.0f, 1.5f, 1.0f, 0x80FF2020, 0x80404040, 10, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_00330EC8 */
