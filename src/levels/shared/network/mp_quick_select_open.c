#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00675830 */

extern struct MpHudItemTable mp_hud_item_table[];
extern u8 quick_select_second_page_timers_mp[8];
extern struct MpHero *hero_local_get(s32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern void mp_quick_select_fill(struct MpHero *);

/* Opens a player's quick select menu: picks the page from the held button, fills the entries and
   resets the menu's animation fields. */
void mp_quick_select_open(struct MpHudItemTable *menu) {
    s32 player = menu - mp_hud_item_table - 8;
    struct MpHero *ratchet = hero_local_get(player);
    struct MpQuickSelectRecord *pad;
    s32 page_buttons = hero_pad_button_for_mp(8, ratchet->player_index) | 2;

    pad = ratchet->pad;
    if ((pad->unk_1C0 & page_buttons) != 0) {
        pad->unk_1C4 = 0;
        quick_select_second_page_timers_mp[player] = 4;
    } else {
        quick_select_second_page_timers_mp[player] = 0;
    }
    mp_quick_select_fill(ratchet);
    menu->unk_58 = 0xD2;
    menu->unk_5C = 0xC8;
    menu->unk_74 = -2;
    menu->unk_78 = 0x19;
    menu->unk_48 = 0;
    menu->unk_4A = 0;
    menu->unk_70 = 0;
}
/* localdecomp:end func_L39_00675830 */
