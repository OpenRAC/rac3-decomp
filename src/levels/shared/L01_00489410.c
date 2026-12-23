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
extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u8 D_001425C0[];
extern Entry_00483CD8 D_L01_002C5600[];
extern s32 func_L01_00517190(s32, s32);
extern u8 D_00142CA0[];
extern void func_L01_00516AA0(s32, s32, s32);
extern Obj *func_003B42F8(s32);
extern void func_003BB468(s32);
extern void func_003A2750(s32);
extern void func_003BB468(s32 a0);
extern void func_003A2750(s32 a0);
extern s32 D_L01_001D8790;
extern s32 D_L01_001D8844;
extern s32 D_L01_001D87A0[2];
extern s32 D_L01_001D87C0[2];
extern s32 func_L01_00487F78(s32, s32, s32);
extern s32 func_L01_00516D60(s32, s32);
extern s32 D_L01_001D8848;
extern s32 D_L01_001D8838;
extern s32 D_L01_001D883C;

/* localdecomp:start func_L01_00489410 */
extern u8 *func_L01_004881F0_00489410(u8 *a0, s32 a1, s32 a2);
extern u8 D_00142CA0[];
extern f32 D_L01_001D88C8_00489410;
extern f32 D_L01_001D88CC_00489410;
extern int func_L01_00487F78_00489410(int, int, int);
extern void func_L01_00516AA0_00489410(int, int, int);
extern void func_L01_004784C0_00489410(s32, s32, f32, f32);

/* Updates the progress bar under every cell of the quick select weapon grid, hiding it for
   weapons not owned. */
