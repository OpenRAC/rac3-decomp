#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_005C34A8 */
typedef struct {
    u8 pad0[0x100];
    f32 a[16];       /* 0x100 */
    f32 b[16];       /* 0x140 */
    u8 pad180[0x18E - 0x180];
    s16 head;        /* 0x18E */
    s32 cnt;         /* 0x190 */
    u8 pad194[0x1A0 - 0x194];
    s32 f1A0, f1A4, f1A8, f1AC, f1B0, f1B4, f1B8, f1BC, f1C0, f1C4, f1C8, f1CC, f1D0, f1D4, f1D8;
    u8 pad1DC[4];
    s32 hist[30];    /* 0x1E0 */
    f32 hy[30];      /* 0x258 */
    f32 hx[30];      /* 0x2D0 */
    s32 f348;
    s32 history_index;         /* 0x34C */
    s32 history_count;         /* 0x350 */
    s32 button_history[7];     /* 0x354 */
    s32 arr2[7];               /* 0x370 */
    f32 analog_history[7][16]; /* 0x38C */
    u8 pad54C;
    u8 b54D, b54E, b54F;
    u8 pad550[0x568 - 0x550];
    s32 input_delay;
} MpPadState;

extern u8 mp_mirror_input_l39 __attribute__((section(".data")));
extern s32 mp_current_mode;
extern s32 split_screen_alternate_mp;
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);

/* Turns a raw controller report of n bytes into the pad record's state: buttons and history,
   stick and pressure values, mirrored controls, input delay, pressed and released masks, input
   locks, stick flicks (button bit 0x10000) and auto-repeat. */
