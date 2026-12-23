#include "common.h"

typedef struct {
    u8 b0;
    u8 pad1[0x45];
    s16 next_row;
    s16 prev_row;
    u8 pad4A[0x1E];
    s32 level_xp;
    u8 pad6C[0x1E];
    u16 max_ammo;
    u8 pad8C[0xF0 - 0x8C];
} E_416790;
typedef struct {
    s32 v[12];
} T416878;
typedef struct {
    u8 pad[6];
    s16 f6;
    u8 pad8[2];
} S_00416920;
typedef struct {
    u8 b0;
    u8 pad[239];
} E_00416968;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[0xF0 - 0xC];
} S_416A10;
typedef struct {
    u8 pad0[0x84];
    u16 field_84;
    u8 pad86[8];
    u16 start_ammo;
    u8 pad90[0x60];
} Entry;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[122];
    s32 f124;
    u8 pad2[4];
    u16 h132;
    u8 pad3[106];
} Ent_00416BF8;
typedef struct {
    s32 item;
    s32 level;
} Pair_00417670;
typedef struct { s32 a[5]; } S5_004176B0;
typedef struct {
    u8 b0;
    u8 pad1[71];
    s16 prev_row;
    u8 pad2[58];
    u16 h132;
    u8 pad3[4];
    u16 max_ammo;
    u8 pad4[100];
} S_004176F8;
typedef int s128_417810 __attribute__((mode(TI)));
typedef struct {
    union {
        s128_417810 q[15];
        struct {
            u8 b0;
            u8 depth;
            u8 pad2[68];
            s16 child;
            s16 parent;
        } f;
    } u;
} S_417810;
typedef struct { unsigned char a; unsigned char b; char pad[238]; } S_00417920;

/* localdecomp:start func_L01_00418C80 */
extern void func_L01_00418C80(void);

extern s16 D_L01_001EA744[];
 
/* Clears the halfword D_L01_001EA744 (+0x84 of the screen state). */
void func_L01_00418C80(void) {
    D_L01_001EA744[0] = 0;
}
/* localdecomp:end func_L01_00418C80 */

/* localdecomp:start func_L01_00418C90 */
extern E_416790 D_L01_002C5600[];
extern u8 D_001425C0[];
extern s32 D_00142DE0[];
extern s32 D_001427F0[];

/* Moves an item to its weapon row's next level, if it has one: raises the item's XP to at least
   the old row's threshold and, for a weapon, refills its ammo to the new row's maximum. */
void func_L01_00418C90(s32 item) {
    E_416790 *row = &D_L01_002C5600[D_001425C0[item]];
    s16 next_row = row->next_row;
    if (next_row == 0) {
        return;
    }
    {
        s32 level_xp = row->level_xp;
        if (level_xp >= 0) {
            level_xp <<= 5;
            if (D_00142DE0[item] < level_xp) {
                D_00142DE0[item] = level_xp;
            }
        }
    }
    D_001425C0[item] = next_row;
    if (D_L01_002C5600[D_001425C0[item]].b0 != 0) {
        D_001427F0[item] = D_L01_002C5600[D_001425C0[item]].max_ammo;
    }
}
/* localdecomp:end func_L01_00418C90 */

LINKER_REMNANT("asm/levels", func_L01_00418D40);

/* localdecomp:start func_L01_00418D48 */
extern E_416790 D_L01_002C5600[];

/* Returns how many levels above its first one the weapon row chain containing this row has. */
s32 func_L01_00418D48(s32 row) {
    s32 count = 0;
    s32 cur_row = row;

    while (((E_416790 *)(cur_row * 240 + (s32)D_L01_002C5600))->prev_row != 0) {
        cur_row = ((E_416790 *)(cur_row * 240 + (s32)D_L01_002C5600))->prev_row;
    }
    if (((E_416790 *)(cur_row * 240 + (s32)D_L01_002C5600))->next_row != 0) {
        do {
            cur_row = ((E_416790 *)(cur_row * 240 + (s32)D_L01_002C5600))->next_row;
            count++;
        } while (((E_416790 *)(cur_row * 240 + (s32)D_L01_002C5600))->next_row != 0);
    }
    return count;
}
/* localdecomp:end func_L01_00418D48 */

