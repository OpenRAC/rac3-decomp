#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/request_level_change.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */


typedef struct { u8 pad[0x18]; s16 h18; u8 pad2[0x17C - 0x1A]; s32 x17C; } LevelChangeSaveView;
extern LevelChangeSaveView memory_card_state[];
extern s32 boot_front_end_done;
extern s32 level_pending;
extern s32 level_current;
extern s32 level_change_source_level;
extern s32 save_screen_flags;
extern void autosave_request(s32, s32);
/* localdecomp:start func_003931D0 */
/* the copy of func_00392DF0 */
/* from the US decomp's func_0038E5B8 (rac3-uya-decomp); the types and externs are the file's */
__asm__(".extern D_001D5B74, 4");
__asm__(".extern D_001D9D04, 4");
extern void func_003932D0(void);
/* Requests a change to the given level, after remapping it. A level of -1 also clears some state
   in `memory_card_state` and `save_screen_flags`. With save set, it calls func_003932D0 and then records the level
   (the current one when the request was 0x18). */
void request_level_change(s32 level, s32 save) {
    s32 requested = level;
    s32 next_level;
    LevelChangeSaveView *p;
    level_remap(&requested);
    next_level = requested;
    boot_front_end_done = 1;
    level_change_source_level = level_current;
    level_pending = next_level;
    if (next_level == -1) {
        p = memory_card_state;
        if (p->x17C != 0) p->x17C = 0;
        if (p->h18 >= 0) p->h18 = next_level;
        save_screen_flags &= ~0x200;
    }
    if (save != 0) {
        func_003932D0();
        if (requested != 0x18) autosave_request(0, level_pending);
        else autosave_request(0, level_change_source_level);
    }
}
/* localdecomp:end func_003931D0 */
