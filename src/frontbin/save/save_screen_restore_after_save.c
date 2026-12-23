#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_restore_after_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6548 */
extern s32 save_backup_buffer;
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
/* Save completion callback: if card flag 0x40 is set, restores the game from the card buffer. */
void save_screen_restore_after_save(void) {
    if (save_card_message_active()) save_data_restore(save_backup_buffer);
}
/* localdecomp:end func_003B6548 */

extern s32 save_card_next_step[];
/* localdecomp:start func_003B6578 */
extern s32 save_card_next_step_003B6578;
/* Sets the save screen to state 4, which starts it over; called when creating the save data has
   finished. */
void save_screen_restart(void) {
    save_card_next_step_003B6578 = 4;
}
/* localdecomp:end func_003B6578 */

typedef struct { u8 b[8]; } SaveClockStamp;
typedef struct { s32 f0, f4, f8, fC; SaveClockStamp f10; s32 f18; } SaveSlotSummary;
typedef struct { u8 p0[0x30]; SaveSlotSummary e[11]; u8 p1[0x17C - 0x30 - 11 * 0x1C]; s32 f17C; } SaveCardSummaryView;
typedef struct { s32 f0; u8 p[0x2E]; u8 f32; } SaveSummaryBoltsView;
extern SaveCardSummaryView memory_card_state;
extern SaveSummaryBoltsView old_save_bonus_record;
extern SaveClockStamp rtc_clock_now;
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
        memory_card_state.f17C = 1;
        memory_card_state.e[slot].f4 = old_save_bonus_record.f0;
        memory_card_state.e[slot].f0 = level_current_003B6588;
        memory_card_state.e[slot].fC = D_001D5528;
        { SaveClockStamp *clock = &memory_card_state.e[slot].f10; *clock = rtc_clock_now; }
        memory_card_state.e[slot].f8 = old_save_bonus_record.f32;
        save_card_write_game(buffer, -1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6588 */

/* localdecomp:start func_003B6638 */
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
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
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
/* Save start callback: builds a save image with the level set to 1. */
void save_screen_write_level_1(void) {
    if (save_data_buffer != 0) {
        save_card_write_game(save_data_buffer, 1);
        save_write_started = 1;
    }
}
/* localdecomp:end func_003B6670 */

/* Candidate for `save_screen_load_start` (frontbin, PAL).
   Retail reads `level_current` / `level_1_visited` with lui + lw in the same register (the
   assembler's expansion), so they are read through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did); the US draft
   needed -mno-split-addresses for the symbol form, this wording does not.
   The flag byte comes from a 64-bit value in retail (the daddu copies), and the
   comparison is done against that 64-bit value, so it stays 64-bit too. */

/* localdecomp:start func_003B66A0 */
extern s32 level_current_003B66A0;
extern u8 level_1_visited;
__asm__(".extern D_001D545C_003B66A0, 16");
__asm__(".extern D_001D5571_003B66A0, 16");
extern s32 save_data_buffer;
extern s32 save_slot_selected;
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
