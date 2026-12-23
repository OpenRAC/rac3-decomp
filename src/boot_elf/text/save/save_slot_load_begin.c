#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_slot_load_begin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B6828.c's earlier functions (tools/port_from_us.py) */
extern s32 save_backup_buffer;
extern s32 save_card_message_active(void);
extern void save_data_restore(s32);
extern s32 save_card_next_step[];
extern s32 save_card_next_step_003B6930;
typedef struct { u8 b[8]; } SaveClockStamp;
typedef struct { s32 f0, f4, f8, fC; SaveClockStamp f10; s32 f18; } SaveSlotSummary;
typedef struct { u8 p0[0x30]; SaveSlotSummary e[11]; u8 p1[0x17C - 0x30 - 11 * 0x1C]; s32 f17C; } SaveCardSummaryView;
typedef struct { s32 f0; u8 p[0x2E]; u8 f32; } SaveSummaryBoltsView;
extern SaveCardSummaryView memory_card_state;
extern SaveSummaryBoltsView player_bolts;
extern SaveClockStamp memcard_save_clock;
extern s32 level_current_003B6940;
extern s32 D_001D5528;
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);
extern void game_reset_to_new(void);
extern s32 save_data_buffer;
extern u8 save_write_started;
extern void save_card_write_game(s32, s32);

/* localdecomp:start func_003B6A58 */
extern s32 save_data_buffer;
extern s32 save_slot_selected;
extern u8 save_load_from_new_game;
extern s32 level_current[];
extern u8 level_1_visited[];
extern void save_data_build(s32);
extern void save_card_read_game(s16);
/* Run before loading a slot: saves the current game data into the buffer so it can be restored,
   records whether no game is under way, then requests the read of the chosen slot. */
void save_screen_load_start(void)
{
  unsigned long scratch;
  u8 no_game_running;
  scratch = 0;
  save_data_build(save_data_buffer);
  no_game_running = scratch;
  if (level_current[scratch] < 2)
  {
    scratch = level_1_visited[0] == scratch;
    no_game_running = scratch;
  }
  save_load_from_new_game = no_game_running;
  ((void (*)(s32)) save_card_read_game)(save_slot_selected);
}
/* localdecomp:end func_003B6A58 */
