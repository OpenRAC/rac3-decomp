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

/* localdecomp:start func_L01_004BEC88 */
extern void func_0011B2E8(s32, u8 *, s32);
extern s32 D_L01_00244704[];
extern char D_L01_001DAD80[];
extern char D_L01_001DAD90[];
extern char D_L01_001DAD98[];

/* Writes a number into buf as text, with thousands separators when the menu word at +0x44 is 0
   (probably the English language setting), otherwise as plain digits. */
void func_L01_004BEC88(char *buf, s32 value) {
    if (D_L01_00244704[0] == 0) {
        if (value > 999999) {
            ((s32 (*)(char *, const char *, ...))func_0011B2E8)(buf, D_L01_001DAD80, value / 1000000, (value / 1000) % 1000, value % 1000);
        } else if (value >= 1000) {
            ((s32 (*)(char *, const char *, ...))func_0011B2E8)(buf, D_L01_001DAD90, value / 1000, value % 1000);
        } else {
            ((s32 (*)(char *, const char *, ...))func_0011B2E8)(buf, D_L01_001DAD98, value);
        }
    } else {
        ((s32 (*)(char *, const char *, ...))func_0011B2E8)(buf, D_L01_001DAD98, value);
    }
}
/* localdecomp:end func_L01_004BEC88 */
