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
extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u8 D_001425C0[];
extern Entry_00483CD8 D_L01_002C5600[];
extern s32 func_L01_00517190(s32, s32);
extern void func_L01_00516470(s32 a0, f32 a1, f32 a2);
extern u8 D_00142CA0[];
extern void func_L01_00516AA0(s32, s32, s32);
extern Obj *func_003B42F8(s32);
extern void func_003BB468(s32);
extern void func_L01_00517918(s32);
extern void func_003A2750(s32);
extern s32 func_L01_00486980(void);
extern int func_L01_0047DB70(int);

/* localdecomp:start func_L01_004874F8 */
/* Returns the GUI element id of the icon in a gadget page slot (0xF001B onwards). */
s32 func_L01_004874F8(s32 slot) {
    return slot + 0xF001B;
}
/* localdecomp:end func_L01_004874F8 */

/* localdecomp:start func_L01_00487508 */
extern s32 D_L01_001D86F0[2];
/* Returns the item at a column and row of the gadget page's grid (five columns). */
s32 func_L01_00487508(s32 column, s32 row) {
    return D_L01_001D86F0[column + row * 5];
}
/* localdecomp:end func_L01_00487508 */

/* localdecomp:start func_L01_00487528 */
/* Returns the slot number of a column and row in the gadget page's five-column grid. */
s32 func_L01_00487528(s32 column, s32 row) {
    return column + row * 5;
}
/* localdecomp:end func_L01_00487528 */

/* localdecomp:start func_L01_00487538 */

extern s32 D_L01_001D86F0[2];
extern u8 D_001425C0[];
extern Entry_00483CD8 D_L01_002C5600[];
extern s32 func_L01_004874F8(s32);
extern s32 func_L01_00517190(s32, s32);

/* Gives each of the nine gadget page icons the sprite of its item's current weapon table row. */
void func_L01_00487538(void)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        func_L01_00517190(func_L01_004874F8(i), (&D_L01_002C5600[D_001425C0[D_L01_001D86F0[i]]])->x38);
    }
}
/* localdecomp:end func_L01_00487538 */

/* localdecomp:start func_L01_004875C8 */
extern s32 D_L01_001D86F0[2];
/* Returns the gadget page slot (0 to 8) that holds the item, or -1. */
s32 func_L01_004875C8(s32 item) {
    s32 i;
    s32 *items = &(*(s32 *)&D_L01_001D86F0);
    for (i = 0; i < 9; i++) {
        if (items[i] == item) return i;
    }
    return -1;
}
/* localdecomp:end func_L01_004875C8 */

/* localdecomp:start func_L01_004875F8 */
extern f32 D_L01_001D86C8;
extern f32 D_L01_001D86CC;
extern f32 D_L01_001D86D0;
extern f32 D_L01_001D86D4;
extern s32 D_L01_001D86E8;
extern s32 D_L01_001D86EC;
extern void func_L01_00516470(s32, f32, f32);

/* Moves the gadget page's cursor element (0xF0002) over the selected cell; rows after the first
   are shifted half a cell to the right. */
void func_L01_004875F8(void) {
    f32 row_offset = 0.0f;
    if (D_L01_001D86EC > 0) {
        row_offset = D_L01_001D86D0 * 0.5f;
    }
    func_L01_00516470(0xF0002, D_L01_001D86C8 + row_offset + (f32)D_L01_001D86E8 * D_L01_001D86D0, D_L01_001D86CC + (f32)D_L01_001D86EC * D_L01_001D86D4);
}
/* localdecomp:end func_L01_004875F8 */

/* localdecomp:start func_L01_00487670 */
typedef struct {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x36];
    s16 h3E;
    u8 pad40[0xB0];
} E_00487670;

