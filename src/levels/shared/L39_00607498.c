#include "common.h"

/* localdecomp:start func_L39_00607498 */
extern void *func_L01_004CD738(void *);
extern u8 *func_L39_00606D28(u8 *);
extern void func_00128BF0(void *, ...);
extern void func_003A26F0(void *, s32, s32);
extern void func_L39_00602108(s32 *, u32, s32, s32);
extern void func_0011D534(void *, s32, s32);
extern void func_001264E0(s32);
extern s16 func_L39_005C2B10(s32);
extern void func_L39_00602010(s32 *);
extern void func_L39_00606E40(u8 *, s32, s32);
extern void *func_L39_00602240(void);
extern s32 func_003B43B0(s32);
extern s32 func_L39_005DBEE8(s32 *, s32, s32);
extern s32 *func_L39_0059E7C8(void);
typedef struct { s32 offset, size; } E_00607498;
typedef struct { u8 pad0[0x4954]; s32 base; u8 pad1[0x1870]; E_00607498 first; u8 pad2[0x810]; E_00607498 tbl[400]; } G_00607498;
typedef struct { u8 c[8]; } N_00607498;
typedef struct S_00607498 {
    u8 *end;
    s32 zero[0x1C20];
    u8 pad7084[0xC];
    u8 pool[0x18C00];
    u8 sub0[0x18];
    u8 sub1[0x50F0];
    s32 f24D98, f24D9C, f24DA0, f24DA4, f24DA8;
    u8 pad24DAC[8];
    s32 f24DB4, f24DB8, f24DBC;
    u8 buf0[0x20];
    u8 buf1[0x100];
} S_00607498;
extern G_00607498 D_001F0A00;
extern N_00607498 D_L39_00245718[];
extern u8 D_L39_002456F8[];
extern s32 D_L39_002412DC;
extern s32 D_L39_00242CC0;
extern S_00607498 *D_L39_00242A50;

/* Constructs the multiplayer GUI in the buffer obj: clears its memory, constructs the pool and
   widgets, loads the 3D widget archive, initializes the GUI and loads further images from disc
   for the level. Returns obj. */
S_00607498 *func_L39_00607498(S_00607498 *gui, void *log_value) {
    s32 i;
    s32 *words;
    s32 nmaps;
    s32 unpacker;
    N_00607498 name;
    u32 j;
    s32 arena_end;
    s32 retry;

    words = &gui->zero[0];
    for (i = 0x707; i != -1; i--) {
        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
        words += 4;
    }
    func_L01_004CD738(gui->sub0);
    func_L39_00606D28(gui->sub1);
    func_00128BF0(D_L39_002456F8, log_value);
    D_L39_00242A50 = gui;
    arena_end = (s32)gui + 0x24EE0;
    gui->end = (u8 *)((arena_end + 3) & ~3);
    gui->f24D98 = 0x24EE0;
    func_003A26F0(gui->pool, D_001F0A00.first.offset + D_001F0A00.base, D_001F0A00.first.size);
    func_L39_00602108((s32 *)gui->sub0, 0x10, (s32)gui->zero, 0x7080);
    gui->f24D9C = 0;
    gui->f24DA0 = 0;
    gui->f24DA4 = 0;
    gui->f24DA8 = 0;
    gui->f24DB4 = 0;
    gui->f24DB8 = 0;
    gui->f24DBC = 0;
    func_0011D534(gui->buf0, 0, 0x20);
    func_0011D534(gui->buf1, 0, 0x100);
    func_001264E0(0);
    do {
        retry = 0;
        name = D_L39_00245718[0];
        for (j = 0; j < 8; j++) {
        }
        func_L39_005C2B10(1);
        func_L39_00602010((s32 *)gui->pool);
    } while (retry);
    nmaps = 10;
    func_L39_00606E40(gui->sub1, (s32)gui, (s32)gui->sub0);
    if (D_001F0A00.tbl[D_L39_002412DC % nmaps].size != 0) {
        func_003A26F0(((void *(*)(s32))func_L39_00602240)(D_001F0A00.tbl[D_L39_002412DC % nmaps].size << 11), D_001F0A00.tbl[D_L39_002412DC % nmaps].offset + D_001F0A00.base, D_001F0A00.tbl[D_L39_002412DC % nmaps].size);
        unpacker = func_003B43B0(0);
        func_L39_005DBEE8((s32 *)unpacker, (s32)((void *(*)(s32))func_L39_00602240)(0), 0);
    } else {
        func_L39_005DBEE8((s32 *)func_003B43B0(0), 0, 0);
    }
    if (D_L39_00242CC0 >= 2) {
        func_003A26F0(((s32 *(*)(s32))func_L39_0059E7C8)(D_001F0A00.tbl[312].size << 11), D_001F0A00.tbl[312].offset + D_001F0A00.base, D_001F0A00.tbl[312].size);
        unpacker = func_003B43B0(1);
        func_L39_005DBEE8((s32 *)unpacker, (s32)((s32 *(*)(s32))func_L39_0059E7C8)(0), 0);
        unpacker = func_003B43B0(2);
        func_L39_005DBEE8((s32 *)unpacker, (s32)((s32 *(*)(s32))func_L39_0059E7C8)(0), 0);
    } else {
        func_L39_005DBEE8((s32 *)func_003B43B0(1), 0, 0);
        func_L39_005DBEE8((s32 *)func_003B43B0(2), 0, 0);
    }
    return gui;
}
/* localdecomp:end func_L39_00607498 */

LINKER_REMNANT("asm/levels", func_L39_006077E0);
