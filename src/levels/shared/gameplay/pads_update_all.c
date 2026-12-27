#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x000 */ u8 pad[0x5C0];
} PadState;

/* localdecomp:start func_L01_00461818 */
extern PadState pad_states[];
extern void pad_device_update(PadState *);

/* Updates all eight pad structures. */
void pads_update_all(void) {
    PadState *pad = pad_states;
    PadState *end = pad_states + 8;
    do {
        pad_device_update(pad);
        pad++;
    } while ((s32)pad < (s32)end);
}
/* localdecomp:end func_L01_00461818 */
