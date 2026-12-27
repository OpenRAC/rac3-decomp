#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `fade_out_with_sound_update`. Constants changed from PAL to NTSC-U: 5000 ->
 * 6000.
 */
/* localdecomp:start func_L09_003BE6C8 */
extern s32 timer_tick_short_us(u8 *);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);

/* Updates a moby from its timers: when the first timer fires it plays sound 9 and resets the timer
 * to 0x1770; when the second fires it fades the alpha byte down by 2 and sets flags 0x41 when it
 * runs out. */
void fade_out_with_sound_update_us(struct Moby *a0) {
    struct FadeOutWithSoundVars *p = a0->pvar;
    if (timer_tick_short_us(&p->timer)) {
        moby_play_sound_us(9, 0, a0);
        p->timer = 0x1770;
    }
    if (timer_tick_short_us(p->unk_D34)) {
        a0->opacity -= 2;
        if ((u8)(a0->opacity - 1) >= 0x7F) {
            a0->mode_flags |= 0x41;
        }
    }

}
/* localdecomp:end func_L09_003BE6C8 */
