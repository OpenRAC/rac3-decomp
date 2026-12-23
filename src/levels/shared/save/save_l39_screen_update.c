#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_l39_screen_update.h"

ASM_FUNC("asm/levels", func_L39_005A5000);

/* localdecomp:start func_L39_005A5010 */
__asm__(".extern D_L39_0024BE78, 16");
__asm__(".extern D_L39_0024BE74, 16");
__asm__(".extern D_L39_002403FC, 16");
__asm__(".extern D_L39_002403F8, 16");
typedef struct {
    char pad00[8];
    int card_type;
    char pad0c[4];
    int info_result;
    char pad14[0x10];
    int load_errors;
    char pad28[0x144];
    int error_code;
} SaveScreenCardState;
extern SaveScreenCardState mp_memcard_block;
extern char save_card_trouble_mp;
extern int save_state_frame_count_mp;
extern int card_dialog_flags_mp;
extern int card_dialog_state_mp;
extern int card_dialog_state_mp_sda __attribute__((section(".sdata")));
extern void (*save_state_handlers_mp[])(void);

/* Runs the level's save screen once per frame: notes card trouble, moves to the failure states
   when a save or load has failed, calls the current state's handler and counts the frames spent
   in that state. */
void save_l39_screen_update(void) {
    int previous_state;
    if (mp_memcard_block.error_code != 0 || (mp_memcard_block.card_type == 2 && mp_memcard_block.info_result != 0) || mp_memcard_block.load_errors > 0)
        save_card_trouble_mp = 1;
    previous_state = card_dialog_state_mp_sda;
    if (card_dialog_flags_mp & 0x80) {
        card_dialog_state_mp = 24;
        card_dialog_flags_mp = (card_dialog_flags_mp & ~0x80) | 0x40;
    }
    if (card_dialog_flags_mp & 0x100) {
        card_dialog_state_mp = 22;
        card_dialog_flags_mp = (card_dialog_flags_mp & ~0x100) | 0x40;
    }
    save_state_handlers_mp[card_dialog_state_mp]();
    save_state_frame_count_mp++;
    if (card_dialog_state_mp != previous_state)
        save_state_frame_count_mp = 0;
}
/* localdecomp:end func_L39_005A5010 */
