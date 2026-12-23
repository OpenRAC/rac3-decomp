#include "common.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* localdecomp:start func_L07_003C0BE8 */
typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
} P_003C0BE8;

extern u8 *D_001DE550_sda;
__asm__(".extern D_001DE550_sda, 4");
extern char *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 D_001426E0[];
extern u8 D_00142CBE[];
extern s32 D_00142C30[];
extern u8 D_001D5530[] __attribute__((section(".sdata")));

extern void func_L01_0042B068(s32, s32);
extern void func_L01_0045F1E8(s32, s32);
extern void func_L01_00456230(char *, s32);
extern void func_L01_004450F0(s32, s32, s32);
extern void func_L07_003C1E48(char *);
extern void func_L07_003C1E80(char *);

/* Initializes the arena terminal. On the first visit it sends the terminal straight to the
   introductory path (state 10); otherwise it fires a pending reward trigger if one is owed and
   picks the starting state. */
void func_L07_003C0BE8(u8 *moby) {
    P_003C0BE8 *vars;
    char *linked;

    func_L01_0042B068(1, 0);
    vars = *(P_003C0BE8 **)(moby + 0x68);
    D_001DE550_sda = moby;
    func_L01_0045F1E8(vars->f1C, -1);

    if ((D_00142C30[0] & 0x10000) == 0) {
        linked = D_L07_001DF41C + (vars->f8 << 8);
        func_L01_00456230(linked, 1);
        (*(void (**)(char *))(linked + 0x64))(linked);
        func_L01_004450F0((s32)moby, 0xA, -1);
        return;
    }
    if (D_001426E0[0x8F] != 0 && D_00142CBE[0] == 0) {
        func_L07_003C1E48((char *)moby);
        func_L01_004450F0((s32)moby, 1, -1);
        return;
    }
    if (D_001426E0[0x91] != 0 && D_001D5530[0xD] == 0) {
        func_L07_003C1E80((char *)moby);
        func_L01_004450F0((s32)moby, 1, -1);
        return;
    }
    func_L01_004450F0((s32)moby, 2, -1);
}
/* localdecomp:end func_L07_003C0BE8 */

/* localdecomp:start func_L07_003C0D00 */
void func_L01_003EB5E0(s32, s32);
void func_L01_004450F0(s32, s32, s32);
void func_L01_005003D0(s32, s32);

/* Leaves the arena menu: returns the hero to idle, ends the scripted camera and puts the
   terminal back in its waiting state. */
void func_L07_003C0D00(s32 moby) {
    func_L01_005003D0(0, 1);
    func_L01_003EB5E0(0, 2);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003C0D00 */

/* localdecomp:start func_L07_003C0D48 */
extern u8 *D_001DE550_sda;
__asm__(".extern D_001DE550_sda, 4");
extern u8 D_L07_001E1710_003C0D48 __asm__("D_L07_001E1710");
__asm__(".extern D_L07_001E1710, 16");
extern u8 D_L07_001E1708_003C0D48 __asm__("D_L07_001E1708");
__asm__(".extern D_L07_001E1708, 16");
extern void func_L01_00516FD8(s32, void *);
extern s32 func_00381FF0(s32);
extern void func_L07_003C0FC8(void *, void *, void *, void *);
extern void func_L07_003C17C0(void *);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_004450F0(s32, s32, s32);

/* Opens the arena challenge menu: fills in the labels, works out which challenges are completed
   and which are open, draws the list and freezes the hero. */
void func_L07_003C0D48(void) {
    u8 *moby = D_001DE550_sda;
    u8 *vars = *(u8 **)(moby + 0x68);

    func_L01_00516FD8(0x47001E, &D_L07_001E1710_003C0D48);
    func_L01_00516FD8(0x470019, (void *)func_00381FF0(0xC45));
    func_L01_00516FD8(0x47001A, &D_L07_001E1708_003C0D48);
    func_L01_00516FD8(0x470007, (void *)func_00381FF0(0xC44));
    func_L07_003C0FC8(vars + 0x20, vars + 0x24, vars + 0x39, vars + 0x3A);
    func_L07_003C17C0(moby);
    func_L01_005003D0(0x74, 1);
    func_L01_004450F0((s32)moby, 4, -1);
}
/* localdecomp:end func_L07_003C0D48 */

/* localdecomp:start func_L07_003C0E08 */
extern char *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

extern void func_L07_00330748(s32 a);
void func_L01_004450F0(s32, s32, s32);
/* Starts a challenge of the first kind by calling func_L07_00330748 on the terminal's second
   linked moby, then sets state 6. kind is not used. */
void func_L07_003C0E08(O_B *moby, s32 kind) {
    func_L07_00330748((s32)(D_L07_001DF41C + (moby->p68->idx << 8)));
    func_L01_004450F0((s32)moby, 6, -1);
}
/* localdecomp:end func_L07_003C0E08 */

/* localdecomp:start func_L07_003C0E58 */
extern char *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern void func_L01_004F50C8(void *a, void *b, s32 c, s32 d);
extern void func_L07_003BA500(void *p, s32 flag);

/* Starts a challenge of the second kind: moves the hero to the terminal's first linked moby,
   starts it with the given variant and sets state 5. */
void func_L07_003C0E58(char *moby, s32 variant) {
    char *controller = D_L07_001DF41C + (**(s32 **)(moby + 0x68) << 8);
    func_L01_004F50C8(controller + 0x10, controller + 0xF0, 0x74, 1);
    func_L07_003BA500(controller, variant & 0xFF);
    func_L01_004450F0(moby, 5, -1);
}
/* localdecomp:end func_L07_003C0E58 */

/* localdecomp:start func_L07_003C0ED8 */
typedef struct { u8 pad0[4]; s16 h4; u8 pad6[0x1E]; } E_003C0ED8;
extern E_003C0ED8 D_L07_002BC920[];
extern void func_L07_003C0F40(u8 *);
/* Moves on from a won challenge: starts its follow-on round if the table names one, otherwise
   sets state 8 to fade out. */
void func_L07_003C0ED8(u8 *moby, s32 challenge) {
    u8 *vars = *(u8 **)(moby + 0x68);
    E_003C0ED8 *entry = &D_L07_002BC920[challenge];
    if (entry->h4 == -1) {
        func_L01_004450F0(moby, 8, -1);
    } else {
        vars[0x38] = entry->h4;
        func_L07_003C0F40(moby);
    }
}
/* localdecomp:end func_L07_003C0ED8 */

/* localdecomp:start func_L07_003C0F40 */
typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    u8 b38;
    u8 pad39[2];
    u8 b3B;
} S_003C0F40;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 pad4[0x20];
} E_003C0F40;

