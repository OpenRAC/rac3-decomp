#include "common.h"

typedef struct S_004E56D0 {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} S_004E56D0;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} S_004E6988;

extern S_004E6988 D_001A4BE0;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L30_004CF4B0(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} P_004E6D08;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    P_004E6D08 *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} S_004E6D08;

typedef struct Hero_4E5BF0 {
    u8 pad0[0x208];
    s16 h208;
    u8 pad20A[0x1B08 - 0x20A];
    s32 w1B08;
} Hero_4E5BF0;
typedef struct Slot_4E5BF0 {
    u8 pad0[0x58];
    f32 rate;
    u8 pad5C[4];
    s32 busy;
    u8 pad64[0xC];
} Slot_4E5BF0;

/* localdecomp:start func_L30_004E5370 */
typedef struct {
    u8 pad0[0xBDC];
    s16 hBDC;
    u8 pad1[0xC0C - 0xBDE];
    s32 wC0C;
    u8 pad2[0xC18 - 0xC10];
    f32 fC18;
    u8 pad3[0x1AC0 - 0xC1C];
    u8 *p1AC0;
    u8 pad4[0x1ACC - 0x1AC4];
    f32 f1ACC;
    u8 pad5[0x25C4 - 0x1AD0];
    s32 w25C4;
} S_004E5370;

extern f32 D_001DBF80_sda[] __attribute__((section(".sdata")));
extern f32 D_001DBF90_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DBF80_sda, 8");
__asm__(".extern D_001DBF90_sda, 8");

/* Returns 1 while the vid-comic hero's melee attack (state 0x9D, or the object at hero +0x1AC0
   in mode 0x21) is inside the hit window of its attack row, else 0. */
