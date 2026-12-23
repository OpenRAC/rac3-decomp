#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00675830 */
typedef struct MpQuickSelectItem {
    u8 pad0[0x48];
    s16 h48;
    s16 h4A;
    u8 pad4C[0xC];
    s32 w58;
    s32 w5C;
    u8 pad60[0x10];
    s32 w70;
    s32 w74;
    s32 w78;
    u8 pad7C[0x14];
} MpQuickSelectItem;

extern MpQuickSelectItem mp_hud_item_table[];
extern u8 quick_select_second_page_timers_mp[8];
extern u8 *hero_local_get(s32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern void mp_quick_select_fill(u8 *);

/* Opens a player's quick select menu: picks the page from the held button, fills the entries and
   resets the menu's animation fields. */
void mp_quick_select_open(MpQuickSelectItem *menu) {
    s32 player = menu - mp_hud_item_table - 8;
    u8 *ratchet = hero_local_get(player);
    u8 *pad;
    s32 page_buttons = hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)) | 2;

    pad = *(u8 **)(ratchet + 0x2534);
    if ((*(u32 *)(pad + 0x1C0) & page_buttons) != 0) {
        *(s32 *)(pad + 0x1C4) = 0;
        quick_select_second_page_timers_mp[player] = 4;
    } else {
        quick_select_second_page_timers_mp[player] = 0;
    }
    mp_quick_select_fill(ratchet);
    menu->w58 = 0xD2;
    menu->w5C = 0xC8;
    menu->w74 = -2;
    menu->w78 = 0x19;
    menu->h48 = 0;
    menu->h4A = 0;
    menu->w70 = 0;
}
/* localdecomp:end func_L39_00675830 */