void pad_process_report_mp(u8 *pad_bytes, u8 *report, s32 report_length) {
    MpPadState *pad = (MpPadState *)pad_bytes;
    s32 buttons;
    s32 held;
    s32 past;
    s32 i, j, k;
    f32 v[2];
    f32 tilt;
    f32 stick_angle;

    pad->button_history[pad->history_index] = ((report[2] << 8) | report[3]) ^ 0xFFFF;
    pad->arr2[pad->history_index] = pad->button_history[pad->history_index];
    for (i = 0; i < 16; i++) {
        pad->analog_history[pad->history_index][i] = 0.0f;
    }
    if (report_length >= 8) {
        for (i = 0; i < 4; i++) {
            s32 t = report[4 + i] - 0x7F;
            if (t < 0) {
                t = -t;
            }
            if (t >= 0x30) {
                pad->analog_history[pad->history_index][i] = (f32)(t - 0x30) / 76.0f;
                if (1.0f < pad->analog_history[pad->history_index][i]) {
                    pad->analog_history[pad->history_index][i] = 1.0f;
                }
                if (report[4 + i] < 0x7F) {
                    pad->analog_history[pad->history_index][i] = -pad->analog_history[pad->history_index][i];
                }
            }
        }
    }
    if (report_length >= 20) {
        for (i = 4; i < 16; i++) {
            pad->analog_history[pad->history_index][i] = (f32)report[4 + i] * 0.003921569f;
        }
    }
    if (mp_mirror_input_l39 != 0) {
        pad->analog_history[pad->history_index][2] = -pad->analog_history[pad->history_index][2];
        pad->analog_history[pad->history_index][0] = -pad->analog_history[pad->history_index][0];
        if (pad->button_history[pad->history_index] & 0x8000) {
            pad->button_history[pad->history_index] = pad->button_history[pad->history_index] & ~0x8000;
            pad->button_history[pad->history_index] |= 0x2000;
        } else if (pad->button_history[pad->history_index] & 0x2000) {
            pad->button_history[pad->history_index] = pad->button_history[pad->history_index] & ~0x2000;
            pad->button_history[pad->history_index] |= 0x8000;
        }
        pad->arr2[pad->history_index] = pad->button_history[pad->history_index];
    }
    if (mp_current_mode == 7) {
        if (pad->analog_history[pad->history_index][2] < 0.0f) {
            pad->button_history[pad->history_index] |= 0x8000;
        }
        if (pad->analog_history[pad->history_index][2] > 0.0f) {
            pad->button_history[pad->history_index] |= 0x2000;
        }
        if (pad->analog_history[pad->history_index][3] < 0.0f) {
            pad->button_history[pad->history_index] |= 0x1000;
        }
        if (pad->analog_history[pad->history_index][3] > 0.0f) {
            pad->button_history[pad->history_index] |= 0x4000;
        }
    }
    if (pad->history_count >= pad->input_delay) {
        pad->f1A0 = pad->button_history[(pad->history_index - pad->input_delay + 7) % 7];
        pad->f1B0 = pad->arr2[(pad->history_index - pad->input_delay + 7) % 7];
        for (i = 0; i < 16; i++) {
            pad->a[i] = pad->analog_history[(pad->history_index - pad->input_delay + 7) % 7][i];
        }
    } else {
        pad->f1A0 = pad->f1AC;
        pad->f1B0 = pad->f1BC;
    }
    pad->history_index = (pad->history_index + 1) % 7;
    pad->history_count++;
    if (pad->input_delay < pad->history_count) {
        pad->history_count = pad->input_delay;
    }
    for (i = 0; i < 16; i++) {
        pad->b[i] = pad->a[i];
    }
    if (pad->a[2] != 0.0f || pad->a[3] != 0.0f) {
        pad->f1D8 = 1;
    } else {
        pad->f1D8 = 0;
    }
    if (pad->a[2] < 0.0f) {
        pad->f1A0 |= 0x8000;
    }
    if (pad->a[2] > 0.0f) {
        pad->f1A0 |= 0x2000;
    }
    if (pad->a[3] < 0.0f) {
        pad->f1A0 |= 0x1000;
    }
    if (pad->a[3] > 0.0f) {
        pad->f1A0 |= 0x4000;
    }
    buttons = pad->f1A0;
    pad->f1D4 = (buttons & 0xF000) == 0;
    pad->f1D0 = buttons == 0;
    pad->f1A4 = ~pad->f1AC & buttons;
    pad->f1A8 = ~buttons & pad->f1AC;
    pad->f1B4 = ~pad->f1AC & pad->f1B0;
    pad->f1B8 = ~buttons & pad->f1BC;
    pad->f1C4 = pad->f1A4;
    pad->f1C8 = pad->f1A8;
    pad->f1C0 = buttons;
    pad->f348 = buttons;
    if (mp_mirror_input_l39 != 0) {
        pad->b[2] = -pad->b[2];
        pad->b[0] = -pad->b[0];
        if (pad->f1C0 & 0x8000) {
            pad->f1C0 = (pad->f1C0 & ~0x8000) | 0x2000;
        } else if (pad->f1C0 & 0x2000) {
            pad->f1C0 = (pad->f1C0 & ~0x2000) | 0x8000;
        }
        if (pad->f1C4 & 0x8000) {
            pad->f1C4 = (pad->f1C4 & ~0x8000) | 0x2000;
        } else if (pad->f1C4 & 0x2000) {
            pad->f1C4 = (pad->f1C4 & ~0x2000) | 0x8000;
        }
        if (pad->f1C8 & 0x8000) {
            pad->f1C8 = (pad->f1C8 & ~0x8000) | 0x2000;
        } else if (pad->f1C8 & 0x2000) {
            pad->f1C8 = (pad->f1C8 & ~0x2000) | 0x8000;
        }
    }
    if (pad->f1CC == 1) {
        pad->f1A0 &= ~0x5030;
        pad->f1A4 &= ~0x5030;
        pad->f1A8 &= ~0x5030;
        pad->a[0] = 0.0f;
        pad->a[1] = 0.0f;
        if (split_screen_alternate_mp != 0) {
            pad->f1CC = 0;
        }
    }
    if (pad->f1CC == 2) {
        pad->f1A0 &= 0x900;
        pad->f1A4 &= 0x900;
        pad->f1A8 &= 0x900;
        pad->f1B0 &= 0x900;
        pad->f1D4 = 1;
        pad->a[2] = 0.0f;
        pad->a[3] = 0.0f;
        if (split_screen_alternate_mp != 0) {
            pad->f1CC = 0;
        }
    }
    v[0] = pad->a[2];
    v[1] = pad->a[3];
    tilt = vec_length_xy(v);
    stick_angle = fast_atan2(v[0], v[1]);
    pad->hx[pad->head] = tilt;
    pad->hy[pad->head] = stick_angle;
    if (0.9f < tilt) {
        for (j = 1; j < 3; j++) {
            past = (pad->head + 30 - j) % 30;
            if (0.9f < pad->hx[past]) {
                break;
            }
            if (pad->hx[past] < 0.25f) {
                pad->f1A4 |= 0x10000;
                break;
            }
        }
        if (!(pad->f1A4 & 0x10000)) {
            for (k = 1; k < 4; k++) {
                if (0.9599311f < angle_between(pad->hy[(pad->head - k + 30) % 30], stick_angle)) {
                    pad->f1A4 |= 0x10000;
                    break;
                }
            }
        }
    }
    if (mp_current_mode != -1) {
        pad->hist[pad->head] = pad->f1A4;
        pad->head = (pad->head + 1) % 30;
        pad->cnt++;
        if (pad->cnt >= 31) {
            pad->cnt = 30;
        }
    }
    if (pad->b54E != 0) {
        held = pad->f1A0;
        if (held != 0 && held == pad->f1AC) {
            pad->b54F--;
            if (pad->b54F == 0 || pad->b54F == 0xFF) {
                pad->b54F = pad->b54E;
                pad->f1A4 = held;
            }
        } else {
            pad->b54F = pad->b54D;
        }
    }
}
/* localdecomp:end func_L39_005C34A8 */
