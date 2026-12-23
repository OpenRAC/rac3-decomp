#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_alloc_buffers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B69F8 */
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
extern u8 front_end_active_003B69F8[];
/* Takes the save screen's work buffers from the buffer pool and aligns each to 16 bytes. The
   save and backup buffers are only set up when `front_end_active` is clear (probably: the screen was not
   opened from the pause menu). */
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
    if (front_end_active_003B69F8[0] == 0) {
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
/* localdecomp:end func_003B69F8 */

/* localdecomp:start func_003B6A98 */
extern s32 level_sound_play(s32, s32, s32);
 
/* Slot action for an empty slot in load mode: plays menu sound 5. */
void save_slot_action_empty(void) {
    level_sound_play(5, 0, 0);
}
/* localdecomp:end func_003B6A98 */
