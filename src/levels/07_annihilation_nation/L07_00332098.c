#include "common.h"

typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} Grp_003326D8;

typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332298;

/* localdecomp:start func_L07_00332098 */
typedef struct { u8 pad[4]; u8 *rows; u8 gap[8]; } T_332098;
typedef struct { u8 pad[0x50]; s32 ids[8]; u8 gap[0x2E]; u8 mode, index; } V_332098;
extern T_332098 D_L07_002B0D40_00332098[];
extern u8 *D_L07_001DF41C_00332098;
extern s32 func_L07_00333B90(void);
extern s32 func_L07_00333BF8(u8 *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern s32 func_L02_003A02D8(void *, s32);
extern s32 func_L07_003A24C8(void);
extern void func_L07_003A2380(u8, void *, s32, s32);
/* Asks the item machines for items at the start of a round, if the round's record says so: only
   the half matching the round's parity, spread to make up eight items. A record value of 2 asks
   one machine for its alternative item if none is out, with an announcer line. */
void func_L07_00332098(u8 *controller) {
    V_332098 *pvars = *(V_332098 **)(controller + 0x68);
    u8 *wave = D_L07_002B0D40_00332098[pvars->mode].rows + pvars->index * 12;
    s32 want_special, needed, first, i, spread;
    if (!wave[0]) return;
    needed = 8 - func_L07_00333B90();
    want_special = wave[0] == 2;
    if (want_special && func_L07_00333BF8(controller)) want_special = 0;
    if (!needed) return;
    first = func_00382468(8);
    spread = 4;
    for (i = 0; i < 8; i++) {
        s32 index, dispense;
        u8 *machine;
        if ((pvars->index & 1) != (i & 1)) continue;
        index = first + i;
        spread += needed;
        if (index >= 8) index -= 8;
        dispense = 0;
        if (spread >= 8) { spread -= 8; dispense = 1; }
        machine = D_L07_001DF41C_00332098 + (pvars->ids[index] << 8);
        if (want_special) {
            if (func_L02_003A02D8(machine, 1)) {
                if (func_L07_003A24C8())
                    func_L07_003A2380(func_00382498(37, 38), controller, 0, 100);
                want_special = 0;
            }
        } else if (dispense) func_L02_003A02D8(machine, 0);
    }
}
/* localdecomp:end func_L07_00332098 */

/* localdecomp:start func_L07_00332230 */
extern u8 *D_L07_001DF41C_00332230;
extern void func_L07_003A3BB0(u8 *p, s32 a1);

/* Calls func_L07_003A3BB0 with the given item status on each of the eight item machines. */
void func_L07_00332230(u8 *controller, s32 status) {
    s32 *machine = (s32 *)(*(u8 **)(controller + 0x68) + 0x50);
    s32 i;

    for (i = 7; i >= 0; i--) {
        func_L07_003A3BB0(D_L07_001DF41C_00332230 + ((*machine) << 8), status);
        machine++;
    }
}
/* localdecomp:end func_L07_00332230 */

/* localdecomp:start func_L07_00332298 */
extern s32 D_L07_001DF458_00332298;
extern u8 *D_L07_001DF41C_00332298;
extern u16 *D_L07_0021C020[];
extern s32 *func_L07_00333B20_00332298(u8 *e);
extern void func_L07_00333D40(s32 a, u8 *e);

/* Runs the reset callback of every obstacle in the three obstacle groups. */
void func_L07_00332298(u8 *controller) {
    Grp_00332298 *pvars = *(Grp_00332298 **)(controller + 0x68);
    u16 *member;
    u8 *moby;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (member = D_L07_0021C020[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L07_001DF458_00332298 && member != 0 &&
             ((s16)member[-1] >= 0 || member == D_L07_0021C020[pvars->ids[i]]);
             member++) {
            moby = D_L07_001DF41C_00332298 + ((*member & 0x7FFF) << 8);
            if (moby == 0)
                break;
            func_L07_00333D40(func_L07_00333B20_00332298(moby)[1], moby);
        }
    }
}
/* localdecomp:end func_L07_00332298 */

/* localdecomp:start func_L07_003323F8 */
typedef struct { u8 pad[4]; u8 *rows; u8 gap[8]; } T_3323F8;
typedef struct { u8 pad[0x44]; s32 groups[3]; u8 gap[0x4E]; u8 mode, index; } V_3323F8;
extern T_3323F8 D_L07_002B0D40_003323F8[];
extern u8 D_L07_001DCEB8;
__asm__(".extern D_L07_001DCEB8, 1");
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458_003323F8;
extern u8 *D_L07_001DF41C_003323F8;
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L07_003A2380(u8, void *, s32, s32);
extern u8 *func_L07_00333B20(u8 *);
/* Sets the wanted state of the three obstacle groups from the layout in the round's record. When
   a later round changes a group, the announcer may mention it (one line per round, half the
   time). */
void func_L07_003323F8(u8 *controller) {
    V_3323F8 *pvars = *(V_3323F8 **)(controller + 0x68);
    u8 *wave = D_L07_002B0D40_003323F8[pvars->mode].rows + pvars->index * 12;
    u8 *layout = &D_L07_001DCEB8 + wave[1] * 3;
    s32 announced = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        u16 *member;
        if (pvars->index && layout[i] != 1) {
            u8 *previous_layout = &D_L07_001DCEB8 + (D_L07_002B0D40_003323F8[pvars->mode].rows + pvars->index * 12)[-11] * 3;
            if (layout[i] != previous_layout[i] && !announced && func_00382468(2)) {
            switch (i) {
                case 0:
                    if (layout[0] == 2)
                        func_L07_003A2380(func_00382498(35,36), controller, 0,100);
                    else
                        func_L07_003A2380(func_00382498(29,30), controller, 0,100);
                    break;
                case 1:
                    func_L07_003A2380(func_00382498(31,32), controller, 0,100);
                    break;
                case 2:
                    func_L07_003A2380(func_00382498(33,34), controller, 0,100);
                    break;
            }
            announced = 1;
            }
        }
        for (member = D_L07_0021C020[pvars->groups[i]];
             (pvars->groups[i] & 255) != 255 && pvars->groups[i] <= D_L07_001DF458_003323F8 && member;
             member++) {
            u8 *moby;
            u8 *block;
            if (((s16 *)member)[-1] < 0 && member != D_L07_0021C020[pvars->groups[i]]) break;
            moby = D_L07_001DF41C_003323F8 + ((*member & 0x7FFF) << 8);
            if (!moby) break;
            block = (u8 *)func_L07_00333B20(moby);
            block[8] = layout[i];
        }
    }
}
/* localdecomp:end func_L07_003323F8 */

