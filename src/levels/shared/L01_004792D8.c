#include "common.h"

/* localdecomp:start func_L01_004792D8 */
extern s32 D_L01_001D8054;

/* Sets the pointer to the number the bolt HUD prints. */
void func_L01_004792D8(s32 value_address) {
    D_L01_001D8054 = value_address;
}
/* localdecomp:end func_L01_004792D8 */

/* localdecomp:start func_L01_004792E0 */
/* Returns the GUI element id of bolt tally 0 (0x10005) or tally 1 (0x10006). */
s32 func_L01_004792E0(s32 tally) {
    s32 element_id = 0x10006;
    if (tally == 0) {
        element_id = 0x10005;
    }
    return element_id;
}
/* localdecomp:end func_L01_004792E0 */

/* localdecomp:start func_L01_004792F8 */
__asm__(".extern D_L01_001D805C, 4");
extern s32 D_L01_001D805C;
extern s32 func_L01_005169C8(s32, f32);

/* Sets the frame of the two background models of the bolt HUD to the printed digit count over 7,
   clamped to 0..1. */
void func_L01_004792F8(void) {
    f32 frame;
    if (D_L01_001D805C == 0) {
        D_L01_001D805C = 1;
    }
    frame = (f32)D_L01_001D805C / 7.0f;
    if (frame < 0.0f) {
        frame = 0.0f;
    }
    if (frame > 1.0f) {
        frame = 1.0f;
    }
    func_L01_005169C8(0x10001, frame);
    func_L01_005169C8(0x10002, frame);
}
/* localdecomp:end func_L01_004792F8 */

/* localdecomp:start func_L01_00479390 */
typedef struct {
    s32 amount;      /* 0x0: the +N/-N tally */
    s32 timer;
    s32 fade;
    s16 reserved;
    s16 shown;       /* 0xE */
} Tally_00479390;
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8050, 4");
__asm__(".extern D_L01_001D8054, 4");
__asm__(".extern D_L01_001D805C, 4");
extern s32 D_L01_001D8050;
extern s32 D_L01_001D805C;
/* The HUD's text buffers and tallies are small data to the compiler (one `la` each, rebuilt at
   every use); with no size hint Ps2EeAs expands that to lui/addiu. */
