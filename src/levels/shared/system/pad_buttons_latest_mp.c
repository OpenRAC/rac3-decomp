#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L39_005C2F48);

/* localdecomp:start func_L39_005C2F50 */
typedef struct {
    u8 pad0[844];
    s32 idx;
    s32 pad350;
    s32 arr[7];
} PadButtonHistory;
extern PadButtonHistory mp_controllers_l39;
/* Returns the newest button word in a pad's 7-entry history; a null pad means pad 0. */
s32 pad_buttons_latest_mp(PadButtonHistory *pad) {
    if (pad != 0) {
        return pad->arr[(pad->idx + 6) % 7];
    }
    return mp_controllers_l39.arr[(mp_controllers_l39.idx + 6) % 7];
}
/* localdecomp:end func_L39_005C2F50 */

/* localdecomp:start func_L39_005C2FA8 */
typedef struct {
    u8 pad0[844];
    s32 f34C;
    s32 f350;
    u8 pad354[0x568 - 0x354];
    s32 f568;
} PadInputDelayView;

/* Sets a pad's input delay in frames; raising it also empties the button history. */
void pad_set_input_delay_mp(PadInputDelayView *pad, s32 delay) {
    s32 old_delay = pad->f568;
    if (delay - old_delay <= 0) {
        pad->f568 = delay;
        return;
    }
    pad->f568 = delay;
    pad->f34C = 0;
    pad->f350 = 0;
}
/* localdecomp:end func_L39_005C2FA8 */

/* localdecomp:start func_L39_005C2FD0 */
extern PadButtonHistory mp_controllers_l39;
typedef struct {
    u8 pad0[416];
    s32 f1A0;
    s32 f1A4;
    s32 f1A8;
    u8 pad1AC[844 - 428];
    s32 k;
    s32 n;
    s32 a[7];
} PadRawHistory;
/* Returns the buttons newly pressed according to the undelayed history (a null pad means pad 0). */
s32 pad_buttons_pressed_mp(PadRawHistory *pad) {
    PadRawHistory *controller;
    if (pad != 0) {
        controller = pad;
    } else {
        controller = &(*(PadRawHistory *)&mp_controllers_l39);
    }
    if (controller->n >= 2) {
        return ~controller->a[(controller->k + 5) % 7] & controller->a[(controller->k + 6) % 7];
    }
    if (controller->n == 1) {
        return ~controller->f1A0 & controller->a[(controller->k + 6) % 7];
    }
    return controller->f1A4;
}
/* localdecomp:end func_L39_005C2FD0 */

/* localdecomp:start func_L39_005C3078 */
extern PadButtonHistory mp_controllers_l39;
typedef struct {
    u8 pad0[416];
    s32 f1A0;
    s32 f1A4;
    s32 f1A8;
    u8 pad1AC[844 - 428];
    s32 k;
    s32 n;
    s32 a[7];
} S_005C1030;
/* Returns the buttons newly released according to the undelayed history (a null pad means pad
   0). */
s32 pad_buttons_released_mp(S_005C1030 *pad) {
    S_005C1030 *controller;
    if (pad != 0) {
        controller = pad;
    } else {
        controller = &(*(S_005C1030 *)&mp_controllers_l39);
    }
    if (controller->n >= 2) {
        return ~controller->a[(controller->k + 6) % 7] & controller->a[(controller->k + 5) % 7];
    }
    if (controller->n == 1) {
        return ~controller->a[(controller->k + 6) % 7] & controller->f1A0;
    }
    return controller->f1A8;
}
/* localdecomp:end func_L39_005C3078 */
