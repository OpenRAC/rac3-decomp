#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/mp_card_dialog_update.h"
#include "structs/globals_save.h"


/* localdecomp:start func_L39_005E2E30 */
extern s32 D_001D82DC_sda;
extern s32 D_001D82E4_sda;
extern s32 mp_card_dialog_state;
__asm__(".extern D_002403F8, 16");
extern void cheats_menu_post_draw(void);
extern void save_request_save(void (*)(void), s32, s32);
extern void mp_card_dialog_draw(void);
extern void mp_card_dialog_input(void);
extern void explosion_effect_data_clear(void);
extern void mp_set_menu_value(s32);

/* Runs the memory card dialog: sets it up, then draws it, accepting button presses after 30
   frames. In the closing step it calls `explosion_effect_data_clear`, preceded by `mp_set_menu_value`(1) for dialog
   states 1 and 18. */
void mp_card_dialog_update(void) {
    switch (D_001D82DC_sda) {
    case 0:
        save_request_save(cheats_menu_post_draw, 0, 0);
        mp_card_dialog_draw();
        D_001D82E4_sda = 30;
        D_001D82DC_sda++;
        break;
    case 1:
        mp_card_dialog_draw();
        {
        s32 frames_left = D_001D82E4_sda;
        if (frames_left > 0) {
            frames_left--;
            D_001D82E4_sda = frames_left;
        }
        D_001D82E4_sda = frames_left;
        if (frames_left == 0) {
            mp_card_dialog_input();
        }
        }
        break;
    case 2:
        if (mp_card_dialog_state == 1 || mp_card_dialog_state == 18) {
            mp_set_menu_value(1);
        }
        explosion_effect_data_clear();
        break;
    }
}
/* localdecomp:end func_L39_005E2E30 */

/* localdecomp:start func_L39_005E2F10 */
extern struct MpMemcardBlock mp_memcard_block;
/* Posts request 0x20 to the memory card block, with a zero argument, if no request is pending. */
void mp_memcard_post_request_20(void)
{
    if (mp_memcard_block.request < 0) {
        mp_memcard_block.request_card = 0;
        mp_memcard_block.request = 0x20;
    }
}
/* localdecomp:end func_L39_005E2F10 */
