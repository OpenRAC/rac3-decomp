#ifndef STRUCTS_PAD_H
#define STRUCTS_PAD_H

/*
 * A controller port's record: the first at D_001CD0C0, the same on PAL and NTSC-U. It holds the driver's
 * buffer, the state that game code reads, and the state of the driver.
 *
 * A button mask holds one bit for each button. `raw` masks hold only real buttons. In the others the left
 * stick also sets the d-pad bits.
 *
 * Parts are from open-rac-engine (GPL-3.0-or-later; THIRD_PARTY_NOTICES.md) at c9306a5:
 * re/SCUS-97353/hero.toml, docs/research/hero-controller.md and re/SCUS-97353/symbols.toml.
 */

#include "common.h"
#include "structs/vector.h"

struct Pad {
    union {
        /* 0x000 */ u8 driver_buffer[0x100];
        struct {
            /* 0x000 */ u8 unk_000[2];
            /* 0x002 */ u16 buttons;       /* active low, 0xFFFF: none pressed */
            /* 0x004 */ u8 raw_sticks[4];  /* right stick x, y, left stick x, y: 0 to 255, up is 0 */
        };
    };
    union {
        /* 0x100 */ f32 analog[16];        /* the sticks after the dead zone, then 12 button pressures */
        struct {
            /* 0x100 */ f32 rx;            /* right stick */
            /* 0x104 */ f32 ry;            /* negative: pushed up */
            /* 0x108 */ f32 lx;            /* left stick */
            /* 0x10C */ f32 ly;
            /* 0x110 */ u8 unk_110[0x18];
            /* 0x128 */ f32 pressure_cross;
            /* 0x12C */ f32 pressure_square;
            /* 0x130 */ u8 unk_130[4];
            /* 0x134 */ f32 pressure_r1;
            /* 0x138 */ u8 unk_138[4];
            /* 0x13C */ f32 pressure_r2;
        };
    };
    union {
        /* 0x140 */ f32 analog_unblocked[16]; /* the same, but input_block does not clear it */
        struct {
            /* 0x140 */ f32 rx_unblocked;
            /* 0x144 */ f32 ry_unblocked;
            /* 0x148 */ f32 lx_unblocked;
            /* 0x14C */ f32 ly_unblocked;
        };
    };
    /* 0x180 */ u8 unk_180[8];
    /* 0x188 */ u8 small_motor; /* sent to the vibration motors and cleared at each update */
    /* 0x189 */ u8 large_motor;
    /* 0x18A */ u8 unk_18A[4];
    /* 0x18E */ s16 ring_index; /* next slot of the three rings below */
    /* 0x190 */ s32 ring_count;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ s32 setup_step; /* 0: look for a pad, 0x63: ready */
    /* 0x19C */ s32 pad_state;  /* what sce_pad_get_state returned */
    /* 0x1A0 */ s32 held;    /* 0x40 is Cross, 0x20 Circle */
    /* 0x1A4 */ s32 pressed; /* 0x10000: the left stick was pushed or turned fast */
    /* 0x1A8 */ s32 released;
    /* 0x1AC */ s32 previous_held; /* held of the last update */
    /* 0x1B0 */ s32 raw_held;    /* without the d-pad bits that come from the stick */
    /* 0x1B4 */ s32 raw_pressed;
    /* 0x1B8 */ s32 raw_released;
    /* 0x1BC */ s32 previous_raw_held;
    /* 0x1C0 */ s32 menu_held; /* the menu masks are not changed by input_block or by the repeat */
    /* 0x1C4 */ s32 menu_pressed;
    /* 0x1C8 */ s32 menu_released;
    /* 0x1CC */ s32 input_block; /* for one update: 1 clears the right stick and four buttons, 2 leaves only two buttons */
    /* 0x1D0 */ s32 no_buttons;
    /* 0x1D4 */ s32 hands_off_stick; /* no d-pad bit is set */
    /* 0x1D8 */ s32 stick_moved;
    /* 0x1DC */ s32 terminal_id;    /* kind and mode of the pad that sent the last report */
    /* 0x1E0 */ s32 press_ring[30]; /* pressed of the last 30 updates */
    /* 0x258 */ f32 angle_ring[30]; /* left stick */
    /* 0x2D0 */ f32 length_ring[30];
    /* 0x348 */ s32 latest_held;   /* becomes previous_held at the next update */
    /* 0x34C */ s32 history_index; /* next slot of the histories below, which delay the input */
    /* 0x350 */ s32 history_count;
    /* 0x354 */ s32 button_history[7];
    /* 0x370 */ s32 raw_button_history[7];
    /* 0x38C */ f32 analog_history[7][16];
    /* 0x54C */ u8 port;
    /* 0x54D */ u8 repeat_delay;  /* updates before a held button repeats */
    /* 0x54E */ u8 repeat_frames; /* updates between two repeats, 0 for no repeat */
    /* 0x54F */ u8 repeat_timer;
    /* 0x550 */ u8 multitap; /* what mtap_get_connection returned for the port */
    /* 0x551 */ u8 motor_map[6];
    /* 0x557 */ u8 slot;
    /* 0x558 */ u8 set_up; /* the first report was asked for */
    /* 0x559 */ u8 unk_559[3];
    /* 0x55C */ s32 last_terminal_id; /* another id starts the set-up again */
    /* 0x560 */ s32 mode_id;
    /* 0x564 */ s32 extended_mode_id;
    /* 0x568 */ s32 input_delay; /* updates that the input is held back */
    /* 0x56C */ void (*input_filter)(struct Pad *, u8 *, s32, s32); /* sees the report first */
    /* 0x570 */ s32 input_filter_arg;
    /* 0x574 */ u8 report_status; /* the report starts here, 0 when it is valid */
    /* 0x575 */ u8 report_type;
    /* 0x576 */ u8 unk_576[0x4A];
};

#endif /* STRUCTS_PAD_H */
