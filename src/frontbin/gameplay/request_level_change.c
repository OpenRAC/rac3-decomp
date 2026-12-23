#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/gameplay/request_level_change.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392A18.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void level_remap(s32 *input_ptr);

typedef struct { u8 pad[0x18]; s16 h18; u8 pad2[0x17C - 0x1A]; s32 x17C; } LevelChangeCardView;
extern LevelChangeCardView memory_card_state[];
extern s32 front_end_exit_requested;
extern s32 level_requested;
extern s32 level_current;
extern s32 level_change_source_level;
extern s32 overlay_message_flags;
extern s32 autosave_request(s32, s32);
/* localdecomp:start func_00392DF0 */
/* from the US decomp's func_0038E5B8 (rac3-uya-decomp); the types and externs are the file's */
__asm__(".extern D_001D5B74, 4");
__asm__(".extern D_001D9D04, 4");
extern void func_00392EF0(void);
/* Requests a change to the given level (after remapping), remembering the current level. A level
   of -1 also clears some state. With save set, the level is also recorded in the save. */
void request_level_change(s32 level, s32 save) {
    s32 next_level = level;
    s32 level_value;
    LevelChangeCardView *p;
    level_remap(&next_level);
    level_value = next_level;
    front_end_exit_requested = 1;
    level_change_source_level = level_current;
    level_requested = level_value;
    if (level_value == -1) {
        p = memory_card_state;
        if (p->x17C != 0) p->x17C = 0;
        if (p->h18 >= 0) p->h18 = level_value;
        overlay_message_flags &= ~0x200;
    }
    if (save != 0) {
        func_00392EF0();
        if (next_level != 0x18) autosave_request(0, level_requested);
        else autosave_request(0, level_change_source_level);
    }
}
/* localdecomp:end func_00392DF0 */
