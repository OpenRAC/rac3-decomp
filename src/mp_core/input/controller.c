#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_decode_pad_report */
typedef struct {
    u8 pad0[0x100];
    f32 axes[16];       /* 0x100 */
    f32 mappedAxes[16];       /* 0x140 */
    u8 pad180[0x18E - 0x180];
    s16 head;        /* 0x18E */
    s32 historyCount;         /* 0x190 */
    u8 pad194[0x1A0 - 0x194];
    s32 buttons, pressed, released, lastButtons, rawButtons, rawPressed, rawReleased, lastRawButtons, mappedButtons, mappedPressed, mappedReleased, maskMode, idle, noDirection, stickActive;
    u8 pad1DC[4];
    s32 pressHistory[30];    /* 0x1E0 */
    f32 angles[30];      /* 0x258 */
    f32 magnitudes[30];      /* 0x2D0 */
    s32 savedButtons;
    s32 sampleIndex;         /* 0x34C */
    s32 sampleCount;           /* 0x350 */
    s32 buttonSamples[7];      /* 0x354 */
    s32 rawSamples[7];     /* 0x370 */
    f32 axisSamples[7][16];    /* 0x38C */
    u8 pad54C;
    u8 repeatDelay, repeatPeriod, repeatCountdown;
    u8 pad550[0x568 - 0x550];
    s32 delay;
} PadInput;

extern u8 mp_mirror_input __attribute__((section(".data")));
extern s32 mp_current_mode;
extern s32 mp_reset_pad_mask;
extern f32 func_00280320(f32 *);
extern f32 func_002804C8(f32, f32);
extern f32 func_00280A20(f32, f32);

/* mp_decode_pad_report: Decode length bytes of controller data for pad. Apply input delay,
   stick limits and button mapping. Detect press, release, repeat and rapid stick movement. */
