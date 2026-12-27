#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_load_done.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 disc_read_update(s32);
extern s32 disc_read_update();
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);

/* localdecomp:start func_003B39F8 */
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003AE098;
extern s32 level_current;
extern u8 level_1_visited;
extern void sound_group_volumes_rebuild(void);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
/* Card prompt callback that carries on without the save operation: then either calls
   `request_level_1` or requests screen 6 with `level_current` as argument. */
void card_load_done(void) {
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    ((s32 (*)(s32))disc_read_update)(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    {
    s32 level = level_current_gp_003AE098;
    if (level_current < 2 && level_1_visited == 0) {
        request_level_1();
        return;
    }
    game_mode_push(6, 2, 5, level, 0);
    }
}
/* localdecomp:end func_003B39F8 */

/* localdecomp:start func_003B3A80 */
__asm__(".extern D_001D545C_gp_003AE120, 4");
extern s32 level_current_gp_003AE120;
extern s32 boot_front_end_done;
extern s32 level_pending;
/* Like `card_load_done`, but ends the front-end main loop (`boot_front_end_done` = 1) with `level_current` copied
   to `level_pending`, unless `request_level_1` is called instead. */
void card_load_done_deferred(void) {
    s32 level;
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    disc_read_update(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    level = level_current_gp_003AE120;
    if (level_current < 2 && level_1_visited == 0) {
        request_level_1();
        return;
    }
    *(volatile s32 *)&boot_front_end_done = 1;
    *(volatile s32 *)&level_pending = level;
}
/* localdecomp:end func_003B3A80 */