/* localdecomp:start func_L07_003326D8 */
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458[];
extern u8 *D_L07_001DF41C[];
extern u8 *func_L07_00333B20(u8 *);

/* Returns 1 while any obstacle has not yet reached the state its block asks for. */
s32 func_L07_003326D8(u8 *controller) {
    Grp_003326D8 *pvars = *(Grp_003326D8 **)(controller + 0x68);
    u16 *member;
    u8 *moby;
    u8 *block;
    s32 i = 0;

    for (; i < 3; i++) {
        for (member = D_L07_0021C020[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= *(s32 *)0x1DF458 && member != 0 &&
             ((s16)member[-1] >= 0 || member == D_L07_0021C020[pvars->ids[i]]);
             member++) {
            moby = *(u8 **)0x1DF41C + ((*member & 0x7FFF) << 8);
            if (moby == 0)
                break;
            block = func_L07_00333B20(moby);
            if (moby[0x20] != block[8])
                return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003326D8 */

/* localdecomp:start func_L07_00332848 */
typedef struct {
    s32 f0;
    s32 f4;
} E_332848;

typedef struct {
    u8 pad0[0x8A];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} T_332848;

typedef struct {
    u8 pad0[0xBF];
    u8 fBF;
} B_332848;

typedef struct {
    u8 pad0[0x68];
    B_332848 *p68;
} O_332848;

extern u8 D_001425C0[];
extern s32 D_001427F0_00332848[];
extern E_332848 D_L07_002B0EB0_00332848[];
extern T_332848 D_L07_002C72C0[];
extern s32 D_L07_001E0CD0[] __attribute__((section(".sdata")));

/* Saves the ammo of the 16 roulette weapons, fills each to its maximum and notes in pvars that
   ammo is saved. */
void func_L07_00332848(u8 *controller) {
    s32 i;

    for (i = 0; i < 16; i++) {
        s32 item = D_L07_002B0EB0_00332848[i].f0;
        s32 ammo = D_001427F0_00332848[item];
        u8 row_index = D_001425C0[item];
        T_332848 *weapon_row = &D_L07_002C72C0[row_index];

        D_L07_001E0CD0[i] = ammo;
        D_001427F0_00332848[item] = weapon_row->f8A;
    }
    ((O_332848 *)controller)->p68->fBF = 1;
}
/* localdecomp:end func_L07_00332848 */

/* localdecomp:start func_L07_003328D0 */
typedef struct { s32 idx; s32 x; } E_003328D0;
extern E_003328D0 D_L07_002B0EB0_003328D0[];
extern s32 D_L07_001E0CD0[] __attribute__((section(".sdata")));
extern s32 D_001427F0_003328D0[];

/* Puts back the ammo saved for the 16 roulette weapons, if any is saved. */
void func_L07_003328D0(u8 *controller) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    s32 i;

    if (pvars[0xBF] != 0) {
        for (i = 0; i < 16; i++) {
            s32 item = D_L07_002B0EB0_003328D0[i].idx;
            D_001427F0_003328D0[item] = D_L07_001E0CD0[i];
        }
        pvars[0xBF] = 0;
    }
}
/* localdecomp:end func_L07_003328D0 */

/* localdecomp:start func_L07_00332928 */
/* Resets the roulette weapon order to 0 to 15. */
void func_L07_00332928(u8 *controller) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *slot = pvars + 0x8F;
    s32 i;
    for (i = 15; i >= 0; i--) {
        *slot-- = i;
    }
}
/* localdecomp:end func_L07_00332928 */

/* localdecomp:start func_L07_00332958 */
typedef struct {
    u8 pad0[0x80];
    u8 order[0x10];
    u8 pad90[0x20];
    u8 current;
    u8 next;
    u16 saved_ammo;
    u16 shots_left;
} Ent_00332958;

typedef struct {
    s32 f0;
    u8 f4;
    u8 pad5[3];
} Row_00332958;

typedef struct {
    u16 h;
    u16 pad;
} Half_00332958;

extern Row_00332958 D_L07_002B0EB0[];
extern u8 D_00142CA0[];
extern Half_00332958 D_001427F0[];
extern void func_L07_00334968(u8 *arg0, s32 arg1);
extern s32 func_00382468(s32);

/* Advances weapon roulette: the upcoming weapon becomes the current one and the next owned
   weapon in the shuffled order is picked, reshuffling at the end. Records the current weapon's
   ammo and shot quota and returns its item. */
s32 func_L07_00332958(u8 *controller) {
    Ent_00332958 *pvars = *(Ent_00332958 **)(controller + 0x68);
    Row_00332958 *row;
    u8 *order;
    s32 n;
    u8 swapped;
    s32 i;

    if (pvars->next == 0xFF) {
        pvars->current = 0;
        order = pvars->order;
    } else {
        pvars->current = pvars->order[pvars->next];
        order = pvars->order;
    }

    for (;;) {
        n = pvars->next + 1;
        pvars->next = n;
        if ((u8)n >= 16) {
            pvars->next = 0;
            func_L07_00334968(order, 16);
            if (pvars->order[0] == pvars->current) {
                i = func_00382468(15) + 1;
                swapped = order[i];
                pvars->order[0] = swapped;
                order[i] = pvars->current;
            }
        }
        row = &D_L07_002B0EB0[order[pvars->next]];
        if (D_00142CA0[row->f0] != 0)
            break;
    }
    row = &D_L07_002B0EB0[pvars->current];
    pvars->saved_ammo = D_001427F0[row->f0].h;
    pvars->shots_left = row->f4;
    return row->f0;
}
/* localdecomp:end func_L07_00332958 */

/* localdecomp:start func_L07_00332A90 */
typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} Grp_00332A90;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Sub_00332A90;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x3];
    Sub_00332A90 *f24;
    u8 pad28[0x70];
    s32 f98;
} Ent_00332A90;

extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458_00332A90;
extern u8 *D_L07_001DF41C_00332A90;

/* Gives every active obstacle (moby state not 1) its class collision, so line tests can hit it.
   Returns 1 if there was any. */
s32 func_L07_00332A90(u8 *controller) {
    Grp_00332A90 *pvars = *(Grp_00332A90 **)(controller + 0x68);
    Ent_00332A90 *obstacle;
    u16 *member;
    s32 i;
    s32 any = 0;

    for (i = 0; i < 3; i++) {
        for (member = D_L07_0021C020[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L07_001DF458_00332A90 && member != 0 &&
             ((s16)member[-1] >= 0 || member == D_L07_0021C020[pvars->ids[i]]);
             member++) {
            obstacle = (Ent_00332A90 *)(D_L07_001DF41C_00332A90 + ((*member & 0x7FFF) << 8));
            if (obstacle == 0)
                break;
            if (obstacle->f20 != 1) {
                any = 1;
                obstacle->f98 = obstacle->f24->f10;
            }
        }
    }
    return any;
}
/* localdecomp:end func_L07_00332A90 */

/* localdecomp:start func_L07_00332BE0 */
typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332BE0;
typedef struct { u8 pad[0x98]; s32 f98; } Ent_00332BE0;

extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458_00332BE0;
extern u8 *D_L07_001DF41C_00332BE0;

/* Removes the collision from every obstacle. */
void func_L07_00332BE0(u8 *controller) {
    Grp_00332BE0 *pvars = *(Grp_00332BE0 **)(controller + 0x68);
    u16 *member;
    Ent_00332BE0 *obstacle;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (member = D_L07_0021C020[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L07_001DF458_00332BE0 && member != 0 &&
             ((s16)member[-1] >= 0 || member == D_L07_0021C020[pvars->ids[i]]);
             member++) {
            obstacle = (Ent_00332BE0 *)(D_L07_001DF41C_00332BE0 + ((*member & 0x7FFF) << 8));
            if (obstacle == 0)
                break;
            obstacle->f98 = 0;
        }
    }
}
/* localdecomp:end func_L07_00332BE0 */
