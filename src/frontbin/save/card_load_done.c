#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_load_done.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


/* localdecomp:start func_003B3640 */
extern s32 level_current_003B3640;
extern u8 level_1_visited_003B3640;
__asm__(".extern D_001D545C_003B3640, 16");
__asm__(".extern D_001D5571_003B3640, 16");
extern s32 level_current;
extern u8 level_1_visited;
/* PAL candidate for `card_load_done` (frontbin).
   Retail reaches `level_current` / `level_1_visited` with the "lui + lo, destination
   reused" form (the assembler's expansion), so they are read through
   an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did); the $gp access to `level_current` keeps its own sized name. */

extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003B3640;
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void sound_group_volumes_rebuild(void);
extern s32 disc_read_update(s32);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);

/* Load completion callback: applies the loaded sound settings, then starts level 1 for a new
   game or asks for game mode 6 with the saved level. */
void card_load_done(void) {
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    disc_read_update(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    {
    s32 level = level_current_gp_003B3640;
    if (level_current_003B3640 < 2 && level_1_visited_003B3640 == 0) {
        request_level_1();
        return;
    }
    game_mode_push(6, 2, 5, level, 0);
    }
}
/* localdecomp:end func_003B3640 */

extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003B36C8;
extern s32 level_current;
extern u8 level_1_visited;
extern s32 front_end_exit_requested;
extern s32 level_requested;
extern void sound_group_volumes_rebuild(void);
extern s32 disc_read_update(s32);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
/* localdecomp:start func_003B36C8 */
extern u8 level_visited_flags[8];
/* Load completion callback that sets the saved level as the next level (`level_requested`) without
   changing game mode; a new game starts level 1. */
void card_load_done_deferred(void) {
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    disc_read_update(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    if (level_current < 2 && level_visited_flags[1] == 0) {
        request_level_1();
        return;
    }
    front_end_exit_requested = 1;
    level_requested = level_current;
}
/* localdecomp:end func_003B36C8 */
