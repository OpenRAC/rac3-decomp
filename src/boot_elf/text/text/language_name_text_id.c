#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/language_name_text_id.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_screen_set_mode(s32);
extern s32 language_name_text_id(void);
extern s32 language_name_text_id();
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern void boot_screen_step_set(s32);
extern u8 movie_language[];

/* localdecomp:start func_003B6860 */
/* First C switch: its jump table comes from gcc now (tools/migrate_jtbls.py). */
/* Returns the text id of the current language's name. */
s32 language_name_text_id(void) {
    switch (movie_language[0]) {
    case 2: return 0x151;
    case 3: return 0x153;
    case 4: return 0x152;
    case 5: return 0x154;
    case 6: case 7: return 0x150;
    case 0: case 1: default: return 0x150;
    }
}
/* localdecomp:end func_003B6860 */

/* localdecomp:start func_003B68C0 */
extern s32 save_screen_mode;
/* Sets the mode (0 to 3) of the save slot screen, which picks its title and what choosing a slot
   does. */
void save_screen_set_mode(s32 mode) { save_screen_mode = mode; }
/* localdecomp:end func_003B68C0 */

/* localdecomp:start func_003B68C8 */
extern s32 save_card_message_active(void);
extern s32 save_card_next_step;
/* Completion callback of the mode 2 slot action: moves the screen to state 5 if the memory card
   error flag is set, else calls `boot_screen_step_set`(1). */
void save_screen_new_game_done(void) {
    if (save_card_message_active()) save_card_next_step = 5;
    else boot_screen_step_set(1);
}
/* localdecomp:end func_003B68C8 */
