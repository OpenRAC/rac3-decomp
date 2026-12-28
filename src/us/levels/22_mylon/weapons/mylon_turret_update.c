#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mylon_records.h"

/*
 * NTSC-U version of `mylon_turret_warning_flash_draw`. Constants changed from PAL to NTSC-U: 25 ->
 * 30.
 */
/* localdecomp:start func_L22_003BB628 */
extern f32 fast_sin_us(f32);
extern void fill_screen_rgba_us(s32, s32, s32, s32);
extern void packet_buffer_kick_us(s32, unsigned long);

/* Ping-pongs a counter in the moby's data between 0 and 30, uses its sine to set a pulsing value
 * via `fill_screen_rgba`(0x7F, 0, 0, ...), and calls `packet_buffer_kick_us`(0x47, 0x5360B). */
void mylon_turret_red_flash_draw_us(struct Moby *self) {
    struct MylonTurretRedFlashVars *st = self->pvar;
    s32 t;
    f32 s;
    if (st->unk_178 > 0) {
        t = st->unk_170 + 1;
        st->unk_170 = t;
        if (t >= 0x1E) {
            st->unk_178 = -1;
        }
    } else {
        t = st->unk_170 - 1;
        st->unk_170 = t;
        if (t <= 0) {
            st->unk_178 = 1;
        }
    }
    s = fast_sin_us((f32)st->unk_170 * 3.1415927f / 60.0f);
    {
        f32 part = s * 0.85000002f;
        fill_screen_rgba_us(0x7F, 0, 0, (s32)(part * 16.0f));
    }
    packet_buffer_kick_us(0x47, 0x5360B);
}
/* localdecomp:end func_L22_003BB628 */
