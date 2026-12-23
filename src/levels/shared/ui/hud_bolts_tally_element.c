#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/ui/hud_bolts_tally_element.h"

/* localdecomp:start func_L01_004792D8 */
extern s32 hud_bolts_value_pointer;

/* Sets the pointer to the number the bolt HUD prints. */
void hud_bolts_set_value_pointer(s32 value_address) {
    hud_bolts_value_pointer = value_address;
}
/* localdecomp:end func_L01_004792D8 */

/* localdecomp:start func_L01_004792E0 */
/* Returns the GUI element id of bolt tally 0 (0x10005) or tally 1 (0x10006). */
s32 hud_bolts_tally_element(s32 tally) {
    s32 element_id = 0x10006;
    if (tally == 0) {
        element_id = 0x10005;
    }
    return element_id;
}
/* localdecomp:end func_L01_004792E0 */

/* localdecomp:start func_L01_004792F8 */
__asm__(".extern D_L01_001D805C, 4");
extern s32 hud_bolts_text_length;
extern s32 gui_model_set_frame(s32, f32);

/* Sets the frame of the two background models of the bolt HUD to the printed digit count over 7,
   clamped to 0..1. */
void hud_bolts_background_fit(void) {
    f32 frame;
    if (hud_bolts_text_length == 0) {
        hud_bolts_text_length = 1;
    }
    frame = (f32)hud_bolts_text_length / 7.0f;
    if (frame < 0.0f) {
        frame = 0.0f;
    }
    if (frame > 1.0f) {
        frame = 1.0f;
    }
    gui_model_set_frame(0x10001, frame);
    gui_model_set_frame(0x10002, frame);
}
/* localdecomp:end func_L01_004792F8 */

/* localdecomp:start func_L01_00479390 */
typedef struct {
    s32 amount;      /* 0x0: the +N/-N tally */
    s32 timer;
    s32 fade;
    s16 reserved;
    s16 shown;       /* 0xE */
} HudBoltTally;
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8050, 4");
__asm__(".extern D_L01_001D8054, 4");
__asm__(".extern D_L01_001D805C, 4");
extern s32 hud_bolts_show_timer;
extern s32 hud_bolts_text_length;
/* The HUD's text buffers and tallies are small data to the compiler (one `la` each, rebuilt at
   every use); with no size hint Ps2EeAs expands that to lui/addiu. */
