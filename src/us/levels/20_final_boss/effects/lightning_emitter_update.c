#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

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
extern s32 func_003883C8(void *);
extern void lightning_l20_bolt_spawn_us(void *);
extern void lightning_l20_bolt_step(void *);
extern void lightning_l20_bolt_draw(void *);
extern void draw_callback_add(void *, void *);

/* Per-frame update of a state-machine moby: returns early under several global conditions, then
 * steps states 0 to 3 with timer_tick_short timers, and draws via `lightning_l20_bolt_step` and a
 * draw_callback_add callback. */
void lightning_emitter_update_us(u8 *self)
{
    u8 *state;
    s32 one;

    state = *(u8 **)(self + 0x68);
    if (final_boss_emitters_stopped_us != 0 && *(s32 *)(state + 0x66C) == 0)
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
    switch (self[0x20]) {
    case 0:
        lightning_l20_bolt_spawn_us(self);
        *(s16 *)(state + 0x10) = *(s32 *)(state + 0xC);
        self[0x20] = 2;
        *(f32 *)(state + 0x624) = 2.5f;
        *(s16 *)(state + 8) = one;
        *(s16 *)(state + 0xA) = one;
        **(s32 **)(state + 0x664) = -1;
        break;
    case 1:
        break;
    case 2:
        if (func_003883C8(state + 0x10) != 0) {
            self[0x20] = 3;
            *(s16 *)(state + 0x10) = 120;
        }
        break;
    case 3:
        if (func_003883C8(state + 0x10) != 0) {
            if (*(s16 *)(state + 6) != 0)
                self[0x20] = 2;
            *(s16 *)(state + 0x10) = 0;
        } else if (*(s16 *)(state + 0x12) == 0) {
            lightning_l20_bolt_spawn_us(self);
        }
        break;
    }
    if (*(s16 *)(state + 0x12) != 0) {
        if (lightning_l20_step_disabled_us == 0)
            lightning_l20_bolt_step(self);
        if (lightning_l20_draw_min_frames_us < *(s16 *)(state + 0x12) && lightning_l20_draw_disabled_us == 0)
            draw_callback_add(lightning_l20_bolt_draw, self);
    }
}
/* localdecomp:end func_L20_00336310 */
