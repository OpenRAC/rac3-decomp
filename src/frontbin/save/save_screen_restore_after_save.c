#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_restore_after_save.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"
#include "structs/gameplay_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6548 */
extern s32 save_backup_buffer;
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern void save_screen_restore(s32);
/* Save completion callback: if card flag 0x40 is set, restores the game from the card buffer. */
void save_screen_restore_after_save(void) {
    if (save_card_message_active()) {
        ASIA_OR(save_screen_restore, save_data_restore)(save_backup_buffer);
    }
}
/* localdecomp:end func_003B6548 */

/* localdecomp:start func_003B6578 */
extern s32 save_card_next_step;
/* Sets the save screen to state 4, which starts it over; called when creating the save data has
   finished. */
void save_screen_restart(void) {
    save_card_next_step = 4;
}
/* localdecomp:end func_003B6578 */

extern SaveCardSummaryView memory_card_state;
extern struct OldSaveBonusRecord old_save_bonus_record;
extern ChallengeClockStamp rtc_clock_now;
extern s32 level_current_003B6588;
extern s32 D_001D5528;
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
/* localdecomp:start func_003B6588 */
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8AB8, 1");
/* Save start callback: records the slot's summary (level, bolts, time of saving and so on), then
   builds the save image in the card buffer. */
void save_screen_write_game(void) {
    s32 buffer = save_data_buffer;
    s32 slot;
    if (buffer != 0) {
        slot = save_slot_selected;
#ifndef VERSION_ASIA
        memory_card_state.unk_17C = 1;
#endif
        memory_card_state.e[slot].bolts = old_save_bonus_record.score;
        memory_card_state.e[slot].unk_00 = level_current_003B6588;
        memory_card_state.e[slot].unk_0C = D_001D5528;
        { ChallengeClockStamp *clock = &memory_card_state.e[slot].unk_10; *clock = rtc_clock_now; }
        memory_card_state.e[slot].count = old_save_bonus_record.count;
        save_card_write_game(buffer, -1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6588 */

/* localdecomp:start func_003B6638 */
extern void game_reset_to_new(void);
/* Save start callback for a new game: resets the game to a fresh state and builds its save image
   at level 1. */
void save_screen_write_new_game(void) {
    game_reset_to_new();
    if (save_data_buffer != 0) {
        save_card_write_game(save_data_buffer, 1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6638 */

/* localdecomp:start func_003B6670 */
/* Save start callback: builds a save image with the level set to 1. */
void save_screen_write_level_1(void) {
    if (save_data_buffer != 0) {
        save_card_write_game(save_data_buffer, 1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6670 */


/* localdecomp:start func_003B66A0 */
extern s32 level_current_003B66A0;
extern u8 level_1_visited;
__asm__(".extern D_001D545C_003B66A0, 16");
__asm__(".extern D_001D5571_003B66A0, 16");
extern u8 save_load_from_new_game;
extern void save_data_build(s32);
extern void save_card_read_game(s16);
/* Load start callback: notes in `save_load_from_new_game` whether the current game is a new one (level below 2
   and `level_1_visited` clear) and requests the chosen slot. */
void save_screen_load_start(void)
{
  unsigned long flag;
  u8 is_new_game;
  save_data_build(save_data_buffer);
  flag = 0;
  is_new_game = flag;
  if (level_current_003B66A0 < 2)
  {
    flag = (level_1_visited == flag);
    is_new_game = flag;
  }
  save_load_from_new_game = is_new_game;
  ((void (*)(s32)) save_card_read_game)(save_slot_selected);
}
/* localdecomp:end func_003B66A0 */
