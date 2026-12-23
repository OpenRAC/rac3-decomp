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
extern u8 D_001426E0[];

/* localdecomp:start func_L01_004C0F28 */
extern u8 D_001426E0[];
extern s32 func_L01_004C0ED0(s32 a0);
/* Sets bit `kind` of the byte in D_001426E0 that belongs to `level` (looked up by
   func_L01_004C0ED0); does nothing for a level that is not in the table. A vendor moby calls it
   with its vendor kind when the hero comes near, probably to record that it has been found. */
void func_L01_004C0F28(s32 level, s32 kind) {
    s32 slot = func_L01_004C0ED0(level);
    if (slot >= 0) D_001426E0[slot] |= 1 << kind;
}
/* localdecomp:end func_L01_004C0F28 */

/* localdecomp:start func_L01_004C0F78 */
extern s32 func_L01_004C0ED0(s32 a0);
extern u8 D_001426E0[];

/* Tests bit `bit` of the level's byte in D_001426E0 and returns 1 if it is set. It also clears
   every other bit of that byte. Returns 0 for a level that is not in the table. */
s32 func_L01_004C0F78(s32 level, s32 bit) {
    s32 slot = ((s32 (*)(s32, s32))func_L01_004C0ED0)(level, bit);
    if (slot >= 0) {
        D_001426E0[slot] &= 1 << bit;
        return D_001426E0[slot] != 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004C0F78 */

/* localdecomp:start func_L01_004C0FD0 */
extern s32 D_L01_001DABD8;

/* Stores the value that the vendor hands to game_mode_pop when it closes (D_L01_001DABD8). */
void func_L01_004C0FD0(s32 value) {
    D_L01_001DABD8 = value;
}
/* localdecomp:end func_L01_004C0FD0 */

/* localdecomp:start func_L01_004C0FD8 */
extern void func_L01_005170B8_004C0FD8(int a, int b);

/* Finds the entry for `element_id` in a GUI element table (48 bytes an entry, ended by id 0),
   stores the new color in it and applies it to the element. */
void func_L01_004C0FD8(int *elements, int element_id, int color)
{
    while (elements[0] != 0) {
        if (elements[0] == element_id) {
            elements[3] = color;
            func_L01_005170B8_004C0FD8(elements[0], color);
            return;
        }
        elements += 12;
    }
}
/* localdecomp:end func_L01_004C0FD8 */