extern E_003C0F40 D_L07_002BC920_003C0F40[];
extern void func_L07_003C0E08(O_B *, s32);
extern void func_L07_003C0E58(char *, s32);
extern void func_L01_004596E8(s32, s32);
extern void func_L01_00459AF8(void);
extern void func_L01_005003D0(s32, s32);

/* Starts the currently selected challenge with the routine for its kind, clears the previous
   result and returns the hero to idle. */
void func_L07_003C0F40(u8 *moby) {
    S_003C0F40 *vars = *(S_003C0F40 **)(moby + 0x68);
    E_003C0F40 *entry = &D_L07_002BC920_003C0F40[vars->b38];

    if (entry->b0 == 0) {
        func_L07_003C0E08((O_B *)moby, entry->h2);
    } else {
        func_L07_003C0E58((char *)moby, entry->h2);
    }
    func_L01_004596E8(0, 0);
    func_L01_00459AF8();
    vars->f30 = 0;
    vars->b3B = 0;
    func_L01_005003D0(0, 1);
}
/* localdecomp:end func_L07_003C0F40 */

/* localdecomp:start func_L07_003C0FC8 */
extern u8 D_001426E0[];

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
} E_003C0FC8;

extern E_003C0ED8 D_L07_002BC920[];
extern s32 func_L07_003C1120(s32);

/* Builds the bit masks of completed and open challenges (31 in all) and their counts. A
   challenge is open when its requirement is met, every prerequisite challenge is completed and
   it has not been completed itself. */
void func_L07_003C0FC8(void *done_mask_out, void *open_mask_out, void *done_count_out, void *open_count_out) {
    s32 *done_mask = done_mask_out;
    s32 *open_mask = open_mask_out;
    u8 *done_count = done_count_out;
    u8 *open_count = open_count_out;
    s32 i;
    s32 j;

    *done_mask = 0;
    *done_count = 0;
    *open_mask = 0;
    *open_count = 0;
    for (i = 0; i < 0x1F; i++) {
        if (D_001426E0[0x8E + i] != 0) {
            *done_mask |= 1 << i;
            (*done_count)++;
        }
    }
    for (j = 0; j < 0x1F; j++) {
        E_003C0FC8 *entry = &((E_003C0FC8 *)D_L07_002BC920)[j];

        if (entry->f1C != -1) {
            if (func_L07_003C1120(entry->f1C) == 0) {
                continue;
            }
        }
        if ((entry->f20 & *done_mask) != entry->f20) {
            continue;
        }
        *open_mask |= 1 << j;
        (*open_count)++;
    }
    *open_mask &= ~*done_mask;
    *open_count -= *done_count;
}
/* localdecomp:end func_L07_003C0FC8 */

