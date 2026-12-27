#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6828.c's earlier functions (tools/port_from_us.py) */
extern s32 save_data_buffer;
extern s32 save_slot_selected;

/* localdecomp:start func_003B6A58 */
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
