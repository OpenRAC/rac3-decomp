#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003D0E88 */
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);

/* Sets up the walking character's walker block: its flags, tuning values and its speed and turn
   limits. */
void phoenix_pacer_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 flags = *(s32 *)(pvars + 0x68);

    flags = flags | 0x90;
    *(f32 *)(pvars + 0x34) = *(f32 *)(pvars + 0x30) = 0.3f;
    *(f32 *)(pvars + 0x64) = 0.2f;
    *(f32 *)(pvars + 0x3C) = *(f32 *)(pvars + 0x38) = 0.8f;
    *(f32 *)(pvars + 0x40) = 1.48352981f;
    *(f32 *)(pvars + 0x60) = 0.0872664626f;
    *(f32 *)(pvars + 0x5C) = 0.00392f;
    *(s32 *)(pvars + 0x68) = flags;
    walker_set_params(moby, 0.064f, 0.20000002f, 0.01507964546f, 0.335103243f);
}
/* localdecomp:end func_L03_003D0E88 */
