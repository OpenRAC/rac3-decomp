#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L03_003A4800 */
extern struct Hero hero;
extern struct PlayerBolts player_bolts;
extern u8 *death_fade_moby;
extern void moby_set_state(void *, s32, s32);
extern void help_records_clear_high_bit(void);
extern void fade_to_black(s32);
extern void armor_change(s32);
extern void moby_remove(void *);

/* Registers itself for `death_fade_start`; when that sets state 2, fades to black, ends Inferno
   Mode if it is running, marks the hero's death as reported and returns to state 1. */
void death_fade_update(struct Moby *moby) {
    if (moby->state == 0) {
        death_fade_moby = moby;
        moby_set_state(moby, 1, -1);
    }
    if (moby->state == 2) {
        help_records_clear_high_bit();
        fade_to_black(0xD);
        if (hero.giant_clank != 0) {
            player_bolts.worn_armor = player_bolts.kept_armor;
            armor_change((s16)player_bolts.kept_armor);
            hero.unk_28C9 = 0;
            if (hero.unk_28CC != 0) {
                moby_remove((void *)hero.unk_28CC);
                hero.unk_28CC = 0;
            }
        }
        hero.fall_fade_pending = 1;
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L03_003A4800 */

/* localdecomp:start func_L03_003A48D0 */

/* Sets the moby registered by `death_fade_update` to state 2. */
void death_fade_start(void) {
    death_fade_moby[32] = 2;
}
/* localdecomp:end func_L03_003A48D0 */
