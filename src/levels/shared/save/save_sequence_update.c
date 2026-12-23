#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0047CC48 */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern s32 save_sequence_step;
extern void func_L01_0047D210(void);
extern void card_save_to_slot_0();

extern void save_card_request_save();
/* Steps a sequence held in `save_sequence_step`, one step per call: step 0 asks for a save to slot 0
   and, like step 1, requests a change to screen 4; step 2 clears D_L01_001D81F0. */
void save_sequence_update(void) {
    switch (save_sequence_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        save_sequence_step++;
        break;
    case 2:
        func_L01_0047D210();
        break;
    }
}
/* localdecomp:end func_L01_0047CC48 */

/* localdecomp:start func_L01_0047CCD8 */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern s32 save_sequence_step;
extern void func_L01_0047D210(void);
extern void card_save_to_slot_0();

extern void save_card_request_overwrite();
/* Like `save_sequence_update`, but its save request is the `save_card_request_overwrite` kind, which probably
   overwrites a used slot without asking. */
void save_sequence_overwrite_update(void) {
    switch (save_sequence_step) {
    case 0:
        save_card_request_overwrite(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        save_sequence_step++;
        break;
    case 2:
        func_L01_0047D210();
        break;
    }
}
/* localdecomp:end func_L01_0047CCD8 */
