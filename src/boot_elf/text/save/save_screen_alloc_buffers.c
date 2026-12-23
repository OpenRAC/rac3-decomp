#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_alloc_buffers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6DB0 */
extern void temp_buffer_set_override(s32);
extern void save_data_build(s32);
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);
extern s32 save_data_block;
extern s32 save_data_buffer;
extern s32 save_temp_block;
extern s32 save_temp_buffer;
extern s32 save_backup_block;
extern s32 save_backup_buffer;
extern u8 front_end_active[];
extern u8 front_end_active_003B6DB0[];
/* Takes work buffers from the pool for the save screen, aligned to 16 bytes. Unless opened from
   the pause menu (probably what `front_end_active` means) it also sets up a second buffer and a backup
   of the current game data. */
void save_screen_alloc_buffers(void) {
    s32 save_block;
    s32 extra_block;
    s32 backup_block;
    s32 extra_buffer;
    s32 backup_buffer;

    if (front_end_active[0] != 0) {
        buffer_pool_init(0);
    }
    save_block = buffer_pool_take(1);
    save_data_block = save_block;
    save_data_buffer = (s32) ((save_block + 0xF) & 0xFFFFFFF0);
    if (front_end_active_003B6DB0[0] == 0) {
        extra_block = buffer_pool_take(1);
        save_temp_block = extra_block;
        extra_buffer = (extra_block + 0xF) & 0xFFFFFFF0;
        save_temp_buffer = extra_buffer;
        temp_buffer_set_override(extra_buffer);
        backup_block = buffer_pool_take(1);
        save_backup_block = backup_block;
        backup_buffer = (backup_block + 0xF) & 0xFFFFFFF0;
        save_backup_buffer = backup_buffer;
        save_data_build(backup_buffer);
    }
}
/* localdecomp:end func_003B6DB0 */

/* localdecomp:start func_003B6E50 */
extern s32 level_sound_play(s32, s32, s32);
 
/* Slot action for an empty slot in load mode: plays menu sound 5. */
void save_slot_action_empty(void) {
    level_sound_play(5, 0, 0);
}
/* localdecomp:end func_003B6E50 */
