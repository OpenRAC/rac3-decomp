#include "common.h"

typedef struct E_003354A0 {
    u8 pad0[0x9E];
    u8 challenge;
    u8 round;
    u8 pad1[4];
    s16 frames_left;
} E_003354A0;
typedef struct O_003354A0 {
    u8 pad0[0x68];
    E_003354A0 *f68;
} O_003354A0;

/* localdecomp:start func_L07_00334B68 */
s32 func_00382498(s32, s32);
s32 func_L07_003A2380(s32, s32, s32, s32);

/* Queues a random announcer line from 0x43 to 0x46, for a run of quick kills. */
void func_L07_00334B68(s32 controller) {
    func_L07_003A2380(func_00382498(0x43, 0x46) & 0xFF, controller, 0, 0x64);
}
/* localdecomp:end func_L07_00334B68 */

/* localdecomp:start func_L07_00334BA8 */
s32 func_00382498(s32, s32);
s32 func_L07_003A2380(s32, s32, s32, s32);

/* Queues a random announcer line from 0x47 to 0x49, for heavy recent damage. */
void func_L07_00334BA8(s32 controller) {
    func_L07_003A2380(func_00382498(0x47, 0x49) & 0xFF, controller, 0, 0x64);
}
/* localdecomp:end func_L07_00334BA8 */

/* localdecomp:start func_L07_00334BE8 */
s32 func_00382498(s32, s32);
s32 func_L07_003A2380(s32, s32, s32, s32);

/* Queues a random announcer line from 0x4A to 0x4E, for many kills or much damage since the last
   one. */
void func_L07_00334BE8(s32 controller) {
    func_L07_003A2380(func_00382498(0x4A, 0x4E) & 0xFF, controller, 0, 0x64);
}
/* localdecomp:end func_L07_00334BE8 */

/* localdecomp:start func_L07_00334C28 */
typedef struct { u8 pad[0xE0]; u32 flags; } Data_00334C28;
typedef struct { s32 pad[2]; s32 count; } Progress_00334C28;
typedef struct { u8 pad[0x2808]; u8 *target; u8 gap[0x44]; s32 count; } State_00334C28;
extern Progress_00334C28 D_00142660[];
extern State_00334C28 D_001A4BE0[];
/* Announcer reaction when the hero loses health: below an eighth or a quarter of maximum it may
   say one of the low-health lines (each once), otherwise a line that depends on the class of the
   moby at hero+0x2808. */
