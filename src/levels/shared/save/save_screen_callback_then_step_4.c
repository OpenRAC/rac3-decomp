#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00432978 */
extern s32 save_screen_flags_veldin[];
extern s32 save_card_step_veldin[];

/* Sets `save_card_step_veldin` to 4 unless bit 0x40 of `save_screen_flags_veldin` is set. */
void save_screen_set_step_4(void) {
    if ((save_screen_flags_veldin[0] & 0x40) == 0) {
        save_card_step_veldin[0] = 4;
    }
}
/* localdecomp:end func_L01_00432978 */

/* localdecomp:start func_L01_004329A0 */
extern void (*save_screen_one_shot_callback)(void);
extern s32 save_screen_flags_veldin[];
extern s32 save_card_step_veldin[];

/* Runs the one-shot callback at `save_screen_one_shot_callback`, if any, and clears it; then sets `save_card_step_veldin`
   to 4 unless bit 0x40 of `save_screen_flags_veldin` is set. */
void save_screen_callback_then_step_4(void) {
    if (save_screen_one_shot_callback != 0) {
        save_screen_one_shot_callback();
        save_screen_one_shot_callback = 0;
    }
    if ((save_screen_flags_veldin[0] & 0x40) == 0) {
        save_card_step_veldin[0] = 4;
    }
}
/* localdecomp:end func_L01_004329A0 */