s32 func_L30_004E5370(void) {
    s32 holding_item = 0;
    f32 anim_frame;

    if (((S_004E5370 *)&D_001A4BE0)->p1AC0 != 0) {
        holding_item = ((S_004E5370 *)&D_001A4BE0)->p1AC0[0x23] == 0x21;
    }
    if (((S_004E5370 *)&D_001A4BE0)->w25C4 != 0x9D && !holding_item) {
        return 0;
    }
    anim_frame = ((S_004E5370 *)&D_001A4BE0)->fC18;
    if (holding_item) {
        anim_frame = ((S_004E5370 *)&D_001A4BE0)->f1ACC;
    }
    if (((S_004E5370 *)&D_001A4BE0)->wC0C == 0) {
        s32 attack_row = ((S_004E5370 *)&D_001A4BE0)->hBDC;
        if (D_001DBF80_sda[attack_row] <= anim_frame && anim_frame <= D_001DBF90_sda[attack_row]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E5370 */

/* localdecomp:start func_L30_004E5410 */
#include "vu0.h"
/* log: (s32)func_L30_0041FE40(...) switch; -4 passed through an s32 local (retail converts it
 * at run time with cvt.s.w; a literal folds to lui 0xc080); fabs_asm (not __builtin_fabsf)
 * fixes the f2260/f2264 load order -> MATCH. */
typedef struct {
    u8 pad0[0x43];
    u8 b43;
} P_004E5410;

typedef struct {
    u8 pad0[0xC08];
    s32 wC08;
    u8 pad1[0x1B24 - 0xC0C];
    void *p1B24;
    u8 pad2[0x2260 - 0x1B28];
    f32 f2260;
    f32 f2264;
    u8 pad3[0x25C0 - 0x2268];
    P_004E5410 *p25C0;
    u8 pad4[0x2838 - 0x25C4];
    f32 f2838;
} S_004E5410;

extern u8 *D_001D52FC;
extern f32 func_0038D160(f32, f32);
extern f32 func_L30_0041FE40(s32, f32);

/* Chooses the vid-comic hero's aiming animation from the stick direction (eight-way, sequences
   0x11 to 0x1D). With a small stick and the 0x20 button not held, or no weapon moby, it plays
   sequence 0x10 instead. */
void func_L30_004E5410(void) {
    f32 stick[2];
    s32 sequence;
    s32 current_sequence;
    s32 blend_ticks = -4;

    if ((((S_004E5410 *)&D_001A4BE0)->f2838 < 0.2f && !(*(s32 *)(D_001D52FC + 0x1A0) & 0x20))
        || ((S_004E5410 *)&D_001A4BE0)->p1B24 == 0) {
        if (((S_004E5410 *)&D_001A4BE0)->p25C0->b43 != 0x10) {
            func_L01_0050FB40(0x10, 0, 6.0f);
        }
        return;
    }
    sequence = 0x17;
    stick[0] = fabs_asm(((S_004E5410 *)&D_001A4BE0)->f2260);
    stick[1] = ((S_004E5410 *)&D_001A4BE0)->f2264;
    switch ((s32)func_L30_0041FE40(0, func_0038D160(stick[0], stick[1]) / 0.7853982f)) {
    case -1:
        sequence = 0x1A;
        break;
    case 1:
        sequence = 0x14;
        break;
    case 2:
        sequence = 0x11;
        break;
    case -2:
        sequence = 0x1D;
        break;
    }
    current_sequence = ((S_004E5410 *)&D_001A4BE0)->p25C0->b43;
    if (current_sequence == sequence) {
        return;
    }
    if (!(((S_004E5410 *)&D_001A4BE0)->wC08 & 2) && (u32)(current_sequence - 0x11) < 0xF) {
        return;
    }
    func_L01_0050FB40(sequence, 0, blend_ticks);
}
/* localdecomp:end func_L30_004E5410 */

/* localdecomp:start func_L30_004E5598 */
#include "vu0.h"
/* log: switch with three separate (identical) case bodies gives retail's 1/<2/0/2 decision tree
 * (a merged case 0..2 gives a range check); fabs_asm (as func_L30_004E5410) schedules abs.s after
 * c.lt.s where __builtin_fabsf put it before -> MATCH. 0x3E6147AF is 0.22000001f. */
typedef struct {
    u8 pad0[0x1B4];
    f32 f1B4;
    s32 w1B8;
    u8 pad1[0x344 - 0x1BC];
    f32 f344;
    u8 pad2[0xBDC - 0x348];
    s16 hBDC;
    u8 pad3[0x25C0 - 0xBDE];
    u8 *p25C0;
    s32 w25C4;
} S_004E5598;

extern void func_L01_004F40A8(void *, void *);
extern void func_L01_004EF178(f32);

/* While the vid-comic hero is in state 0x9D, drives him forward in the direction he faces for
   the first 6 frames of the state (speed 0.22 x 1.7), then stops him. */
void func_L30_004E5598(void) {
    f32 step;
    f32 facing;
    s32 lunge_frames;
    f32 ground_pos[4];

    if (((S_004E5598 *)&D_001A4BE0)->w25C4 != 0x9D) {
        return;
    }
    facing = 1.0f;
    if (*(u16 *)(((S_004E5598 *)&D_001A4BE0)->p25C0 + 0x34) & 0x8000) {
        facing = -1.0f;
    }
    step = 0.0f;
    lunge_frames = 0;
    switch (((S_004E5598 *)&D_001A4BE0)->hBDC) {
    case 0:
        step = 0.22000001f;
        lunge_frames = 6;
        break;
    case 1:
        step = 0.22000001f;
        lunge_frames = 6;
        break;
    case 2:
        step = 0.22000001f;
        lunge_frames = 6;
        break;
    }
    facing *= 1.7f;
    func_L01_004F40A8((u8 *)&D_001A4BE0 + 0x2C0, ground_pos);
    ((S_004E5598 *)&D_001A4BE0)->f344 = ground_pos[1];
    if (((S_004E5598 *)&D_001A4BE0)->w1B8 < lunge_frames) {
        ((S_004E5598 *)&D_001A4BE0)->f1B4 = fabs_asm(step * facing);
        if (facing > 0.0f) {
            func_L01_004EF178(0.0f);
        } else {
            func_L01_004EF178(3.1415927f);
        }
    } else {
        ((S_004E5598 *)&D_001A4BE0)->f1B4 = 0.0f;
    }
}
/* localdecomp:end func_L30_004E5598 */

/* localdecomp:start func_L30_004E56D0 */
/* Spawns the moby for the vid-comic hero's current weapon type (+0x1B04) and stores it at hero
   +0x1B24, copying the hero moby's lighting word. */
void func_L30_004E56D0(void) {
    u8 *weapon = 0;

    switch (((S_004E56D0 *)&D_001A4BE0)->x1B04) {
    case 1:
        weapon = func_003C24B0(0x15D5, 0x80);
        break;
    case 2:
        weapon = func_003C24B0(0x1C7D, 0x80);
        break;
    case 4:
        weapon = func_003C24B0(0x1C7E, 0x80);
        break;
    case 3:
    case 5:
        weapon = func_003C24B0(0x1C7C, 0x80);
        break;
    default:
        break;
    }

    if (weapon != 0) {
        ((S_004E56D0 *)&D_001A4BE0)->x1B24 = weapon;
        *(s16 *)(weapon + 0x32) = 0xFF;
        weapon[0x31] = 1;
        *(long *)(weapon + 0x38) = *(long *)(((S_004E56D0 *)&D_001A4BE0)->x25C0 + 0x38);
    }
}
/* localdecomp:end func_L30_004E56D0 */

/* localdecomp:start func_L30_004E5788 */
typedef struct {
    u8 pad0[0x2708];
    s32 ring[16];
    s32 idx;
} S_004E5788;

extern u8 *D_001D52FC;
typedef struct {
    u8 pad[7];
    u8 b7;
} B_004E5788;
extern B_004E5788 D_001D5468_004E5788;
extern B_004E5788 D_001D5498_004E5788;
__asm__(".extern D_001D5468_004E5788, 16");
__asm__(".extern D_001D5498_004E5788, 16");
extern s32 D_001DBFA0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DBFA0_sda, 8");
extern void func_L30_004E71F0(s32);

/* Records each newly pressed pad button in a 16-entry ring and, when the latest presses match
   the button sequence in D_L30_001DBFA0, toggles a flag and swaps the hero's costume moby to
   match. Always returns 0. */
s32 func_L30_004E5788(void) {
    s32 pressed = *(s32 *)(D_001D52FC + 0x1A4);
    s32 i;
    s32 j;
    s32 ring_pos;
    s32 code_length;
    s32 enabled;

    if (pressed == 0) {
        return 0;
    }
    ((S_004E5788 *)&D_001A4BE0)->ring[((S_004E5788 *)&D_001A4BE0)->idx] = pressed;
    ((S_004E5788 *)&D_001A4BE0)->idx++;
    for (i = 0; i < 1; i++) {
        code_length = 0;
        while (D_001DBFA0_sda[code_length] != 0) {
            code_length++;
        }
        if (code_length == 0) {
            continue;
        }
        ring_pos = ((S_004E5788 *)&D_001A4BE0)->idx - code_length;
        if (ring_pos < 0) {
            ring_pos += 16;
        }
        for (j = 0; j < code_length; j++) {
            if (((S_004E5788 *)&D_001A4BE0)->ring[ring_pos] != D_001DBFA0_sda[j]) {
                j = -1;
                break;
            }
            ring_pos++;
            if (ring_pos >= 16) {
                ring_pos -= 16;
            }
        }
        if (j == code_length) {
            D_001D5498_004E5788.b7 = 1;
            enabled = !D_001D5468_004E5788.b7;
            D_001D5468_004E5788.b7 = enabled;
            func_L30_004E71F0(enabled);
            break;
        }
    }
    if (((S_004E5788 *)&D_001A4BE0)->idx >= 16) {
        ((S_004E5788 *)&D_001A4BE0)->idx = 0;
    }
    return 0;
}
/* localdecomp:end func_L30_004E5788 */

/* localdecomp:start func_L30_004E58F8 */
typedef struct S_004E58F8 {
    u8 pad0[0x1B04];
    s32 x1B04;
    s32 x1B08;
    u8 pad1[0x1B10 - 0x1B0C];
    s32 x1B10;
    u8 pad2[0x1B24 - 0x1B14];
    u8 *x1B24;
    u8 pad3[0x1B34 - 0x1B28];
    s32 x1B34;
    u8 pad4[0x25C0 - 0x1B38];
    u8 *x25C0;
    u8 pad5[0x25CC - 0x25C4];
    s32 x25CC;
} S_004E58F8;

extern s32 D_L30_001DBE38[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DBE38, 8");
extern s32 D_L30_001DBE50[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DBE50, 8");
extern s32 D_L30_001DBE68;
__asm__(".extern D_L30_001DBE68, 4");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 D_L30_001DF2C0;
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 D_L30_001DF2C0_004E58F8;
__asm__(".extern D_L30_001DF2C0_004E58F8, 4");
extern u8 *D_001D52FC;
extern void func_003C2880(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0044FD88(void *, s32, s32, s32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L01_004F4E70(s32, s32);
extern void func_L30_003514D8(s32);
extern void func_L30_004E56D0(void);
extern void func_L30_004E6AD0(s32);

/* Per-frame update of the vid-comic hero's weapon: creates or removes the held moby, caps the
   ammo by weapon type, fires when the 0x20 button was pressed recently and the cooldown has
   passed (sound 0xD when out of ammo), and drains ammo for the continuous type 4 effect. */
void func_L30_004E58F8(void) {
    u8 *weapon;
    s32 max_ammo;

    if (((S_004E58F8 *)&D_001A4BE0)->x1B04 != 0 && ((S_004E58F8 *)&D_001A4BE0)->x1B08 != 0 && ((S_004E58F8 *)&D_001A4BE0)->x1B24 == 0) {
        func_L30_004E56D0();
    }
    if (((S_004E58F8 *)&D_001A4BE0)->x1B04 == 0) {
        if (((S_004E58F8 *)&D_001A4BE0)->x1B24 != 0) {
            func_003C2880(((S_004E58F8 *)&D_001A4BE0)->x1B24);
        }
        ((S_004E58F8 *)&D_001A4BE0)->x1B24 = 0;
    }
    weapon = ((S_004E58F8 *)&D_001A4BE0)->x1B24;
    if (weapon != 0) {
        if (!((*(u8 **)(weapon + 0x24))[0xC] < 2) && weapon[0x43] != 0) {
            if (weapon[0x60] & 2) {
                func_003C3A10(weapon, 0, 0, 4);
            }
        }
        if (((S_004E58F8 *)&D_001A4BE0)->x1B24 != 0) {
            func_L01_0044FD88(((S_004E58F8 *)&D_001A4BE0)->x25C0, (s32)((S_004E58F8 *)&D_001A4BE0)->x1B24, 4, 0);
        }
    }
    if (((S_004E58F8 *)&D_001A4BE0)->x1B04 != 0) {
        max_ammo = D_L30_001DBE38[((S_004E58F8 *)&D_001A4BE0)->x1B04];
        if (D_001D545C == 0x22) {
            max_ammo = 0x32;
        }
        if (max_ammo < ((S_004E58F8 *)&D_001A4BE0)->x1B08) {
            ((S_004E58F8 *)&D_001A4BE0)->x1B08 = max_ammo;
        }
    }
    if (((S_004E58F8 *)&D_001A4BE0)->x25CC != 0x14 && ((S_004E58F8 *)&D_001A4BE0)->x25CC != 6 && ((S_004E58F8 *)&D_001A4BE0)->x25CC != 9 && ((S_004E58F8 *)&D_001A4BE0)->x25CC != 0x24 && ((S_004E58F8 *)&D_001A4BE0)->x25CC != 3) {
        if (func_L01_004606E8(0x20, 3, 0, 0) != 0) {
            if (((S_004E58F8 *)&D_001A4BE0)->x1B04 != 0 && ((S_004E58F8 *)&D_001A4BE0)->x1B08 > 0
                && (((S_004E58F8 *)&D_001A4BE0)->x1B34 == -1 || ((S_004E58F8 *)&D_001A4BE0)->x1B34 + D_L30_001DBE50[((S_004E58F8 *)&D_001A4BE0)->x1B04] < D_L30_001DF2C0)) {
                if (((S_004E58F8 *)&D_001A4BE0)->x1B24 == 0) {
                    func_L30_004E56D0();
                }
                func_L30_004E6AD0(0);
                ((S_004E58F8 *)&D_001A4BE0)->x1B08 = ((S_004E58F8 *)&D_001A4BE0)->x1B08 - 1;
                ((S_004E58F8 *)&D_001A4BE0)->x1B34 = D_L30_001DF2C0;
            } else if (((S_004E58F8 *)&D_001A4BE0)->x1B04 != 0 && ((S_004E58F8 *)&D_001A4BE0)->x1B08 <= 0
                       && (((S_004E58F8 *)&D_001A4BE0)->x1B34 == -1 || ((S_004E58F8 *)&D_001A4BE0)->x1B34 + D_L30_001DBE50[((S_004E58F8 *)&D_001A4BE0)->x1B04] < D_L30_001DF2C0)) {
                func_L01_004F4E70(0xD, 0);
            }
        }
    }
    if (((S_004E58F8 *)&D_001A4BE0)->x1B10 != 0) {
        if (((S_004E58F8 *)&D_001A4BE0)->x1B04 != 4 || ((S_004E58F8 *)&D_001A4BE0)->x1B08 <= 0 || ((S_004E58F8 *)&D_001A4BE0)->x25CC == 0x14 || ((S_004E58F8 *)&D_001A4BE0)->x25CC == 6 || ((S_004E58F8 *)&D_001A4BE0)->x25CC == 9
            || ((S_004E58F8 *)&D_001A4BE0)->x25CC == 0x24 || ((S_004E58F8 *)&D_001A4BE0)->x25CC == 3 || ((S_004E58F8 *)&D_001A4BE0)->x1B34 < 0
            || !(*(s32 *)(D_001D52FC + 0x1A0) & 0x20)) {
            func_L30_003514D8(((S_004E58F8 *)&D_001A4BE0)->x1B10);
            ((S_004E58F8 *)&D_001A4BE0)->x1B10 = 0;
            ((S_004E58F8 *)&D_001A4BE0)->x1B34 = -1;
        } else if (D_L30_001DF2C0_004E58F8 % D_L30_001DBE68 == 0) {
            ((S_004E58F8 *)&D_001A4BE0)->x1B08 = ((S_004E58F8 *)&D_001A4BE0)->x1B08 - 1;
        }
    }
}
/* localdecomp:end func_L30_004E58F8 */

/* localdecomp:start func_L30_004E5BF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L30_004E1CF0.c */

extern S_004E6988 D_1A4BE0;
#include "vu0.h"
extern u8 *D_001D52FC;
#include "vu0.h"
extern u8 *D_001D52FC;
extern u8 *D_001D52FC;

extern u8 *D_001D52FC;
extern Slot_4E5BF0 D_L30_002F2BF0[];
__asm__(".extern D_L30_002F2BF0, 16");
extern f32 func_003824E0(f32, f32);

/* Picks a random event from the four slots of D_L30_002F2BF0: each idle slot with a non-zero
   rate has a chance of one in (rate x 50) per call. Writes the chosen index to out and returns
   1, or returns 0 (also while the hero's fidget gap runs or he holds 0x20 with ammo). */
s32 func_L30_004E5BF0(s32 *out) {
    s32 ready[20];
    Slot_4E5BF0 *slot;
    s32 count = 0;
    s32 i;
    f32 total_chance;
    f32 roll;
    Hero_4E5BF0 *vidcomic_hero = (Hero_4E5BF0 *)&D_1A4BE0;

    if (vidcomic_hero->h208 != 0) {
        return 0;
    }
    if ((*(s32 *)(D_001D52FC + 0x1A0) & 0x20) && vidcomic_hero->w1B08 != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        slot = &D_L30_002F2BF0[i];
        if (slot->busy == 0 && slot->rate != 0.0f) {
            ready[count++] = i;
        }
    }
    if (count == 0) {
        return 0;
    }
    total_chance = 0.0f;
    for (i = 0; i < count; i++) {
        Slot_4E5BF0 *q = &D_L30_002F2BF0[ready[i]];
        total_chance += 1.0f / (f32)(s32)(q->rate * 5e+01f);
    }
    roll = func_003824E0(0.0f, 1.0f);
    if (roll < total_chance) {
        for (i = 0; i < count; i++) {
            *out = ready[i];
            slot = &D_L30_002F2BF0[ready[i]];
            total_chance -= 1.0f / (f32)(s32)(slot->rate * 5e+01f);
            if (total_chance < roll) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L30_004E5BF0 */

/* localdecomp:start func_L30_004E5DD8 */
typedef struct {
    u8 pad0[0x98];
    f32 f98;
    u8 pad1[0x33C - 0x9C];
    f32 f33C;
    u8 pad2[0x25C4 - 0x340];
    s32 w25C4;
} S_004E5DD8;

typedef struct {
    u8 pad0[0x40];
    f32 f40;
    f32 f44;
} S2_004E5DD8;

extern S2_004E5DD8 D_L30_001E9000;
extern s32 func_L01_004E63F0(f32 *out, f32 scale, f32 amount);
extern s32 func_L01_00500240(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);

/* Returns 1 when the vid-comic hero is at least 0.5 above the ground and has a wall close ahead
   that faces him (probably the test for a wall jump); the probe reaches farther just after state
   0xA7 or 0xA9. */
s32 func_L30_004E5DD8(void) {
    f32 distance[4];
    f32 reach;

    if (((S_004E5DD8 *)&D_001A4BE0)->f33C < 0.5f) {
        return 0;
    }
    if (!func_L01_004E63F0(distance, 0.3f, 2.0f)) {
        return 0;
    }
    reach = 4.0f;
    if (((S_004E5DD8 *)&D_001A4BE0)->w25C4 == 0xA7 || func_L01_00500240(0xA7, 0x4B)) {
        reach = 2.0f;
    }
    if (func_L01_00500240(0xA9, 8)) {
        reach = 2.0f;
    }
    if (!func_L01_004E63F0(distance, reach, 2.0f)) {
        return 0;
    }
    if (0.1f < distance[0]) {
        return 0;
    }
    if (func_0038DBA0(func_0038D160(D_L30_001E9000.f40, D_L30_001E9000.f44), ((S_004E5DD8 *)&D_001A4BE0)->f98) < 1.5707964f) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L30_004E5DD8 */

/* localdecomp:start func_L30_004E5F28 */
extern void func_L01_005110E8(s32, f32, f32, f32, s32);

/* Writes to the given vector the point 2.3 units above the hero, in his own frame. */
void func_L30_004E5F28(s32 out) {
    func_L01_005110E8(out, 0.0f, 0.0f, 2.3f, 1);
}
/* localdecomp:end func_L30_004E5F28 */

/* localdecomp:start func_L30_004E5F58 */
typedef struct V_004E5F58 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_004E5F58;

typedef struct S_004E5F58 {
    u8 pad0[0x204];
    s16 x204;
    u8 pad1[0x670 - 0x206];
    V_004E5F58 x670;
    u8 pad1b[0x690 - 0x680];
    s32 x690;
    s32 x694;
    f32 x698;
    s32 x69C;
    u8 pad2[0x6AC - 0x6A0];
    s32 x6AC;
    u8 pad3[0x25CC - 0x6B0];
    s32 x25CC;
} S_004E5F58;

extern s32 func_L01_004E8BC8(V_004E5F58 *, s32 *, V_004E5F58 *, s32 *, f32 *, s32 *, s32, s32, s32);

/* While the hero is falling or jumping and the zip line timer is clear, looks for a rail near
   the point above his head and, if it is within about 1 unit in height, records it as the found
   zip line. */
void func_L30_004E5F58(void) {
    V_004E5F58 head_pos;
    V_004E5F58 rail_pos;
    s32 rail_index;
    s32 rail_segment;
    f32 rail_param;
    s32 rail_flags;
    f32 height_gap;

    ((S_004E5F58 *)&D_001A4BE0)->x69C = 0;
    if (((S_004E5F58 *)&D_001A4BE0)->x204 != 0) {
        return;
    }
    func_L01_005110E8((s32)&head_pos, 0.0f, 0.0f, 2.3f, 1);
    if (((S_004E5F58 *)&D_001A4BE0)->x25CC == 4 || ((S_004E5F58 *)&D_001A4BE0)->x25CC == 2) {
        if (func_L01_004E8BC8(&head_pos, &rail_index, &rail_pos, &rail_segment, &rail_param, &rail_flags, 0, 0, 1) != 0) {
            height_gap = head_pos.z - rail_pos.z;
            if (-1.1f < height_gap && height_gap < 1.0f) {
                ((S_004E5F58 *)&D_001A4BE0)->x670 = rail_pos;
                ((S_004E5F58 *)&D_001A4BE0)->x690 = rail_index;
                ((S_004E5F58 *)&D_001A4BE0)->x694 = rail_segment;
                ((S_004E5F58 *)&D_001A4BE0)->x698 = rail_param;
                ((S_004E5F58 *)&D_001A4BE0)->x6AC = rail_flags;
                ((S_004E5F58 *)&D_001A4BE0)->x69C = 1;
            }
        }
    }
}
/* localdecomp:end func_L30_004E5F58 */

/* localdecomp:start func_L30_004E6068 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 f80;
    u8 pad84[4];
    f32 f88;
    u8 pad8C[0x1E0 - 0x8C];
    s16 h1E0;
    u8 pad1E2[0x25C4 - 0x1E2];
    s32 w25C4;
    u8 pad25C8[0x2840 - 0x25C8];
    f32 f2840;
} S_004E6068;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Pt_004E6068;
typedef struct {
    s32 n;
    u8 pad4[0xC];
    Pt_004E6068 pts[1];
} Path_004E6068;
typedef struct {
    u8 pad0[0x10];
    Path_004E6068 *path;
    u8 pad14[0xC];
} Ent_004E6068;
extern s32 D_L30_001DF414;
extern Ent_004E6068 *D_L30_001DF410;
extern f32 func_0038DBA0(f32, f32);

/* In states 0x9A to 0x9C and 0xA2, returns the upright path (first and last point at the same x)
   that the hero stands against: x within 0.8, height between its ends, and his yaw within 30
   degrees of pi/2. Returns 0 otherwise. */
Path_004E6068 *func_L30_004E6068(void) {
    s32 i;
    s32 last;
    Path_004E6068 *path;
    Pt_004E6068 *last_base;

    if (((S_004E6068 *)&D_001A4BE0)->h1E0 != 0) return 0;
    if ((u32)(((S_004E6068 *)&D_001A4BE0)->w25C4 - 0x9A) >= 2 && ((S_004E6068 *)&D_001A4BE0)->w25C4 != 0xA2 && ((S_004E6068 *)&D_001A4BE0)->w25C4 != 0x9C) return 0;
    for (i = 0; i < D_L30_001DF414; i++) {
        path = D_L30_001DF410[i].path;
        if (path->n == 0) continue;
        last = path->n - 1;
        last_base = (Pt_004E6068 *)path + last;
        if (1.0f < fabs_asm(path->pts[0].x - last_base[1].x)) continue;
        if (!(fabs_asm(path->pts[0].x - ((S_004E6068 *)&D_001A4BE0)->f80) < 0.8f)) continue;
        if (!(((S_004E6068 *)&D_001A4BE0)->f88 < last_base[1].z - 0.5f)) continue;
        if (!(path->pts[0].z - 0.5f < ((S_004E6068 *)&D_001A4BE0)->f88)) continue;
        if (func_0038DBA0(((S_004E6068 *)&D_001A4BE0)->f2840, 1.5707964f) < 0.5235988f) return path;
    }
    return 0;
}
/* localdecomp:end func_L30_004E6068 */