void func_L07_00334C28(s32 controller) {
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_L07_003A2380(s32, s32, s32, s32);
    Data_00334C28 *pvars = *(Data_00334C28 **)(controller + 0x68);
    s32 pick;
    if ((D_00142660[0].count >> 3) >= D_001A4BE0[0].count) {
        switch (pick = func_00382468(3)) {
        case 0:
            if (!(pvars->flags & 0x40)) {
                func_L07_003A2380(0x59, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x40;
                pvars->flags = pick;
                return;
            }
        case 1:
            if (!(pvars->flags & 0x80)) {
                func_L07_003A2380(0x5A, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x80;
                pvars->flags = pick;
                return;
            }
        }
    }
    if ((D_00142660[0].count >> 2) >= D_001A4BE0[0].count) {
        switch (pick = func_00382468(3)) {
        case 0:
            if (!(pvars->flags & 0x100)) {
                func_L07_003A2380(0x57, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x100;
                pvars->flags = pick;
                return;
            }
        case 1:
            if (!(pvars->flags & 0x200)) {
                func_L07_003A2380(0x58, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x200;
                pvars->flags = pick;
                return;
            }
        }
    }
    if (D_001A4BE0[0].target) {
        switch (*(s16 *)(D_001A4BE0[0].target + 0xAA)) {
        case 0x1A18:
            if (func_00382468(5) == 0) {
                func_L07_003A2380(0x5B, controller, 0, 100);
                return;
            }
        case 0x1769: case 0x195E: case 0x19BE: case 0x19D2:
        case 0x1D88: case 0x1D89: case 0x1D8B: case 0x1D8C:
            func_L07_003A2380(func_00382498(0x54, 0x56) & 0xFF, controller, 0, 100);
            return;
        }
    }
    func_L07_003A2380(func_00382498(0x52, 0x53) & 0xFF, controller, 0, 100);
}
/* localdecomp:end func_L07_00334C28 */

/* localdecomp:start func_L07_00334EC0 */
typedef union U_00334EC0 {
    u32 w;
    u8 b;
} U_00334EC0;
typedef struct S_00334EC0 {
    u8 pad0[0xE0];
    U_00334EC0 said_lines;
} S_00334EC0;
typedef struct O_00334EC0 {
    u8 pad0[0x68];
    S_00334EC0 *f68;
} O_00334EC0;

s32 func_00382468(s32);
s32 func_00382498(s32, s32);
s32 func_L07_003A2380(s32, s32, s32, s32);

/* Fills a silence: the first time one opening line, the next time two more, then half the time a
   random line from 0x62 to 0x69. Returns 1 if it said something. */
s32 func_L07_00334EC0(s32 controller) {
    S_00334EC0 *pvars = ((O_00334EC0 *)controller)->f68;

    if (pvars->said_lines.w & 1) {
        if (!(pvars->said_lines.w & 2)) {
            func_L07_003A2380(0x3D, controller, 0, 0x64);
            func_L07_003A2380(0x3E, controller, 0, 0x258);
            pvars->said_lines.w |= 2;
            return 1;
        }
    }
    if ((pvars->said_lines.b ^ 1) & 1) {
        func_L07_003A2380(0x3C, controller, 0, 0x64);
        pvars->said_lines.w |= 1;
        return 1;
    }
    if (func_00382468(2)) {
        func_L07_003A2380(func_00382498(0x62, 0x69) & 0xFF, controller, 0, 0x64);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00334EC0 */

/* localdecomp:start func_L07_00334FB0 */
typedef struct Row_00334FB0 {
    u8 pad0[4];
    u8 *f4;
    u8 *f8;
    u8 fC;
} Row_00334FB0;
typedef struct Res_00334FB0 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    s32 f4;
    s32 f8;
} Res_00334FB0;
typedef struct Ent_00334FB0 {
    u8 pad0[0x9E];
    u8 f9E;
    u8 f9F;
} Ent_00334FB0;
typedef struct Obj_00334FB0 {
    u8 pad0[0x68];
    Ent_00334FB0 *f68;
} Obj_00334FB0;

extern Row_00334FB0 D_L07_002B0D40_00334FB0[];
extern s32 func_L07_00333460(s32, s32);
extern s32 func_L07_003A2380(s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);

/* Announces the upcoming round's main rule (time limit, health drain, forced weapon or roulette,
   or per-round rules), else a general line. Used for boss challenges and ones already seen. */
void func_L07_00334FB0(s32 controller) {
    Ent_00334FB0 *pvars = ((Obj_00334FB0 *)controller)->f68;
    Res_00334FB0 *objective;
    s32 challenge;
    s32 said;

    challenge = pvars->f9E;
    said = 0;
    if (D_L07_002B0D40_00334FB0[challenge].fC == 0) {
        objective = (Res_00334FB0 *)func_L07_00333460(challenge, pvars->f9F);
        if (objective->f4 != -1) {
            func_L07_003A2380(0x2B, controller, 0, 0x64);
            said = 1;
        }
        if (!said) {
            if (objective->f2 != 0) {
                func_L07_003A2380(0x37, controller, 0, 0x64);
                said = 1;
            }
            if (!said) {
                if (objective->f8 != -1) {
                    func_L07_003A2380(0x2E, controller, 0, 0x64);
                    said = 1;
                }
                if (!said) {
                    if (objective->f3 != 0) {
                        func_L07_003A2380(0x30, controller, 0, 0x64);
                        said = 1;
                    }
                }
            }
        }
    } else {
        func_L07_003A2380(0x3A, controller, 0, 0x64);
        said = 1;
    }
    if (!said) {
        func_L07_003A2380(func_00382498(0x27, 0x29) & 0xFF, controller, 0, 0x64);
    }
}
/* localdecomp:end func_L07_00334FB0 */

/* localdecomp:start func_L07_003350F0 */
typedef struct {
    u8 pad[0xC];
    u8 f0C;
    u8 pad2[3];
} Ent_003350F0;

typedef struct {
    u8 pad0[0x9E];
    u8 f9E;
    u8 f9F;
} E_003350F0;

typedef struct {
    u8 pad0[0x68];
    E_003350F0 *f68;
} O_003350F0;

extern Ent_003350F0 D_L07_002B0D40_003350F0[];
extern s32 func_L07_00333460(s32, s32);
extern s32 func_L07_003A2380(s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);

/* Announces the upcoming round's main rule the first time a challenge is played, with the longer
   set of lines. */
void func_L07_003350F0(O_003350F0 *controller) {
    E_003350F0 *pvars = controller->f68;
    u8 challenge = pvars->f9E;
    s32 *objective;
    s32 said = 0;

    if (((Ent_003350F0 *)((u8 *)D_L07_002B0D40_003350F0 + (challenge << 4)))->f0C == 0) {
        objective = (s32 *)func_L07_00333460(challenge, pvars->f9F);
        if (objective[1] != -1) {
            func_L07_003A2380(0x2B, (s32)controller, 0, 0x64);
            said = 1;
        }
        if (said == 0) {
            if (((u8 *)objective)[2] != 0) {
                func_L07_003A2380(0x36, (s32)controller, 0, 0x64);
                said = 1;
            }
        }
        if (said == 0) {
            if (objective[2] != -1) {
                func_L07_003A2380(0x2D, (s32)controller, 0, 0x64);
                said = 1;
            }
        }
        if (said == 0) {
            if (((u8 *)objective)[3] != 0) {
                func_L07_003A2380(0x2F, (s32)controller, 0, 0x64);
                said = 1;
            }
        }
    } else {
        func_L07_003A2380(0x3A, (s32)controller, 0, 0x64);
        said = 1;
    }
    if (said == 0) {
        func_L07_003A2380(func_00382498(0x27, 0x29) & 0xFF, (s32)controller, 0, 0x64);
    }
}
/* localdecomp:end func_L07_003350F0 */

/* localdecomp:start func_L07_00335230 */
s32 func_00382468(s32);
s32 func_00382498(s32, s32);
s32 func_L07_003A2380(s32, s32, s32, s32);

/* Queues the announcer's closing line on a win: one of two particular lines a quarter of the
   time each, else a random one from 0x67 to 0x69. */
void func_L07_00335230(s32 controller) {
    s32 pick = func_00382468(4);

    switch (pick) {
    case 0:
        func_L07_003A2380(0x4F, controller, 0, 0x64);
        break;
    case 1:
        func_L07_003A2380(0x50, controller, 0, 0x64);
        break;
    default:
        func_L07_003A2380(func_00382498(0x67, 0x69) & 0xFF, controller, 0, 0x64);
        break;
    }
}
/* localdecomp:end func_L07_00335230 */

/* localdecomp:start func_L07_003352B8 */
typedef struct S_003352B8 {
    u8 pad0[0xB1];
    u8 roulette_next;
    u8 pad1[0xE0 - 0xB2];
    u32 said_lines;
} S_003352B8;
typedef struct O_003352B8 {
    u8 pad0[0x68];
    S_003352B8 *f68;
} O_003352B8;

s32 func_00382468(s32);
s32 func_L07_003A2380(s32, s32, s32, s32);

/* Announcer remark after roulette changes weapon: the line owed for running low, or else
   sometimes a one-time line about the change, certain weapons or the third weapon onwards. */
void func_L07_003352B8(O_003352B8 *controller, s32 item) {
    S_003352B8 *pvars = controller->f68;
    s32 pick;

    pvars->said_lines &= ~0x8000;
    if (pvars->said_lines & 0x10000) {
        func_L07_003A2380(0x32, (s32)controller, 0, 0x64);
        pvars->said_lines &= ~0x10000;
        return;
    }
    pick = func_00382468(6);
    switch (pick) {
    case 0:
        if (!(pvars->said_lines & 0x1000)) {
            func_L07_003A2380(0x33, (s32)controller, 0, 0x64);
            pvars->said_lines |= 0x1000;
        }
        break;
    case 1:
        switch (item) {
        case 0x13:
        case 0x27:
        case 0x3F:
        case 0x97:
            if (!(pvars->said_lines & 0x2000)) {
                func_L07_003A2380(0x34, (s32)controller, 0, 0x64);
                pvars->said_lines |= 0x2000;
            }
            break;
        }
        break;
    case 2:
        if (pvars->roulette_next >= 3 && !(pvars->said_lines & 0x4000)) {
            func_L07_003A2380(0x35, (s32)controller, 0, 0x64);
            pvars->said_lines |= 0x4000;
        }
        break;
    }
}
/* localdecomp:end func_L07_003352B8 */

/* localdecomp:start func_L07_00335448 */
extern void func_L03_003AECB0(void *);
extern void func_L01_00516FD8(s32, void *);
extern u8 D_L07_001E0D10_00335448 __asm__("D_L07_001E0D10");
__asm__(".extern D_L07_001E0D10, 16");
extern u8 D_L07_001E0D20_00335448 __asm__("D_L07_001E0D20");
__asm__(".extern D_L07_001E0D20, 16");
extern void func_L07_003354A0(O_003354A0 *);

/* Creates the challenge HUD: the segment gauge, its two text elements and their strings. */
void func_L07_00335448(O_003354A0 *controller) {
    func_L03_003AECB0(controller);
    func_L01_00516FD8(0x150006, &D_L07_001E0D10_00335448);
    func_L01_00516FD8(0x150007, &D_L07_001E0D20_00335448);
    func_L07_003354A0(controller);
}
/* localdecomp:end func_L07_00335448 */

/* localdecomp:start func_L07_003354A0 */
extern u8 D_L07_002B0D40[];
extern u8 D_L07_001DD128[];
extern u8 D_L07_001E0D10[];
extern u8 D_L07_001DD130[];
extern u8 D_L07_001E0D20[];
extern void func_11B2E8(long, ...);
extern s32 func_00381FF0(s32);
extern void func_L03_0032FAB8(s32, s32 *, s32 *);
s32 func_L07_00333460(s32, s32);

/* Rewrites the HUD's two strings: the round out of the total, and the time left as minutes and
   seconds (or text 0x1921 without a time limit). */
void func_L07_003354A0(O_003354A0 *controller) {
    E_003354A0 *pvars;
    s32 time[2];
    s32 *objective;
    s32 text, minutes, seconds;

    pvars = controller->f68;
    func_11B2E8((long)D_L07_001E0D10, D_L07_001DD128, pvars->round + 1, *(s16 *)(D_L07_002B0D40 + pvars->challenge * 16));
    objective = (s32 *)func_L07_00333460(pvars->challenge, pvars->round);
    if (objective[1] != -1) {
        func_L03_0032FAB8(pvars->frames_left, &time[0], &time[1]);
        seconds = time[1];
        minutes = time[0];
        func_11B2E8((long)D_L07_001E0D20, D_L07_001DD130, minutes, seconds);
    } else {
        text = func_00381FF0(0x1921);
        func_11B2E8((long)D_L07_001E0D20, text);
    }
}
/* localdecomp:end func_L07_003354A0 */

/* localdecomp:start func_L07_00335558 */
typedef struct St_00335558 {
    u8 pad0[0x80];
    u8 order[0x30];
    u8 current;
    u8 next;
    u8 padB2[2];
    s16 shots_left;
} St_00335558;
typedef struct Obj_00335558 {
    u8 pad0[0x68];
    St_00335558 *f68;
} Obj_00335558;
typedef struct Row_00335558 {
    s32 w0;
    s32 w4;
} Row_00335558;
typedef struct GunRow_00335558 {
    u8 pad0[0x38];
    u16 icon;
    u8 pad1[0xF0 - 0x3A];
} GunRow_00335558;

extern Row_00335558 D_L07_002B0EB0[];
extern GunRow_00335558 D_L07_002C72C0[];
extern u8 D_001425C0[];
extern void func_L01_00480060(void);
extern void func_L01_0047B798(s32, s32);
extern void func_L01_0047B820(s32, s32);
extern void func_L01_0047B9B8(s32);
extern void func_L01_0047C220(s32);

/* Shows the weapon HUD for roulette: the current weapon's icon, shots left and XP, and the next
   weapon's icon. */
void func_L07_00335558(Obj_00335558 *controller) {
    St_00335558 *pvars = controller->f68;
    Row_00335558 *row;
    GunRow_00335558 *weapon_row;

    func_L01_00480060();
    row = &D_L07_002B0EB0[pvars->current];
    weapon_row = &D_L07_002C72C0[D_001425C0[row->w0]];
    func_L01_0047B798(weapon_row->icon, 0);
    func_L01_0047B820(pvars->shots_left, 0);
    func_L01_0047B9B8(row->w0);
    func_L01_0047C220(8);
    /* Offsets the base so that f80[0] reads the order entry of the next weapon. */
    pvars = (St_00335558 *)((u8 *)pvars + pvars->next);
    row = &D_L07_002B0EB0[pvars->order[0]];
    weapon_row = &D_L07_002C72C0[D_001425C0[row->w0]];
    func_L01_0047B798(weapon_row->icon, 1);
}
/* localdecomp:end func_L07_00335558 */