/* localdecomp:start func_L07_003C1120 */
extern u8 D_0014275B[];
/* Tells whether a challenge requirement is met: requirement 0 needs the progress byte
   D_0014275B, any other value always passes. */
s32 func_L07_003C1120(s32 requirement) {
    if (requirement == 0) {
        return D_0014275B[0];
    }
    return 1;
}
/* localdecomp:end func_L07_003C1120 */

/* localdecomp:start func_L07_003C1138 */
typedef struct { u8 pad0[0x68]; u8 *p68; } W_003C1138;

typedef struct {
    u8 pad0[0xC];
    u8 bC;
    u8 padD[3];
    s32 f10;
    u8 pad14[0x10];
} E_003C1138;

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    u8 b38;
    u8 pad39[2];
    u8 b3B;
} S_003C1138;

extern E_003C1138 D_L07_002BC920_003C1138[];
extern u8 D_001426E0[];
extern s32 D_00142660[];
extern u8 D_001D54B9_003C1138;
__asm__(".extern D_001D54B9_003C1138, 16");
extern u8 D_L07_001DE554;
extern u8 D_L07_001DE555;

extern s32 func_L07_003C12A8();
extern s32 func_L07_003C1360(s32);
extern void func_L01_00459C50(s32);
extern void func_0039EC28(s32, s32);
extern void func_L01_004450F0(s32, s32, s32);

/* Records a won challenge: grants its one-off reward or else pays the bolt prize, counts the
   win, awards a skill point and notes when all 31 are done, then shows the result screen. */
void func_L07_003C1138(W_003C1138 *moby, s32 challenge) {
    E_003C1138 *entry = &D_L07_002BC920_003C1138[challenge];
    S_003C1138 *vars = (S_003C1138 *)moby->p68;
    s32 prize;
    s32 i;
    s32 all_done;

    if (func_L07_003C12A8(moby, entry->f10) == 0 || entry->bC != 0) {
        prize = func_L07_003C1360(challenge);
        vars->f30 = prize;
        D_00142660[0] += prize;
    } else {
        vars->f30 = -1;
    }

    if (D_001426E0[challenge + 0x8E] < 0xFF) {
        D_001426E0[challenge + 0x8E]++;
    }

    if (D_001D54B9_003C1138 == 0) {
        if (D_001426E0[0x9C] != 0 && D_001426E0[0xAC] != 0) {
            func_L01_00459C50(9);
        }
    }

    if (D_001426E0[0xBC] == 0) {
        all_done = 1;
        i = 0;
        for (;;) {
            if (i >= 0x1F) {
                break;
            }
            if (D_001426E0[i + 0x8E] == 0) {
                all_done = 0;
                break;
            }
            i++;
        }
        if (all_done) {
            vars->b3B = 1;
            D_001426E0[0xBC] = 1;
        }
    }

    func_0039EC28(1, -1);
    D_L07_001DE555 = 0;
    D_L07_001DE554 = 0;
    func_L01_004450F0((s32)moby, 7, -1);
}
/* localdecomp:end func_L07_003C1138 */

/* localdecomp:start func_L07_003C12A8 */
typedef struct { u8 pad0[0x68]; u8 *p68; } O_003C12A8;

extern u8 D_00142CBE[];
extern u8 D_001426F5[];
extern u8 D_001D553D_003C12A8;
extern u8 D_001D5551_003C12A8;
__asm__(".extern D_001D553D_003C12A8, 16");
__asm__(".extern D_001D5551_003C12A8, 16");
extern void func_0039EF28(void);
extern void func_L07_003C1E48(char *);
extern void func_L07_003C1E80(char *);

/* Grants the one-off reward of the given type if the player does not have it yet, queuing the
   trigger to run when the terminal returns. Returns 1 if the reward counts as new (no bolts are
   paid then). */
s32 func_L07_003C12A8(O_003C12A8 *moby, s32 reward) {
    u8 *vars = moby->p68;
    s32 granted = 0;

    switch (reward) {
    case 2:
        if (D_001D5551_003C12A8 != 0) break;
        return 1;
    case 0:
        if (D_00142CBE[0] != 0) break;
        *(void **)(vars + 0x2C) = func_L07_003C1E48;
        D_001426F5[0] = 1;
        func_0039EF28();
        granted = 1;
        break;
    case 1:
        if (D_001D553D_003C12A8 != 0) break;
        *(void **)(vars + 0x2C) = func_L07_003C1E80;
        granted = 1;
        break;
    }
    return granted;
}
/* localdecomp:end func_L07_003C12A8 */