void func_L01_00489410(void) {
    int row;
    int column;
    int item;
    int bar_id;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 5; column++) {
            bar_id = ((int (*)(int, int, int))func_L01_004881F0_00489410)(0x19004D, column, row);
            item = func_L01_00487F78_00489410(0, column, row);
            if (D_00142CA0[item] != 0) {
                func_L01_00516AA0_00489410(bar_id, 1, 1);
                func_L01_004784C0_00489410(item, bar_id, D_L01_001D88C8_00489410, D_L01_001D88CC_00489410);
            } else {
                func_L01_00516AA0_00489410(bar_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00489410 */

/* localdecomp:start func_L01_004894F8 */
extern s32 D_L01_001D8838;
extern s32 D_L01_001D8848;
extern s32 D_L01_001D883C;
extern s32 D_L01_001D8790;
extern s32 D_L01_001D87A0[2];
extern s32 D_L01_001D87C0[2];
extern s32 D_L01_001D8844;
extern u8 D_00142CA0[];
extern s32 func_L01_00487F78(s32, s32, s32);
/* Puts the item under the grid cursor into the current slot of the ring being edited, removing
   any other copy of it from that ring, and advances the ring cursor. Does nothing for an empty
   or unowned cell. */
void func_L01_004894F8(void) {
    s32 item;
    s32 slot;
    item = func_L01_00487F78(D_L01_001D8848, D_L01_001D8838, D_L01_001D883C);
    switch (D_L01_001D8790) {
    case 0:
        if (item == 0 || D_00142CA0[item] == 0) {
            break;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_L01_001D87A0[slot] == item) {
                D_L01_001D87A0[slot] = 0;
            }
        }
        D_L01_001D87A0[D_L01_001D8844] = item;
        D_L01_001D8844++;
        break;
    case 1:
        if (item == 0 || D_00142CA0[item] == 0) {
            break;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_L01_001D87C0[slot] == item) {
                D_L01_001D87C0[slot] = 0;
            }
        }
        D_L01_001D87C0[D_L01_001D8844] = item;
        D_L01_001D8844++;
        break;
    }
}
/* localdecomp:end func_L01_004894F8 */

/* localdecomp:start func_L01_004895E8 */
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 D_L01_001D8844_004895E8;
__asm__(".extern D_L01_001D8844_004895E8, 4");
extern s32 D_L01_001D8790_004895E8;
__asm__(".extern D_L01_001D8790_004895E8, 4");
extern s32 func_003A5348(s32, s32, s32);
extern void func_L01_004894F8_004895E8(void);
extern s32 func_L01_00487EB0_004895E8(void);
extern s32 func_L01_0048D8D8_004895E8(void);
extern s32 func_L01_00489FD0_004895E8(void);
extern void func_L01_00517748_004895E8(s32);
extern void func_L01_00516090_004895E8(void *);
extern s32 func_L01_005169C8_004895E8(s32, f32);

/* Handles the quick select page's ring buttons: L1 and R1 move the ring cursor, cross assigns,
   square switches ring and L2 or R2 change page. Then wraps the cursor to 0..7 and turns the
   ring pointer to it. */
void func_L01_004895E8(void) {
    s32 slot;
    s32 pressed;
    pressed = *(s32 *)(D_001D52FC + 0x1C4);
    if (pressed & 4) {
        func_003A5348(3, 0, 0);
        D_L01_001D8844_004895E8 = D_L01_001D8844_004895E8 - 1;
    } else if (pressed & 8) {
        func_003A5348(3, 0, 0);
        D_L01_001D8844_004895E8 = D_L01_001D8844_004895E8 + 1;
    } else if (pressed & 0x40) {
        func_003A5348(4, 0, 0);
        func_L01_004894F8_004895E8();
    } else if (pressed & 0x80) {
        func_003A5348(4, 0, 0);
        if (D_L01_001D8790_004895E8 == 0) {
            D_L01_001D8790_004895E8 = 1;
        } else {
            D_L01_001D8790_004895E8 = 0;
        }
    } else if (pressed & 1) {
        func_003A5348(4, 0, 0);
        func_L01_00517748_004895E8(func_L01_00487EB0_004895E8());
        func_L01_00516090_004895E8((void *)func_L01_00489FD0_004895E8());
    } else if (pressed & 2) {
        func_003A5348(4, 0, 0);
        func_L01_00517748_004895E8(func_L01_0048D8D8_004895E8());
        func_L01_00516090_004895E8((void *)func_L01_00489FD0_004895E8());
    }
    slot = D_L01_001D8844_004895E8;
    if (slot > -1) { } else { slot = 7; }
    slot = (slot > 7) ? 0 : slot;
    D_L01_001D8844_004895E8 = slot;
    func_L01_005169C8_004895E8(0x190001, (f32)slot);
}
/* localdecomp:end func_L01_004895E8 */

/* localdecomp:start func_L01_00489758 */
extern s32 func_L01_00517190(s32, s32);
extern u8 *func_L01_004881F0(u8 *a0, s32 a1, s32 a2);
extern Entry_00483CD8 D_L01_002C5600[];

extern u8 D_00142CA0[];
extern u8 D_001425C0[];
extern int func_L01_00487F78(int, int, int);
extern void func_L01_00516AA0(int, int, int);

/* Sets the sprite of each weapon cell on the quick select page and shows it only if the weapon
   is owned. */
void func_L01_00489758(void)
{
    int row;
    int column;
    int item;
    int icon_id;
    S_002C5640 *entry;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 5; column++) {
            item = func_L01_00487F78(0, column, row);
            icon_id = ((int (*)(int, int, int))func_L01_004881F0)(0x190039, column, row);
            if (item != 0) {
                func_L01_00516AA0(icon_id, 1, D_00142CA0[item]);
                entry = &((S_002C5640 *)&D_L01_002C5600)[D_001425C0[item]];
                ((void (*)(int, int))func_L01_00517190)(icon_id, entry->unk38);
            } else {
                func_L01_00516AA0(icon_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00489758 */

/* localdecomp:start func_L01_00489870 */
extern s32 func_L01_00517190(s32, s32);
extern u8 *func_L01_00488220(u8 *a0, s32 a1, s32 a2);
extern Entry_00483CD8 D_L01_002C5600[];

extern u8 D_001425C0[];
extern u8 D_00142CA0[];
extern s32 func_L01_00487F78(s32, s32, s32);
extern void func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516D60(s32, s32);

/* Sets the sprite of each gadget cell on the quick select page and shows it only if the item is
   owned; item 20 uses a fixed sprite. */
void func_L01_00489870(void) {
    s32 column;
    s32 row;
    s32 item;
    s32 icon_id;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 4; column++) {
            item = func_L01_00487F78(1, column, row);
            icon_id = ((s32 (*)(s32, s32, s32))func_L01_00488220)(0x190069, column, row);
            if (item != 0) {
                if (item == 20) {
                    ((void (*)(s32, s32))func_L01_00517190)(icon_id, 0xEAC9);
                } else {
                    ((void (*)(s32, s32))func_L01_00517190)(icon_id, ((Entry_00485FF8 *)(D_001425C0[item] * 240 + (s32)((Entry_00485FF8 *)&D_L01_002C5600)))->f56);
                }
                func_L01_00516D60(icon_id, D_00142CA0[item] != 0);
            } else {
                func_L01_00516AA0(icon_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00489870 */

/* localdecomp:start func_L01_004899B0 */
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 D_L01_001D8838;
extern s32 D_L01_001D883C;
extern s32 D_L01_001D8848;
extern s32 func_003A5348(s32, s32, s32);
extern s32 func_L01_005170B8(s32, u32);

/* Moves the cursor in the quick select weapon grid from the d-pad: up and down wrap, and going
   past the left or right edge in the lower two rows moves to the gadget grid. */
void func_L01_004899B0(void) {
    s32 pressed = *(s32 *)(D_001D52FC + 0x1C4);

    if (pressed & 0x1000) {
        func_003A5348(3, 0, 0);
        D_L01_001D883C--;
        if (D_L01_001D883C < 0) {
            D_L01_001D883C = 3;
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
        func_L01_005170B8(0x19000F, 0x402299DE);
    } else if (pressed & 0x4000) {
        func_003A5348(3, 0, 0);
        D_L01_001D883C++;
        if (D_L01_001D883C >= 4) {
            D_L01_001D883C = 0;
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
        func_L01_005170B8(0x19000F, 0x402299DE);
    } else if (pressed & 0x8000) {
        func_003A5348(3, 0, 0);
        D_L01_001D8838--;
        if (D_L01_001D8838 < 0) {
            if (D_L01_001D883C < 2) {
                D_L01_001D8838 = 4;
            } else {
                D_L01_001D883C -= 2;
                D_L01_001D8838 = 3;
                D_L01_001D8848 = 1;
            }
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
        func_L01_005170B8(0x19000F, 0x402299DE);
    } else if (pressed & 0x2000) {
        func_003A5348(3, 0, 0);
        D_L01_001D8838++;
        if (D_L01_001D8838 >= 5) {
            D_L01_001D8838 = 0;
            if (D_L01_001D883C >= 2) {
                D_L01_001D883C -= 2;
                D_L01_001D8848 = 1;
            }
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
        func_L01_005170B8(0x19000F, 0x402299DE);
    }
}
/* localdecomp:end func_L01_004899B0 */

/* localdecomp:start func_L01_00489B30 */
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 D_L01_001D8838;
extern s32 D_L01_001D883C;
extern s32 D_L01_001D8848;
extern s32 func_003A5348(s32, s32, s32);
extern s32 func_L01_005170B8(s32, u32);

/* Moves the cursor in the quick select gadget grid from the d-pad: up and down wrap, and going
   past the left or right edge returns to the weapon grid, two rows lower. */
void func_L01_00489B30(void) {
    s32 pressed = *(s32 *)(D_001D52FC + 0x1C4);

    if (pressed & 0x1000) {
        func_003A5348(3, 0, 0);
        D_L01_001D883C--;
        if (D_L01_001D883C < 0) {
            D_L01_001D883C = 1;
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
    } else if (pressed & 0x4000) {
        func_003A5348(3, 0, 0);
        D_L01_001D883C++;
        if (D_L01_001D883C > 1) {
            D_L01_001D883C = 0;
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
    } else if (pressed & 0x8000) {
        func_003A5348(3, 0, 0);
        D_L01_001D8838--;
        if (D_L01_001D8838 < 0) {
            D_L01_001D8838 = 4;
            D_L01_001D8848 = 0;
            D_L01_001D883C += 2;
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
    } else if (pressed & 0x2000) {
        func_003A5348(3, 0, 0);
        D_L01_001D8838++;
        if (D_L01_001D8838 > 3) {
            D_L01_001D8838 = 0;
            D_L01_001D8848 = 0;
            D_L01_001D883C += 2;
        }
        func_L01_005170B8(0x19000E, 0x402299DE);
    }
}
/* localdecomp:end func_L01_00489B30 */

/* localdecomp:start func_L01_00489C68 */
extern s32 D_L01_001D8848;
extern void func_L01_004899B0(void);
extern void func_L01_00489B30(void);

/* Runs the cursor movement for whichever quick select grid is selected. */
void func_L01_00489C68(void) {
    switch (D_L01_001D8848) {
    case 0:
        func_L01_004899B0();
        break;
    case 1:
        func_L01_00489B30();
        break;
    }
}
/* localdecomp:end func_L01_00489C68 */

/* localdecomp:start func_L01_00489CB0 */
extern void func_L01_005170B8_00489CB0(s32 a0, u32 a1);
extern u8 *func_L01_00488220(u8 *a0, s32 a1, s32 a2);
extern u8 *func_L01_004881F0(u8 *a0, s32 a1, s32 a2);
/* Sets the color of one cell's icon on the quick select page. The column and row reach the id
   function in the argument registers they arrived in. */
void func_L01_00489CB0(s32 grid, s32 column, s32 row, s32 color) {
    switch (grid) {
    case 0:
        ((void (*)(void *, s32))func_L01_005170B8_00489CB0)(((void * (*)(s32))func_L01_004881F0)(0x190039), color);
        break;
    case 1:
        ((void (*)(void *, s32))func_L01_005170B8_00489CB0)(((void * (*)(s32))func_L01_00488220)(0x190069), color);
        break;
    }
}
/* localdecomp:end func_L01_00489CB0 */

/* localdecomp:start func_L01_00489D20 */
extern s32 func_L01_00517190_00489D20(s32, s32);
extern s32 func_L01_00516D60_00489D20(s32, s32);
extern void func_L01_00489CB0_00489D20(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 D_L01_001D88E0_00489D20;
extern s32 D_L01_001D88E4_00489D20;
extern s32 D_L01_001D88E8_00489D20;
extern s32 D_L01_001D8838_00489D20;
extern s32 D_L01_001D883C_00489D20;
extern s32 D_L01_001D8848_00489D20;
extern u8 D_L01_001D672C_00489D20;
__asm__(".extern D_L01_001D672C_00489D20, 16");
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern void func_L01_00489758_00489D20(void);
extern void func_L01_00489870_00489D20(void);
extern void func_003BB5D0(void);
extern void func_003BB590(s32);
extern void func_L01_00489160_00489D20(void);
extern s32 func_L01_0047EBE0_00489D20(void);
extern void func_L01_00517748_00489D20(s32);
extern void func_L01_00516090_00489D20(s32);
extern s32 func_003A5348(s32, s32, s32);
extern s32 func_L01_0047FE28_00489D20(void);
extern void func_L01_004895E8_00489D20(void);
extern void func_L01_00489C68_00489D20(void);
extern void func_L01_00489060_00489D20(void);
extern void func_L01_004892C0_00489D20(void);
extern void func_L01_00489410_00489D20(void);
extern void func_L01_00487FC8_00489D20(void);
extern void func_L01_00488108_00489D20(void);
extern s32 func_L01_0047DAB0_00489D20(void);
extern void func_L01_0047DAC8_00489D20(void);

/* Per-frame update of the quick select page: highlights the selected cell, redraws the grids,
   ring and description, and handles leaving the page. */
void func_L01_00489D20(s32 screen) {
    s32 pressed;

    func_L01_00517190_00489D20(0x190002, 1);
    func_L01_00516D60_00489D20(0x190002, 1);
    if (D_L01_001D88E0_00489D20 != D_L01_001D8838_00489D20 || D_L01_001D88E4_00489D20 != D_L01_001D883C_00489D20 || D_L01_001D88E8_00489D20 != D_L01_001D8848_00489D20) {
        if (D_L01_001D88E0_00489D20 >= 0 && D_L01_001D88E4_00489D20 >= 0 && D_L01_001D88E8_00489D20 >= 0) {
            func_L01_00489CB0_00489D20(D_L01_001D88E8_00489D20, D_L01_001D88E0_00489D20, D_L01_001D88E4_00489D20, 0x706EC8FF);
        }
    }
    func_L01_00489CB0_00489D20(D_L01_001D8848_00489D20, D_L01_001D8838_00489D20, D_L01_001D883C_00489D20, 0x80FFFFFF);
    D_L01_001D88E0_00489D20 = D_L01_001D8838_00489D20;
    D_L01_001D88E4_00489D20 = D_L01_001D883C_00489D20;
    D_L01_001D88E8_00489D20 = D_L01_001D8848_00489D20;
    func_L01_00489758_00489D20();
    func_L01_00489870_00489D20();
    func_003BB5D0();
    func_003BB590(0x19000E);
    func_003BB590(0x19000F);
    func_003BB590(0x190001);
    func_L01_00489160_00489D20();
    pressed = *(s32 *)(D_001D52FC + 0x1C4);
    if (pressed & 0x900) {
        func_L01_00517748_00489D20(func_L01_0047EBE0_00489D20());
        func_L01_00516090_00489D20(screen);
    } else if (pressed & 0x10) {
        func_003A5348(4, 0, 0);
        func_L01_00517748_00489D20(func_L01_0047FE28_00489D20());
        func_L01_00516090_00489D20(screen);
    }
    func_L01_004895E8_00489D20();
    func_L01_00489C68_00489D20();
    func_L01_00489060_00489D20();
    func_L01_004892C0_00489D20();
    func_L01_00489410_00489D20();
    func_L01_00487FC8_00489D20();
    func_L01_00488108_00489D20();
    if (func_L01_0047DAB0_00489D20()) {
        func_L01_0047DAC8_00489D20();
        func_L01_00516090_00489D20(screen);
        if (D_L01_001D672C_00489D20 == 0) {
            func_L01_00517748_00489D20(func_L01_0047EBE0_00489D20());
        }
    }
}
/* localdecomp:end func_L01_00489D20 */

/* localdecomp:start func_L01_00489F00 */
__asm__(".extern D_001D4C60, 32");
__asm__(".extern D_001D4C80, 32");
extern s32 D_L01_001D88D8_00489F00;
extern s32 D_L01_001D88DC_00489F00;
extern s32 D_L01_001D87A0_00489F00[2];
extern s32 D_L01_001D87C0_00489F00[2];
extern s32 D_001D4C60;
extern s32 D_001D4C80;
extern Obj *func_003B42F8(s32);
extern void func_003BB468(s32);
extern void func_L01_00517918_00489F00(s32);
extern void func_003A2750(s32);

/* Exit handler of the quick select page: frees its image buffers and GUI slots and writes the
   edited rings back to the player's quick select rings. */
void func_L01_00489F00(void) {
    Obj *loader;
    func_003BB468(D_L01_001D88D8_00489F00);
    func_003BB468(D_L01_001D88DC_00489F00);
    loader = func_003B42F8(0);
    loader->vt->fn(loader);
    func_003A2750(1);
    func_L01_00517918_00489F00(16);
    func_L01_00517918_00489F00(17);
    func_L01_00517918_00489F00(19);
    func_L01_00487F50_00489F00(D_L01_001D87A0_00489F00, &D_001D4C60);
    func_L01_00487F50_00489F00(D_L01_001D87C0_00489F00, &D_001D4C80);
}
/* localdecomp:end func_L01_00489F00 */

/* localdecomp:start func_L01_00489F90 */
extern void func_L01_0047E4B8_00489F90();

/* Quick select screen callback that forwards to the shared handler func_L01_0047E4B8. */
void func_L01_00489F90(void) {
    func_L01_0047E4B8_00489F90();
}
/* localdecomp:end func_L01_00489F90 */

/* localdecomp:start func_L01_00489FB0 */
extern void func_L01_0047E520_00489FB0();

/* Quick select screen callback that forwards to the shared handler func_L01_0047E520. */
void func_L01_00489FB0(void) {
    func_L01_0047E520_00489FB0();
}
/* localdecomp:end func_L01_00489FB0 */

/* localdecomp:start func_L01_00489FD0 */
extern s32 func_L01_00489FD0(void);

extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0868;
extern s32 D_L01_001E0850[2];
extern void func_L01_00488248();
extern void func_L01_00489F00();
extern void func_L01_00489D20();
extern void func_L01_00489F90_00489FD0(void);
extern void func_L01_00489FB0_00489FD0();
/* Returns the quick select page's screen record, registering its callbacks the first time. */
s32 func_L01_00489FD0(void) {
    if (D_L01_001E0868 == 0) {
        func_003E6FA0(D_L01_001E0850, (s32)func_L01_00488248, (s32)func_L01_00489F00, (s32)func_L01_00489D20, (s32)func_L01_00489F90_00489FD0, (s32)func_L01_00489FB0_00489FD0);
        D_L01_001E0868 = 1;
    }
    return (s32)D_L01_001E0850;
}
/* localdecomp:end func_L01_00489FD0 */

/* localdecomp:start func_L01_0048A028 */
extern s32 func_L01_0048A028(void);

extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0888;
extern s32 D_L01_001E0870[2];
extern void func_L01_0048A0A0();
extern void func_L01_0048A9F0();
extern void func_L01_0048A8F8();
extern void func_L01_0048AA30_0048A028(void);
extern void func_L01_0048AA50_0048A028();
/* Returns the planet map page's screen record, registering its callbacks the first time. */
s32 func_L01_0048A028(void) {
    if (D_L01_001E0888 == 0) {
        func_003E6FA0(D_L01_001E0870, (s32)func_L01_0048A0A0, (s32)func_L01_0048A9F0, (s32)func_L01_0048A8F8, (s32)func_L01_0048AA30_0048A028, (s32)func_L01_0048AA50_0048A028);
        D_L01_001E0888 = 1;
    }
    return (s32)D_L01_001E0870;
}
/* localdecomp:end func_L01_0048A028 */

/* localdecomp:start func_L01_0048A080 */
extern s32 D_L01_001D8A68;

/* Stores the value in D_L01_001D8A68 if that is still zero and returns 1, otherwise returns 0. */
s32 func_L01_0048A080(s32 value) {
    s32 stored = 0;
    if (D_L01_001D8A68 == 0) {
        D_L01_001D8A68 = value;
        stored = 1;
    }
    return stored;
}
/* localdecomp:end func_L01_0048A080 */