/* localdecomp:start func_L01_00418DE0 */
extern E_416790 D_L01_002C5600[];
extern u8 D_001425C0[];
extern s32 func_L01_00418D48(s32);
/* Sets an item to the given level of its weapon row chain. Returns 1, or 0 if the chain does not
   go that high. */
s32 func_L01_00418DE0(s32 item, s32 level) {
    s32 row = item;
    s32 ok = 0;
    s32 i;
    if (func_L01_00418D48(row) >= level) {
        while (((E_416790 *)(row * 240 + (s32)D_L01_002C5600))->prev_row != 0) {
            row = ((E_416790 *)(row * 240 + (s32)D_L01_002C5600))->prev_row;
            item = row;
        }
        for (i = 0; i < level; i++) {
            row = ((E_416790 *)(row * 240 + (s32)D_L01_002C5600))->next_row;
        }
        D_001425C0[item] = row;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_L01_00418DE0 */

/* localdecomp:start func_L01_00418EC8 */

extern T416878 D_L01_001D6620;

/* Returns 1 if the item is in the zero-terminated list at D_L01_001D6620, which keeps items off
   quick select. */
s32 func_L01_00418EC8(s32 item) {
    T416878 list = D_L01_001D6620;
    s32 *entry;

    if (list.v[0] != 0) {
        entry = list.v;
        do {
            if (item == *entry) {
                return 1;
            }
            entry++;
        } while (*entry != 0);
    }
    return 0;
}
/* localdecomp:end func_L01_00418EC8 */

/* localdecomp:start func_L01_00418F70 */
extern S_00416920 D_L01_002E9F38[];
/* Returns 1 if the item appears in the -1 terminated table at D_L01_002E9F38, which makes it
   available on quick select. */
s32 func_L01_00418F70(s32 item) {
    s32 i;
    for (i = 0; D_L01_002E9F38[i].f6 != -1; i++) {
        if (item == D_L01_002E9F38[i].f6) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00418F70 */

/* localdecomp:start func_L01_00418FB8 */
extern E_416790 D_L01_002C5600[];
extern u8 D_001425C0[];
extern s32 func_L01_00418EC8(s32);
extern s32 func_L01_00418F70(s32);
/* Returns whether an item may be put on quick select: not items 2, 3, 9 or those in the
   exclusion list; items 36 to 38, weapons and those in the extra table may. */
s32 func_L01_00418FB8(s32 item) {
    if (item == 9) {
        return 0;
    }
    if (item == 3) {
        return 0;
    }
    if (item == 2) {
        return 0;
    }
    if ((u32)(item - 36) < 3) {
        return 1;
    }
    if (func_L01_00418EC8(item)) {
        return 0;
    }
    if (((E_00416968 *)&D_L01_002C5600)[D_001425C0[item]].b0) {
        return 1;
    }
    return func_L01_00418F70(item) != 0;
}
/* localdecomp:end func_L01_00418FB8 */

/* localdecomp:start func_L01_00419060 */
extern E_416790 D_L01_002C5600[];

extern s32 func_L01_00418FB8(s32);
extern u8 D_001425C0[];
extern s32 D_001D4C60;
extern s32 D_001D4C80;

/* Puts a quick-selectable hand item into the first free slot of the two quick-select rings,
   unless it is already on one. */
void func_L01_00419060(s32 item) {
    s32 slot;

    if (func_L01_00418FB8(item) == 0) {
        return;
    }
    if ((((S_416A10 *)&D_L01_002C5600) + D_001425C0[item])->w8 != 0 && item != 30) {
        return;
    }
    for (slot = 0; slot < 8 && (&D_001D4C60)[slot] != 0; slot++) {
        if ((&D_001D4C60)[slot] == item || (&D_001D4C80)[slot] == item) {
            return;
        }
    }
    if (slot < 8) {
        (&D_001D4C60)[slot] = item;
        return;
    }
    for (slot = 0; slot < 8 && (&D_001D4C80)[slot] != 0; slot++) {
    }
    if (slot < 8) {
        (&D_001D4C80)[slot] = item;
    }
}
/* localdecomp:end func_L01_00419060 */

/* localdecomp:start func_L01_00419188 */
extern s32 func_L01_00419248(s32 idx);
extern E_416790 D_L01_002C5600[];

extern u8 D_00142CA0[];
extern u8 D_001425C0[];
extern u8 D_00142D40[];
extern s32 D_001427F0[];
extern s32 func_0039EF28(void);
extern void func_L01_00419060(s32);

/* Gives the player an item if not already owned: marks it owned and new, gives a gun without
   ammo its starting rounds, and adds it to the vendor stock and quick select. */
void func_L01_00419188(s32 item) {
    Entry *row;

    if (D_00142CA0[item] == 0) {
        D_00142CA0[item] = 1;
        D_00142D40[item] = 1;
        row = &((Entry *)&D_L01_002C5600)[D_001425C0[item]];
        func_0039EF28();
        if (row->field_84 != 0 && D_001427F0[item] == 0) {
            D_001427F0[item] = row->start_ammo;
        }
        ((void (*)(s32))func_L01_00419248)(item);
        func_L01_00419060(item);
    }
}
/* localdecomp:end func_L01_00419188 */

/* localdecomp:start func_L01_00419248 */
extern E_416790 D_L01_002C5600[];

extern u8 D_001425C0[];
extern u8 D_00142CA0[];
/* Real table holds 32 slots; declared small so the address is one la. */
extern u16 D_001D54D8[4];

/* Adds an item to the vendor's stock list if its weapon row is one the vendor handles: fills the
   item's existing for-sale slot or the first empty one, with bit 15 set if owned. Returns 1 if
   stored. */
s32 func_L01_00419248(s32 item) {
    Ent_00416BF8 *row = &((Ent_00416BF8 *)&D_L01_002C5600)[D_001425C0[item]];
    s32 stored = 0;
    s32 i;
    u16 entry;
    s32 owned_bit;

    if (row->b0 != 0 && row->b1 == 0 && (row->f124 != 0 || row->h132 != 0)) {
        for (i = 0; i < 32; i++) {
            entry = D_001D54D8[i];
            if (((entry & 0x3FFF) == item && !(entry & 0x4000)) || entry == 0xFFFF) {
                owned_bit = D_00142CA0[item] ? 0x8000 : 0;
                D_001D54D8[i] = item | owned_bit;
                stored = 1;
                break;
            }
        }
    }
    return stored;
}
/* localdecomp:end func_L01_00419248 */

LINKER_REMNANT("asm/levels", func_L01_00419310);

/* localdecomp:start func_L01_00419318 */
/* a weapon row (0xF0 bytes); D_001425C0 is each item's current row */
typedef struct {
    u8 is_weapon;
    u8 level;           /* 0-7: V1 ... V5 (4), Mega, Giga, Omega (7) */
    u8 pad2[0xD0 - 2];
    s32 level_msg;      /* the message shown on reaching a new level, -1 for none */
    u8 padD4[0xF0 - 0xD4];
} Row_419318;

typedef struct {
    u16 seen;           /* times this help was shown */
    u8 pad2[10];
} Help_419318;

typedef struct {
    u8 pad0[0xBE];
    u8 first_message;
} State_419318;

extern Help_419318 D_001A7E18[];
extern State_419318 D_001426E0;
extern s32 func_L01_00459D18(void);
extern void func_L01_00451F60(s32 msg, s32 a, s32 b);
extern void func_L01_0041BE28(s32 msg, s32 help);
extern s32 func_L01_00513EF0(void);

/* weapon_level_message: shows the item's level-up message (its row's +0xD0), then the help
   that goes with the item and its new level (func_L01_0041BE28: a message and its help
   entry, shown while the entry has never been shown). */
void func_L01_00419318(s32 item) {
    s32 msg = ((Row_419318 *)D_L01_002C5600)[D_001425C0[item]].level_msg;

    if (msg == -1) {
        return;
    }
    if (D_001426E0.first_message == 0 && func_L01_00459D18()) {
        D_001426E0.first_message = 1;
        func_L01_00451F60(0x12B5, -1, 0);
    } else {
        func_L01_00451F60(msg, -1, 0);
    }
    if (D_001A7E18[1].seen == 0) {
        func_L01_0041BE28(0x7B0, 1);
    }
    if (D_001A7E18[91].seen == 0 && item == 0x27 && ((Row_419318 *)D_L01_002C5600)[D_001425C0[0x27]].level == 1) {
        func_L01_0041BE28(0xC98, 91);
    }
    /* reaching V5 */
    switch (item) {
    case 0x27:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x27]].level == 4 && D_001A7E18[321].seen == 0) {
            func_L01_0041BE28(0x173B, 321);
        }
        break;
    case 0x77:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x77]].level == 4 && D_001A7E18[322].seen == 0) {
            func_L01_0041BE28(0x173C, 322);
        }
        break;
    case 0x7F:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x7F]].level == 4 && D_001A7E18[323].seen == 0) {
            func_L01_0041BE28(0x173D, 323);
        }
        break;
    case 0x37:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x37]].level == 4 && D_001A7E18[324].seen == 0) {
            func_L01_0041BE28(0x173E, 324);
        }
        break;
    case 0x87:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x87]].level == 4 && D_001A7E18[325].seen == 0) {
            func_L01_0041BE28(0x173F, 325);
        }
        break;
    case 0x47:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x47]].level == 4 && D_001A7E18[326].seen == 0) {
            func_L01_0041BE28(0x1740, 326);
        }
        break;
    case 0x57:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x57]].level == 4 && D_001A7E18[327].seen == 0) {
            func_L01_0041BE28(0x1741, 327);
        }
        break;
    case 0x6F:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x6F]].level == 4 && D_001A7E18[328].seen == 0) {
            func_L01_0041BE28(0x1742, 328);
        }
        break;
    case 0x3F:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x3F]].level == 4 && D_001A7E18[329].seen == 0) {
            func_L01_0041BE28(0x1743, 329);
        }
        break;
    case 0x67:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x67]].level == 4 && D_001A7E18[330].seen == 0) {
            func_L01_0041BE28(0x1744, 330);
        }
        break;
    case 0x4F:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x4F]].level == 4 && D_001A7E18[331].seen == 0) {
            func_L01_0041BE28(0x1745, 331);
        }
        break;
    case 0x5F:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x5F]].level == 4 && D_001A7E18[332].seen == 0) {
            func_L01_0041BE28(0x1746, 332);
        }
        break;
    case 0x8F:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x8F]].level == 4 && D_001A7E18[333].seen == 0) {
            func_L01_0041BE28(0x1747, 333);
        }
        break;
    case 0x97:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x97]].level == 4 && D_001A7E18[334].seen == 0) {
            func_L01_0041BE28(0x1748, 334);
        }
        break;
    case 0x15:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x15]].level == 4 && D_001A7E18[335].seen == 0) {
            func_L01_0041BE28(0x1749, 335);
        }
        break;
    case 0x11:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x11]].level == 4 && D_001A7E18[336].seen == 0) {
            func_L01_0041BE28(0x174A, 336);
        }
        break;
    case 0x16:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x16]].level == 4 && D_001A7E18[337].seen == 0) {
            func_L01_0041BE28(0x174B, 337);
        }
        break;
    case 0x13:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x13]].level == 4 && D_001A7E18[338].seen == 0) {
            func_L01_0041BE28(0x174C, 338);
        }
        break;
    case 0x10:
        if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x10]].level == 4 && D_001A7E18[339].seen == 0) {
            func_L01_0041BE28(0x174D, 339);
        }
        break;
    }
    if (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x97]].level == 4 && item == 0x97) {
        func_L01_0041BE28(0x174E, 340);
    }
    if (D_001A7E18[5898].seen == 0) {
        if ((((Row_419318 *)D_L01_002C5600)[D_001425C0[0x27]].level == 2 && item == 0x27) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x3F]].level == 3 && item == 0x3F) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x77]].level == 2 && item == 0x77) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x2F]].level == 2 && item == 0x2F) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x10]].level == 2 && item == 0x10) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x13]].level == 2 && item == 0x13) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x11]].level == 2 && item == 0x11) ||
            (((Row_419318 *)D_L01_002C5600)[D_001425C0[0x5F]].level == 2 && item == 0x5F)) {
            if (func_L01_00513EF0() != 2 && func_L01_00513EF0() != 1) {
                func_L01_0041BE28(0x170A, 320);
            }
        }
    }
    /* reaching Omega */
    if (((Row_419318 *)D_L01_002C5600)[D_001425C0[item]].level == 7 && D_001A7E18[341].seen == 0) {
        func_L01_0041BE28(0x174F, 341);
    }
}
/* localdecomp:end func_L01_00419318 */