extern s32 D_L01_001D86E8_00487670;
extern s32 D_L01_001D86EC_00487670;
extern s32 D_L01_001D8718_00487670[2];
extern s32 D_L01_001D8770_00487670;
extern char D_L01_001D8778_00487670[];
extern char D_L01_001D8780_00487670[];
extern char D_L01_001D8788_00487670[];
extern char D_L01_002EA828_00487670[];
extern char D_L01_002EA8A8_00487670[];
extern u8 D_00142CA0[];
extern u8 D_001425C0[];
extern E_00487670 D_L01_002C5600_00487670[];
extern s32 func_L01_00487508_00487670(s32, s32);
extern s32 func_L01_00487528_00487670(s32, s32);
extern s32 func_00381FF0(s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_L01_00517190_00487670(s32, s32);
extern s32 func_L01_00516D60_00487670(s32, s32);
extern void func_L01_00517D18_00487670(s32);

/* Updates the gadget page's text panel and preview images for the selected item; an item that is
   not owned gets placeholder text. A change of selection also resets element 0xF0008. */
void func_L01_00487670(void) {
    s32 item = func_L01_00487508_00487670(D_L01_001D86E8_00487670, D_L01_001D86EC_00487670);
    if (D_00142CA0[item] != 0) {
        func_0011B2E8(D_L01_002EA828_00487670, D_L01_001D8778_00487670, func_00381FF0(((E_00487670 *)(D_001425C0[item] * 0xF0 + (u8 *)D_L01_002C5600_00487670))->x4));
        func_0011B2E8(D_L01_002EA8A8_00487670, D_L01_001D8778_00487670, func_00381FF0(D_L01_002C5600_00487670[D_001425C0[item]].h3E));
        func_L01_00517190_00487670(0xF000B, D_L01_001D8718_00487670[func_L01_00487528_00487670(D_L01_001D86E8_00487670, D_L01_001D86EC_00487670)] + 1);
        func_L01_00517190_00487670(0xF000D, D_L01_001D8718_00487670[func_L01_00487528_00487670(D_L01_001D86E8_00487670, D_L01_001D86EC_00487670)] + 1);
        func_L01_00516D60_00487670(0xF000B, 1);
        func_L01_00516D60_00487670(0xF000D, 1);
    } else {
        func_0011B2E8(D_L01_002EA828_00487670, D_L01_001D8780_00487670);
        func_0011B2E8(D_L01_002EA8A8_00487670, D_L01_001D8788_00487670);
        func_L01_00517190_00487670(0xF000B, 3);
        func_L01_00517190_00487670(0xF000D, 3);
    }
    if (D_L01_001D8770_00487670 != item) {
        func_L01_00517D18_00487670(0xF0008);
    }
    D_L01_001D8770_00487670 = item;
}
/* localdecomp:end func_L01_00487670 */

/* localdecomp:start func_L01_00487840 */
extern s32 D_L01_001D86F0[2];
extern u8 D_00142CA0[];
extern s32 func_L01_004874F8(s32);
extern void func_L01_00516AA0(s32, s32, s32);

/* Shows the gadget page icons of the items the player owns and hides the others. */
void func_L01_00487840(void)
{
    s32 i;
    s32 *item = D_L01_001D86F0;

    for (i = 0; i < 9; i++) {
        s32 icon_id = func_L01_004874F8(i);
        if (D_00142CA0[*item++]) {
            func_L01_00516AA0(icon_id, 1, 1);
        } else {
            func_L01_00516AA0(icon_id, 1, 0);
        }
    }
}
/* localdecomp:end func_L01_00487840 */

/* localdecomp:start func_L01_004878D0 */
extern s16 D_001A7464[];
extern s32 func_L01_004875C8(s32 a0);
extern s32 func_L01_004874F8(s32 a0);
extern void func_L01_005170B8_004878D0(s32 a0, u32 a1);
/* While D_001A7464 is nonzero, greys out the icons of items 2 and 3 on the gadget page. */
void func_L01_004878D0(void) {
    if (D_001A7464[0] != 0) {
        func_L01_005170B8_004878D0(func_L01_004874F8(func_L01_004875C8(3)), 0x80808080);
        func_L01_005170B8_004878D0(func_L01_004874F8(func_L01_004875C8(2)), 0x80808080);
    }
}
/* localdecomp:end func_L01_004878D0 */

/* localdecomp:start func_L01_00487930 */
extern void func_L01_0047EC88(void);
extern void func_L01_00487840(void);
extern void func_003BB5D0(void);
extern void func_003BB590(s32);
extern void func_L01_00487670(void);
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_00487930(s32);
extern s32 func_003A5348(s32, s32, s32);
extern s32 func_L01_0047FE28(void);
extern s32 D_L01_001D86E8;
extern s32 D_L01_001D86EC;
extern s32 D_L01_001D86F0[2];
extern s32 func_L01_005170B8(s32, u32);
extern s32 func_L01_00487508(s32, s32);
extern s32 func_L01_00487528(s32, s32);
extern u8 D_00142CA0[];
extern u8 D_001425C0[];
extern s16 D_001A7464[];
extern Entry_00483CD8 D_L01_002C5600[];
extern int func_L01_0047DB70(int);
extern void func_L01_0047EC38(s32);
extern s32 func_L01_00486980(void);
extern s32 func_L01_00489FD0(void);
extern void func_L01_0047EDB0_00487930(s32, s32);
extern void func_L01_004875F8(void);
extern s32 func_L01_00516D60(s32, s32);
extern void func_L01_004878D0(void);
extern s32 func_L01_0047DAB0(void);
extern void func_L01_0047DAC8(void);
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");

typedef struct {
    u8 pad0[8];
    s32 x8;
    u8 padC[0xF0 - 0xC];
} E_00487930;

/* Per-frame update of the gadget page: handles leaving or changing page, moving the cursor and
   equipping the selected item, then recolors the icons to show which items are equipped. */
void func_L01_00487930(s32 screen) {
    s32 pressed;
    s32 i;
    s32 gear_slot;
    s32 not_equipped;

    func_L01_0047EC88();
    func_L01_00487840();
    func_003BB5D0();
    func_003BB590(0xF0002);
    func_L01_00487670();
    pressed = *(s32 *)(D_001D52FC + 0x1C4);
    if (pressed & 0x800) {
        func_L01_00517748(func_L01_0047EBE0());
        func_L01_00516090_00487930(screen);
    } else if (pressed & 0x10) {
        func_003A5348(4, 0, 0);
        func_L01_00517748(func_L01_0047FE28());
        func_L01_00516090_00487930(screen);
    } else if (pressed & 0x1000) {
        func_003A5348(3, 0, 0);
        if (D_L01_001D86E8 == 4 && D_L01_001D86EC == 0) {
            D_L01_001D86EC = 1;
            D_L01_001D86E8 = 3;
        } else {
            D_L01_001D86EC = (D_L01_001D86EC + 1) % 2;
        }
        func_L01_005170B8(0xF0002, 0x402299DE);
    } else if (pressed & 0x4000) {
        func_003A5348(3, 0, 0);
        if (D_L01_001D86E8 == 4 && D_L01_001D86EC == 0) {
            D_L01_001D86EC = 1;
            D_L01_001D86E8 = 3;
        } else {
            D_L01_001D86EC = (D_L01_001D86EC + 1) % 2;
        }
        func_L01_005170B8(0xF0002, 0x402299DE);
    } else if (pressed & 0x8000) {
        func_003A5348(3, 0, 0);
        if (D_L01_001D86EC > 0) {
            D_L01_001D86E8 = (D_L01_001D86E8 + 3) % 4;
        } else {
            D_L01_001D86E8 = (D_L01_001D86E8 + 4) % 5;
        }
        func_L01_005170B8(0xF0002, 0x402299DE);
    } else if (pressed & 0x2000) {
        func_003A5348(3, 0, 0);
        if (D_L01_001D86EC > 0) {
            D_L01_001D86E8 = (D_L01_001D86E8 + 1) % 4;
        } else {
            D_L01_001D86E8 = (D_L01_001D86E8 + 1) % 5;
        }
        func_L01_005170B8(0xF0002, 0x402299DE);
    } else if (pressed & 0x40) {
        s32 item = func_L01_00487508(D_L01_001D86E8, D_L01_001D86EC);
        s32 can_equip = D_00142CA0[item] && !(item == 2 || item == 3);
        s32 can_equip_pack = (item == 2 || item == 3) && D_001A7464[0] == 0;
        if (can_equip | can_equip_pack) {
            s32 selected;
            func_003A5348(4, 0, 0);
            selected = func_L01_00487508(D_L01_001D86E8, D_L01_001D86EC);
            if (((E_00487930 *)&D_L01_002C5600[D_001425C0[selected]])->x8 == 1 && func_L01_0047DB70(1) == selected) {
                func_L01_0047EC38(0x1C);
            } else {
                func_L01_0047EC38(selected);
            }
        } else {
            func_003A5348(5, 0, 0);
        }
    } else if (pressed & 0x1) {
        func_003A5348(4, 0, 0);
        func_L01_00517748(func_L01_00486980());
        func_L01_00516090_00487930(screen);
    } else if (pressed & 0x2) {
        func_003A5348(4, 0, 0);
        func_L01_00517748(func_L01_00489FD0());
        func_L01_00516090_00487930(screen);
    }
    func_L01_0047EDB0_00487930(func_L01_00487508(D_L01_001D86E8, D_L01_001D86EC), *(s32 *)(D_001D52FC + 0x1C4));
    func_L01_004875F8();
    for (i = 0; i < 9; i++) {
        not_equipped = 1;
        for (gear_slot = 0; not_equipped && gear_slot < 4; gear_slot++) {
            if (func_L01_0047DB70(gear_slot) == D_L01_001D86F0[i]) {
                not_equipped = 0;
            }
        }
        if (not_equipped) {
            func_L01_005170B8(i + 0xF001B, 0x8066CCFF);
            func_L01_00516D60(i + 0xF0026, 0);
        } else {
            func_L01_00516D60(i + 0xF0026, 1);
        }
    }
    func_L01_005170B8(func_L01_00487528(D_L01_001D86E8, D_L01_001D86EC) + 0xF001B, 0x80FFFFFF);
    func_L01_004878D0();
    if (func_L01_0047DAB0()) {
        func_L01_0047DAC8();
        func_L01_00516090_00487930(screen);
        if (D_L01_001D672C == 0) {
            func_L01_00517748(func_L01_0047EBE0());
        }
    }
}
/* localdecomp:end func_L01_00487930 */

/* localdecomp:start func_L01_00487DF8 */
extern Obj *func_003B42F8(s32);
extern s32 D_L01_001D86D8;
extern s32 D_L01_001D86E0;
extern void func_003BB468(s32 a0);
extern void func_003A2750(s32 a0);
extern void func_L01_00517918(s32 a0);
/* Exit handler of the gadget page: frees its image buffers, calls the release method of both
   image loaders and releases its GUI slots. */
void func_L01_00487DF8(void) {
    Obj_484598 *loader;
    func_003BB468(D_L01_001D86D8);
    func_003BB468(D_L01_001D86E0);
    loader = ((Obj_484598 * (*)(s32 a0))func_003B42F8)(0);
    loader->vt->fn(loader);
    loader = ((Obj_484598 * (*)(s32 a0))func_003B42F8)(1);
    loader->vt->fn(loader);
    func_003A2750(1);
    func_L01_00517918(16);
    func_L01_00517918(19);
}
/* localdecomp:end func_L01_00487DF8 */

/* localdecomp:start func_L01_00487E70 */
extern void func_L01_0047E4B8_00487E70();

/* Gadget page screen callback that forwards to the shared handler func_L01_0047E4B8. */
void func_L01_00487E70(void) {
    func_L01_0047E4B8_00487E70();
}
/* localdecomp:end func_L01_00487E70 */

/* localdecomp:start func_L01_00487E90 */
extern void func_L01_0047E520_00487E90();

/* Gadget page screen callback that forwards to the shared handler func_L01_0047E520. */
void func_L01_00487E90(void) {
    func_L01_0047E520_00487E90();
}
/* localdecomp:end func_L01_00487E90 */

/* localdecomp:start func_L01_00487EB0 */
extern s32 func_L01_00487EB0(void);

extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0848;
extern s32 D_L01_001E0830[2];
extern void func_L01_00486B58();
extern void func_L01_00487DF8();
extern void func_L01_00487930();
extern void func_L01_00487E70_00487EB0(void);
extern void func_L01_00487E90_00487EB0();
/* Returns the gadget page's screen record, registering its callbacks the first time. */
s32 func_L01_00487EB0(void) {
    if (D_L01_001E0848 == 0) {
        func_003E6FA0(D_L01_001E0830, (s32)func_L01_00486B58, (s32)func_L01_00487DF8, (s32)func_L01_00487930, (s32)func_L01_00487E70_00487EB0, (s32)func_L01_00487E90_00487EB0);
        D_L01_001E0848 = 1;
    }
    return (s32)D_L01_001E0830;
}
/* localdecomp:end func_L01_00487EB0 */

/* localdecomp:start func_L01_00487F08 */
/* Runs two empty loops and does nothing else. */
void func_L01_00487F08(void) {
    s32 i;
    for (i = 0; i <= 20; i++) {
    }
    for (i = 0; i <= 7; i++) {
    }
}
/* localdecomp:end func_L01_00487F08 */

/* localdecomp:start func_L01_00487F50 */
/* Copies 8 words; used for one ring of the quick select. */
void func_L01_00487F50(s32 *src, s32 *dst) {
    s32 i;
    for (i = 7; i >= 0; i--) {
        *dst++ = *src++;
    }
}
/* localdecomp:end func_L01_00487F50 */

/* localdecomp:start func_L01_00487F78 */
extern s32 D_L01_002EAB28[];
extern s32 D_L01_001D88F0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D88F0, 8");

/* Returns the item in a cell of the quick select page: grid 0 is the weapon grid (four rows,
   stored column by column), grid 1 the gadget grid (two rows); any other grid gives 0. */
s32 func_L01_00487F78(s32 grid, s32 column, s32 row) {
    s32 index;
    switch (grid) {
    case 0:
        index = column * 4 + row;
        return D_L01_002EAB28[index];
    case 1:
        index = column * 2 + row;
        return D_L01_001D88F0[index];
    }
    return 0;
}
/* localdecomp:end func_L01_00487F78 */

/* localdecomp:start func_L01_00487FC8 */
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8_00487FC8;

extern s32 func_L01_005170B8_00487FC8(s32, u32);
extern s32 func_L01_00517190_00487FC8(s32, s32);
extern void func_L01_00516AA0_00487FC8(s32, s32, s32);
extern Entry_00483CD8 D_L01_002C5600_00487FC8[];
extern s32 D_L01_001D8790_00487FC8;
extern s32 D_L01_001D8844_00487FC8;
extern s32 D_L01_001D87A0_00487FC8[2];
extern s32 D_L01_001D87C0_00487FC8[2];
extern u8 D_001425C0[];

/* Updates the eight icons of the quick select ring being edited: the slot under the ring cursor
   is drawn bright, and empty slots are hidden. */
void func_L01_00487FC8(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (i == D_L01_001D8844_00487FC8) {
            func_L01_005170B8_00487FC8(0x19007B + i, 0x80FFFFFF);
        } else {
            func_L01_005170B8_00487FC8(0x19007B + i, 0x706EC8FF);
        }
        switch (D_L01_001D8790_00487FC8) {
        case 0:
            if (D_L01_001D87A0_00487FC8[i] != 0) {
                func_L01_00516AA0_00487FC8(0x19007B + i, 1, 1);
                ((void (*)(s32, s32))func_L01_00517190_00487FC8)(0x19007B + i, ((E_4848A8_00487FC8 *)(D_001425C0[D_L01_001D87A0_00487FC8[i]] * 240 + (s32)((E_4848A8_00487FC8 *)&D_L01_002C5600_00487FC8)))->h38);
            } else {
                func_L01_00516AA0_00487FC8(0x19007B + i, 1, 0);
            }
            break;
        case 1:
            if (D_L01_001D87C0_00487FC8[i] != 0) {
                func_L01_00516AA0_00487FC8(0x19007B + i, 1, 1);
                ((void (*)(s32, s32))func_L01_00517190_00487FC8)(0x19007B + i, ((E_4848A8_00487FC8 *)(D_001425C0[D_L01_001D87C0_00487FC8[i]] * 240 + (s32)((E_4848A8_00487FC8 *)&D_L01_002C5600_00487FC8)))->h38);
            } else {
                func_L01_00516AA0_00487FC8(0x19007B + i, 1, 0);
            }
            break;
        }
    }
}
/* localdecomp:end func_L01_00487FC8 */

