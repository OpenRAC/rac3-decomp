#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

#include "pvars/shared_moby.h"
/* localdecomp:start func_L08_003A8330 */


extern s32 thrown_explosive_tint_frames_us;
extern s32 timer_tick_us(void *);

/*
 * Ticks a timer in the moby's record and sets the moby's tint colour by fading each channel
 * linearly with the timer ratio.
 */
void thrown_explosive_tint_us(struct Moby *o) {
    u8 *p;
    ThrownExplosiveMoveView c;
    f32 t;

    p = o->pvar;
    if (p != 0) {
        *(vu0_q *)&c = 0;
        c.x = 128.0f;
        c.z = 128.0f;
        c.y = 128.0f;
        c.w = 255.0f;
        timer_tick_us(p + 0x10);
        t = (f32)((struct ThrownExplosiveTintVars *)p)->timer / (f32)thrown_explosive_tint_frames_us;
        o->glow_color = ((s32)((c.y - 64.0f) * t + 64.0f) << 16) | 0xFF000000 | ((s32)((c.z - 64.0f) * t + 64.0f) << 8) | (s32)((c.x - 255.0f) * t + 255.0f);
    }
}
/* localdecomp:end func_L08_003A8330 */
