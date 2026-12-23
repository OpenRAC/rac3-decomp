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

/* localdecomp:start func_L01_004C1D38 */
extern s32 func_L01_004C1CE0(s32 id, f32 x, f32 y, s32 a, s32 b);
/* Opens the popup with a vendor message, choosing the box size for the text id; 0x1B8 and 0x17F4
   take no button and show no prompt. Returns what func_L01_004C1CE0 returns. */
s32 func_L01_004C1D38(s32 text_id) {
    if (text_id == 0x1B8 || text_id == 0x17F4) {
        return func_L01_004C1CE0(text_id, 0.65f, 0.25f, 0, 0);
    } else if (text_id == 0x17FD) {
        return func_L01_004C1CE0(0x17FD, 0.65f, 0.13f, 0x40, 1);
    } else if (text_id == 0x1804) {
        return func_L01_004C1CE0(0x1804, 0.65f, 0.16f, 0x40, 1);
    } else if (text_id == 0x1803) {
        return func_L01_004C1CE0(0x1803, 0.65f, 0.16f, 0x40, 1);
    } else if (text_id == 0x1802) {
        return func_L01_004C1CE0(0x1802, 0.65f, 0.16f, 0x40, 1);
    } else if (text_id == 0x17F7) {
        return func_L01_004C1CE0(0x17F7, 0.65f, 0.32f, 0x40, 1);
    } else {
        return func_L01_004C1CE0(text_id, 0.65f, 0.26f, 0x40, 1);
    }
}
/* localdecomp:end func_L01_004C1D38 */
