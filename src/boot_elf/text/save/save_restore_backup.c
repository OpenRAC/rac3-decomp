#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_restore_backup.h"
#include "structs/save_types.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6900 */
extern s32 save_backup_buffer;
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern void save_screen_restore(s32);
/* If the memory card error flag is set, restores the game data from the backup taken when the
   screen opened. */
void save_screen_restore_after_save(void) {
    if (save_card_message_active()) {
        ASIA_OR(save_screen_restore, save_data_restore)(save_backup_buffer);
    }
}
/* localdecomp:end func_003B6900 */


/* localdecomp:start func_003B6930 */
extern s32 save_card_next_step;
/* Callback for a finished card check: sets the save slot screen to state 4, which returns it to
   the slot list. */
void save_screen_restart(void) {
    save_card_next_step = 4;
}
/* localdecomp:end func_003B6930 */

extern SaveCardSummaryView memory_card_state;
extern struct PlayerBolts player_bolts;
extern ChallengeClockStamp memcard_save_clock;
extern s32 level_current;
extern s32 D_001D5528;
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
/* localdecomp:start func_003B6940 */
#ifdef VERSION_ASIA
extern struct OldSaveBonusRecord old_save_bonus_record;
extern s32 level_current_003B6940;
extern ChallengeClockStamp rtc_clock_now;
extern void func_0039C2D0(s32, s32);
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8AB8, 1");
void save_screen_write_game(void) {
    s32 buffer = save_data_buffer;
    s32 slot;
    if (buffer != 0) {
        slot = save_slot_selected;
        memory_card_state.e[slot].bolts = old_save_bonus_record.score;
        memory_card_state.e[slot].unk_00 = level_current_003B6940;
        memory_card_state.e[slot].unk_0C = D_001D5528;
        { ChallengeClockStamp *clock = &memory_card_state.e[slot].unk_10; *clock = rtc_clock_now; }
        memory_card_state.e[slot].count = old_save_bonus_record.count;
        func_0039C2D0(buffer, -1);
        save_write_started = 1;
    }
}
#else
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8AB8, 1");
/* Fills the chosen slot's summary (level, bolts, play time, date and the byte at `player_bolts` +
   0x32) from the current game and starts writing the save from the buffer. */
void save_screen_write_game(void) {
    s32 save_buffer = save_data_buffer;
    s32 slot;
    if (save_buffer != 0) {
        slot = save_slot_selected;
        memory_card_state.unk_17C = 1;
        memory_card_state.e[slot].bolts = player_bolts.bolts;
        memory_card_state.e[slot].unk_00 = level_current;
        memory_card_state.e[slot].unk_0C = D_001D5528;
        { ChallengeClockStamp *date = &memory_card_state.e[slot].unk_10; *date = memcard_save_clock; }
        memory_card_state.e[slot].count = player_bolts.count2;
        save_card_write_game(save_buffer, -1);
        save_write_started = 1;
    }
}
#endif
/* localdecomp:end func_003B6940 */

/* localdecomp:start func_003B69F0 */
extern void game_reset_to_new(void);
/* Resets the game data to that of a new game and starts writing it to the chosen slot as level
   1. */
void save_screen_write_new_game(void) {
    game_reset_to_new();
    if (save_data_buffer != 0) {
        save_card_write_game(save_data_buffer, 1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B69F0 */

/* localdecomp:start func_003B6A28 */
/* Starts writing the current game data to the chosen slot with level 1 in its summary. */
void save_screen_write_level_1(void) {
    if (save_data_buffer != 0) {
        save_card_write_game(save_data_buffer, 1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6A28 */
