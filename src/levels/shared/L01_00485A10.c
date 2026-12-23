#include "common.h"

typedef struct {
    int item;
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

/* localdecomp:start func_L01_00485A10 */
/* Returns the element id for grid index: even indices count up from even_base and odd ones from
   odd_base, one step per pair. */
s32 func_L01_00485A10(s32 index, s32 even_base, s32 odd_base) {
    s32 is_odd = index % 2;
    if (is_odd) {
        even_base = odd_base;
    }
    return even_base + index / 2;
}
/* localdecomp:end func_L01_00485A10 */

/* localdecomp:start func_L01_00485A38 */
extern S_002EA318 D_L01_002EA2D8[];

/* Returns the item in the weapon grid at column and row. */
int func_L01_00485A38(int column, int row)
{
    return D_L01_002EA2D8[column * 2 + row].item;
}
/* localdecomp:end func_L01_00485A38 */

/* localdecomp:start func_L01_00485A60 */
/* Returns the grid index of column and row (column * 2 + row). */
s32 func_L01_00485A60(s32 column, s32 row) {
    return column * 2 + row;
}
/* localdecomp:end func_L01_00485A60 */

/* localdecomp:start func_L01_00485A70 */
extern S_002EA318 D_L01_002EA2D8[];
extern u8 D_001425C0[];
extern Entry_00483CD8 D_L01_002C5600[];
extern s32 func_L01_00485A10(s32, s32, s32);
extern s32 func_L01_00517190(s32, s32);

/* Gives each of the 20 grid icons the sprite of its item's current weapon table row. */
void func_L01_00485A70(void) {
    s32 i;
    S_002EA318 *entry = D_L01_002EA2D8;
    for (i = 0; i < 20; i++) {
        s32 element_id = func_L01_00485A10(i, 0xE002D, 0xE0038);
        func_L01_00517190(element_id, (&D_L01_002C5600[D_001425C0[entry->item]])->x38);
        entry++;
    }
}
/* localdecomp:end func_L01_00485A70 */

/* localdecomp:start func_L01_00485B18 */
extern s32 D_L01_001D8560;
extern s32 D_L01_001D855C;
extern f32 D_L01_001D8584;
extern f32 D_L01_001D8588;
extern f32 D_L01_001D858C;
extern f32 D_L01_001D8590;
extern void func_L01_00516470(s32 a0, f32 a1, f32 a2);
/* Moves the cursor model over the selected grid cell. */
void func_L01_00485B18(void) {
    f32 y;
    if (D_L01_001D8560 == 0) y = D_L01_001D858C; else y = D_L01_001D8590;
    func_L01_00516470(0xE000B, D_L01_001D8584 + (f32)D_L01_001D855C * D_L01_001D8588, y);
}
/* localdecomp:end func_L01_00485B18 */

/* localdecomp:start func_L01_00485B68 */
typedef struct {
    u8 x0;
    u8 level;
    u8 pad2[0x6A];
    f32 x6C;
    u8 pad70[0x80];
} E_00485B68;
extern u8 D_001425C0[];
extern E_00485B68 D_L01_002C5600_00485B68[];

/* Returns the number the weapon menu shows for an item's strength (probably damage): the row's
   float at +0x6C times 20, with further factors for some items that depend on the level. */
s32 func_L01_00485B68(s32 item) {
    E_00485B68 *row = &D_L01_002C5600_00485B68[D_001425C0[item]];
    f32 damage = row->x6C * 20.0f;
    s32 level = row->level;

    switch (item) {
    case 0x57:
        switch (level) {
        case 0:
            break;
        case 1:
            damage *= 1.25f;
            break;
        case 2:
            damage *= 1.5f;
            break;
        case 3:
            damage *= 4.0f;
            break;
        case 4: case 5: case 6: case 7:
            damage *= 10.0f;
            break;
        }
        break;
    case 0x15:
        switch (level) {
        case 0: case 1: case 2: case 3:
            damage *= 20.0f;
            break;
        case 4: case 5: case 6: case 7:
            damage *= 13.0f;
            break;
        }
        break;
    case 0x4F:
        switch (level) {
        case 0: case 1:
            break;
        case 2:
            damage += damage;
            break;
        case 3:
            damage *= 3.0f;
            break;
        case 4: case 5: case 6: case 7:
            damage *= 4.0f;
            break;
        }
        break;
    case 0x2F:
        damage *= 5.0f;
        break;
    case 0x10:
        switch (level) {
        case 4: case 5: case 6: case 7:
            damage += damage;
            break;
        }
        break;
    case 0x13:
        damage += damage;
        break;
    }
    return damage;
}
/* localdecomp:end func_L01_00485B68 */
