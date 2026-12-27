#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

LINKER_REMNANT("asm/levels", func_L39_005C2F48);

/* localdecomp:start func_L39_005C2F50 */
extern struct MpControllers mp_controllers_l39;
/* Returns the newest button word in a pad's 7-entry history; a null pad means pad 0. */
s32 pad_buttons_latest_mp(struct MpControllers *pad) {
    if (pad != 0) {
        return pad->arr[(pad->idx + 6) % 7];
    }
    return mp_controllers_l39.arr[(mp_controllers_l39.idx + 6) % 7];
}
/* localdecomp:end func_L39_005C2F50 */

/* localdecomp:start func_L39_005C2FA8 */
typedef struct {
    u8 pad0[844];
    s32 unk_34C;
    s32 unk_350;
    u8 pad354[0x568 - 0x354];
    s32 unk_568;
} PadInputDelayView;

/* Sets a pad's input delay in frames; raising it also empties the button history. */
void pad_set_input_delay_mp(PadInputDelayView *pad, s32 delay) {
    s32 old_delay = pad->unk_568;
    if (delay - old_delay <= 0) {
        pad->unk_568 = delay;
        return;
    }
    pad->unk_568 = delay;
    pad->unk_34C = 0;
    pad->unk_350 = 0;
}
/* localdecomp:end func_L39_005C2FA8 */

/* localdecomp:start func_L39_005C2FD0 */
typedef struct {
    u8 pad0[416];
    s32 unk_1A0;
    s32 unk_1A4;
    s32 unk_1A8;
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
        return ~controller->unk_1A0 & controller->a[(controller->k + 6) % 7];
    }
    return controller->unk_1A4;
}
/* localdecomp:end func_L39_005C2FD0 */

/* localdecomp:start func_L39_005C3078 */
/* Returns the buttons newly released according to the undelayed history (a null pad means pad
   0). */
s32 pad_buttons_released_mp(PadRawHistory *pad) {
    PadRawHistory *controller;
    if (pad != 0) {
        controller = pad;
    } else {
        controller = &(*(PadRawHistory *)&mp_controllers_l39);
    }
    if (controller->n >= 2) {
        return ~controller->a[(controller->k + 6) % 7] & controller->a[(controller->k + 5) % 7];
    }
    if (controller->n == 1) {
        return ~controller->a[(controller->k + 6) % 7] & controller->unk_1A0;
    }
    return controller->unk_1A8;
}
/* localdecomp:end func_L39_005C3078 */
