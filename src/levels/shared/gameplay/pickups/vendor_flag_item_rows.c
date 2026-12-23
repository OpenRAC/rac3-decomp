#include "common.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} Slot_004B6C98;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    Slot_004B6C98 slots[79];
    u8 pad76C[16];
    s32 unk77C;
} S_00244740;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} S_002C5640;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} Info_004B6C98;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} Item_004B7420;
typedef struct {
    u8 pad0[320];
    Item_004B7420 items[96];
    s32 count;
} List_004B7420;
typedef struct {
    s32 v[5];
} Tbl_004B7420;
typedef struct { u8 p0[72]; s32 f72; } A_4BBAF0;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} E_4BBAF0;
typedef struct {
    u8 p0[320];
    E_4BBAF0 e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} B_4BBAF0;
typedef struct {
    char pad[1916];
    s32 v;
} Unk244740;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} Ent4BD808;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern S_00244740 D_L01_002446C0[];
extern void func_0011B2E8(s32, u8 *, s32);

/* localdecomp:start func_L01_004BF4D0 */
extern void func_L01_004C3EB8(void);

/* Draws the armor list on the armor screen. */
void func_L01_004BF4D0(void) {
    char buf[4];
    func_L01_004C3EB8();
}
/* localdecomp:end func_L01_004BF4D0 */

/* localdecomp:start func_L01_004BF4F0 */
/* Does nothing; a step of the skin screen's drawing. */
void func_L01_004BF4F0(void) {

}
/* localdecomp:end func_L01_004BF4F0 */

/* localdecomp:start func_L01_004BF4F8 */
extern void func_L01_004C48D0(void);

/* Draws the upgrade list on the Ship Upgrades screen. */
void func_L01_004BF4F8(void) {
    char buf[4];
    func_L01_004C48D0();
}
/* localdecomp:end func_L01_004BF4F8 */

/* localdecomp:start func_L01_004BF518 */
extern void func_L01_004C2A80(void);

/* Draws the details panel of the weapons screen. */
void func_L01_004BF518(void) {
    char buf[496];
    func_L01_004C2A80();
}
/* localdecomp:end func_L01_004BF518 */

/* localdecomp:start func_L01_004BF538 */
extern void func_L01_004C3A48(void);

/* Draws the details panel of the armor screen. */
void func_L01_004BF538(void) {
    char buf[272];
    func_L01_004C3A48();
}
/* localdecomp:end func_L01_004BF538 */

/* localdecomp:start func_L01_004BF558 */
extern void func_L01_004C51E0(void);

/* Draws the details panel of the skin screen. */
void func_L01_004BF558(void) {
    char buf[272];
    func_L01_004C51E0();
}
/* localdecomp:end func_L01_004BF558 */

/* localdecomp:start func_L01_004BF578 */
extern void func_L01_004C44D8(void);

/* Draws the details panel of the Ship Upgrades screen. */
void func_L01_004BF578(void) {
    char buf[272];
    func_L01_004C44D8();
}
/* localdecomp:end func_L01_004BF578 */

LINKER_REMNANT("asm/levels", func_L01_004BF598);

/* localdecomp:start func_L01_004BF5A0 */
/* Does nothing; a step of the armor screen's drawing. */
void func_L01_004BF5A0(void) {

}
/* localdecomp:end func_L01_004BF5A0 */

/* localdecomp:start func_L01_004BF5A8 */
/* Does nothing; a step of the skin screen's drawing. */
void func_L01_004BF5A8(void) {

}
/* localdecomp:end func_L01_004BF5A8 */

/* localdecomp:start func_L01_004BF5B0 */
/* Does nothing; a step of the Ship Upgrades screen's drawing. */
void func_L01_004BF5B0(void) {

}
/* localdecomp:end func_L01_004BF5B0 */

/* localdecomp:start func_L01_004BF5B8 */
extern void func_L01_004C3D70(void);

/* Runs the armor screen's text update, probably its button prompts. */
void func_L01_004BF5B8(void) {
    char buf[64];
    func_L01_004C3D70();
}
/* localdecomp:end func_L01_004BF5B8 */

/* localdecomp:start func_L01_004BF5D8 */
extern void func_L01_004C5530(void);

/* Runs the skin screen's text update, probably its button prompts. */
void func_L01_004BF5D8(void) {
    char buf[64];
    func_L01_004C5530();
}
/* localdecomp:end func_L01_004BF5D8 */

/* localdecomp:start func_L01_004BF5F8 */
extern void func_L01_004C47A0(void);

/* Runs the Ship Upgrades screen's text update, probably its button prompts. */
void func_L01_004BF5F8(void) {
    char buf[64];
    func_L01_004C47A0();
}
/* localdecomp:end func_L01_004BF5F8 */

/* localdecomp:start func_L01_004BF618 */
extern S_00244740 D_L01_002446C0[];