void mp_decode_pad_report(u8 *pad, u8 *report, s32 length) {
    PadInput *input = (PadInput *)pad;
    s32 buttons;
    s32 held;
    s32 previousIndex;
    s32 axis, historyAge, angleAge;
    f32 stick[2];
    f32 magnitude;
    f32 angle;

    input->buttonSamples[input->sampleIndex] = ((report[2] << 8) | report[3]) ^ 0xFFFF;
    input->rawSamples[input->sampleIndex] = input->buttonSamples[input->sampleIndex];
    for (axis = 0; axis < 16; axis++) {
        input->axisSamples[input->sampleIndex][axis] = 0.0f;
    }
    if (length >= 8) {
        for (axis = 0; axis < 4; axis++) {
            s32 distance = report[4 + axis] - 0x7F;
            if (distance < 0) {
                distance = -distance;
            }
            /* Ignore the inner 48 units on each stick axis and rescale the rest. */
            if (distance >= 0x30) {
                input->axisSamples[input->sampleIndex][axis] = (f32)(distance - 0x30) / 76.0f;
                if (1.0f < input->axisSamples[input->sampleIndex][axis]) {
                    input->axisSamples[input->sampleIndex][axis] = 1.0f;
                }
                if (report[4 + axis] < 0x7F) {
                    input->axisSamples[input->sampleIndex][axis] = -input->axisSamples[input->sampleIndex][axis];
                }
            }
        }
    }
    if (length >= 20) {
        for (axis = 4; axis < 16; axis++) {
            input->axisSamples[input->sampleIndex][axis] = (f32)report[4 + axis] * 0.003921569f;
        }
    }
    if (mp_mirror_input != 0) {
        input->axisSamples[input->sampleIndex][2] = -input->axisSamples[input->sampleIndex][2];
        input->axisSamples[input->sampleIndex][0] = -input->axisSamples[input->sampleIndex][0];
        if (input->buttonSamples[input->sampleIndex] & 0x8000) {
            input->buttonSamples[input->sampleIndex] = input->buttonSamples[input->sampleIndex] & ~0x8000;
            input->buttonSamples[input->sampleIndex] |= 0x2000;
        } else if (input->buttonSamples[input->sampleIndex] & 0x2000) {
            input->buttonSamples[input->sampleIndex] = input->buttonSamples[input->sampleIndex] & ~0x2000;
            input->buttonSamples[input->sampleIndex] |= 0x8000;
        }
        input->rawSamples[input->sampleIndex] = input->buttonSamples[input->sampleIndex];
    }
    if (mp_current_mode == 7) {
        if (input->axisSamples[input->sampleIndex][2] < 0.0f) {
            input->buttonSamples[input->sampleIndex] |= 0x8000;
        }
        if (input->axisSamples[input->sampleIndex][2] > 0.0f) {
            input->buttonSamples[input->sampleIndex] |= 0x2000;
        }
        if (input->axisSamples[input->sampleIndex][3] < 0.0f) {
            input->buttonSamples[input->sampleIndex] |= 0x1000;
        }
        if (input->axisSamples[input->sampleIndex][3] > 0.0f) {
            input->buttonSamples[input->sampleIndex] |= 0x4000;
        }
    }
    /* Read the delayed sample from the seven-entry ring. */
    if (input->sampleCount >= input->delay) {
        input->buttons = input->buttonSamples[(input->sampleIndex - input->delay + 7) % 7];
        input->rawButtons = input->rawSamples[(input->sampleIndex - input->delay + 7) % 7];
        for (axis = 0; axis < 16; axis++) {
            input->axes[axis] = input->axisSamples[(input->sampleIndex - input->delay + 7) % 7][axis];
        }
    } else {
        input->buttons = input->lastButtons;
        input->rawButtons = input->lastRawButtons;
    }
    input->sampleIndex = (input->sampleIndex + 1) % 7;
    input->sampleCount++;
    if (input->delay < input->sampleCount) {
        input->sampleCount = input->delay;
    }
    for (axis = 0; axis < 16; axis++) {
        input->mappedAxes[axis] = input->axes[axis];
    }
    if (input->axes[2] != 0.0f || input->axes[3] != 0.0f) {
        input->stickActive = 1;
    } else {
        input->stickActive = 0;
    }
    if (input->axes[2] < 0.0f) {
        input->buttons |= 0x8000;
    }
    if (input->axes[2] > 0.0f) {
        input->buttons |= 0x2000;
    }
    if (input->axes[3] < 0.0f) {
        input->buttons |= 0x1000;
    }
    if (input->axes[3] > 0.0f) {
        input->buttons |= 0x4000;
    }
    buttons = input->buttons;
    input->noDirection = (buttons & 0xF000) == 0;
    input->idle = buttons == 0;
    input->pressed = ~input->lastButtons & buttons;
    input->released = ~buttons & input->lastButtons;
    input->rawPressed = ~input->lastButtons & input->rawButtons;
    input->rawReleased = ~buttons & input->lastRawButtons;
    input->mappedPressed = input->pressed;
    input->mappedReleased = input->released;
    input->mappedButtons = buttons;
    input->savedButtons = buttons;
    if (mp_mirror_input != 0) {
        input->mappedAxes[2] = -input->mappedAxes[2];
        input->mappedAxes[0] = -input->mappedAxes[0];
        if (input->mappedButtons & 0x8000) {
            input->mappedButtons = (input->mappedButtons & ~0x8000) | 0x2000;
        } else if (input->mappedButtons & 0x2000) {
            input->mappedButtons = (input->mappedButtons & ~0x2000) | 0x8000;
        }
        if (input->mappedPressed & 0x8000) {
            input->mappedPressed = (input->mappedPressed & ~0x8000) | 0x2000;
        } else if (input->mappedPressed & 0x2000) {
            input->mappedPressed = (input->mappedPressed & ~0x2000) | 0x8000;
        }
        if (input->mappedReleased & 0x8000) {
            input->mappedReleased = (input->mappedReleased & ~0x8000) | 0x2000;
        } else if (input->mappedReleased & 0x2000) {
            input->mappedReleased = (input->mappedReleased & ~0x2000) | 0x8000;
        }
    }
    if (input->maskMode == 1) {
        input->buttons &= ~0x5030;
        input->pressed &= ~0x5030;
        input->released &= ~0x5030;
        input->axes[0] = 0.0f;
        input->axes[1] = 0.0f;
        if (mp_reset_pad_mask != 0) {
            input->maskMode = 0;
        }
    }
    if (input->maskMode == 2) {
        input->buttons &= 0x900;
        input->pressed &= 0x900;
        input->released &= 0x900;
        input->rawButtons &= 0x900;
        input->noDirection = 1;
        input->axes[2] = 0.0f;
        input->axes[3] = 0.0f;
        if (mp_reset_pad_mask != 0) {
            input->maskMode = 0;
        }
    }
    stick[0] = input->axes[2];
    stick[1] = input->axes[3];
    magnitude = func_00280320(stick);
    angle = func_002804C8(stick[0], stick[1]);
    input->magnitudes[input->head] = magnitude;
    input->angles[input->head] = angle;
    /* Bit 16 reports a rapid push or a sharp change of direction. */
    if (0.9f < magnitude) {
        for (historyAge = 1; historyAge < 3; historyAge++) {
            previousIndex = (input->head + 30 - historyAge) % 30;
            if (0.9f < input->magnitudes[previousIndex]) {
                break;
            }
            if (input->magnitudes[previousIndex] < 0.25f) {
                input->pressed |= 0x10000;
                break;
            }
        }
        if (!(input->pressed & 0x10000)) {
            for (angleAge = 1; angleAge < 4; angleAge++) {
                if (0.9599311f < func_00280A20(input->angles[(input->head - angleAge + 30) % 30], angle)) {
                    input->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (mp_current_mode != -1) {
        input->pressHistory[input->head] = input->pressed;
        input->head = (input->head + 1) % 30;
        input->historyCount++;
        if (input->historyCount >= 31) {
            input->historyCount = 30;
        }
    }
    if (input->repeatPeriod != 0) {
        held = input->buttons;
        if (held != 0 && held == input->lastButtons) {
            input->repeatCountdown--;
            if (input->repeatCountdown == 0 || input->repeatCountdown == 0xFF) {
                input->repeatCountdown = input->repeatPeriod;
                input->pressed = held;
            }
        } else {
            input->repeatCountdown = input->repeatDelay;
        }
    }
}
/* localdecomp:end mp_decode_pad_report */
