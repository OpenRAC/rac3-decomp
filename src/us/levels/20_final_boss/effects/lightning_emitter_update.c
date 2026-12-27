#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_00336310 */
extern s32 hero_state_us[];
extern s32 level_current_us[1];
extern s32 final_boss_emitters_stopped_us;
extern s32 final_boss_defeated_us;
extern s32 game_mode_current_final_boss;
extern s32 lightning_l20_step_disabled_us;
__asm__(".extern D_L20_001DCAF8, 4");
extern s32 lightning_l20_draw_min_frames_us;
extern s32 lightning_l20_draw_disabled_us;
extern s32 timer_tick_short_us(void *);
extern void lightning_l20_bolt_spawn_us(void *);
extern void lightning_l20_bolt_step(void *);
extern void lightning_l20_bolt_draw(void *);
extern void draw_callback_add(void *, void *);

/* Per-frame update of a state-machine moby: returns early under several global conditions, then
 * steps states 0 to 3 with timer_tick_short timers, and draws via `lightning_l20_bolt_step` and a
 * draw_callback_add callback. */
void lightning_emitter_update_us(struct Moby *self)
{
    struct LightningEmitterVars *state;
    s32 one;

    state = self->pvar;
    if (final_boss_emitters_stopped_us != 0 && state->unk_66C == 0)
        return;
    if (final_boss_defeated_us != 0)
        return;
    if (level_current_us[0] == 0x14) {
        if (hero_state_us[0] == 0xB0)
            return;
    }
    if (game_mode_current_final_boss == 2)
        return;
    one = 1;
    switch (self->state) {
    case 0:
        lightning_l20_bolt_spawn_us(self);
        state->timer_10 = state->unk_0C;
        self->state = 2;
        state->unk_624 = 2.5f;
        state->unk_08 = one;
        state->unk_0A = one;
        **(s32 **)&state->unk_664 = -1;
        break;
    case 1:
        break;
    case 2:
        if (timer_tick_short_us(&state->timer_10) != 0) {
            self->state = 3;
            state->timer_10 = 120;
        }
        break;
    case 3:
        if (timer_tick_short_us(&state->timer_10) != 0) {
            if (state->unk_06 != 0)
                self->state = 2;
            state->timer_10 = 0;
        } else if (state->timer_12 == 0) {
            lightning_l20_bolt_spawn_us(self);
        }
        break;
    }
    if (state->timer_12 != 0) {
        if (lightning_l20_step_disabled_us == 0)
            lightning_l20_bolt_step(self);
        if (lightning_l20_draw_min_frames_us < state->timer_12 && lightning_l20_draw_disabled_us == 0)
            draw_callback_add(lightning_l20_bolt_draw, self);
    }
}
/* localdecomp:end func_L20_00336310 */
