#include "common.h"

typedef struct {
    int f0;
    char pad[64];
} S_002EA318;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} Entry_00483CD8;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} E_4858E8;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} S_002C5640;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} Ent4876B0;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct VObj_487AC0 VObj_487AC0;
typedef struct {
    u8 pad[12];
    void (*fn)(VObj_487AC0 *self);
} VTbl_487AC0;
struct VObj_487AC0 {
    s32 pad;
    VTbl_487AC0 *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern void func_L01_00517748(s32);
extern s32 func_L01_0047EBE0(void);
extern Obj *func_003B42F8(s32);
extern void func_003BB468(s32);
extern void func_003A2750(s32);
extern s32 func_00381FF0(s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern void func_003BB468(s32 a0);
extern void func_003A2750(s32 a0);
extern int func_0011B2E8(char *, char *, ...);
extern u8 *D_001D52FC;
extern s32 func_003A5348(s32, s32, s32);
extern s32 D_001D545C;
extern s32 func_003B9BD0(s32);
extern void func_003BB0E8(s32);
extern void func_L01_0048B338(void);

/* localdecomp:start func_L01_0048AF28 */

extern Ent4876B0 D_L01_00233DD8[];
extern s32 D_L01_001D8A2C;
extern u8 *func_L01_00438D40(s32);

/* Selects in the planet list the visitable entry for the level of the first record in
   D_00143B30, probably the current objective. */
void func_L01_0048AF28(void) {
    u8 *objective = func_L01_00438D40(-1);
    s32 level = *objective - 1;
    s32 i;
    if (objective == 0) return;
    for (i = 0; i < 60; i++) {
        if (D_L01_00233DD8[i].id != level) continue;
        if (!D_L01_00233DD8[i].flag) continue;
        D_L01_001D8A2C = i;
        break;
    }
}
/* localdecomp:end func_L01_0048AF28 */

/* localdecomp:start func_L01_0048AFB8 */
extern int func_0011B2E8(char *, char *, ...);
extern u8 *func_L01_00438D40(s32);
extern Ent4876B0 D_L01_00233DD8[];

extern s32 D_L01_001D8A34;
extern char D_L01_00233E2D[];
extern char D_L01_001D8BA8[];
extern s32 func_L01_00438DD8(s32);
extern u8 *func_L01_00437B38(s32);
extern s32 func_00381FF0(s32);

/* Writes into planet table entry i the text of that level's objective, looked up in the two
   96-record lists, or an empty string if there is none. */
void func_L01_0048AFB8(s32 index) {
    s32 level;
    s32 record;
    u8 *info;

    if (D_L01_001D8A34 < 0) {
        return;
    }
    level = ((Slot_00487740 *)&D_L01_00233DD8)[index].obj;
    record = ((s32 (*)(s32))func_L01_00438D40)(level);
    if (record == 0) {
        record = func_L01_00438DD8(level);
    }
    if (record != 0) {
        info = func_L01_00437B38(record);
    } else {
        info = 0;
    }
    if (info != 0) {
        record = func_00381FF0(*(s16 *)(info + 8));
        ((void (*)(char *, char *, s32))func_0011B2E8)(D_L01_00233E2D + index * 176, D_L01_001D8BA8, record);
        return;
    }
    ((Slot_00487740 *)&D_L01_00233DD8)[index].name[0] = 0;
}
/* localdecomp:end func_L01_0048AFB8 */

/* localdecomp:start func_L01_0048B080 */
typedef struct {
    s32 id;
    u8 flag;
    char text[0xAB];
} E_0048B080;
typedef struct { s32 w0; s32 w4; } T_0048B080;
extern void *func_0011A264(void *, s32, s32);
extern s32 func_003BB118(s32);
typedef struct {
    s32 base;
    s32 end;
    s32 slot[6];
} B_0048B080;
extern B_0048B080 D_L01_001E08B0 __attribute__((section(".sdata")));
extern s32 D_L01_001D8A3C;
extern E_0048B080 D_L01_00233DD8_0048B080[];
extern T_0048B080 D_L01_002E9DC0_0048B080[];
extern s32 func_00381FF0(s32);
extern int func_0011B2E8(char *, char *, ...);
extern void func_L01_0048AFB8(s32);

/* Hands out the map page's small text buffers, then writes each listed planet's title into the
   planet table and adds its objective text. */
void func_L01_0048B080(void) {
    char fmt[32];
    s32 buffer;
    s32 i;
    s32 title;

    func_0011A264(fmt, 0, 32);
    buffer = func_003BB118(0);
    D_L01_001E08B0.base = buffer;
    buffer += 0x10;
    for (i = 0; i < 6; i++) {
        D_L01_001E08B0.slot[i] = buffer;
        buffer += 0x20;
    }
    D_L01_001E08B0.end = buffer;
    for (i = 0; i < D_L01_001D8A3C; i++) {
        s32 level = D_L01_00233DD8_0048B080[i].id;
        if (level == 1 || level == 2 || level == 4 || level == 8 || level == 27 || level == 28 || level == 9 || level == 29 ||
            level == 5 || level == 13 || level == 23 || level == 10 || level == 18 || level == 14) {
            title = level > 0 ? D_L01_002E9DC0_0048B080[level % 60].w4 : D_L01_002E9DC0_0048B080[1].w4;
        } else {
            title = level > 0 ? D_L01_002E9DC0_0048B080[level % 60].w0 : D_L01_002E9DC0_0048B080[1].w0;
        }
        if (title != 0) {
            fmt[0] = '%';
            fmt[1] = 's';
            fmt[2] = 0;
            func_0011B2E8(D_L01_00233DD8_0048B080[i].text, fmt, func_00381FF0(title));
        } else {
            fmt[0] = ' ';
            fmt[1] = 0;
            func_0011B2E8(D_L01_00233DD8_0048B080[i].text, fmt);
        }
        func_L01_0048AFB8(i);
    }
}
/* localdecomp:end func_L01_0048B080 */

/* localdecomp:start func_L01_0048B270 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
} S_160C40_0048B270;
extern S_160C40_0048B270 D_00160C40;
extern s32 D_L01_001D8A40_0048B270;
extern s32 D_L01_001D8A44_0048B270;
extern s32 D_L01_001D8A48_0048B270;
extern s32 D_L01_001D8A4C_0048B270;
extern s32 D_L01_001D8A50_0048B270;
extern s32 D_L01_001D8A54_0048B270;
extern void *func_003BB3A8(s32);
extern Obj *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);

/* Takes the planet map page's buffers and sets up its three image loaders. */
void func_L01_0048B270(void) {
    s32 half_size = 0x9600;
    D_L01_001D8A40_0048B270 = (s32)func_003BB3A8(1);
    D_L01_001D8A44_0048B270 = (s32)func_003BB3A8(1);
    D_L01_001D8A48_0048B270 = (s32)func_003BB3A8(0);
    D_L01_001D8A4C_0048B270 = D_L01_001D8A48_0048B270 + half_size;
    D_L01_001D8A50_0048B270 = (s32)func_003BB3A8(0);
    D_L01_001D8A54_0048B270 = D_L01_001D8A50_0048B270 + half_size;
    func_003B4528(func_003B42F8(0), D_L01_001D8A40_0048B270, D_L01_001D8A44_0048B270, D_00160C40.f4954, (s32)&D_00160C40 + 0x6C68);
    func_003B4528(func_003B42F8(1), D_L01_001D8A48_0048B270, D_L01_001D8A4C_0048B270, D_00160C40.f4954, (s32)&D_00160C40 + 0x6C78);
    func_003B4528(func_003B42F8(2), D_L01_001D8A50_0048B270, D_L01_001D8A54_0048B270, D_00160C40.f4954, (s32)&D_00160C40 + 0x7080);
}
/* localdecomp:end func_L01_0048B270 */

/* localdecomp:start func_L01_0048B338 */
extern Obj *func_003B42F8(s32);

extern s32 D_L01_001D8A40;
extern s32 D_L01_001D8A44;
extern s32 D_L01_001D8A48;
extern s32 D_L01_001D8A50;
extern s32 D_L01_001D8A6C;

extern void func_003BB468(s32 a);
extern void func_003A4F28(s32 a);
extern void func_003A2750(s32 a);

/* Frees the planet map page's buffers, stops its looping sound if one plays, calls the release
   method of the three image loaders and resets the menu state with func_003A2750. */
void func_L01_0048B338(void) {
    VObj_487AC0 *loader;
    func_003BB468(D_L01_001D8A40);
    func_003BB468(D_L01_001D8A44);
    func_003BB468(D_L01_001D8A48);
    func_003BB468(D_L01_001D8A50);
    if (D_L01_001D8A6C != -1) {
        func_003A4F28(D_L01_001D8A6C);
        D_L01_001D8A6C = -1;
    }
    loader = ((VObj_487AC0 * (*)(s32 i))func_003B42F8)(0);
    loader->vtbl->fn(loader);
    loader = ((VObj_487AC0 * (*)(s32 i))func_003B42F8)(1);
    loader->vtbl->fn(loader);
    loader = ((VObj_487AC0 * (*)(s32 i))func_003B42F8)(2);
    loader->vtbl->fn(loader);
    func_003A2750(1);
}
/* localdecomp:end func_L01_0048B338 */

/* localdecomp:start func_L01_0048B3F0 */
extern Ent4876B0 D_L01_00233DD8[];
extern char D_L01_00233E2D[];
extern s32 D_L01_001D8A2C;
extern s32 D_L01_001D8A34;
extern char *D_L01_001E08B0_0048B3F0[] __attribute__((section(".sdata")));
extern char D_L01_001D8BB0[];
extern s32 func_L01_004527A0(s32);
extern s32 func_L01_004527F0(s32);
extern int func_0011B2E8(char *, char *, ...);
extern s32 func_L01_00516FD8(s32, void *);

/* Updates the map page's texts for the selected planet: its collected count out of the total
   (probably titanium bolts), adding the levels that belong to the same planet, and its
   objective. */
void func_L01_0048B3F0(void) {
    s32 collected = func_L01_004527A0(D_L01_00233DD8[D_L01_001D8A2C].id);
    s32 total = func_L01_004527F0(D_L01_00233DD8[D_L01_001D8A2C].id);

    switch (D_L01_00233DD8[D_L01_001D8A2C].id) {
    case 3:
        collected += func_L01_004527A0(6);
        total += func_L01_004527F0(6);
        break;
    case 8:
        collected += func_L01_004527A0(0x1B);
        total += func_L01_004527F0(0x1B);
        collected += func_L01_004527A0(0x1C);
        total += func_L01_004527F0(0x1C);
        break;
    case 9:
        collected += func_L01_004527A0(0x1D);
        total += func_L01_004527F0(0x1D);
        break;
    case 13:
        collected += func_L01_004527A0(0x17);
        total += func_L01_004527F0(0x17);
        break;
    case 16:
        collected += func_L01_004527A0(0x1A);
        total += func_L01_004527F0(0x1A);
        break;
    case 20:
        collected += func_L01_004527A0(0x16);
        total += func_L01_004527F0(0x16);
        break;
    }
    func_0011B2E8(D_L01_001E08B0_0048B3F0[0], D_L01_001D8BB0, collected, total);
    func_L01_00516FD8(0x13000A, D_L01_001E08B0_0048B3F0[0]);
    func_L01_00516FD8(0x130005, D_L01_00233E2D + D_L01_001D8A34 * 0xB0);
}
/* localdecomp:end func_L01_0048B3F0 */

/* localdecomp:start func_L01_0048B588 */
typedef struct {
    s32 id;
    u8 flag;
    u8 pad5[0xA7];
    void (*fn)(void *, s32);
} S_0048B588;

typedef struct {
    u8 pad[0x1C4];
    s32 x1C4;
} P_0048B588;

extern S_0048B588 D_L01_00233DD8_0048B588[];
extern s32 D_L01_001D8A34;
extern s32 D_L01_001D8A28;
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern s32 func_003A5348(s32, s32, s32);
extern void func_003BB0E8(s32);
extern s32 func_L01_0048EE70(void);
extern s32 func_L01_00495030(void);
extern void func_L01_0048D930(s32, s32);
extern void func_L01_00516090_0048B588(void *);
extern void func_L01_00517748(s32);
extern s32 func_L01_0047EBE0(void);

/* Handles the planet list's input: cross chooses the entry, square opens another screen, and
   start, select or triangle leave. Also keeps the seven-row scroll window around the selection. */
void func_L01_0048B588(void *screen) {
    s32 sound;
    D_L01_001D8A34 = func_003B9C58(func_003B9BD0(0));
    if (((P_0048B588 *)D_001D52FC)->x1C4 & 0x40) {
        s32 index = D_L01_001D8A34;
        if (D_L01_00233DD8_0048B588[index].flag && D_L01_00233DD8_0048B588[index].fn) {
            D_L01_00233DD8_0048B588[index].fn(screen, D_L01_00233DD8_0048B588[index].id);
            sound = 4;
        } else {
            sound = 1;
        }
        func_003A5348(sound, 0, 0);
    } else if (((P_0048B588 *)D_001D52FC)->x1C4 & 0x80) {
        func_003A5348(4, 0, 0);
        func_L01_00517748(func_L01_0048EE70());
        func_L01_0048D930(1, -1);
        func_L01_00516090_0048B588(screen);
    }
    if (D_L01_001D8A34 < D_L01_001D8A28) {
        D_L01_001D8A28 = D_L01_001D8A34;
    } else if (D_L01_001D8A34 >= D_L01_001D8A28 + 7) {
        D_L01_001D8A28 = D_L01_001D8A34 - 6;
    }
    if (D_L01_001D8A28 < 0) {
        D_L01_001D8A28 = 0;
    }
    if (((P_0048B588 *)D_001D52FC)->x1C4 & 0x910) {
        if (D_001D545C == 12 || D_001D545C == 18) {
            func_003A5348(5, 0, 0);
            func_L01_00517748(func_L01_00495030());
            func_L01_00516090_0048B588(screen);
        } else {
            func_003BB0E8(D_001D545C);
            func_L01_00517748(func_L01_0047EBE0());
            func_003A5348(20, 0, 0);
            func_L01_00516090_0048B588(screen);
        }
    }
}
/* localdecomp:end func_L01_0048B588 */
