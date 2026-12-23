#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_state_loading.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x15C]; s32 manager_state; u8 pad2[4]; s32 job; u8 pad3[4]; s32 error; } SaveCardLoadingView;
extern SaveCardLoadingView memory_card_state;
extern s32 save_screen_flags;
extern s32 save_card_step;
/* localdecomp:start func_0039BD90 */
extern SaveCardLoadingView memory_card_state;
extern s32 save_screen_flags;
extern s32 save_card_step;
/* Save screen state 23: clears the load request and, once the card is free, shows the load
   failure message if the load hit an error. */
void save_card_state_loading(void) {
    SaveCardLoadingView *card = &memory_card_state;
    save_screen_flags &= ~4;
    if (card->manager_state == 2 && card->job < 0) {
        if (card->error != 0) {
            save_screen_flags |= 0x40;
            save_card_step = 0x16;
        } else {
            save_card_step = card->manager_state;
        }
    }
}
/* localdecomp:end func_0039BD90 */
