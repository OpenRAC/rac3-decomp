#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003BFFC0 */
extern s32 timer_tick_short(u8 *);
extern s32 moby_play_sound(s32, s32, struct Moby *);

/* Plays sound 9 every 5000 ticks and, once a second timer has expired, fades the moby out by
   lowering its opacity, then hides it. */
void fade_out_with_sound_update(struct Moby *moby) {
    struct FadeOutWithSoundVars *pvars = moby->pvar;
    if (timer_tick_short(&pvars->timer)) {
        moby_play_sound(9, 0, moby);
        pvars->timer = 0x1388;
    }
    if (timer_tick_short(pvars->unk_D34)) {
        moby->opacity -= 2;
        if ((u8)(moby->opacity - 1) >= 0x7F) {
            moby->mode_flags |= 0x41;
        }
    }

}
/* localdecomp:end func_L09_003BFFC0 */
