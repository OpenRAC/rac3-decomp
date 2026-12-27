#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"

extern struct Hero hero_us;
extern struct Pad *hero_pad_us;

/* localdecomp:start func_L01_00503668 */
extern s32 message_slots_us[];
extern s32 help_state_us[];
extern void timer_tick_short_us(void *a0);
extern void quick_select_tap_set(void);

/* Triangle pressed opens a 20-frame window; released inside it, asks for a quick switch. */
void hero_quick_switch_button_us(void) {
    s16 *tap = (u8 *)&((struct Hero *)(&hero_us))->quick_switch_tap;
    struct Hero *hero = (struct Hero *)(&hero_us);
    s32 state;

    timer_tick_short_us(&tap[0]);
    timer_tick_short_us(&tap[1]);
    state = hero->state;
    if (state == 0x37 || state == 0x13 || state == 0x15 || state == 0x88 || state == 0x14) {
        return;
    }
    if (hero->no_firing != 0) {
        return;
    }
    if (message_slots_us[0] != 0) {
        return;
    }
    if (help_state_us[0] != 0 || help_state_us[9] != -1) {
        return;
    }
    if (hero_pad_us->pressed & 0x10) {
        hero->quick_switch_tap = 20; /* frames */
    }
    if (hero->quick_switch_tap != 0 && (hero_pad_us->raw_released & 0x10)) {
        hero->quick_switch_pending = 1;
        quick_select_tap_set();
        if (hero->quick_switch_tapped == 0) {
            hero->quick_switch_tapped = 20;
        }
    }
}
/* localdecomp:end func_L01_00503668 */