/* Sets the flag at +0x10 on every vendor row for the given item. */
void func_L01_004BF618(s32 item_id) {
    s32 i;
    for (i = 0; i < (*(B_4BBAF0 *)&D_L01_002446C0).count; i++) {
        if ((*(B_4BBAF0 *)&D_L01_002446C0).e[i].type == item_id) {
            (*(B_4BBAF0 *)&D_L01_002446C0).e[i].b16 = 1;
        }
    }
}
/* localdecomp:end func_L01_004BF618 */

/* localdecomp:start func_L01_004BF660 */
extern s32 func_L01_004BF900(void);
extern s32 func_L01_004BF698(void);
extern s32 D_L01_00244E04[];
/* Refreshes the vendor's state flags: the discount flag on a normal vendor, or the special-item
   flags on the special one. */
void func_L01_004BF660(void) {
    if (D_L01_00244E04[0] == 0) {
        ((void (*)(void))func_L01_004BF900)();
    } else {
        ((void (*)(void))func_L01_004BF698)();
    }
}
/* localdecomp:end func_L01_004BF660 */

/* localdecomp:start func_L01_004BF698 */
extern S_00244740 D_L01_002446C0[];

extern A_4BBAF0 D_00142660;
extern u8 D_00142CB5[];
extern u8 D_00142CB1[];
extern u8 D_00142CB3[];
extern u8 D_00142CB6[];
extern u8 D_00142CB0[];
extern s32 D_L01_001DADD8;
extern void func_L01_004BF618(s32);

/* Flags the rows of items 16, 17, 19, 21 and 22 according to saved bits, counts the flagged rows
   not yet bought, and records whether the number of those items flagged or owned equals the
   number of ordinary rows. Returns 1 when that result changed. */
s32 func_L01_004BF698(void) {
    s32 have_count, ordinary_rows, i, complete, item_id;
    if (D_00142660.f72 & 2) func_L01_004BF618(21);
    if (D_00142660.f72 & 4) func_L01_004BF618(17);
    if (D_00142660.f72 & 8) func_L01_004BF618(19);
    if (D_00142660.f72 & 0x10) func_L01_004BF618(22);
    if (D_00142660.f72 & 0x20) func_L01_004BF618(16);
    ordinary_rows = 0;
    have_count = 0;
    (*(B_4BBAF0 *)&D_L01_002446C0).f1912 = 0;
    for (i = 0; i < (*(B_4BBAF0 *)&D_L01_002446C0).count; i++) {
        item_id = (*(B_4BBAF0 *)&D_L01_002446C0).e[i].type;
        if (item_id == 16 || item_id == 17 || item_id == 19 || item_id == 21 || item_id == 22) {
            if ((*(B_4BBAF0 *)&D_L01_002446C0).e[i].b4 == 0 && (*(B_4BBAF0 *)&D_L01_002446C0).e[i].b16 != 0) (*(B_4BBAF0 *)&D_L01_002446C0).f1912++;
        }
    }
    if ((D_00142660.f72 & 2) || D_00142CB5[0]) have_count = 1;
    if ((D_00142660.f72 & 4) || D_00142CB1[0]) have_count++;
    if ((D_00142660.f72 & 8) || D_00142CB3[0]) have_count++;
    if ((D_00142660.f72 & 0x10) || D_00142CB6[0]) have_count++;
    if ((D_00142660.f72 & 0x20) || D_00142CB0[0]) have_count++;
    for (i = 0; i < (*(B_4BBAF0 *)&D_L01_002446C0).count; i++) {
        if ((*(B_4BBAF0 *)&D_L01_002446C0).e[i].b19 == 0) ordinary_rows++;
    }
    complete = have_count == ordinary_rows;
    (*(B_4BBAF0 *)&D_L01_002446C0).f1904 = complete;
    if (D_L01_001DADD8 != complete) {
        D_L01_001DADD8 = complete;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004BF698 */

/* localdecomp:start func_L01_004BF900 */
extern S_00244740 D_L01_002446C0[];
extern s32 D_001426A8[];
extern s32 D_L01_001DADDC;
/* Turns on the vendor's discount flag when bit 0 of the saved word is set, and returns 1 when
   the flag has changed since the last call. */
s32 func_L01_004BF900(void) {
    if (D_001426A8[0] & 1) {
        (*(Unk244740 *)&D_L01_002446C0).v = 1;
    }
    if (D_L01_001DADDC != (*(Unk244740 *)&D_L01_002446C0).v) {
        D_L01_001DADDC = (*(Unk244740 *)&D_L01_002446C0).v;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004BF900 */

/* localdecomp:start func_L01_004BF948 */
/* Does nothing; a step of the special vendor's drawing. */
void func_L01_004BF948(void) {

}
/* localdecomp:end func_L01_004BF948 */

/* localdecomp:start func_L01_004BF950 */
extern S_00244740 D_L01_002446C0[];
extern void func_003A2558(void);

/* Calls a routine that probably closes the current preview text, then clears the menu's two
   preview flags. */
void func_L01_004BF950(void) {
    u8 *menu;
    func_003A2558();
    menu = (u8 *)D_L01_002446C0;
    menu[0x89] = 0;
    menu[0x88] = 0;
}
/* localdecomp:end func_L01_004BF950 */
