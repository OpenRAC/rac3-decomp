#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_slot_actions_assign.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B69F8.c's earlier functions */
extern void save_slot_action_empty(void);

typedef struct { u8 on; u8 pad[7]; } F;
typedef struct { void (*fn)(); s32 pad; } T;
extern s32 save_screen_mode;
extern F D_001D8A48_003B6AC0[1];
extern T save_slot_action_handlers[1];
typedef struct { s32 a[7]; } R;
extern R memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
/* localdecomp:start func_003B6AC0 */
/* from boot_elf's func_003B6E78 (its twin); the types and externs are the file's */
__asm__(".extern D_001D8A18_003B6AC0, 4");
__asm__(".extern D_001D8A48_003B6AC0, 8");
__asm__(".extern D_001D8A4C, 16");
extern void save_slot_action_empty(void);
/* Marks all four save slots selectable and gives each the action for the screen's mode
   (`save_screen_mode`). In load mode (1) an empty slot gets the sound-only action. */
void save_slot_actions_assign(s32 unused) {
    s32 slot;
    s32 mode = save_screen_mode;
    for (slot = 0; slot < 4; slot++) {
        D_001D8A48_003B6AC0[slot].on = 1;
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
/* localdecomp:end func_003B6AC0 */
