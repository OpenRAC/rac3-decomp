#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/starship_phoenix_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003A2F18 */
extern u8 *D_L03_001DE560;
__asm__(".extern D_L03_001DE560, 4");
extern struct Hero hero_us;
extern u8 player_bolts_us[];
extern void moby_set_state(u8 *, s32, s32);
extern void help_records_clear_high_bit(void);
extern void fade_to_black_us(s32);
extern void armor_change(s16);
extern void moby_remove_us(s32);

/* Steps a trigger moby: on state 0 stores itself in a global and moves to state 1; on state 2 fades
 * the screen, restores the armor choice from a table, clears the hero's linked moby and sets a hero
 * flag. */
void phoenix_armor_restore_trigger_update_us(struct Moby *a0) {
    s32 a;
    u16 h;
    struct Hero *hero;
    struct PhoenixArmorRestoreTriggerTab *tab;
    if (a0->state == 0) {
        D_L03_001DE560 = a0;
        moby_set_state(a0, 1, -1);
    }
    if (a0->state == 2) {
        help_records_clear_high_bit();
        fade_to_black_us(0x10);
        hero = &hero_us;
        if (hero->giant_clank != 0) {
            tab = player_bolts_us;
            h = tab->unk_78;
            tab->unk_40 = h;
            armor_change(h);
            a = hero->unk_28CC;
            hero->unk_28C9 = 0;
            if (a != 0) {
                moby_remove_us(a);
                hero->unk_28CC = 0;
            }
        }
        hero_us.fall_fade_pending = 1;
        moby_set_state(a0, 1, -1);
    }
}
/* localdecomp:end func_L03_003A2F18 */