/* localdecomp:start func_L01_00419C18 */
extern Pair_00417670 D_L01_002D1540[];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern unsigned char D_001D5570[8];
extern int func_L01_0041A4F0(int a0, int a1);
/* Returns whether the vendor offers an item on the given level: always in challenge mode, for
   item 0x67 when D_0014271D is set, and for listed items on their level or once that level's
   byte at D_001D5570 is set. */
s32 func_L01_00419C18(s32 item, s32 level) {
    s32 i;

    if (func_L01_0041A4F0(item, level) != 0) {
        return 1;
    }
    if (item == 0x67) {
        return D_0014271D[0] != 0;
    }
    for (i = 0; D_L01_002D1540[i].item != 0; i++) {
        if (item == D_L01_002D1540[i].item) {
            if (D_L01_002D1540[i].level == level || D_001D5570[D_L01_002D1540[i].level] != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00419C18 */

/* localdecomp:start func_L01_00419CC0 */
extern Pair_00417670 D_L01_002D1540[];
/* Returns 1 if the item is in the vendor's item table D_L01_002D1540. */
s32 func_L01_00419CC0(s32 item) {
    s32 i;
    for (i = 0; D_L01_002D1540[i].item != 0; i++) {
        if (item == D_L01_002D1540[i].item) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00419CC0 */

/* localdecomp:start func_L01_00419D00 */
extern S5_004176B0 D_L01_001D6650;
/* Returns entry i of the five-word table at D_L01_001D6650. */
s32 func_L01_00419D00(s32 index) {
    S5_004176B0 table = D_L01_001D6650;
    return table.a[index];
}
/* localdecomp:end func_L01_00419D00 */

/* localdecomp:start func_L01_00419D48 */
extern E_416790 D_L01_002C5600[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern s32 D_00142DE0[];
extern s32 func_L01_00418DE0(s32, s32);
extern s32 func_L01_0044CD60(s32);
/* Buys the Mega upgrade for an item: sets its chain to level 5, gives a gun full ammo, requests
   the new item on the hero and zeroes its XP. Returns 0 if it is not a weapon or has no such
   level. */
s32 func_L01_00419D48(s32 item) {
    s32 ok = 0;
    S_004176F8 *row;
    if ((((S_004176F8 *)&D_L01_002C5600) + D_001425C0[item])->b0 != 0) {
        while ((((S_004176F8 *)&D_L01_002C5600) + item)->prev_row != 0) {
            item = (((S_004176F8 *)&D_L01_002C5600) + item)->prev_row;
        }
        ok = func_L01_00418DE0(item, 5);
        if (ok != 0) {
            row = ((S_004176F8 *)&D_L01_002C5600) + D_001425C0[item];
            if (row->h132 != 0) {
                D_001427F0[item] = row->max_ammo;
            }
            func_L01_0044CD60(item);
            D_00142DE0[item] = 0;
        }
    }
    return ok;
}
/* localdecomp:end func_L01_00419D48 */

/* localdecomp:start func_L01_00419E60 */
extern E_416790 D_L01_002C5600[];



/* Copies the weapon row for the given level of an item's chain into out (the vendor's preview).
   Returns 1 if a row with that level exists. */
s32 func_L01_00419E60(S_417810 *out, s32 item, s32 level) {
    s32 found = 0;
    s32 i;

    if (level < 255) {
        while (((S_417810 *)&D_L01_002C5600)[item].u.f.parent != 0) {
            item = ((S_417810 *)&D_L01_002C5600)[item].u.f.parent;
        }
        for (i = 0; i < level && ((S_417810 *)&D_L01_002C5600)[item].u.f.child != 0; i++) {
            item = ((S_417810 *)&D_L01_002C5600)[item].u.f.child;
        }
        if (((S_417810 *)&D_L01_002C5600)[item].u.f.depth == level) {
            found = 1;
            *out = ((S_417810 *)&D_L01_002C5600)[item];
        }
    }
    return found;
}
/* localdecomp:end func_L01_00419E60 */

LINKER_REMNANT("asm/levels", func_L01_00419F68);

/* localdecomp:start func_L01_00419F70 */
extern E_416790 D_L01_002C5600[];
extern unsigned char D_001425C9[];
/* Returns a tier from 0 to 2 for item 9 (probably the wrench) from its row's level byte: 2 from
   level 4, 1 above level 1, else 0. */
int func_L01_00419F70(void)
{
    int one = 1;
    int level = (((S_00417920 *)&D_L01_002C5600) + D_001425C9[0])->b;
    if (level >= 4) {
        return 2;
    }
    return one < level;
}
/* localdecomp:end func_L01_00419F70 */
