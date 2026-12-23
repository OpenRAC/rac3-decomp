#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_slot_actions_assign.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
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
extern s32 level_sound_play(s32, s32, s32);

/* localdecomp:start func_003B6E78 */
typedef struct { u8 on; u8 pad[7]; } F;
typedef struct { void (*fn)(); s32 pad; } T;
extern s32 save_screen_mode;
__asm__(".extern D_001D8A18_003B6E78, 4");
extern F D_001D8A48_003B6E78[1];
__asm__(".extern D_001D8A48_003B6E78, 8");
extern T save_slot_action_handlers[1];
__asm__(".extern D_001D8A4C, 16");
typedef struct { s32 a[7]; } R;
extern R memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
extern void save_slot_action_empty();
/* Marks all four save slots selectable and gives each the action for the screen's mode; in load
   mode an empty slot gets the sound-only action. */
void save_slot_actions_assign(s32 unused) {
    s32 slot;
    s32 mode = save_screen_mode;
    for (slot = 0; slot < 4; slot++) {
        D_001D8A48_003B6E78[slot].on = 1;
        switch (mode) {
        case 0: save_slot_action_handlers[slot].fn = save_slot_save; break;
        case 1:
            save_slot_action_handlers[slot].fn = save_slot_load;
            if (memory_card_state[slot].a[12] == -1) save_slot_action_handlers[slot].fn = save_slot_action_empty;
            break;
        case 2: save_slot_action_handlers[slot].fn = save_slot_new_game; break;
        case 3: save_slot_action_handlers[slot].fn = save_slot_save_level_1; break;
        }
    }
}
/* localdecomp:end func_003B6E78 */
