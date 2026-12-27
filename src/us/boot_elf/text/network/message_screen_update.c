#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/globals_ui.h"
#include "structs/vehicles_types.h"


extern ShipMobyDrawTimedMessageScreen timed_message_screen_us[];
extern s32 timer_tick(s32 *timer);
extern void screen_fade_set(f32);
extern s32 level_load_past_step_2(void);
extern void screen_sound_banks_unload(void);

/* localdecomp:start func_U_003C0D80 */
s32 timed_message_screen_update_us(s32 advance) {
    ShipMobyDrawTimedMessageScreen *transition = timed_message_screen_us;
    s32 finished = 0;

    switch (transition->state) {
    case 0:
        if (timer_tick(&transition->timer) == 1) {
            transition->timer = 15;
            transition->state = transition->state + 1;
        }
        break;
    case 1:
        if (timer_tick(&transition->timer) == 1) {
            transition->timer = 90;
            transition->state = transition->state + 1;
        }
        screen_fade_set((f32)transition->timer / 15.0f);
        break;
    case 2:
        if (level_load_past_step_2()) {
            screen_sound_banks_unload();
        }
        if (timer_tick(&transition->timer) == 1 && advance != 0) {
            transition->timer = 15;
            transition->state = transition->state + 1;
        }
        break;
    case 3:
        if (timer_tick(&transition->timer) == 1) {
            finished = 1;
        }
        screen_fade_set(1.0f - (f32)transition->timer / 15.0f);
        break;
    }
    return finished;
}
/* localdecomp:end func_U_003C0D80 */
