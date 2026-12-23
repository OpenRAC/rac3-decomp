#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_restore_backup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6900 */
extern s32 save_backup_buffer;
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
/* If the memory card error flag is set, restores the game data from the backup taken when the
   screen opened. */
void save_screen_restore_after_save(void) {
    if (save_card_message_active()) save_data_restore(save_backup_buffer);
}
/* localdecomp:end func_003B6900 */

extern s32 save_card_next_step[];

/* localdecomp:start func_003B6930 */
extern s32 save_card_next_step_003B6930;
/* Callback for a finished card check: sets the save slot screen to state 4, which returns it to
   the slot list. */
void save_screen_restart(void) {
    save_card_next_step_003B6930 = 4;
}
/* localdecomp:end func_003B6930 */

typedef struct { u8 b[8]; } SaveClockStamp;
typedef struct { s32 f0, f4, f8, fC; SaveClockStamp f10; s32 f18; } SaveSlotSummary;
typedef struct { u8 p0[0x30]; SaveSlotSummary e[11]; u8 p1[0x17C - 0x30 - 11 * 0x1C]; s32 f17C; } SaveCardSummaryView;
typedef struct { s32 f0; u8 p[0x2E]; u8 f32; } SaveSummaryBoltsView;
extern SaveCardSummaryView memory_card_state;
extern SaveSummaryBoltsView player_bolts;
extern SaveClockStamp memcard_save_clock;
extern s32 level_current;
extern s32 D_001D5528;
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
/* localdecomp:start func_003B6940 */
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
        memory_card_state.f17C = 1;
        memory_card_state.e[slot].f4 = player_bolts.f0;
        memory_card_state.e[slot].f0 = level_current;
        memory_card_state.e[slot].fC = D_001D5528;
        { SaveClockStamp *date = &memory_card_state.e[slot].f10; *date = memcard_save_clock; }
        memory_card_state.e[slot].f8 = player_bolts.f32;
        save_card_write_game(save_buffer, -1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6940 */

/* localdecomp:start func_003B69F0 */
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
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
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
/* Starts writing the current game data to the chosen slot with level 1 in its summary. */
void save_screen_write_level_1(void) {
    if (save_data_buffer != 0) {
        save_card_write_game(save_data_buffer, 1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6A28 */
