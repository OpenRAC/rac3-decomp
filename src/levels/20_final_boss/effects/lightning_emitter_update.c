#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003368E0 */
extern s32 hero_state[];
extern s32 final_boss_emitters_stopped;
extern s32 final_boss_defeated;
extern s32 game_mode_current;
extern s32 lightning_l20_bolt_step_disabled;
__asm__(".extern D_L20_001DCAB8, 4");
extern s32 lightning_l20_bolt_fade_end_frames;
extern s32 lightning_l20_bolt_draw_disabled;
extern s32 timer_tick_short(void *);
extern void lightning_l20_bolt_spawn(void *);
extern void lightning_l20_bolt_step(void *);
extern void lightning_l20_bolt_draw(void *);
extern void draw_callback_add(void *, void *);

/*
 * Update for a moby that keeps striking a lightning bolt: builds a bolt, alternates between two
 * countdowns at pvar +0x10, and while the bolt's timer runs it animates it and queues its drawing.
 * Does nothing during cutscenes and while either of two level flags holds it back.
 */
void lightning_emitter_update(struct Moby *moby)
{
    struct LightningEmitterVars *pvars;
    s32 one;

    pvars = moby->pvar;
    if (final_boss_emitters_stopped != 0 && pvars->unk_66C == 0)
        return;
    if (final_boss_defeated != 0)
        return;
    if (*(s32 *)LEVEL_ADDRESS(0x1D545C) == 0x14) {
        if (hero_state[0] == 0xB0)
            return;
    }
    if (game_mode_current == 2)
        return;
    one = 1;
    switch (moby->state) {
    case 0:
        lightning_l20_bolt_spawn(moby);
        /* Converts a 60 Hz frame count to 50 Hz. */
        pvars->timer_10 = (pvars->unk_0C * 5 + 2) / 6;
        moby->state = 2;
        pvars->unk_624 = 2.5f;
        pvars->unk_08 = one;
        pvars->unk_0A = one;
        **(s32 **)&pvars->unk_664 = -1;
        break;
    case 1:
        break;
    case 2:
        if (timer_tick_short(&pvars->timer_10) != 0) {
            moby->state = 3;
            pvars->timer_10 = 100;
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->timer_10) != 0) {
            if (pvars->unk_06 != 0)
                moby->state = 2;
            pvars->timer_10 = 0;
        } else if (pvars->timer_12 == 0) {
            lightning_l20_bolt_spawn(moby);
        }
        break;
    }
    if (pvars->timer_12 != 0) {
        if (lightning_l20_bolt_step_disabled == 0)
            lightning_l20_bolt_step(moby);
        if (lightning_l20_bolt_fade_end_frames < pvars->timer_12 && lightning_l20_bolt_draw_disabled == 0)
            draw_callback_add(lightning_l20_bolt_draw, moby);
    }
}
/* localdecomp:end func_L20_003368E0 */