/* localdecomp:start func_L01_00488108 */
extern s32 func_L01_00517190(s32, s32);
extern Entry_00483CD8 D_L01_002C5600[];
extern s32 D_L01_001D8790;
extern s32 D_L01_001D8844;
extern s32 D_L01_001D87A0[2];
extern s32 D_L01_001D87C0[2];
extern u8 D_001425C0[];
extern void func_L01_00516AA0(s32, s32, s32);
/* Shows in element 0x190083 the icon of the item under the ring cursor, or hides it for an empty
   slot. */
void func_L01_00488108(void) {
    s32 item;
    switch (D_L01_001D8790) {
    case 0:
        item = D_L01_001D87A0[D_L01_001D8844];
        if (item != 0) {
            func_L01_00516AA0(0x190083, 1, 1);
            ((void (*)(s32, s32))func_L01_00517190)(0x190083, ((E_4848A8 *)(D_001425C0[item] * 240 + (s32)((E_4848A8 *)&D_L01_002C5600)))->h38);
        } else {
            func_L01_00516AA0(0x190083, 1, 0);
        }
        break;
    case 1:
        item = D_L01_001D87C0[D_L01_001D8844];
        if (item != 0) {
            func_L01_00516AA0(0x190083, 1, 1);
            ((void (*)(s32, s32))func_L01_00517190)(0x190083, ((E_4848A8 *)(D_001425C0[item] * 240 + (s32)((E_4848A8 *)&D_L01_002C5600)))->h38);
        } else {
            func_L01_00516AA0(0x190083, 1, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_00488108 */

/* localdecomp:start func_L01_004881F0 */
/* Returns the element id of a cell (base + column + row * 5) in a grid of 5 columns and 4 rows,
   or 0 outside it. */
u8 *func_L01_004881F0(u8 *base, s32 column, s32 row) {
    if (row < 4 && column < 5) {
        return base + row * 5 + column;
    }
    return 0;
}
/* localdecomp:end func_L01_004881F0 */

/* localdecomp:start func_L01_00488220 */
/* Returns the element id of a cell (base + column + row * 4) in a grid of 4 columns and 2 rows,
   or 0 outside it. */
u8 *func_L01_00488220(u8 *base, s32 column, s32 row) {
    if (row < 2 && column < 4) {
        return base + column + row * 4;
    }
    return 0;
}
/* localdecomp:end func_L01_00488220 */