extern char D_L01_001E0370[] __attribute__((section(".sdata")));
extern char D_L01_001E0388[][24] __attribute__((section(".sdata")));
extern char hud_doubler_text[] __attribute__((section(".sdata")));
extern HudBoltTally hud_bolt_counter[] __attribute__((section(".sdata")));
extern char hud_bolts_number_format[];
extern char hud_bolts_gain_format[];
extern char hud_doubler_format[];
extern u8 player_bolts[];
extern u8 hero[];
extern void hud_bolts_roll(void);
extern void hud_doubler_pulse(void);
extern void hud_bolts_background_fit(void);
extern s32 hud_bolts_tally_element(s32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 libc_strlen(char *);

/* hud_bolts_draw: draws the bolt HUD with the doubler's x2: (challenge multiplier + 1)
   << bolt_multiplier_exp, shown while 2 or more. */
void hud_bolts_draw(void) {
    s32 i;
    s32 multiplier;
    u8 *game;
    u8 *ratchet;

    hud_bolts_roll();
    if (hud_bolts_show_timer != 0) {
        hud_bolts_show_timer--;
        libc_sprintf(D_L01_001E0370, hud_bolts_number_format, *(s32 *)hud_bolts_value_pointer);
        hud_bolts_text_length = libc_strlen(D_L01_001E0370);
        /* the two tallies */
        for (i = 0; i < 2; i++) {
            if (hud_bolt_counter[i].shown != 0) {
                gui_element_set_flags(hud_bolts_tally_element(i), 1, 1);
                if (hud_bolt_counter[i].amount > 0) {
                    libc_sprintf(D_L01_001E0388[i], hud_bolts_gain_format, hud_bolt_counter[i].amount);
                } else {
                    libc_sprintf(D_L01_001E0388[i], hud_bolts_number_format, hud_bolt_counter[i].amount);
                }
            } else {
                gui_element_set_flags(hud_bolts_tally_element(i), 1, 0);
            }
        }
        game = player_bolts;
        ratchet = hero;
        multiplier = (game[0x5A] + 1) << ratchet[0x28C8]; /* bolt_mult_exp */
        if (multiplier < 2) {
            gui_element_set_flags(0x10007, 1, 0);
        } else {
            hud_doubler_pulse();
            gui_element_set_flags(0x10007, 1, 1);
        }
        libc_sprintf(hud_doubler_text, hud_doubler_format, multiplier);
    } else {
        gui_element_set_flags(0x10000, 1, 0);
    }
    hud_bolts_background_fit();
}
/* localdecomp:end func_L01_00479390 */

/* localdecomp:start func_L01_00479558 */
extern u8 D_L01_001D8058;
extern s32 gui_slot_release();
/* Stop callback of the bolt HUD screen: marks it as not built and releases root slot 5. */
void hud_bolts_stop(void) {
    D_L01_001D8058 = 0;
    gui_slot_release(5);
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
extern s32 hud_bolts_screen(s32);
extern void hud_bolts_draw();

typedef struct { u8 b[16]; } HudWeaponScreens;
extern void hud_bolts_start(s32);
extern void hud_bolts_stop(void);
extern void hud_bolts_draw(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 hud_bolts_screen_ready_0;
extern s32 hud_bolts_screen_ready_1;
extern s32 hud_bolts_screen_ready_2;
extern s32 hud_bolts_screen_ready_3;
extern s32 hud_bolts_screen_record_0[2];
extern s32 hud_bolts_screen_record_1[2];
extern s32 hud_bolts_screen_record_2[2];
extern s32 hud_bolts_screen_record_3[2];
extern HudWeaponScreens hud_bolts_screen_table[];
/* Returns the bolt HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 hud_bolts_screen(s32 index) {
    HudWeaponScreens screens;
    if (hud_bolts_screen_ready_0 == 0) {
        gui_screen_init(hud_bolts_screen_record_0, (s32)hud_bolts_start, (s32)hud_bolts_stop, (s32)hud_bolts_draw, 0, 0);
        hud_bolts_screen_ready_0 = 1;
    }
    if (hud_bolts_screen_ready_1 == 0) {
        gui_screen_init(hud_bolts_screen_record_1, (s32)hud_bolts_start, (s32)hud_bolts_stop, (s32)hud_bolts_draw, 0, 0);
        hud_bolts_screen_ready_1 = 1;
    }
    if (hud_bolts_screen_ready_2 == 0) {
        gui_screen_init(hud_bolts_screen_record_2, (s32)hud_bolts_start, (s32)hud_bolts_stop, (s32)hud_bolts_draw, 0, 0);
        hud_bolts_screen_ready_2 = 1;
    }
    if (hud_bolts_screen_ready_3 == 0) {
        gui_screen_init(hud_bolts_screen_record_3, (s32)hud_bolts_start, (s32)hud_bolts_stop, (s32)hud_bolts_draw, 0, 0);
        hud_bolts_screen_ready_3 = 1;
    }
    screens = hud_bolts_screen_table[0];
    return *(s32 *)(screens.b + (index << 2));
}
/* localdecomp:end func_L01_00479578 */

/* localdecomp:start func_L01_004796B8 */
extern u8 player_bolts[];
extern s32 hud_bolts_shown, hud_bolts_base, hud_bolts_active_tally, hud_bolts_falling;
/* Resets the bolt counter: the shown and previous counts to the current bolts, nothing pending
   and both tallies empty. */
void hud_bolts_reset(void) {
    extern void hud_bolts_set_value_pointer(s32);
    s32 i;
    hud_bolts_shown = *(s32 *)player_bolts;
    hud_bolts_base = *(s32 *)player_bolts;
    (&hud_bolts_base)[1] = 0;
    hud_bolts_set_value_pointer((s32)&hud_bolts_shown);
    hud_bolts_falling = 0;
    hud_bolts_active_tally = -1;
    for (i=0;i<2;i++) {
        hud_bolt_counter[i].shown = 0;
        hud_bolt_counter[i].amount = 0;
    }
}
/* localdecomp:end func_L01_004796B8 */

/* localdecomp:start func_L01_00479738 */
/* Adapted from OpenRAC/rac2-decomp, UpdateBoltCounter_pal in src/pal/game/0028ACC0.c (GPL-3.0). */
typedef struct {
    HudBoltTally rows[2];
    s32 shown;
    s32 base;
    s32 pending;
    s32 active;
    s32 falling;
} HudBoltCounter;
extern HudBoltCounter bolt_counter __asm__("D_L01_001E03C0") __attribute__((section(".sdata")));
extern s32 game_mode_current;
extern u8 player_bolts[];
extern void hud_bolts_show(s32);

/* Steps the two bolt tallies as the displayed count catches up with Ratchet's balance. */
void hud_bolts_roll(void)
{
    HudBoltTally *row;
    s32 index;
    s32 falling;
    s32 previous;
    s32 delta;

    hud_bolts_set_value_pointer((s32)&bolt_counter.shown);
    if (game_mode_current == 5 && *(s32 *)player_bolts < bolt_counter.shown) {
        hud_bolts_reset();
    } else {
        falling = bolt_counter.falling;
        if (!falling && bolt_counter.active == -1 && *(s32 *)player_bolts < bolt_counter.shown) {
            index = bolt_counter.rows[0].shown != 0;
            row = &bolt_counter.rows[index];
            falling = 1;
            row->shown = falling;
            row->timer = 0;
            row->fade = 0;
            row->amount = bolt_counter.shown - *(s32 *)player_bolts;
            bolt_counter.active = index;
            bolt_counter.falling = falling;
        } else if (!falling && bolt_counter.active == -1 && bolt_counter.shown + bolt_counter.pending < *(s32 *)player_bolts) {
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
                row->amount = *(s32 *)player_bolts - bolt_counter.shown + bolt_counter.pending;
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
        hud_bolts_show(150);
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
extern f32 hud_doubler_scale; /* the x2's scale */
extern s32 hud_doubler_red; /* the x2's red; green and blue follow it */
extern void gui_element_set_colour(s32, u32);
extern void gui_element_set_size(s32, f32, f32);

/* hud_doubler_pulse: the doubler's x2 pulses each beep (the hero's timer at 0x230): green and blue
   up 30 and the scale up 0.1 a frame, down, then up again, then back to the base colour and 1.5.
   Green and blue are reached as the words after red: as their own globals they are small data,
   which reorg puts in the branch delay slots (where Ps2EeAs makes them $gp stores). */
void hud_doubler_pulse(void)
{
    u32 base = 0x70000000;
    u32 colour = (((&hud_doubler_red)[2] << 16) | (((&hud_doubler_red)[1] << 8) | base)) | hud_doubler_red;
    u8 *ratchet = hero;
    s32 timer = *(s32 *)(ratchet + 0x230);

    if (timer != 0) {
        if (timer < 4) {
            hud_doubler_scale -= 0.3f;
        } else if (*(s32 *)(ratchet + 0x230) == 51) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 46 && *(s32 *)(ratchet + 0x230) < 51) {
            (&hud_doubler_red)[1] -= 30;
            (&hud_doubler_red)[2] -= 30;
            hud_doubler_scale -= 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 43 && *(s32 *)(ratchet + 0x230) < 46) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) == 101) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 96 && *(s32 *)(ratchet + 0x230) < 101) {
            (&hud_doubler_red)[1] -= 30;
            (&hud_doubler_red)[2] -= 30;
            hud_doubler_scale -= 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 93 && *(s32 *)(ratchet + 0x230) < 96) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) == 151) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 146 && *(s32 *)(ratchet + 0x230) < 151) {
            (&hud_doubler_red)[1] -= 30;
            (&hud_doubler_red)[2] -= 30;
            hud_doubler_scale -= 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 143 && *(s32 *)(ratchet + 0x230) < 146) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) == 201) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 196 && *(s32 *)(ratchet + 0x230) < 201) {
            (&hud_doubler_red)[1] -= 30;
            (&hud_doubler_red)[2] -= 30;
            hud_doubler_scale -= 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 193 && *(s32 *)(ratchet + 0x230) < 196) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) == 251) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 246 && *(s32 *)(ratchet + 0x230) < 251) {
            (&hud_doubler_red)[1] -= 30;
            (&hud_doubler_red)[2] -= 30;
            hud_doubler_scale -= 0.1f;
        } else if (*(s32 *)(ratchet + 0x230) >= 243 && *(s32 *)(ratchet + 0x230) < 246) {
            (&hud_doubler_red)[1] += 30;
            (&hud_doubler_red)[2] += 30;
            hud_doubler_scale += 0.1f;
        } else {
            hud_doubler_red = 0xFF;
            (&hud_doubler_red)[1] = 0xD5;
            (&hud_doubler_red)[2] = 0x7F;
            hud_doubler_scale = 1.5f;
        }
    } else {
        hud_doubler_red = 0xFF;
        (&hud_doubler_red)[1] = 0xD5;
        (&hud_doubler_red)[2] = 0x7F;
        hud_doubler_scale = 1.5f;
    }
    gui_element_set_colour(0x10007, colour);
    gui_element_set_size(0x10007, hud_doubler_scale, hud_doubler_scale);
}
/* localdecomp:end func_L01_00479AB0 */