extern char D_L01_001E0370[] __attribute__((section(".sdata")));
extern char D_L01_001E0388[][24] __attribute__((section(".sdata")));
extern char D_L01_001E03B8[] __attribute__((section(".sdata")));
extern Tally_00479390 D_L01_001E03C0[] __attribute__((section(".sdata")));
extern char D_L01_001D8078[];
extern char D_L01_001D8080[];
extern char D_L01_001D8088[];
extern u8 D_00142660[];
extern u8 D_001A4BE0[];
extern void func_L01_00479738(void);
extern void func_L01_00479AB0(void);
extern void func_L01_004792F8(void);
extern s32 func_L01_004792E0(s32);
extern void func_L01_00516AA0(s32, s32, s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_0011B868(char *);

/* hud_bolts_draw: draws the bolt HUD with the doubler's x2: (challenge multiplier + 1)
   << bolt_multiplier_exp, shown while 2 or more. */
void func_L01_00479390(void) {
    s32 i;
    s32 multiplier;
    u8 *game;
    u8 *hero;

    func_L01_00479738();
    if (D_L01_001D8050 != 0) {
        D_L01_001D8050--;
        func_0011B2E8(D_L01_001E0370, D_L01_001D8078, *(s32 *)D_L01_001D8054);
        D_L01_001D805C = func_0011B868(D_L01_001E0370);
        /* the two tallies */
        for (i = 0; i < 2; i++) {
            if (D_L01_001E03C0[i].shown != 0) {
                func_L01_00516AA0(func_L01_004792E0(i), 1, 1);
                if (D_L01_001E03C0[i].amount > 0) {
                    func_0011B2E8(D_L01_001E0388[i], D_L01_001D8080, D_L01_001E03C0[i].amount);
                } else {
                    func_0011B2E8(D_L01_001E0388[i], D_L01_001D8078, D_L01_001E03C0[i].amount);
                }
            } else {
                func_L01_00516AA0(func_L01_004792E0(i), 1, 0);
            }
        }
        game = D_00142660;
        hero = D_001A4BE0;
        multiplier = (game[0x5A] + 1) << hero[0x28C8]; /* bolt_mult_exp */
        if (multiplier < 2) {
            func_L01_00516AA0(0x10007, 1, 0);
        } else {
            func_L01_00479AB0();
            func_L01_00516AA0(0x10007, 1, 1);
        }
        func_0011B2E8(D_L01_001E03B8, D_L01_001D8088, multiplier);
    } else {
        func_L01_00516AA0(0x10000, 1, 0);
    }
    func_L01_004792F8();
}
/* localdecomp:end func_L01_00479390 */

/* localdecomp:start func_L01_00479558 */
extern u8 D_L01_001D8058;
extern s32 func_L01_00517918();
/* Stop callback of the bolt HUD screen: marks it as not built and releases root slot 5. */
void func_L01_00479558(void) {
    D_L01_001D8058 = 0;
    func_L01_00517918(5);
}
/* localdecomp:end func_L01_00479558 */

/* localdecomp:start func_L01_00479578 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001E0308, 4");
__asm__(".extern D_L01_001E0328, 4");
__asm__(".extern D_L01_001E0348, 4");
__asm__(".extern D_L01_001E0368, 4");
__asm__(".extern D_L01_001E02F0, 8");
__asm__(".extern D_L01_001E0310, 8");
__asm__(".extern D_L01_001E0330, 8");
__asm__(".extern D_L01_001E0350, 8");
extern s32 func_L01_00479578(s32);
extern void func_L01_00479390();

typedef struct { u8 b[16]; } V16_3DF9E0;
extern void func_L01_00478BD0(s32);
extern void func_L01_00479558(void);
extern void func_L01_00479390(void);
extern s32 func_003E6FA0(s32 *, s32, s32, s32, s32, s32);
extern s32 D_L01_001E0308;
extern s32 D_L01_001E0328;
extern s32 D_L01_001E0348;
extern s32 D_L01_001E0368;
extern s32 D_L01_001E02F0[2];
extern s32 D_L01_001E0310[2];
extern s32 D_L01_001E0330[2];
extern s32 D_L01_001E0350[2];
extern V16_3DF9E0 D_L01_001D8090[];
/* Returns the bolt HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 func_L01_00479578(s32 index) {
    V16_3DF9E0 screens;
    if (D_L01_001E0308 == 0) {
        func_003E6FA0(D_L01_001E02F0, (s32)func_L01_00478BD0, (s32)func_L01_00479558, (s32)func_L01_00479390, 0, 0);
        D_L01_001E0308 = 1;
    }
    if (D_L01_001E0328 == 0) {
        func_003E6FA0(D_L01_001E0310, (s32)func_L01_00478BD0, (s32)func_L01_00479558, (s32)func_L01_00479390, 0, 0);
        D_L01_001E0328 = 1;
    }
    if (D_L01_001E0348 == 0) {
        func_003E6FA0(D_L01_001E0330, (s32)func_L01_00478BD0, (s32)func_L01_00479558, (s32)func_L01_00479390, 0, 0);
        D_L01_001E0348 = 1;
    }
    if (D_L01_001E0368 == 0) {
        func_003E6FA0(D_L01_001E0350, (s32)func_L01_00478BD0, (s32)func_L01_00479558, (s32)func_L01_00479390, 0, 0);
        D_L01_001E0368 = 1;
    }
    screens = D_L01_001D8090[0];
    return *(s32 *)(screens.b + (index << 2));
}
/* localdecomp:end func_L01_00479578 */

/* localdecomp:start func_L01_004796B8 */
extern u8 D_00142660[];
extern s32 D_L01_001E03E0, D_L01_001E03E4, D_L01_001E03EC, D_L01_001E03F0;
/* Resets the bolt counter: the shown and previous counts to the current bolts, nothing pending
   and both tallies empty. */
void func_L01_004796B8(void) {
    extern void func_L01_004792D8(s32);
    s32 i;
    D_L01_001E03E0 = *(s32 *)D_00142660;
    D_L01_001E03E4 = *(s32 *)D_00142660;
    (&D_L01_001E03E4)[1] = 0;
    func_L01_004792D8((s32)&D_L01_001E03E0);
    D_L01_001E03F0 = 0;
    D_L01_001E03EC = -1;
    for (i=0;i<2;i++) {
        D_L01_001E03C0[i].shown = 0;
        D_L01_001E03C0[i].amount = 0;
    }
}
/* localdecomp:end func_L01_004796B8 */

/* localdecomp:start func_L01_00479738 */
/* Adapted from OpenRAC/rac2-decomp, UpdateBoltCounter_pal in src/pal/game/0028ACC0.c (GPL-3.0). */
typedef struct {
    Tally_00479390 rows[2];
    s32 shown;
    s32 base;
    s32 pending;
    s32 active;
    s32 falling;
} HudBoltCounter;
extern HudBoltCounter bolt_counter __asm__("D_L01_001E03C0") __attribute__((section(".sdata")));
extern s32 D_L01_001D6694;
extern u8 D_00142660[];
extern void func_003E54E0(s32);

/* Steps the two bolt tallies as the displayed count catches up with Ratchet's balance. */
void func_L01_00479738(void)
{
    Tally_00479390 *row;
    s32 index;
    s32 falling;
    s32 previous;
    s32 delta;

    func_L01_004792D8((s32)&bolt_counter.shown);
    if (D_L01_001D6694 == 5 && *(s32 *)D_00142660 < bolt_counter.shown) {
        func_L01_004796B8();
    } else {
        falling = bolt_counter.falling;
        if (!falling && bolt_counter.active == -1 && *(s32 *)D_00142660 < bolt_counter.shown) {
            index = bolt_counter.rows[0].shown != 0;
            row = &bolt_counter.rows[index];
            falling = 1;
            row->shown = falling;
            row->timer = 0;
            row->fade = 0;
            row->amount = bolt_counter.shown - *(s32 *)D_00142660;
            bolt_counter.active = index;
            bolt_counter.falling = falling;
        } else if (!falling && bolt_counter.active == -1 && bolt_counter.shown + bolt_counter.pending < *(s32 *)D_00142660) {
            index = bolt_counter.rows[0].shown != 0;
            row = &bolt_counter.rows[index];
            row->shown = 1;
            row->timer = 0;
            row->fade = 0;
            row->amount = 0;
            bolt_counter.active = index;
            bolt_counter.falling = 0;
        }
    }
    index = bolt_counter.active;
    if (index != -1) {
        row = &bolt_counter.rows[index];
        if (row->shown != 3) {
            previous = row->amount;
            if (previous >= 0) {
                row->amount = *(s32 *)D_00142660 - bolt_counter.shown + bolt_counter.pending;
                if (row->amount != previous)
                    row->timer = 0;
            }
            row->timer++;
            row->fade++;
            if (row->timer >= 51) {
                bolt_counter.pending = row->amount;
                bolt_counter.base = bolt_counter.shown;
                row->timer = -1;
                row->shown = 3;
            }
        }
    }
    if (index != -1 || bolt_counter.rows[0].shown == 3 || bolt_counter.rows[1].shown == 3)
        func_003E54E0(150);
    for (index = 0; index < 2; index++) {
        row = &bolt_counter.rows[index];
        switch (row->shown) {
        case 1:
            if (row->fade >= 13)
                row->shown = 2;
            break;
        case 3:
            row->timer++;
            delta = (s32)((f32)bolt_counter.pending / 14.0f);
            bolt_counter.shown += delta;
            row->amount -= delta;
            if (bolt_counter.falling ? row->amount > 0 : row->amount < 0)
                row->amount = 0;
            if (row->timer >= 13) {
                if (bolt_counter.shown != bolt_counter.base + bolt_counter.pending)
                    bolt_counter.shown = bolt_counter.base + bolt_counter.pending;
                bolt_counter.pending = 0;
                bolt_counter.active = -1;
                row->shown = 0;
                bolt_counter.falling = 0;
            }
            break;
        }
    }
}
/* localdecomp:end func_L01_00479738 */

LINKER_REMNANT("asm/levels", func_L01_00479AA8);

/* localdecomp:start func_L01_00479AB0 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8060, 4");
__asm__(".extern D_L01_001D8068, 4");
extern f32 D_L01_001D8060; /* the x2's scale */
extern s32 D_L01_001D8068; /* the x2's red; green and blue follow it */
extern void func_L01_005170B8_00479AB0(s32, u32);
extern void func_L01_00517538(s32, f32, f32);

/* hud_doubler_pulse: the doubler's x2 pulses each beep (the hero's timer at 0x230): green and blue
   up 30 and the scale up 0.1 a frame, down, then up again, then back to the base colour and 1.5.
   Green and blue are reached as the words after red: as their own globals they are small data,
   which reorg puts in the branch delay slots (where Ps2EeAs makes them $gp stores). */
void func_L01_00479AB0(void)
{
    u32 base = 0x70000000;
    u32 colour = (((&D_L01_001D8068)[2] << 16) | (((&D_L01_001D8068)[1] << 8) | base)) | D_L01_001D8068;
    u8 *hero = D_001A4BE0;
    s32 timer = *(s32 *)(hero + 0x230);

    if (timer != 0) {
        if (timer < 4) {
            D_L01_001D8060 -= 0.3f;
        } else if (*(s32 *)(hero + 0x230) == 51) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 46 && *(s32 *)(hero + 0x230) < 51) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 43 && *(s32 *)(hero + 0x230) < 46) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) == 101) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 96 && *(s32 *)(hero + 0x230) < 101) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 93 && *(s32 *)(hero + 0x230) < 96) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) == 151) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 146 && *(s32 *)(hero + 0x230) < 151) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 143 && *(s32 *)(hero + 0x230) < 146) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) == 201) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 196 && *(s32 *)(hero + 0x230) < 201) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 193 && *(s32 *)(hero + 0x230) < 196) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) == 251) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 246 && *(s32 *)(hero + 0x230) < 251) {
            (&D_L01_001D8068)[1] -= 30;
            (&D_L01_001D8068)[2] -= 30;
            D_L01_001D8060 -= 0.1f;
        } else if (*(s32 *)(hero + 0x230) >= 243 && *(s32 *)(hero + 0x230) < 246) {
            (&D_L01_001D8068)[1] += 30;
            (&D_L01_001D8068)[2] += 30;
            D_L01_001D8060 += 0.1f;
        } else {
            D_L01_001D8068 = 0xFF;
            (&D_L01_001D8068)[1] = 0xD5;
            (&D_L01_001D8068)[2] = 0x7F;
            D_L01_001D8060 = 1.5f;
        }
    } else {
        D_L01_001D8068 = 0xFF;
        (&D_L01_001D8068)[1] = 0xD5;
        (&D_L01_001D8068)[2] = 0x7F;
        D_L01_001D8060 = 1.5f;
    }
    func_L01_005170B8_00479AB0(0x10007, colour);
    func_L01_00517538(0x10007, D_L01_001D8060, D_L01_001D8060);
}
/* localdecomp:end func_L01_00479AB0 */
